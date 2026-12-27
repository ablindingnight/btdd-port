/* UDP transport for netplay (M13): non-blocking datagram socket.
 *  - Direct: the host listens on a port and locks onto the first peer whose packet carries the netplay magic; the
 *    guest sends to the address it was given.
 *  - Join code (no port forwarding): each side learns its public endpoint from a STUN server (udp_stun_*), the codes
 *    are exchanged by the players, each side adds the other's endpoints as candidates and sends to all of them (hole
 *    punching) until a packet from the peer arrives; then it locks onto that address. Works for most home NATs; not
 *    for symmetric NAT / carrier-grade NAT (then: UPnP on the host, a VPN, or later a relay). */
#ifndef BTDD_UDP_H
#define BTDD_UDP_H
#include "net/netplay.h"
#include <stddef.h>
#include <stdint.h>

typedef struct Udp Udp;

/* loopback = 1: listen on 127.0.0.1 only (tests on one PC; no firewall prompt) */
Udp *udp_host(int port, int loopback, char *err, size_t errlen);
/* DNS may block. Resolve a name off the game thread, then apply the value
 * on the socket owner thread. Open a socket before resolving (Winsock). */
typedef struct UdpAddress {
    uint32_t ip;
    uint16_t port;
} UdpAddress;
int udp_resolve(const char *host_port, int default_port, UdpAddress *out);
void udp_set_peer(Udp *u, UdpAddress peer);
/* A socket on an ephemeral port (0) or `port`, peer unknown, for the join-code path. */
Udp *udp_open(int port, int loopback, char *err, size_t errlen);
void udp_close(Udp *u);
NetTransport udp_transport(Udp *u);
int udp_peer_known(const Udp *u);
/* Host: forget the locked peer, so the next sender is accepted (waiting for player 2 again, or a retried join
 * from a new port). Candidates are kept. */
void udp_forget_peer(Udp *u);
const char *udp_peer_text(const Udp *u, char *buf, size_t len);

/* Candidate peer endpoints (host byte order); 0 if added. */
int udp_add_candidate(Udp *u, uint32_t ip, uint16_t port);
/* Sends a small punch packet to every candidate while no peer is locked (call every frame). */
void udp_punch(Udp *u);
#define UDP_STUN_FALLBACK "stun.cloudflare.com:3478"
/* Socket owner only. Polling never resolves names or waits for replies. */
void udp_stun_start(Udp *u, UdpAddress server);
void udp_stun_poll(Udp *u);
void udp_stun_stop(Udp *u);
int udp_stun_result(const Udp *u, uint32_t *ip, uint16_t *port); /* 1 when known */
/* This PC's LAN address and the socket's port (no packet is sent). */
int udp_local_endpoint(const Udp *u, uint32_t *ip, uint16_t *port);

#endif
