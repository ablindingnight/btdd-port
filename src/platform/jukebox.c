/* Sound test / jukebox (see jukebox.h). Only names and channel choices are stored here, no game data. */
#include "jukebox.h"
#include <string.h>

#define FRAME_CYCLES 29781 /* NTSC CPU cycles per frame (rounded) */
#define DRIVER_BANK 3
#define E_SONG 0x8003
#define E_UPDATE 0x8006
#define E_SFX_SQ1 0x800C /* +3 per channel: square 2, triangle, noise */

/* Names from the 2P TAS (first request of each ID; docs/GAME_FACTS.md, music notes). "Cue" = a short piece whose role
 * is not certain yet. */
static const char *const names[JUKEBOX_SONGS] = {
    "Silence",        "Stage 1",         "Intro cue",       "Unused",          "Stage 3",          "Empty slot",
    "Stage 2",        "Stage 1 cue",     "Story",           "Stage clear",     "Stage clear 2",    "Unused",
    "Stage 4",        "Stage 3 cue",     "Title",           "Stage 3 cue 2",   "Stage 5",          "Unused",
    "Stage 2 cue",    "Next stage",      "Unused",          "Stage 6",         "Stage 2 cue 2",    "Stage 4 cue",
};

/* Channels the game starts each SFX on (bit 0 square 1, 1 square 2, 2 triangle, 3 noise), by SFX number (ID / 2), as
 * seen in the 2P TAS; 0 = never seen there: played on square 1. */
static const uint8_t sfx_channels[JUKEBOX_SFX] = {
    /* 00 */ 3, 1, 8, 8, 8, 8, 1, 3, 2, 0, 8, 2, 3, 8, 8, 2,
    /* 10 */ 0, 3, 3, 2, 8, 2, 3, 3, 2, 3, 3, 8, 8, 3, 0, 2,
    /* 20 */ 2, 3, 0, 3, 2, 2, 2, 8, 3, 8, 8, 4, 0, 2, 2, 4,
    /* 30 */ 8, 1, 2, 8, 1, 3, 8, 1, 8, 3, 8, 3, 3, 3, 8, 3,
    /* 40 */ 8, 2, 2, 2, 0, 8, 3, 8, 2, 4, 0, 0, 8, 8, 2, 3,
    /* 50 */ 3, 8, 8, 8, 3, 2, 8, 3, 8, 2, 8, 8, 8, 1, 0, 0,
    /* 60 */ 8, 3, 3, 3, 8, 8, 3, 2, 0, 8, 3, 8, 0, 4, 2, 0,
    /* 70 */ 0, 0, 8, 8, 2, 3, 8, 0, 0, 0, 8, 8, 3, 8, 0,
};

const char *jukebox_song_name(int id)
{
    return id >= 0 && id < JUKEBOX_SONGS ? names[id] : "";
}

int jukebox_song_empty(int id)
{
    return id == 0x00 || id == 0x05; /* $05: all four channels point at an empty stream */
}

int jukebox_song_unused(int id)
{
    return id == 0x03 || id == 0x05 || id == 0x0B || id == 0x11 || id == 0x14;
}

int jukebox_song_is_game(int id)
{
    return id > 0 && id < JUKEBOX_SONGS && !jukebox_song_unused(id);
}

int jukebox_heard_count(unsigned long heard)
{
    int id, n = 0;
    for (id = 1; id < JUKEBOX_SONGS; id++)
        n += jukebox_song_is_game(id) && (heard >> id & 1);
    return n;
}

int jukebox_unlocked(unsigned long heard)
{
    return jukebox_heard_count(heard) >= JUKEBOX_GAME_SONGS;
}

int jukebox_next_song(int id, int dir, unsigned long heard)
{
    int k;
    for (k = 0; k < JUKEBOX_SONGS; k++) {
        id = (id + (dir < 0 ? JUKEBOX_SONGS - 1 : 1)) % JUKEBOX_SONGS;
        if (jukebox_song_is_game(id) || (jukebox_unlocked(heard) && !jukebox_song_empty(id) && id))
            return id;
    }
    return 0x0E;
}

static void call(Jukebox *j, uint16_t entry)
{
    j->nes.prg_bank = DRIVER_BANK;
    j->nes.cpu.p |= CPU_I;
    j->nes.cpu.p_before = j->nes.cpu.p;
    j->nes.cpu.irq = 0;
    cpu_call(&j->nes.cpu, entry, 200000);
}

int jukebox_init(Jukebox *j, const Rom *rom, int sample_rate)
{
    static float scratch[4096];
    int f;
    memset(j, 0, sizeof *j);
    nes_init(&j->nes, rom);
    nes_power(&j->nes, PPU_MODEL_OLD);
    nes_enable_apu(&j->nes, sample_rate);
    for (f = 0; f < 20; f++) { /* the game sets up the APU and the driver (its title song starts at frame 8) */
        apu_set_buffer(&j->nes.apu, scratch, sizeof scratch / sizeof scratch[0]);
        nes_run_frame(&j->nes);
        apu_render(&j->nes.apu, j->nes.cpu.cycles);
        apu_take(&j->nes.apu);
    }
    j->ready = 1;
    jukebox_stop(j);
    return 0;
}

void jukebox_play_song(Jukebox *j, int id)
{
    if (!j->ready || id < 0 || id >= JUKEBOX_SONGS)
        return;
    j->nes.ram[0x39] = (uint8_t)id;
    call(j, E_SONG);
    j->song = id;
    j->song_frames = 0;
}

void jukebox_play_sfx(Jukebox *j, int k)
{
    int ch, mask;
    if (!j->ready || k < 0 || k >= JUKEBOX_SFX)
        return;
    mask = sfx_channels[k] ? sfx_channels[k] : 1;
    for (ch = 0; ch < 4; ch++)
        if (mask & (1 << ch)) {
            j->nes.ram[0x3F] = (uint8_t)(k * 2);
            call(j, (uint16_t)(E_SFX_SQ1 + 3 * ch));
        }
}

void jukebox_stop(Jukebox *j)
{
    if (!j->ready)
        return;
    jukebox_play_song(j, 0);
    cpu_bus_write(&j->nes.cpu, 0x4015, 0x00); /* cut the notes still sounding (length counters), then re-enable */
    cpu_bus_write(&j->nes.cpu, 0x4015, 0x0F);
    j->nes.ram[0x0311] = j->nes.ram[0x0315] = j->nes.ram[0x0319] = j->nes.ram[0x031D] = 0; /* no SFX playing */
    j->song = 0;
}

size_t jukebox_frame(Jukebox *j, float *buf, size_t cap)
{
    uint64_t start, target;
    size_t got;
    if (!j->ready)
        return 0;
    apu_set_buffer(&j->nes.apu, buf, cap);
    start = j->nes.cpu.cycles;
    target = start + FRAME_CYCLES;
    call(j, E_UPDATE);
    while (j->nes.cpu.cycles < target) {
        uint64_t rem = target - j->nes.cpu.cycles;
        int chunk = rem > 256 ? 256 : (int)rem;
        cpu_add_cycles(&j->nes.cpu, chunk);
        apu_tick(&j->nes.apu, j->nes.cpu.cycles);
    }
    apu_render(&j->nes.apu, j->nes.cpu.cycles);
    j->song_frames++;
    got = apu_take(&j->nes.apu);
    apu_set_buffer(&j->nes.apu, NULL, 0); /* never retain caller's stack/temporary buffer after return */
    return got;
}
