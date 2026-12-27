/* UPnP-IGD port mapping for hosting an online game (M13): asks the router to forward a UDP port to this PC, so the
 * host needs no manual port forwarding. Uses miniupnpc (BSD licence, fetched by CMake). Optional: routers often have
 * UPnP off, then hosting falls back to the join code (hole punching) or a VPN. */
#ifndef BTDD_UPNP_H
#define BTDD_UPNP_H
#include <stddef.h>

/* Calls are serialized on the router worker. A mapping is renewed on
 * the same gateway, without rediscovery or dropping the existing lease. */
#define UPNP_LEASE_SECONDS 3600
int upnp_map(int port, char *ext_ip, size_t ext_len, char *status, size_t status_len, int (*cancelled)(void));
int upnp_permanent(void);
int upnp_renew(void);
int upnp_unmap(void); /* zero on success, router error otherwise */
/* Read-only check: is there a UPnP internet gateway, and what is its public IP? Changes nothing on the router.
 * Returns 1 if a connected gateway answered (ext_ip filled when it told us), 0 if not; `status` in plain words. */
int upnp_probe(char *ext_ip, size_t ext_len, char *status, size_t status_len);

#endif
