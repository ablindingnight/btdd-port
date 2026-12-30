/* btdd_play settings: a "key = value" text file, btdd.cfg. Looked for next to the exe first, then in the
 * user's settings folder (%APPDATA%\btdd on Windows); written there with defaults if missing. */
#ifndef BTDD_CONFIG_H
#define BTDD_CONFIG_H
#include "gpu.h"
#include <SDL3/SDL.h>

enum { BTN_A, BTN_B, BTN_SELECT, BTN_START, BTN_UP, BTN_DOWN, BTN_LEFT, BTN_RIGHT, BTN_COUNT };

typedef struct Config {
    char rom[1024];
    int scale;            /* window size multiplier */
    int aspect;           /* ASPECT_* (geometry.h): square, 4:3, 8:7 (default), stretch */
    int crop;             /* overscan crop: hide 8 lines top and bottom */
    int even_lines;       /* whole-number vertical scale when it fills the screen within 15 % */
    int fullscreen;
    int ppu_new;          /* 0 = FCEUX old-PPU timing (default), 1 = new-PPU timing */
    float volume;         /* 0..1 */
    int audio_tone;       /* APU_TONE_* (apu.h): 0 authentic, 1 warm, 2 crisp */
    int audio_dsp;        /* AUDIO_DSP_* (audio_dsp.h): 0 off (authentic), 1 clean (band-limited + limiter) */
    int present_rate;     /* PRESENT_* (pace.h): auto, 60, match, unlocked */
    int smooth_motion;    /* 0 = off (zero latency), 1 = temporal blend between 60 Hz frames on high-Hz screens */
    int filter;           /* FILTER_* in video.h: nearest, sharp, bilinear */
    int scanlines;
    char palette[1024];   /* optional .pal file (64 or 512 RGB triplets); empty = generated palette */
    char hd_pack[128];    /* M10 Mesen-HD-compatible sprite/tile pack folder in hdpacks/; empty = off */
    char renderer[64];    /* SDL render driver, "auto" = SDL's choice */
    int gpu;              /* video = gpu: GPU shader path (M10 prototype) */
    int shader;           /* GpuPreset for the GPU path */
    int crt_scanlines;    /* CRT presets: scanline strength 0-100 % */
    int crt_mask;         /* CRT presets: mask (aperture grille) strength 0-100 % */
    int crt_bright;       /* CRT presets: brightness 50-200 % */
    int crt_curve;        /* CRT presets: 0 flat, 1 light, 2 strong curvature */
    int crt_corners;      /* CRT presets: rounded corners */
    int rewind_seconds;   /* rewind history (Backspace / L1), 0 = off */
    int ff_speed;         /* frames per frame while Tab / R1 is held */
    int pad_hold_start_ms;/* hold Start on a gamepad to open in-game menu: 0 = off, 1000/1500/2000 ms (default 1500) */
    int pad_handheld_shortcuts; /* 1 = L1 rewind, R1 fast-forward, L1+R1 open menu (local play) */
    int pad_layout;       /* 0 = NES (A=East, B=South), 1 = Xbox/Deck (A=South, B=West) */
    int net_port;         /* M13 netplay: UDP port to host on */
    int net_delay;        /* input delay in frames (0-3) */
    char net_join[128];   /* address to join, "IP:port" */
    char net_stun[128];   /* STUN server for join codes ("" = off); it sees your public IP */
    unsigned long jukebox_heard; /* M12 sound test: song IDs played there (bit mask; unlocks the unused songs) */
    int lobby_music;      /* song played while waiting for player 2 online (0 = off; local only) */
    SDL_Scancode keys[2][BTN_COUNT];
    char path[1024];      /* where the config was read from / written to */
} Config;

extern const char *const config_button_names[BTN_COUNT];

void config_defaults(Config *c);
/* Optional override folder for btdd.cfg, states/, logs/ and btdd.log (e.g. CLI --config-dir for Batocera /
 * Steam Deck / handhelds). Call before config_load(). Pass NULL or "" to clear. */
void config_set_dir(const char *dir);
const char *config_get_dir(void);
/* The CRT settings as the GPU path takes them. */
void config_look(const Config *c, GpuLook *look);
/* Reads btdd.cfg (creating it with defaults when absent). Returns 0 on success, -1 if no file could be
 * read or written (defaults are still set). */
int config_load(Config *c);
int config_save(const Config *c); /* writes c->path; 0 on success */

#endif
