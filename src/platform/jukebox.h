/* Sound test / jukebox (M12 "Music extras"): plays the game's songs and sound effects through the game's own sound
 * driver, read from the player's ROM at run time. A second, sandboxed machine boots the game for a few frames (so the
 * driver has initialised itself), then only the driver runs: bank 3 is mapped and its entry points are called the
 * way the game calls them (song ID in $39 -> $8003, SFX ID in $3F -> $800C/$800F/$8012/$8015, once per frame
 * $8006). The game being played is never touched. No SDL; the caller sends the samples to its audio device. */
#ifndef BTDD_JUKEBOX_H
#define BTDD_JUKEBOX_H
#include "nes/nes.h"
#include <stddef.h>

#define JUKEBOX_SONGS 24 /* song IDs $00-$17 ($00 = stop) */
#define JUKEBOX_SFX 127  /* SFX streams; SFX number k is ID 2k */

typedef struct Jukebox {
    Nes nes;
    int ready;
    int song;   /* song playing (0 = none) */
    long song_frames;
} Jukebox;

/* Boots the sandbox (about 20 silent frames of the game). 0 on success. */
int jukebox_init(Jukebox *j, const Rom *rom, int sample_rate);
void jukebox_play_song(Jukebox *j, int id);  /* 0 stops the music */
void jukebox_play_sfx(Jukebox *j, int k);    /* k = 0..JUKEBOX_SFX-1, on the channels the game uses for it */
void jukebox_stop(Jukebox *j);              /* music and sound effects */
/* Runs one 1/60 s frame of the driver; writes the samples (mono float) to buf, returns how many. */
size_t jukebox_frame(Jukebox *j, float *buf, size_t cap);

const char *jukebox_song_name(int id);      /* "Title", "Stage 1", "Unused", ... */
int jukebox_song_unused(int id);            /* 1 for the five songs the game never requests */
int jukebox_song_empty(int id);             /* 1 for $00 (stop) and $05 (an empty slot): no sound */
/* The unlockable: the four audible unused songs appear once every song the game plays ($01-$17 minus the unused
 * ones: 18) has been played in the sound test; `heard` is the bit mask of song IDs played there (kept in btdd.cfg). */
int jukebox_song_is_game(int id);           /* a song the game plays */
int jukebox_heard_count(unsigned long heard); /* game songs played so far */
#define JUKEBOX_GAME_SONGS 18
int jukebox_unlocked(unsigned long heard);
/* The songs the sound test offers, in order: game songs, then (unlocked) the audible unused ones. */
int jukebox_next_song(int id, int dir, unsigned long heard);

#endif
