/* GPU shader path for btdd_play (M10 prototype): SDL3's GPU API runs a small shader chain on the 256x240 picture.
 *
 *   NES picture (256x240) -> [upscale pass to an offscreen texture, optional] -> output pass to the window
 *   viewport (nearest / sharp bilinear / bilinear / CRT) -> overlay text on top.
 *
 * Shaders are our own HLSL in shaders/, compiled to DXBC by tools/build_shaders.py (D3D12 backend). Where the
 * GPU path cannot start (no D3D12, other platforms for now) video.c keeps the SDL_Renderer path. Display only:
 * emulation never sees any of this. */
#ifndef BTDD_GPU_H
#define BTDD_GPU_H
#include <SDL3/SDL.h>
#include <stdint.h>

typedef enum GpuPreset {
    GPU_PRESET_NEAREST,  /* square pixels, crisp (integer sizes look best) */
    GPU_PRESET_SHARP,    /* sharp bilinear: crisp and even at any size / 4:3 */
    GPU_PRESET_BILINEAR, /* smooth */
    GPU_PRESET_CRT,      /* scanline beams, aperture-grille mask, gamma */
    GPU_PRESET_SMOOTH,   /* pixel-art upscaler 2x (edges smoothed, colors kept), then sharp bilinear */
    GPU_PRESET_SMOOTH_CRT, /* the upscaler, then the CRT */
    GPU_PRESET_MMPX,     /* MMPX 2x (style-preserving pixel-art magnification), then sharp bilinear */
    GPU_PRESET_XBR,      /* xBR-style edge smoothing computed at the output size (any scale) */
    GPU_PRESET_CRT_COMPOSITE, /* the NES composite signal decoded from palette indices + emphasis, then the CRT */
    GPU_PRESET_COUNT
} GpuPreset;
extern const char *const gpu_preset_names[GPU_PRESET_COUNT];
extern const char *const gpu_preset_help[GPU_PRESET_COUNT]; /* one line each, for the menus */
int gpu_preset_from_name(const char *name); /* -1 if unknown */

typedef struct Gpu Gpu;

/* CRT settings (CRT presets only). */
typedef struct GpuLook {
    float scanlines;  /* 0..1: how dark the gaps between lines are */
    float mask;       /* 0..1: aperture-grille stripes */
    float bright;     /* brightness compensation, 1 = none */
    int curve;        /* 0 flat, 1 light, 2 strong screen curvature */
    int corners;      /* rounded picture corners */
} GpuLook;
void gpu_look_defaults(GpuLook *l);
int gpu_preset_is_crt(int preset);

/* Creates the device (D3D12 / DXBC) and, if win is not NULL, takes over the window's presentation.
 * Returns NULL (and logs why) if not possible. */
Gpu *gpu_open(SDL_Window *win);
void gpu_close(Gpu *g);
const char *gpu_driver(const Gpu *g);
/* Picture size of the following frames: width 256 (or 424 with the M9 widescreen mod), height 240 (or 224 with
 * the overscan crop). 0 on success. */
int gpu_set_frame_size(Gpu *g, int w, int h);
/* Logical NES scanline height (240, or 224 with overscan crop) so CRT scanline beams stay aligned
 * to NES rows even when 2x-4x HD packs increase the uploaded frame texture height. */
void gpu_set_logical_height(Gpu *g, int h);
void gpu_set_look(Gpu *g, const GpuLook *look);

/* One frame to the window: picture 0xFFRRGGBB (frame size, rows packed), drawn into dst (window pixels); idx (may
 * be NULL) is the same picture as palette index | emphasis << 8 for the composite preset; overlay (may be NULL) is
 * an RGBA surface drawn over dst with alpha. */
int gpu_present(Gpu *g, const uint32_t *pixels, const uint32_t *idx, GpuPreset preset, SDL_FRect dst,
                SDL_Surface *overlay);
/* The same chain into an offscreen w x h image (picture in dst, black around it), as 0xFFRRGGBB to out. */
int gpu_render_offscreen(Gpu *g, const uint32_t *pixels, const uint32_t *idx, GpuPreset preset, int w, int h,
                         SDL_FRect dst, uint32_t *out);

#endif
