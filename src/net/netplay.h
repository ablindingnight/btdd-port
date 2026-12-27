/* M13: rollback netplay for two players (docs/M13_NETPLAY.md). GGPO's model, own code: only inputs are exchanged;
 * the remote input of a frame not received yet is predicted (repeat the last one); when the real one differs, the
 * state of that frame is restored and the frames since are re-simulated.
 *
 * Platform independent: no SDL, no sockets. The caller provides a transport (send/receive datagrams; real UDP in
 * src/platform/udp.c, or the simulated link of tools/nettest) and a frame runner (sets the pads and runs one frame;
 * `resim` tells it the frame is a re-simulation: no sound, no picture needed). */
#ifndef BTDD_NETPLAY_H
#define BTDD_NETPLAY_H
#include "nes/nes.h"
#include <stddef.h>
#include <stdint.h>

#define NET_PROTOCOL 2 /* 2: save states online (control block in every input packet) */
/* Shared packet-type IDs (wire byte 3 after 'B', 'N', NET_PROTOCOL) used by both netplay.c and udp.c. */
enum NetPacketType {
    NET_PK_HELLO = 1,
    NET_PK_ACCEPT = 2,
    NET_PK_REJECT = 3,
    NET_PK_INPUT = 4,
    NET_PK_CHECK = 5,
    NET_PK_STATE = 6,
    NET_PK_STATE_DONE = 7,
    NET_PK_BYE = 8,
    NET_PK_PUNCH = 9,
    NET_PK_LOAD_CHUNK = 10
};
#define NET_MAX_PACKET 1200
#define NET_INPUT_RING 128  /* frames of inputs kept */
#define NET_STATE_RING 16   /* frames of machine states kept (>= NET_MAX_ROLLBACK + 1) */
#define NET_MAX_ROLLBACK 8  /* furthest a peer runs ahead of the last confirmed remote input */
#define NET_SUMMARY 96

typedef struct NetTransport {
    void *ctx;
    int (*send)(void *ctx, const uint8_t *data, int len);   /* 0 on success */
    int (*recv)(void *ctx, uint8_t *buf, int cap);          /* bytes received, 0 = nothing pending */
    uint32_t (*now_ms)(void *ctx);                           /* a millisecond clock */
} NetTransport;

/* Save states online (docs/M13_NETPLAY.md "Save states online"): the caller's slot storage. The host uses its
 * normal slot files, the guest its online copies. Blobs are nes_state_size() bytes (nes_state_capture format). */
typedef struct NetSlots {
    void *ctx;
    int (*get)(void *ctx, int slot, uint8_t *blob);                         /* 0 = blob filled */
    int (*put)(void *ctx, int slot, const uint8_t *blob, uint32_t frame);   /* 0 = written */
    void (*loaded)(void *ctx, int slot, uint32_t frame); /* after a load: reset host-side things (sound, mods) */
} NetSlots;

/* event kinds (host -> guest) and the guest's progress on one (guest -> host) */
enum { NET_EV_NONE, NET_EV_SAVE, NET_EV_LOAD, NET_EV_GO, NET_EV_CANCEL };
enum { NET_ST_NONE, NET_ST_SEEN, NET_ST_NEED, NET_ST_READY, NET_ST_SAVED, NET_ST_SAVE_FAIL, NET_ST_LOADED,
       NET_ST_CANCELLED };
#define NET_LOAD_TIMEOUT_MS 10000 /* host: a load the guest is not ready for by then is cancelled */
#define NET_SAVE_TIMEOUT_MS 10000

typedef void (*NetRunFrame)(void *ctx, Nes *nes, uint8_t pad1, uint8_t pad2, int resim);
typedef void (*NetConfirmed)(void *ctx, uint32_t frame, const uint8_t *ram); /* RAM after a confirmed frame */

enum NetState { NET_IDLE, NET_HANDSHAKE, NET_RUNNING, NET_REJECTED, NET_DESYNC, NET_RESYNC,
                NET_GONE /* the other player quit, or nothing arrived for NET_TIMEOUT_MS */ };
#define NET_TIMEOUT_MS 6000

typedef struct NetStats {
    uint64_t rollbacks, resim_frames, stalls, sync_waits, packets_in, packets_out, bad_packets, rate_dropped;
    int last_rollback;     /* frames re-simulated by the last rollback */
    int ping_ms;           /* round trip, smoothed */
    int desync_frame;      /* -1 = none */
    uint32_t checks_ok;    /* RAM checksums compared equal */
    uint32_t resyncs;      /* completed resyncs */
    uint32_t saves, save_mismatches, loads, load_cancels, transfers; /* save states online */
    uint64_t load_waits;   /* display frames spent waiting at a load frame */
} NetStats;

typedef struct NetSession {
    int state;
    int local;                          /* 0 = host (player 1), 1 = guest (player 2) */
    int delay;                          /* input delay in frames (0-3) */
    uint8_t hash[20];                   /* session hash (ROM, build, settings) */
    char summary[NET_SUMMARY];          /* the same, readable */
    char peer_summary[NET_SUMMARY];
    char message[256];                  /* last status / error for the user */
    Nes *nes;
    NetTransport tr;
    NetRunFrame run;
    NetConfirmed confirmed;
    void *ctx;

    uint32_t frame;                     /* next frame to run */
    uint8_t in[2][NET_INPUT_RING];      /* inputs by frame (frame % ring) */
    uint32_t have[2];                   /* frames < have[p] have player p's real input */
    /* Local UI intent, never serialized or replayed by rollback. */
    uint32_t pending_start;
    int last_start;
    uint8_t used_remote[NET_INPUT_RING];/* the remote input each frame ran with */
    uint32_t rollback_from;             /* earliest frame to redo, or UINT32_MAX */
    uint32_t peer_ack;                  /* the peer has our inputs for frames < peer_ack */
    uint32_t peer_frame;                /* the peer's frame counter, last reported */
    uint32_t reported;                  /* confirmed frames reported so far */
    uint8_t *states;                    /* NET_STATE_RING blobs */
    size_t state_size;
    uint32_t my_crc[8], my_crc_frame[8], peer_crc[8], peer_crc_frame[8];
    uint32_t last_hello_ms, last_rx_ms, rate_window_ms, rate_count, last_idle_ms;
    uint32_t echo_ts;                   /* the peer's newest timestamp, echoed back */
    int peer_adv;                       /* the peer's frame advantage over us, as it sees it */
    uint32_t last_sync_wait;
    /* resync: the host's state of frame rs_frame, sent in chunks (host) / assembled (guest) */
    uint8_t *rs_buf, *rs_have;
    uint32_t rs_frame, rs_next, rs_got;
    int rs_active;
    /* save states online: the host's current event (guest: as received) and the guest's progress on it */
    NetSlots slots;
    uint16_t ev_seq;
    uint8_t ev_kind, ev_slot;
    uint32_t ev_frame, ev_crc;          /* the frame whose starting state is saved / loaded; CRC-32 of the blob */
    int ev_busy;                        /* host: the event is not finished (no new one yet) */
    int ev_saved;                       /* this side wrote the save */
    uint32_t ev_saved_crc, ev_start_ms;
    uint8_t ev_status;                  /* guest: its progress (NET_ST_*) */
    uint8_t peer_status;                /* host: the guest's progress on ev_seq */
    uint32_t peer_saved_crc;
    uint16_t req_id, req_seen, req_shown; /* guest: its request number / host: the last one handled */
    uint8_t req_kind, req_slot, req_result;
    uint8_t *ld_buf, *ld_have;          /* the state to load (host: from its slot; guest: own copy or received) */
    uint32_t ld_got, ld_next;
    int ld_ok;
    NetStats stats;
} NetSession;

/* summary: readable session settings (ROM SHA-1, build, PPU model, CPU path, logic mods); the hash is its SHA-1. */
int net_init(NetSession *s, Nes *nes, int local, int delay, const char *summary, NetTransport tr, NetRunFrame run,
             NetConfirmed confirmed, void *ctx);
void net_free(NetSession *s);
/* One completed local tap. Keep it until a new input slot can carry a rising edge.
 * Ordinary held buttons (including raw Start) are still sampled by net_tick. */
void net_queue_start(NetSession *s);
/* Call once per display frame with this frame's local pad bits. Returns 1 if a new frame was run, 0 if waiting
 * (handshake, stall, rejected). */
int net_tick(NetSession *s, uint8_t local_pad);
/* While the game is paused locally (menu open): keep receiving and sending acks/inputs so the other side does not
 * time out; no frame is run. */
void net_idle(NetSession *s);
/* Tells the other player we are leaving (a few goodbye packets); call before net_free. */
void net_leave(NetSession *s);
const char *net_status(const NetSession *s, char *buf, size_t len); /* one line for the overlay */
/* Host, after a desync: send our state of the last confirmed frame to the guest; both continue from there. The
 * state is the machine state only (RAM, CHR-RAM, registers), checked by the guest like a save state. */
int net_resync(NetSession *s);

/* Save states online. Either player may call these; the host schedules (a guest call is a request). Return 0 if
 * the request went out / the event started; s->message says what happens. */
void net_set_slots(NetSession *s, NetSlots slots);
int net_request_save(NetSession *s, int slot);
int net_request_load(NetSession *s, int slot);
int net_cancel_load(NetSession *s);
int net_loading(const NetSession *s); /* 1 while a load is pending (the game stops at its frame) */

uint32_t net_crc32(const uint8_t *p, size_t n);

#endif
