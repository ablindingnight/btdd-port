/* Window, scaling and on-screen text for btdd_play (SDL3 renderer, no shaders).
 * Scaling filters:
 *   nearest  - square pixels at the largest integer scale (or 8:7 pixels in 4:3 mode, nearest)
 *   sharp    - "sharp bilinear": nearest to an integer multiple first, then bilinear to the final size, so
 *              pixels stay crisp and evenly sized at any window size or aspect
 *   bilinear - plain bilinear from 256x240
 * Scanlines: optional dark line under every NES row (applied at the integer-scaled stage, needs scale >= 2). */
#ifndef BTDD_VIDEO_H
#define BTDD_VIDEO_H
#include "geometry.h"
#include "gpu.h"
#include <SDL3/SDL.h>
#include <stdint.h>

enum { FILTER_NEAREST, FILTER_SHARP, FILTER_BILINEAR, FILTER_COUNT };
extern const char *const video_filter_names[FILTER_COUNT];

typedef struct Video {
    SDL_Window *win;
    SDL_Renderer *ren;
    SDL_Texture *tex;     /* 256x240 picture */
    SDL_Texture *big;     /* integer-scaled intermediate (sharp filter, scanlines) */
    int big_scale;
    int filter, aspect, scanlines; /* aspect: ASPECT_* (geometry.h) */
    int crop;             /* overscan crop: lines hidden top and bottom (0 or GEOMETRY_CROP) */
    int even;             /* even lines: whole-number vertical scale when it fills within 15 % */
    const uint32_t *idx;  /* palette index | emphasis << 8 per pixel, same layout as the picture (composite) */
    int pic_w;            /* logical NES picture width: 256, or 424 with widescreen */
    int pic_scale;        /* HD pack pixel multiplier (1 = native 1x, 2..4 = HD pack) */
    Gpu *gpu;             /* M10 GPU shader path (NULL = SDL renderer) */
    int preset;           /* GpuPreset when gpu is set */
    SDL_Surface *overlay; /* text for the GPU path, drawn by a software renderer */
    SDL_Renderer *overlay_ren;
} Video;

/* renderer: SDL render driver name or NULL/"auto"; use_gpu: try the GPU shader path first (preset = GpuPreset),
 * falling back to the SDL renderer. Returns 0 on success. */
int video_open(Video *v, const char *title, int scale, int aspect, int fullscreen, int filter, int scanlines,
               const char *renderer, int use_gpu, int preset);
/* Draws the picture (0xFFRRGGBB, 256x240) plus optional text lines at the top-left (status toasts), then presents. */
void video_present(Video *v, const uint32_t *pixels, const char *const *text, int text_lines);
/* Same, with the lines laid out as the settings menu from menu_render() (title, blank, items with "> " marking the
 * selection, blank, help): the launcher's look, docs/LAUNCHER_STYLE.md "In-game menu". */
void video_present_menu(Video *v, const uint32_t *pixels, const char *const *text, int text_lines);
/* Geometry (geometry.h): aspect, overscan crop (0 / GEOMETRY_CROP lines), even lines. */
void video_set_geometry(Video *v, int aspect, int crop, int even);
/* CRT settings for the GPU path's CRT presets. */
void video_set_look(Video *v, const GpuLook *look);
/* Picture width for the next frames (256 or a wide picture); -1 if this path cannot (GPU path for now). */
int video_set_width(Video *v, int w);
/* HD pack pixel scale multiplier (1..4) for incoming pixel buffers; 0 on success. */
int video_set_scale(Video *v, int scale);
void video_close(Video *v);
/* Sets the window icon from art/icon.png next to the exe (tools/make_icon.ps1); no-op if it is missing. On Windows
 * the exe also carries it as a resource (res/win/icon.rc). */
void video_set_icon(SDL_Window *w);
/* The overlay alone, in NES pixels on any renderer (current render scale applies); menu = 1 for menu_render() lines,
 * 0 for status toasts. The launcher's --ui-shot in-game uses it. */
void video_draw_overlay(SDL_Renderer *r, float x0, float y0, const char *const *text, int n, int menu);
int video_filter_from_name(const char *name); /* -1 if unknown */
/* Online: a centered card with the join code in large monospaced groups (NULL code = no card). */
void video_set_card(const char *title, const char *code, const char *note);
/* The same card with two large lines of up to 15 characters each. */
void video_set_card_lines(const char *title, const char *line1, const char *line2, const char *note);
/* Tests: save the next presented window (SDL renderer path) as a PNG; video_shot_pending() is 0 once done. */
void video_request_shot(const char *path);
int video_shot_pending(void);

#endif
