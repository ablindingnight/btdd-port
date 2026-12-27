/* UPnP-IGD port mapping (see upnp.h), through miniupnpc. */
#include "upnp.h"
#include <miniupnpc.h>
#include <upnpcommands.h>
#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#include <winsock2.h>
#endif

static struct UPNPUrls urls;
static struct IGDdatas data;
static int have_urls, mapped_port, permanent;
static char mapped_lan[64];

int upnp_permanent(void) { return permanent; }

static int request_lease(int port, const char *lan, int forever)
{
    char p[8], duration[16];
    snprintf(p, sizeof p, "%d", port);
    snprintf(duration, sizeof duration, "%d", forever ? 0 : UPNP_LEASE_SECONDS);
    return UPNP_AddPortMapping(urls.controlURL, data.first.servicetype, p, p, lan, "Battletoads-DD port",
                               "UDP", NULL, duration);
}

int upnp_renew(void)
{
    if (!mapped_port || permanent)
        return -1;
    return request_lease(mapped_port, mapped_lan, 0);
}

/* miniupnpc UPNP_GetValidIGD results 2-4 in plain words */
static const char *igd_text(int r)
{
    switch (r) {
    case 2: return "the router has no public address itself (two routers in a row, or the provider's CGNAT)";
    case 3: return "the router says it is not connected to the internet";
    case 4: return "only other UPnP devices answered (TV, media box), not the router";
    default: return "no usable internet gateway";
    }
}

/* miniupnpc uses sockets: on Windows they need WSAStartup first (the game's UDP socket usually did it already) */
static void net_up(void)
{
#ifdef _WIN32
    static int done;
    WSADATA w;
    if (!done && WSAStartup(MAKEWORD(2, 2), &w) == 0)
        done = 1;
#endif
}


int upnp_map(int port, char *ext_ip, size_t ext_len, char *status, size_t status_len, int (*cancelled)(void))
{
    struct UPNPDev *devs;
    char lan[64] = "", wan[64] = "", ext[40] = "";
    int err = 0, r;
    ext_ip[0] = 0;
    if (port <= 0 || port > 65535) {
        snprintf(status, status_len, "UPnP: invalid port %d", port);
        return -1;
    }
    net_up();
    devs = upnpDiscover(2000, NULL, NULL, 0, 0, 2, &err);
    if (!devs) {
        snprintf(status, status_len, "UPnP: no router answered");
        return -1;
    }
#if defined(MINIUPNPC_API_VERSION) && MINIUPNPC_API_VERSION >= 18
    r = UPNP_GetValidIGD(devs, &urls, &data, lan, sizeof lan, wan, sizeof wan);
#else
    (void)wan;
    r = UPNP_GetValidIGD(devs, &urls, &data, lan, sizeof lan);
#endif
    freeUPNPDevlist(devs);
    if (r <= 0) {
        snprintf(status, status_len, "UPnP: no usable gateway");
        return -1;
    }
    have_urls = 1;
    if (r != 1) { /* found a device, but not a connected internet gateway */
        snprintf(status, status_len, "%s", r == 2 ? "Possible double NAT or CGNAT" : "UPnP: no connected gateway");
        upnp_unmap();
        return -1;
    }
    if (cancelled()) {
        upnp_unmap();
        return -1;
    }
    r = request_lease(port, lan, 0);
    if (r == 725 && !cancelled()) { /* OnlyPermanentLeasesSupported */
        r = request_lease(port, lan, 1);
        permanent = r == UPNPCOMMAND_SUCCESS;
    }
    if (r != UPNPCOMMAND_SUCCESS) {
        snprintf(status, status_len, "UPnP mapping failed (%d)", r);
        upnp_unmap();
        return -1;
    }
    mapped_port = port;
    snprintf(mapped_lan, sizeof mapped_lan, "%s", lan);
    if (UPNP_GetExternalIPAddress(urls.controlURL, data.first.servicetype, ext) == UPNPCOMMAND_SUCCESS && ext[0])
        snprintf(ext_ip, ext_len, "%s", ext);
    snprintf(status, status_len, "UPnP: UDP %d %s", port, permanent ? "permanent" : "auto-renew");
    return 0;
}

int upnp_unmap(void)
{
    int result = 0;
    if (have_urls && mapped_port) {
        char portstr[8];
        snprintf(portstr, sizeof portstr, "%d", mapped_port);
        result = UPNP_DeletePortMapping(urls.controlURL, data.first.servicetype, portstr, "UDP", NULL);
    }
    mapped_port = 0;
    if (have_urls)
        FreeUPNPUrls(&urls);
    have_urls = permanent = 0;
    return result;
}

int upnp_probe(char *ext_ip, size_t ext_len, char *status, size_t status_len)
{
    struct UPNPDev *devs;
    struct UPNPUrls u;
    struct IGDdatas d;
    char lan[64] = "", wan[64] = "", ext[40] = "";
    int err = 0, r;
    ext_ip[0] = 0;
    net_up();
    devs = upnpDiscover(2000, NULL, NULL, 0, 0, 2, &err);
    if (!devs) {
        snprintf(status, status_len, "router supports UPnP: no answer (UPnP is off or not supported)");
        return 0;
    }
    memset(&u, 0, sizeof u);
#if defined(MINIUPNPC_API_VERSION) && MINIUPNPC_API_VERSION >= 18
    r = UPNP_GetValidIGD(devs, &u, &d, lan, sizeof lan, wan, sizeof wan);
#else
    (void)wan;
    r = UPNP_GetValidIGD(devs, &u, &d, lan, sizeof lan);
#endif
    freeUPNPDevlist(devs);
    if (r <= 0) {
        snprintf(status, status_len, "router supports UPnP: no (a UPnP device answered, but no internet gateway)");
        return 0;
    }
    if (r == 1 && UPNP_GetExternalIPAddress(u.controlURL, d.first.servicetype, ext) == UPNPCOMMAND_SUCCESS && ext[0])
        snprintf(ext_ip, ext_len, "%s", ext);
    if (r == 1)
        snprintf(status, status_len, "router supports UPnP: yes (this PC %s, public IP %s)", lan, ext[0] ? ext : "not given");
    else
        snprintf(status, status_len, "router supports UPnP: no (%s)", igd_text(r));
    FreeUPNPUrls(&u);
    return r == 1;
}
