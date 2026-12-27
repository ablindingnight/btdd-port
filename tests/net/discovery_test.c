/* Offline test. Real SDL worker threads and production lease/discovery code.
 * Fake DNS, UDP and miniupnpc boundary. No router or external service used. */
#include "platform/discovery.h"
#include "platform/upnp.h"
#include <SDL3/SDL.h>
#include <miniupnpc.h>
#include <upnpcommands.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #x); exit(1); } } while (0)

static SDL_ThreadID main_id;
static SDL_AtomicInt dns_hold, router_hold, added, deleted, permanent, add_error, in_add;
static uint64_t offset;
struct Udp { int peers, requests, polls, answer; } sock;

static void pump(void) { discovery_poll(0, SDL_GetTicks() + offset); }
#define UNTIL(condition) do { \
    Uint64 end = SDL_GetTicks() + 3000; \
    do { pump(); SDL_Delay(1); CHECK(SDL_GetTicks() < end); } while (!(condition)); \
} while (0)

static void wait_gate(SDL_AtomicInt *gate)
{
    Uint64 end = SDL_GetTicks() + 3000;
    CHECK(SDL_GetCurrentThreadID() != main_id);
    while (SDL_GetAtomicInt(gate)) {
        CHECK(SDL_GetTicks() < end);
        SDL_Delay(1);
    }
}

int udp_resolve(const char *name, int port, UdpAddress *out)
{
    CHECK(SDL_GetCurrentThreadID() != main_id);
    if (!strcmp(name, "delayed"))
        wait_gate(&dns_hold);
    out->port = (uint16_t)port;
    out->ip = !strcmp(name, UDP_STUN_FALLBACK) ? 2 : 1;
    return !strcmp(name, "unknown") ? -1 : 0;
}
void udp_set_peer(Udp *u, UdpAddress a)
{
    CHECK(SDL_GetCurrentThreadID() == main_id && a.port == 7845);
    u->peers++;
}
void udp_stun_start(Udp *u, UdpAddress a)
{
    CHECK(SDL_GetCurrentThreadID() == main_id);
    u->requests = (int)a.ip;
}
void udp_stun_stop(Udp *u) { CHECK(u == &sock && SDL_GetCurrentThreadID() == main_id); }
void udp_stun_poll(Udp *u) { u->polls++; }
int udp_stun_result(const Udp *u, uint32_t *ip, uint16_t *port)
{
    (void)ip;
    (void)port;
    return u->answer;
}

struct UPNPDev *upnpDiscover(int delay, const char *iface, const char *path, int port, int ipv6,
                             unsigned char ttl, int *err)
{
    (void)delay; (void)iface; (void)path; (void)port; (void)ipv6; (void)ttl; (void)err;
    CHECK(SDL_GetCurrentThreadID() != main_id);
    return calloc(1, sizeof(struct UPNPDev) + 1);
}
void freeUPNPDevlist(struct UPNPDev *d) { free(d); }
void FreeUPNPUrls(struct UPNPUrls *u) { (void)u; }
int UPNP_GetValidIGD(struct UPNPDev *dev, struct UPNPUrls *urls, struct IGDdatas *data,
                     char *lan, int n, char *wan, int m)
{
    (void)dev; (void)urls; (void)data; (void)wan; (void)m;
    snprintf(lan, (size_t)n, "192.0.2.1");
    return 1;
}
int UPNP_GetExternalIPAddress(const char *url, const char *service, char *ip)
{
    (void)url; (void)service;
    strcpy(ip, "203.0.113.7");
    return 0;
}
int UPNP_AddPortMapping(const char *url, const char *service, const char *ext, const char *in,
                        const char *lan, const char *desc, const char *proto, const char *remote, const char *lease)
{
    (void)url; (void)service; (void)desc; (void)remote;
    CHECK(!strcmp(ext, in) && !strcmp(ext, "7845") && !strcmp(lan, "192.0.2.1") && !strcmp(proto, "UDP"));
    SDL_AddAtomicInt(&added, 1);
    SDL_SetAtomicInt(&in_add, 1);
    wait_gate(&router_hold);
    if (!strcmp(lease, "0")) {
        SDL_AddAtomicInt(&permanent, 1);
        return 0;
    }
    CHECK(!strcmp(lease, "3600"));
    return SDL_GetAtomicInt(&add_error);
}
int UPNP_DeletePortMapping(const char *url, const char *service, const char *port, const char *proto, const char *remote)
{
    (void)url; (void)service; (void)remote;
    CHECK(!strcmp(port, "7845") && !strcmp(proto, "UDP"));
    SDL_AddAtomicInt(&deleted, 1);
    return 0;
}

int main(void)
{
    const Discovery *d;
    int polls, count;
    CHECK(SDL_Init(0));
    main_id = SDL_GetCurrentThreadID();
    SDL_SetAtomicInt(&dns_hold, 1);
    d = discovery_start(&sock, DISC_DIRECT, "delayed", 7845);
    offset = 11000;
    pump();
    CHECK(d->failed && !sock.peers);
    offset = 0;
    d = discovery_start(&sock, DISC_DIRECT, "ok", 7845);
    UNTIL(!d->resolving);
    CHECK(!d->failed && sock.peers == 1);
    SDL_SetAtomicInt(&dns_hold, 0);
    d = discovery_start(&sock, DISC_DIRECT, "unknown", 7845);
    UNTIL(!d->resolving);
    CHECK(d->failed && sock.peers == 1);
    puts("PASS direct DNS timeout, retry and failure");

    d = discovery_start(&sock, DISC_CHECK, "first", 0);
    UNTIL(sock.requests == 1 && strstr(d->router, "found"));
    CHECK(!SDL_GetAtomicInt(&added));
    offset = 1600;
    UNTIL(sock.requests == 2);
    offset = 8100;
    pump();
    polls = sock.polls;
    pump();
    CHECK(strstr(d->stun, "timed out") && polls == sock.polls);
    offset = 0;
    sock.requests = 0;
    d = discovery_start(&sock, DISC_CODE, "first", 0);
    UNTIL(sock.requests == 1);
    discovery_poll(1, SDL_GetTicks());
    polls = sock.polls;
    pump();
    CHECK(strstr(d->stun, "connected") && polls == sock.polls);
    sock.answer = 1;
    d = discovery_start(&sock, DISC_CODE, "first", 0);
    pump();
    CHECK(strstr(d->stun, "answered"));
    puts("PASS read-only probe, STUN fallback, deadline and early stops");

    d = discovery_start(&sock, DISC_HOST, "", 7845);
    UNTIL(d->public_ip[0]);
    CHECK(SDL_GetAtomicInt(&added) == 1 && !SDL_GetAtomicInt(&permanent));
    offset = 3001000;
    UNTIL(strstr(d->router, "renewed"));
    CHECK(SDL_GetAtomicInt(&added) == 2 && !SDL_GetAtomicInt(&deleted));
    SDL_SetAtomicInt(&add_error, 718);
    offset += 3001000;
    UNTIL(strstr(d->router, "retry"));
    CHECK(d->public_ip[0] && !SDL_GetAtomicInt(&permanent));
    offset += 601000;
    pump();
    CHECK(!d->public_ip[0]);
    SDL_SetAtomicInt(&add_error, 0);
    offset += 61000;
    UNTIL(d->public_ip[0]);
    discovery_cancel();
    UNTIL(SDL_GetAtomicInt(&deleted) == 1);
    puts("PASS finite lease renewal, failure, expiry, recovery and removal");

    offset = 0;
    SDL_SetAtomicInt(&add_error, 718);
    d = discovery_start(&sock, DISC_HOST, "", 7845);
    UNTIL(strstr(d->router, "718"));
    CHECK(!SDL_GetAtomicInt(&permanent));
    SDL_SetAtomicInt(&add_error, 725);
    d = discovery_start(&sock, DISC_HOST, "", 7845);
    UNTIL(strstr(d->router, "permanent"));
    CHECK(SDL_GetAtomicInt(&permanent) == 1);
    count = SDL_GetAtomicInt(&added);
    offset = 4000000;
    pump();
    CHECK(count == SDL_GetAtomicInt(&added));
    discovery_cancel();
    UNTIL(SDL_GetAtomicInt(&deleted) == 2);
    puts("PASS only 725 permits permanent mapping");

    offset = 0;
    SDL_SetAtomicInt(&add_error, 0);
    SDL_SetAtomicInt(&in_add, 0);
    SDL_SetAtomicInt(&router_hold, 1);
    d = discovery_start(&sock, DISC_HOST, "", 7845);
    UNTIL(SDL_GetAtomicInt(&in_add));
    offset = 13000;
    pump();
    CHECK(strstr(d->router, "timeout"));
    offset = 0;
    d = discovery_start(&sock, DISC_HOST, "", 7845);
    SDL_SetAtomicInt(&router_hold, 0);
    UNTIL(d->public_ip[0]);
    CHECK(SDL_GetAtomicInt(&deleted) == 3 && sock.peers == 1);
    discovery_shutdown();
    CHECK(SDL_GetAtomicInt(&deleted) == 4);
    SDL_Quit();
    puts("PASS late map cleanup before rehost and shutdown");
    return 0;
}
