/* M10 Mesen-HD-pack-compatible custom sprite & tile replacement loader (platform-independent, no ROM data).
 *
 * Reads a player-supplied pack folder containing `hires.txt` + PNG sheets (Mesen HD Pack format for CHR-RAM):
 *   <ver>100
 *   <scale>2                              (1..4; each NES 8x8 tile becomes (8*scale)x(8*scale))
 *   <img>sprites.png                      (sheet index 0, 1, ...)
 *   <tile>imgIdx,chrHex32,palHex8,x,y[,brightness[,defaultTile]]
 *
 * chrHex32: 32 hex digits = 16 bytes of NES 2bpp CHR pattern data (bitplane 0 bytes 0..7, bitplane 1 bytes 8..15).
 * palHex8:  8 hex digits = 4 NES palette indices (color 0..3; FF = transparent color 0 for sprites).
 * defaultTile: Y = fallback replacement for any palette when no exact palette match exists.
 */
#ifndef BTDD_HDPACK_H
#define BTDD_HDPACK_H
#include "nes/ppu.h"
#include <stddef.h>
#include <stdint.h>

/* Optional pure-background planes (Screen.bg_idx, Screen.spr_mask, Screen.emph) used to mask out
 * replaced 1x NES sprite pixels before compositing reshaped/anti-aliased HD replacement tiles. */
typedef struct HdPackBgMask {
    const uint8_t (*bg_idx)[PPU_W];
    const uint8_t (*spr_mask)[PPU_W];
    const uint8_t *emph;
} HdPackBgMask;

#define HDPACK_MAX_SCALE 4
#define HDPACK_MAX_PACKS 32

/* Image loader callback supplied by the host (e.g. SDL_LoadPNG + ARGB8888 convert in btdd_play).
 * Must return a malloc'd ARGB8888 (0xAARRGGBB) buffer of (*w * *h) pixels, or NULL on error. */
typedef uint32_t *(*HdPackImageLoader)(const char *path, int *w, int *h, void *user);

typedef struct HdPackEntry {
    uint8_t chr[16];     /* 16-byte NES 2bpp tile pattern */
    uint8_t pal[4];      /* 4 NES palette indices (pal[0]=0xFF for sprites) */
    uint8_t is_default;  /* 1 = palette-agnostic fallback */
    uint8_t is_bg;       /* 1 = background tile (pal[0] != 0xFF) */
    uint32_t *pixels;    /* (8*scale) x (8*scale) ARGB8888 pixels (pre-multiplied brightness) */
    uint64_t hash;       /* FNV-1a hash of chr[16] */
} HdPackEntry;

typedef struct HdPack {
    int loaded;
    int scale;           /* 1..HDPACK_MAX_SCALE */
    char name[128];
    char dir[1024];
    HdPackEntry *entries;
    int count;
    int cap;
    int has_bg_tiles;
    /* Open-addressing hash tables storing (entry_index + 1), 0 = empty */
    int *exact_ht;       /* keyed by (chr hash, pal[0..3]) */
    int *def_ht;         /* keyed by chr hash only (defaultTile=Y) */
    int ht_mask;         /* power-of-2 size - 1 */
    uint64_t hits_frame; /* replacement tiles drawn on the last rendered frame */
} HdPack;

/* Loads `dir/hires.txt` and its referenced images using `loader`. Returns 0 on success (with at least 1 tile
 * or valid header), -1 on error (writes human-readable reason to err if non-NULL). */
int hdpack_load(HdPack *hp, const char *dir, HdPackImageLoader loader, void *user, char *err, size_t err_len);
void hdpack_free(HdPack *hp);

/* Looks up a replacement tile for 16-byte CHR data and 4-byte NES palette. Returns entry or NULL. */
const HdPackEntry *hdpack_lookup(const HdPack *hp, const uint8_t chr[16], const uint8_t pal[4]);

/* Upscales the base 1x ARGB frame (base_w x PPU_H, pitch base_pitch) by hp->scale into out_argb
 * ((base_w * scale) x (PPU_H * scale), pitch out_pitch), then composites all matching HD replacement
 * sprites. When `scr` is non-NULL, replaced 1x sprite pixels are first restored from pure background
 * (`scr->bg_idx` + `scr->spr_mask`) so reshaped/anti-aliased HD tiles never leave 1x sprite halos.
 * `x_offset` shifts NES pixels right (0 for 256px, WIDE_MARGIN for widescreen). If `oam_override`
 * is non-NULL (256 bytes, e.g. Screen.lag_oam on a torn frame), it is used in place of ppu->oam. */
void hdpack_render_frame(HdPack *hp, const Ppu *ppu, const HdPackBgMask *bg_mask, const uint8_t *oam_override,
                         const uint32_t *base_argb, int base_w, int base_pitch, int x_offset,
                         uint32_t *out_argb, int out_pitch);

/* Scans `root_dir` for immediate subdirectories containing `hires.txt`. Writes up to max_out folder names
 * (each up to 128 bytes) into `names`. Returns the number of packs found. */
int hdpack_scan_dir(const char *root_dir, char names[][128], int max_out);

/* ---- M10 HD Pack Creator / Sprite Sheet Dumper ----
 * Captures unique (16-byte CHR tile, 4-byte sprite palette) pairs from PPU OAM during play or a movie,
 * then writes ready-to-edit RGBA PNG sprite sheets (sprites_00.png, ...) + a Mesen-HD hires.txt. */
typedef struct HdPackDumpTile {
    uint8_t chr[16];
    uint8_t pal[4];
    uint64_t hash;
} HdPackDumpTile;

typedef struct HdPackDumper {
    int scale; /* 1..HDPACK_MAX_SCALE */
    HdPackDumpTile *tiles;
    int count;
    int cap;
    int *ht;
    int ht_mask;
} HdPackDumper;

void hdpack_dump_init(HdPackDumper *d, int scale);
void hdpack_dump_capture_ppu(HdPackDumper *d, const Ppu *ppu, const uint8_t *oam_override);
int hdpack_dump_finish(const HdPackDumper *d, const char *out_dir, char *err, size_t err_len);
void hdpack_dump_free(HdPackDumper *d);

#endif
