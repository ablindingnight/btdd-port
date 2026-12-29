/* GPU shader path (see gpu.h). */
#include "gpu.h"
#include "gpu_shaders.h"
#include <string.h>

#define NES_W 256
#define NES_H 240
#define UP 2   /* upscale factor of the upscale pass */
#define COMP 4 /* composite pass: output texels per NES pixel */

const char *const gpu_preset_names[GPU_PRESET_COUNT] = {"nearest", "sharp", "bilinear", "crt", "smooth", "smooth-crt", "mmpx", "xbr", "crt-composite"};

const char *const gpu_preset_help[GPU_PRESET_COUNT] = {
    "square pixels, perfectly sharp (best at whole sizes)",
    "crisp, even pixels at any size (the default look)",
    "soft, smooth picture",
    "scanlines and an RGB mask, like an arcade monitor",
    "2x edge smoothing, then crisp scaling",
    "2x edge smoothing, then the CRT",
    "MMPX 2x: smoothed pixel art that keeps its lines",
    "xBR: rounded edges, computed at any size",
    "the NES composite TV signal (soft, colour bleed) + CRT",
};

int gpu_preset_from_name(const char *name)
{
    int i;
    for (i = 0; i < GPU_PRESET_COUNT; i++)
        if (!SDL_strcasecmp(name, gpu_preset_names[i]))
            return i;
    return -1;
}

enum { SH_COPY, SH_SHARP, SH_CRT, SH_UPSCALE, SH_MMPX, SH_XBR, SH_COMPOSITE, SH_COUNT };
static const char *const shader_names[SH_COUNT] = {"copy", "sharp", "crt", "upscale2x", "mmpx", "xbr", "composite"};

void gpu_look_defaults(GpuLook *l)
{
    l->scanlines = 0.85f;
    l->mask = 0.35f;
    l->bright = 1.35f;
    l->curve = 0;
    l->corners = 0;
}

int gpu_preset_is_crt(int preset)
{
    return preset == GPU_PRESET_CRT || preset == GPU_PRESET_SMOOTH_CRT || preset == GPU_PRESET_CRT_COMPOSITE;
}

#define MAX_PIPES 16
typedef struct Pipe {
    int shader;
    SDL_GPUTextureFormat format;
    int blend;
    SDL_GPUGraphicsPipeline *pipe;
} Pipe;

struct Gpu {
    SDL_GPUDevice *dev;
    SDL_Window *win;
    SDL_GPUShader *vert, *frag[SH_COUNT];
    Pipe pipes[MAX_PIPES];
    int pipe_count;
    SDL_GPUSampler *nearest, *linear;
    SDL_GPUTexture *frame;        /* frame_w x frame_h picture */
    int frame_w;                  /* 256, or wider with the M9 widescreen mod (x HD pack scale) */
    int frame_h;                  /* 240, or 224 with overscan crop (x HD pack scale) */
    int logical_h;                /* logical 1x NES scanlines (240 or 224) for CRT beam rows */
    SDL_GPUTexture *index;        /* the same picture as palette indices + emphasis (composite preset) */
    SDL_GPUTexture *comp;         /* composite pass target, COMP texels per pixel */
    SDL_GPUTexture *up;           /* upscale pass target (UP x the frame) */
    SDL_GPUTransferBuffer *index_upload;
    GpuLook look;
    SDL_GPUTexture *overlay;      /* text overlay */
    int overlay_w, overlay_h;
    SDL_GPUTransferBuffer *upload, *overlay_upload;
};

typedef struct Params {
    float src_size[4], out_size[4], params[4], params2[4];
} Params;

static void set_size(float *v, float w, float h)
{
    if (w < 1.0f)
        w = 1.0f;
    if (h < 1.0f)
        h = 1.0f;
    v[0] = w;
    v[1] = h;
    v[2] = 1.0f / w;
    v[3] = 1.0f / h;
}

static SDL_GPUShader *make_shader(SDL_GPUDevice *dev, const char *name, int fragment, int samplers, int uniforms)
{
    SDL_GPUShaderFormat fmts = SDL_GetGPUShaderFormats(dev);
    int use_dxbc = (fmts & SDL_GPU_SHADERFORMAT_DXBC) != 0;
    int use_spv = !use_dxbc && (fmts & SDL_GPU_SHADERFORMAT_SPIRV) != 0;
    int i;
    if (!use_dxbc && !use_spv) {
        SDL_SetError("GPU device supports neither DXBC nor SPIR-V shaders");
        return NULL;
    }
    for (i = 0; i < GPU_SHADER_BLOB_COUNT; i++) {
        const GpuShaderBlob *b = &gpu_shader_blobs[i];
        if (b->fragment == fragment && !strcmp(b->name, name)) {
            SDL_GPUShaderCreateInfo ci;
            SDL_zero(ci);
            ci.code = use_dxbc ? b->dxbc : b->spirv;
            ci.code_size = use_dxbc ? b->dxbc_size : b->spirv_size;
            ci.entrypoint = "main";
            ci.format = use_dxbc ? SDL_GPU_SHADERFORMAT_DXBC : SDL_GPU_SHADERFORMAT_SPIRV;
            ci.stage = fragment ? SDL_GPU_SHADERSTAGE_FRAGMENT : SDL_GPU_SHADERSTAGE_VERTEX;
            ci.num_samplers = (Uint32)samplers;
            ci.num_uniform_buffers = (Uint32)uniforms;
            return SDL_CreateGPUShader(dev, &ci);
        }
    }
    SDL_SetError("shader %s not built in", name);
    return NULL;
}

static SDL_GPUGraphicsPipeline *pipeline(Gpu *g, int shader, SDL_GPUTextureFormat format, int blend)
{
    SDL_GPUGraphicsPipelineCreateInfo ci;
    SDL_GPUColorTargetDescription ct;
    int i;
    for (i = 0; i < g->pipe_count; i++)
        if (g->pipes[i].shader == shader && g->pipes[i].format == format && g->pipes[i].blend == blend)
            return g->pipes[i].pipe;
    if (g->pipe_count == MAX_PIPES)
        return NULL;
    SDL_zero(ci);
    SDL_zero(ct);
    ct.format = format;
    if (blend) {
        ct.blend_state.enable_blend = true;
        ct.blend_state.src_color_blendfactor = SDL_GPU_BLENDFACTOR_SRC_ALPHA;
        ct.blend_state.dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA;
        ct.blend_state.color_blend_op = SDL_GPU_BLENDOP_ADD;
        ct.blend_state.src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        ct.blend_state.dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA;
        ct.blend_state.alpha_blend_op = SDL_GPU_BLENDOP_ADD;
    }
    ci.vertex_shader = g->vert;
    ci.fragment_shader = g->frag[shader];
    ci.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    ci.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
    ci.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE;
    ci.target_info.color_target_descriptions = &ct;
    ci.target_info.num_color_targets = 1;
    g->pipes[g->pipe_count].pipe = SDL_CreateGPUGraphicsPipeline(g->dev, &ci);
    if (!g->pipes[g->pipe_count].pipe)
        return NULL;
    g->pipes[g->pipe_count].shader = shader;
    g->pipes[g->pipe_count].format = format;
    g->pipes[g->pipe_count].blend = blend;
    return g->pipes[g->pipe_count++].pipe;
}

static SDL_GPUTexture *make_texture(SDL_GPUDevice *dev, int w, int h, SDL_GPUTextureFormat f, SDL_GPUTextureUsageFlags u)
{
    SDL_GPUTextureCreateInfo ci;
    SDL_zero(ci);
    ci.type = SDL_GPU_TEXTURETYPE_2D;
    ci.format = f;
    ci.usage = u;
    ci.width = (Uint32)w;
    ci.height = (Uint32)h;
    ci.layer_count_or_depth = 1;
    ci.num_levels = 1;
    return SDL_CreateGPUTexture(dev, &ci);
}

static SDL_GPUSampler *make_sampler(SDL_GPUDevice *dev, SDL_GPUFilter f)
{
    SDL_GPUSamplerCreateInfo ci;
    SDL_zero(ci);
    ci.min_filter = ci.mag_filter = f;
    ci.mipmap_mode = SDL_GPU_SAMPLERMIPMAPMODE_NEAREST;
    ci.address_mode_u = ci.address_mode_v = ci.address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    return SDL_CreateGPUSampler(dev, &ci);
}

static SDL_GPUTransferBuffer *make_transfer(SDL_GPUDevice *dev, Uint32 size, SDL_GPUTransferBufferUsage u)
{
    SDL_GPUTransferBufferCreateInfo ci;
    SDL_zero(ci);
    ci.usage = u;
    ci.size = size;
    return SDL_CreateGPUTransferBuffer(dev, &ci);
}

Gpu *gpu_open(SDL_Window *win)
{
    static const int samplers[SH_COUNT] = {1, 1, 1, 1, 1, 1, 1};
    Gpu *g = SDL_calloc(1, sizeof *g);
    int i;
    if (!g)
        return NULL;
    g->dev = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_DXBC | SDL_GPU_SHADERFORMAT_SPIRV, false, NULL);
    if (!g->dev) {
        SDL_Log("gpu: no device with DXBC or SPIR-V shaders (%s); using the SDL renderer", SDL_GetError());
        SDL_free(g);
        return NULL;
    }
    if (win) {
        if (!SDL_ClaimWindowForGPUDevice(g->dev, win)) {
            SDL_Log("gpu: cannot claim the window (%s)", SDL_GetError());
            gpu_close(g);
            return NULL;
        }
        g->win = win;
        {
            /* 60.0988 Hz emulation is paced by the audio/netplay clock; MAILBOX avoids 60.000 Hz VSync stalls */
            SDL_GPUPresentMode pm = SDL_GPU_PRESENTMODE_VSYNC;
            if (SDL_WindowSupportsGPUPresentMode(g->dev, win, SDL_GPU_PRESENTMODE_MAILBOX))
                pm = SDL_GPU_PRESENTMODE_MAILBOX;
            else if (SDL_WindowSupportsGPUPresentMode(g->dev, win, SDL_GPU_PRESENTMODE_IMMEDIATE))
                pm = SDL_GPU_PRESENTMODE_IMMEDIATE;
            SDL_SetGPUSwapchainParameters(g->dev, win, SDL_GPU_SWAPCHAINCOMPOSITION_SDR, pm);
        }
    }
    g->vert = make_shader(g->dev, "fullscreen", 0, 0, 0);
    for (i = 0; i < SH_COUNT; i++)
        g->frag[i] = make_shader(g->dev, shader_names[i], 1, samplers[i], 1);
    g->nearest = make_sampler(g->dev, SDL_GPU_FILTER_NEAREST);
    g->linear = make_sampler(g->dev, SDL_GPU_FILTER_LINEAR);
    gpu_look_defaults(&g->look);
    for (i = 0; i < SH_COUNT; i++)
        if (!g->frag[i])
            break;
    if (!g->vert || i < SH_COUNT || !g->nearest || !g->linear || gpu_set_frame_size(g, NES_W, NES_H) != 0) {
        SDL_Log("gpu: setup failed (%s); using the SDL renderer", SDL_GetError());
        gpu_close(g);
        return NULL;
    }
    SDL_Log("gpu: %s, shader chain ready", SDL_GetGPUDeviceDriver(g->dev));
    return g;
}

static void release_frame(Gpu *g)
{
    SDL_GPUTexture **t[4];
    int i;
    t[0] = &g->frame;
    t[1] = &g->index;
    t[2] = &g->comp;
    t[3] = &g->up;
    for (i = 0; i < 4; i++)
        if (*t[i]) {
            SDL_ReleaseGPUTexture(g->dev, *t[i]);
            *t[i] = NULL;
        }
    if (g->upload)
        SDL_ReleaseGPUTransferBuffer(g->dev, g->upload);
    if (g->index_upload)
        SDL_ReleaseGPUTransferBuffer(g->dev, g->index_upload);
    g->upload = g->index_upload = NULL;
    g->frame_w = g->frame_h = 0;
}

void gpu_close(Gpu *g)
{
    int i;
    if (!g)
        return;
    if (g->dev) {
        SDL_WaitForGPUIdle(g->dev);
        for (i = 0; i < g->pipe_count; i++)
            SDL_ReleaseGPUGraphicsPipeline(g->dev, g->pipes[i].pipe);
        for (i = 0; i < SH_COUNT; i++)
            if (g->frag[i])
                SDL_ReleaseGPUShader(g->dev, g->frag[i]);
        if (g->vert)
            SDL_ReleaseGPUShader(g->dev, g->vert);
        if (g->nearest)
            SDL_ReleaseGPUSampler(g->dev, g->nearest);
        if (g->linear)
            SDL_ReleaseGPUSampler(g->dev, g->linear);
        release_frame(g);
        if (g->overlay)
            SDL_ReleaseGPUTexture(g->dev, g->overlay);
        if (g->overlay_upload)
            SDL_ReleaseGPUTransferBuffer(g->dev, g->overlay_upload);
        if (g->win)
            SDL_ReleaseWindowFromGPUDevice(g->dev, g->win);
        SDL_DestroyGPUDevice(g->dev);
    }
    SDL_free(g);
}

int gpu_set_frame_size(Gpu *g, int w, int h)
{
    const SDL_GPUTextureFormat f = SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM;
    const SDL_GPUTextureUsageFlags target = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET;
    if (w == g->frame_w && h == g->frame_h)
        return 0;
    SDL_WaitForGPUIdle(g->dev);
    release_frame(g);
    g->frame = make_texture(g->dev, w, h, f, SDL_GPU_TEXTUREUSAGE_SAMPLER);
    g->index = make_texture(g->dev, w, h, f, SDL_GPU_TEXTUREUSAGE_SAMPLER);
    g->comp = make_texture(g->dev, w * COMP, h, f, target);
    g->up = make_texture(g->dev, w * UP, h * UP, f, target);
    g->upload = make_transfer(g->dev, (Uint32)(w * h * 4), SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD);
    g->index_upload = make_transfer(g->dev, (Uint32)(w * h * 4), SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD);
    if (!g->frame || !g->index || !g->comp || !g->up || !g->upload || !g->index_upload) {
        release_frame(g);
        return -1;
    }
    g->frame_w = w;
    g->frame_h = h;
    if (g->logical_h <= 0 || g->logical_h > h)
        g->logical_h = h;
    return 0;
}

void gpu_set_logical_height(Gpu *g, int h)
{
    if (g && h > 0)
        g->logical_h = h;
}

void gpu_set_look(Gpu *g, const GpuLook *look)
{
    g->look = *look;
}

const char *gpu_driver(const Gpu *g)
{
    return g && g->dev ? SDL_GetGPUDeviceDriver(g->dev) : "none";
}

/* copy pass: picture (and overlay) to the GPU */
static void upload(Gpu *g, SDL_GPUCommandBuffer *cmd, const uint32_t *pixels, const uint32_t *idx,
                   SDL_Surface *overlay)
{
    SDL_GPUCopyPass *cp;
    SDL_GPUTextureTransferInfo src;
    SDL_GPUTextureRegion dst;
    void *p = SDL_MapGPUTransferBuffer(g->dev, g->upload, true);
    if (!p)
        return;
    memcpy(p, pixels, (size_t)g->frame_w * (size_t)g->frame_h * 4);
    SDL_UnmapGPUTransferBuffer(g->dev, g->upload);
    if (idx && (p = SDL_MapGPUTransferBuffer(g->dev, g->index_upload, true)) != NULL) {
        memcpy(p, idx, (size_t)g->frame_w * (size_t)g->frame_h * 4);
        SDL_UnmapGPUTransferBuffer(g->dev, g->index_upload);
    } else
        idx = NULL;
    if (overlay && (!g->overlay || g->overlay_w != overlay->w || g->overlay_h != overlay->h)) {
        if (g->overlay)
            SDL_ReleaseGPUTexture(g->dev, g->overlay);
        if (g->overlay_upload)
            SDL_ReleaseGPUTransferBuffer(g->dev, g->overlay_upload);
        g->overlay = make_texture(g->dev, overlay->w, overlay->h, SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM,
                                  SDL_GPU_TEXTUREUSAGE_SAMPLER);
        g->overlay_upload = make_transfer(g->dev, (Uint32)(overlay->w * overlay->h * 4), SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD);
        if (g->overlay && g->overlay_upload) {
            g->overlay_w = overlay->w;
            g->overlay_h = overlay->h;
        } else {
            if (g->overlay)
                SDL_ReleaseGPUTexture(g->dev, g->overlay);
            if (g->overlay_upload)
                SDL_ReleaseGPUTransferBuffer(g->dev, g->overlay_upload);
            g->overlay = NULL;
            g->overlay_upload = NULL;
            g->overlay_w = g->overlay_h = 0;
        }
    }
    if (overlay && g->overlay && g->overlay_upload) {
        uint8_t *q = SDL_MapGPUTransferBuffer(g->dev, g->overlay_upload, true);
        int y;
        if (q) {
            for (y = 0; y < overlay->h; y++)
                memcpy(q + y * overlay->w * 4, (uint8_t *)overlay->pixels + y * overlay->pitch, (size_t)overlay->w * 4);
            SDL_UnmapGPUTransferBuffer(g->dev, g->overlay_upload);
        }
    }
    cp = SDL_BeginGPUCopyPass(cmd);
    SDL_zero(src);
    SDL_zero(dst);
    src.transfer_buffer = g->upload;
    src.pixels_per_row = (Uint32)g->frame_w;
    src.rows_per_layer = (Uint32)g->frame_h;
    dst.texture = g->frame;
    dst.w = (Uint32)g->frame_w;
    dst.h = (Uint32)g->frame_h;
    dst.d = 1;
    SDL_UploadToGPUTexture(cp, &src, &dst, true);
    if (idx) {
        src.transfer_buffer = g->index_upload;
        dst.texture = g->index;
        SDL_UploadToGPUTexture(cp, &src, &dst, true);
    }
    if (overlay && g->overlay && g->overlay_upload) {
        src.transfer_buffer = g->overlay_upload;
        src.pixels_per_row = (Uint32)overlay->w;
        src.rows_per_layer = (Uint32)overlay->h;
        dst.texture = g->overlay;
        dst.w = (Uint32)overlay->w;
        dst.h = (Uint32)overlay->h;
        SDL_UploadToGPUTexture(cp, &src, &dst, true);
    }
    SDL_EndGPUCopyPass(cp);
}

/* One full-viewport draw of `shader` reading `tex` (size tw x th) into the current pass. */
static void draw(Gpu *g, SDL_GPUCommandBuffer *cmd, SDL_GPURenderPass *rp, SDL_GPUTextureFormat fmt, int shader,
                 int blend, SDL_GPUTexture *tex, int tw, int th, SDL_GPUSampler *smp, SDL_FRect vp, const float *prm,
                 const float *prm2)
{
    SDL_GPUGraphicsPipeline *pipe = pipeline(g, shader, fmt, blend);
    SDL_GPUViewport v;
    SDL_GPUTextureSamplerBinding b;
    Params u;
    if (!pipe)
        return;
    SDL_zero(u);
    set_size(u.src_size, (float)tw, (float)th);
    set_size(u.out_size, vp.w, vp.h);
    memcpy(u.params, prm, sizeof u.params);
    if (prm2)
        memcpy(u.params2, prm2, sizeof u.params2);
    v.x = vp.x;
    v.y = vp.y;
    v.w = vp.w;
    v.h = vp.h;
    v.min_depth = 0;
    v.max_depth = 1;
    b.texture = tex;
    b.sampler = smp;
    SDL_BindGPUGraphicsPipeline(rp, pipe);
    SDL_SetGPUViewport(rp, &v);
    SDL_BindGPUFragmentSamplers(rp, 0, &b, 1);
    SDL_PushGPUFragmentUniformData(cmd, 0, &u, sizeof u);
    SDL_DrawGPUPrimitives(rp, 3, 1, 0, 0);
}

/* The chain into target (format fmt), picture in rect dst, optional overlay. */
static void chain(Gpu *g, SDL_GPUCommandBuffer *cmd, SDL_GPUTexture *target, SDL_GPUTextureFormat fmt, GpuPreset preset,
                  SDL_FRect dst, SDL_Surface *overlay, int have_idx)
{
    static const float one[4] = {1, 0, 0, 0};
    static const float curves[3] = {0, 0.045f, 0.10f};
    /* CRT: scanlines, mask, brightness, curvature; horizontal softness, beam rows, corner radius */
    float crt[4], crt_soft[4] = {0.35f, 0, 0, 0};
    SDL_GPUColorTargetInfo ct;
    SDL_GPURenderPass *rp;
    SDL_GPUTexture *src = g->frame;
    int sw = g->frame_w, sh = g->frame_h;

    crt[0] = g->look.scanlines;
    crt[1] = g->look.mask;
    crt[2] = g->look.bright;
    crt[3] = curves[SDL_clamp(g->look.curve, 0, 2)];
    crt_soft[2] = g->look.corners ? 0.045f : 0.0f;
    if (preset == GPU_PRESET_CRT_COMPOSITE && !have_idx)
        preset = GPU_PRESET_CRT; /* no index picture: the RGB CRT */
    if (preset == GPU_PRESET_CRT_COMPOSITE) { /* pass 1: composite decode from the index picture */
        static const float comp[4] = {24, 1.5f, 0, 0}; /* chroma window (samples), saturation, luma sharpness */
        SDL_FRect all = {0, 0, (float)(g->frame_w * COMP), (float)g->frame_h};
        SDL_zero(ct);
        ct.texture = g->comp;
        ct.load_op = SDL_GPU_LOADOP_DONT_CARE;
        ct.store_op = SDL_GPU_STOREOP_STORE;
        rp = SDL_BeginGPURenderPass(cmd, &ct, 1, NULL);
        draw(g, cmd, rp, SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM, SH_COMPOSITE, 0, g->index, g->frame_w, g->frame_h,
             g->nearest, all, comp, NULL);
        SDL_EndGPURenderPass(rp);
        src = g->comp;
        sw = g->frame_w * COMP;
        crt_soft[0] = 0; /* the signal is soft already */
    }
    if (preset == GPU_PRESET_SMOOTH || preset == GPU_PRESET_SMOOTH_CRT || preset == GPU_PRESET_MMPX) { /* pass 1 */
        SDL_FRect all = {0, 0, (float)(g->frame_w * UP), (float)(g->frame_h * UP)};
        SDL_zero(ct);
        ct.texture = g->up;
        ct.load_op = SDL_GPU_LOADOP_DONT_CARE;
        ct.store_op = SDL_GPU_STOREOP_STORE;
        rp = SDL_BeginGPURenderPass(cmd, &ct, 1, NULL);
        draw(g, cmd, rp, SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM, preset == GPU_PRESET_MMPX ? SH_MMPX : SH_UPSCALE, 0,
             g->frame, g->frame_w, g->frame_h, g->nearest, all, one, NULL);
        SDL_EndGPURenderPass(rp);
        src = g->up;
        sw = g->frame_w * UP;
        sh = g->frame_h * UP;
    }

    SDL_zero(ct);
    ct.texture = target;
    ct.load_op = SDL_GPU_LOADOP_CLEAR;
    ct.store_op = SDL_GPU_STOREOP_STORE;
    ct.clear_color.a = 1.0f;
    rp = SDL_BeginGPURenderPass(cmd, &ct, 1, NULL);
    switch (preset) {
    case GPU_PRESET_NEAREST:
        draw(g, cmd, rp, fmt, SH_COPY, 0, src, sw, sh, g->nearest, dst, one, NULL);
        break;
    case GPU_PRESET_BILINEAR:
        draw(g, cmd, rp, fmt, SH_COPY, 0, src, sw, sh, g->linear, dst, one, NULL);
        break;
    case GPU_PRESET_XBR: /* one pass at the output size */
        draw(g, cmd, rp, fmt, SH_XBR, 0, src, sw, sh, g->nearest, dst, one, NULL);
        break;
    case GPU_PRESET_CRT:
    case GPU_PRESET_CRT_COMPOSITE:
        /* Keep CRT scanline beams locked to logical 1x NES rows when 2x-4x HD packs are active. */
        if (g->logical_h > 0 && g->logical_h < sh)
            crt_soft[1] = (float)g->logical_h;
        draw(g, cmd, rp, fmt, SH_CRT, 0, src, sw, sh, g->linear, dst, crt, crt_soft);
        break;
    case GPU_PRESET_SMOOTH_CRT:
        /* the CRT works per NES line: it reads the upscaled picture but keeps its beams at the NES lines */
        crt_soft[1] = (float)((g->logical_h > 0 && g->logical_h < g->frame_h) ? g->logical_h : g->frame_h);
        draw(g, cmd, rp, fmt, SH_CRT, 0, src, sw, sh, g->linear, dst, crt, crt_soft);
        break;
    default: /* sharp, smooth, mmpx */
        draw(g, cmd, rp, fmt, SH_SHARP, 0, src, sw, sh, g->linear, dst, one, NULL);
        break;
    }
    if (overlay && g->overlay) {
        SDL_FRect ov = dst; /* the text covers the middle 256-pixel part of a wide picture (1x..4x HD pack safe) */
        if (g->frame_h > 0 && (float)g->frame_w / (float)g->frame_h > 1.45f)
            ov.w = dst.w * (float)NES_W / 424.0f;
        ov.x = dst.x + (dst.w - ov.w) / 2;
        draw(g, cmd, rp, fmt, SH_COPY, 1, g->overlay, g->overlay_w, g->overlay_h, g->nearest, ov, one, NULL);
    }
    SDL_EndGPURenderPass(rp);
}

int gpu_present(Gpu *g, const uint32_t *pixels, const uint32_t *idx, GpuPreset preset, SDL_FRect dst,
                SDL_Surface *overlay)
{
    SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(g->dev);
    SDL_GPUTexture *sc = NULL;
    Uint32 scw = 0, sch = 0;
    if (!cmd)
        return -1;
    if (!SDL_WaitAndAcquireGPUSwapchainTexture(cmd, g->win, &sc, &scw, &sch) || !sc || !scw || !sch) {
        SDL_SubmitGPUCommandBuffer(cmd); /* minimized or zero-sized swapchain: skip uploads and present */
        return 0;
    }
    /* Clamp viewport to live swapchain dimensions (guards Vulkan resize frames before SDL updates window size). */
    if (dst.x < 0.0f) {
        dst.w += dst.x;
        dst.x = 0.0f;
    }
    if (dst.y < 0.0f) {
        dst.h += dst.y;
        dst.y = 0.0f;
    }
    if (dst.x + dst.w > (float)scw)
        dst.w = (float)scw - dst.x;
    if (dst.y + dst.h > (float)sch)
        dst.h = (float)sch - dst.y;
    if (dst.w < 1.0f || dst.h < 1.0f) {
        SDL_SubmitGPUCommandBuffer(cmd);
        return 0;
    }
    if (preset != GPU_PRESET_CRT_COMPOSITE)
        idx = NULL;
    upload(g, cmd, pixels, idx, overlay);
    chain(g, cmd, sc, SDL_GetGPUSwapchainTextureFormat(g->dev, g->win), preset, dst, overlay, idx != NULL);
    return SDL_SubmitGPUCommandBuffer(cmd) ? 0 : -1;
}

int gpu_render_offscreen(Gpu *g, const uint32_t *pixels, const uint32_t *idx, GpuPreset preset, int w, int h,
                         SDL_FRect dst_rect, uint32_t *out)
{
    SDL_GPUTexture *t = make_texture(g->dev, w, h, SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM,
                                     SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER);
    SDL_GPUTransferBuffer *down = make_transfer(g->dev, (Uint32)(w * h * 4), SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD);
    SDL_GPUCommandBuffer *cmd;
    SDL_GPUCopyPass *cp;
    SDL_GPUTextureRegion src;
    SDL_GPUTextureTransferInfo dst;
    SDL_GPUFence *fence;
    int ok = 0;
    if (!t || !down || !(cmd = SDL_AcquireGPUCommandBuffer(g->dev)))
        goto done;
    if (preset != GPU_PRESET_CRT_COMPOSITE)
        idx = NULL;
    upload(g, cmd, pixels, idx, NULL);
    chain(g, cmd, t, SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM, preset, dst_rect, NULL, idx != NULL);
    cp = SDL_BeginGPUCopyPass(cmd);
    SDL_zero(src);
    SDL_zero(dst);
    src.texture = t;
    src.w = (Uint32)w;
    src.h = (Uint32)h;
    src.d = 1;
    dst.transfer_buffer = down;
    dst.pixels_per_row = (Uint32)w;
    dst.rows_per_layer = (Uint32)h;
    SDL_DownloadFromGPUTexture(cp, &src, &dst);
    SDL_EndGPUCopyPass(cp);
    fence = SDL_SubmitGPUCommandBufferAndAcquireFence(cmd);
    if (fence) {
        SDL_WaitForGPUFences(g->dev, true, &fence, 1);
        SDL_ReleaseGPUFence(g->dev, fence);
        {
            const uint32_t *p = SDL_MapGPUTransferBuffer(g->dev, down, false);
            if (p) {
                int i;
                for (i = 0; i < w * h; i++)
                    out[i] = 0xFF000000u | (p[i] & 0xFFFFFFu); /* BGRA in memory = 0xAARRGGBB */
                SDL_UnmapGPUTransferBuffer(g->dev, down);
                ok = 1;
            }
        }
    }
done:
    if (t)
        SDL_ReleaseGPUTexture(g->dev, t);
    if (down)
        SDL_ReleaseGPUTransferBuffer(g->dev, down);
    return ok ? 0 : -1;
}
