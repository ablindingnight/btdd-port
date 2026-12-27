/* Player-only discovery. No game state, live socket or UI pointer crosses a
 * thread boundary. In-flight OS calls may outlive their request. Only reap
 * completed threads in the frame loop. Join outstanding workers at shutdown. */
#include "discovery.h"
#include "upnp.h"
#include <SDL3/SDL.h>
#include <stdio.h>
#include <string.h>

enum { FALLBACK_MS = 1500, STUN_MS = 8000, LOOKUP_MS = 10000, ROUTER_MS = 12000 };
static unsigned generation;
static Udp *active;
static Discovery result;
static Uint64 started;

/* Bounded slots allow a fallback or a new attempt while DNS is still busy. */
typedef struct Lookup {
    SDL_Thread *thread;
    unsigned generation;
    int port, fallback, error;
    char name[256];
    UdpAddress address;
} Lookup;

static Lookup lookups[4];
static int fallback_started, stun_active, have_target;

static int SDLCALL resolve_worker(void *data)
{
    Lookup *job = data;
    job->error = udp_resolve(job->name, job->port, &job->address);
    return 0;
}

static int lookup(const char *name, int port, int fallback)
{
    for (size_t i = 0; i < SDL_arraysize(lookups); i++) {
        Lookup *j = &lookups[i];
        if (j->thread)
            continue;
        j->generation = generation;
        j->port = port;
        j->fallback = fallback;
        snprintf(j->name, sizeof j->name, "%s", name);
        j->thread = SDL_CreateThread(resolve_worker, "net-dns", j);
        if (j->thread)
            return 1;
        break;
    }
    SDL_Log("netplay: DNS worker unavailable");
    return 0;
}

static void stop_stun(const char *message)
{
    if (active)
        udp_stun_stop(active);
    stun_active = 0;
    snprintf(result.stun, sizeof result.stun, "%s", message);
}

static void dns_poll(Uint64 elapsed, int connected)
{
    uint32_t ip;
    uint16_t port;
    if (stun_active) {
        if (udp_stun_result(active, &ip, &port))
            stop_stun("STUN answered");
        else if (connected)
            stop_stun("Peer connected");
        else if (elapsed >= STUN_MS)
            stop_stun("STUN timed out: try LAN/VPN");
    }
    if (result.resolving && elapsed >= LOOKUP_MS) {
        result.resolving = 0;
        result.failed = 1;
    }
    for (size_t i = 0; i < SDL_arraysize(lookups); i++) {
        Lookup *j = &lookups[i];
        if (!j->thread || SDL_GetThreadState(j->thread) != SDL_THREAD_COMPLETE)
            continue;
        SDL_WaitThread(j->thread, NULL);
        j->thread = NULL;
        if (j->generation != generation)
            continue;
        if (result.resolving) {
            result.resolving = 0;
            result.failed = j->error != 0;
            if (!result.failed)
                udp_set_peer(active, j->address);
        } else if (stun_active && !j->error && (j->fallback || !have_target)) {
            have_target = 1;
            udp_stun_start(active, j->address);
        }
    }
    if (!stun_active)
        return;
    if (!fallback_started && elapsed >= FALLBACK_MS) {
        fallback_started = 1;
        lookup(UDP_STUN_FALLBACK, 3478, 1);
    }
    udp_stun_poll(active);
}

/* miniupnpc keeps one mapping. Serialize probe/map/renew/delete even across
 * Leave -> Host. A late successful map must be removed before the next one. */
enum Operation { NONE, MAP, PROBE, RENEW, DROP };
static struct {
    SDL_Thread *thread;
    SDL_AtomicInt cancelled;
    enum Operation op;
    int port, rc, permanent;
    char ip[40], text[160];
} router;
static enum Operation pending;
static int host_port, mapped, cleanup;
static Uint64 renew_at, expires, cleanup_retry;

static int cancelled(void) { return SDL_GetAtomicInt(&router.cancelled); }

static int SDLCALL router_worker(void *unused)
{
    (void)unused;
    switch (router.op) {
    case MAP:
        router.rc = upnp_map(router.port, router.ip, sizeof router.ip, router.text, sizeof router.text, cancelled);
        router.permanent = upnp_permanent();
        break;
    case PROBE:
        router.rc = upnp_probe(router.ip, sizeof router.ip, router.text, sizeof router.text);
        break;
    case RENEW:
        router.rc = upnp_renew();
        break;
    case DROP:
        router.rc = upnp_unmap();
        break;
    default:
        break;
    }
    return 0;
}

static void router_done(Uint64 now)
{
    SDL_WaitThread(router.thread, NULL);
    router.thread = NULL;
    if (router.op == DROP) {
        if (router.rc)
            SDL_Log("UPnP: router did not confirm removal (error %d). Check the router mapping.", router.rc);
        cleanup = 0;
        return;
    }
    if (cancelled()) {
        if (router.op == MAP && !router.rc)
            cleanup = 1;
        return;
    }
    if (router.op == PROBE) {
        SDL_Log("connection test: %s", router.text);
        snprintf(result.router, sizeof result.router, "%s", router.rc ? "UPnP gateway found" :
                 strstr(router.text, "CGNAT") ? "Possible double NAT or CGNAT" :
                 "No UPnP gateway found");
        return;
    }
    if (router.op == MAP) {
        snprintf(result.router, sizeof result.router, "%s", router.text);
        if (router.rc)
            return;
        mapped = 1;
        if (router.permanent) {
            snprintf(result.public_ip, sizeof result.public_ip, "%s", router.ip);
            return;
        }
    }
    if (router.rc) {
        SDL_Log("UPnP: renewal failed (%d), retrying in 60 s", router.rc);
        snprintf(result.router, sizeof result.router, "UPnP retry in 60 s");
        renew_at = now + 60000;
    } else {
        expires = now + UPNP_LEASE_SECONDS * 1000ULL;
        renew_at = expires - 600000; /* ten minutes before expiry */
        snprintf(result.public_ip, sizeof result.public_ip, "%s", router.ip);
        if (router.op == RENEW)
            snprintf(result.router, sizeof result.router, "UPnP: UDP %d renewed", host_port);
    }
}

static void router_poll(Uint64 now)
{
    if (now - started >= ROUTER_MS && (pending || (router.thread &&
        (router.op == MAP || router.op == PROBE) && !cancelled()))) {
        pending = NONE;
        if (router.thread && router.op != DROP)
            SDL_SetAtomicInt(&router.cancelled, 1);
        snprintf(result.router, sizeof result.router, "UPnP timeout. Try LAN/VPN");
    }
    if (router.thread && SDL_GetThreadState(router.thread) == SDL_THREAD_COMPLETE)
        router_done(now);
    if (expires && now >= expires) {
        expires = 0;
        result.public_ip[0] = 0;
        snprintf(result.router, sizeof result.router, "UPnP lease expired. Retrying");
    }
    if (router.thread || (cleanup && now < cleanup_retry))
        return;
    router.op = cleanup ? DROP : pending ? pending : renew_at && now >= renew_at ? RENEW : NONE;
    if (!router.op)
        return;
    router.port = host_port;
    SDL_SetAtomicInt(&router.cancelled, 0);
    router.thread = SDL_CreateThread(router_worker, "net-router", NULL);
    if (!router.thread) {
        snprintf(result.router, sizeof result.router, "UPnP worker unavailable");
        SDL_Log("%s: %s", result.router, SDL_GetError());
        if (router.op == RENEW)
            renew_at = now + 60000;
        if (router.op == DROP) {
            cleanup_retry = now + 1000;
            return;
        }
    }
    if (router.op == MAP || router.op == PROBE)
        pending = NONE;
}

void discovery_cancel(void)
{
    if (active)
        udp_stun_stop(active);
    active = NULL;
    generation++;
    have_target = stun_active = result.resolving = 0;
    if (router.thread && router.op != DROP)
        SDL_SetAtomicInt(&router.cancelled, 1);
    if (mapped)
        cleanup = 1;
    mapped = 0;
    pending = NONE;
    expires = renew_at = 0;
}

const Discovery *discovery_start(Udp *socket, enum DiscoveryMode kind, const char *name, int port)
{
    discovery_cancel();
    memset(&result, 0, sizeof result);
    started = SDL_GetTicks();
    active = socket;
    host_port = port;
    if (kind == DISC_DIRECT) {
        result.resolving = lookup(name, port, 0);
        result.failed = !result.resolving;
    } else {
        if (kind == DISC_HOST || kind == DISC_CHECK) {
            pending = kind == DISC_HOST ? MAP : PROBE;
            snprintf(result.router, sizeof result.router, "Checking UPnP...");
        }
        fallback_started = !strcmp(name, UDP_STUN_FALLBACK);
        if (!*name)
            stop_stun("STUN is off");
        else if (!lookup(name, 3478, 0))
            stop_stun("STUN lookup unavailable");
        else {
            stun_active = 1;
            snprintf(result.stun, sizeof result.stun, "Checking STUN...");
        }
    }
    return &result;
}

void discovery_poll(int connected, uint64_t now)
{
    dns_poll(now - started, connected);
    router_poll(now);
    result.checking = stun_active || pending != NONE ||
                      (router.thread && router.op == PROBE && !cancelled());
}

void discovery_shutdown(void)
{
    discovery_cancel();
    if (router.thread)
        router_done(SDL_GetTicks());
    if (cleanup && upnp_unmap())
        SDL_Log("UPnP: router did not confirm removal at shutdown");
    cleanup = 0;
    for (size_t i = 0; i < SDL_arraysize(lookups); i++)
        if (lookups[i].thread) {
            SDL_WaitThread(lookups[i].thread, NULL);
            lookups[i].thread = NULL;
        }
}
