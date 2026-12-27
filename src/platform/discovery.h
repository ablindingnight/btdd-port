/* The main thread owns every socket. Workers receive only copies of inputs. */
#ifndef BTDD_DISCOVERY_H
#define BTDD_DISCOVERY_H
#include "udp.h"

enum DiscoveryMode { DISC_DIRECT, DISC_HOST, DISC_CODE, DISC_CHECK };
typedef struct Discovery {
    char router[160], public_ip[40], stun[96];
    int resolving, failed, checking;
} Discovery;

/* The caller owns socket until discovery_cancel. Poll even when offline so
 * a pending router cleanup can finish before the next host starts. */
const Discovery *discovery_start(Udp *socket, enum DiscoveryMode mode, const char *name, int port);
/* now is the monotonic SDL_GetTicks() value in milliseconds. */
void discovery_poll(int connected, uint64_t now);
void discovery_cancel(void);
void discovery_shutdown(void);
#endif
