/* Native 16:9 widescreen renderer + spawn-edge adjustment (see wide.h).
 * Reads the player's ROM through Nes.rom at run time (bank 5 level tables, bank 6 sprite tables);
 * no game data is stored here. */
#include "wide.h"
#include <string.h>

/* bank 5 level tables (DATA_FORMATS.md section 1): block set lo/hi, attributes lo/hi, map lo/hi, by level */
#define T_BLOCKS_LO 0xA4A1
#define T_BLOCKS_HI 0xA4AE
#define T_ATTR_LO 0xA4BB
#define T_ATTR_HI 0xA4C8
#define T_MAP_LO 0xA4D5
#define T_MAP_HI 0xA4E2

typedef struct Level {
    int ok;
    uint16_t map, blocks, attr; /* CPU addresses (bank 5) or RAM addresses (< $0800) */
    int cols, rows;
} Level;

static uint8_t byte_at(const Nes *n, uint16_t addr)
{
    if (addr < 0x0800)
        return n->ram[addr];
    if (addr >= 0x8000)
        return n->rom->prg[5][addr - 0x8000];
    return 0;
}

static uint8_t b5(const Nes *n, uint16_t addr)
{
    return n->rom->prg[5][addr - 0x8000];
}

static Level level_of(const Nes *n)
{
    Level L;
    int idx = n->ram[0x10];
    memset(&L, 0, sizeof L);
    if (n->ram[0xEA] && !(n->ram[0xEA] & 0x80))
        idx = n->ram[0xEA] + 9; /* stage-5 sub-areas (as bank 5 sub_a305) */
    if (idx < 0 || idx > 12)
        return L;
    L.map = (uint16_t)(b5(n, (uint16_t)(T_MAP_LO + idx)) | b5(n, (uint16_t)(T_MAP_HI + idx)) << 8);
    L.blocks = (uint16_t)(n->ram[0xBC] | n->ram[0xBD] << 8); /* live pointers set by bank 5 sub_a452 */
    L.attr = (uint16_t)(n->ram[0xBA] | n->ram[0xBB] << 8);
    L.cols = n->ram[0xBE];
    if (!L.cols || L.blocks < 0x8000 || L.attr < 0x8000)
        return L;
    if (L.map < 0x0800) /* level 4: map in RAM $0600-$067F */
        L.rows = (0x0680 - L.map) / L.cols;
    else if (L.map >= 0x8000 && L.blocks > L.map) /* the map is followed by its block set */
        L.rows = (L.blocks - L.map) / L.cols;
    L.ok = L.rows > 0;
    return L;
}

/* Background palette index of world pixel (wx, wy), or -1 outside the map; *opaque = pattern pixel not 0. */
static int map_pixel_o(const Nes *n, const Level *L, int wx, int wy, int *opaque)
{
    int bc = wx >> 5, br = wy >> 5, tile, row, bit, pix, q, attr;
    uint8_t block;
    unsigned addr;
    const Ppu *p = &n->ppu;
    if (wx < 0 || wy < 0 || bc >= L->cols || br >= L->rows)
        return -1;
    block = byte_at(n, (uint16_t)(L->map + br * L->cols + bc));
    tile = byte_at(n, (uint16_t)(L->blocks + block * 16 + ((wy >> 3) & 3) * 4 + ((wx >> 3) & 3)));
    row = wy & 7;
    bit = 7 - (wx & 7);
    addr = (((unsigned)p->ctrl & 0x10u) << 8) + (unsigned)tile * 16 + (unsigned)row;
    pix = ((p->chr[addr & 0x1FFF] >> bit) & 1) | (((p->chr[(addr + 8) & 0x1FFF] >> bit) & 1) << 1);
    *opaque = pix != 0;
    if (!pix)
        return p->pal[0] & 0x3F;
    attr = byte_at(n, (uint16_t)(L->attr + block));
    q = ((wy >> 4) & 1) * 2 + ((wx >> 4) & 1);
    return p->pal[((attr >> (q * 2)) & 3) << 2 | pix] & 0x3F;
}

static int map_pixel(const Nes *n, const Level *L, int wx, int wy)
{
    int o;
    return map_pixel_o(n, L, wx, wy, &o);
}

/* The background the PPU drew at (x, y), palette index (old model: sprites are not in fb; new model: fb is the
 * final picture, sprites included, so a few mismatches are expected there). */
static int ppu_bg(const Nes *n, int x, int y)
{
    return n->ppu.fb[y * PPU_W + x] & 0x3F;
}

/* Per mille of pixels in [16, 240) of line y that match the map with offsets (camX, wy0). */
static int line_match(const Nes *n, const Level *L, int camx, int wy, int y, int step)
{
    int x, hit = 0, all = 0;
    for (x = 16; x < 240; x += step) {
        int m = map_pixel(n, L, camx + x, wy);
        all++;
        if (m >= 0 && m == ppu_bg(n, x, y))
            hit++;
    }
    return all ? hit * 1000 / all : 0;
}

static const int sample_lines[] = {40, 72, 104, 136, 168, 200, 224};
#define SAMPLES (int)(sizeof sample_lines / sizeof sample_lines[0])

static int frame_match(const Nes *n, const Level *L, int camx, int camy, int dy)
{
    int i, sum = 0;
    for (i = 0; i < SAMPLES; i++)
        sum += line_match(n, L, camx, camy + sample_lines[i] + dy, sample_lines[i], 8);
    return sum / SAMPLES;
}

static int frame_match_fine(const Nes *n, const Level *L, int camx, int camy, int dy)
{
    int i, sum = 0;
    for (i = 0; i < SAMPLES; i++)
        sum += line_match(n, L, camx, camy + sample_lines[i] + dy, sample_lines[i], 4);
    return sum / SAMPLES;
}

static int compute_viewport(const WideState *ws, const Level *L, int camx, int *out_win_x)
{
    int map_px = L->cols * 32;
    int view_x = camx - WIDE_MARGIN;
    int win_x = WIDE_MARGIN;
    if (ws->clamp_edges && map_px >= WIDE_W) {
        /* Forward-biased framing: the NES camera only scrolls right and clamps players at camx + 16,
         * so anchoring view_x = camx eliminates the 84px unwalkable left "invisible wall" dead zone
         * and puts all +168 extra pixels of 16:9 look-ahead in front of the players (sliding win_x
         * smoothly rightward only at the very end of each stage so no black void appears). */
        view_x = camx;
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

static int is_wide_stage(uint8_t lvl)
{
    /* Stages 1 (3), 2 (5), 5 (8), 6 (9), 7 (6) have horizontal maps wider than 256px. */
    return lvl == 3 || lvl == 5 || lvl == 8 || lvl == 9 || lvl == 6;
}

static int is_mobile_walkin_type(uint8_t t)
{
    /* Walk-in / fly-in mobile enemies that spawn just past the 256px edge in wide stages (measured across
     * all 5 wide stages; excludes static deck props/turrets, players $01/$02, and section markers $45). */
    return t == 0x09 || t == 0x0C || t == 0x0F || t == 0x10 || t == 0x30 || t == 0x31 || t == 0x55;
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

void wide_adjust_spawns(WideState *ws, Nes *nes)
{
    Level L;
    uint8_t lvl;
    int camx, view_x, win_x, right_edge, map_px, s;

    if (!ws || !nes)
        return;
    lvl = nes->ram[0x10];
    if (nes->ram[0x14] != 0x80 || nes->ram[0x0D] == 0xFE || !is_wide_stage(lvl) || ws->lines_widened < 120) {
        memset(ws->spawn_prev_type, 0, sizeof ws->spawn_prev_type);
        return;
    }
    L = level_of(nes);
    if (!L.ok || L.cols * 32 < WIDE_W) {
        memset(ws->spawn_prev_type, 0, sizeof ws->spawn_prev_type);
        return;
    }
    camx = nes->ram[0x8D] | (nes->ram[0x8E] << 8);
    view_x = compute_viewport(ws, &L, camx, &win_x);
    right_edge = view_x + WIDE_W;
    map_px = L.cols * 32;

    for (s = 2; s < 15; s++) {
        uint8_t t = nes->ram[0x03C2 + s];
        if (!ws->spawn_prev_type[s] && t && is_mobile_walkin_type(t)) {
            int wx = nes->ram[0x03FE + s] | (nes->ram[0x03EF + s] << 8);
            /* Mobile enemy spawned right at the old 256px right edge (visible inside 424px margin):
             * push it cleanly past the 424px right edge so it walks/flies onto screen with zero pop-in. */
            if (wx >= camx + 248 && wx < right_edge + 12) {
                int new_wx = right_edge + 16;
                if (new_wx > map_px - 16)
                    new_wx = map_px - 16;
                if (new_wx > wx) {
                    nes->ram[0x03FE + s] = (uint8_t)(new_wx & 0xFF);
                    nes->ram[0x03EF + s] = (uint8_t)((new_wx >> 8) & 0xFF);
                    nes->ram[0x04A3 + s] |= 0x80u;
                    ws->spawns_pushed++;
                }
            }
        }
        ws->spawn_prev_type[s] = t;
    }
}

int wide_clamp_player_hook(const WideState *ws, Nes *n, Cpu *cpu)
{
    uint8_t lvl, slot;
    int camx, wx, sx, map_px, right_max, clamp_to;
    uint8_t lo, hi;

    if (!ws || !n || !cpu)
        return 0;
    if ((n->prg_bank & 7) != 0 || cpu->pc != 0x9C89u)
        return 0;
    lvl = n->ram[0x10];
    if (!is_wide_stage(lvl) || n->ram[0x14] != 0x80 || n->ram[0x0D] == 0xFE || ws->lines_widened < 120)
        return 0;
    slot = cpu->x;
    if (slot >= 2)
        return 0; /* enemies keep their original bounds */

    camx = n->ram[0x8D] | (n->ram[0x8E] << 8);
    wx = n->ram[0x03FE + slot] | (n->ram[0x03EF + slot] << 8);
    sx = (int16_t)(wx - camx);
    map_px = ws->map_cols * 32;
    right_max = ws->view_x + WIDE_W - 20;
    if (map_px > 40 && right_max > map_px - 20)
        right_max = map_px - 20;

    clamp_to = -1;
    if (sx < 0x1A) {
        if (lvl == 0x05) {
            if (n->ram[0xCA] | n->ram[0xCB])
                clamp_to = camx + 0x1A;
        } else {
            n->ram[0xA9] = n->rom->prg[0][(uint16_t)(0x9C7Fu + lvl) - 0x8000u]; /* scroll_gate */
        }
    }
    if (clamp_to < 0) {
        if (sx < 0x16)
            clamp_to = camx + 0x16;
        else if (wx > right_max)
            clamp_to = right_max;
    }
    if (clamp_to >= 0) {
        n->ram[0x03FE + slot] = (uint8_t)(clamp_to & 0xFF);
        n->ram[0x03EF + slot] = (uint8_t)((clamp_to >> 8) & 0xFF);
        /* bank 0 $9D6F: clear bit 4 of ent_flags_4a3, cap ent_speed at $80 */
        n->ram[0x04A3 + slot] &= 0xEFu;
        if (n->ram[0x0566 + slot] > 0x80u)
            n->ram[0x0566 + slot] = 0x80u;
        /* bank 0 @L9CC5..@L9CD5 */
        if (lvl != 0x02 && !(n->ram[0x0557 + slot] & 0x78u))
            n->ram[0x0566 + slot] = 0x01u;
    }

    lo = n->ram[0x100u | (uint8_t)(cpu->s + 1)];
    hi = n->ram[0x100u | (uint8_t)(cpu->s + 2)];
    cpu->s = (uint8_t)(cpu->s + 2);
    cpu->pc = (uint16_t)((((uint16_t)hi << 8) | lo) + 1u);
    cpu_add_cycles(cpu, 24);
    return 1;
}

static int draw_margin_sprites(WideState *ws, const Nes *n, uint8_t out[PPU_H][WIDE_W], const uint8_t *widened,
                               const uint8_t *bg_opaque);

void wide_render(WideState *ws, const Nes *n, const Screen *s, uint8_t out[PPU_H][WIDE_W])
{
    static uint8_t widened[PPU_H], bg_opaque[PPU_H * WIDE_W];
    Level L = level_of(n);
    int camx = n->ram[0x8D] | n->ram[0x8E] << 8;
    int camy = (int16_t)(n->ram[0x8F] | n->ram[0x90] << 8);
    int y, x, best = -1, best_dy = 0, best_dx = 0, dy, hud_end;
    int win_x = WIDE_MARGIN, view_x = camx - WIDE_MARGIN;
    int hide_left8 = !(n->ppu.mask & 0x02);

    ws->lines_widened = 0;
    ws->margin_entities = 0;
    memset(widened, 0, sizeof widened);
    memset(bg_opaque, 0, sizeof bg_opaque);
    ws->level = n->ram[0x10];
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

    /* Fast reject for title screen, cutscenes, transitions, rendering off, or 256px-wide stages (stage 3/4) */
    if (!L.ok || !(n->ppu.mask & 0x08) || n->ram[0x14] != 0x80 || n->ram[0x0D] == 0xFE || L.map < 0x8000 ||
        L.cols * 32 <= PPU_W) {
        for (y = 0; y < PPU_H; y++) {
            memset(out[y], 0x0F, WIDE_MARGIN);
            memcpy(out[y] + WIDE_MARGIN, s->idx[y], PPU_W);
            memset(out[y] + WIDE_MARGIN + PPU_W, 0x0F, WIDE_MARGIN);
        }
        ws->calib_match = 0;
        memset(ws->ghosts, 0, sizeof ws->ghosts);
        return;
    }

    /* Fast calibration: check last frame's (dx, dy) first, then coarse-to-fine search (~75 checks vs 5193) */
    if (ws->have_dy) {
        best = frame_match_fine(n, &L, camx + ws->dx, camy, ws->dy);
        best_dy = ws->dy;
        best_dx = ws->dx;
    }
    if (best < 950 && (!ws->retry_wait || --ws->retry_wait == 0)) {
        int dx;
        for (dx = 0; dx <= 4 && best < 950; dx = dx > 0 ? -dx : -dx + 1) {
            int cbest = -1, cdy = 0;
            for (dy = -288; dy <= 288; dy += 8) {
                int m = frame_match(n, &L, camx + dx, camy, dy);
                if (m > cbest) {
                    cbest = m;
                    cdy = dy;
                }
            }
            if (cbest >= 500) {
                int lo = cdy - 8 < -288 ? -288 : cdy - 8;
                int hi = cdy + 8 > 288 ? 288 : cdy + 8;
                for (dy = lo; dy <= hi; dy++) {
                    int m = frame_match_fine(n, &L, camx + dx, camy, dy);
                    if (m > best) {
                        best = m;
                        best_dy = dy;
                        best_dx = dx;
                    }
                }
            }
        }
        if (best < 900)
            ws->retry_wait = 15; /* not the map (text screen, fade...): retry in 15 frames */
    }
    ws->calib_match = best;
    if (best < 900) {
        for (y = 0; y < PPU_H; y++) {
            memset(out[y], 0x0F, WIDE_MARGIN);
            memcpy(out[y] + WIDE_MARGIN, s->idx[y], PPU_W);
            memset(out[y] + WIDE_MARGIN + PPU_W, 0x0F, WIDE_MARGIN);
        }
        memset(ws->ghosts, 0, sizeof ws->ghosts);
        return;
    }
    ws->dy = best_dy;
    ws->dx = best_dx;
    ws->have_dy = 1;
    camx += best_dx;

    view_x = compute_viewport(ws, &L, camx, &win_x);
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
        if (line_match(n, &L, camx, camy + y + best_dy, y, 2) < 850)
            hud_end = y + 1;
    ws->hud_lines = hud_end;

    for (y = hud_end; y < PPU_H; y++) {
        int wy = camy + y + best_dy;
        /* Playfield is already verified (best >= 900); only skip full-width splits/banners (< 25%),
         * never partial animated props/hatches/doors/destructible walls that alter part of a row. */
        if (line_match(n, &L, camx, wy, y, 4) < 250)
            continue;
        ws->lines_widened++;
        widened[y] = 1;
        /* Left margin [0, win_x) */
        for (x = 0; x < win_x; x++) {
            int o = 0, m = map_pixel_o(n, &L, view_x + x, wy, &o);
            out[y][x] = (uint8_t)(m < 0 ? 0x0F : m);
            bg_opaque[y * WIDE_W + x] = (uint8_t)(m >= 0 && o);
        }
        /* Record inner NES window background opacity for seamless behind-BG sprites straddling x=256 */
        if (n->ppu.model == PPU_MODEL_OLD) {
            const uint8_t *bg = n->ppu.fb + y * PPU_W;
            for (x = 0; x < PPU_W; x++)
                bg_opaque[y * WIDE_W + win_x + x] = (uint8_t)!(bg[x] & 0x40u);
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
        /* Rightmost 8 pixels of the 256px NES window (x=248..255): on single-screen AxROM mirroring the game
         * updates the next scrolling column's attributes here right before it enters view, creating vertical
         * purple/color clash lines in the middle of the 16:9 screen. Replace pure BG pixels from the clean
         * block map while preserving all foreground sprites untouched. */
        if (ws->clamp_edges && n->ppu.model == PPU_MODEL_OLD && win_x + PPU_W < WIDE_W) {
            const uint8_t *bg = n->ppu.fb + y * PPU_W;
            for (x = PPU_W - 8; x < PPU_W; x++) {
                int o = 0, m = map_pixel_o(n, &L, camx + x, wy, &o);
                if (m >= 0 && (s->idx[y][x] & 0x3Fu) == (bg[x] & 0x3Fu))
                    out[y][win_x + x] = (uint8_t)m;
                bg_opaque[y * WIDE_W + win_x + x] = (uint8_t)(m >= 0 && o);
            }
        }
        /* Right margin [win_x + PPU_W, WIDE_W) */
        for (x = win_x + PPU_W; x < WIDE_W; x++) {
            int o = 0, m = map_pixel_o(n, &L, view_x + x, wy, &o);
            out[y][x] = (uint8_t)(m < 0 ? 0x0F : m);
            bg_opaque[y * WIDE_W + x] = (uint8_t)(m >= 0 && o);
        }
    }
    if (ws->sprites)
        ws->margin_entities = draw_margin_sprites(ws, n, out, widened, bg_opaque);
    if (ws->hud && ws->lines_widened) { /* status bar lines at the top: pure BG HUD halves out to the edges */
        for (y = 0; y < hud_end; y++) {
            const uint8_t *bg = (n->ppu.model == PPU_MODEL_OLD) ? (n->ppu.fb + y * PPU_W) : s->idx[y];
            uint8_t fill = bg[0] & 0x3Fu;
            memset(out[y], fill, WIDE_W);
            /* Copy pure BG status bar (no jumping sprites!) to left & right edges */
            for (x = 0; x < PPU_W / 2; x++) {
                out[y][x] = bg[x] & 0x3Fu;
                out[y][WIDE_W - PPU_W / 2 + x] = bg[PPU_W / 2 + x] & 0x3Fu;
            }
            /* Preserve any foreground sprite (e.g. high-jumping player) at its true world X (win_x + x) */
            if (n->ppu.model == PPU_MODEL_OLD) {
                for (x = 0; x < PPU_W; x++) {
                    uint8_t px = s->idx[y][x] & 0x3Fu;
                    if (px != (bg[x] & 0x3Fu))
                        out[y][win_x + x] = px;
                }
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
#define CHAR_PALETTE 0x8EBF
#define CHAR_FACE_PALETTE 0x8138
#define SPECIAL_ENT_TABLE 0x8041
#define SCORE_POPUP_TABLE 0x83A6

static int is_standard_metasprite_type(const Nes *n, uint8_t ent_type)
{
    uint8_t spec = B6(n, SPECIAL_ENT_TABLE + ent_type);
    return spec == 0x00 || spec == 0x0C || spec == 0x24;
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
            if ((attr & 0x20) && bg_opaque[yy * WIDE_W + ox])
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
                                  int ay, uint8_t base, uint16_t rec, int win_x, int clip_mode, int hide_left8,
                                  uint8_t out[PPU_H][WIDE_W], const uint8_t *widened, const uint8_t *bg_opaque)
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

static void draw_entity_raw(const Nes *n, int slot, uint8_t id, uint8_t flags_in, uint8_t char_id, int ox, int sy,
                            int win_x, int clip_mode, int clamp_edges, int hide_left8, uint8_t out[PPU_H][WIDE_W],
                            const uint8_t *widened, const uint8_t *bg_opaque)
{
    int flags = flags_in & 0x63, flip = flags & 0x40;
    uint16_t rec, next_rec;
    uint8_t base;
    int ax, ay;
    if (!id)
        return;
    rec = slot < 2 ? (uint16_t)(B6(n, REC_LO_PLAYER + id) | B6(n, REC_HI_PLAYER + id) << 8)
                   : (uint16_t)(B6(n, REC_LO_ENEMY + id) | B6(n, REC_HI_ENEMY + id) << 8);
    if (rec < 0x8000 || rec > 0xFFFB)
        return;
    ax = flip ? ox + B6(n, rec) - 7 : ox - B6(n, rec);
    /* Bank 6 @L8D6D..@L8D7E early-culls any entity whose 8-bit anchor wraps outside [0, 256) (e.g. a
     * left-facing enemy at sx=248..255 whose flipped anchor exceeds 255). When that happens the NES PPU
     * drew nothing at all, so allow margin rendering to complete its tiles across the x=256 boundary. */
    if (clamp_edges && clip_mode == 0) {
        int nes_ax = ax - win_x;
        if (nes_ax < 0 || nes_ax >= PPU_W)
            clip_mode = 2;
    }
    ay = sy + (int8_t)B6(n, rec + 1);
    base = B6(n, rec + 2);
    next_rec = draw_entity_group(n, slot, id, flags, flip, char_id, ax, ay, base, (uint16_t)(rec + 3), win_x,
                                 clip_mode, hide_left8, out, widened, bg_opaque);
    /* bank 6 @L8D03..@L8D1A: player Smash Hit frames ($1A / $1E) append a second sprite group right after the first */
    if (slot < 2 && (id == 0x1A || id == 0x1E) && next_rec >= 0x8000)
        draw_entity_group(n, slot, id, flags, flip, char_id, ax, ay, base, next_rec, win_x, clip_mode, hide_left8,
                          out, widened, bg_opaque);
}

static int entity_screen_y(const Nes *n, int slot, int camy)
{
    int sy = (int16_t)((n->ram[0x041C + slot] | (n->ram[0x040D + slot] << 8)) -
                       (n->ram[0x043A + slot] | (n->ram[0x042B + slot] << 8)));
    if (n->ram[0xDF]) /* screen shake offset (bank 0 @L8726: negate $DF and add) */
        sy -= (int)n->ram[0xDF];
    sy += (int)n->ram[0x0476 + slot] - camy;
    return sy;
}

static int draw_margin_sprites(WideState *ws, const Nes *n, uint8_t out[PPU_H][WIDE_W], const uint8_t *widened,
                               const uint8_t *bg_opaque)
{
    int drawn = 0;
    int slot, k, camx = n->ram[0x8D] | (n->ram[0x8E] << 8), camy = (int16_t)(n->ram[0x8F] | (n->ram[0x90] << 8));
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

    /* Update entity tracking & spawn left-exit visual glide ghosts when a left-margin enemy despawns */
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
            tr->height = n->ram[0x0476 + slot];
            tr->char_id = n->ram[0x05F0 + slot];
            tr->wx = wx;
            tr->wy = sy;
            tr->vx = vx;
            tr->valid = 1;
        } else if (tr->valid) {
            int last_ox = (int16_t)(tr->wx - view_x);
            int cam_dx = camx - ws->last_camx;
            /* Despawned right inside the visible left margin while exiting left or scrolled past:
             * smoothly glide it off the left edge of the 16:9 viewport instead of blinking out at x=0. */
            if (win_x > 8 && tr->frame_id && last_ox >= -16 && last_ox < win_x + 12 &&
                (tr->vx <= 0 || cam_dx > 0)) {
                for (k = 0; k < WIDE_MAX_GHOSTS; k++) {
                    if (!ws->ghosts[k].active) {
                        WideGhost *g = &ws->ghosts[k];
                        g->active = 1;
                        g->slot = slot;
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
        draw_entity_raw(n, g->slot, g->frame_id, g->flags, g->char_id, ox, g->wy - (int)g->height, win_x, 1, 0,
                        hide_left8, out, widened, bg_opaque);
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
            int clip_mode = (ws->clamp_edges && (eflags & 0x80u)) ? 2 : 0;
            sy_ground = entity_screen_y(n, slot, camy) + ddy;
            sy_anchor = sy_ground - (int)n->ram[0x0476 + slot];
            if (spec == 0x09) {
                /* Bank 6 @L8359: floating score popups (100..5000) & 1UP */
                if (ws->clamp_edges && (sx < 12 || sx >= PPU_W - 12))
                    clip_mode = 2;
                draw_score_popup_raw(n, n->ram[0x03D1 + slot], ox, sy_anchor, win_x, clip_mode, hide_left8, out,
                                     widened, bg_opaque);
            } else if (spec == 0x00 || spec == 0x0C || spec == 0x24) {
                draw_entity_shadow_raw(n, ox, sy_ground, n->ram[0x0476 + slot], eflags, win_x, clip_mode, hide_left8,
                                       out, widened, bg_opaque);
                draw_entity_raw(n, slot, n->ram[0x03D1 + slot], eflags, n->ram[0x05F0 + slot], ox, sy_anchor,
                                win_x, clip_mode, ws->clamp_edges, hide_left8, out, widened, bg_opaque);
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
            n->ram[0x10], n->ram[0xEA], camx, camy, L->cols, L->map, L->blocks, L->attr, L->rows, n->ram[0x89]);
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
                    block = byte_at(n, (uint16_t)(L->map + br * L->cols + bc));
                    if (byte_at(n, (uint16_t)(L->blocks + block * 16 + (wty & 3) * 4 + sub)) == nt[ty * 32 + tx])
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
