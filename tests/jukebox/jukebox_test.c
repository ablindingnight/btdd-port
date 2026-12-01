/* Jukebox test (M12): every song ID is requested through the game's own driver in the sandboxed machine and must
 * produce sound; $00 (stop) and $05 (an empty slot) must be silent; reports how many SFX are audible; checks the
 * unlock rule of the unused songs.
 *
 *   jukebox_test ROM [--frames N]      (N = frames per song, default 240) */
#include "platform/jukebox.h"
#include "rom/rom.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RATE 48000

static Jukebox jb;
static float buf[RATE / 10];

/* Loudness of `frames` frames: RMS of the signal around its mean (DC removed). */
static double loudness(int frames)
{
    double sum = 0, sum2 = 0;
    long n = 0;
    int f;
    for (f = 0; f < frames; f++) {
        size_t k = jukebox_frame(&jb, buf, sizeof buf / sizeof buf[0]), i;
        for (i = 0; i < k; i++) {
            sum += buf[i];
            sum2 += (double)buf[i] * buf[i];
            n++;
        }
    }
    if (!n)
        return 0;
    sum /= (double)n;
    return sqrt(fabs(sum2 / (double)n - sum * sum));
}

int main(int argc, char **argv)
{
    static Rom rom;
    char hash[41];
    int frames = 240, id, fails = 0, sfx_ok = 0, i;
    if (argc < 2) {
        fprintf(stderr, "usage: jukebox_test ROM [--frames N]\n");
        return 2;
    }
    for (i = 2; i < argc; i++)
        if (!strcmp(argv[i], "--frames") && i + 1 < argc)
            frames = atoi(argv[++i]);
    if (rom_load(argv[1], &rom, hash) != ROM_OK) {
        fprintf(stderr, "cannot load the ROM\n");
        return 2;
    }
    jukebox_init(&jb, &rom, RATE);
    for (id = 0; id < JUKEBOX_SONGS; id++) {
        double l;
        jukebox_stop(&jb);
        loudness(10);
        jukebox_play_song(&jb, id);
        l = loudness(frames);
        if (jukebox_song_empty(id) ? l > 0.002 : l < 0.01) {
            printf("FAIL: song $%02X (%s): loudness %.4f\n", id, jukebox_song_name(id), l);
            fails++;
        } else {
            printf("ok  : song $%02X %-14s loudness %.4f%s\n", id, jukebox_song_name(id), l,
                   jukebox_song_unused(id) ? " (unused in the game)" : "");
        }
    }
    for (id = 0; id < JUKEBOX_SFX; id++) {
        jukebox_stop(&jb);
        loudness(10);
        jukebox_play_sfx(&jb, id);
        sfx_ok += loudness(60) > 0.005;
    }
    printf("SFX: %d of %d audible\n", sfx_ok, JUKEBOX_SFX);
    { /* the unlock rule: the unused songs are offered only once every game song was played */
        unsigned long heard = 0;
        int seen_unused = 0, k;
        unsigned long offered = 0;
        for (id = 0x0E, k = 0; k < JUKEBOX_GAME_SONGS; k++) {
            id = jukebox_next_song(id, 1, heard);
            seen_unused |= jukebox_song_unused(id);
            heard |= 1ul << id;
        }
        for (id = 0x0E, k = 0; k < 40; k++) {
            id = jukebox_next_song(id, 1, heard);
            if (jukebox_song_unused(id))
                offered |= 1ul << id;
        }
        if (seen_unused || !jukebox_unlocked(heard) || jukebox_heard_count(heard) != JUKEBOX_GAME_SONGS ||
            offered != (1ul << 0x03 | 1ul << 0x0B | 1ul << 0x11 | 1ul << 0x14)) {
            printf("FAIL: unlock rule (unused offered before: %d, unlocked %d, count %d)\n", seen_unused,
                   jukebox_unlocked(heard), jukebox_heard_count(heard));
            fails++;
        } else {
            printf("ok  : unlock: the 4 audible unused songs appear after all %d game songs were played\n",
                   JUKEBOX_GAME_SONGS);
        }
    }
    printf("%s\n", fails ? "FAIL" : "PASS");
    return fails != 0;
}
