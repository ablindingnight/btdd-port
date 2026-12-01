/* The host's side of joining (M13), shared by btdd_play and tests/net/rejoin_test.c.
 *
 * The UDP socket locks onto the peer it hears from. While the host waits for player 2 it must not stay locked:
 * a join that failed (a punch packet, a refused or abandoned handshake) would otherwise keep the host deaf to the
 * retry, which comes from a new socket and port. And once a session is over (player 2 left or the connection
 * dropped), the host starts waiting again on the same socket, so the same join code keeps working. */
#ifndef BTDD_NETHOST_H
#define BTDD_NETHOST_H
#include "net/netplay.h"
#include "platform/udp.h"

#define NETHOST_REARM_MS 3000 /* how long "player 2 left" stays on screen before waiting again */

/* Call every tick on the host before net_tick / net_idle. Returns 1 when the caller should start a new session:
 * net_free, power the NES on, net_init on the same transport, then call nethost_rearmed. */
static inline int nethost_tick(NetSession *s, Udp *u, uint32_t now_ms, uint32_t *gone_ms)
{
    if (s->local != 0)
        return 0;
    if (s->state == NET_HANDSHAKE)
        udp_forget_peer(u); /* answer whoever talks now */
    if (s->state != NET_GONE) {
        *gone_ms = 0;
        return 0;
    }
    if (!*gone_ms)
        *gone_ms = now_ms ? now_ms : 1;
    return now_ms - *gone_ms >= NETHOST_REARM_MS;
}

static inline void nethost_rearmed(Udp *u, uint32_t *gone_ms)
{
    udp_forget_peer(u);
    *gone_ms = 0;
}

#endif
