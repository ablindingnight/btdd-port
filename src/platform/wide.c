/* Native 16:9 pure-visual widescreen renderer (see wide.h).
 * Strictly read-only on Nes state (zero RAM mutations; 100% authentic NES gameplay).
 * Reads the player's ROM through Nes.rom at run time (bank 5 level tables, bank 6 sprite tables);
 * no game data is stored here. */
#include "wide.h"
#include "game/btdd_formats.h"
#include "game/btdd_views.h"
#include <string.h>

typedef BtddLevelMap Level;

static uint8_t byte_at(const Nes *n, uint16_t addr)
{
    return btdd_b5_or_ram(n->rom, n->ram, addr);
}

static Level level_of(const Nes *n)
{
    return btdd_level_map_open(n->rom, n->ram);
}

/* Background palette index of world pixel (wx, wy), or -1 outside the map; *opaque = pattern pixel not 0. */
static int map_pixel_o(const Nes *n, const Level *L, int wx, int wy, int *opaque)
{
    int bc = wx >> 5, br = wy >> 5, block, tile, row, bit, pix, q, attr;
    unsigned addr;
    const Ppu *p = &n->ppu;
    if (wx < 0 || wy < 0)
        return -1;
    block = btdd_level_map_block(n->rom, n->ram, L, bc, br);
    if (block < 0)
        return -1;
    tile = btdd_level_map_tile(n->rom, n->ram, L, block, (wx >> 3) & 3, (wy >> 3) & 3);
    row = wy & 7;
    bit = 7 - (wx & 7);
    addr = (((unsigned)p->ctrl & 0x10u) << 8) + (unsigned)tile * 16 + (unsigned)row;
    pix = ((p->chr[addr & 0x1FFF] >> bit) & 1) | (((p->chr[(addr + 8) & 0x1FFF] >> bit) & 1) << 1);
    *opaque = pix != 0;
    if (!pix)
        return p->pal[0] & 0x3F;
    attr = btdd_level_map_attr(n->rom, n->ram, L, block);
    q = ((wy >> 4) & 1) * 2 + ((wx >> 4) & 1);
    return p->pal[((attr >> (q * 2)) & 3) << 2 | pix] & 0x3F;
}

static int map_pixel(const Nes *n, const Level *L, int wx, int wy)
{
    int o;
    return map_pixel_o(n, L, wx, wy, &o);
}

/* Stage 2 ($10 == 5) 96px dynamic scrolling strip pixel via Bank 5 $9E71 screen-sequence remap. */
static int stage2_strip_pixel_o(const Nes *n, const Level *L, int wx, int strip_y, int camy, int *opaque)
{
    int mx = 0, my = 0;
    if (!btdd_stage2_strip_coords(n->rom, wx, strip_y, camy, &mx, &my))
        return -1;
    return map_pixel_o(n, L, mx, my, opaque);
}

static int stage2_line_match(const Nes *n, const Screen *s, const Level *L, int camx, int camy, int y, int strip_y,
                             int step)
{
    int x, hit = 0, all = 0, o = 0;
    if (y < 0 || y >= PPU_H)
        return 0;
    for (x = 16; x < 240; x += step) {
        int m = stage2_strip_pixel_o(n, L, camx + x, strip_y, camy, &o);
        all++;
        if (m >= 0 && m == (s->bg_idx[y][x] & 0x3F))
            hit++;
    }
    return all ? hit * 1000 / all : 0;
}

static int stage2_frame_match(const Nes *n, const Screen *s, const Level *L, int camx, int camy, int y0, int step)
{
    static const int strip_samples[6] = {4, 20, 36, 52, 68, 84};
    int i, sum = 0;
    for (i = 0; i < 6; i++)
        sum += stage2_line_match(n, s, L, camx, camy, y0 + strip_samples[i], strip_samples[i], step);
    return sum / 6;
}

static int stage2_nonbg_hits(const Nes *n, const Screen *s, const Level *L, int camx, int camy, int y0)
{
    static const int strip_samples[6] = {4, 20, 36, 52, 68, 84};
    int i, x, hits = 0, o = 0;
    uint8_t bg0 = n->ppu.pal[0] & 0x3F;
    for (i = 0; i < 6; i++) {
        int y = y0 + strip_samples[i];
        if (y < 0 || y >= PPU_H)
            continue;
        for (x = 16; x < 240; x += 8) {
            int p = s->bg_idx[y][x] & 0x3F;
            if (p != bg0 && stage2_strip_pixel_o(n, L, camx + x, strip_samples[i], camy, &o) == p)
                hits++;
        }
    }
    return hits;
}

/* The background the PPU drew at (x, y), palette index (from Screen.bg_idx so rewind frames calibrate cleanly too). */
static int ppu_bg(const Screen *s, int x, int y)
{
    return s->bg_idx[y][x] & 0x3F;
}

/* Per mille of pixels in [16, 240) of line y that match the map with offsets (camX, wy0). */
static int line_match(const Nes *n, const Screen *s, const Level *L, int camx, int wy, int y, int step)
{
    int x, hit = 0, all = 0;
    for (x = 16; x < 240; x += step) {
        int m = map_pixel(n, L, camx + x, wy);
        all++;
        if (m >= 0 && m == ppu_bg(s, x, y))
            hit++;
    }
    return all ? hit * 1000 / all : 0;
}

static const int sample_lines[] = {40, 72, 104, 136, 168, 200, 224};
#define SAMPLES (int)(sizeof sample_lines / sizeof sample_lines[0])

static int top_k_avg(int v[SAMPLES], int k)
{
    int i, j, sum = 0;
    for (i = 0; i < SAMPLES; i++)
        for (j = i + 1; j < SAMPLES; j++)
            if (v[j] > v[i]) {
                int t = v[i];
                v[i] = v[j];
                v[j] = t;
            }
    for (i = 0; i < k; i++)
        sum += v[i];
    return sum / k;
}

static int frame_match(const Nes *n, const Screen *s, const Level *L, int camx, int camy, int dy)
{
    int i, v[SAMPLES];
    /* Stage 7 ($10 == 6) has a 44px bottom parallax pipe split (y=196..239), so average its top 5 of 7
     * sample lines; all other horizontal stages average all 7 lines so solid black sky rows never mask a
     * 1px vertical shift on the detailed playfield below. */
    int k = (n->ram[0x10] == 0x06) ? 5 : SAMPLES;
    for (i = 0; i < SAMPLES; i++)
        v[i] = line_match(n, s, L, camx, camy + sample_lines[i] + dy, sample_lines[i], 8);
    return top_k_avg(v, k);
}

static int frame_match_fine(const Nes *n, const Screen *s, const Level *L, int camx, int camy, int dy)
{
    int i, v[SAMPLES];
    int k = (n->ram[0x10] == 0x06) ? 5 : SAMPLES;
    for (i = 0; i < SAMPLES; i++)
        v[i] = line_match(n, s, L, camx, camy + sample_lines[i] + dy, sample_lines[i], 4);
    return top_k_avg(v, k);
}

/* Count non-background-color pixels matching the map so a mostly-black fade-in screen cannot falsely lock
 * onto a wrong vertical offset (e.g. dy=-25 on Stage 1 start). */
static int frame_nonbg_hits(const Nes *n, const Screen *s, const Level *L, int camx, int camy, int dy)
{
    int i, x, hits = 0;
    uint8_t bg0 = n->ppu.pal[0] & 0x3F;
    for (i = 0; i < SAMPLES; i++) {
        int y = sample_lines[i], wy = camy + y + dy;
        for (x = 16; x < 240; x += 8) {
            int p = ppu_bg(s, x, y);
            if (p != bg0 && map_pixel(n, L, camx + x, wy) == p)
                hits++;
        }
    }
    return hits;
}

static int compute_viewport(const WideState *ws, const Level *L, int is_stage2, int camx, int *out_win_x)
{
    int map_px = is_stage2 ? (int)(BTDD_STAGE2_SCREENS * 256u) : (L->cols * 32);
    int view_x = camx - WIDE_MARGIN;
    int win_x = WIDE_MARGIN;
    if (ws->clamp_edges && map_px >= WIDE_W) {
        /* Balanced centered 16:9 framing (84px margins on each side), clamped cleanly to [0, map_px - WIDE_W]
         * at stage starts and ends so no black void appears while keeping combat centered in the 4:3 zone. */
        if (view_x < 0)
            view_x = 0;
        if (view_x > map_px - WIDE_W)
            view_x = map_px - WIDE_W;
        win_x = camx - view_x;
        if (win_x < 0) {
            win_x = 0;
            view_x = camx;
        } else if (win_x > WIDE_W - PPU_W) {
            win_x = WIDE_W - PPU_W;
            view_x = camx - win_x;
        }
    }
    if (out_win_x)
        *out_win_x = win_x;
    return view_x;
}

void wide_reset(WideState *ws)
{
    int sprites = ws->sprites, hud = ws->hud, clamp = ws->clamp_edges;
    memset(ws, 0, sizeof *ws);
    ws->sprites = sprites;
    ws->hud = hud;
    ws->clamp_edges = clamp;
    ws->win_x = WIDE_MARGIN;
}

static int draw_margin_sprites(WideState *ws, const Nes *n, int camx, uint8_t out[PPU_H][WIDE_W],
                               const uint8_t *widened, const uint8_t *bg_opaque);

void wide_render(WideState *ws, const Nes *n, const Screen *s, uint8_t out[PPU_H][WIDE_W])
{
    static uint8_t widened[PPU_H], bg_opaque[PPU_H * WIDE_W];
    Level L = level_of(n);
    int is_stage2 = (btdd_stage_id(n->ram) == 0x05u);
    int camx = (int)btdd_cam_x16(n->ram);
    int camy = (int)(int16_t)btdd_cam_y16(n->ram);
    int y, x, best = -1, best_dy = 0, best_dx = 0, dy, hud_end;
    int win_x = WIDE_MARGIN, view_x = camx - WIDE_MARGIN;
    int hide_left8 = !(n->ppu.mask & 0x02);

    /* Align camx to the exact horizontal scroll X the PPU actually rendered on scanline 120 (RAM $8D/$8E
     * is updated mid-frame for the NEXT frame, so using raw RAM lags/leads s->idx by 1-2px while walking
     * and up to 8px on the Stage 2 speeder bike). */
    if (s->play_scroll_valid) {
        int diff = (int)(int8_t)((s->play_scroll_x - (camx & 0xFF)) & 0xFF);
        int lim = is_stage2 ? 12 : 8;
        if (diff >= -lim && diff <= lim)
            camx += diff;
    }

    ws->lines_widened = 0;
    ws->margin_entities = 0;
    memset(widened, 0, sizeof widened);
    memset(bg_opaque, 0, sizeof bg_opaque);
    ws->level = (int)btdd_stage_id(n->ram) | ((int)(btdd_stage5_subarea(n->ram) & 0x7Fu) << 4);
    ws->map_cols = L.cols;
    ws->map_rows = L.rows;
    ws->win_x = WIDE_MARGIN;
    ws->view_x = camx - WIDE_MARGIN;

    if (ws->last_level != ws->level) {
        memset(ws->track, 0, sizeof ws->track);
        memset(ws->ghosts, 0, sizeof ws->ghosts);
        ws->have_dy = 0;
        ws->retry_wait = 0;
        ws->last_level = ws->level;
    }

    /* Fast reject for title screen, cutscenes, transitions, rendering off, or 256px-wide stages
     * (Stage 3 vertical shaft / Stage 4 space). */
    if (!L.ok || !(n->ppu.mask & 0x08) || n->ram[0x14] != 0x80 || btdd_level_id(n->ram) == 0xFEu ||
        L.map_addr < 0x8000u || L.cols * 32 <= PPU_W) {
        for (y = 0; y < PPU_H; y++) {
            memset(out[y], 0x0F, WIDE_MARGIN);
            memcpy(out[y] + WIDE_MARGIN, s->idx[y], PPU_W);
            memset(out[y] + WIDE_MARGIN + PPU_W, 0x0F, WIDE_MARGIN);
        }
        ws->calib_match = 0;
        memset(ws->track, 0, sizeof ws->track);
        memset(ws->ghosts, 0, sizeof ws->ghosts);
        return;
    }

    /* Stage 2 ($10 == 5: Blag Alley + Speeder Bike Tunnel + Big Blag):
     *   - y = 0..hud_end-1: status bar
     *   - y = hud_end..y0-1: 256px-periodic upper parallax band (tile-repeated live BG)
     *   - y = y0..y0+95: 96px dynamic scrolling wall/corridor/tunnel (true 16:9 Bank 5 $9E71 map reconstruction!)
     *   - y = y0+96..239: 256px-periodic lower floor/railing/track (tile-repeated live BG) */
    if (is_stage2) {
        int y0_guess = ws->have_dy ? ws->dy : 61;
        best = stage2_frame_match(n, s, &L, camx + ws->dx, camy, y0_guess, 4);
        best_dy = y0_guess;
        best_dx = ws->dx;
        if (best < 990) {
            int dx, y0;
            for (dx = 0; dx <= 4 && best < 995; dx = dx > 0 ? -dx : -dx + 1) {
                for (y0 = 54; y0 <= 70 && best < 995; y0++) {
                    int m = stage2_frame_match(n, s, &L, camx + dx, camy, y0, 4);
                    if (m > best) {
                        best = m;
                        best_dy = y0;
                        best_dx = dx;
                    }
                }
            }
        }
        if (!ws->have_dy && best >= 900 && stage2_nonbg_hits(n, s, &L, camx + best_dx, camy, best_dy) < 20)
            best = 0;
        ws->calib_match = best;
        if (best < 900) {
            for (y = 0; y < PPU_H; y++) {
                memset(out[y], 0x0F, WIDE_MARGIN);
                memcpy(out[y] + WIDE_MARGIN, s->idx[y], PPU_W);
                memset(out[y] + WIDE_MARGIN + PPU_W, 0x0F, WIDE_MARGIN);
            }
            memset(ws->track, 0, sizeof ws->track);
            memset(ws->ghosts, 0, sizeof ws->ghosts);
            return;
        }
        ws->dy = best_dy;
        ws->dx = best_dx;
        ws->have_dy = 1;
        camx += best_dx;

        view_x = compute_viewport(ws, &L, 1, camx, &win_x);
        ws->win_x = win_x;
        ws->view_x = view_x;

        for (y = 0; y < PPU_H; y++) {
            if (win_x > 0)
                memset(out[y], 0x0F, (size_t)win_x);
            memcpy(out[y] + win_x, s->idx[y], PPU_W);
            if (win_x + PPU_W < WIDE_W)
                memset(out[y] + win_x + PPU_W, 0x0F, (size_t)(WIDE_W - win_x - PPU_W));
        }

        hud_end = (int)n->ppu.oam[0] + 1;
        if (hud_end < 24 || hud_end > 36)
            hud_end = 32;
        ws->hud_lines = hud_end;

        for (y = hud_end; y < PPU_H; y++) {
            int in_strip = (y >= best_dy && y < best_dy + 96);
            ws->lines_widened++;
            widened[y] = 1;
            if (in_strip) {
                int sy = y - best_dy;
                const uint8_t *fb = n->ppu.fb + y * PPU_W;
                for (x = 0; x < win_x; x++) {
                    int o = 0, m = stage2_strip_pixel_o(n, &L, view_x + x, sy, camy, &o);
                    out[y][x] = (uint8_t)(m < 0 ? 0x0F : m);
                    bg_opaque[y * WIDE_W + x] = (uint8_t)(m >= 0 && o);
                }
                for (x = 0; x < PPU_W; x++)
                    bg_opaque[y * WIDE_W + win_x + x] = (uint8_t)!(fb[x] & 0x40u);
                if (hide_left8) {
                    for (x = 0; x < 8; x++) {
                        int o = 0, m = stage2_strip_pixel_o(n, &L, camx + x, sy, camy, &o);
                        if (m >= 0)
                            out[y][win_x + x] = (uint8_t)m;
                        bg_opaque[y * WIDE_W + win_x + x] = (uint8_t)(m >= 0 && o);
                    }
                }
                if (ws->clamp_edges && win_x + PPU_W < WIDE_W) {
                    for (x = PPU_W - 16; x < PPU_W; x++) {
                        int o = 0, m = stage2_strip_pixel_o(n, &L, camx + x, sy, camy, &o);
                        if (m >= 0 && !s->spr_mask[y][x])
                            out[y][win_x + x] = (uint8_t)m;
                        bg_opaque[y * WIDE_W + win_x + x] = (uint8_t)(m >= 0 && o);
                    }
                }
                for (x = 0; x < PPU_W; x++)
                    if (s->spr_mask[y][x])
                        bg_opaque[y * WIDE_W + win_x + x] |= 2u;
                for (x = win_x + PPU_W; x < WIDE_W; x++) {
                    int o = 0, m = stage2_strip_pixel_o(n, &L, view_x + x, sy, camy, &o);
                    out[y][x] = (uint8_t)(m < 0 ? 0x0F : m);
                    bg_opaque[y * WIDE_W + x] = (uint8_t)(m >= 0 && o);
                }
            } else {
                /* Upper parallax window (y < best_dy) and lower 256px-periodic floor/railing (y >= best_dy + 96) */
                const uint8_t *bg_c = s->bg_idx[y];
                const uint8_t *fb = n->ppu.fb + y * PPU_W;
                for (x = 0; x < win_x; x++) {
                    int rx = (x - win_x) & 0xFF;
                    if (hide_left8 && rx < 8)
                        rx += 64;
                    out[y][x] = bg_c[rx] & 0x3Fu;
                    bg_opaque[y * WIDE_W + x] = (uint8_t)!(fb[rx] & 0x40u);
                }
                for (x = 0; x < PPU_W; x++) {
                    bg_opaque[y * WIDE_W + win_x + x] = (uint8_t)!(fb[x] & 0x40u);
                    if (s->spr_mask[y][x])
                        bg_opaque[y * WIDE_W + win_x + x] |= 2u;
                }
                if (hide_left8) {
                    for (x = 0; x < 8; x++) {
                        out[y][win_x + x] = bg_c[x + 64] & 0x3Fu;
                        bg_opaque[y * WIDE_W + win_x + x] = (uint8_t)!(fb[x + 64] & 0x40u);
                    }
                }
                for (x = win_x + PPU_W; x < WIDE_W; x++) {
                    int rx = (x - win_x) & 0xFF;
                    if (hide_left8 && rx < 8)
                        rx += 64;
                    out[y][x] = bg_c[rx] & 0x3Fu;
                    bg_opaque[y * WIDE_W + x] = (uint8_t)!(fb[rx] & 0x40u);
                }
            }
        }
        if (ws->sprites)
            ws->margin_entities = draw_margin_sprites(ws, n, camx, out, widened, bg_opaque);
        if (ws->hud && ws->lines_widened) {
            for (y = 0; y < hud_end; y++) {
                const uint8_t *bg = s->bg_idx[y];
                uint8_t fill = bg[0] & 0x3Fu;
                memset(out[y], fill, WIDE_W);
                for (x = 0; x < PPU_W / 2; x++) {
                    out[y][x] = bg[x] & 0x3Fu;
                    out[y][WIDE_W - PPU_W / 2 + x] = bg[PPU_W / 2 + x] & 0x3Fu;
                }
                for (x = 0; x < PPU_W; x++) {
                    if (s->spr_mask[y][x])
                        out[y][win_x + x] = s->idx[y][x] & 0x3Fu;
                }
            }
        }
        ws->last_camx = camx;
        return;
    }

    /* Fast calibration: check last frame's (dx, dy) first, always refining ±1px vertically when below 995
     * (so a 1px vertical drift during stage-start scroll or screen shake snaps immediately to 1000/1000),
     * then wider shake window (±16px), then full coarse-to-fine search. */
    if (ws->have_dy) {
        best = frame_match_fine(n, s, &L, camx + ws->dx, camy, ws->dy);
        best_dy = ws->dy;
        best_dx = ws->dx;
        if (best < 995) {
            int sh;
            int lim = (best < 960) ? 16 : 2;
            for (sh = 1; sh <= lim && best < 998; sh++) {
                int m1 = frame_match_fine(n, s, &L, camx + ws->dx, camy, ws->dy + sh);
                if (m1 > best) { best = m1; best_dy = ws->dy + sh; best_dx = ws->dx; }
                int m2 = frame_match_fine(n, s, &L, camx + ws->dx, camy, ws->dy - sh);
                if (m2 > best) { best = m2; best_dy = ws->dy - sh; best_dx = ws->dx; }
            }
        }
    }
    if (best < 960 && (!ws->retry_wait || --ws->retry_wait == 0)) {
        int dx;
        for (dx = 0; dx <= 4 && best < 990; dx = dx > 0 ? -dx : -dx + 1) {
            int cbest = -1, cdy = 0;
            for (dy = -288; dy <= 288; dy += 8) {
                int m = frame_match(n, s, &L, camx + dx, camy, dy);
                if (m > cbest) {
                    cbest = m;
                    cdy = dy;
                }
            }
            if (cbest >= 500) {
                int lo = cdy - 8 < -288 ? -288 : cdy - 8;
                int hi = cdy + 8 > 288 ? 288 : cdy + 8;
                for (dy = lo; dy <= hi; dy++) {
                    int m = frame_match_fine(n, s, &L, camx + dx, camy, dy);
                    if (m > best) {
                        best = m;
                        best_dy = dy;
                        best_dx = dx;
                    }
                }
            }
        }
        if (best < 900)
            ws->retry_wait = ws->have_dy ? 1 : 15; /* already calibrated on this level: recover on the very next frame */
    }
    if (!ws->have_dy && best >= 900 && frame_nonbg_hits(n, s, &L, camx + best_dx, camy, best_dy) < 25)
        best = 0; /* wait for visible playfield art before locking initial dy (avoids black-fade false lock) */
    ws->calib_match = best;
    if (best < 900) {
        for (y = 0; y < PPU_H; y++) {
            memset(out[y], 0x0F, WIDE_MARGIN);
            memcpy(out[y] + WIDE_MARGIN, s->idx[y], PPU_W);
            memset(out[y] + WIDE_MARGIN + PPU_W, 0x0F, WIDE_MARGIN);
        }
        memset(ws->track, 0, sizeof ws->track);
        memset(ws->ghosts, 0, sizeof ws->ghosts);
        return;
    }
    ws->dy = best_dy;
    ws->dx = best_dx;
    ws->have_dy = 1;
    camx += best_dx;

    view_x = compute_viewport(ws, &L, 0, camx, &win_x);
    ws->win_x = win_x;
    ws->view_x = view_x;

    /* Copy NES 256px picture into [win_x, win_x + PPU_W) and clear outer margins */
    for (y = 0; y < PPU_H; y++) {
        if (win_x > 0)
            memset(out[y], 0x0F, (size_t)win_x);
        memcpy(out[y] + win_x, s->idx[y], PPU_W);
        if (win_x + PPU_W < WIDE_W)
            memset(out[y] + win_x + PPU_W, 0x0F, (size_t)(WIDE_W - win_x - PPU_W));
    }

    /* status bar band: rows 0..35 above the playfield that are not the map (covers Stage 5's 34px HUD while
     * staying strictly above LEVEL banners at y >= 40) */
    hud_end = 0;
    for (y = 0; y < 36; y++)
        if (line_match(n, s, &L, camx, camy + y + best_dy, y, 2) < 850)
            hud_end = y + 1;
    ws->hud_lines = hud_end;

    /* Playfield is already verified (best >= 900); pre-compute per-row match and detect contiguous multi-row
     * split/parallax bands (>= 12 consecutive mismatched rows) — never a stray 1..11px horizontal black line.
     * On Stage 7 ($10 == 6), the bottom parallax pipe strip (y >= 188) scrolls independently from the Bank 5
     * map, so tile-repeat its live 256px NES BG seamlessly across both margins. */
    {
        int rmatch[PPU_H];
        uint8_t skip_row[PPU_H];
        uint8_t parallax_row[PPU_H];
        int is_parallax_stage = (n->ram[0x10] == 0x06);
        memset(skip_row, 0, sizeof skip_row);
        memset(parallax_row, 0, sizeof parallax_row);
        for (y = hud_end; y < PPU_H; y++)
            rmatch[y] = line_match(n, s, &L, camx, camy + y + best_dy, y, 4);
        for (y = hud_end; y < PPU_H; ) {
            int thresh = (is_parallax_stage && y >= 188) ? 750 : 120;
            if (rmatch[y] < thresh) {
                int y0 = y;
                while (y < PPU_H && rmatch[y] < ((is_parallax_stage && y >= 188) ? 750 : 120))
                    y++;
                if (y - y0 >= 12) {
                    int k;
                    int is_p = (is_parallax_stage && y0 >= 184);
                    for (k = y0; k < y; k++) {
                        skip_row[k] = 1;
                        if (is_p)
                            parallax_row[k] = 1;
                    }
                }
            } else {
                y++;
            }
        }
        for (y = hud_end; y < PPU_H; y++) {
            int wy = camy + y + best_dy;
            if (skip_row[y]) {
                if (parallax_row[y]) {
                    const uint8_t *bg_c = s->bg_idx[y];
                    const uint8_t *fb = n->ppu.fb + y * PPU_W;
                    ws->lines_widened++;
                    widened[y] = 1;
                    for (x = 0; x < win_x; x++) {
                        int rx = (x - win_x) & 0xFF;
                        if (hide_left8 && rx < 8)
                            rx += 64; /* avoid PPUMASK left-8 black bar on 64px-repeating strips */
                        out[y][x] = bg_c[rx] & 0x3Fu;
                        bg_opaque[y * WIDE_W + x] = (uint8_t)!(fb[rx] & 0x40u);
                    }
                    for (x = 0; x < PPU_W; x++) {
                        bg_opaque[y * WIDE_W + win_x + x] = (uint8_t)!(fb[x] & 0x40u);
                        if (s->spr_mask[y][x])
                            bg_opaque[y * WIDE_W + win_x + x] |= 2u;
                    }
                    if (hide_left8) {
                        for (x = 0; x < 8; x++) {
                            out[y][win_x + x] = bg_c[x + 64] & 0x3Fu;
                            bg_opaque[y * WIDE_W + win_x + x] = (uint8_t)!(fb[x + 64] & 0x40u);
                        }
                    }
                    for (x = win_x + PPU_W; x < WIDE_W; x++) {
                        int rx = (x - win_x) & 0xFF;
                        if (hide_left8 && rx < 8)
                            rx += 64;
                        out[y][x] = bg_c[rx] & 0x3Fu;
                        bg_opaque[y * WIDE_W + x] = (uint8_t)!(fb[rx] & 0x40u);
                    }
                }
                continue;
            }
            ws->lines_widened++;
            widened[y] = 1;
            /* Left margin [0, win_x) */
            for (x = 0; x < win_x; x++) {
                int o = 0, m = map_pixel_o(n, &L, view_x + x, wy, &o);
                out[y][x] = (uint8_t)(m < 0 ? 0x0F : m);
                bg_opaque[y * WIDE_W + x] = (uint8_t)(m >= 0 && o);
            }
            /* Record inner NES window background opacity for seamless behind-BG sprites straddling x=256 */
            {
                const uint8_t *fb = n->ppu.fb + y * PPU_W;
                for (x = 0; x < PPU_W; x++)
                    bg_opaque[y * WIDE_W + win_x + x] = (uint8_t)!(fb[x] & 0x40u);
            }
            /* Hidden leftmost 8 pixels of NES window: fill seamlessly with no seam */
            if (hide_left8) {
                for (x = 0; x < 8; x++) {
                    int o = 0, m = map_pixel_o(n, &L, camx + x, wy, &o);
                    if (m >= 0)
                        out[y][win_x + x] = (uint8_t)m;
                    bg_opaque[y * WIDE_W + win_x + x] = (uint8_t)(m >= 0 && o);
                }
            }
            /* Rightmost 16 pixels of the 256px NES window (x=240..255): on single-screen AxROM mirroring the game
             * updates the incoming column's 16x16 nametable attribute cell right before it scrolls into view, creating
             * 16x16 colored attribute-clash squares right along the right seam. Use Screen.spr_mask[][] exact pixel
             * ownership so only verified background pixels are repaired and every sprite pixel stays untouched. */
            if (ws->clamp_edges && win_x + PPU_W < WIDE_W) {
                for (x = PPU_W - 16; x < PPU_W; x++) {
                    int o = 0, m = map_pixel_o(n, &L, camx + x, wy, &o);
                    if (m >= 0 && !s->spr_mask[y][x])
                        out[y][win_x + x] = (uint8_t)m;
                    bg_opaque[y * WIDE_W + win_x + x] = (uint8_t)(m >= 0 && o);
                }
            }
            /* Mark authentic NES PPU sprite pixels (bit 1) so speculative clip_mode=2 draws never clobber them */
            for (x = 0; x < PPU_W; x++)
                if (s->spr_mask[y][x])
                    bg_opaque[y * WIDE_W + win_x + x] |= 2u;
            /* Right margin [win_x + PPU_W, WIDE_W) */
            for (x = win_x + PPU_W; x < WIDE_W; x++) {
                int o = 0, m = map_pixel_o(n, &L, view_x + x, wy, &o);
                out[y][x] = (uint8_t)(m < 0 ? 0x0F : m);
                bg_opaque[y * WIDE_W + x] = (uint8_t)(m >= 0 && o);
            }
        }
    }
    if (ws->sprites)
        ws->margin_entities = draw_margin_sprites(ws, n, camx, out, widened, bg_opaque);
    if (ws->hud && ws->lines_widened) { /* status bar lines at the top: pure BG HUD halves out to the edges */
        for (y = 0; y < hud_end; y++) {
            const uint8_t *bg = s->bg_idx[y];
            uint8_t fill = bg[0] & 0x3Fu;
            memset(out[y], fill, WIDE_W);
            /* Copy pure BG status bar (no jumping sprites on either old or new PPU!) to left & right edges */
            for (x = 0; x < PPU_W / 2; x++) {
                out[y][x] = bg[x] & 0x3Fu;
                out[y][WIDE_W - PPU_W / 2 + x] = bg[PPU_W / 2 + x] & 0x3Fu;
            }
            /* Preserve any foreground sprite (e.g. high-jumping player) at its true world X using exact spr_mask */
            for (x = 0; x < PPU_W; x++) {
                if (s->spr_mask[y][x])
                    out[y][win_x + x] = s->idx[y][x] & 0x3Fu;
            }
        }
    }
    ws->last_camx = camx;
}

/* ---- sprites & shadows in the margins ----
 * Decodes bank 6 frame records (DATA_FORMATS.md section 7; bank 6 sub_8c15) and bank 6 shadows
 * (draw_entity_shadows $816A) for ALL entities overlapping the left/right margins (including entities
 * straddling x=0 or x=256, eliminating seam chopping!), clipped strictly to the margin pixels so the
 * NES 256px window stays pixel-identical. */
#define B6(n, a) ((n)->rom->prg[6][(uint16_t)(a) - 0x8000])
#define REC_LO_PLAYER 0xBFE1
#define REC_HI_PLAYER 0xC192
#define REC_LO_ENEMY 0xC093
#define REC_HI_ENEMY 0xC244
#define REC_LO_ALT 0xC2F6
#define REC_HI_ALT 0xC319
#define REC_MAX_PLAYER 0xB2
#define REC_MAX_ENEMY 0xFF
#define REC_MAX_ALT 0x23
#define CHAR_PALETTE 0x8EBF
#define CHAR_FACE_PALETTE 0x8138
#define SPECIAL_ENT_TABLE 0x8041
#define SCORE_POPUP_TABLE 0x83A6
#define SPARK_TILE_TABLE 0x8B26
#define SPARK_OFFSET_TABLE 0x8E9F
#define WEAPON_OFFSET_TABLE 0xA4F6

/* Bank 6 $8041,y + $AA jump table:
 *   $00 = standard metasprite ($8C15), $24 = standard metasprite + diagonal clip ($80CE)
 *   $09 = radial 8-dot hit sparks / starburst / boss debris ($80B3 -> $8B37)
 *   $0C = 3-tile horizontal score popup & 1UP ($80B6 -> $8359)
 *   $12 = single tile + $DD shadow ($80BC -> $87E3)
 *   $18 = chained/hanging entity + standard metasprite ($80C2 -> $84FC -> $80FD)
 *   $1E = Stage 6 Shadow Boss / red hall metasprite with frame - $1C ($80C8 -> $8AFB) */
static int is_standard_metasprite_type(const Nes *n, uint8_t ent_type)
{
    uint8_t spec = B6(n, SPECIAL_ENT_TABLE + ent_type);
    return spec == 0x00 || spec == 0x24 || spec == 0x18 || spec == 0x1E;
}

static void draw_tile_in_margin(const Ppu *p, const uint8_t *chr16, int tile, int x, int y, uint8_t attr, int pal_sel,
                                int win_x, int clip_mode, int hide_left8, uint8_t out[PPU_H][WIDE_W],
                                const uint8_t *widened, const uint8_t *bg_opaque)
{
    int row, col;
    int inner_lo = win_x + (hide_left8 ? 8 : 0);
    int inner_hi = win_x + PPU_W;

    for (row = 0; row < 8; row++) {
        int yy = y + row, prow = (attr & 0x80) ? 7 - row : row;
        uint8_t lo, hi;
        if (yy < 0 || yy >= PPU_H || !widened[yy])
            continue;
        if (chr16) {
            lo = chr16[prow];
            hi = chr16[prow + 8];
        } else {
            unsigned a = (((unsigned)p->ctrl & 0x08u) << 9) + (unsigned)(tile & 0xFF) * 16 + (unsigned)prow;
            lo = p->chr[a & 0x1FFF];
            hi = p->chr[(a + 8) & 0x1FFF];
        }
        for (col = 0; col < 8; col++) {
            int ox = x + col, bit = (attr & 0x40) ? col : 7 - col, pix;
            if (ox < 0 || ox >= WIDE_W)
                continue;
            if (clip_mode == 1) {
                if (ox >= inner_lo)
                    continue;
            } else if (clip_mode == 0) {
                if (ox >= inner_lo && ox < inner_hi)
                    continue;
            }
            pix = ((lo >> bit) & 1) | (((hi >> bit) & 1) << 1);
            if (!pix)
                continue;
            if ((attr & 0x20) && (bg_opaque[yy * WIDE_W + ox] & 1u))
                continue;
            if (clip_mode == 2 && (bg_opaque[yy * WIDE_W + ox] & 2u))
                continue;
            out[yy][ox] = p->pal[0x10 | pal_sel << 2 | pix] & 0x3F;
        }
    }
}

static void draw_score_popup_raw(const Nes *n, uint8_t id, int ox, int sy, int win_x, int clip_mode, int hide_left8,
                                 uint8_t out[PPU_H][WIDE_W], const uint8_t *widened, const uint8_t *bg_opaque)
{
    int idx = (int)id * 4, k, x0;
    if (idx < 0 || idx > 36)
        return;
    x0 = ox - (int)B6(n, SCORE_POPUP_TABLE + idx);
    for (k = 0; k < 3; k++) {
        uint8_t tile = B6(n, SCORE_POPUP_TABLE + idx + 1 + k);
        if (!tile)
            break;
        draw_tile_in_margin(&n->ppu, NULL, tile, x0 + k * 8, sy + 1, 0x02, 2, win_x, clip_mode, hide_left8, out,
                            widened, bg_opaque);
    }
}

/* Bank 6 $8B37 (draw_entity_sprite, spec $09): 8-dot radial hit sparks / starburst / boss debris */
static void draw_radial_sparks_raw(const Nes *n, int slot, int ox, int sy_ground, int win_x, int clip_mode,
                                   int hide_left8, uint8_t out[PPU_H][WIDE_W], const uint8_t *widened,
                                   const uint8_t *bg_opaque)
{
    int phase = n->ram[0x0B] & 1;
    int r = (int)n->ram[0x04DF + slot];
    uint8_t stg = n->ram[0x10];
    uint8_t attr = 0x02;
    uint8_t tile;
    int tbl_off, k;

    if (stg == 0x04) {
        int tidx = ((int)n->ram[0x0593 + slot] >> 4) + 1;
        attr = (uint8_t)((n->ram[0x1A] + r + slot) & 0x03);
        tile = B6(n, SPARK_TILE_TABLE + (tidx <= 16 ? tidx : 16));
    } else if (stg == 0x03 && n->ram[0xC7] == 0x01) {
        attr = (uint8_t)((n->ram[0x1A] & 0xC0u) + 0x03u);
        phase = slot & 1;
        tile = (uint8_t)((slot & 3) + 0x99);
    } else {
        tile = B6(n, SPARK_TILE_TABLE);
    }

    if (phase) {
        int half = r >> 1;
        int qtr = half >> 1;
        int c = half & 1;
        r = (qtr + half + c) & 0xFF;
        tbl_off = 0x10;
    } else {
        tbl_off = 0x00;
    }

    for (k = 0; k < 8; k++) {
        uint8_t bx = B6(n, SPARK_OFFSET_TABLE + tbl_off + k * 2);
        uint8_t by = B6(n, SPARK_OFFSET_TABLE + tbl_off + k * 2 + 1);
        int dx = 0, dy = 0;
        if (bx) {
            int mag = (bx & 1) ? (r >> 1) : r;
            dx = (bx & 0x80) ? -mag : mag;
        }
        if (by) {
            int mag = (by & 1) ? (r >> 1) : r;
            dy = (by & 0x80) ? -mag : mag;
        }
        draw_tile_in_margin(&n->ppu, NULL, tile, ox + dx, sy_ground + dy + 1, attr, attr & 3, win_x, clip_mode,
                            hide_left8, out, widened, bg_opaque);
    }
}

/* Bank 6 $87E3 (load_entity_sprite_data, spec $12): single sprite tile + $DD shadow */
static void draw_single_tile_shadow_raw(const Nes *n, int slot, int ox, int sy_ground, int sy_anchor, int win_x,
                                        int clip_mode, int hide_left8, uint8_t out[PPU_H][WIDE_W],
                                        const uint8_t *widened, const uint8_t *bg_opaque)
{
    uint8_t tile = n->ram[0x04DF + slot];
    uint8_t attr = (uint8_t)(n->ram[0x04A3 + slot] & 0x03u);
    draw_tile_in_margin(&n->ppu, NULL, 0xDD, ox, sy_ground + 1, 0x00, 0, win_x, clip_mode, hide_left8, out, widened,
                        bg_opaque);
    if (sy_anchor >= 0 && sy_anchor < 248)
        draw_tile_in_margin(&n->ppu, NULL, tile, ox, sy_anchor + 1, attr, attr & 3, win_x, clip_mode, hide_left8, out,
                            widened, bg_opaque);
}

static void draw_entity_shadow_raw(const Nes *n, int ox, int sy_ground, uint8_t height, uint8_t flags, int win_x,
                                   int clip_mode, int hide_left8, uint8_t out[PPU_H][WIDE_W],
                                   const uint8_t *widened, const uint8_t *bg_opaque)
{
    int spread, y;
    uint8_t attr_r, attr_l;
    if (!height || (flags & 0x08))
        return;
    spread = height >> 4;
    if (spread > 3)
        spread = 3;
    y = sy_ground + 6; /* OAM Y = ent_pos_depth + 5, +1 for NES sprite line offset */
    attr_r = (uint8_t)((flags << 2) & 0x20);
    attr_l = (uint8_t)(attr_r | 0x40);
    /* Left half & right half of shadow (tile 0 in sprite pattern table, palette 0) */
    draw_tile_in_margin(&n->ppu, NULL, 0, ox - spread, y, attr_l, 0, win_x, clip_mode, hide_left8, out, widened,
                        bg_opaque);
    draw_tile_in_margin(&n->ppu, NULL, 0, ox + spread - 8, y, attr_r, 0, win_x, clip_mode, hide_left8, out, widened,
                        bg_opaque);
}

static const uint8_t *player_chr_bank2(const Nes *n, uint8_t id, int slot, int tile)
{
    uint16_t tbl = (id & 0x80u) ? 0xFF07u : 0xFE07u;
    uint8_t idx2 = (uint8_t)((id << 1) & 0xFFu);
    uint16_t b2ptr = (uint16_t)(n->rom->prg[2][tbl - 0x8000u + idx2] |
                                (n->rom->prg[2][tbl + 1u - 0x8000u + idx2] << 8));
    int base_tile = (slot == 1) ? 0x11 : 0x01;
    int t_off = tile - base_tile;
    if (t_off < 0 || t_off >= 16 || b2ptr < 0x8000u || (uint32_t)(b2ptr - 0x8000u) + (uint32_t)(t_off + 1) * 16u > 0x8000u)
        return NULL;
    return &n->rom->prg[2][(b2ptr - 0x8000u) + t_off * 16];
}

typedef struct WideSprItem {
    int tile, x, y, pal_sel;
    uint8_t attr;
    const uint8_t *chr16;
} WideSprItem;

static uint16_t draw_entity_group(const Nes *n, int slot, uint8_t id, int flags, int flip, uint8_t char_id, int ax,
                                  int ay, uint8_t base, uint16_t rec, int win_x, int view_x, int apply_st6_pillars,
                                  uint8_t ent_y_lo, int clip_mode, int hide_left8, uint8_t out[PPU_H][WIDE_W],
                                  const uint8_t *widened, const uint8_t *bg_opaque)
{
    WideSprItem items[64];
    int k, count, n_items = 0, is_player_seq = 0, face_cnt = 0;
    uint8_t hdr, seq_tile = 0, face_pal = 0;
    uint8_t base_attr = (uint8_t)(base ^ flags);

    if (rec < 0x8000 || rec > 0xFFFE)
        return 0;
    hdr = B6(n, rec++);
    if (!hdr)
        return rec;
    if (hdr & 0x80) {
        count = hdr & 0x7F;
        if (rec < 0x8000)
            return 0;
        seq_tile = B6(n, rec++);
        if (seq_tile < 3) { /* player marker (bank 6 @L8DC6..@L8DFC + $813D): per-character palette & P2 +$10 tile bank */
            is_player_seq = 1;
            face_cnt = base_attr & 0x0Fu;
            face_pal = B6(n, CHAR_FACE_PALETTE + (char_id & 7)) & 3;
            if (n->ram[0x10] != 0x04) {
                uint8_t cp = B6(n, CHAR_PALETTE + (char_id & 7)) & 3;
                base_attr = (uint8_t)((base_attr & 0xFCu) | cp);
            } else {
                face_cnt = 0;
            }
            if (id == 0x42 || (id == 0x54 && !(n->ram[0x0B] & 1)))
                base_attr = (uint8_t)((base_attr & 0xFCu) ^ 0x02u);
            if (slot == 1)
                seq_tile |= 0x10u;
        }
    } else {
        count = hdr;
        seq_tile = 0;
    }

    for (k = 0; k < count && n_items < 64; k++) {
        int t, x, y, pal_sel;
        uint8_t attr;
        if (rec < 0x8000 || rec > 0xFFFC)
            break;
        if (seq_tile) {
            t = seq_tile; /* bank 6 @L8E1B: lda $98; inc $98; sta $0201 (post-increment!) */
            seq_tile = (uint8_t)(seq_tile + 1);
        } else {
            t = B6(n, rec++);
        }
        x = B6(n, rec++);
        y = B6(n, rec++);
        attr = (base_attr & 0x80) ? (uint8_t)(B6(n, rec++) ^ flags) : base_attr;
        x = flip ? ax - x : ax + x;
        y = ay - y + 1; /* OAM Y is one line above the picture */
        if (apply_st6_pillars && btdd_stage6_red_hall_pillar_behind(n->rom, ent_y_lo, view_x + x))
            attr |= 0x20u;
        pal_sel = (is_player_seq && k < face_cnt) ? (int)face_pal : (attr & 3);
        items[n_items].tile = t;
        items[n_items].x = x;
        items[n_items].y = y;
        items[n_items].pal_sel = pal_sel;
        items[n_items].attr = attr;
        /* Read player tiles straight from bank 2 so sprinting across x=256 has zero 1-frame CHR lag */
        items[n_items].chr16 = (is_player_seq && slot < 2) ? player_chr_bank2(n, id, slot, t) : NULL;
        n_items++;
    }
    /* Draw in reverse OAM order so lower indices (e.g. player face overlay tiles) stay on top */
    for (k = n_items - 1; k >= 0; k--)
        draw_tile_in_margin(&n->ppu, items[k].chr16, items[k].tile, items[k].x, items[k].y, items[k].attr,
                            items[k].pal_sel, win_x, clip_mode, hide_left8, out, widened, bg_opaque);
    return rec;
}

static int oam_has_near(const uint8_t oam[256], int sx, int sy)
{
    int i;
    for (i = 4; i < 256; i += 4) { /* skip sprite 0 (HUD split) */
        int oy = (int)oam[i], ox = (int)oam[i + 3];
        if (oy >= 0xEF)
            continue;
        if (ox >= sx - 20 && ox <= sx + 20 && oy >= sy - 24 && oy <= sy + 24)
            return 1;
    }
    return 0;
}

static void draw_entity_raw(const Nes *n, int slot, uint8_t etype, uint8_t id, uint8_t flags_in, uint8_t char_id,
                            int ox, int sy, int win_x, int view_x, int clip_mode, int clamp_edges, int hide_left8,
                            uint8_t out[PPU_H][WIDE_W], const uint8_t *widened, const uint8_t *bg_opaque)
{
    int flags = flags_in & 0x63, flip = flags & 0x40;
    int apply_st6_pillars = 0;
    uint8_t ent_y_lo = (slot >= 0 && slot < 15) ? n->ram[0x041C + slot] : 0xFFu;
    uint16_t rec, next_rec;
    uint8_t base;
    int ax, ay;
    if (!id)
        return;
    if (slot >= 2 && B6(n, SPECIAL_ENT_TABLE + etype) == 0x1Eu) {
        /* Bank 6 $8AFB (spec == $1E): frame - $1C into ALT table ($C2F6/$C319) + $A2DE red-hall pillar behind-BG */
        rec = btdd_metasprite_record_addr(n->rom, BTDD_MSPR_ALT, (uint8_t)(id - 0x1Cu));
        apply_st6_pillars = 1;
    } else if (etype == 0x5B || etype == 0x26) {
        rec = btdd_metasprite_record_addr(n->rom, BTDD_MSPR_ALT, id);
    } else if (slot < 2) {
        rec = btdd_metasprite_record_addr(n->rom, BTDD_MSPR_PLAYER, id);
    } else {
        rec = btdd_metasprite_record_addr(n->rom, BTDD_MSPR_ENEMY, id);
    }
    if (rec < 0x8000 || rec > 0xFFFB)
        return;
    ax = flip ? ox + B6(n, rec) - 7 : ox - B6(n, rec);
    /* Bank 6 @L8D6D..@L8D7E early-culls any entity whose 8-bit anchor wraps outside [0, 256) (e.g. a
     * left-facing enemy at sx=248..255 whose flipped anchor exceeds 255). When that happens AND the NES
     * PPU actually drew nothing in OAM at this spot, allow margin rendering to complete its tiles across
     * the x=256 boundary (preventing both chopped limbs AND 1-frame double images). */
    if (clamp_edges && clip_mode == 0) {
        int nes_ax = ax - win_x;
        if ((nes_ax < 0 || nes_ax >= PPU_W) && !oam_has_near(n->ppu.oam, ox - win_x, sy))
            clip_mode = 2;
    }
    ay = sy + (int8_t)B6(n, rec + 1);
    base = B6(n, rec + 2);
    next_rec = draw_entity_group(n, slot, id, flags, flip, char_id, ax, ay, base, (uint16_t)(rec + 3), win_x, view_x,
                                 apply_st6_pillars, ent_y_lo, clip_mode, hide_left8, out, widened, bg_opaque);
    /* bank 6 @L8D03..@L8D1A: player Smash Hit frames ($1A / $1E) append a second sprite group right after the first */
    if (slot < 2 && (id == 0x1A || id == 0x1E) && next_rec >= 0x8000)
        draw_entity_group(n, slot, id, flags, flip, char_id, ax, ay, base, next_rec, win_x, view_x, 0, ent_y_lo,
                          clip_mode, hide_left8, out, widened, bg_opaque);
}

/* Bank 6 @L8C38..@L8CF8: held weapon / stick / dynamite overlay for players (ent_flags_4b2 & 0x20) */
static void draw_player_weapon_raw(const Nes *n, int slot, uint8_t id, uint8_t flags_in, uint8_t char_id, int ox,
                                   int sy, int win_x, int view_x, int clip_mode, int clamp_edges, int hide_left8,
                                   uint8_t out[PPU_H][WIDE_W], const uint8_t *widened, const uint8_t *bg_opaque)
{
    uint8_t wtype, attr, tile;
    uint16_t tbl;
    int flip, y_start, k;
    if (slot >= 2 || !(n->ram[0x04B2 + slot] & 0x20u) || !id)
        return;
    if (id >= 0x26 && id < 0x29) {
        /* Bank 6 @L8C15: $26 -> $AE, $27 -> $AF, $28 -> $B0 (clc; adc #$88) */
        draw_entity_raw(n, slot, 0, (uint8_t)((id - 0x26) + 0xAE), flags_in, char_id, ox, sy, win_x, view_x,
                        clip_mode, clamp_edges, hide_left8, out, widened, bg_opaque);
        return;
    }
    wtype = n->ram[0x05B9 + slot];
    attr = (uint8_t)((flags_in & 0x60u) | 0x02u);
    flip = (flags_in & 0x40u) != 0;
    tile = 0xDA;
    if ((id >= 0x68 && id < 0x70) || (id >> 1) == 0x53 || (id >> 1) == 0x2C)
        tile = 0xBB;
    y_start = 0;
    if (wtype == 0x35) {
        tile = (tile >= 0xD0) ? 0x8B : 0x8E;
        y_start = 2;
    }
    tbl = (uint16_t)(WEAPON_OFFSET_TABLE + (unsigned)id * 4u);
    if (tbl < 0x8000u || tbl > 0xFFFCu)
        return;
    for (k = y_start; k < 4; k += 2) {
        int8_t dx = (int8_t)B6(n, tbl + k);
        int8_t dy = (int8_t)B6(n, tbl + k + 1);
        int tx = flip ? (ox - 7 - (int)dx) : (ox + (int)dx);
        int ty = sy + (int)dy + 1;
        draw_tile_in_margin(&n->ppu, NULL, tile, tx, ty, attr, attr & 3, win_x, clip_mode, hide_left8, out, widened,
                            bg_opaque);
    }
}

static int entity_screen_y(const Nes *n, int slot, int camy)
{
    /* Exact 6502 arithmetic from bank 0 @L8719..@L8743: when $DF != 0, eor #$FF; sec; adc lo; bcc +; inc hi
     * adds unsigned (256 - $DF) with carry into the high byte (e.g. $DF=$FA -> +6, never -250). */
    int wy = (n->ram[0x041C + slot] | (n->ram[0x040D + slot] << 8)) -
             (n->ram[0x043A + slot] | (n->ram[0x042B + slot] << 8));
    if (n->ram[0xDF])
        wy += 256 - (int)n->ram[0xDF];
    wy += (int)n->ram[0x0476 + slot];
    return (int16_t)(wy - camy);
}

static int draw_margin_sprites(WideState *ws, const Nes *n, int camx, uint8_t out[PPU_H][WIDE_W],
                               const uint8_t *widened, const uint8_t *bg_opaque)
{
    int drawn = 0;
    int slot, k, camy = (int16_t)(n->ram[0x8F] | (n->ram[0x90] << 8));
    int win_x = ws->win_x, view_x = ws->view_x;
    int hide_left8 = !(n->ppu.mask & 0x02);
    int votes[5] = {0}, ddy = 0;

    if (!(n->ppu.mask & 0x10) || (n->ppu.ctrl & 0x20)) /* sprites off, or 8x16 sprites (not handled) */
        return 0;

    /* Align vertical offset (-2..2) against the game's own screen Y ($0494) of on-screen entities */
    for (slot = 0; slot < 15; slot++) {
        int wx = n->ram[0x03FE + slot] | (n->ram[0x03EF + slot] << 8), sx = (int16_t)(wx - camx), sy, d;
        if (!n->ram[0x03C2 + slot] || sx < 0 || sx >= PPU_W || !n->ram[0x0494 + slot])
            continue;
        sy = entity_screen_y(n, slot, camy);
        d = (int8_t)(uint8_t)(n->ram[0x0494 + slot] - (sy & 0xFF));
        if (d >= -2 && d <= 2)
            votes[d + 2]++;
    }
    for (k = 0; k < 5; k++)
        if (votes[k] > votes[ddy + 2])
            ddy = k - 2;

    /* Update entity tracking & spawn left-exit visual glide ghosts only on genuine left-edge camera culls
     * (slot actually emptied, not dying/exploding, and moving left or scrolled past — never on slot reuse). */
    for (slot = 2; slot < 15; slot++) {
        uint8_t t = n->ram[0x03C2 + slot];
        WideTrack *tr = &ws->track[slot];
        if (t && is_standard_metasprite_type(n, t)) {
            int wx = n->ram[0x03FE + slot] | (n->ram[0x03EF + slot] << 8);
            int sy = entity_screen_y(n, slot, camy) + ddy;
            int vx = tr->valid && tr->type == t ? (int16_t)(wx - tr->wx) : 0;
            if (vx < -12 || vx > 12)
                vx = 0;
            tr->type = t;
            tr->frame_id = n->ram[0x03D1 + slot];
            tr->flags = n->ram[0x04A3 + slot];
            tr->st575 = n->ram[0x0575 + slot];
            tr->height = n->ram[0x0476 + slot];
            tr->char_id = n->ram[0x05F0 + slot];
            tr->wx = wx;
            tr->wy = sy;
            tr->vx = vx;
            tr->valid = 1;
        } else if (tr->valid) {
            int last_ox = (int16_t)(tr->wx - view_x);
            int cam_dx = camx - ws->last_camx;
            /* Only glide when the slot actually became empty (t == 0), entity was not in death/blink
             * state, and was genuinely moving left (vx < 0) or left behind by rightward camera scroll. */
            if (t == 0 && !(tr->st575 & 0x80u) && win_x > 8 && tr->frame_id && last_ox >= -16 &&
                last_ox < win_x + 12 && (tr->vx < 0 || cam_dx > 0)) {
                for (k = 0; k < WIDE_MAX_GHOSTS; k++) {
                    if (!ws->ghosts[k].active) {
                        WideGhost *g = &ws->ghosts[k];
                        g->active = 1;
                        g->slot = slot;
                        g->etype = tr->type;
                        g->frame_id = tr->frame_id;
                        g->flags = tr->flags;
                        g->height = tr->height;
                        g->char_id = tr->char_id;
                        g->wx = tr->wx;
                        g->wy = tr->wy;
                        g->vx = tr->vx < -1 ? tr->vx : -1;
                        g->ttl = 28;
                        break;
                    }
                }
            }
            tr->valid = 0;
            tr->type = 0;
        }
    }

    /* Draw left-exit glide ghosts strictly inside the left margin [0, win_x) */
    for (k = 0; k < WIDE_MAX_GHOSTS; k++) {
        WideGhost *g = &ws->ghosts[k];
        int ox;
        if (!g->active)
            continue;
        g->wx += g->vx;
        g->ttl--;
        ox = (int16_t)(g->wx - view_x);
        if (g->ttl <= 0 || ox < -40 || ox >= win_x + 24) {
            g->active = 0;
            continue;
        }
        draw_entity_shadow_raw(n, ox, g->wy, g->height, g->flags, win_x, 1, hide_left8, out, widened, bg_opaque);
        draw_entity_raw(n, g->slot, g->etype, g->frame_id, g->flags, g->char_id, ox, g->wy - (int)g->height, win_x,
                        view_x, 1, 0, hide_left8, out, widened, bg_opaque);
        drawn++;
    }

    /* Draw all active entities overlapping either margin (including straddling x=0 / x=256 for seamless edges!) */
    for (slot = 14; slot >= 0; slot--) { /* lower slots end up on top */
        int wx, sx, ox, sy_ground, sy_anchor;
        if (!n->ram[0x03C2 + slot])
            continue;
        wx = n->ram[0x03FE + slot] | (n->ram[0x03EF + slot] << 8);
        sx = (int16_t)(wx - camx);
        ox = (int16_t)(wx - view_x);
        if (ox < -64 || ox >= WIDE_W + 64)
            continue;
        /* Skip entities safely in the middle of the NES window that cannot possibly touch either margin */
        if (sx >= 48 && sx < PPU_W - 48)
            continue;
        /* If the NES PPU culled this entity (ent_flags_4a3 bit 7), allow drawing its straddling tiles inside
         * the 256px window too so crossing x=256 is 100% seamless with zero disappearing limbs. */
        {
            uint8_t etype = n->ram[0x03C2 + slot];
            uint8_t spec = (slot < 2) ? 0x00 : B6(n, SPECIAL_ENT_TABLE + etype);
            uint8_t eflags = n->ram[0x04A3 + slot];
            uint8_t st575 = n->ram[0x0575 + slot];
            int clip_mode;
            /* Honor bank 6 @L8101..@L810E invulnerability / death blink skip */
            if (spec == 0x00 && ((st575 & 0x80u) ? ((st575 >> 3) & 1u) : (st575 >= 0x20u && (st575 & 1u))))
                continue;
            sy_ground = entity_screen_y(n, slot, camy) + ddy;
            sy_anchor = sy_ground - (int)n->ram[0x0476 + slot];
            clip_mode = (ws->clamp_edges && (eflags & 0x80u) && sx >= -48 && sx < PPU_W + 48 &&
                         !oam_has_near(n->ppu.oam, sx, sy_anchor))
                            ? 2
                            : 0;
            if (spec == 0x0C) {
                /* Bank 6 $80B6 -> $8359: floating score popups (100..5000) & 1UP */
                if (ws->clamp_edges && (sx < 12 || sx >= PPU_W - 12) && !oam_has_near(n->ppu.oam, sx, sy_anchor))
                    clip_mode = 2;
                draw_score_popup_raw(n, n->ram[0x03D1 + slot], ox, sy_anchor, win_x, clip_mode, hide_left8, out,
                                     widened, bg_opaque);
            } else if (spec == 0x09) {
                /* Bank 6 $80B3 -> $8B37: radial 8-dot hit sparks / starburst / boss debris */
                draw_radial_sparks_raw(n, slot, ox, sy_ground, win_x, clip_mode, hide_left8, out, widened, bg_opaque);
            } else if (spec == 0x12) {
                /* Bank 6 $80BC -> $87E3: single sprite tile + $DD shadow */
                draw_single_tile_shadow_raw(n, slot, ox, sy_ground, sy_anchor, win_x, clip_mode, hide_left8, out,
                                            widened, bg_opaque);
            } else if (spec == 0x00 || spec == 0x24 || spec == 0x18 || spec == 0x1E) {
                /* Bank 6 $A381 (spec $24 / type $4F): when ent_timer_584 bit 7 is set, Bank 6 applies a
                 * diagonal OAM clip pass after drawing; skip speculative margin extension while clipping. */
                if (spec == 0x24 && (n->ram[0x0584 + slot] & 0x80u))
                    continue;
                draw_entity_shadow_raw(n, ox, sy_ground, n->ram[0x0476 + slot], eflags, win_x, clip_mode, hide_left8,
                                       out, widened, bg_opaque);
                draw_entity_raw(n, slot, etype, n->ram[0x03D1 + slot], eflags, n->ram[0x05F0 + slot], ox, sy_anchor,
                                win_x, view_x, clip_mode, ws->clamp_edges, hide_left8, out, widened, bg_opaque);
                if (slot < 2)
                    draw_player_weapon_raw(n, slot, n->ram[0x03D1 + slot], eflags, n->ram[0x05F0 + slot], ox,
                                           sy_anchor, win_x, view_x, clip_mode, ws->clamp_edges, hide_left8, out,
                                           widened, bg_opaque);
            } else {
                continue; /* custom OAM drawer in bank 6 ($8041 != 0): $03D1 is not a $C093 metasprite ID */
            }
        }
        if (sx < 0 || sx >= PPU_W)
            drawn++;
    }
    return drawn;
}

#include <stdio.h>
#include <stdlib.h>
/* WIDE_DEBUG=1: which map column / row offset the nametable's middle column really shows (development aid) */
static void debug_dump(const Nes *n, const Level *L)
{
    const uint8_t *nt = n->ppu.nt[n->ppu.nt_page];
    int camx = n->ram[0x8D] | n->ram[0x8E] << 8, camy = (int16_t)(n->ram[0x8F] | n->ram[0x90] << 8);
    int tx = ((camx >> 3) + 16) & 31, bc, br, sub, best = 0, bbc = -1, bbr = -1, bsub = 0, off;
    fprintf(stderr, "wide debug: level %02X EA %02X cam %d,%d BE %d map $%04X blocks $%04X attr $%04X rows %d $89=%02X\n",
            n->ram[0x10], n->ram[0xEA], camx, camy, L->cols, L->map_addr, L->blocks_addr, L->attr_addr, L->rows, n->ram[0x89]);
    for (bc = 0; bc < L->cols; bc++)
        for (sub = 0; sub < 4; sub++)
            for (off = -40; off < 40; off++) {
                int ty, hit = 0;
                for (ty = 0; ty < 30; ty++) {
                    int wty = ty + off;
                    uint8_t block;
                    br = wty >> 2;
                    if (wty < 0 || br >= L->rows)
                        continue;
                    block = byte_at(n, (uint16_t)(L->map_addr + br * L->cols + bc));
                    if (byte_at(n, (uint16_t)(L->blocks_addr + block * 16 + (wty & 3) * 4 + sub)) == nt[ty * 32 + tx])
                        hit++;
                }
                if (hit > best) {
                    best = hit;
                    bbc = bc;
                    bsub = sub;
                    bbr = off;
                }
            }
    fprintf(stderr, "wide debug: nt column %d best = map column %d tile %d (world tile col %d), row offset %d tiles, %d/30 rows\n",
            tx, bbc, bsub, bbc * 4 + bsub, bbr, best);
    fprintf(stderr, "wide debug: camera tile col +16 = %d\n", (camx >> 3) + 16);
}

void wide_debug(const Nes *n)
{
    Level L = level_of(n);
    if (L.ok)
        debug_dump(n, &L);
}

void wide_to_rgb(const Screen *s, const uint8_t idx[PPU_H][WIDE_W], uint32_t *out, int pitch, int fade)
{
    int x, y;
    screen_index_to_rgb(&idx[0][0], WIDE_W, s->emph, WIDE_W, PPU_H, out, pitch);
    if (!fade)
        return;
    for (x = 0; x < 40; x++) { /* outer 40 pixels of each margin: 35% .. 100% */
        unsigned f = 90 + (unsigned)x * (256 - 90) / 40;
        for (y = 0; y < PPU_H; y++) {
            uint32_t *a = &out[y * pitch + x], *b = &out[y * pitch + WIDE_W - 1 - x];
            *a = 0xFF000000u | ((((*a >> 16) & 0xFF) * f >> 8) << 16) | ((((*a >> 8) & 0xFF) * f >> 8) << 8) |
                 ((*a & 0xFF) * f >> 8);
            *b = 0xFF000000u | ((((*b >> 16) & 0xFF) * f >> 8) << 16) | ((((*b >> 8) & 0xFF) * f >> 8) << 8) |
                 ((*b & 0xFF) * f >> 8);
        }
    }
}
