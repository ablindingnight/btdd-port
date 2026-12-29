/* M10 Mesen-HD-pack-compatible custom sprite & tile replacement loader (see hdpack.h). */
#include "hdpack.h"
#include "png.h"
#include "screen.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <direct.h>
#include <windows.h>
#else
#include <dirent.h>
#include <sys/stat.h>
#endif

static uint64_t fnv1a_chr(const uint8_t chr[16])
{
    uint64_t h = 14695981039346656037ull;
    int i;
    for (i = 0; i < 16; i++) {
        h ^= chr[i];
        h *= 1099511628211ull;
    }
    return h;
}

static uint64_t mix_exact(uint64_t chr_h, const uint8_t pal[4])
{
    uint64_t h = chr_h;
    int i;
    for (i = 0; i < 4; i++) {
        h ^= pal[i];
        h *= 1099511628211ull;
    }
    return h;
}

static int hex_nibble(char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return 10 + (c - 'a');
    if (c >= 'A' && c <= 'F')
        return 10 + (c - 'A');
    return -1;
}

static int parse_hex_bytes(const char *s, uint8_t *out, int nbytes)
{
    int i;
    for (i = 0; i < nbytes; i++) {
        int hi = hex_nibble(s[i * 2]);
        int lo = hex_nibble(s[i * 2 + 1]);
        if (hi < 0 || lo < 0)
            return -1;
        out[i] = (uint8_t)((hi << 4) | lo);
    }
    return s[nbytes * 2] == '\0' ? 0 : -1;
}

static void trim_ws(char *s)
{
    char *p = s, *e;
    while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n')
        p++;
    if (p != s)
        memmove(s, p, strlen(p) + 1);
    e = s + strlen(s);
    while (e > s && (e[-1] == ' ' || e[-1] == '\t' || e[-1] == '\r' || e[-1] == '\n'))
        *--e = '\0';
}

typedef struct Sheet {
    uint32_t *px;
    int w, h;
} Sheet;

static int rebuild_hash(HdPack *hp)
{
    int sz = 64, i;
    while (sz < hp->count * 3 + 16)
        sz <<= 1;
    hp->exact_ht = calloc((size_t)sz, sizeof(int));
    hp->def_ht = calloc((size_t)sz, sizeof(int));
    if (!hp->exact_ht || !hp->def_ht)
        return -1;
    hp->ht_mask = sz - 1;
    for (i = 0; i < hp->count; i++) {
        const HdPackEntry *e = &hp->entries[i];
        int slot = (int)(mix_exact(e->hash, e->pal) & (uint64_t)hp->ht_mask);
        while (hp->exact_ht[slot] != 0)
            slot = (slot + 1) & hp->ht_mask;
        hp->exact_ht[slot] = i + 1;
        if (e->is_default) {
            int dslot = (int)(e->hash & (uint64_t)hp->ht_mask);
            while (hp->def_ht[dslot] != 0)
                dslot = (dslot + 1) & hp->ht_mask;
            hp->def_ht[dslot] = i + 1;
        }
    }
    return 0;
}

static uint32_t scale_brightness(uint32_t argb, double br)
{
    uint32_t a, r, g, b;
    if (br >= 0.999 && br <= 1.001)
        return argb;
    a = (argb >> 24) & 0xFFu;
    r = (uint32_t)((double)((argb >> 16) & 0xFFu) * br + 0.5);
    g = (uint32_t)((double)((argb >> 8) & 0xFFu) * br + 0.5);
    b = (uint32_t)((double)(argb & 0xFFu) * br + 0.5);
    if (r > 255u) r = 255u;
    if (g > 255u) g = 255u;
    if (b > 255u) b = 255u;
    return (a << 24) | (r << 16) | (g << 8) | b;
}

int hdpack_load(HdPack *hp, const char *dir, HdPackImageLoader loader, void *user, char *err, size_t err_len)
{
    char path[1200], line[1024];
    FILE *f;
    Sheet *sheets = NULL;
    int n_sheets = 0, cap_sheets = 0, i;
    const char *base;

    hdpack_free(hp);
    if (!dir || !dir[0] || !loader) {
        if (err && err_len)
            snprintf(err, err_len, "invalid HD pack path or image loader");
        return -1;
    }
    snprintf(path, sizeof path, "%s/hires.txt", dir);
    f = fopen(path, "r");
    if (!f) {
        if (err && err_len)
            snprintf(err, err_len, "cannot open %s", path);
        return -1;
    }

    hp->scale = 2; /* Mesen default HD scale */
    snprintf(hp->dir, sizeof hp->dir, "%s", dir);
    base = strrchr(dir, '/');
    if (strrchr(dir, '\\') > base)
        base = strrchr(dir, '\\');
    snprintf(hp->name, sizeof hp->name, "%s", base ? base + 1 : dir);

    {
        int seen_scale = 0;
        while (fgets(line, sizeof line, f)) {
            char *comment;
            trim_ws(line);
            /* strip UTF-8 BOM on line 1 if present */
            if ((unsigned char)line[0] == 0xEF && (unsigned char)line[1] == 0xBB && (unsigned char)line[2] == 0xBF)
                memmove(line, line + 3, strlen(line + 3) + 1);
            comment = strchr(line, '#');
            if (comment) {
                *comment = '\0';
                trim_ws(line);
            }
            if (!line[0])
                continue;
            if (strncmp(line, "<scale>", 7) == 0) {
                int sc = atoi(line + 7);
                if (seen_scale || n_sheets > 0 || hp->count > 0) {
                    if (err && err_len)
                        snprintf(err, err_len, "<scale> must appear once before <img>/<tile> lines");
                    goto fail;
                }
                if (sc < 1 || sc > HDPACK_MAX_SCALE) {
                    if (err && err_len)
                        snprintf(err, err_len, "unsupported HD pack scale %d (must be 1..%d)", sc, HDPACK_MAX_SCALE);
                    goto fail;
                }
                hp->scale = sc;
                seen_scale = 1;
            } else if (strncmp(line, "<img>", 5) == 0) {
            char img_path[1200];
            int w = 0, h = 0;
            uint32_t *px;
            const char *rel = line + 5;
            if (!rel[0] || rel[0] == '/' || rel[0] == '\\' || strchr(rel, ':') || strstr(rel, "..")) {
                if (err && err_len)
                    snprintf(err, err_len, "unsafe image path in hires.txt: %s", rel);
                goto fail;
            }
            snprintf(img_path, sizeof img_path, "%s/%s", dir, rel);
            px = loader(img_path, &w, &h, user);
            if (!px || w <= 0 || h <= 0) {
                free(px);
                if (err && err_len)
                    snprintf(err, err_len, "failed to load HD pack image: %s", rel);
                goto fail;
            }
            if (n_sheets >= 256) {
                free(px);
                if (err && err_len)
                    snprintf(err, err_len, "too many HD pack sprite sheets");
                goto fail;
            }
            if (n_sheets == cap_sheets) {
                int nc = cap_sheets ? cap_sheets * 2 : 8;
                Sheet *ns = realloc(sheets, (size_t)nc * sizeof(Sheet));
                if (!ns) {
                    free(px);
                    goto fail;
                }
                sheets = ns;
                cap_sheets = nc;
            }
            sheets[n_sheets].px = px;
            sheets[n_sheets].w = w;
            sheets[n_sheets].h = h;
            n_sheets++;
        } else if (strncmp(line, "<tile>", 6) == 0) {
            /* Format: <tile>imgIdx,chrHex32,palHex8,x,y[,brightness[,defaultTile]] */
            char *fields[8] = {0};
            int nf = 0;
            char *p = line + 6;
            while (p && nf < 8) {
                fields[nf++] = p;
                p = strchr(p, ',');
                if (p)
                    *p++ = '\0';
            }
            if (nf < 5)
                continue;
            int img_idx = atoi(fields[0]);
            uint8_t chr[16], pal[4];
            int sx = atoi(fields[3]);
            int sy = atoi(fields[4]);
            double bright = nf >= 6 && fields[5][0] ? atof(fields[5]) : 1.0;
            int is_def = nf >= 7 && (fields[6][0] == 'Y' || fields[6][0] == 'y' || fields[6][0] == '1');
            int tw = 8 * hp->scale;
            if (!(bright >= 0.0))
                bright = 0.0;
            else if (bright > 10.0)
                bright = 10.0;
            if (img_idx < 0 || img_idx >= n_sheets)
                continue;
            if (parse_hex_bytes(fields[1], chr, 16) != 0)
                continue;
            if (parse_hex_bytes(fields[2], pal, 4) != 0)
                continue;
            if (sx < 0 || sy < 0 || sheets[img_idx].w < tw || sheets[img_idx].h < tw ||
                sx > sheets[img_idx].w - tw || sy > sheets[img_idx].h - tw)
                continue;
            if (hp->count >= 65536)
                goto fail;
            if (hp->count == hp->cap) {
                int nc = hp->cap ? hp->cap * 2 : 128;
                HdPackEntry *ne = realloc(hp->entries, (size_t)nc * sizeof(HdPackEntry));
                if (!ne)
                    goto fail;
                hp->entries = ne;
                hp->cap = nc;
            }
            uint32_t *tile_px = malloc((size_t)tw * (size_t)tw * sizeof(uint32_t));
            if (!tile_px)
                goto fail;
            for (int ty = 0; ty < tw; ty++) {
                const uint32_t *src_row = sheets[img_idx].px + (size_t)(sy + ty) * (size_t)sheets[img_idx].w + (size_t)sx;
                uint32_t *dst_row = tile_px + (size_t)ty * (size_t)tw;
                for (int tx = 0; tx < tw; tx++)
                    dst_row[tx] = scale_brightness(src_row[tx], bright);
            }
            HdPackEntry *e = &hp->entries[hp->count++];
            memcpy(e->chr, chr, 16);
            memcpy(e->pal, pal, 4);
            e->is_default = (uint8_t)is_def;
            e->is_bg = (uint8_t)(pal[0] != 0xFF);
            e->pixels = tile_px;
            e->hash = fnv1a_chr(chr);
            if (e->is_bg)
                hp->has_bg_tiles = 1;
        }
        }
    }
    fclose(f);
    for (i = 0; i < n_sheets; i++)
        free(sheets[i].px);
    free(sheets);

    if (rebuild_hash(hp) != 0) {
        if (err && err_len)
            snprintf(err, err_len, "out of memory indexing HD pack");
        hdpack_free(hp);
        return -1;
    }
    hp->loaded = 1;
    return 0;

fail:
    fclose(f);
    for (i = 0; i < n_sheets; i++)
        free(sheets[i].px);
    free(sheets);
    hdpack_free(hp);
    return -1;
}

void hdpack_free(HdPack *hp)
{
    int i;
    if (!hp)
        return;
    for (i = 0; i < hp->count; i++)
        free(hp->entries[i].pixels);
    free(hp->entries);
    free(hp->exact_ht);
    free(hp->def_ht);
    memset(hp, 0, sizeof *hp);
}

const HdPackEntry *hdpack_lookup(const HdPack *hp, const uint8_t chr[16], const uint8_t pal[4])
{
    uint64_t ch;
    int slot, idx;
    if (!hp || !hp->loaded || !hp->count)
        return NULL;
    ch = fnv1a_chr(chr);
    /* 1. Exact (CHR, palette) match */
    slot = (int)(mix_exact(ch, pal) & (uint64_t)hp->ht_mask);
    while ((idx = hp->exact_ht[slot]) != 0) {
        const HdPackEntry *e = &hp->entries[idx - 1];
        if (e->hash == ch && memcmp(e->pal, pal, 4) == 0 && memcmp(e->chr, chr, 16) == 0)
            return e;
        slot = (slot + 1) & hp->ht_mask;
    }
    /* 2. Palette-agnostic defaultTile=Y fallback */
    slot = (int)(ch & (uint64_t)hp->ht_mask);
    while ((idx = hp->def_ht[slot]) != 0) {
        const HdPackEntry *e = &hp->entries[idx - 1];
        if (e->hash == ch && memcmp(e->chr, chr, 16) == 0)
            return e;
        slot = (slot + 1) & hp->ht_mask;
    }
    return NULL;
}

static inline uint32_t blend_argb(uint32_t dst, uint32_t src)
{
    uint32_t a = (src >> 24) & 0xFFu;
    if (a == 0)
        return dst;
    if (a == 255)
        return src;
    uint32_t inv = 255u - a;
    uint32_t r = (((src >> 16) & 0xFFu) * a + ((dst >> 16) & 0xFFu) * inv + 127u) / 255u;
    uint32_t g = (((src >> 8) & 0xFFu) * a + ((dst >> 8) & 0xFFu) * inv + 127u) / 255u;
    uint32_t b = ((src & 0xFFu) * a + (dst & 0xFFu) * inv + 127u) / 255u;
    return 0xFF000000u | (r << 16) | (g << 8) | b;
}

static void draw_hd_sprite_tile(const HdPack *hp, const Ppu *ppu, const HdPackEntry *e,
                                int nes_x, int nes_y, int x_offset, int flip_h, int flip_v, int behind_bg,
                                int min_nes_x, int oam_idx, const uint8_t owner[PPU_H][PPU_W],
                                const uint8_t tile_matched[64][2], uint32_t *out_argb, int out_pitch)
{
    int sc = hp->scale;
    int tw = 8 * sc;
    int py, px;
    for (py = 0; py < tw; py++) {
        int ny = nes_y + py / sc;
        int sy, dy;
        if (ny < 0 || ny >= PPU_H)
            continue;
        sy = flip_v ? (tw - 1 - py) : py;
        dy = nes_y * sc + py;
        for (px = 0; px < tw; px++) {
            int nx = nes_x + px / sc;
            int sx, dx;
            uint32_t sp;
            uint8_t own;
            if (nx < min_nes_x || nx >= PPU_W)
                continue;
            if (behind_bg && !(ppu->fb[ny * PPU_W + nx] & 0x40))
                continue;
            /* Respect higher-priority unreplaced foreground sprites (and behind-BG occluders). */
            own = owner[ny][nx];
            if (own != 0xFFu && (own & 0x80u)) {
                /* An occluded sprite can only block later OAM entries. */
                if ((int)(own & 0x3Fu) < oam_idx)
                    continue;
            } else if (own != 0xFFu && (int)(own >> 1) < oam_idx && !tile_matched[own >> 1][own & 1u])
                continue;
            sx = flip_h ? (tw - 1 - px) : px;
            sp = e->pixels[sy * tw + sx];
            if ((sp >> 24) == 0)
                continue;
            dx = (x_offset + nes_x) * sc + px;
            out_argb[dy * out_pitch + dx] = blend_argb(out_argb[dy * out_pitch + dx], sp);
        }
    }
}

typedef struct MatchedHdTile {
    const HdPackEntry *entry;
    const uint8_t *chr;
    int sx, sy;
    int flip_h, flip_v, behind;
    uint8_t oam_idx;
    uint8_t tile_id; /* (oam_idx << 1) | sub */
} MatchedHdTile;

static void mark_sprite_owner(const Ppu *ppu, const uint8_t *chr, int sx, int sy,
                              int flip_h, int flip_v, int behind, int min_nes_x,
                              uint8_t tile_id, uint8_t owner[PPU_H][PPU_W])
{
    int ty, tx;
    for (ty = 0; ty < 8; ty++) {
        int ny = sy + ty;
        int cy;
        uint8_t p0, p1;
        if (ny < 0 || ny >= PPU_H)
            continue;
        cy = flip_v ? (7 - ty) : ty;
        p0 = chr[cy];
        p1 = chr[cy + 8];
        if ((p0 | p1) == 0)
            continue;
        for (tx = 0; tx < 8; tx++) {
            int nx = sx + tx;
            int cx, bit;
            if (nx < min_nes_x || nx >= PPU_W || owner[ny][nx] != 0xFFu)
                continue;
            cx = flip_h ? (7 - tx) : tx;
            bit = 7 - cx;
            if ((((p0 >> bit) & 1u) | (((p1 >> bit) & 1u) << 1)) == 0)
                continue;
            /* On NES, the first opaque sprite in OAM 0..63 owns the pixel; if it has behind-BG
             * over opaque BG, only later sprites are hidden (0x80..0xBF, preserving OAM index). */
            owner[ny][nx] = (behind && !(ppu->fb[ny * PPU_W + nx] & 0x40))
                          ? (uint8_t)(0x80u | (tile_id >> 1)) : tile_id;
        }
    }
}

static void mask_replaced_1x_sprite(const HdPack *hp, const Ppu *ppu, const HdPackBgMask *bg_mask,
                                    const uint32_t bg_rgb[8][64], const MatchedHdTile *m,
                                    const uint8_t owner[PPU_H][PPU_W],
                                    int x_offset, int min_nes_x, uint32_t *out_argb, int out_pitch)
{
    int sc = hp->scale;
    int ty, tx;
    for (ty = 0; ty < 8; ty++) {
        int ny = m->sy + ty;
        int cy;
        uint8_t p0, p1;
        uint8_t emph;
        if (ny < 0 || ny >= PPU_H)
            continue;
        cy = m->flip_v ? (7 - ty) : ty;
        p0 = m->chr[cy];
        p1 = m->chr[cy + 8];
        emph = bg_mask->emph ? (bg_mask->emph[ny] & 7u) : 0u;
        for (tx = 0; tx < 8; tx++) {
            int nx = m->sx + tx;
            int cx, bit;
            uint32_t bg;
            int sy, sx;
            if (nx < min_nes_x || nx >= PPU_W)
                continue;
            /* Erase the 1x sprite pixel ONLY when this matched sprite actually owns it. */
            if (!bg_mask->spr_mask[ny][nx] || owner[ny][nx] != m->tile_id)
                continue;
            if (m->behind && !(ppu->fb[ny * PPU_W + nx] & 0x40))
                continue;
            cx = m->flip_h ? (7 - tx) : tx;
            bit = 7 - cx;
            if ((((p0 >> bit) & 1u) | (((p1 >> bit) & 1u) << 1)) == 0)
                continue;
            bg = 0xFF000000u | bg_rgb[emph][bg_mask->bg_idx[ny][nx] & 0x3Fu];
            for (sy = 0; sy < sc; sy++) {
                uint32_t *row = out_argb + (size_t)(ny * sc + sy) * (size_t)out_pitch + (size_t)((x_offset + nx) * sc);
                for (sx = 0; sx < sc; sx++)
                    row[sx] = bg;
            }
        }
    }
}

void hdpack_render_frame(HdPack *hp, const Ppu *ppu, const HdPackBgMask *bg_mask, const uint8_t *oam_override,
                         const uint32_t *base_argb, int base_w, int base_pitch, int x_offset,
                         uint32_t *out_argb, int out_pitch)
{
    int sc, y, x, n, n_matched = 0;
    const uint8_t *oam;
    unsigned spr_h, table8;
    int min_nes_x;
    MatchedHdTile matched[128];
    uint8_t tile_matched[64][2];
    static uint8_t owner[PPU_H][PPU_W];

    if (!hp || !hp->loaded)
        return;
    sc = hp->scale;
    hp->hits_frame = 0;

    /* 1. Nearest-neighbor upscale of the base 1x NES frame into out_argb */
    for (y = 0; y < PPU_H; y++) {
        const uint32_t *srow = base_argb + y * base_pitch;
        uint32_t *drow0 = out_argb + (y * sc) * out_pitch;
        for (x = 0; x < base_w; x++) {
            uint32_t c = srow[x];
            int k;
            for (k = 0; k < sc; k++)
                drow0[x * sc + k] = c;
        }
        for (int sy = 1; sy < sc; sy++)
            memcpy(out_argb + (y * sc + sy) * out_pitch, drow0, (size_t)(base_w * sc) * sizeof(uint32_t));
    }

    if (!ppu || !(ppu->mask & 0x10))
        return;

    /* 2. Walk OAM 0..63 in hardware priority order to record exact per-pixel sprite ownership
     *    for ALL visible sprites (both matched and unreplaced) so lower-priority HD tiles can
     *    never erase or overwrite a higher-priority unreplaced foreground sprite. */
    oam = oam_override ? oam_override : ppu->oam;
    spr_h = (ppu->ctrl & 0x20) ? 16u : 8u;
    table8 = ((ppu->ctrl & 0x28) == 0x08) ? 0x1000u : 0u;
    min_nes_x = (ppu->mask & 0x04) ? 0 : 8;
    memset(owner, 0xFF, sizeof owner);
    memset(tile_matched, 0, sizeof tile_matched);

    for (n = 0; n < 64; n++) {
        const uint8_t *s = oam + n * 4;
        int sy = (int)s[0] + 1;
        int sx = (int)s[3];
        uint8_t tile = s[1];
        uint8_t attr = s[2];
        int flip_h = (attr & 0x40) != 0;
        int flip_v = (attr & 0x80) != 0;
        int behind = (attr & 0x20) != 0;
        if (sy >= PPU_H)
            continue;
        if (spr_h == 16u) {
            unsigned base_addr = ((tile & 1u) << 12) | ((tile & 0xFEu) << 4);
            unsigned top_addr = flip_v ? (base_addr + 16u) : base_addr;
            unsigned bot_addr = flip_v ? base_addr : (base_addr + 16u);
            mark_sprite_owner(ppu, ppu->chr + (top_addr & 0x1FF0u), sx, sy, flip_h, flip_v, behind, min_nes_x,
                              (uint8_t)((n << 1) | 0), owner);
            mark_sprite_owner(ppu, ppu->chr + (bot_addr & 0x1FF0u), sx, sy + 8, flip_h, flip_v, behind, min_nes_x,
                              (uint8_t)((n << 1) | 1), owner);
        } else {
            unsigned addr = ((unsigned)tile << 4) + table8;
            mark_sprite_owner(ppu, ppu->chr + (addr & 0x1FF0u), sx, sy, flip_h, flip_v, behind, min_nes_x,
                              (uint8_t)((n << 1) | 0), owner);
        }
    }

    /* 3. Collect matching HD sprite tiles in reverse OAM order (index 0 drawn last / on top) */
    for (n = 63; n >= 0; n--) {
        const uint8_t *s = oam + n * 4;
        int sy = (int)s[0] + 1;
        int sx = (int)s[3];
        uint8_t tile = s[1];
        uint8_t attr = s[2];
        int flip_h = (attr & 0x40) != 0;
        int flip_v = (attr & 0x80) != 0;
        int behind = (attr & 0x20) != 0;
        uint8_t pal[4];
        if (sy >= PPU_H)
            continue;
        pal[0] = 0xFF;
        pal[1] = ppu->pal[0x10 | ((attr & 3) << 2) | 1] & 0x3F;
        pal[2] = ppu->pal[0x10 | ((attr & 3) << 2) | 2] & 0x3F;
        pal[3] = ppu->pal[0x10 | ((attr & 3) << 2) | 3] & 0x3F;

        if (spr_h == 16u) {
            unsigned base_addr = ((tile & 1u) << 12) | ((tile & 0xFEu) << 4);
            unsigned top_addr = flip_v ? (base_addr + 16u) : base_addr;
            unsigned bot_addr = flip_v ? base_addr : (base_addr + 16u);
            const uint8_t *chr0 = ppu->chr + (top_addr & 0x1FF0u);
            const uint8_t *chr1 = ppu->chr + (bot_addr & 0x1FF0u);
            const HdPackEntry *e0 = hdpack_lookup(hp, chr0, pal);
            const HdPackEntry *e1 = hdpack_lookup(hp, chr1, pal);
            if (e0 && n_matched < 128) {
                tile_matched[n][0] = 1;
                matched[n_matched++] = (MatchedHdTile){e0, chr0, sx, sy, flip_h, flip_v, behind,
                                                       (uint8_t)n, (uint8_t)((n << 1) | 0)};
            }
            if (e1 && n_matched < 128) {
                tile_matched[n][1] = 1;
                matched[n_matched++] = (MatchedHdTile){e1, chr1, sx, sy + 8, flip_h, flip_v, behind,
                                                       (uint8_t)n, (uint8_t)((n << 1) | 1)};
            }
        } else {
            unsigned addr = ((unsigned)tile << 4) + table8;
            const uint8_t *chr = ppu->chr + (addr & 0x1FF0u);
            const HdPackEntry *e = hdpack_lookup(hp, chr, pal);
            if (e && n_matched < 128) {
                tile_matched[n][0] = 1;
                matched[n_matched++] = (MatchedHdTile){e, chr, sx, sy, flip_h, flip_v, behind,
                                                       (uint8_t)n, (uint8_t)((n << 1) | 0)};
            }
        }
    }

    /* 4. Mask out replaced 1x sprite pixels owned by matched tiles before compositing HD tiles */
    if (bg_mask && bg_mask->bg_idx && bg_mask->spr_mask && n_matched > 0) {
        uint32_t bg_rgb[8][64];
        screen_palette(bg_rgb);
        for (n = 0; n < n_matched; n++)
            mask_replaced_1x_sprite(hp, ppu, bg_mask, bg_rgb, &matched[n], owner, x_offset, min_nes_x, out_argb,
                                    out_pitch);
    }

    /* 5. Composite matching HD sprite replacements in reverse OAM order */
    for (n = 0; n < n_matched; n++) {
        const MatchedHdTile *m = &matched[n];
        draw_hd_sprite_tile(hp, ppu, m->entry, m->sx, m->sy, x_offset, m->flip_h, m->flip_v, m->behind,
                            min_nes_x, m->oam_idx, owner, tile_matched, out_argb, out_pitch);
        hp->hits_frame++;
    }
}

static int file_exists(const char *path)
{
    FILE *f = fopen(path, "rb");
    if (!f)
        return 0;
    fclose(f);
    return 1;
}

static int cmp_pack_name(const void *a, const void *b)
{
    return strcmp((const char *)a, (const char *)b);
}

int hdpack_scan_dir(const char *root_dir, char names[][128], int max_out)
{
    int count = 0;
    if (!root_dir || !root_dir[0] || !names || max_out <= 0)
        return 0;
#ifdef _WIN32
    char pat[1200];
    WIN32_FIND_DATAA fd;
    HANDLE h;
    snprintf(pat, sizeof pat, "%s\\*", root_dir);
    h = FindFirstFileA(pat, &fd);
    if (h == INVALID_HANDLE_VALUE)
        return 0;
    do {
        if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && fd.cFileName[0] != '.') {
            char check[1200];
            snprintf(check, sizeof check, "%.900s\\%.127s\\hires.txt", root_dir, fd.cFileName);
            if (file_exists(check) && count < max_out)
                snprintf(names[count++], 128, "%.127s", fd.cFileName);
        }
    } while (FindNextFileA(h, &fd) && count < max_out);
    FindClose(h);
#else
    DIR *d = opendir(root_dir);
    struct dirent *de;
    if (!d)
        return 0;
    while ((de = readdir(d)) != NULL && count < max_out) {
        char check[1200];
        if (de->d_name[0] == '.')
            continue;
        snprintf(check, sizeof check, "%.900s/%.127s/hires.txt", root_dir, de->d_name);
        if (file_exists(check))
            snprintf(names[count++], 128, "%.127s", de->d_name);
    }
    closedir(d);
#endif
    if (count > 1)
        qsort(names, (size_t)count, 128, cmp_pack_name);
    return count;
}

/* ---- M10 HD Pack Creator / Sprite Sheet Dumper ---- */

static int dump_ensure_ht(HdPackDumper *d, int need_entries)
{
    int sz = 128, i;
    int *ht;
    if (d->ht && need_entries * 3 < (d->ht_mask + 1) * 2)
        return 0;
    while (sz < need_entries * 3 + 16)
        sz <<= 1;
    ht = calloc((size_t)sz, sizeof(int));
    if (!ht)
        return -1;
    free(d->ht);
    d->ht = ht;
    d->ht_mask = sz - 1;
    for (i = 0; i < d->count; i++) {
        int slot = (int)(mix_exact(d->tiles[i].hash, d->tiles[i].pal) & (uint64_t)d->ht_mask);
        while (d->ht[slot] != 0)
            slot = (slot + 1) & d->ht_mask;
        d->ht[slot] = i + 1;
    }
    return 0;
}

void hdpack_dump_init(HdPackDumper *d, int scale)
{
    if (!d)
        return;
    memset(d, 0, sizeof *d);
    if (scale < 1)
        scale = 1;
    if (scale > HDPACK_MAX_SCALE)
        scale = HDPACK_MAX_SCALE;
    d->scale = scale;
}

static void dump_add_tile(HdPackDumper *d, const uint8_t chr[16], const uint8_t pal[4])
{
    uint64_t ch;
    int i, nonzero = 0, slot, idx;
    for (i = 0; i < 16; i++)
        nonzero |= chr[i];
    if (!nonzero)
        return; /* skip completely blank transparent tiles */
    if (dump_ensure_ht(d, d->count + 1) != 0)
        return;
    ch = fnv1a_chr(chr);
    slot = (int)(mix_exact(ch, pal) & (uint64_t)d->ht_mask);
    while ((idx = d->ht[slot]) != 0) {
        const HdPackDumpTile *t = &d->tiles[idx - 1];
        if (t->hash == ch && memcmp(t->pal, pal, 4) == 0 && memcmp(t->chr, chr, 16) == 0)
            return; /* already captured */
        slot = (slot + 1) & d->ht_mask;
    }
    if (d->count == d->cap) {
        int nc = d->cap ? d->cap * 2 : 128;
        HdPackDumpTile *nt = realloc(d->tiles, (size_t)nc * sizeof(HdPackDumpTile));
        if (!nt)
            return;
        d->tiles = nt;
        d->cap = nc;
    }
    memcpy(d->tiles[d->count].chr, chr, 16);
    memcpy(d->tiles[d->count].pal, pal, 4);
    d->tiles[d->count].hash = ch;
    d->count++;
    d->ht[slot] = d->count;
}

void hdpack_dump_capture_ppu(HdPackDumper *d, const Ppu *ppu, const uint8_t *oam_override)
{
    const uint8_t *oam;
    unsigned spr_h, table8;
    int n;
    if (!d || !ppu || !(ppu->mask & 0x10))
        return;
    oam = oam_override ? oam_override : ppu->oam;
    spr_h = (ppu->ctrl & 0x20) ? 16u : 8u;
    table8 = ((ppu->ctrl & 0x28) == 0x08) ? 0x1000u : 0u;

    for (n = 0; n < 64; n++) {
        const uint8_t *s = oam + n * 4;
        int sy = (int)s[0] + 1;
        uint8_t tile = s[1];
        uint8_t attr = s[2];
        uint8_t pal[4];
        if (sy >= PPU_H)
            continue;
        pal[0] = 0xFF;
        pal[1] = ppu->pal[0x10 | ((attr & 3) << 2) | 1] & 0x3F;
        pal[2] = ppu->pal[0x10 | ((attr & 3) << 2) | 2] & 0x3F;
        pal[3] = ppu->pal[0x10 | ((attr & 3) << 2) | 3] & 0x3F;

        if (spr_h == 16u) {
            unsigned base_addr = ((tile & 1u) << 12) | ((tile & 0xFEu) << 4);
            dump_add_tile(d, ppu->chr + (base_addr & 0x1FF0u), pal);
            dump_add_tile(d, ppu->chr + ((base_addr + 16u) & 0x1FF0u), pal);
        } else {
            unsigned addr = ((unsigned)tile << 4) + table8;
            dump_add_tile(d, ppu->chr + (addr & 0x1FF0u), pal);
        }
    }
}

static void make_dir_if_needed(const char *path)
{
#ifdef _WIN32
    (void)_mkdir(path);
#else
    (void)mkdir(path, 0755);
#endif
}

int hdpack_dump_finish(const HdPackDumper *d, const char *out_dir, char *err, size_t err_len)
{
    enum { COLS = 16, ROWS_MAX = 16, PER_SHEET = COLS * ROWS_MAX };
    uint32_t nes_rgb[8][64];
    char hires_path[1200], png_path[1200];
    FILE *hf;
    int sc, tw, n_sheets, s, i;

    if (!d || !out_dir || !out_dir[0]) {
        if (err && err_len)
            snprintf(err, err_len, "invalid dumper or output directory");
        return -1;
    }
    make_dir_if_needed(out_dir);
    screen_palette(nes_rgb);

    sc = d->scale >= 1 && d->scale <= HDPACK_MAX_SCALE ? d->scale : 2;
    tw = 8 * sc;
    n_sheets = d->count > 0 ? (d->count + PER_SHEET - 1) / PER_SHEET : 0;

    for (s = 0; s < n_sheets; s++) {
        int start = s * PER_SHEET;
        int n_in = d->count - start;
        int rows, img_w, img_h;
        uint32_t *img;
        if (n_in > PER_SHEET)
            n_in = PER_SHEET;
        rows = (n_in + COLS - 1) / COLS;
        img_w = COLS * tw;
        img_h = rows * tw;
        img = calloc((size_t)img_w * (size_t)img_h, sizeof(uint32_t));
        if (!img) {
            if (err && err_len)
                snprintf(err, err_len, "out of memory allocating sprite sheet");
            return -1;
        }
        for (i = 0; i < n_in; i++) {
            const HdPackDumpTile *t = &d->tiles[start + i];
            int gx = (i % COLS) * tw;
            int gy = (i / COLS) * tw;
            int ty, tx;
            for (ty = 0; ty < 8; ty++) {
                uint8_t p0 = t->chr[ty];
                uint8_t p1 = t->chr[ty + 8];
                for (tx = 0; tx < 8; tx++) {
                    int bit = 7 - tx;
                    unsigned cidx = (unsigned)(((p0 >> bit) & 1) | (((p1 >> bit) & 1) << 1));
                    uint32_t col = cidx == 0 ? 0x00000000u : (0xFF000000u | nes_rgb[0][t->pal[cidx] & 0x3F]);
                    int sy, sx;
                    for (sy = 0; sy < sc; sy++) {
                        uint32_t *rowp = img + (size_t)(gy + ty * sc + sy) * (size_t)img_w + (size_t)(gx + tx * sc);
                        for (sx = 0; sx < sc; sx++)
                            rowp[sx] = col;
                    }
                }
            }
        }
        snprintf(png_path, sizeof png_path, "%.900s/sprites_%02d.png", out_dir, s);
        if (png_write_rgba(png_path, img, img_w, img_h, img_w) != 0) {
            free(img);
            if (err && err_len)
                snprintf(err, err_len, "failed to write %.900s", png_path);
            return -1;
        }
        free(img);
    }

    snprintf(hires_path, sizeof hires_path, "%.900s/hires.txt", out_dir);
    hf = fopen(hires_path, "w");
    if (!hf) {
        if (err && err_len)
            snprintf(err, err_len, "cannot create %.900s", hires_path);
        return -1;
    }
    fprintf(hf, "# Generated by Pond to Pavement M10 HD Pack Creator (Mesen HD Pack format)\n");
    fprintf(hf, "# Edit the sprites_XX.png sheets and place this folder inside hdpacks/ to use in-game.\n");
    fprintf(hf, "<ver>100\n");
    fprintf(hf, "<scale>%d\n", sc);
    for (s = 0; s < n_sheets; s++)
        fprintf(hf, "<img>sprites_%02d.png\n", s);
    for (i = 0; i < d->count; i++) {
        const HdPackDumpTile *t = &d->tiles[i];
        int sheet = i / PER_SHEET;
        int idx_in = i % PER_SHEET;
        int gx = (idx_in % COLS) * tw;
        int gy = (idx_in / COLS) * tw;
        int b;
        fprintf(hf, "<tile>%d,", sheet);
        for (b = 0; b < 16; b++)
            fprintf(hf, "%02X", t->chr[b]);
        fprintf(hf, ",%02X%02X%02X%02X,%d,%d,1.0,N\n",
                t->pal[0], t->pal[1], t->pal[2], t->pal[3], gx, gy);
    }
    if (fclose(hf) != 0) {
        if (err && err_len)
            snprintf(err, err_len, "failed writing %.900s", hires_path);
        return -1;
    }
    return 0;
}

void hdpack_dump_free(HdPackDumper *d)
{
    if (!d)
        return;
    free(d->tiles);
    free(d->ht);
    memset(d, 0, sizeof *d);
}
