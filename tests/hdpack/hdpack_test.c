/* ROM-free, SDL-free unit test for M10 Mesen-HD-compatible sprite & tile pack loader (hdpack.c). */
#include "platform/hdpack.h"
#include "platform/screen.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <direct.h>
#define MKDIR(p) _mkdir(p)
#else
#include <sys/stat.h>
#include <unistd.h>
#define MKDIR(p) mkdir(p, 0755)
#endif

static int fails = 0;

static void check(int cond, const char *msg)
{
    if (cond) {
        printf("ok  : %s\n", msg);
    } else {
        printf("FAIL: %s\n", msg);
        fails++;
    }
}

/* Synthetic 32x16 2x sheet: left 16x16 = solid red (0xFFFF0000) with top-left pixel semi-transparent blue,
 * right 16x16 = solid green (0xFF00FF00) for default fallback. */
static uint32_t *mock_load_img(const char *path, int *w, int *h, void *user)
{
    uint32_t *px;
    int y, x;
    (void)user;
    if (!strstr(path, "sheet0.png"))
        return NULL;
    *w = 32;
    *h = 16;
    px = calloc(32 * 16, sizeof(uint32_t));
    if (!px)
        return NULL;
    for (y = 0; y < 16; y++) {
        for (x = 0; x < 16; x++)
            px[y * 32 + x] = 0xFFFF0000u;
        for (x = 16; x < 32; x++)
            px[y * 32 + x] = 0xFF00FF00u;
    }
    /* Make (0,0) of tile 0 half-transparent blue (alpha=128) to test alpha blend & flip */
    px[0] = 0x800000FFu;
    /* Make (1,0) of tile 0 fully transparent to test passthrough */
    px[1] = 0x00000000u;
    return px;
}

/* Minimal stored-zlib RGBA PNG reader for round-trip verification of png_write_rgba + hdpack_dump_finish */
static uint32_t read_be32(const uint8_t *p)
{
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3];
}

static uint32_t *read_stored_rgba_png(const char *path, int *w, int *h, void *user)
{
    FILE *f = fopen(path, "rb");
    uint8_t *buf = NULL, *raw = NULL;
    uint32_t *px = NULL;
    long sz;
    size_t pos = 8, raw_pos = 0, raw_need = 0;
    int img_w = 0, img_h = 0, color_type = 0, y, x;
    (void)user;
    if (!f)
        return NULL;
    fseek(f, 0, SEEK_END);
    sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (sz < 33) {
        fclose(f);
        return NULL;
    }
    buf = malloc((size_t)sz);
    if (!buf || fread(buf, 1, (size_t)sz, f) != (size_t)sz) {
        free(buf);
        fclose(f);
        return NULL;
    }
    fclose(f);
    if (memcmp(buf, "\x89PNG\r\n\x1a\n", 8) != 0) {
        free(buf);
        return NULL;
    }
    while (pos + 12 <= (size_t)sz) {
        uint32_t clen = read_be32(buf + pos);
        const uint8_t *ctype = buf + pos + 4;
        const uint8_t *cdata = buf + pos + 8;
        if (pos + 12 + clen > (size_t)sz)
            break;
        if (memcmp(ctype, "IHDR", 4) == 0 && clen == 13) {
            img_w = (int)read_be32(cdata);
            img_h = (int)read_be32(cdata + 4);
            color_type = cdata[9];
            if (img_w <= 0 || img_h <= 0 || color_type != 6)
                break;
            raw_need = ((size_t)img_w * 4u + 1u) * (size_t)img_h;
            raw = malloc(raw_need);
            if (!raw)
                break;
        } else if (memcmp(ctype, "IDAT", 4) == 0 && raw && clen > 6) {
            size_t zpos = 2; /* skip zlib header */
            while (zpos + 5 <= clen - 4) {
                uint8_t bfinal = cdata[zpos++];
                uint16_t blen = (uint16_t)(cdata[zpos] | ((uint16_t)cdata[zpos + 1] << 8));
                zpos += 4;
                if (zpos + blen > clen - 4 || raw_pos + blen > raw_need)
                    break;
                memcpy(raw + raw_pos, cdata + zpos, blen);
                raw_pos += blen;
                zpos += blen;
                if (bfinal & 1)
                    break;
            }
        }
        pos += 12 + clen;
    }
    if (raw && img_w > 0 && img_h > 0 && raw_pos == ((size_t)img_w * 4u + 1u) * (size_t)img_h) {
        px = malloc((size_t)img_w * (size_t)img_h * sizeof(uint32_t));
        if (px) {
            size_t stride = (size_t)img_w * 4u + 1u;
            for (y = 0; y < img_h; y++) {
                const uint8_t *r = raw + (size_t)y * stride + 1u;
                for (x = 0; x < img_w; x++)
                    px[(size_t)y * (size_t)img_w + (size_t)x] =
                        ((uint32_t)r[x * 4 + 3] << 24) | ((uint32_t)r[x * 4] << 16) |
                        ((uint32_t)r[x * 4 + 1] << 8) | r[x * 4 + 2];
            }
            *w = img_w;
            *h = img_h;
        }
    }
    free(raw);
    free(buf);
    return px;
}

int main(void)
{
    const char *dir = "hdpack_test_tmp";
    const char *pack_dir = "hdpack_test_tmp/demo_2x";
    char hires_path[256], err[256];
    FILE *f;
    HdPack hp;
    uint8_t chr0[16] = {0xAA, 0x55, 0xAA, 0x55, 0xAA, 0x55, 0xAA, 0x55,
                        0x0F, 0xF0, 0x0F, 0xF0, 0x0F, 0xF0, 0x0F, 0xF0};
    uint8_t pal_exact[4] = {0xFF, 0x16, 0x27, 0x30};
    uint8_t pal_other[4] = {0xFF, 0x01, 0x02, 0x03};
    char scanned[4][128];
    int nscan;

    MKDIR(dir);
    MKDIR(pack_dir);
    snprintf(hires_path, sizeof hires_path, "%s/hires.txt", pack_dir);
    f = fopen(hires_path, "w");
    check(f != NULL, "create temp hires.txt");
    if (!f)
        return 1;
    fprintf(f, "# synthetic 2x Mesen HD pack\n");
    fprintf(f, "<ver>100\n");
    fprintf(f, "<scale>2\n");
    fprintf(f, "<img>sheet0.png\n");
    fprintf(f, "<tile>0,AA55AA55AA55AA550FF00FF00FF00FF0,FF162730,0,0,1.0,N\n");
    fprintf(f, "<tile>0,AA55AA55AA55AA550FF00FF00FF00FF0,FF000000,16,0,0.5,Y\n");
    fclose(f);

    nscan = hdpack_scan_dir(dir, scanned, 4);
    check(nscan == 1 && strcmp(scanned[0], "demo_2x") == 0, "hdpack_scan_dir finds pack folder");

    memset(&hp, 0, sizeof hp);
    check(hdpack_load(&hp, pack_dir, mock_load_img, NULL, err, sizeof err) == 0, "hdpack_load succeeds");
    check(hp.scale == 2 && hp.count == 2, "parsed scale=2 and 2 tiles");

    const HdPackEntry *e_exact = hdpack_lookup(&hp, chr0, pal_exact);
    check(e_exact != NULL && e_exact->pixels[2] == 0xFFFF0000u, "exact (CHR, palette) match returns red tile");

    const HdPackEntry *e_def = hdpack_lookup(&hp, chr0, pal_other);
    check(e_def != NULL && ((e_def->pixels[0] >> 8) & 0xFFu) == 0x80u, "defaultTile=Y fallback applies 0.5 brightness");

    /* Render one synthetic 2x frame with sprite 0 using chr0 + pal_exact at (x=16, y=17) */
    Ppu ppu;
    static uint32_t base[PPU_W * PPU_H];
    static uint32_t out[(PPU_W * 2) * (PPU_H * 2)];
    memset(&ppu, 0, sizeof ppu);
    for (int i = 0; i < PPU_W * PPU_H; i++)
        base[i] = 0xFF102030u;
    memcpy(ppu.chr + 0x0010, chr0, 16);
    ppu.mask = 0x1E; /* BG + sprites + left 8 visible */
    ppu.pal[0x11] = 0x16;
    ppu.pal[0x12] = 0x27;
    ppu.pal[0x13] = 0x30;
    /* Hide all sprites, then enable sprite 0 at y=16 (drawn at 17), tile 1, pal 0, x=16 */
    for (int i = 0; i < 64; i++)
        ppu.oam[i * 4] = 0xF8;
    ppu.oam[0] = 16;
    ppu.oam[1] = 1;
    ppu.oam[2] = 0;
    ppu.oam[3] = 16;
    hdpack_render_frame(&hp, &ppu, NULL, NULL, base, PPU_W, PPU_W, 0, out, PPU_W * 2);
    check(hp.hits_frame == 1, "rendered 1 HD sprite replacement");
    /* At (x=16*2+2, y=17*2): opaque red from HD sheet */
    check(out[(17 * 2) * (PPU_W * 2) + (16 * 2 + 2)] == 0xFFFF0000u, "HD opaque pixel replaces upscaled base");
    /* At (x=16*2+1, y=17*2): alpha=0 transparent pixel preserves base 0xFF102030 */
    check(out[(17 * 2) * (PPU_W * 2) + (16 * 2 + 1)] == 0xFF102030u, "HD transparent pixel preserves base frame");
    /* At (x=16*2, y=17*2): alpha=128 blue blended over 0xFF102030 -> R~8, G~16, B~152 */
    uint32_t blended = out[(17 * 2) * (PPU_W * 2) + (16 * 2)];
    check(((blended >> 16) & 0xFFu) < 0x10u && (blended & 0xFFu) > 0x80u, "HD semi-transparent pixel alpha-blends cleanly");

    /* Test horizontal flip: semi-transparent blue moves to right edge (x=16*2+15) */
    ppu.oam[2] = 0x40;
    hdpack_render_frame(&hp, &ppu, NULL, NULL, base, PPU_W, PPU_W, 0, out, PPU_W * 2);
    check((out[(17 * 2) * (PPU_W * 2) + (16 * 2 + 15)] & 0xFFu) > 0x80u, "HD horizontal flip mirrors replacement tile");

    /* Test behind-background priority: when fb bit 6 is clear (opaque BG), sprite pixel is skipped */
    ppu.oam[2] = 0x20;
    ppu.fb[17 * PPU_W + 16] = 0x00; /* opaque BG */
    hdpack_render_frame(&hp, &ppu, NULL, NULL, base, PPU_W, PPU_W, 0, out, PPU_W * 2);
    check(out[(17 * 2) * (PPU_W * 2) + (16 * 2 + 2)] == 0xFF102030u, "HD behind-BG sprite respects opaque background");

    /* Test 1x sprite masking via Screen.bg_idx + Screen.spr_mask when HD tile has transparent cutout */
    {
        static Screen scr;
        const HdPackBgMask bg_mask = {scr.bg_idx, scr.spr_mask, scr.emph};
        uint32_t pal_rgb[8][64];
        memset(&scr, 0, sizeof scr);
        screen_palette(pal_rgb);
        scr.bg_idx[17][16] = 0x11; /* sky blue pure BG */
        scr.spr_mask[17][16] = 1;  /* 1x sprite pixel was baked into base[17*PPU_W+16] = 0xFF102030 */
        ppu.oam[2] = 0;            /* normal foreground sprite, transparent pixel at HD (1,0) */
        hdpack_render_frame(&hp, &ppu, &bg_mask, NULL, base, PPU_W, PPU_W, 0, out, PPU_W * 2);
        check(out[(17 * 2) * (PPU_W * 2) + (16 * 2 + 1)] == (0xFF000000u | pal_rgb[0][0x11]),
              "HD transparent cutout restores pure Screen.bg_idx instead of 1x sprite pixel");

        /* Codex P2: unreplaced foreground sprite (OAM 0) overlapping matched rear HD sprite (OAM 1)
         * must keep its 1x foreground pixels intact at both cutout and opaque HD subpixels. */
        memcpy(ppu.oam + 4, ppu.oam, 4); /* OAM 1 = matched HD tile 1 at (16, 17) */
        ppu.oam[1] = 2;                  /* OAM 0 = unreplaced solid tile 2 at (16, 17) */
        memset(ppu.chr + 32, 0xFF, 8);
        memset(ppu.chr + 40, 0x00, 8);
        check(hdpack_lookup(&hp, ppu.chr + 32, pal_exact) == NULL, "OAM 0 tile 2 is unreplaced");
        hdpack_render_frame(&hp, &ppu, &bg_mask, NULL, base, PPU_W, PPU_W, 0, out, PPU_W * 2);
        check(out[(17 * 2) * (PPU_W * 2) + (16 * 2 + 1)] == base[17 * PPU_W + 16] &&
              out[(17 * 2 + 1) * (PPU_W * 2) + (16 * 2)] == base[17 * PPU_W + 16],
              "unreplaced foreground OAM 0 survives overlapping rear matched HD OAM 1");

        /* A hidden OAM 0 must still block a later HD sprite. */
        ppu.oam[2] = 0x20;
        ppu.fb[17 * PPU_W + 17] = 0;
        hdpack_render_frame(&hp, &ppu, &bg_mask, NULL, base, PPU_W, PPU_W, 0, out, PPU_W * 2);
        check(out[34 * PPU_W * 2 + 34] == base[17 * PPU_W + 17], "hidden OAM 0 blocks HD OAM 1");
        /* OAM 0's HD art extends into a transparent native texel. A hidden OAM 1 must not clip it. */
        ppu.oam[1] = 1;
        ppu.oam[2] = 0;
        ppu.oam[5] = 2;
        ppu.oam[6] = 0x20;
        hdpack_render_frame(&hp, &ppu, &bg_mask, NULL, base, PPU_W, PPU_W, 0, out, PPU_W * 2);
        check(out[34 * PPU_W * 2 + 34] == 0xFFFF0000u, "hidden OAM 1 preserves HD OAM 0 extension");

        /* Reverse overlap: two matched HD sprites (OAM 0 semi-transparent blue over OAM 1 solid red) */
        ppu.oam[1] = 1;
        ppu.oam[4 + 1] = 1;
        ppu.oam[4 + 2] = 0x40; /* flipped rear tile -> solid red at (0,0) */
        hdpack_render_frame(&hp, &ppu, &bg_mask, NULL, base, PPU_W, PPU_W, 0, out, PPU_W * 2);
        {
            uint32_t mix = out[(17 * 2) * (PPU_W * 2) + (16 * 2)];
            check(((mix >> 16) & 0xFFu) > 0x60u && (mix & 0xFFu) > 0x60u,
                  "matched foreground HD alpha-blends cleanly over matched rear HD sprite");
        }
        ppu.oam[4] = 0xF8;
        ppu.oam[4 + 2] = 0;

        /* 8x16 mode with dual flip (H+V): second half tile 1 cutout restores pure BG */
        ppu.ctrl = 0x20;
        ppu.oam[1] = 0;
        ppu.oam[2] = 0xC0;
        scr.spr_mask[24][23] = 1;
        scr.bg_idx[24][23] = 0x11;
        hdpack_render_frame(&hp, &ppu, &bg_mask, NULL, base, PPU_W, PPU_W, 0, out, PPU_W * 2);
        check(out[(24 * 2 + 1) * (PPU_W * 2) + (23 * 2)] == (0xFF000000u | pal_rgb[0][0x11]),
              "8x16 dual-flipped HD cutout restores pure Screen.bg_idx");

        /* Wide 424px right-edge sprite with +84 offset and row padding must not write past row width */
        ppu.ctrl = 0;
        ppu.oam[1] = 1;
        ppu.oam[2] = 0;
        ppu.oam[3] = 255;
        {
            static uint32_t wide[424 * PPU_H], wideout[852 * (PPU_H * 2)];
            int pad_changed = 0;
            for (int i = 0; i < 852 * (PPU_H * 2); i++)
                wideout[i] = 0x11223344u;
            hdpack_render_frame(&hp, &ppu, &bg_mask, NULL, wide, 424, 424, 84, wideout, 852);
            for (int y = 0; y < PPU_H * 2; y++)
                for (int x = 848; x < 852; x++)
                    pad_changed += (wideout[y * 852 + x] != 0x11223344u);
            check(pad_changed == 0, "wide 424px HD sprite respects stride padding");
        }
        ppu.oam[3] = 16;
    }

    hdpack_free(&hp);
    remove(hires_path);
#ifdef _WIN32
    _rmdir(pack_dir);
#else
    rmdir(pack_dir);
#endif

    /* Test M10 HD Pack Creator round-trip: dump sprite from PPU -> real RGBA PNG + hires.txt -> load -> render */
    {
        const char *dump_dir = "hdpack_test_tmp/dumped_2x";
        char dump_hires[256], dump_png[256];
        HdPackDumper d;
        HdPack hp2;
        hdpack_dump_init(&d, 2);
        ppu.oam[2] = 0; /* normal sprite 0 using chr0 + pal_exact */
        hdpack_dump_capture_ppu(&d, &ppu, NULL);
        hdpack_dump_capture_ppu(&d, &ppu, NULL); /* duplicate capture must deduplicate */
        check(d.count == 1, "hdpack_dump_capture_ppu deduplicates unique sprite tiles");
        check(hdpack_dump_finish(&d, dump_dir, err, sizeof err) == 0, "hdpack_dump_finish writes RGBA PNG + hires.txt");
        hdpack_dump_free(&d);

        memset(&hp2, 0, sizeof hp2);
        check(hdpack_load(&hp2, dump_dir, read_stored_rgba_png, NULL, err, sizeof err) == 0,
              "hdpack_load reloads dumped pack from real RGBA PNG");
        check(hp2.scale == 2 && hp2.count == 1, "reloaded dumped pack has scale=2 and 1 tile");
        const HdPackEntry *e_rt = hdpack_lookup(&hp2, chr0, pal_exact);
        check(e_rt != NULL, "reloaded dumped pack matches original (CHR, palette)");
        /* chr0 row 0: plane0=0xAA (10101010), plane1=0x0F (00001111) -> pixel 0 is color 1 (opaque), pixel 1 is color 0 (alpha=0) */
        check(e_rt != NULL && (e_rt->pixels[0] >> 24) == 0xFFu && (e_rt->pixels[2] >> 24) == 0x00u,
              "dumped RGBA PNG preserves transparent color 0 and opaque color 1..3");
        hdpack_render_frame(&hp2, &ppu, NULL, NULL, base, PPU_W, PPU_W, 0, out, PPU_W * 2);
        check(hp2.hits_frame == 1, "reloaded dumped pack renders sprite replacement cleanly");
        hdpack_free(&hp2);

        snprintf(dump_hires, sizeof dump_hires, "%s/hires.txt", dump_dir);
        snprintf(dump_png, sizeof dump_png, "%s/sprites_00.png", dump_dir);
        remove(dump_hires);
        remove(dump_png);
#ifdef _WIN32
        _rmdir(dump_dir);
        _rmdir(dir);
#else
        rmdir(dump_dir);
        rmdir(dir);
#endif
    }
    printf("hdpack_test: %s\n", fails ? "FAIL" : "PASS");
    return fails ? 1 : 0;
}
