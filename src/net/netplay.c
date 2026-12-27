/* Rollback netplay (see netplay.h, docs/M13_NETPLAY.md). */
#include "netplay.h"
#include "nes/state.h"
#include "rom/sha1.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- packets (little-endian); every one starts with 'B' 'N', protocol, type (shared enum in netplay.h) ---- */
enum { PK_HELLO = NET_PK_HELLO, PK_ACCEPT = NET_PK_ACCEPT, PK_REJECT = NET_PK_REJECT, PK_INPUT = NET_PK_INPUT,
       PK_CHECK = NET_PK_CHECK, PK_STATE = NET_PK_STATE, PK_STATE_DONE = NET_PK_STATE_DONE, PK_BYE = NET_PK_BYE,
       PK_PUNCH = NET_PK_PUNCH, PK_LOAD_CHUNK = NET_PK_LOAD_CHUNK };
#define HDR 4
#define MAX_INPUTS_PER_PACKET 64
#define CTL_AT (HDR + 4 + 4 + 4 + 1 + 4 + 4 + 1) /* frame, ack, start, count, ts, echo, frame advantage */
#define CTL 20 /* save/load control block (see put_ctl) */
#define INPUT_FIXED (CTL_AT + CTL)
#define HELLO_SIZE (HDR + 20 + 1 + NET_SUMMARY)
#define ACCEPT_SIZE (HDR + 20 + 1)
#define REJECT_SIZE (HDR + NET_SUMMARY)
#define CHECK_SIZE (HDR + 4 + 4)
#define RATE_LIMIT 200 /* packets per second from the peer */
#define CHUNK 1024
#define STATE_FIXED (HDR + 4 + 4 + 4 + 4 + 2) /* frame, offset, total, layout fingerprint, length */
#define DONE_SIZE (HDR + 4)
#define LCHUNK_FIXED (HDR + 2 + 4 + 4 + 4 + 2) /* event, offset, total, layout fingerprint, length */
#define LCHUNKS_PER_TICK 2 /* with the inputs: ~180 packets/s, under the peer's RATE_LIMIT */

static uint16_t get16(const uint8_t *p)
{
    return (uint16_t)(p[0] | p[1] << 8);
}

static void put16(uint8_t *p, uint16_t v)
{
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
}

static void put32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}

static uint32_t get32(const uint8_t *p)
{
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

uint32_t net_crc32(const uint8_t *p, size_t n)
{
    uint32_t c = 0xFFFFFFFFu;
    size_t i;
    int k;
    for (i = 0; i < n; i++) {
        c ^= p[i];
        for (k = 0; k < 8; k++)
            c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1u)));
    }
    return ~c;
}

static void header(uint8_t *p, int type)
{
    p[0] = 'B';
    p[1] = 'N';
    p[2] = NET_PROTOCOL;
    p[3] = (uint8_t)type;
}

static void send_packet(NetSession *s, const uint8_t *p, int len)
{
    if (s->tr.send(s->tr.ctx, p, len) == 0)
        s->stats.packets_out++;
}

static uint32_t now(NetSession *s)
{
    return s->tr.now_ms(s->tr.ctx);
}

/* ---- setup ---- */

int net_init(NetSession *s, Nes *nes, int local, int delay, const char *summary, NetTransport tr, NetRunFrame run,
             NetConfirmed confirmed, void *ctx)
{
    memset(s, 0, sizeof *s);
    s->nes = nes;
    s->local = local ? 1 : 0;
    s->delay = delay < 0 ? 0 : delay > 3 ? 3 : delay;
    snprintf(s->summary, sizeof s->summary, "%s", summary);
    sha1((const uint8_t *)s->summary, strlen(s->summary), s->hash);
    s->tr = tr;
    s->run = run;
    s->confirmed = confirmed;
    s->ctx = ctx;
    s->state_size = nes_state_size();
    s->states = malloc(s->state_size * NET_STATE_RING);
    if (!s->states)
        return -1;
    s->rollback_from = UINT32_MAX;
    s->stats.desync_frame = -1;
    s->state = NET_HANDSHAKE;
    snprintf(s->message, sizeof s->message, s->local ? "connecting to the host..." : "waiting for player 2...");
    return 0;
}

void net_free(NetSession *s)
{
    free(s->states);
    free(s->rs_buf);
    free(s->rs_have);
    free(s->ld_buf);
    free(s->ld_have);
    s->states = s->rs_buf = s->rs_have = s->ld_buf = s->ld_have = NULL;
}

static void clear_checks(NetSession *s)
{
    memset(s->my_crc_frame, 0, sizeof s->my_crc_frame);
    memset(s->peer_crc_frame, 0, sizeof s->peer_crc_frame);
    s->stats.desync_frame = -1;
}

static void start_running(NetSession *s)
{
    int p;
    uint32_t f;
    s->state = NET_RUNNING;
    s->frame = 0;
    for (p = 0; p < 2; p++) { /* the first `delay` frames have no input on either side: both use 0 */
        for (f = 0; f < (uint32_t)s->delay; f++)
            s->in[p][f] = 0;
        s->have[p] = (uint32_t)s->delay;
    }
    s->peer_ack = 0;
    s->reported = 0;
    snprintf(s->message, sizeof s->message, "connected: %s, input delay %d", s->local ? "you are player 2" : "you are player 1",
             s->delay);
}

/* ---- save states online (docs/M13_NETPLAY.md "Save states online") ----
 * The host schedules every save/load as an event at frame F = its next input frame + 1, so the guest learns of it
 * before it can confirm frame F - 1. Each side saves the state at the start of F once frames < F are confirmed.
 * A load stops both sides at F; the guest reports ready (it holds the state with the event's CRC, received from the
 * host if needed); the host loads and marks the event GO; the guest loads on GO. Only the host cancels, before GO. */

static uint8_t *state_at(NetSession *s, uint32_t f);

static int load_pending(const NetSession *s)
{
    if (s->local == 0)
        return s->ev_busy && s->ev_kind == NET_EV_LOAD;
    return (s->ev_kind == NET_EV_LOAD || s->ev_kind == NET_EV_GO) && s->ev_status != NET_ST_LOADED &&
           s->ev_status != NET_ST_CANCELLED;
}

int net_loading(const NetSession *s)
{
    return s->state == NET_RUNNING && load_pending(s);
}

void net_set_slots(NetSession *s, NetSlots slots)
{
    s->slots = slots;
}

static int ensure_ld(NetSession *s)
{
    if (!s->ld_buf && !(s->ld_buf = malloc(s->state_size)))
        return -1;
    if (!s->ld_have && !(s->ld_have = calloc(s->state_size / CHUNK + 1, 1)))
        return -1;
    return 0;
}

static int slot_get(NetSession *s, int slot)
{
    return s->slots.get && ensure_ld(s) == 0 && s->slots.get(s->slots.ctx, slot, s->ld_buf) == 0 ? 0 : -1;
}

enum { REQ_SAVE = 1, REQ_LOAD = 2, REQ_CANCEL = 3 };
enum { RES_OK = 1, RES_EMPTY = 2, RES_BUSY = 3, RES_NOTHING = 4 };

/* host: start an event or refuse; `by` = the player who asked (0 host, 1 guest) */
static int handle_request(NetSession *s, int kind, int slot, int by)
{
    const char *who = by ? "Player 2" : "You";
    if (kind == REQ_CANCEL) {
        if (!s->ev_busy || s->ev_kind != NET_EV_LOAD)
            return RES_NOTHING;
        s->ev_kind = NET_EV_CANCEL;
        s->stats.load_cancels++;
        snprintf(s->message, sizeof s->message, "Load cancelled (%s pressed F7); the game goes on",
                 by ? "player 2" : "you");
        return RES_OK;
    }
    if (s->ev_busy || s->state != NET_RUNNING) {
        if (!by)
            snprintf(s->message, sizeof s->message, "Busy: a save or load is still in progress");
        return RES_BUSY;
    }
    if (kind == REQ_LOAD && slot_get(s, slot) != 0) {
        if (by)
            snprintf(s->message, sizeof s->message, "Player 2 asked to load slot %d: your slot %d is empty", slot, slot);
        else
            snprintf(s->message, sizeof s->message, "Slot %d is empty (nothing to load)", slot);
        return RES_EMPTY;
    }
    s->ev_seq = (uint16_t)(s->ev_seq == 0xFFFF ? 1 : s->ev_seq + 1);
    s->ev_kind = kind == REQ_SAVE ? NET_EV_SAVE : NET_EV_LOAD;
    s->ev_slot = (uint8_t)slot;
    s->ev_frame = s->have[0] + 1;
    s->ev_crc = kind == REQ_LOAD ? net_crc32(s->ld_buf, s->state_size) : 0;
    s->ev_busy = 1;
    s->ev_saved = 0;
    s->ev_start_ms = now(s);
    s->peer_status = NET_ST_NONE;
    s->ld_next = 0;
    if (kind == REQ_SAVE)
        snprintf(s->message, sizeof s->message, "%s: saving slot %d...", who, slot);
    else
        snprintf(s->message, sizeof s->message, "%s: loading slot %d... waiting for player 2 (F7: cancel)", who, slot);
    return RES_OK;
}

/* the control block in every input packet. Host: its event + the last guest request handled. Guest: its request
 * + its progress on the host's event. */
static void put_ctl(const NetSession *s, uint8_t *c)
{
    memset(c, 0, CTL);
    if (s->local == 0) {
        put16(c, s->ev_seq);
        c[2] = s->ev_kind;
        c[3] = s->ev_slot;
        put32(c + 4, s->ev_frame);
        put32(c + 8, s->ev_crc);
        put16(c + 12, s->req_seen);
        c[14] = s->req_result;
    } else {
        put16(c, s->req_id);
        c[2] = s->req_kind;
        c[3] = s->req_slot;
        put16(c + 12, s->ev_seq);
        c[14] = s->ev_status;
        put32(c + 16, s->ev_saved_crc);
    }
}

static void got_ctl(NetSession *s, const uint8_t *c)
{
    uint16_t a = get16(c), b = get16(c + 12);
    if (s->local == 0) { /* from the guest */
        if (a && a != s->req_seen && (uint16_t)(a - s->req_seen) < 0x8000 && c[2] >= REQ_SAVE && c[2] <= REQ_CANCEL &&
            c[3] < 100) {
            s->req_seen = a;
            s->req_result = (uint8_t)handle_request(s, c[2], c[3], 1);
        }
        if (b == s->ev_seq && s->ev_seq && c[14] > s->peer_status && c[14] <= NET_ST_CANCELLED) {
            s->peer_status = c[14];
            s->peer_saved_crc = get32(c + 16);
        }
        return;
    }
    /* from the host */
    if (a && a != s->ev_seq && (uint16_t)(a - s->ev_seq) < 0x8000 && c[2] >= NET_EV_SAVE && c[2] <= NET_EV_CANCEL &&
        c[3] < 100) { /* a new event */
        s->ev_seq = a;
        s->ev_kind = c[2];
        s->ev_slot = c[3];
        s->ev_frame = get32(c + 4);
        s->ev_crc = get32(c + 8);
        s->ev_saved = 0;
        s->ev_saved_crc = 0;
        s->ev_status = NET_ST_SEEN;
        s->ev_start_ms = now(s);
        if (s->ev_kind == NET_EV_SAVE) {
            if (s->reported > s->ev_frame) /* cannot happen (see above); refuse rather than save a wrong state */
                s->ev_status = NET_ST_SAVE_FAIL;
            snprintf(s->message, sizeof s->message, "Saving slot %d...", s->ev_slot);
        } else if (s->ev_kind == NET_EV_LOAD) {
            s->ld_ok = slot_get(s, s->ev_slot) == 0 && net_crc32(s->ld_buf, s->state_size) == s->ev_crc;
            if (!s->ld_ok && ensure_ld(s) == 0) { /* not here (or another state): the host sends it */
                memset(s->ld_have, 0, s->state_size / CHUNK + 1);
                s->ld_got = 0;
                s->ev_status = NET_ST_NEED;
            }
            snprintf(s->message, sizeof s->message, "Loading slot %d... waiting for player 1 (F7: cancel)", s->ev_slot);
        } else { /* GO for an event never seen cannot happen (the host waits for our "ready"); CANCEL: nothing to do */
            s->ev_kind = NET_EV_CANCEL;
            s->ev_status = NET_ST_CANCELLED;
        }
    } else if (a && a == s->ev_seq && s->ev_kind == NET_EV_LOAD && c[2] > s->ev_kind && c[2] <= NET_EV_CANCEL) {
        s->ev_kind = c[2]; /* LOAD -> GO or CANCEL */
    }
    if (b && b == s->req_id && b != s->req_shown && c[14]) {
        s->req_shown = b;
        if (c[14] == RES_EMPTY)
            snprintf(s->message, sizeof s->message, "Player 1's slot %d is empty (nothing to load)", s->req_slot);
        else if (c[14] == RES_BUSY)
            snprintf(s->message, sizeof s->message, "Busy: a save or load is still in progress");
    }
}

/* host: LCHUNKS_PER_TICK chunks of the state to load per call, cycling until the guest has it all */
static void send_load_chunks(NetSession *s)
{
    int k;
    for (k = 0; k < LCHUNKS_PER_TICK; k++) {
        uint8_t p[LCHUNK_FIXED + CHUNK];
        uint32_t off = s->ld_next * CHUNK, n;
        if (off >= s->state_size) {
            s->ld_next = 0;
            off = 0;
        }
        n = s->state_size - off < CHUNK ? (uint32_t)(s->state_size - off) : CHUNK;
        header(p, PK_LOAD_CHUNK);
        put16(p + HDR, s->ev_seq);
        put32(p + HDR + 2, off);
        put32(p + HDR + 6, (uint32_t)s->state_size);
        put32(p + HDR + 10, nes_state_fingerprint());
        put16(p + HDR + 14, (uint16_t)n);
        memcpy(p + LCHUNK_FIXED, s->ld_buf + off, n);
        send_packet(s, p, (int)(LCHUNK_FIXED + n));
        s->ld_next++;
    }
}

/* guest: a chunk of the state the host loads */
static void got_load_chunk(NetSession *s, const uint8_t *p, int len)
{
    uint32_t off, total, n;
    if (len < LCHUNK_FIXED || s->local != 1) {
        s->stats.bad_packets++;
        return;
    }
    off = get32(p + HDR + 2);
    total = get32(p + HDR + 6);
    n = get16(p + HDR + 14);
    if (total != s->state_size || get32(p + HDR + 10) != nes_state_fingerprint() || n == 0 || n > CHUNK ||
        (uint32_t)len != LCHUNK_FIXED + n || off % CHUNK || off > total || n > total - off) {
        s->stats.bad_packets++;
        return;
    }
    if (get16(p + HDR) != s->ev_seq || s->ev_kind != NET_EV_LOAD || s->ld_ok || !s->ld_have)
        return; /* an old event, or we have it already */
    if (!s->ld_have[off / CHUNK]) {
        memcpy(s->ld_buf + off, p + LCHUNK_FIXED, n);
        s->ld_have[off / CHUNK] = 1;
        s->ld_got += n;
    }
    if (s->ld_got == total) {
        if (net_crc32(s->ld_buf, s->state_size) == s->ev_crc &&
            nes_state_validate_blob(s->ld_buf) == NES_STATE_OK) {
            s->ld_ok = 1;
            s->stats.transfers++;
            if (s->slots.put) /* keep it as our online copy of the slot: next time no transfer */
                s->slots.put(s->slots.ctx, s->ev_slot, s->ld_buf, s->ev_frame);
        } else { /* damaged or invalid state: reject and start over */
            memset(s->ld_have, 0, s->state_size / CHUNK + 1);
            s->ld_got = 0;
        }
    }
}

/* both: the state at the start of frame `ev_frame` once frames before it are confirmed (from report_confirmed) */
static void save_point(NetSession *s)
{
    const uint8_t *blob;
    if (s->ev_kind != NET_EV_SAVE || s->ev_saved || s->reported != s->ev_frame ||
        (s->local == 0 ? !s->ev_busy : s->ev_status != NET_ST_SEEN))
        return;
    if (s->ev_frame == s->frame) {
        if (ensure_ld(s) != 0)
            return;
        nes_state_capture(s->nes, s->ld_buf);
        blob = s->ld_buf;
    } else {
        blob = state_at(s, s->ev_frame);
    }
    s->ev_saved = 1;
    s->ev_saved_crc = net_crc32(blob, s->state_size);
    if (s->slots.put && s->slots.put(s->slots.ctx, s->ev_slot, blob, s->ev_frame) == 0) {
        if (s->local == 1) {
            s->ev_status = NET_ST_SAVED;
            snprintf(s->message, sizeof s->message, "Saved slot %d (both players)", s->ev_slot);
        }
    } else {
        if (s->local == 1)
            s->ev_status = NET_ST_SAVE_FAIL;
        snprintf(s->message, sizeof s->message, "Slot %d could not be written here; the game goes on", s->ev_slot);
    }
}

static void apply_load(NetSession *s)
{
    nes_state_restore(s->nes, s->ld_buf);
    s->frame = s->ev_frame;
    s->reported = s->ev_frame;
    s->rollback_from = UINT32_MAX;
    s->stats.loads++;
    if (s->slots.loaded)
        s->slots.loaded(s->slots.ctx, s->ev_slot, s->ev_frame);
    snprintf(s->message, sizeof s->message, "Loaded slot %d", s->ev_slot);
}

/* both, once per tick (after report_confirmed); may_apply = 0 while idle (menu open): no load then */
static void ctl_tick(NetSession *s, int may_apply)
{
    uint32_t t = now(s);
    if (s->local == 0) {
        if (!s->ev_busy)
            return;
        switch (s->ev_kind) {
        case NET_EV_SAVE:
            if (s->ev_saved && (s->peer_status == NET_ST_SAVED || s->peer_status == NET_ST_SAVE_FAIL)) {
                s->ev_busy = 0;
                if (s->peer_status == NET_ST_SAVE_FAIL)
                    snprintf(s->message, sizeof s->message, "Slot %d saved here, but player 2 could not write it",
                             s->ev_slot);
                else if (s->peer_saved_crc != s->ev_saved_crc) {
                    s->stats.save_mismatches++;
                    snprintf(s->message, sizeof s->message, "Slot %d: the two saves differ (please report this)",
                             s->ev_slot);
                } else {
                    s->stats.saves++;
                    snprintf(s->message, sizeof s->message, "Saved slot %d (both players)", s->ev_slot);
                }
            } else if (t - s->ev_start_ms > NET_SAVE_TIMEOUT_MS) {
                s->ev_busy = 0;
                snprintf(s->message, sizeof s->message, "Slot %d: player 2 did not confirm the save", s->ev_slot);
            }
            break;
        case NET_EV_LOAD:
            if (s->peer_status == NET_ST_READY && may_apply && s->reported == s->ev_frame &&
                s->frame == s->ev_frame) {
                apply_load(s);
                s->ev_kind = NET_EV_GO;
            } else if (s->peer_status != NET_ST_READY && t - s->ev_start_ms > NET_LOAD_TIMEOUT_MS) {
                s->ev_kind = NET_EV_CANCEL;
                s->stats.load_cancels++;
                snprintf(s->message, sizeof s->message, "Load cancelled: player 2 did not get ready; the game goes on");
            } else if (s->peer_status == NET_ST_NEED) {
                send_load_chunks(s);
                snprintf(s->message, sizeof s->message, "Loading slot %d... sending it to player 2", s->ev_slot);
            }
            break;
        case NET_EV_GO:
            if (s->peer_status == NET_ST_LOADED)
                s->ev_busy = 0;
            break;
        case NET_EV_CANCEL:
            if (s->peer_status == NET_ST_CANCELLED)
                s->ev_busy = 0;
            break;
        default:
            s->ev_busy = 0;
            break;
        }
        return;
    }
    /* guest */
    if (s->ev_kind == NET_EV_LOAD) {
        if (s->ev_status == NET_ST_NEED && s->ld_ok)
            s->ev_status = NET_ST_SEEN;
        if (s->ev_status == NET_ST_NEED)
            snprintf(s->message, sizeof s->message, "Loading slot %d... receiving player 1's save (%d %%)", s->ev_slot,
                     (int)((uint64_t)s->ld_got * 10 / s->state_size) * 10); /* 10 % steps */
        else if (s->ev_status == NET_ST_SEEN && s->ld_ok && s->reported == s->ev_frame) {
            s->ev_status = NET_ST_READY;
            snprintf(s->message, sizeof s->message, "Loading slot %d... waiting for player 1", s->ev_slot);
        }
    } else if (s->ev_kind == NET_EV_GO && s->ev_status == NET_ST_READY && may_apply) {
        apply_load(s);
        s->ev_status = NET_ST_LOADED;
    } else if (s->ev_kind == NET_EV_CANCEL && s->ev_status != NET_ST_CANCELLED) {
        s->ev_status = NET_ST_CANCELLED;
        snprintf(s->message, sizeof s->message, "Load cancelled by player 1; the game goes on");
    }
}

static int request(NetSession *s, int kind, int slot)
{
    if (slot < 0 || slot > 99 || (s->state != NET_RUNNING && kind != REQ_CANCEL))
        return -1;
    if (s->local == 0)
        return handle_request(s, kind, slot, 0) == RES_OK ? 0 : -1;
    s->req_id = (uint16_t)(s->req_id == 0xFFFF ? 1 : s->req_id + 1);
    s->req_kind = (uint8_t)kind;
    s->req_slot = (uint8_t)slot;
    if (kind == REQ_SAVE)
        snprintf(s->message, sizeof s->message, "Saving slot %d...", slot);
    else if (kind == REQ_LOAD)
        snprintf(s->message, sizeof s->message, "Loading slot %d... waiting for player 1", slot);
    else
        snprintf(s->message, sizeof s->message, "Cancelling the load...");
    return 0;
}

int net_request_save(NetSession *s, int slot)
{
    return request(s, REQ_SAVE, slot);
}

int net_request_load(NetSession *s, int slot)
{
    return request(s, REQ_LOAD, slot);
}

int net_cancel_load(NetSession *s)
{
    if (!load_pending(s))
        return -1;
    return request(s, REQ_CANCEL, s->ev_slot);
}

/* ---- receiving ---- */

static void got_input(NetSession *s, const uint8_t *p, int len)
{
    int r = !s->local, count, i;
    uint32_t start, ack;
    if (len < INPUT_FIXED)
        goto bad;
    count = p[HDR + 12];
    if (count > MAX_INPUTS_PER_PACKET || len != INPUT_FIXED + count)
        goto bad;
    start = get32(p + HDR + 8);
    ack = get32(p + HDR + 4);
    /* plausibility: within a window of what we know */
    if (start > s->have[r] + NET_INPUT_RING / 2 || ack > s->have[s->local] || start + (uint32_t)count < start)
        goto bad;
    if (ack > s->peer_ack)
        s->peer_ack = ack;
    {
        uint32_t ts = get32(p + HDR + 13);
        if (ts && (!s->echo_ts || (int32_t)(ts - s->echo_ts) >= 0)) {
            s->peer_frame = get32(p + HDR);
            s->echo_ts = ts;
            s->peer_adv = (int8_t)p[HDR + 21];
        }
    }
    {
        uint32_t echoed = get32(p + HDR + 17), t = now(s);
        if (echoed && (uint32_t)(t - echoed) < 5000u) /* round trip, smoothed (wrap-safe) */
            s->stats.ping_ms = s->stats.ping_ms ? (s->stats.ping_ms * 7 + (int)(uint32_t)(t - echoed)) / 8
                                                : (int)(uint32_t)(t - echoed);
    }
    got_ctl(s, p + CTL_AT);
    for (i = 0; i < count; i++) {
        uint32_t f = start + (uint32_t)i;
        uint8_t v = p[INPUT_FIXED + i];
        if (f != s->have[r])
            continue; /* already have it, or a gap (the peer resends until acknowledged) */
        if (f >= s->frame + NET_INPUT_RING / 2)
            break;
        s->in[r][f % NET_INPUT_RING] = v;
        s->have[r]++;
        if (f < s->frame && s->used_remote[f % NET_INPUT_RING] != v && f < s->rollback_from)
            s->rollback_from = f; /* that frame ran with a wrong prediction */
    }
    return;
bad:
    s->stats.bad_packets++;
}

static void got_check(NetSession *s, const uint8_t *p, int len)
{
    uint32_t f, crc;
    int i;
    if (len != CHECK_SIZE) {
        s->stats.bad_packets++;
        return;
    }
    f = get32(p + HDR);
    crc = get32(p + HDR + 4);
    i = (int)((f / 30) % 8);
    s->peer_crc[i] = crc;
    s->peer_crc_frame[i] = f + 1; /* +1: 0 = empty */
    if (s->my_crc_frame[i] == f + 1) {
        if (s->my_crc[i] == crc)
            s->stats.checks_ok++;
        else if (s->stats.desync_frame < 0) {
            s->stats.desync_frame = (int)f;
            s->state = NET_DESYNC;
            snprintf(s->message, sizeof s->message, "DESYNC at frame %lu: the two games differ", (unsigned long)f);
        }
    }
}


static void send_done(NetSession *s, uint32_t f)
{
    uint8_t d[DONE_SIZE];
    header(d, PK_STATE_DONE);
    put32(d + HDR, f);
    send_packet(s, d, sizeof d);
}

/* guest: a chunk of the host's state */
static void got_state(NetSession *s, const uint8_t *p, int len)
{
    uint32_t f, off, total, fp;
    int n;
    if (len < STATE_FIXED || s->local != 1)
        goto bad;
    f = get32(p + HDR);
    off = get32(p + HDR + 4);
    total = get32(p + HDR + 8);
    fp = get32(p + HDR + 12);
    n = p[HDR + 16] | p[HDR + 17] << 8;
    if (total != s->state_size || fp != nes_state_fingerprint() || n <= 0 || n > CHUNK || len != STATE_FIXED + n ||
        off % CHUNK || off > total || (uint32_t)n > total - off)
        goto bad;
    if (!s->rs_buf && !(s->rs_buf = malloc(s->state_size)))
        return;
    if (!s->rs_have && !(s->rs_have = calloc(s->state_size / CHUNK + 1, 1)))
        return;
    if (!s->rs_active || s->rs_frame != f) { /* a new resync */
        s->rs_active = 1;
        s->rs_frame = f;
        s->rs_got = 0;
        memset(s->rs_have, 0, s->state_size / CHUNK + 1);
        s->state = NET_RESYNC;
    }
    if (!s->rs_have[off / CHUNK]) {
        memcpy(s->rs_buf + off, p + STATE_FIXED, (size_t)n);
        s->rs_have[off / CHUNK] = 1;
        s->rs_got += (uint32_t)n;
    }
    if (s->rs_got == total && s->state == NET_RESYNC) { /* complete: validate before restoring */
        if (nes_state_validate_blob(s->rs_buf) != NES_STATE_OK) {
            s->rs_active = 0;
            s->rs_got = 0;
            memset(s->rs_have, 0, s->state_size / CHUNK + 1);
            s->stats.bad_packets++;
            return;
        }
        nes_state_restore(s->nes, s->rs_buf);
        s->frame = f;
        s->reported = f;
        s->rollback_from = UINT32_MAX;
        if (s->have[s->local] < f)
            s->have[s->local] = f;
        if (s->have[!s->local] < f)
            s->have[!s->local] = f; /* never roll back into pre-resync frames */
        s->ev_busy = 0;
        s->ev_kind = NET_EV_NONE;
        s->ev_status = NET_ST_NONE;
        s->ev_saved = 0;
        if (s->slots.loaded)
            s->slots.loaded(s->slots.ctx, -1, f);
        clear_checks(s);
        s->state = NET_RUNNING;
        s->stats.resyncs++;
        snprintf(s->message, sizeof s->message, "resynced at frame %lu", (unsigned long)f);
        send_done(s, f);
    } else if (s->rs_got == total) { /* the host is still sending: confirm again */
        send_done(s, f);
    }
    return;
bad:
    s->stats.bad_packets++;
}

int net_resync(NetSession *s)
{
    if (s->local != 0 || (s->state != NET_DESYNC && s->state != NET_RUNNING))
        return -1;
    if (!s->rs_buf && !(s->rs_buf = malloc(s->state_size)))
        return -1;
    s->rs_frame = s->reported; /* the state at the start of this frame = after the last confirmed one */
    if (s->rs_frame == s->frame)
        nes_state_capture(s->nes, s->rs_buf);
    else
        memcpy(s->rs_buf, state_at(s, s->rs_frame), s->state_size);
    if (s->rs_frame != s->frame) { /* the host continues from that frame too */
        nes_state_restore(s->nes, s->rs_buf);
        s->frame = s->rs_frame;
        s->rollback_from = UINT32_MAX;
    }
    s->ev_busy = 0;
    s->ev_kind = NET_EV_NONE;
    s->ev_status = NET_ST_NONE;
    s->ev_saved = 0;
    if (s->slots.loaded)
        s->slots.loaded(s->slots.ctx, -1, s->rs_frame);
    s->rs_next = 0;
    s->rs_active = 1;
    s->state = NET_RESYNC;
    snprintf(s->message, sizeof s->message, "resyncing: sending our game to player 2...");
    return 0;
}

static void send_state_chunks(NetSession *s)
{
    int k;
    for (k = 0; k < LCHUNKS_PER_TICK; k++) { /* keep under peer's RATE_LIMIT (200 pkt/s) */
        uint8_t p[STATE_FIXED + CHUNK];
        uint32_t off = s->rs_next * CHUNK, n;
        if (off >= s->state_size) {
            s->rs_next = 0;
            off = 0;
        }
        n = s->state_size - off < CHUNK ? (uint32_t)(s->state_size - off) : CHUNK;
        header(p, PK_STATE);
        put32(p + HDR, s->rs_frame);
        put32(p + HDR + 4, off);
        put32(p + HDR + 8, (uint32_t)s->state_size);
        put32(p + HDR + 12, nes_state_fingerprint());
        p[HDR + 16] = (uint8_t)n;
        p[HDR + 17] = (uint8_t)(n >> 8);
        memcpy(p + STATE_FIXED, s->rs_buf + off, n);
        send_packet(s, p, (int)(STATE_FIXED + n));
        s->rs_next++;
    }
}

static void receive(NetSession *s)
{
    uint8_t p[NET_MAX_PACKET];
    int len;
    uint32_t t = now(s);
    while ((len = s->tr.recv(s->tr.ctx, p, sizeof p)) > 0) {
        if (t - s->rate_window_ms >= 1000) {
            s->rate_window_ms = t;
            s->rate_count = 0;
        }
        if (++s->rate_count > RATE_LIMIT) {
            s->stats.rate_dropped++;
            continue;
        }
        if (len < HDR || p[0] != 'B' || p[1] != 'N' || p[2] != NET_PROTOCOL) {
            s->stats.bad_packets++;
            continue;
        }
        s->stats.packets_in++;
        s->last_rx_ms = t;
        switch (p[3]) {
        case PK_HELLO: /* host side: the guest asks to join */
            if (len != HELLO_SIZE || s->local != 0) {
                s->stats.bad_packets++;
                break;
            }
            memcpy(s->peer_summary, p + HDR + 21, NET_SUMMARY);
            s->peer_summary[NET_SUMMARY - 1] = 0;
            if (memcmp(p + HDR, s->hash, 20) != 0) {
                uint8_t r[REJECT_SIZE];
                memset(r, 0, sizeof r);
                header(r, PK_REJECT);
                memcpy(r + HDR, s->summary, strlen(s->summary));
                send_packet(s, r, sizeof r);
                snprintf(s->message, sizeof s->message, "refused player 2: different settings (theirs: %.90s)",
                         s->peer_summary);
                break;
            }
            {
                uint8_t a[ACCEPT_SIZE];
                header(a, PK_ACCEPT);
                memcpy(a + HDR, s->hash, 20);
                a[HDR + 20] = (uint8_t)s->delay;
                send_packet(s, a, sizeof a);
            }
            if (s->state == NET_HANDSHAKE)
                start_running(s);
            break;
        case PK_ACCEPT: /* guest side */
            if (len != ACCEPT_SIZE || s->local != 1 || memcmp(p + HDR, s->hash, 20) != 0 || p[HDR + 20] > 3) {
                s->stats.bad_packets++;
                break;
            }
            if (s->state == NET_HANDSHAKE) {
                s->delay = p[HDR + 20]; /* the host's input delay */
                start_running(s);
            }
            break;
        case PK_REJECT:
            if (len != REJECT_SIZE || s->local != 1 || s->state != NET_HANDSHAKE) {
                s->stats.bad_packets++;
                break;
            }
            memcpy(s->peer_summary, p + HDR, NET_SUMMARY);
            s->peer_summary[NET_SUMMARY - 1] = 0;
            s->state = NET_REJECTED;
            snprintf(s->message, sizeof s->message, "the host refused: different settings. Host: %.95s / you: %.95s",
                     s->peer_summary, s->summary);
            break;
        case PK_INPUT:
            if (s->state == NET_RUNNING || s->state == NET_DESYNC || s->state == NET_RESYNC)
                got_input(s, p, len);
            break;
        case PK_CHECK:
            if (s->state == NET_RUNNING)
                got_check(s, p, len);
            break;
        case PK_STATE:
            if (s->state == NET_RUNNING || s->state == NET_DESYNC || s->state == NET_RESYNC)
                got_state(s, p, len);
            break;
        case PK_BYE: /* the other player closed the game or left the session */
            if (len != HDR) {
                s->stats.bad_packets++;
                break;
            }
            if (s->state == NET_RUNNING || s->state == NET_DESYNC || s->state == NET_RESYNC) {
                s->state = NET_GONE;
                snprintf(s->message, sizeof s->message, "player %d left the game (Esc / Hold Start: menu -> Leave)", 2 - s->local);
            }
            break;
        case PK_STATE_DONE: /* host: the guest has our state */
            if (len != DONE_SIZE || s->local != 0) {
                s->stats.bad_packets++;
                break;
            }
            if (s->state == NET_RESYNC && get32(p + HDR) == s->rs_frame) {
                s->state = NET_RUNNING;
                s->rs_active = 0;
                s->reported = s->rs_frame;
                clear_checks(s);
                s->stats.resyncs++;
                snprintf(s->message, sizeof s->message, "resynced at frame %lu", (unsigned long)s->rs_frame);
            }
            break;
        case PK_LOAD_CHUNK:
            if (s->state == NET_RUNNING)
                got_load_chunk(s, p, len);
            break;
        case PK_PUNCH: /* punch packet (hole punching, src/platform/udp.c): nothing to do */
            break;
        default:
            s->stats.bad_packets++;
            break;
        }
    }
}

/* ---- sending ---- */

static void send_inputs(NetSession *s)
{
    uint8_t p[INPUT_FIXED + MAX_INPUTS_PER_PACKET];
    int l = s->local, count;
    uint32_t start = s->peer_ack, i;
    if (s->have[l] - start > MAX_INPUTS_PER_PACKET)
        start = s->have[l] - MAX_INPUTS_PER_PACKET; /* the peer is far behind: newest inputs first */
    count = (int)(s->have[l] - start);
    header(p, PK_INPUT);
    put32(p + HDR, s->frame);
    put32(p + HDR + 4, s->have[!l]);
    put32(p + HDR + 8, start);
    p[HDR + 12] = (uint8_t)count;
    put32(p + HDR + 13, now(s) | 1); /* never 0 (0 = no timestamp) */
    put32(p + HDR + 17, s->echo_ts);
    {
        long adv = (long)s->frame - (long)s->peer_frame; /* how far ahead of the peer we seem to be */
        p[HDR + 21] = (uint8_t)(int8_t)(adv < -127 ? -127 : adv > 127 ? 127 : adv);
    }
    put_ctl(s, p + CTL_AT);
    for (i = 0; i < (uint32_t)count; i++)
        p[INPUT_FIXED + i] = s->in[l][(start + i) % NET_INPUT_RING];
    send_packet(s, p, INPUT_FIXED + count);
}

static void send_hello(NetSession *s)
{
    uint8_t p[HELLO_SIZE];
    memset(p, 0, sizeof p);
    header(p, PK_HELLO);
    memcpy(p + HDR, s->hash, 20);
    p[HDR + 20] = (uint8_t)s->delay;
    memcpy(p + HDR + 21, s->summary, strlen(s->summary));
    send_packet(s, p, sizeof p);
}

/* ---- frames ---- */

static uint8_t *state_at(NetSession *s, uint32_t f)
{
    return s->states + (size_t)(f % NET_STATE_RING) * s->state_size;
}

static uint8_t remote_input(NetSession *s, uint32_t f)
{
    int r = !s->local;
    if (f < s->have[r])
        return s->in[r][f % NET_INPUT_RING];
    return s->have[r] ? s->in[r][(s->have[r] - 1) % NET_INPUT_RING] : 0; /* prediction: repeat the last */
}

static void run_one(NetSession *s, uint32_t f, int resim)
{
    uint8_t loc = s->in[s->local][f % NET_INPUT_RING], rem = remote_input(s, f);
    nes_state_capture(s->nes, state_at(s, f));
    s->used_remote[f % NET_INPUT_RING] = rem;
    if (s->local == 0)
        s->run(s->ctx, s->nes, loc, rem, resim);
    else
        s->run(s->ctx, s->nes, rem, loc, resim);
}

static void rollback(NetSession *s)
{
    uint32_t f, from = s->rollback_from;
    s->rollback_from = UINT32_MAX;
    if (from >= s->frame)
        return;
    nes_state_restore(s->nes, state_at(s, from));
    for (f = from; f < s->frame; f++)
        run_one(s, f, 1);
    s->stats.rollbacks++;
    s->stats.resim_frames += s->frame - from;
    s->stats.last_rollback = (int)(s->frame - from);
}

static void report_confirmed(NetSession *s)
{
    uint32_t upto = s->have[!s->local] < s->frame ? s->have[!s->local] : s->frame;
    if (load_pending(s) && upto > s->ev_frame)
        upto = s->ev_frame; /* frames from F on are replaced by the load */
    for (;; s->reported++) {
        uint32_t f = s->reported;
        save_point(s); /* a save at frame F: the state at its start, now that frames < F are confirmed */
        if (f >= upto)
            break;
        const uint8_t *ram = f + 1 == s->frame ? s->nes->ram : nes_state_ram(state_at(s, f + 1));
        if (s->confirmed)
            s->confirmed(s->ctx, f, ram);
        if (f % 30 == 29) { /* RAM checksum every 30 confirmed frames */
            uint8_t p[CHECK_SIZE];
            uint32_t crc = net_crc32(ram, 0x800);
            int i = (int)((f / 30) % 8);
            s->my_crc[i] = crc;
            s->my_crc_frame[i] = f + 1;
            header(p, PK_CHECK);
            put32(p + HDR, f);
            put32(p + HDR + 4, crc);
            send_packet(s, p, sizeof p);
            if (s->peer_crc_frame[i] == f + 1) {
                if (s->peer_crc[i] == crc)
                    s->stats.checks_ok++;
                else if (s->stats.desync_frame < 0) {
                    s->stats.desync_frame = (int)f;
                    s->state = NET_DESYNC;
                    snprintf(s->message, sizeof s->message, "DESYNC at frame %lu: the two games differ", (unsigned long)f);
                }
            }
        }
    }
}

static int check_timeout(NetSession *s)
{
    if ((s->state == NET_RUNNING || s->state == NET_DESYNC || s->state == NET_RESYNC) &&
        now(s) - s->last_rx_ms > NET_TIMEOUT_MS) {
        s->state = NET_GONE;
        snprintf(s->message, sizeof s->message,
                 "lost the connection: nothing from player %d for %d s (Esc / Hold Start: menu -> Leave)", 2 - s->local,
                 NET_TIMEOUT_MS / 1000);
        return 1;
    }
    return 0;
}

void net_idle(NetSession *s)
{
    uint32_t t;
    receive(s);
    if (check_timeout(s))
        return;
    t = now(s);
    if (s->state == NET_HANDSHAKE) {
        if (s->local == 1 && t - s->last_hello_ms >= 250) {
            send_hello(s);
            s->last_hello_ms = t;
        }
        return;
    }
    if (s->state == NET_RESYNC) {
        if (s->local == 0 && t - s->last_idle_ms >= 20) {
            s->last_idle_ms = t;
            send_state_chunks(s);
        } else if (s->local == 1 && t - s->last_idle_ms >= 50) {
            s->last_idle_ms = t;
            send_inputs(s);
        }
        return;
    }
    if (s->state != NET_RUNNING && s->state != NET_DESYNC)
        return;
    if (s->state == NET_RUNNING)
        ctl_tick(s, 0);
    if (t - s->last_idle_ms >= 50) { /* inputs + acks, 20 per second, so the other side sees we are still here */
        s->last_idle_ms = t;
        send_inputs(s);
        if (s->state == NET_DESYNC && s->stats.desync_frame >= 0) {
            uint32_t df = (uint32_t)s->stats.desync_frame;
            int idx = (int)((df / 30) % 8);
            if (s->my_crc_frame[idx] == df + 1) {
                uint8_t p[CHECK_SIZE];
                header(p, PK_CHECK);
                put32(p + HDR, df);
                put32(p + HDR + 4, s->my_crc[idx]);
                send_packet(s, p, sizeof p);
            }
        }
    }
}

void net_leave(NetSession *s)
{
    uint8_t p[HDR];
    int i;
    if (s->state == NET_IDLE || s->state == NET_GONE || s->state == NET_REJECTED)
        return;
    header(p, PK_BYE);
    for (i = 0; i < 3; i++)
        send_packet(s, p, HDR);
    s->state = NET_GONE;
}

void net_queue_start(NetSession *s)
{
    if ((s->state == NET_RUNNING || s->state == NET_RESYNC || s->state == NET_DESYNC) &&
        s->pending_start != UINT32_MAX)
        ++s->pending_start;
}

int net_tick(NetSession *s, uint8_t local_pad)
{
    int l = s->local;
    receive(s);
    if (check_timeout(s))
        return 0;
    if (s->state == NET_HANDSHAKE) {
        uint32_t t = now(s);
        if (s->local == 1 && t - s->last_hello_ms >= 250) {
            send_hello(s);
            s->last_hello_ms = t;
        }
        return 0;
    }
    if (s->state == NET_RESYNC) {
        if (s->local == 0)
            send_state_chunks(s);
        send_inputs(s); /* keep the input stream (and its acks) going */
        return 0;
    }
    if (s->state != NET_RUNNING) {
        if (s->state == NET_DESYNC)
            send_inputs(s);
        return 0;
    }
    /* this display frame's local input is for frame `frame + delay` */
    if (s->have[l] <= s->frame + (uint32_t)s->delay && s->have[l] - s->peer_ack < NET_INPUT_RING / 2) {
        /* This write alone commits a local input. A tick may enqueue but not run a
         * frame, or receive a resync that advances have[] without writing a slot.
         * Preserve other buttons and separate taps by a committed Start-up frame. */
        if (s->pending_start && !s->last_start && !(local_pad & PAD_START)) {
            local_pad |= PAD_START;
            --s->pending_start;
        }
        s->last_start = (local_pad & PAD_START) != 0;
        s->in[l][s->have[l] % NET_INPUT_RING] = local_pad;
        s->have[l]++;
    }
    if (s->rollback_from != UINT32_MAX)
        rollback(s);
    report_confirmed(s);
    if (s->state != NET_RUNNING) {
        send_inputs(s);
        return 0;
    }
    ctl_tick(s, 1);
    send_inputs(s);
    if (load_pending(s) && s->frame >= s->ev_frame) { /* wait at the load frame (both sides) */
        s->stats.load_waits++;
        return 0;
    }
    /* advance, unless too far ahead of the remote input or the local input is not there yet */
    if (s->frame >= s->have[l] || s->frame >= s->have[!l] + NET_MAX_ROLLBACK) {
        s->stats.stalls++;
        return 0;
    }
    { /* time sync (GGPO's frame advantage): the side that runs ahead waits a display frame now and then */
        long mine = (long)s->frame - (long)s->peer_frame;
        if (s->frame % 10 == 0 && (mine - s->peer_adv) / 2 >= 1 && s->frame != s->last_sync_wait) {
            s->last_sync_wait = s->frame;
            s->stats.sync_waits++;
            return 0;
        }
    }
    run_one(s, s->frame, 0);
    s->frame++;
    report_confirmed(s);
    return 1;
}

const char *net_status(const NetSession *s, char *buf, size_t len)
{
    if (s->state == NET_RUNNING && (load_pending(s) || (s->local == 0 && s->ev_busy)))
        snprintf(buf, len, "%s", s->message);
    else if (s->state == NET_RUNNING)
        snprintf(buf, len, "P%d ping %d ms, rollback %d, delay %d", s->local + 1, s->stats.ping_ms, s->stats.last_rollback,
                 s->delay);
    else
        snprintf(buf, len, "%s", s->message);
    return buf;
}
