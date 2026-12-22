/* Native 16:9 widescreen (424x240): seamless level-map margins, edge-clamped viewport (no black bars at
 * stage starts/ends), full margin sprites + shadows without 256px seam chopping, smooth left-exit glide,
 * and native spawn-edge adjustment so walk-in enemies enter from outside the 424px viewport.
 * Reads the player's ROM through Nes.rom at run time; no game data is stored here. */
#ifndef BTDD_WIDE_H
#define BTDD_WIDE_H
#include "nes/nes.h"
#include "platform/screen.h"
#include <stdint.h>

#define WIDE_MARGIN 84
#define WIDE_W (PPU_W + 2 * WIDE_MARGIN) /* 424: about 16:9 with 8:7 pixels */
#define WIDE_MAX_GHOSTS 8

typedef struct WideTrack {
    uint8_t type;
    uint8_t frame_id;
    uint8_t flags;
    uint8_t height;
    uint8_t char_id;
    int wx, wy, vx;
    int valid;
} WideTrack;

typedef struct WideGhost {
    int active;
    int slot;
    uint8_t frame_id;
    uint8_t flags;
    uint8_t height;
    uint8_t char_id;
    int wx, wy, vx;
    int ttl;
} WideGhost;

typedef struct WideState {
    int dy, dx, have_dy;      /* calibration, kept between frames */
    int retry_wait;           /* frames until the next full search after a miss */
    int sprites;              /* draw entities + shadows in the margins (always on for native widescreen) */
    int hud;                  /* move the status bar halves to the edges */
    int clamp_edges;          /* 1 = clamp 424px viewport inside [0, map_px] (zero stage-edge black void) */
    int hud_lines;            /* last frame: lines treated as the status bar */
    int win_x;                /* X position of the 256px NES window inside [0, WIDE_W) (default WIDE_MARGIN) */
    int view_x;               /* world X of column 0 of the 424px picture */
    /* last frame's statistics */
    int lines_widened;        /* lines whose margins were drawn from the map */
    int margin_entities;      /* entities drawn into the margins */
    int spawns_pushed;        /* total walk-in enemies pushed past the 424px right edge */
    int calib_match;          /* per mille of matching sample pixels at the chosen dx, dy */
    int level, map_cols, map_rows;
    /* tracking for smooth left-exit glide & spawn-edge push-out */
    WideTrack track[15];
    WideGhost ghosts[WIDE_MAX_GHOSTS];
    uint8_t spawn_prev_type[15];
    int last_camx;
    int last_level;
} WideState;

/* Resets transient visual tracking (call on power-on, state load, or rewind). */
void wide_reset(WideState *ws);
/* Native spawn-edge adjustment for local play (call right after nes_run_frame): pushes walk-in enemies
 * that spawn inside the visible right/left margin out past the 424px screen edge so nothing pops in. */
void wide_adjust_spawns(WideState *ws, Nes *nes);
/* Native 16:9 walkable player-X bounds hook (bank 0 $9C89, local play only): widens player right-edge
 * clamp from camx+237 to view_x+WIDE_W-20 (clamped to map end) so there is no invisible right barrier.
 * Returns 1 if it handled the routine and simulated RTS, 0 otherwise. */
int wide_clamp_player_hook(const WideState *ws, Nes *nes, Cpu *cpu);
/* Builds the wide picture (palette indices, emphasis per line in s->emph) from the frame just finished. */
void wide_render(WideState *ws, const Nes *nes, const Screen *s, uint8_t out[PPU_H][WIDE_W]);
/* 0xFFRRGGBB conversion like screen_to_rgb, for a WIDE_W-wide index picture */
void wide_debug(const Nes *nes); /* development: stderr dump of the map/nametable relation */
void wide_to_rgb(const Screen *s, const uint8_t idx[PPU_H][WIDE_W], uint32_t *out, int pitch, int fade);

#endif
