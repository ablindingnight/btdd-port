/* nettest: two netplay peers in one process over a simulated link, playing a 2-player movie split between them
 * (pad 1 on the host, pad 2 on the guest). Pass: on both peers the RAM after every confirmed frame equals the solo
 * run's RAM for that frame, for the whole movie, and both finish.
 *
 *   nettest ROM MOVIE.fm2 [--ping MS] [--jitter MS] [--loss PCT] [--dup PCT] [--delay N] [--frames N] [--seed N]
 *                         [--ppu old|new] [--desync-at F] [--start-stall]
 *                         [--save-at A] [--load-at B] [--requester host|guest] [--offline-slot S]
 *                         [--cancel-load-at C] [--block-chunks]
 *
 * --desync-at F corrupts the guest's RAM once at frame F (player 1's lives): the RAM checksums must report the
 * desync, the host resyncs (sends its state), and from the resync frame on both peers must equal the solo run
 * again.
 *
 * Save states online (docs/M13_NETPLAY.md): --save-at A: the requester (default the guest) saves slot 1 when it reaches
 * frame A; --load-at B: it loads slot 1 at B (slot 2 with --offline-slot S: the host's slot 2 holds the solo run's
 * state at frame S from before the session, which the guest does not have, so it is transferred). --cancel-load-at
 * C: the host starts loading at C and cancels two ticks later. --block-chunks: the link drops every transfer packet,
 * so the host's load times out. The solo reference applies the saves and loads at the frames the session chose (a
 * cancelled load is not applied); both peers must equal it on every confirmed frame.
 *
 * The clock is virtual (one tick = one 60 Hz display frame), so runs are reproducible for a seed. */
#include "net/netplay.h"
#include "nes/nes.h"
#include "nes/state.h"
#include "rom/rom.h"
#include "runtime/fm2.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define QCAP 4096

typedef struct Datagram {
    uint32_t due;
    int len;
    uint8_t data[NET_MAX_PACKET];
} Datagram;

typedef struct Queue { /* packets in flight towards one peer */
    Datagram *q;
    int count;
} Queue;

typedef struct Link {
    Queue to[2];
    uint32_t now;
    int ping, jitter, loss, dup;
    uint64_t lost, dupd;
} Link;

typedef struct End {
    Link *link;
    int me;
} End;

static uint32_t rng = 12345;
static uint32_t rnd(void)
{
    rng = rng * 1103515245u + 12345u;
    return rng >> 8;
}

static void push(Link *l, int to, const uint8_t *d, int len)
{
    Queue *q = &l->to[to];
    Datagram *g;
    if (q->count == QCAP)
        return;
    g = &q->q[q->count++];
    g->due = l->now + (uint32_t)(l->ping / 2) + (l->jitter ? rnd() % (uint32_t)(l->jitter + 1) : 0);
    g->len = len;
    memcpy(g->data, d, (size_t)len);
}

static int block_chunks;
static uint64_t chunks_blocked;

static int t_send(void *ctx, const uint8_t *d, int len)
{
    End *e = ctx;
    Link *l = e->link;
    if (block_chunks && len > 4 && d[3] == 10) { /* PK_LOAD_CHUNK */
        chunks_blocked++;
        return 0;
    }
    if ((int)(rnd() % 100) < l->loss) {
        l->lost++;
        return 0;
    }
    push(l, !e->me, d, len);
    if ((int)(rnd() % 100) < l->dup) {
        l->dupd++;
        push(l, !e->me, d, len);
    }
    return 0;
}

static int t_recv(void *ctx, uint8_t *buf, int cap)
{
    End *e = ctx;
    Queue *q = &e->link->to[e->me];
    int i, best = -1;
    for (i = 0; i < q->count; i++) /* earliest due packet that has arrived (jitter reorders) */
        if (q->q[i].due <= e->link->now && (best < 0 || q->q[i].due < q->q[best].due))
            best = i;
    if (best < 0 || q->q[best].len > cap)
        return 0;
    i = q->q[best].len;
    memcpy(buf, q->q[best].data, (size_t)i);
    q->q[best] = q->q[--q->count];
    return i;
}

static uint32_t t_now(void *ctx)
{
    return ((End *)ctx)->link->now;
}

/* --desync-at: the guest's emulation differs once, at that frame, whether run for the first time or re-simulated
 * (like real non-determinism would; a one-off poke would be undone by the next rollback) */
static long desync_at = -1;
static uint64_t frame_base[2];
static int desyncs_injected;
static void *guest_ctx;   /* the guest's Peer */
static int guest_resynced; /* after a resync the host's state rules: no more injection */

static void run_frame(void *ctx, Nes *nes, uint8_t p1, uint8_t p2, int resim)
{
    int who = ctx == guest_ctx;
    (void)resim;
    nes_set_pads(nes, p1, p2);
    nes_run_frame(nes);
    if (who && !guest_resynced && desync_at >= 0 && (long)(nes->ppu.frame - frame_base[1]) == desync_at + 1) {
        nes->ram[0x11] ^= 0x06; /* player 1's lives */
        desyncs_injected++;
    }
}

#define SLOTS 4
typedef struct Peer {
    NetSession s;
    End end;
    long confirmed, bad, first_bad;
    uint32_t *crc;  /* per frame: RAM CRC after it (re-reports after a resync overwrite); then 1 = equal to solo */
    uint8_t *seen;  /* per frame: reported */
    uint8_t *slot[SLOTS]; /* save slots (host: its slot files; guest: its online copies) */
} Peer;

static long solo_frames;

static void on_confirmed(void *ctx, uint32_t f, const uint8_t *ram)
{
    Peer *p = ctx;
    if ((long)f >= solo_frames)
        return;
    p->confirmed = (long)f + 1;
    p->crc[f] = net_crc32(ram, 0x800);
    p->seen[f] = 1;
}

static int slot_get(void *ctx, int slot, uint8_t *blob)
{
    Peer *p = ctx;
    if (slot < 0 || slot >= SLOTS || !p->slot[slot])
        return -1;
    memcpy(blob, p->slot[slot], nes_state_size());
    return 0;
}

static int slot_put(void *ctx, int slot, const uint8_t *blob, uint32_t frame)
{
    Peer *p = ctx;
    (void)frame;
    if (slot < 0 || slot >= SLOTS || (!p->slot[slot] && !(p->slot[slot] = malloc(nes_state_size()))))
        return -1;
    memcpy(p->slot[slot], blob, nes_state_size());
    return 0;
}

typedef struct Event { /* as the host scheduled it */
    int kind, slot;    /* NET_EV_SAVE / NET_EV_LOAD; a load ends as GO (applied) or CANCEL */
    uint32_t frame;
} Event;

int main(int argc, char **argv)
{
    static Rom rom;
    static Nes solo_nes, nes[2];
    static Peer peer[2];
    static Link link;
    char hash[41], err[256], summary[NET_SUMMARY];
    const char *rom_path = NULL, *movie_path = NULL;
    Fm2 movie = {0};
    long frames = -1, ticks = 0, i;
    int delay = 1, k, model = -1;
    int start_stall = 0, checked[3] = {0};
    uint32_t tap_at[3] = {0};
    long resync_frame = 0;
    long save_at = -1, load_at = -1, offline_at = -1, cancel_at = -1, cancel_tick = -1;
    int requester = 1, saved_req = 0, load_req = 0, load_slot = 1, n_ev = 0, j;
    uint16_t ev_seen = 0;
    Event ev[16];
    uint8_t *solo_slot[SLOTS] = {0};

    for (i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--ping") && i + 1 < argc)
            link.ping = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--jitter") && i + 1 < argc)
            link.jitter = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--loss") && i + 1 < argc)
            link.loss = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--dup") && i + 1 < argc)
            link.dup = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--delay") && i + 1 < argc)
            delay = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--frames") && i + 1 < argc)
            frames = strtol(argv[++i], NULL, 10);
        else if (!strcmp(argv[i], "--seed") && i + 1 < argc)
            rng = (uint32_t)strtoul(argv[++i], NULL, 10);
        else if (!strcmp(argv[i], "--desync-at") && i + 1 < argc)
            desync_at = strtol(argv[++i], NULL, 10);
        else if (!strcmp(argv[i], "--save-at") && i + 1 < argc)
            save_at = strtol(argv[++i], NULL, 10);
        else if (!strcmp(argv[i], "--load-at") && i + 1 < argc)
            load_at = strtol(argv[++i], NULL, 10);
        else if (!strcmp(argv[i], "--offline-slot") && i + 1 < argc)
            offline_at = strtol(argv[++i], NULL, 10);
        else if (!strcmp(argv[i], "--cancel-load-at") && i + 1 < argc)
            cancel_at = strtol(argv[++i], NULL, 10);
        else if (!strcmp(argv[i], "--requester") && i + 1 < argc)
            requester = strcmp(argv[++i], "host") != 0;
        else if (!strcmp(argv[i], "--start-stall"))
            start_stall = 1;
        else if (!strcmp(argv[i], "--block-chunks"))
            block_chunks = 1;
        else if (!strcmp(argv[i], "--ppu") && i + 1 < argc)
            model = !strcmp(argv[++i], "new") ? PPU_MODEL_NEW : PPU_MODEL_OLD;
        else if (!rom_path)
            rom_path = argv[i];
        else
            movie_path = argv[i];
    }
    if (!rom_path || !movie_path) {
        fprintf(stderr, "usage: nettest ROM MOVIE.fm2 [--ping MS] [--jitter MS] [--loss PCT] [--dup PCT] [--delay N] "
                        "[--frames N] [--seed N] [--ppu old|new]\n");
        return 2;
    }
    if (rom_load(rom_path, &rom, hash) != ROM_OK || fm2_load(movie_path, &movie, err, sizeof err) != 0) {
        fprintf(stderr, "cannot load the ROM or the movie\n");
        return 2;
    }
    if (model < 0)
        model = movie.new_ppu ? PPU_MODEL_NEW : PPU_MODEL_OLD;
    if (frames < 0 || frames > movie.count)
        frames = movie.count;

    if (start_stall) {
        /* A separate synthetic scenario. Keep the full movie gate unmodified. */
        if (frames < 1000)
            return 2;
        for (i = 0; i < frames; ++i)
            for (k = 0; k < 2; ++k)
                movie.frames[i].pad[k] &= (uint8_t)~PAD_START;
    }
    solo_frames = frames;
    if (offline_at >= 0) { /* the host's slot 2, saved before the session: the solo state at the start of frame S */
        nes_init(&solo_nes, &rom);
        nes_power(&solo_nes, (PpuModel)model);
        for (i = 0; i < offline_at && i < frames; i++) {
            nes_set_pads(&solo_nes, movie.frames[i].pad[0], movie.frames[i].pad[1]);
            nes_run_frame(&solo_nes);
        }
        peer[0].slot[2] = malloc(nes_state_size());
        solo_slot[2] = malloc(nes_state_size());
        nes_state_capture(&solo_nes, peer[0].slot[2]);
        memcpy(solo_slot[2], peer[0].slot[2], nes_state_size());
        load_slot = 2;
    }

    link.to[0].q = calloc(QCAP, sizeof(Datagram));
    link.to[1].q = calloc(QCAP, sizeof(Datagram));
    snprintf(summary, sizeof summary, "rom %.12s ppu %s nettest", hash, model == PPU_MODEL_NEW ? "new" : "old");
    for (k = 0; k < 2; k++) {
        NetTransport tr;
        nes_init(&nes[k], &rom);
        nes_power(&nes[k], (PpuModel)model);
        peer[k].crc = calloc((size_t)frames, sizeof(uint32_t));
        peer[k].seen = calloc((size_t)frames, 1);
        peer[k].end.link = &link;
        peer[k].end.me = k;
        tr.ctx = &peer[k].end;
        tr.send = t_send;
        tr.recv = t_recv;
        tr.now_ms = t_now;
        frame_base[k] = nes[k].ppu.frame;
        if (k == 1)
            guest_ctx = &peer[k];
        if (net_init(&peer[k].s, &nes[k], k, delay, summary, tr, run_frame, on_confirmed, &peer[k]) != 0)
            return 1;
        {
            NetSlots sl = {0};
            sl.ctx = &peer[k];
            sl.get = slot_get;
            sl.put = slot_put;
            net_set_slots(&peer[k].s, sl);
        }
    }

    while (peer[0].confirmed < frames || peer[1].confirmed < frames) {
        for (k = 0; k < 2; k++) {
            NetSession *s = &peer[k].s;
            long f = (long)s->have[k]; /* the frame this tick's local input is for */
            uint8_t pad = f < movie.count ? movie.frames[f].pad[k] : 0;
            if (start_stall) {
                /* Freeze the opposite peer until our input lead fills. Two releases
                 * during the same stall must survive, separated by a low frame. */
                long pause = 120 + 200 * k, other = 120 + 200 * (1 - k);
                if (ticks >= other && ticks < other + 60)
                    continue;
                if (ticks == pause + 40 || ticks == pause + 48) {
                    if (s->state != NET_RUNNING || f <= (long)s->frame + s->delay ||
                        (tap_at[k] && tap_at[k] != (uint32_t)f)) {
                        printf("FAIL: did not force a sustained input stall for P%d\n", k + 1);
                        return 1;
                    }
                    tap_at[k] = (uint32_t)f;
                    net_queue_start(s);
                }
                if (ticks == 600 && !k) {
                    if (net_resync(s) != 0)
                        return 1;
                    tap_at[2] = (uint32_t)f;
                    net_queue_start(s);
                }
            }
            net_tick(s, pad);
        }
        if (start_stall) {
            for (j = 0; j < 3; ++j) {
                int player = j == 1;
                uint32_t f = tap_at[j];
                if (!f || checked[j] || peer[0].s.have[player] < f + 6 || peer[1].s.have[player] < f + 6)
                    continue;
                for (uint32_t p = f - 1; p < f + 6; ++p) {
                    uint8_t want = movie.frames[p].pad[player];
                    if (p == f || (j != 2 && p == f + 2))
                        want |= PAD_START;
                    for (k = 0; k < 2; ++k) {
                        if (peer[k].s.in[player][p % NET_INPUT_RING] != want) {
                            printf("FAIL: peer %d P%d input %u, expected $%02X\n", k, player + 1, p, want);
                            return 1;
                        }
                    }
                    /* Set up the solo reference only after checking both real rings. */
                    movie.frames[p].pad[player] = want;
                }
                printf("Start %s: P%d, input %u, both rings match\n", j == 2 ? "resync" : "stall", player + 1, f);
                checked[j] = 1;
            }
        }
        { /* scripted save / load requests, as the players would press F6 / F7 */
            NetSession *r = &peer[requester].s;
            if (save_at >= 0 && !saved_req && (long)r->frame >= save_at && r->state == NET_RUNNING)
                saved_req = net_request_save(r, 1) == 0;
            if (load_at >= 0 && !load_req && (long)r->frame >= load_at && r->state == NET_RUNNING &&
                (save_at < 0 || peer[0].s.stats.saves))
                load_req = net_request_load(r, load_slot) == 0;
            if (cancel_at >= 0 && cancel_tick < 0 && (long)peer[0].s.frame >= cancel_at &&
                net_request_load(&peer[0].s, load_slot) == 0)
                cancel_tick = ticks + 2;
            if (ticks == cancel_tick)
                net_cancel_load(&peer[0].s);
        }
        if (peer[0].s.ev_seq != ev_seen && n_ev < 16) { /* the host scheduled an event */
            ev_seen = peer[0].s.ev_seq;
            ev[n_ev].slot = peer[0].s.ev_slot;
            ev[n_ev].frame = peer[0].s.ev_frame;
            n_ev++;
        }
        if (n_ev)
            ev[n_ev - 1].kind = peer[0].s.ev_kind;
        if (peer[0].s.state == NET_DESYNC) /* the host offers a resync, as the player would from the menu */
            net_resync(&peer[0].s);
        if (peer[1].s.stats.resyncs)
            guest_resynced = 1;
        if (peer[0].s.stats.resyncs && !resync_frame)
            resync_frame = (long)peer[0].s.rs_frame;
        ticks++;
        link.now = (uint32_t)(ticks * 1000 / 60);
        if (ticks > frames * 4 + 10000) {
            printf("FAIL: no progress (host confirmed %ld, guest %ld of %ld)\n", peer[0].confirmed, peer[1].confirmed,
                   frames);
            return 1;
        }
    }
    if (start_stall && (!checked[0] || !checked[1] || !checked[2] || !guest_resynced ||
                        peer[0].s.pending_start || peer[1].s.pending_start)) {
        printf("FAIL: incomplete Start scenario\n");
        return 1;
    }
    /* the solo reference, with the saves and the applied loads at the frames the session chose */
    nes_init(&solo_nes, &rom);
    nes_power(&solo_nes, (PpuModel)model);
    {
        uint32_t *solo = malloc(sizeof *solo * (size_t)frames);
        for (i = 0; i < frames; i++) {
            for (j = 0; j < n_ev; j++) {
                if (ev[j].frame != (uint32_t)i)
                    continue;
                if (ev[j].kind == NET_EV_SAVE) {
                    if (!solo_slot[ev[j].slot])
                        solo_slot[ev[j].slot] = malloc(nes_state_size());
                    nes_state_capture(&solo_nes, solo_slot[ev[j].slot]);
                } else if (ev[j].kind == NET_EV_GO && solo_slot[ev[j].slot]) {
                    nes_state_restore(&solo_nes, solo_slot[ev[j].slot]);
                }
            }
            nes_set_pads(&solo_nes, movie.frames[i].pad[0], movie.frames[i].pad[1]);
            nes_run_frame(&solo_nes);
            solo[i] = net_crc32(solo_nes.ram, 0x800);
        }
        for (k = 0; k < 2; k++) {
            long f;
            for (f = 0; f < frames; f++)
                peer[k].crc[f] = peer[k].seen[f] && peer[k].crc[f] == solo[f]; /* 1 = equal */
        }
        free(solo);
    }
    for (j = 0; j < n_ev; j++)
        printf("event %d: %s slot %d at frame %lu\n", j + 1,
               ev[j].kind == NET_EV_SAVE ? "save" : ev[j].kind == NET_EV_GO ? "load (applied)"
               : ev[j].kind == NET_EV_CANCEL ? "load (cancelled)" : "load (unfinished)",
               ev[j].slot, (unsigned long)ev[j].frame);
    for (k = 0; k < 2; k++) { /* frames that differ from the solo run (after a resync: only from its frame on) */
        long f;
        for (f = start_stall ? 0 : resync_frame; f < frames; f++)
            if (peer[k].crc[f] != 1) {
                if (!peer[k].bad)
                    peer[k].first_bad = f + 1;
                peer[k].bad++;
            }
    }
    for (k = 0; k < 2; k++) {
        NetStats *t = &peer[k].s.stats;
        printf("%s: %ld frames confirmed, %ld differ from the solo run (first %ld); rollbacks %llu (%llu frames "
               "re-simulated), stalls %llu, sync waits %llu, packets %llu out / %llu in, bad %llu, ping %d ms, checksums equal %u\n",
               k ? "guest" : "host ", peer[k].confirmed, peer[k].bad, peer[k].first_bad,
               (unsigned long long)t->rollbacks, (unsigned long long)t->resim_frames, (unsigned long long)t->stalls, (unsigned long long)t->sync_waits,
               (unsigned long long)t->packets_out, (unsigned long long)t->packets_in, (unsigned long long)t->bad_packets,
               t->ping_ms, t->checks_ok);
    }
    printf("link: ping %d ms, jitter %d ms, loss %d%% (%llu lost), dup %d%% (%llu); delay %d; %ld ticks for %ld frames\n",
           link.ping, link.jitter, link.loss, (unsigned long long)link.lost, link.dup, (unsigned long long)link.dupd,
           delay, ticks, frames);
    for (k = 0; k < 2; k++) {
        NetStats *t = &peer[k].s.stats;
        if (save_at >= 0 || load_at >= 0 || cancel_at >= 0)
            printf("%s: saves %u (mismatches %u), loads %u, cancels %u, transfers %u, load waits %llu\n",
                   k ? "guest" : "host ", t->saves, t->save_mismatches, t->loads, t->load_cancels, t->transfers,
                   (unsigned long long)t->load_waits);
    }
    if (block_chunks)
        printf("transfer packets dropped by the link: %llu\n", (unsigned long long)chunks_blocked);
    if (desync_at >= 0)
        printf("desync injected at guest frame %ld (%d time(s)); detected and resynced at frame %ld "
               "(host resyncs %u, guest %u)\n",
               desync_at, desyncs_injected, resync_frame, peer[0].s.stats.resyncs, peer[1].s.stats.resyncs);
    k = !peer[0].bad && !peer[1].bad && peer[0].s.stats.desync_frame < 0 && peer[1].s.stats.desync_frame < 0 &&
        (desync_at < 0 || (resync_frame > 0 && peer[1].s.stats.resyncs > 0));
    { /* the save / load scenario did what it should */
        NetStats *h = &peer[0].s.stats, *g = &peer[1].s.stats;
        int want_load = load_at >= 0 && !block_chunks, fail = 0;
        if (save_at >= 0 && (h->saves != 1 || h->save_mismatches))
            fail = printf("FAIL: the save did not complete on both sides with equal states\n");
        if (want_load && (h->loads != 1 || g->loads != 1))
            fail = printf("FAIL: the load was not applied on both sides (host %u, guest %u)\n", h->loads, g->loads);
        if (want_load && (offline_at >= 0) != (g->transfers > 0))
            fail = printf("FAIL: transfers %u (expected %s)\n", g->transfers, offline_at >= 0 ? "one" : "none");
        if ((cancel_at >= 0 || block_chunks) && (h->loads || g->loads || !h->load_cancels))
            fail = printf("FAIL: the load should have been cancelled (loads %u/%u, cancels %u)\n", h->loads, g->loads,
                          h->load_cancels);
        if ((save_at >= 0 || load_at >= 0 || cancel_at >= 0) && !n_ev)
            fail = printf("FAIL: no event was scheduled\n");
        if (fail)
            k = 0;
    }
    printf("%s\n", k ? "PASS" : "FAIL");
    fm2_free(&movie);
    return k ? 0 : 1;
}
