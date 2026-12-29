#include "video.h"
#include "pixfont.h"
#include <string.h>

#define NES_W 256
#define NES_H 240

const char *const video_filter_names[FILTER_COUNT] = {"nearest", "sharp", "bilinear"};

int video_filter_from_name(const char *name)
{
    int i;
    for (i = 0; i < FILTER_COUNT; i++)
        if (!SDL_strcasecmp(name, video_filter_names[i]))
            return i;
    return -1;
}

int video_open(Video *v, const char *title, int scale, int aspect, int fullscreen, int filter, int scanlines,
               const char *renderer, int use_gpu, int preset)
{
    Uint64 t0 = SDL_GetTicksNS(), t1;
    memset(v, 0, sizeof *v);
    v->filter = filter;
    v->aspect = aspect;
    v->scanlines = scanlines;
    v->even = 1;
    {
        int w, h;
        geometry_window(aspect, scale, NES_W, NES_H, &w, &h);
        v->win = SDL_CreateWindow(title, w, h,
                                  SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY |
                                      (fullscreen ? SDL_WINDOW_FULLSCREEN : 0));
    }
    if (!v->win)
        return -1;
    video_set_icon(v->win);
    t1 = SDL_GetTicksNS();
    SDL_Log("window created in %llu ms", (unsigned long long)((t1 - t0) / 1000000));
    v->preset = preset;
    v->pic_w = NES_W;
    v->pic_scale = 1;
    if (use_gpu && (v->gpu = gpu_open(v->win)) != NULL)
        return 0;
    v->ren = SDL_CreateRenderer(v->win, (renderer && renderer[0] && SDL_strcasecmp(renderer, "auto")) ? renderer : NULL);
    if (!v->ren)
        v->ren = SDL_CreateRenderer(v->win, NULL); /* unknown driver name: fall back */
    if (!v->ren) {
        SDL_DestroyWindow(v->win);
        v->win = NULL;
        return -1;
    }
    v->pic_w = NES_W;
    v->tex = SDL_CreateTexture(v->ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, NES_W, NES_H);
    if (!v->tex) {
        SDL_DestroyRenderer(v->ren);
        SDL_DestroyWindow(v->win);
        v->ren = NULL;
        v->win = NULL;
        return -1;
    }
    SDL_Log("renderer: %s (created in %llu ms)", SDL_GetRendererName(v->ren),
            (unsigned long long)((SDL_GetTicksNS() - t1) / 1000000));
    return 0;
}

/* Where the picture goes in the window (geometry.h): whole-number scale for square pixels in nearest mode,
 * otherwise the chosen aspect, with even lines when they fill the window within 15 %. */
static SDL_FRect output_rect(const Video *v, int ww, int wh)
{
    SDL_FRect r;
    float g[4];
    int w = v->pic_w ? v->pic_w : NES_W; /* 256, or 424 with the M9 widescreen mod */
    geometry_rect(v->aspect, v->even, v->filter == FILTER_NEAREST, w, NES_H - 2 * v->crop, ww, wh, g);
    r.x = g[0];
    r.y = g[1];
    r.w = g[2];
    r.h = g[3];
    return r;
}

void video_set_geometry(Video *v, int aspect, int crop, int even)
{
    v->aspect = aspect;
    v->crop = crop ? GEOMETRY_CROP : 0;
    v->even = even;
}

void video_set_look(Video *v, const GpuLook *look)
{
    if (v->gpu)
        gpu_set_look(v->gpu, look);
}

static void ensure_big(Video *v, int k)
{
    if (v->big && v->big_scale == k)
        return;
    if (v->big)
        SDL_DestroyTexture(v->big);
    v->big = SDL_CreateTexture(v->ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_TARGET, v->pic_w * k, NES_H * k);
    v->big_scale = v->big ? k : 0;
}

/* ---- text overlay in the launcher's look (docs/LAUNCHER_STYLE.md), in NES pixels, 8x8 Press Start 2P (pixfont.c) ---- */
enum { TEXT_TOAST, TEXT_MENU };
static void fill(SDL_Renderer *r, float x, float y, float w, float h, Uint8 cr, Uint8 cg, Uint8 cb, Uint8 ca)
{
    SDL_FRect f = {x, y, w, h};
    SDL_SetRenderDrawColor(r, cr, cg, cb, ca);
    SDL_RenderFillRect(r, &f);
}
#define INK 0x0b, 0x0b, 0x14
#define PAPER 0xff, 0xf8, 0xe7
#define YELLOW 0xff, 0xd2, 0x1f
#define RED 0xff, 0x4a, 0x1c
#define CYAN 0x5f, 0xd8, 0xff
#define GREY 0xc9, 0xc3, 0xb4

static char card_title[64], card_code[2][24], card_note[96];
static char shot_path[1024];

void video_set_card(const char *title, const char *code, const char *note)
{
    card_code[0][0] = card_code[1][0] = 0;
    if (!code || !code[0])
        return;
    SDL_snprintf(card_title, sizeof card_title, "%s", title);
    SDL_snprintf(card_note, sizeof card_note, "%s", note);
    /* "BT1-AAAAA-BBBBB-CCCCC-DDDDDD": two lines of large text fit 256 pixels */
    SDL_snprintf(card_code[0], sizeof card_code[0], "%.15s", code);
    SDL_snprintf(card_code[1], sizeof card_code[1], "%s", SDL_strlen(code) > 16 ? code + 16 : "");
}

void video_set_card_lines(const char *title, const char *line1, const char *line2, const char *note)
{
    SDL_snprintf(card_title, sizeof card_title, "%s", title);
    SDL_snprintf(card_note, sizeof card_note, "%s", note);
    SDL_snprintf(card_code[0], sizeof card_code[0], "%.15s", line1);
    SDL_snprintf(card_code[1], sizeof card_code[1], "%.15s", line2);
}

void video_request_shot(const char *path)
{
    SDL_snprintf(shot_path, sizeof shot_path, "%s", path);
}

int video_shot_pending(void)
{
    return shot_path[0] != 0;
}

/* The join code card: ink panel, yellow title tab, the code at twice the text size in paper colour, a grey note. */
static void draw_card(SDL_Renderer *r, float x0, float y0)
{
    float sx, sy, top = y0 + 76, w = 248, h = 84, x = x0 + 4;
    int i;
    if (!card_code[0][0])
        return;
    fill(r, x + 3, top + 3, w, h, RED, 255);
    fill(r, x, top, w, h, YELLOW, 255);
    fill(r, x + 2, top + 2, w - 4, h - 4, INK, 245);
    fill(r, x + 8, top - 6, (float)SDL_strlen(card_title) * 8 + 8, 13, INK, 255);
    fill(r, x + 9, top - 5, (float)SDL_strlen(card_title) * 8 + 6, 11, YELLOW, 255);
    SDL_SetRenderDrawColor(r, INK, 255);
    pixfont_text(r, x + 12, top - 3, card_title);
    SDL_GetRenderScale(r, &sx, &sy);
    SDL_SetRenderScale(r, sx * 2, sy * 2);
    SDL_SetRenderDrawColor(r, PAPER, 255);
    for (i = 0; i < 2; i++) {
        float tw = (float)SDL_strlen(card_code[i]) * 8;
        pixfont_text(r, (x0 + 128) / 2 - tw / 2, (top + 14 + (float)i * 22) / 2, card_code[i]);
    }
    SDL_SetRenderScale(r, sx, sy);
    SDL_SetRenderDrawColor(r, GREY, 255);
    pixfont_text(r, x0 + 128 - (float)SDL_strlen(card_note) * 4, top + h - 14, card_note);
}

static void draw_overlay(SDL_Renderer *r, float x0, float y0, const char *const *text, int n, int style)
{
    int i;
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    if (style == TEXT_TOAST)
        draw_card(r, x0, y0);
    if (style == TEXT_TOAST) { /* each line in its own cyan sticker */
        for (i = 0; i < n; i++) {
            float w = (float)SDL_strlen(text[i]) * 8 + 8, y = y0 + 4 + (float)i * 14;
            if (!text[i][0])
                continue;
            fill(r, x0 + 5, y + 1, w + 2, 12, INK, 255);        /* offset shadow */
            fill(r, x0 + 3, y - 1, w + 2, 12, INK, 255);        /* border */
            fill(r, x0 + 4, y, w, 10, CYAN, 255);
            SDL_SetRenderDrawColor(r, INK, 255);
            pixfont_text(r, x0 + 8, y + 1, text[i]);
        }
        return;
    }
    {
        int help = n; /* help = the lines after the last blank line (index > 1) */
        float top = y0 + 10, h, y;
        for (i = n - 1; i > 1; i--)
            if (!text[i][0]) {
                help = i + 1;
                break;
            }
        h = (float)(n - 1) * 10 + 10;
        fill(r, x0 + 5, top + 3, 250, h, RED, 255);       /* red offset shadow */
        fill(r, x0 + 2, top, 250, h, YELLOW, 255);        /* 2 px yellow border */
        fill(r, x0 + 4, top + 2, 246, h - 4, INK, 240);   /* ink body */
        if (n > 0) {                                      /* title tab on the top border */
            float tw = (float)SDL_strlen(text[0]) * 8 + 8;
            fill(r, x0 + 8, y0 + 2, tw + 4, 14, INK, 255);
            fill(r, x0 + 9, y0 + 3, tw + 2, 12, YELLOW, 255);
            SDL_SetRenderDrawColor(r, INK, 255);
            pixfont_text(r, x0 + 13, y0 + 5, text[0]);
        }
        y = top + 9;
        for (i = 2; i < n; i++, y += 10) {
            const char *t = text[i];
            if (i >= help) {
                if (i == help) { /* dotted rule above the help text */
                    float dx;
                    for (dx = x0 + 8; dx < x0 + 246; dx += 4)
                        fill(r, dx, y - 4, 2, 1, PAPER, 90);
                }
                SDL_SetRenderDrawColor(r, GREY, 255);
                pixfont_text(r, x0 + 8, y, t);
                continue;
            }
            if (!t[0])
                continue;
            if (t[0] == '>') { /* the selected item: yellow bar, ink text, red pointer */
                fill(r, x0 + 4, y - 1, 246, 10, YELLOW, 255);
                fill(r, x0 + 6, y, 2, 8, RED, 255);
                fill(r, x0 + 8, y + 1, 2, 6, RED, 255);
                fill(r, x0 + 10, y + 2, 2, 4, RED, 255);
                fill(r, x0 + 12, y + 3, 2, 2, RED, 255);
                SDL_SetRenderDrawColor(r, INK, 255);
            } else
                SDL_SetRenderDrawColor(r, PAPER, 255);
            pixfont_text(r, x0 + 16, y, t[0] && t[1] ? t + 2 : t);
        }
    }
}

/* GPU path: the chain draws the picture; text goes through an RGBA overlay at twice the NES resolution. */
static void present_gpu(Video *v, const uint32_t *pixels, const char *const *text, int text_lines, int style)
{
    int ww, wh, keep = v->filter;
    SDL_FRect dst;
    SDL_GetWindowSizeInPixels(v->win, &ww, &wh);
    v->filter = v->preset == GPU_PRESET_NEAREST ? FILTER_NEAREST : FILTER_SHARP;
    dst = output_rect(v, ww, wh);
    v->filter = keep;
    if (card_code[0][0] && style == TEXT_TOAST && text_lines == 0) {
        static const char *const none[1] = {""};
        text = none; /* draw the card even without toast lines */
        text_lines = 1;
    }
    if (text_lines > 0 && !v->overlay) {
        v->overlay = SDL_CreateSurface(NES_W * 2, NES_H * 2, SDL_PIXELFORMAT_ARGB8888);
        v->overlay_ren = v->overlay ? SDL_CreateSoftwareRenderer(v->overlay) : NULL;
    }
    if (text_lines > 0 && v->overlay_ren) {
        SDL_Renderer *r = v->overlay_ren;
        SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
        SDL_SetRenderDrawColor(r, 0, 0, 0, 0);
        SDL_RenderClear(r);
        SDL_SetRenderScale(r, 2, 2);
        draw_overlay(r, 0, 0, text, text_lines, style);
        SDL_SetRenderScale(r, 1, 1);
        SDL_RenderPresent(r);
    }
    int sc = v->pic_scale > 0 ? v->pic_scale : 1;
    int pw = v->pic_w * sc;
    int ph = (NES_H - 2 * v->crop) * sc;
    if (gpu_set_frame_size(v->gpu, pw, ph) != 0)
        return;
    gpu_set_logical_height(v->gpu, NES_H - 2 * v->crop);
    gpu_present(v->gpu, pixels + (v->crop * sc) * pw, (sc == 1 && v->idx) ? v->idx + v->crop * v->pic_w : NULL,
                (GpuPreset)v->preset, dst, text_lines > 0 && v->overlay_ren ? v->overlay : NULL);
    if (shot_path[0]) {
        if (ww > 0 && wh > 0) {
            uint32_t *buf = SDL_malloc((size_t)ww * (size_t)wh * sizeof(uint32_t));
            if (buf) {
                if (gpu_render_offscreen(v->gpu, pixels + (v->crop * sc) * pw,
                                         (sc == 1 && v->idx) ? v->idx + v->crop * v->pic_w : NULL,
                                         (GpuPreset)v->preset, ww, wh, dst, buf) == 0) {
                    SDL_Surface *s = SDL_CreateSurfaceFrom(ww, wh, SDL_PIXELFORMAT_ARGB8888, buf, ww * 4);
                    if (s) {
                        if (!SDL_SavePNG(s, shot_path))
                            SDL_Log("window shot: %s", SDL_GetError());
                        SDL_DestroySurface(s);
                    }
                }
                SDL_free(buf);
            }
        }
        shot_path[0] = 0;
    }
}

static void present(Video *v, const uint32_t *pixels, const char *const *text, int text_lines, int style)
{
    int ww, wh, i;
    SDL_FRect dst, vis;
    SDL_Texture *src = v->tex;

    if (v->gpu) {
        present_gpu(v, pixels, text, text_lines, style);
        return;
    }
    if (!v->tex)
        return;

    int sc = v->pic_scale > 0 ? v->pic_scale : 1;
    SDL_UpdateTexture(v->tex, NULL, pixels, v->pic_w * sc * (int)sizeof(uint32_t));
    SDL_GetRenderOutputSize(v->ren, &ww, &wh);
    dst = output_rect(v, ww, wh);

    /* integer-scaled stage: for the sharp filter, and for scanlines in every mode (1x sources) */
    vis = (SDL_FRect){0, (float)(v->crop * sc), (float)(v->pic_w * sc), (float)((NES_H - 2 * v->crop) * sc)};
    if (sc == 1 && (v->filter == FILTER_SHARP || v->scanlines)) {
        int k = (int)SDL_ceilf(dst.h / vis.h);
        if (v->filter == FILTER_BILINEAR || v->filter == FILTER_NEAREST)
            k = SDL_max(2, (int)(dst.h / vis.h)); /* scanlines need at least 2 output rows per NES row */
        k = SDL_clamp(k, 1, 8);
        ensure_big(v, k);
        if (v->big) {
            SDL_SetRenderTarget(v->ren, v->big);
            SDL_SetTextureScaleMode(v->tex, SDL_SCALEMODE_NEAREST);
            SDL_RenderTexture(v->ren, v->tex, NULL, NULL);
            if (v->scanlines && k >= 2) {
                SDL_SetRenderDrawBlendMode(v->ren, SDL_BLENDMODE_BLEND);
                SDL_SetRenderDrawColor(v->ren, 0, 0, 0, 96);
                for (i = 0; i < NES_H; i++) {
                    SDL_FRect line = {0, (float)(i * k + k - SDL_max(1, k / 3)), (float)(v->pic_w * k),
                                      (float)SDL_max(1, k / 3)};
                    SDL_RenderFillRect(v->ren, &line);
                }
            }
            SDL_SetRenderTarget(v->ren, NULL);
            src = v->big;
            vis.x *= (float)k;
            vis.y *= (float)k;
            vis.w *= (float)k;
            vis.h *= (float)k;
        }
    }
    SDL_SetTextureScaleMode(src, v->filter == FILTER_NEAREST ? SDL_SCALEMODE_NEAREST : SDL_SCALEMODE_LINEAR);

    SDL_SetRenderDrawColor(v->ren, 0, 0, 0, 255);
    SDL_RenderClear(v->ren);
    SDL_RenderTexture(v->ren, src, &vis, &dst);
    if (text_lines > 0 || (card_code[0][0] && style == TEXT_TOAST)) {
        float scale = SDL_max(1.0f, SDL_floorf(dst.h / NES_H));
        float ox = dst.x / scale;
        if (style == TEXT_MENU && v->pic_w > NES_W)
            ox += ((float)(v->pic_w - NES_W)) * 0.5f;
        SDL_SetRenderScale(v->ren, scale, scale);
        draw_overlay(v->ren, ox, dst.y / scale, text, text_lines, style);
        SDL_SetRenderScale(v->ren, 1, 1);
    }
    if (shot_path[0]) { /* tests: the whole window, text included */
        SDL_Surface *s = SDL_RenderReadPixels(v->ren, NULL);
        if (s) {
            if (!SDL_SavePNG(s, shot_path))
                SDL_Log("window shot: %s", SDL_GetError());
            SDL_DestroySurface(s);
        }
        shot_path[0] = 0;
    }
    SDL_RenderPresent(v->ren);
}

void video_set_icon(SDL_Window *w)
{
    const char *base = SDL_GetBasePath();
    char path[1024];
    SDL_Surface *s;
    if (!base)
        return;
    SDL_snprintf(path, sizeof path, "%sart/icon.png", base);
    if ((s = SDL_LoadPNG(path)) != NULL) {
        SDL_SetWindowIcon(w, s);
        SDL_DestroySurface(s);
    }
}

void video_draw_overlay(SDL_Renderer *r, float x0, float y0, const char *const *text, int n, int menu)
{
    draw_overlay(r, x0, y0, text, n, menu ? TEXT_MENU : TEXT_TOAST);
}

void video_present(Video *v, const uint32_t *pixels, const char *const *text, int text_lines)
{
    present(v, pixels, text, text_lines, TEXT_TOAST);
}

void video_present_menu(Video *v, const uint32_t *pixels, const char *const *text, int text_lines)
{
    present(v, pixels, text, text_lines, TEXT_MENU);
}

int video_set_width(Video *v, int w)
{
    SDL_Texture *t;
    int sc = v->pic_scale > 0 ? v->pic_scale : 1;
    if (w == v->pic_w)
        return 0;
    if (v->gpu) { /* GPU shader path: the chain takes any width */
        if (gpu_set_frame_size(v->gpu, w * sc, (NES_H - 2 * v->crop) * sc) != 0)
            return -1;
        if (!(SDL_GetWindowFlags(v->win) & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_MAXIMIZED))) {
            int ww, wh;
            SDL_GetWindowSize(v->win, &ww, &wh);
            SDL_SetWindowSize(v->win, ww * w / (v->pic_w ? v->pic_w : NES_W), wh);
        }
        v->pic_w = w;
        return 0;
    }
    if (!v->ren)
        return -1;
    t = SDL_CreateTexture(v->ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, w * sc, NES_H * sc);
    if (!t)
        return -1;
    SDL_DestroyTexture(v->tex);
    v->tex = t;
    if (!(SDL_GetWindowFlags(v->win) & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_MAXIMIZED))) {
        int ww, wh; /* keep the height, follow the picture's width */
        SDL_GetWindowSize(v->win, &ww, &wh);
        SDL_SetWindowSize(v->win, ww * w / (v->pic_w ? v->pic_w : NES_W), wh);
    }
    v->pic_w = w;
    if (v->big)
        SDL_DestroyTexture(v->big);
    v->big = NULL;
    v->big_scale = 0;
    return 0;
}

int video_set_scale(Video *v, int scale)
{
    SDL_Texture *t;
    if (scale < 1)
        scale = 1;
    if (scale > 4)
        scale = 4;
    if (scale == v->pic_scale)
        return 0;
    if (v->gpu) {
        if (gpu_set_frame_size(v->gpu, v->pic_w * scale, (NES_H - 2 * v->crop) * scale) != 0)
            return -1;
        v->pic_scale = scale;
        return 0;
    }
    if (!v->ren)
        return -1;
    t = SDL_CreateTexture(v->ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, v->pic_w * scale,
                          NES_H * scale);
    if (!t)
        return -1;
    SDL_DestroyTexture(v->tex);
    v->tex = t;
    v->pic_scale = scale;
    if (v->big)
        SDL_DestroyTexture(v->big);
    v->big = NULL;
    v->big_scale = 0;
    return 0;
}

void video_close(Video *v)
{
    if (v->overlay_ren)
        SDL_DestroyRenderer(v->overlay_ren);
    if (v->overlay)
        SDL_DestroySurface(v->overlay);
    if (v->gpu)
        gpu_close(v->gpu);
    if (v->big)
        SDL_DestroyTexture(v->big);
    if (v->tex)
        SDL_DestroyTexture(v->tex);
    if (v->ren)
        SDL_DestroyRenderer(v->ren);
    if (v->win)
        SDL_DestroyWindow(v->win);
    memset(v, 0, sizeof *v);
}
