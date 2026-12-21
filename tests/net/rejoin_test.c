/* Rejoin test (M13), on one PC with real UDP sockets on 127.0.0.1.
 *
 *   rejoin_test ROM 2P.fm2
 *
 * What went wrong online: a first join failed, and every retry with the same join code failed too, because the
 * host's socket stayed locked onto the first sender. Here, against one host socket (src/platform/nethost.h rules):
 *  1. a stray sender (punch packets only, then gone) talks to the host first;
 *  2. joiner A connects, plays 200 frames, then vanishes without a goodbye (a crash, a closed window);
 *  3. joiner B (a new socket, so a new port) retries at once and keeps trying.
 * B must be accepted (after the host notices A is gone and waits again) and both must play 600 frames with every
 * confirmed frame equal to the solo run. */
#ifndef _WIN32
#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif
#endif
#include "net/netplay.h"
#include "platform/nethost.h"
#include "platform/udp.h"
#include "rom/rom.h"
#include "runtime/fm2.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
static uint32_t ms(void) { return (uint32_t)GetTickCount64(); }
static void nap(void) { Sleep(1); }
#else
#include <time.h>
static uint32_t ms(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (uint32_t)(t.tv_sec * 1000 + t.tv_nsec / 1000000);
}
static void nap(void)
{
    struct timespec t = {0, 1000000};
    nanosleep(&t, NULL);
}
#endif

#define PORT 7857
#define FRAMES_A 200
#define FRAMES_B 600

static Fm2 movie;
static uint32_t *solo;
static long confirmed[2], bad[2];

static void run_frame(void *ctx, Nes *nes, uint8_t p1, uint8_t p2, int resim)
{
    (void)ctx;
    (void)resim;
    nes_set_pads(nes, p1, p2);
    nes_run_frame(nes);
}

static void on_confirmed(void *ctx, uint32_t f, const uint8_t *ram)
{
    int k = (int)(intptr_t)ctx;
    if (f >= FRAMES_B)
        return;
    confirmed[k] = (long)f + 1;
    if (net_crc32(ram, 0x800) != solo[f])
        bad[k]++;
}

static int failed;
static void check(int ok, const char *what)
{
    printf("%s: %s\n", ok ? "ok  " : "FAIL", what);
    failed |= !ok;
}

static uint8_t pad(const NetSession *s, int k)
{
    uint32_t f = s->have[k];
    return f < (uint32_t)movie.count ? movie.frames[f].pad[k] : 0;
}

int main(int argc, char **argv)
{
    static Rom rom;
    static Nes host_nes, nes_a, nes_b, solo_nes;
    static NetSession host, a, b;
    Udp *uh, *ua, *ub, *stray;
    char err[200], hash[41], summary[NET_SUMMARY], text[200];
    uint32_t gone = 0, t0;
    long i, rearms = 0;
    int a_done = 0;
    if (argc < 3) {
        fprintf(stderr, "usage: rejoin_test ROM 2P.fm2\n");
        return 2;
    }
    if (rom_load(argv[1], &rom, hash) != ROM_OK || fm2_load(argv[2], &movie, err, sizeof err) != 0) {
        fprintf(stderr, "cannot load the ROM or the movie\n");
        return 2;
    }
    solo = malloc(sizeof *solo * FRAMES_B);
    nes_init(&solo_nes, &rom);
    nes_power(&solo_nes, PPU_MODEL_OLD);
    for (i = 0; i < FRAMES_B; i++) {
        nes_set_pads(&solo_nes, movie.frames[i].pad[0], movie.frames[i].pad[1]);
        nes_run_frame(&solo_nes);
        solo[i] = net_crc32(solo_nes.ram, 0x800);
    }
    snprintf(summary, sizeof summary, "rejoin-test rom %.12s", hash);
    uh = udp_host(PORT, 1, err, sizeof err);
    if (!uh) {
        printf("FAIL: %s\n", err);
        return 1;
    }
    nes_init(&host_nes, &rom);
    nes_power(&host_nes, PPU_MODEL_OLD);
    net_init(&host, &host_nes, 0, 1, summary, udp_transport(uh), run_frame, on_confirmed, (void *)(intptr_t)0);

    /* 1: a stray sender: punch packets only, then it disappears */
    stray = udp_open(0, 1, err, sizeof err);
    udp_add_candidate(stray, 0x7F000001u, PORT);
    for (i = 0; i < 20; i++) {
        udp_punch(stray);
        nethost_tick(&host, uh, ms(), &gone);
        net_tick(&host, 0);
        nap();
    }
    udp_close(stray);

    /* 2: joiner A plays FRAMES_A frames, then vanishes without a goodbye */
    ua = udp_open(0, 1, err, sizeof err);
    udp_add_candidate(ua, 0x7F000001u, PORT);
    nes_init(&nes_a, &rom);
    nes_power(&nes_a, PPU_MODEL_OLD);
    net_init(&a, &nes_a, 1, 1, summary, udp_transport(ua), run_frame, NULL, NULL);
    for (t0 = ms(); ms() - t0 < 20000 && !a_done;) {
        udp_punch(ua);
        net_tick(&a, pad(&a, 1));
        if (nethost_tick(&host, uh, ms(), &gone))
            break;
        net_tick(&host, pad(&host, 0));
        a_done = a.state == NET_RUNNING && a.frame >= FRAMES_A;
    }
    snprintf(text, sizeof text, "after a stray sender, joiner A connected and played %u frames", a.frame);
    check(a_done, text);
    net_free(&a);
    udp_close(ua); /* gone: no goodbye packet */

    /* 3: joiner B, a new socket (new port), retries at once */
    ub = udp_open(0, 1, err, sizeof err);
    udp_add_candidate(ub, 0x7F000001u, PORT);
    nes_init(&nes_b, &rom);
    nes_power(&nes_b, PPU_MODEL_OLD);
    net_init(&b, &nes_b, 1, 1, summary, udp_transport(ub), run_frame, on_confirmed, (void *)(intptr_t)1);
    confirmed[0] = confirmed[1] = bad[0] = bad[1] = 0;
    for (t0 = ms(); ms() - t0 < 60000 && (confirmed[0] < FRAMES_B || confirmed[1] < FRAMES_B);) {
        udp_punch(ub);
        net_tick(&b, pad(&b, 1));
        if (nethost_tick(&host, uh, ms(), &gone)) { /* A is gone: wait for player 2 again on the same socket */
            net_free(&host);
            nes_power(&host_nes, PPU_MODEL_OLD);
            net_init(&host, &host_nes, 0, 1, summary, udp_transport(uh), run_frame, on_confirmed,
                     (void *)(intptr_t)0);
            nethost_rearmed(uh, &gone);
            confirmed[0] = bad[0] = 0;
            rearms++;
        }
        net_tick(&host, pad(&host, 0));
        if (b.state == NET_HANDSHAKE)
            nap();
    }
    snprintf(text, sizeof text, "the host noticed A was gone and waited again (%ld time%s)", rearms, rearms == 1 ? "" : "s");
    check(rearms == 1, text);
    snprintf(text, sizeof text, "joiner B (new port, same address) joined: host %s, B %s",
             host.state == NET_RUNNING ? "running" : "not running", b.state == NET_RUNNING ? "running" : "not running");
    check(host.state == NET_RUNNING && b.state == NET_RUNNING, text);
    snprintf(text, sizeof text, "%ld/%ld frames confirmed, %ld/%ld differ from the solo run", confirmed[0], confirmed[1],
             bad[0], bad[1]);
    check(confirmed[0] >= FRAMES_B && confirmed[1] >= FRAMES_B && !bad[0] && !bad[1], text);
    net_free(&b);
    net_free(&host);
    udp_close(ub);
    udp_close(uh);
    fm2_free(&movie);
    printf("%s\n", failed ? "FAIL" : "PASS");
    return failed;
}
