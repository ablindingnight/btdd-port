/* btdd_play: the game in a window, running on the reference interpreter (milestone M2).
 *
 *   btdd_play [ROM] [--movie X.fm2] [--frames N] [--ppu old|new] [--scale S] [--fullscreen] [--no-audio]
 *             [--dump-ram out.bin] [--selftest-gamepad] [--selftest-states]
 *
 * Keys (defaults, changeable in btdd.cfg or with F5): player 1 arrows, X = A, Z = B, Right Shift = Select,
 * Enter = Start; player 2 W/A/S/D, H = A, G = B, T = Select, Y = Start. Gamepads: the first two are
 * players 1 and 2 (east button = A, south button = B, Back = Select, Start, d-pad or left stick).
 * Hotkeys: Esc settings menu (gamepad: Guide, or Back+Start), P pause, F1 reset (Ctrl+F1 power cycle), F2 aspect (8:7 / stretch / square / 4:3), F3 filter
 * (nearest / sharp / bilinear), F4 scanlines, F5 redefine keys, F11 or Alt+Enter fullscreen, F12 screenshot.
 * Mods (M7, docs/M7_MODS.md): F8 no sprite flicker, F9 starting lives (mod_* keys in btdd.cfg, --mod ID[=N]); F10 widescreen
 * only for developers (M9 is shelved: BTDD_DEV_WIDESCREEN=1 or --mod widescreen).
 * States (M8): F6 save / F7 load the current slot, 0-9 or Shift+F6 / Shift+F7 pick the slot (10 slots, in
 * <settings folder>\states\<ROM SHA-1>); hold Backspace to rewind (rewind_seconds of history, sound muted),
 * hold Tab to fast-forward (ff_speed x; one frame's sound in ff_speed is played, so pacing stays on the sound
 * clock). Backspace, Tab and 0-9 yield to the player's key bindings if bound.
 * --dump-ram writes RAM after every newly emulated frame (tools/ramdiff.py format); --selftest-states
 * scripts save / rewind / load / fast-forward over a movie (see states_script).
 * --movie plays an fm2 instead of live input (--frames N quits after N frames, for automated checks);
 * --selftest-gamepad checks the gamepad path with a virtual pad.
 *
 * Timing: the emulator produces one frame (60.0988 Hz) whenever the audio queue holds less than ~3 frames
 * of sound, so sound never starves and the picture follows the sound card's clock. Without an audio
 * device it falls back to a timer. */
#include "config.h"
#ifdef BTDD_HAVE_M15
#include "game/m15.h"
#endif
#include "nes/apu.h"
#include "nes/nes.h"
#include "nes/state.h"
#include "mods/mods.h"
#include "net/netplay.h"
#include "platform/console.h"
#include "platform/menu.h"
#include "platform/audio_dsp.h"
#include "platform/pace.h"
#include "platform/udp.h"
#include "platform/jukebox.h"
#include "platform/discovery.h"
#include "platform/nethost.h"
#include "net/joincode.h"
#include "platform/png.h"
#include "platform/hdpack.h"
#include "platform/rewind.h"
#include "platform/screen.h"
#include "platform/lagspr.h"
#include "platform/wide.h"
#include "launcher/unzip.h"
#include "rom/rom.h"
#include "rom/sha256.h"
#include "runtime/fm2.h"
#include "video.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define AUDIO_RATE 48000
#define FRAME_HZ (APU_CPU_HZ / 29780.5)
#define QUEUE_TARGET_FRAMES 4
#define TITLE "Battletoads & Double Dragon"

static Rom rom;
static Nes nes;
static Screen screen;
static uint32_t pixels[WIDE_W * PPU_H]; /* 256 wide, or WIDE_W with the widescreen mod */
static uint32_t pixel_idx[WIDE_W * PPU_H]; /* the same picture as palette index | emphasis << 8 (composite) */
static int pixels_w = PPU_W;
static HdPack hdpack;
static uint32_t *hd_pixels = NULL;
static size_t hd_pixels_cap = 0;
static uint32_t *prev_pixels = NULL;
static uint32_t *blend_pixels = NULL;
static size_t smooth_pixels_cap = 0;
static int cur_fb_w = 0, cur_fb_h = 0, cur_fb_valid = 0;
static int prev_fb_w = 0, prev_fb_h = 0;
static const uint32_t *display_pixels = pixels;
static float samples[AUDIO_RATE / 10];
static AudioDsp audio_dsp;
static Pace pace;
static WideState wide_state;
static SDL_AudioStream *net_audio; /* module-wide host audio stream pointer (local, online & jukebox) */

static void audio_reset_stream(SDL_AudioStream *st, int clear_queue)
{
    if (!st)
        return;
    if (clear_queue)
        SDL_ClearAudioStream(st);
    SDL_SetAudioStreamFrequencyRatio(st, 1.0f);
    audio_dsp_note_discontinuity(&audio_dsp, 1);
}

static void audio_submit_block(SDL_AudioStream *st, float *buf, size_t count, int max_queued_bytes,
                               int rate_target_bytes, int check_empty)
{
    int queued;
    AudioDsp tmp;
    if (!st || !buf || !count)
        return;
    queued = SDL_GetAudioStreamQueued(st);
    if (check_empty && queued == 0 && audio_dsp.stats.samples_processed > 0)
        audio_dsp_note_discontinuity(&audio_dsp, 0);
    if (max_queued_bytes > 0 && queued > max_queued_bytes) {
        audio_dsp_note_skipped(&audio_dsp, count, 1);
        if (rate_target_bytes > 0)
            SDL_SetAudioStreamFrequencyRatio(st, audio_dsp_rate_ratio(queued, rate_target_bytes));
        return;
    }
    /* Process on a scratch copy and commit only if SDL accepts the block so failed enqueues
     * never inflate processed/fade counters or split a continuous skip gap (Codex R2 P3). */
    tmp = audio_dsp;
    audio_dsp_process(&tmp, buf, count);
    if (rate_target_bytes > 0)
        SDL_SetAudioStreamFrequencyRatio(st, audio_dsp_rate_ratio(queued, rate_target_bytes));
    if (SDL_PutAudioStreamData(st, buf, (int)(count * sizeof(float))))
        audio_dsp = tmp;
    else
        audio_dsp_note_skipped(&audio_dsp, count, 1);
}

static double query_display_hz(SDL_Window *win)
{
    SDL_DisplayID disp = win ? SDL_GetDisplayForWindow(win) : 0;
    const SDL_DisplayMode *dm = disp ? SDL_GetCurrentDisplayMode(disp) : NULL;
    if (dm && dm->refresh_rate >= 24.0f && dm->refresh_rate <= 480.0f)
        return (double)dm->refresh_rate;
    return 60.0;
}

static int interactive_high_refresh(int states_test, const Fm2 *movie, SDL_Joystick *vjoy, int netpad_test,
                                    int netsave_test)
{
    return pace_is_high_refresh(&pace) && !states_test && !(movie && movie->frames) && !vjoy && !netpad_test &&
           !netsave_test;
}

static int smooth_motion_active(const Video *v, int hi_hz)
{
    if (!hi_hz || !pace.smooth_motion)
        return 0;
    /* Native 1x composite decodes v->idx directly; when HD pack clears v->idx = NULL, gpu.c falls back
     * to RGB CRT, so RGB temporal blending works cleanly on HD composite fallback too. */
    if (v->gpu && v->preset == GPU_PRESET_CRT_COMPOSITE && v->idx != NULL)
        return 0;
    return 1;
}

static void smooth_reset_history(void)
{
    prev_fb_w = 0;
    prev_fb_h = 0;
    cur_fb_valid = 0;
}

static void smooth_capture_prev(int smooth_en)
{
    size_t need;
    if (!smooth_en || !cur_fb_valid || !display_pixels || cur_fb_w <= 0 || cur_fb_h <= 0)
        return;
    need = (size_t)cur_fb_w * (size_t)cur_fb_h;
    if (need > smooth_pixels_cap) {
        uint32_t *np = realloc(prev_pixels, need * sizeof(uint32_t));
        uint32_t *nb = realloc(blend_pixels, need * sizeof(uint32_t));
        if (np)
            prev_pixels = np;
        if (nb)
            blend_pixels = nb;
        if (np && nb)
            smooth_pixels_cap = need;
        else
            return;
    }
    if (!prev_pixels || !blend_pixels || smooth_pixels_cap < need)
        return;
    memcpy(prev_pixels, display_pixels, need * sizeof(uint32_t));
    prev_fb_w = cur_fb_w;
    prev_fb_h = cur_fb_h;
}

static const uint32_t *present_pixels_for_now(const Video *v, int smooth_en, Uint64 now_ns)
{
    (void)v;
    if (!smooth_en || !cur_fb_valid || !prev_pixels || !blend_pixels || prev_fb_w != cur_fb_w ||
        prev_fb_h != cur_fb_h || cur_fb_w <= 0 || cur_fb_h <= 0)
        return display_pixels;
    pace_blend_argb(prev_pixels, display_pixels, blend_pixels, cur_fb_w, cur_fb_h, pace_subframe_alpha(&pace, now_ns));
    pace.smooth_frames++;
    return blend_pixels;
}
static int net_on;
static int (*chained_mods_hook)(void *, Cpu *);
static const uint8_t *chained_mods_map;
#ifdef BTDD_HAVE_M15
static int use_m15 = 1; /* Cycle-exact reviewed M15 native C dispatch (pass --no-m15 for pure interpreter) */
static int (*chained_m15_hook)(void *, Cpu *);
static const uint8_t *chained_m15_map;
static uint8_t chained_pc_map[65536];

static int on_chained_pc(void *ctx, Cpu *cpu)
{
    if (chained_mods_hook && chained_mods_map && chained_mods_map[cpu->pc]) {
        if (chained_mods_hook(ctx, cpu))
            return 1;
        return 0;
    }
    if (chained_m15_hook && chained_m15_map && chained_m15_map[cpu->pc])
        return chained_m15_hook(ctx, cpu);
    return 0;
}
#endif

static void attach_engine_hooks(void)
{
#ifdef BTDD_HAVE_MODS
    {
        /* Keep experimental wideplay strictly tied to active offline widescreen:
         * if widescreen is off (or online), disable wideplay so its MOD_REPLACE hooks are fully detached. */
        int iw = mods_find("widescreen"), iwp = mods_find("wideplay");
        if (iwp >= 0 && mods_enabled(iwp) && (net_on || iw < 0 || !mods_enabled(iw)))
            mods_enable(iwp, 0);
    }
#endif
    mods_attach(&nes);
    chained_mods_hook = nes.cpu.pc_hook;
    chained_mods_map = nes.cpu.pc_hook_map;
#ifdef BTDD_HAVE_M15
    chained_m15_hook = NULL;
    chained_m15_map = NULL;
    m15_set_mod_watch(chained_mods_map);
    if (use_m15) {
        m15_attach(&nes);
        chained_m15_hook = nes.cpu.pc_hook;
        chained_m15_map = nes.cpu.pc_hook_map;
    }
    if (chained_mods_hook && chained_m15_hook) {
        /* Logic mods may dynamically mark return PCs in chained_mods_map (MOD_AFTER), so cover all PCs while active */
        memset(chained_pc_map, 1, sizeof chained_pc_map);
        nes.cpu.pc_hook_map = chained_pc_map;
        nes.cpu.pc_hook = on_chained_pc;
    } else if (chained_m15_hook && chained_m15_map) {
        nes.cpu.pc_hook_map = chained_m15_map;
        nes.cpu.pc_hook = chained_m15_hook;
    } else {
        nes.cpu.pc_hook_map = chained_mods_map;
        nes.cpu.pc_hook = chained_mods_hook;
    }
#endif
}

static uint32_t *sdl_load_hdpack_png(const char *path, int *w, int *h, void *user)
{
    SDL_Surface *raw, *conv;
    uint32_t *out;
    size_t row_bytes;
    int y;
    (void)user;
    raw = SDL_LoadPNG(path);
    if (!raw)
        return NULL;
    conv = SDL_ConvertSurface(raw, SDL_PIXELFORMAT_ARGB8888);
    SDL_DestroySurface(raw);
    if (!conv)
        return NULL;
    *w = conv->w;
    *h = conv->h;
    row_bytes = (size_t)conv->w * sizeof(uint32_t);
    out = malloc((size_t)conv->h * row_bytes);
    if (out) {
        for (y = 0; y < conv->h; y++)
            memcpy(out + (size_t)y * (size_t)conv->w, (const uint8_t *)conv->pixels + (size_t)y * (size_t)conv->pitch,
                   row_bytes);
    }
    SDL_DestroySurface(conv);
    return out;
}

static int config_dir_of(const Config *cfg, char *out, size_t len)
{
    const char *slash = NULL, *p;
    size_t n;
    if (!cfg || !cfg->path[0])
        return 0;
    for (p = cfg->path; *p; p++)
        if (*p == '/' || *p == '\\')
            slash = p;
    if (!slash)
        return 0;
    n = (size_t)(slash - cfg->path);
    if (n == 0 || n + 1 >= len)
        return 0;
    memcpy(out, cfg->path, n);
    out[n] = 0;
    return 1;
}

static int data_dir_isolated(void)
{
    const char *rl = SDL_getenv("RECOMPLAUNCHER_DATA");
    const char *bd = SDL_getenv("BTDD_CONFIG_DIR");
    return config_get_dir() != NULL || (rl && rl[0]) || (bd && bd[0]);
}

static void load_hdpack(const Config *cfg)
{
    char dir[1024], cdir[960], err[256];
    const char *pack_name = cfg ? cfg->hd_pack : NULL;
    const char *base;
    char *pref;
    hdpack_free(&hdpack);
    err[0] = 0;
    if (!pack_name || !pack_name[0])
        return;
    if (config_dir_of(cfg, cdir, sizeof cdir)) {
        snprintf(dir, sizeof dir, "%s/hdpacks/%s", cdir, pack_name);
        if (hdpack_load(&hdpack, dir, sdl_load_hdpack_png, NULL, err, sizeof err) == 0) {
            SDL_Log("hdpack: loaded \"%s\" (%dx, %d tiles)", hdpack.name, hdpack.scale, hdpack.count);
            return;
        }
    }
    base = SDL_GetBasePath();
    if (base) {
        snprintf(dir, sizeof dir, "%shdpacks/%s", base, pack_name);
        if (hdpack_load(&hdpack, dir, sdl_load_hdpack_png, NULL, err, sizeof err) == 0) {
            SDL_Log("hdpack: loaded \"%s\" (%dx, %d tiles)", hdpack.name, hdpack.scale, hdpack.count);
            return;
        }
    }
    if (!data_dir_isolated()) {
        pref = SDL_GetPrefPath(NULL, "btdd");
        if (pref) {
            snprintf(dir, sizeof dir, "%shdpacks/%s", pref, pack_name);
            SDL_free(pref);
            if (hdpack_load(&hdpack, dir, sdl_load_hdpack_png, NULL, err, sizeof err) == 0) {
                SDL_Log("hdpack: loaded \"%s\" (%dx, %d tiles)", hdpack.name, hdpack.scale, hdpack.count);
                return;
            }
        }
    }
    SDL_Log("hdpack: could not load \"%s\" (%s)", pack_name, err[0] ? err : "not found");
}

static RomResult load_rom_or_zip(const char *path, Rom *out_rom, char sha1_hex[41])
{
    FILE *f;
    uint8_t sig[4];
    long size;
    uint8_t *zbuf, *nes_buf = NULL;
    size_t nes_len = 0;
    char zname[256];
    int zr;
    RomResult rr;

    if (!path || !path[0])
        return ROM_ERR_OPEN;
    f = fopen(path, "rb");
    if (!f)
        return ROM_ERR_OPEN;
    if (fread(sig, 1, 4, f) != 4 || sig[0] != 'P' || sig[1] != 'K' || sig[2] != 3 || sig[3] != 4) {
        fclose(f);
        return rom_load(path, out_rom, sha1_hex);
    }
    if (fseek(f, 0, SEEK_END) != 0 || (size = ftell(f)) <= 0 || (size_t)size > UNZIP_MAX_ARCHIVE_BYTES ||
        fseek(f, 0, SEEK_SET) != 0) {
        fclose(f);
        return ROM_ERR_SIZE;
    }
    zbuf = (uint8_t *)malloc((size_t)size);
    if (!zbuf || fread(zbuf, 1, (size_t)size, f) != (size_t)size) {
        free(zbuf);
        fclose(f);
        return ROM_ERR_OPEN;
    }
    fclose(f);
    if (unzip_count_nes(zbuf, (size_t)size) != 1) {
        free(zbuf);
        return ROM_ERR_HEADER;
    }
    zr = unzip_first_nes(zbuf, (size_t)size, &nes_buf, &nes_len, zname, sizeof zname);
    free(zbuf);
    if (zr != 0 || !nes_buf) {
        free(nes_buf);
        return ROM_ERR_HEADER;
    }
    rr = rom_load_mem(nes_buf, nes_len, out_rom, sha1_hex);
    free(nes_buf);
    return rr;
}

/* ---- APU: owned by Nes (nes_enable_apu); the frame loop collects its samples ---- */

static int current_audio_tone = APU_TONE_AUTHENTIC;

static void attach_apu(void)
{
    nes_enable_apu(&nes, AUDIO_RATE);
    apu_set_tone(&nes.apu, current_audio_tone);
    apu_set_buffer(&nes.apu, samples, sizeof samples / sizeof samples[0]);
}

/* ---- automatic session log (btdd.log next to btdd.cfg) ---- */
static FILE *session_log;
static SDL_LogOutputFunction default_log_fn;
static void *default_log_ud;
static Uint64 log_start_ns;

static void SDLCALL session_log_output(void *userdata, int category, SDL_LogPriority priority, const char *message)
{
    double secs = log_start_ns ? (double)(SDL_GetTicksNS() - log_start_ns) / 1e9 : 0.0;
    const char *msg = message ? message : "";
    (void)userdata;
#ifdef _WIN32
    /* On Windows, SDL3's default log output drops redirected stderr whenever the parent is a GUI
     * process without a console (such as PondToPavement.exe). Write once directly to stderr instead
     * of calling default_log_fn so both console runs and launcher logs/run-*.log capture every line
     * without duplicating it. */
    (void)category;
    if (stderr) {
        const char *pfx = priority >= SDL_LOG_PRIORITY_ERROR ? "ERROR: "
                          : priority == SDL_LOG_PRIORITY_WARN ? "WARN: "
                                                              : "INFO: ";
        fprintf(stderr, "%s%s\n", pfx, msg);
        fflush(stderr);
    }
#else
    if (default_log_fn)
        default_log_fn(default_log_ud, category, priority, message);
#endif
    if (session_log) {
        fprintf(session_log, "[+%08.3fs] %s\n", secs, msg);
        fflush(session_log);
    }
}

static void session_log_open(const Config *cfg)
{
    char path[1200];
    const char *slash = NULL, *p;
    if (!cfg || !cfg->path[0])
        return;
    for (p = cfg->path; *p; p++)
        if (*p == '/' || *p == '\\')
            slash = p;
    if (slash) {
        size_t dlen = (size_t)(slash - cfg->path);
        if (dlen + 12 >= sizeof path)
            return;
        memcpy(path, cfg->path, dlen);
        snprintf(path + dlen, sizeof path - dlen, "/btdd.log");
    } else {
        snprintf(path, sizeof path, "btdd.log");
    }
    session_log = fopen(path, "w");
    if (!session_log)
        return;
    log_start_ns = SDL_GetTicksNS();
    SDL_GetLogOutputFunction(&default_log_fn, &default_log_ud);
    SDL_SetLogOutputFunction(session_log_output, NULL);
    SDL_Log("session log: %s", path);
}

static void session_log_close(void)
{
    if (!session_log)
        return;
    SDL_SetLogOutputFunction(default_log_fn, default_log_ud);
    fclose(session_log);
    session_log = NULL;
}

static void power_on(PpuModel model)
{
    nes_init(&nes, &rom);
    nes_power(&nes, model);
    screen_attach(&screen, &nes.ppu);
    lagspr_attach(&nes, &screen);
    attach_apu();
    attach_engine_hooks();
    wide_reset(&wide_state);
    smooth_reset_history();
    audio_reset_stream(net_audio, 1);
}

static void say(const char *text);

/* F8 / F9: toggle a mod, apply it at once, keep it in btdd.cfg */
/* The finished frame as RGB in `pixels`: the game's 256x240 picture, or the 424x240 one with the widescreen mod
 * (M9, src/platform/wide.c) when the video path supports it. */
static void window_size(Video *v, const Config *cfg);

static void make_picture(Video *v, const Config *cfg)
{
    static uint8_t widx[PPU_H][WIDE_W];
    int f = mods_display_flags();
    int old_w = v->pic_w ? v->pic_w : PPU_W;
    if ((f & MODS_DISPLAY_WIDESCREEN) && video_set_width(v, WIDE_W) == 0) {
        wide_state.clamp_edges = 1;
        wide_state.sprites = 1; /* native widescreen always renders margin sprites + shadows */
        wide_state.hud = (f & MODS_DISPLAY_WIDE_HUD) != 0;
        wide_render(&wide_state, &nes, &screen, widx);
        wide_to_rgb(&screen, widx, pixels, WIDE_W, (f & MODS_DISPLAY_WIDE_FADE) != 0);
        pixels_w = WIDE_W;
    } else {
        video_set_width(v, PPU_W);
        screen_to_rgb(&screen, pixels, PPU_W);
        pixels_w = PPU_W;
    }
    if (cfg && (v->pic_w ? v->pic_w : PPU_W) != old_w)
        window_size(v, cfg);
    if (hdpack.loaded) {
        int sc = hdpack.scale;
        int out_w = pixels_w * sc, out_h = PPU_H * sc;
        size_t need = (size_t)out_w * (size_t)out_h;
        if (need > hd_pixels_cap) {
            uint32_t *nb = realloc(hd_pixels, need * sizeof(uint32_t));
            if (nb) {
                hd_pixels = nb;
                hd_pixels_cap = need;
            }
        }
        if (hd_pixels && hd_pixels_cap >= need && video_set_scale(v, sc) == 0) {
            int x_off = (pixels_w == WIDE_W) ? wide_state.win_x : 0;
            const uint8_t *oam_ovr = ((f & MODS_DISPLAY_LAG_SPRITES) && screen.lag_use) ? screen.lag_oam : NULL;
            const HdPackBgMask bg_mask = {screen.bg_idx, screen.spr_mask, screen.emph};
            hdpack_render_frame(&hdpack, &nes.ppu, &bg_mask, oam_ovr, pixels, pixels_w, pixels_w, x_off, hd_pixels, out_w);
            display_pixels = hd_pixels;
            if (cur_fb_w != out_w || cur_fb_h != out_h)
                prev_fb_w = prev_fb_h = 0;
            cur_fb_w = out_w;
            cur_fb_h = out_h;
            cur_fb_valid = 1;
            v->idx = NULL;
            return;
        }
    }
    video_set_scale(v, 1);
    display_pixels = pixels;
    if (cur_fb_w != pixels_w || cur_fb_h != PPU_H)
        prev_fb_w = prev_fb_h = 0;
    cur_fb_w = pixels_w;
    cur_fb_h = PPU_H;
    cur_fb_valid = 1;
    if (v->gpu) { /* for the composite preset: its decode starts from palette indices (cheap, so always) */
        int x, y;
        for (y = 0; y < PPU_H; y++)
            for (x = 0; x < pixels_w; x++)
                pixel_idx[y * pixels_w + x] = (uint32_t)(pixels_w == WIDE_W ? widx[y][x] : screen.idx[y][x]) |
                                              (uint32_t)(screen.emph[y] & 7) << 8;
        v->idx = pixel_idx;
    } else
        v->idx = NULL;
}

/* Display settings from cfg to the video path (geometry and CRT settings; display only). */
static void apply_look(Video *v, const Config *cfg)
{
    GpuLook look;
    video_set_geometry(v, cfg->aspect, cfg->crop, cfg->even_lines);
    config_look(cfg, &look);
    video_set_look(v, &look);
}

static void window_size(Video *v, const Config *cfg)
{
    int w, h;
    SDL_DisplayID disp;
    SDL_Rect ub;
    if (cfg->fullscreen)
        return;
    geometry_window(cfg->aspect, cfg->scale, v->pic_w ? v->pic_w : PPU_W, PPU_H - (cfg->crop ? 2 * GEOMETRY_CROP : 0),
                    &w, &h);
    disp = SDL_GetDisplayForWindow(v->win);
    if (disp && SDL_GetDisplayUsableBounds(disp, &ub) && ub.w > 0 && ub.h > 0) {
        int max_w = ub.w - 16;
        int max_h = ub.h - 40;
        if (w > max_w && max_w > 0) {
            h = h * max_w / w;
            w = max_w;
        }
        if (h > max_h && max_h > 0) {
            w = w * max_h / h;
            h = max_h;
        }
    }
    SDL_SetWindowSize(v->win, w, h);
}

static void toggle_mod(const char *id, Config *cfg, int have_cfg)
{
    int i = mods_find(id);
    char text[160], list[120];
    if (i < 0)
        return;
    mods_set_ui(&nes, i, !mods_enabled(i));
    if (!strcmp(mods_def(i)->id, "widescreen") && mods_enabled(i))
        wide_reset(&wide_state);
    attach_engine_hooks();
    screen_set_no_sprite_limit(mods_display_flags() & MODS_DISPLAY_NO_SPRITE_LIMIT);
    screen_set_lag_sprite_fix(mods_display_flags() & MODS_DISPLAY_LAG_SPRITES);
    smooth_reset_history();
    if (mods_def(i)->value_min != mods_def(i)->value_max)
        snprintf(text, sizeof text, "%s (%d): %s", mods_def(i)->name, mods_value(i), mods_enabled(i) ? "on" : "off");
    else
        snprintf(text, sizeof text, "%s: %s", mods_def(i)->name, mods_enabled(i) ? "on" : "off");
    say(text);
    SDL_Log("mods: %s", mods_describe(list, sizeof list));
    if (have_cfg)
        config_save(cfg);
}

/* Reset button, as FCEUX does it: CPU takes the reset vector, PPU registers clear and it skips two
 * frames, the APU restarts; RAM, CHR-RAM, palette, OAM and the mapper bank are kept. */
static void soft_reset(void)
{
    Ppu *p = &nes.ppu;
    cpu_reset(&nes.cpu);
    p->read_buf = p->ctrl = p->mask = p->status = p->oam_addr = p->oam_low = p->latch = 0;
    p->v = p->t = 0;
    p->toggle = 0;
    p->dead_frames = 2;
    p->odd = 0;
    p->idle_synch = 1;
    memset(&p->sc, 0, sizeof p->sc);
    p->sl = 241;
    p->dot = 0;
    p->end_dot = 341;
    attach_apu();
    mods_forget_pending();
    wide_reset(&wide_state);
    smooth_reset_history();
    audio_reset_stream(net_audio, 1);
    screen.lag_valid = screen.lag_chr_valid = screen.lag_use = 0;
}

/* ---- save states (F6/F7, 10 slots) and rewind (Backspace) ----
 * Slot files: <settings folder>\states\<ROM SHA-1>\slotN.state (nes/state.h format). Rewind keeps one
 * blob per emulated frame (machine state + displayed picture + frame number) as compressed deltas. */

static Rewind rw;
static uint8_t *rw_blob;
static int rw_on;
static char states_dir[1100];

static size_t blob_size(void)
{
    return nes_state_size() + sizeof(Screen) + 8;
}

static void blob_capture(uint8_t *b, long frame)
{
    int64_t f = frame;
    nes_state_capture(&nes, b);
    memcpy(b + nes_state_size(), &screen, sizeof screen);
    memcpy(b + nes_state_size() + sizeof screen, &f, 8);
}

static long blob_restore(const uint8_t *b)
{
    int64_t f;
    nes_state_restore(&nes, b);
    mods_forget_pending(); /* the routine frames of pending after-hooks are gone */
    wide_reset(&wide_state);
    memcpy(&screen, b + nes_state_size(), sizeof screen);
    memcpy(&f, b + nes_state_size() + sizeof screen, 8);
    return (long)f;
}

static void rewind_setup(const Config *cfg)
{
    rw_on = 0;
    if (cfg->rewind_seconds <= 0)
        return;
    rw_blob = malloc(blob_size());
    /* gameplay averages ~17 KB per frame; allow 1.5 MB per second of history */
    if (rw_blob && rewind_init(&rw, blob_size(), cfg->rewind_seconds * 60 + 1,
                               (size_t)cfg->rewind_seconds * 1536 * 1024) == 0)
        rw_on = 1;
    else
        SDL_Log("rewind disabled: out of memory");
}

static void rewind_record(long frame)
{
    if (!rw_on)
        return;
    blob_capture(rw_blob, frame);
    rewind_push(&rw, rw_blob);
}

static char *last_separator(char *path)
{
    char *a = strrchr(path, '/'), *b = strrchr(path, '\\');
    return !a || (b && b > a) ? b : a;
}

/* <folder of btdd.cfg>\states\<sha1> */
static void states_setup(const Config *cfg, const char *sha1)
{
    char *slash;
    snprintf(states_dir, sizeof states_dir, "%s", cfg->path);
    slash = last_separator(states_dir);
    if (!slash) {
        states_dir[0] = 0;
        return;
    }
    snprintf(slash + 1, sizeof states_dir - (size_t)(slash + 1 - states_dir), "states/%.40s", sha1);
}

static void slot_path(int slot, char *out, size_t len)
{
    snprintf(out, len, "%s/slot%d.state", states_dir, slot);
}

static void slot_save(int slot, long frame, const char *sha1, char *msg, size_t len)
{
    char path[1200];
    int r;
    if (!states_dir[0] || !SDL_CreateDirectory(states_dir)) {
        snprintf(msg, len, "cannot create the states folder");
        return;
    }
    slot_path(slot, path, sizeof path);
    r = nes_state_save(&nes, (uint64_t)frame, sha1, path);
    if (r == NES_STATE_OK)
        snprintf(msg, len, "saved slot %d", slot);
    else
        snprintf(msg, len, "slot %d not saved: %s", slot, nes_state_error(r));
    SDL_Log("%s (%s)", msg, path);
}

static int slot_load(int slot, long *frame, const char *sha1, char *msg, size_t len)
{
    char path[1200];
    uint64_t f = 0;
    int r;
    slot_path(slot, path, sizeof path);
    r = states_dir[0] ? nes_state_load(&nes, &f, sha1, path) : NES_STATE_IO;
    if (r == NES_STATE_OK) {
        *frame = (long)f;
        mods_forget_pending();
        wide_reset(&wide_state);
        screen.lag_valid = screen.lag_chr_valid = screen.lag_use = 0;
        snprintf(msg, len, "loaded slot %d", slot);
    } else if (r == NES_STATE_IO) {
        snprintf(msg, len, "slot %d is empty", slot);
    } else {
        snprintf(msg, len, "slot %d: %s", slot, nes_state_error(r));
    }
    return r == NES_STATE_OK;
}

static void slot_describe(int slot, char *msg, size_t len)
{
    char path[1200];
    SDL_PathInfo info;
    slot_path(slot, path, sizeof path);
    if (states_dir[0] && SDL_GetPathInfo(path, &info))
        snprintf(msg, len, "slot %d (used)", slot);
    else
        snprintf(msg, len, "slot %d (empty)", slot);
}

/* ---- input ---- */

static const uint8_t pad_bits[BTN_COUNT] = {PAD_A, PAD_B, PAD_SELECT, PAD_START, PAD_UP, PAD_DOWN, PAD_LEFT, PAD_RIGHT};

static uint8_t read_pad_ex(const Config *cfg, int port, SDL_Gamepad *gp, int suppress_start, int inject_start)
{
    const bool *keys = SDL_GetKeyboardState(NULL);
    uint8_t v = 0;
    int b;
    for (b = 0; b < BTN_COUNT; b++)
        if (keys[cfg->keys[port][b]])
            v |= pad_bits[b];
    if (gp) {
        Sint16 lx = SDL_GetGamepadAxis(gp, SDL_GAMEPAD_AXIS_LEFTX);
        Sint16 ly = SDL_GetGamepadAxis(gp, SDL_GAMEPAD_AXIS_LEFTY);
        if (cfg->pad_layout == 1) { /* Xbox / Steam Deck ergonomics: South = A (Jump), West = B (Attack) */
            if (SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_SOUTH))
                v |= PAD_A;
            if (SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_WEST))
                v |= PAD_B;
        } else { /* NES / Nintendo layout: East = A, South = B */
            if (SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_EAST))
                v |= PAD_A;
            if (SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_SOUTH))
                v |= PAD_B;
        }
        if (SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_BACK))
            v |= PAD_SELECT;
        if (!suppress_start && SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_START))
            v |= PAD_START;
        if (SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_DPAD_UP) || ly < -16000)
            v |= PAD_UP;
        if (SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_DPAD_DOWN) || ly > 16000)
            v |= PAD_DOWN;
        if (SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_DPAD_LEFT) || lx < -16000)
            v |= PAD_LEFT;
        if (SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_DPAD_RIGHT) || lx > 16000)
            v |= PAD_RIGHT;
    }
    if (inject_start)
        v |= PAD_START;
    /* a real d-pad cannot press opposite directions; some games misbehave if it happens */
    if ((v & (PAD_UP | PAD_DOWN)) == (PAD_UP | PAD_DOWN))
        v &= (uint8_t)~(PAD_UP | PAD_DOWN);
    if ((v & (PAD_LEFT | PAD_RIGHT)) == (PAD_LEFT | PAD_RIGHT))
        v &= (uint8_t)~(PAD_LEFT | PAD_RIGHT);
    return v;
}

/* hotkeys that could collide with a player's binding (Backspace, Tab, 0-9) yield to the binding */
static int key_is_bound(const Config *cfg, SDL_Scancode sc)
{
    int p, b;
    for (p = 0; p < 2; p++)
        for (b = 0; b < BTN_COUNT; b++)
            if (cfg->keys[p][b] == sc)
                return 1;
    return 0;
}

#define MAX_EXTRA_PADS 6
static SDL_Gamepad *extra_pads[MAX_EXTRA_PADS]; /* pads after the first two (online they feed the local player too) */
static int pads_online;                         /* for the log line: online, every pad feeds the local player */

/* Opens every connected gamepad: offline the first is player 1 and the second player 2; online all of them feed
 * the local player (a PC can show one controller as two devices, e.g. DS4Windows / Steam Input, and only one of
 * them sends input). Logs each pad and the player it feeds (Logs > Save report). */
static void open_gamepads(SDL_Gamepad *gp[2])
{
    int n = 0, i, slot = 0;
    SDL_JoystickID *ids = SDL_GetGamepads(&n);
    for (i = 0; i < 2; i++) {
        if (gp[i]) {
            SDL_CloseGamepad(gp[i]);
            gp[i] = NULL;
        }
    }
    for (i = 0; i < MAX_EXTRA_PADS; i++) {
        if (extra_pads[i])
            SDL_CloseGamepad(extra_pads[i]);
        extra_pads[i] = NULL;
    }
    for (i = 0; ids && i < n && slot < 2 + MAX_EXTRA_PADS; i++) {
        SDL_Gamepad *g = SDL_OpenGamepad(ids[i]);
        if (!g) {
            SDL_Log("gamepad %d (%s): cannot open: %s", i + 1, SDL_GetGamepadNameForID(ids[i]), SDL_GetError());
            continue;
        }
        if (slot < 2)
            gp[slot] = g;
        else
            extra_pads[slot - 2] = g;
        SDL_Log("gamepad %d: %s (id %u) -> %s", slot + 1, SDL_GetGamepadName(g), (unsigned)ids[i],
                pads_online ? "you (online: every pad plays for you)" : slot == 0 ? "player 1" : slot == 1 ? "player 2"
                                                                                                    : "not used offline");
        slot++;
    }
    if (!slot)
        SDL_Log("gamepads: none found");
    SDL_free(ids);
}

#define MAX_TOTAL_PADS (2 + MAX_EXTRA_PADS)

typedef struct PadArb {
    int start_down;
    Uint64 start_down_ns;
    int start_hold_consumed;
    int start_tap_emit;
    Uint64 l1_down_ns;
    Uint64 r1_down_ns;
    int lr_chord_consumed;
} PadArb;

static PadArb pad_arb[MAX_TOTAL_PADS];

static SDL_Gamepad *pad_slot(SDL_Gamepad *gp[2], int idx)
{
    if (idx < 0 || idx >= MAX_TOTAL_PADS)
        return NULL;
    return idx < 2 ? gp[idx] : extra_pads[idx - 2];
}

static void pad_arb_reset_for_menu(SDL_Gamepad *gp[2])
{
    int i;
    for (i = 0; i < MAX_TOTAL_PADS; i++) {
        SDL_Gamepad *g = pad_slot(gp, i);
        int s = g ? SDL_GetGamepadButton(g, SDL_GAMEPAD_BUTTON_START) : 0;
        int l1 = g ? SDL_GetGamepadButton(g, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER) : 0;
        int r1 = g ? SDL_GetGamepadButton(g, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER) : 0;
        pad_arb[i].start_down = s;
        pad_arb[i].start_down_ns = 0;
        pad_arb[i].start_hold_consumed = s ? 1 : 0; /* require a fresh Start edge after menu/disconnect */
        pad_arb[i].start_tap_emit = 0;
        pad_arb[i].l1_down_ns = 0;
        pad_arb[i].r1_down_ns = 0;
        pad_arb[i].lr_chord_consumed = (l1 || r1) ? 1 : 0;
    }
}

/* Only continuous input is sampled here. Online Start taps belong to the session. */
static uint8_t read_local_online(const Config *cfg, SDL_Gamepad *gp[2], int suppress_start)
{
    uint8_t v = 0;
    for (int i = 0; i < MAX_TOTAL_PADS; i++) {
        SDL_Gamepad *g = pad_slot(gp, i);
        if (i == 0 || g)
            v |= read_pad_ex(cfg, 0, g, suppress_start, 0);
    }
    if ((v & (PAD_UP | PAD_DOWN)) == (PAD_UP | PAD_DOWN))
        v &= (uint8_t)~(PAD_UP | PAD_DOWN);
    if ((v & (PAD_LEFT | PAD_RIGHT)) == (PAD_LEFT | PAD_RIGHT))
        v &= (uint8_t)~(PAD_LEFT | PAD_RIGHT);
    return v;
}

/* ---- on-screen messages and key rebinding ---- */

static char message[160];
static Uint64 message_until;

static void say(const char *text)
{
    int repeat = !strcmp(message, text) && SDL_GetTicksNS() < message_until;
    SDL_strlcpy(message, text, sizeof message);
    message_until = SDL_GetTicksNS() + 2500000000ull;
    if (!repeat) /* status lines repeated every frame (rewind, fast forward) are logged once */
        SDL_Log("%s", text);
}

typedef struct Rebind {
    int active, step; /* step 0..2*BTN_COUNT-1: player = step / BTN_COUNT, button = step % BTN_COUNT */
    SDL_Scancode backup[2][BTN_COUNT];
} Rebind;

static const char *const button_labels[BTN_COUNT] = {"A", "B", "SELECT", "START", "UP", "DOWN", "LEFT", "RIGHT"};

/* Returns 1 if the key was consumed by the rebinding flow. */
static int rebind_key(Rebind *rb, Config *cfg, SDL_Scancode sc)
{
    char text[160];
    if (!rb->active)
        return 0;
    if (sc == SDL_SCANCODE_ESCAPE) {
        memcpy(cfg->keys, rb->backup, sizeof rb->backup);
        rb->active = 0;
        say("key setup cancelled");
        return 1;
    }
    if (sc != SDL_SCANCODE_BACKSPACE) /* Backspace keeps the current key */
        cfg->keys[rb->step / BTN_COUNT][rb->step % BTN_COUNT] = sc;
    if (++rb->step == 2 * BTN_COUNT) {
        rb->active = 0;
        if (config_save(cfg) == 0)
            snprintf(text, sizeof text, "keys saved to btdd.cfg");
        else
            snprintf(text, sizeof text, "keys set, but btdd.cfg could not be written");
        say(text);
    }
    return 1;
}

static int net_p1_title_hint;

static int overlay(const Rebind *rb, const Config *cfg, int paused, const char *lines[4])
{
    static char l0[96], l1[96];
    int n = 0;
    if (rb->active) {
        int p = rb->step / BTN_COUNT, b = rb->step % BTN_COUNT;
        snprintf(l0, sizeof l0, "PLAYER %d: PRESS KEY FOR %s", p + 1, button_labels[b]);
        snprintf(l1, sizeof l1, "NOW: %s  BKSP=KEEP ESC=CANCEL", SDL_GetScancodeName(cfg->keys[p][b]));
        lines[n++] = l0;
        lines[n++] = l1;
    } else if (paused) {
        lines[n++] = "PAUSED (P)";
    } else if (net_p1_title_hint) {
        /* Top-edge 1-line reminder for online Player 1 so the NES title mode cursor stays 100% unobstructed. */
        lines[n++] = "ONLINE P1: PICK 2-PLAYER A OR B";
    }
    if (message_until > SDL_GetTicksNS()) { /* wrap at spaces: one sticker holds 31 characters */
        static char wrap[3][32];
        const char *t = message;
        int k;
        for (k = 0; k < 3 && *t && n < 4; k++) {
            size_t len = strlen(t), cut = len;
            if (len > 31) {
                cut = 31;
                while (cut > 10 && t[cut] != ' ')
                    cut--;
                if (t[cut] != ' ')
                    cut = 31;
            }
            memcpy(wrap[k], t, cut);
            wrap[k][cut] = 0;
            lines[n++] = wrap[k];
            t += cut;
            while (*t == ' ')
                t++;
        }
    }
    return n;
}

/* ---- palette ---- */

static void load_palette(const char *path)
{
    static uint8_t buf[512 * 3 + 1];
    size_t n;
    char text[160];
    FILE *f;
    if (!path[0])
        return;
    f = fopen(path, "rb");
    n = f ? fread(buf, 1, sizeof buf, f) : 0;
    if (f)
        fclose(f);
    if (n == 64 * 3 || n == 512 * 3)
        snprintf(text, sizeof text, "palette: %.100s (%d colors)", path, (int)(n / 3));
    else
        snprintf(text, sizeof text, "palette %.100s not used (needs 192 or 1536 bytes)", path);
    if ((n == 64 * 3 || n == 512 * 3) && screen_set_palette(buf, (int)(n / 3)) == 0)
        SDL_Log("%s", text);
    else
        say(text);
}

static void save_screenshot(const Config *cfg)
{
    char path[1100], *slash, text[160];
    static int n;
    snprintf(path, sizeof path, "%s", cfg->path);
    slash = last_separator(path);
    if (!slash)
        return;
    snprintf(slash + 1, sizeof path - (size_t)(slash + 1 - path), "shot_%llu_%d.png",
             (unsigned long long)nes.ppu.frame, n++);
    if (png_write_rgb(path, pixels, pixels_w, PPU_H, pixels_w) == 0) {
        snprintf(text, sizeof text, "screenshot saved (settings folder)");
        SDL_Log("screenshot: %s", path);
        say(text);
    }
}

/* --selftest-gamepad: a virtual SDL gamepad presses buttons; the game's own input byte ($30, player 1
 * buttons held, bit order A=$80 B=$40 Select=$20 Start=$10 Up=$08 Down=$04 Left=$02 Right=$01) must show
 * them. Exercises SDL gamepad detection, the mapping and the controller port. */
typedef struct SelfTest {
    long start; /* frame the step starts */
    SDL_GamepadButton button;
    uint8_t expect;
} SelfTest;
static const SelfTest selftest[] = {
    {300, SDL_GAMEPAD_BUTTON_START, 0x10},
    {330, SDL_GAMEPAD_BUTTON_EAST, 0x80},
    {360, SDL_GAMEPAD_BUTTON_SOUTH, 0x40},
    {390, SDL_GAMEPAD_BUTTON_DPAD_DOWN, 0x04},
    {420, SDL_GAMEPAD_BUTTON_DPAD_RIGHT, 0x01},
};
#define SELFTEST_STEPS (int)(sizeof selftest / sizeof selftest[0])

/* --selftest-netpad (online, with --host-loopback / --join on both sides): the same buttons, pressed for the local
 * player's input frames NETPAD_START + 30 * k ... + 8; each must give these NES bits locally and arrive at the other
 * side. The virtual pad is attached when the real pads are opened (the deferred init), like a pad plugged in. */
#define NETPAD_START 120
static const uint8_t netpad_bits[SELFTEST_STEPS] = {PAD_START, PAD_A, PAD_B, PAD_DOWN, PAD_RIGHT};

/* Verify the entire committed press/release sequence on both peers. Delay and
 * retransmission change arrival time, never the input index. */
static void netpad_check(const NetSession *s, int player, int buffered, int results[SELFTEST_STEPS])
{
    for (int k = 0; k < SELFTEST_STEPS; ++k) {
        uint32_t first = NETPAD_START + 30u * (unsigned)k;
        uint32_t end = first + (k == 0 ? 27u : 12u);
        int ok = 1;
        if (results[k] || s->have[player] < end || s->have[player] - first >= NET_INPUT_RING)
            continue;
        /* The other player can have a different hold preference. Its local test
         * knows that preference, and we require a complete valid pattern here. */
        if (k == 0 && player != s->local)
            buffered = !(s->in[player][first % NET_INPUT_RING] & PAD_START);
        for (uint32_t f = first - 1; f < end; ++f) {
            int pressed = f >= first && f < first + 8;
            if (k == 0 && buffered)
                pressed = f == first + 8 || f == first + 16 || f == first + 18;
            uint8_t want = pressed ? netpad_bits[k] : 0;
            uint8_t got = s->in[player][f % NET_INPUT_RING];
            if (got != want) {
                SDL_Log("netpad P%d input %u: got $%02X, expected $%02X", player + 1, f, got, want);
                ok = 0;
                break;
            }
        }
        if (!k && ok)
            SDL_Log("netpad P%d Start confirmed: %s", player + 1,
                    buffered ? "release at 128, rapid taps at 136 and 138" : "raw at 120-127");
        results[k] = ok ? 1 : -1;
    }
}

static SDL_Joystick *make_virtual_pad(void)
{
    SDL_VirtualJoystickDesc d;
    SDL_JoystickID id;
    SDL_INIT_INTERFACE(&d);
    d.type = SDL_JOYSTICK_TYPE_GAMEPAD;
    d.naxes = SDL_GAMEPAD_AXIS_COUNT;
    d.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
    d.name = "btdd self-test pad";
    d.button_mask = (1u << SDL_GAMEPAD_BUTTON_COUNT) - 1; /* standard gamepad layout */
    d.axis_mask = (1u << SDL_GAMEPAD_AXIS_COUNT) - 1;
    id = SDL_AttachVirtualJoystick(&d);
    return id ? SDL_OpenJoystick(id) : NULL;
}

/* --selftest-states (with --movie, unpaced): the same functions as the hotkeys, scripted. Save slot 9 at
 * frame 3000, play to 3600, rewind 300 frames (RAM must equal frame 3300's), play to 3500, load slot 9 (RAM
 * must equal frame 3000's), then the rest of the movie in fast-forward steps; --dump-ram then lets
 * tools/ramdiff.py check the whole run against FCEUX. Slots go to states-selftest\, not the user's slots.
 * Returns the next phase (4 = done). */
static int states_script(int phase, long *frame, const char *sha1, uint8_t *ram_a, uint8_t *ram_r, int *failed,
                         const Config *cfg)
{
    char msg[200];
    long k;
    (void)cfg;
    if (phase == 0 && *frame == 3000) {
        slot_save(9, *frame, sha1, msg, sizeof msg);
        printf("%s: %s\n", strstr(msg, "not") ? "FAIL" : "ok  ", msg);
        *failed |= strstr(msg, "not") != NULL;
        memcpy(ram_a, nes.ram, 0x800);
        return 1;
    }
    if (phase == 1 && *frame == 3300)
        memcpy(ram_r, nes.ram, 0x800);
    if (phase == 1 && *frame == 3600) {
        for (k = 0; k < 300 && rw_on && rewind_pop(&rw, rw_blob); k++)
            *frame = blob_restore(rw_blob);
        k = *frame == 3300 && !memcmp(nes.ram, ram_r, 0x800);
        printf("%s: rewind 300 frames from 3600 -> frame %ld, RAM %s\n", k ? "ok  " : "FAIL", *frame,
               k ? "equals frame 3300's" : "differs");
        *failed |= !k;
        return 2;
    }
    if (phase == 2 && *frame == 3500) {
        k = slot_load(9, frame, sha1, msg, sizeof msg) && *frame == 3000 && !memcmp(nes.ram, ram_a, 0x800);
        printf("%s: %s -> frame %ld, RAM %s\n", k ? "ok  " : "FAIL", msg, *frame,
               k ? "equals frame 3000's" : "differs");
        *failed |= !k;
        return 4;
    }
    return phase;
}

/* ---- M13 online 2-player (src/net/netplay.c over src/platform/udp.c; docs/M13_NETPLAY.md) ---- */

static NetSession net;

/* Use SDL transitions for buffered online Start. Both edges may have arrived between
 * polls. A consumed hold or menu-close edge must never create a tap on release. */
static int online_start_edge(SDL_Gamepad *gp[2], const SDL_GamepadButtonEvent *ev, int hold_ms)
{
    SDL_Gamepad *pad = SDL_GetGamepadFromID(ev->which);
    Uint64 when = ev->timestamp ? ev->timestamp : SDL_GetTicksNS();
    if (!pad)
        return 0;
    for (int i = 0; i < MAX_TOTAL_PADS; ++i) {
        PadArb *a = &pad_arb[i];
        if (pad_slot(gp, i) != pad)
            continue;
        if (ev->down) {
            if (!a->start_down) {
                a->start_down = 1;
                a->start_down_ns = when;
                a->start_hold_consumed = 0;
            }
        } else {
            int tap = a->start_down && !a->start_hold_consumed;
            Uint64 start = a->start_down_ns;
            a->start_down = a->start_hold_consumed = 0;
            a->start_down_ns = 0;
            if (tap) {
                if (when >= start && when - start >= (Uint64)hold_ms * 1000000ULL)
                    return 1; /* crossed the threshold during a long display frame */
                net_queue_start(&net);
            }
        }
        break;
    }
    return 0;
}

static Udp *net_udp;
#define NET_NO_REWIND "Rewind is off during online play"
static char net_code_path[1200]; /* <settings>/netplay/joincode.txt while hosting (see net_code_file) */
static FILE *net_dump; /* --dump-ram while online: RAM after every confirmed frame */
static long net_dumped;
static char net_last_msg[160];
static int net_logged_desync = -1;
static char net_sha1[41];

/* Save states online (src/net/netplay.c, docs/M13_NETPLAY.md): the host uses its own slot files (an offline save
 * loads online too), the guest keeps online copies in states\<sha1>\online\ so its offline slots stay its own. */
static void net_slot_path(int slot, char *out, size_t len)
{
    if (net.local == 0)
        slot_path(slot, out, len);
    else
        snprintf(out, len, "%s/online/slot%d.state", states_dir, slot);
}

static int net_slot_get(void *ctx, int slot, uint8_t *blob)
{
    char path[1200];
    (void)ctx;
    if (!states_dir[0])
        return -1;
    net_slot_path(slot, path, sizeof path);
    return nes_state_read_blob(blob, NULL, net_sha1, path) == NES_STATE_OK ? 0 : -1;
}

static int net_slot_put(void *ctx, int slot, const uint8_t *blob, uint32_t frame)
{
    char path[1200];
    int r;
    (void)ctx;
    if (!states_dir[0] || !SDL_CreateDirectory(states_dir))
        return -1;
    if (net.local == 1) {
        snprintf(path, sizeof path, "%s/online", states_dir);
        if (!SDL_CreateDirectory(path))
            return -1;
    }
    net_slot_path(slot, path, sizeof path);
    r = nes_state_save_blob(blob, frame, net_sha1, path);
    SDL_Log("netplay: slot %d at frame %u %s (%s)", slot, frame, r == NES_STATE_OK ? "saved" : "NOT saved", path);
    return r == NES_STATE_OK ? 0 : -1;
}

static void net_slot_loaded(void *ctx, int slot, uint32_t frame)
{
    (void)ctx;
    mods_forget_pending(); /* the routine frames of pending after-hooks are gone */
    wide_reset(&wide_state);
    smooth_reset_history();
    screen.lag_valid = screen.lag_chr_valid = screen.lag_use = 0;
    audio_reset_stream(net_audio, 1);
    SDL_Log("netplay: loaded slot %d at frame %u", slot, frame);
}

static void net_attach_slots(void)
{
    NetSlots sl = {0};
    sl.get = net_slot_get;
    sl.put = net_slot_put;
    sl.loaded = net_slot_loaded;
    net_set_slots(&net, sl);
}

/* F6 / F7 (or the menu) while online: both games save / load the same state at the same frame */
static void net_state_key(int load, int slot)
{
    if (load && net_loading(&net))
        net_cancel_load(&net);
    else if (net.state != NET_RUNNING)
        snprintf(net.message, sizeof net.message, "Save states work once the online game is running");
    else if (load)
        net_request_load(&net, slot);
    else
        net_request_save(&net, slot);
    say(net.message);
}

/* one frame for the netplay session; re-simulated frames (rollback) make no sound */
static void net_frame(void *ctx, Nes *n, uint8_t p1, uint8_t p2, int resim)
{
    size_t k;
    (void)ctx;
    nes_set_pads(n, p1, p2);
    nes_run_frame(n);
    apu_render(&n->apu, n->cpu.cycles);
    k = apu_take(&n->apu);
    if (!resim && net_audio && k) {
        int target_bytes = (int)(QUEUE_TARGET_FRAMES * AUDIO_RATE / FRAME_HZ) * (int)sizeof(float);
        int max_gentle = (int)(6 * AUDIO_RATE / FRAME_HZ) * (int)sizeof(float);
        audio_submit_block(net_audio, samples, k, max_gentle, target_bytes, 1);
    }
    apu_set_buffer(&n->apu, samples, sizeof samples / sizeof samples[0]);
}

static void net_confirmed(void *ctx, uint32_t f, const uint8_t *ram)
{
    (void)ctx;
    if (net_dump && (long)f + 1 > net_dumped) {
        uint8_t h[4] = {(uint8_t)(f + 1), (uint8_t)((f + 1) >> 8), (uint8_t)((f + 1) >> 16), (uint8_t)((f + 1) >> 24)};
        fwrite(h, 1, 4, net_dump);
        fwrite(ram, 1, 0x800, net_dump);
        net_dumped = (long)f + 1;
    }
}

/* What both sides must share: protocol, core layout, PPU model, CPU path, ALL logic mods and cheats (hashed
 * without truncation via sorted SHA-256), and full 40-char ROM SHA-1 (hashed via SHA-256). Display settings
 * (widescreen, shaders, no flicker) may differ. */
static void net_summary(const Config *cfg, const char *sha1_hex, char *out, size_t len)
{
    char mods_tok[24] = "none";
    char rom_tok[20] = "";
    {
        Sha256 rs;
        uint8_t rd[32];
        char rh[65];
        sha256_init(&rs);
        sha256_update(&rs, sha1_hex, strlen(sha1_hex));
        sha256_final(&rs, rd);
        sha256_hex(rd, rh);
        snprintf(rom_tok, sizeof rom_tok, "%.16s", rh);
    }
#ifdef BTDD_HAVE_MODS
    {
        int idxs[64], nmod = 0, i, j;
        for (i = 0; i < mods_count() && nmod < 64; i++)
            if (mods_enabled(i) && mods_def(i)->kind == MOD_LOGIC)
                idxs[nmod++] = i;
        /* Canonical sort by mod id so order never affects the compatibility record */
        for (i = 0; i < nmod; i++) {
            for (j = i + 1; j < nmod; j++) {
                if (strcmp(mods_def(idxs[i])->id, mods_def(idxs[j])->id) > 0) {
                    int t = idxs[i];
                    idxs[i] = idxs[j];
                    idxs[j] = t;
                }
            }
        }
        if (nmod > 0) {
            Sha256 ms;
            uint8_t md[32];
            char mh[65], rec[96];
            sha256_init(&ms);
            for (i = 0; i < nmod; i++) {
                int rlen = snprintf(rec, sizeof rec, "%s=%d\n", mods_def(idxs[i])->id, mods_value(idxs[i]));
                if (rlen > 0)
                    sha256_update(&ms, rec, (size_t)rlen);
            }
            sha256_final(&ms, md);
            sha256_hex(md, mh);
            snprintf(mods_tok, sizeof mods_tok, "h%.16s", mh);
        }
    }
#endif
    {
        char cpu_tag[24];
#ifdef BTDD_HAVE_M15
        if (use_m15)
            snprintf(cpu_tag, sizeof cpu_tag, "m15-exact4");
        else
#endif
            snprintf(cpu_tag, sizeof cpu_tag, "interp");
        snprintf(out, len, "p%d core %08lx ppu %s cpu %s mods %s rom %s", NET_PROTOCOL,
                 (unsigned long)nes_state_fingerprint(), cfg->ppu_new ? "new" : "old", cpu_tag, mods_tok, rom_tok);
    }
}

static const Discovery *discovery;
static Udp *check_socket;

static void cancel_discovery(void)
{
    discovery_cancel();
    discovery = NULL;
    if (check_socket) {
        udp_close(check_socket);
        check_socket = NULL;
    }
}

static void net_stop(void)
{
    cancel_discovery();
    if (!net_on)
        return;
    SDL_Log("netplay: session end at frame %u: %llu rollbacks (%llu frames re-run), %llu stalls, ping %d ms, %u checks ok, "
            "%u resyncs", net.frame, (unsigned long long)net.stats.rollbacks, (unsigned long long)net.stats.resim_frames,
            (unsigned long long)net.stats.stalls, net.stats.ping_ms, net.stats.checks_ok, net.stats.resyncs);
    net_leave(&net); /* the other player gets "player N left" at once instead of a timeout */
    if (net_code_path[0]) {
        remove(net_code_path);
        net_code_path[0] = 0;
    }
    net_free(&net);
    pads_online = 0;
    udp_close(net_udp);
    net_udp = NULL;
    net_on = 0;
    net_p1_title_hint = 0;
    video_set_card(NULL, NULL, NULL);
    audio_reset_stream(net_audio, 1);
    smooth_reset_history();
    attach_engine_hooks();
}

/* Connection helpers that run every frame until connected: STUN (our public endpoint -> our join code), punching
 * towards the other side's endpoints, and plain-language help when nothing answers. */
static char net_code[JOINCODE_LEN];   /* our join code, once known */
static JoinEndpoints endpoints;
static char direct_address[128];
static int code_copied;
static int pending_power; /* direct join must not reset offline progress on a failed lookup */
static int net_mode;                  /* 0 direct join, 1 host, 2 loopback host (tests), 3 join by code */
static Uint64 net_started_ns;
static int net_help_shown;
static int net_port_used;
static uint32_t net_gone_ms; /* host: when the session ended (src/platform/nethost.h) */
static Uint64 net_card_until; /* "Show my join code": card on screen until then */

/* The join code card: on its own while the host waits for player 2, or for 15 s after "Show my join code"; never
 * while playing otherwise (the status line is enough then). */
static void net_card_update(void)
{
    /* the host waiting; the joiner after 20 s without an answer (then the host pastes the joiner's code) */
    int waiting = net_on && net.state == NET_HANDSHAKE && (net.local == 0 || net_help_shown);
    /* player 2 on the title (game_mode $16: $00 intro logos, $80 title and attract demo; the host's Start makes
     * it $FE/$FF, then 1 or 2): display only, the same RAM on both sides. Player 1 gets a top-edge reminder in
     * overlay() instead so the title screen mode cursor is never covered. */
    net_p1_title_hint = (net_on && net.local == 0 && net.state == NET_RUNNING &&
                         (nes.ram[0x16] == 0x00 || nes.ram[0x16] == 0x80));
    if (net_on && net.local == 1 && net.state == NET_RUNNING && (nes.ram[0x16] == 0x00 || nes.ram[0x16] == 0x80)) {
        video_set_card_lines("ONLINE: YOU ARE PLAYER 2", "WAITING FOR", "THE HOST", "to press Start");
        return;
    }
    if (net_on && net_code[0] && (waiting || SDL_GetTicksNS() < net_card_until))
        video_set_card(net.local == 0 ? "PLAYER 2 JOIN CODE" : "MY CODE: SEND IT TO PLAYER 1", net_code,
                       !endpoints.public_ip ? "LAN | 0=zero (no O)"
                                            : code_copied ? "copied | 0=zero (no O)"
                                                          : "0=zero (no O), - optional");
    else
        video_set_card(NULL, NULL, NULL);
}
static int net_loopback;

/* <settings folder>/netplay/joincode.txt: the host's code for the launcher's Online page (deleted on Leave/quit) */
static void net_code_file(const Config *cfg, const char *code)
{
    char *slash;
    char tmp[1210];
    FILE *f;
    int ok;
    snprintf(net_code_path, sizeof net_code_path, "%s", cfg->path);
    slash = last_separator(net_code_path);
    if (!slash) {
        net_code_path[0] = 0;
        return;
    }
    snprintf(slash + 1, sizeof net_code_path - (size_t)(slash + 1 - net_code_path), "netplay");
    SDL_CreateDirectory(net_code_path);
    snprintf(net_code_path + strlen(net_code_path), sizeof net_code_path - strlen(net_code_path), "/joincode.txt");
    snprintf(tmp, sizeof tmp, "%s.tmp", net_code_path);
    f = fopen(tmp, "w");
    if (!f)
        goto failed;
    ok = fprintf(f, "%s\n", code) > 0 && !ferror(f);
    if (fclose(f) == 0 && ok && SDL_RenamePath(tmp, net_code_path))
        return;
    remove(tmp);
failed:
    remove(net_code_path);
    SDL_Log("netplay: could not publish launcher code. Use the in-game card.");
}

static void net_make_code(const Config *cfg)
{
    JoinEndpoints e = endpoints;
    Uint64 elapsed = SDL_GetTicksNS() - net_started_ns;
    char code[JOINCODE_LEN];
    e.public_ip = 0;
    e.public_port = 0;
    if (!udp_stun_result(net_udp, &e.public_ip, &e.public_port)) {
        if (discovery && discovery->public_ip[0] && (net_code[0] || elapsed >= 3000000000ull)) {
            unsigned a, b, c, d;
            if (sscanf(discovery->public_ip, "%u.%u.%u.%u", &a, &b, &c, &d) == 4) {
                e.public_ip = a << 24 | b << 16 | c << 8 | d;
                e.public_port = (uint16_t)net_port_used;
            }
        } else if (elapsed < 4000000000ull && !net_code[0])
            return;
    }
    if (net_code[0] && e.public_ip == endpoints.public_ip && e.public_port == endpoints.public_port)
        return;
    endpoints = e;
    if (!e.local_ip && !e.public_ip) {
        net_code[0] = 0;
        if (net_code_path[0]) {
            remove(net_code_path);
            net_code_path[0] = 0;
        }
        return;
    }
    joincode_encode(&e, code);
    /* Never replace unrelated clipboard contents on a late discovery result. */
    code_copied = !net_code[0] && net.state == NET_HANDSHAKE && SDL_SetClipboardText(code);
    snprintf(net_code, sizeof net_code, "%s", code);
    if (net.local == 0)
        net_code_file(cfg, net_code);
    SDL_Log("netplay: join code ready (%s)", e.public_ip ? "public endpoint" : "LAN only");
}

/* Host: wait for player 2 again with the same socket and join code (the session ended, or never started). The game
 * restarts from power-on, like a new session. */
static void net_rearm(const Config *cfg)
{
    char summary[NET_SUMMARY];
    int delay = net.delay;
    snprintf(summary, sizeof summary, "%s", net.summary);
    SDL_Log("netplay: session over (%s); waiting for player 2 again, same join code", net.message);
    net_free(&net);
    power_on(cfg->ppu_new ? PPU_MODEL_NEW : PPU_MODEL_OLD);
    if (net_init(&net, &nes, 0, delay, summary, udp_transport(net_udp), net_frame, net_confirmed, NULL) != 0) {
        net_stop();
        return;
    }
    net_attach_slots();
    nethost_rearmed(net_udp, &net_gone_ms);
    net_help_shown = 0;
    net_started_ns = SDL_GetTicksNS();
    net_last_msg[0] = 0;
}

static void net_conn_tick(const Config *cfg)
{
    if (!net_on || !net_udp)
        return;
    if (nethost_tick(&net, net_udp, (uint32_t)(SDL_GetTicksNS() / 1000000u), &net_gone_ms)) {
        net_rearm(cfg); /* player 2 left or the connection dropped: waiting again, same join code */
        return;
    }
    if (pending_power && discovery && discovery->failed && net.state == NET_HANDSHAKE) {
        net.state = NET_GONE;
        snprintf(net.message, sizeof net.message, "Cannot resolve %s. Check the address and rejoin.", direct_address);
        return;
    }
    if (pending_power && udp_peer_known(net_udp)) {
        power_on(cfg->ppu_new ? PPU_MODEL_NEW : PPU_MODEL_OLD);
        pending_power = 0;
    }
    if (!udp_peer_known(net_udp))
        udp_punch(net_udp);
    if (net_mode != 0)
        net_make_code(cfg);
    if (net.state == NET_HANDSHAKE && !net_help_shown && SDL_GetTicksNS() - net_started_ns > 20000000000ull) {
        net_help_shown = 1;
        if (net_mode == 0)
            snprintf(net.message, sizeof net.message, "No answer from %s. Check host, address and UDP port.", direct_address);
        else if (!net_code[0])
            snprintf(net.message, sizeof net.message, "No join code available. Try the host's LAN or VPN address.");
        else if (net.local == 1)
            snprintf(net.message, sizeof net.message, "No answer yet. Send your code below to player 1.");
        else
            snprintf(net.message, sizeof net.message, "No one yet. Esc > Online > Paste player 2's code");
        SDL_Log("netplay: no answer after 20 s (%s)", net_mode == 0 ? "direct address" : "join code");
    }
}

/* Reuse discovery on a disposable socket. A connection test never maps a port. */
static char net_check_line[2][160];
static void net_check(const Config *cfg)
{
    char err[128] = "socket unavailable";
    cancel_discovery();
    net_check_line[0][0] = 0;
    check_socket = udp_open(0, 0, err, sizeof err);
    if (check_socket)
        discovery = discovery_start(check_socket, DISC_CHECK, cfg->net_stun, 0);
    else
        say(err);
}

static void net_background(int checking)
{
    if (check_socket && !checking) {
        cancel_discovery();
        net_check_line[0][0] = 0;
    }
    if (check_socket) {
        uint8_t buf[128];
        NetTransport tr = udp_transport(check_socket);
        tr.recv(tr.ctx, buf, sizeof buf);
    }
    discovery_poll(net_on && net.state != NET_HANDSHAKE, SDL_GetTicks());
    if (check_socket && discovery) {
        snprintf(net_check_line[0], sizeof net_check_line[0], "%s", discovery->router);
        snprintf(net_check_line[1], sizeof net_check_line[1], "%s", discovery->stun);
        if (!discovery->checking)
            cancel_discovery();
    }
}

static void summary_field(const char *sum, const char *key, char *out, size_t len)
{
    const char *p = strstr(sum, key);
    size_t n = 0;
    out[0] = 0;
    if (!p)
        return;
    p += strlen(key);
    while (p[n] && p[n] != ' ' && n + 1 < len)
        n++;
    memcpy(out, p, n);
    out[n] = 0;
}

/* Why the two games could not play together, in plain words (from the two session summaries). */
static const char *net_mismatch(char *buf, size_t len)
{
    static const char *const keys[5] = {" rom ", " core ", " cpu ", " ppu ", " mods "};
    static const char *const why[5] = {
        "different game ROM files: both need the same Battletoads-Double Dragon (USA) .nes",
        "different game versions: both need the same Pond to Pavement build",
        "different game builds or CPU engine: both need the same Pond to Pavement version",
        "different PPU setting (Display page): set both the same",
        "different gameplay mods or cheats: turn on the same ones on both PCs",
    };
    int k;
    for (k = 0; k < 5; k++) {
        char a[64], b[64];
        summary_field(net.summary, keys[k], a, sizeof a);
        summary_field(net.peer_summary, keys[k], b, sizeof b);
        if (strcmp(a, b)) {
            snprintf(buf, len, "Cannot play together: %s", why[k]);
            return buf;
        }
    }
    snprintf(buf, len, "Cannot play together: different settings (%s)", net.message);
    return buf;
}

/* What the player needs to know while not playing: waiting / connecting / the other player left / refused. */
static const char *net_state_line(char *buf, size_t len)
{
    if (net.state == NET_REJECTED || (net.local == 0 && !strncmp(net.message, "refused player 2", 16))) {
        net_mismatch(buf, len);
    } else if (net.state == NET_HANDSHAKE && !net_help_shown) {
        if (net.local == 0 && net_code[0])
            snprintf(buf, len, "Waiting for player 2...");
        else if (net.local == 0)
            snprintf(buf, len, "Waiting for player 2 (UDP port %d)...", net_port_used);
        else if (net_mode == 0 && discovery && discovery->resolving)
            snprintf(buf, len, "Resolving host address...");
        else
            snprintf(buf, len, "Connecting to player 1...");
    } else {
        snprintf(buf, len, "%s", net.message);
    }
    return buf;
}

/* mode 1: host on cfg->net_port (UPnP + join code), 2: host on 127.0.0.1 only (tests), 0: join the address `addr`,
 * 3: join with the join code `addr` */
static int net_start(int mode, const char *addr, const Config *cfg, const char *sha1_hex, char *msg, size_t len)
{
    char summary[NET_SUMMARY];
    JoinEndpoints e = {0};
    int host = mode == 1 || mode == 2;
    net_stop();
    net_code[0] = 0;
    memset(&endpoints, 0, sizeof endpoints);
    net_card_until = 0;
    net_gone_ms = 0;
    net_check_line[0][0] = 0;
    net_help_shown = 0;
    if (mode == 3 && joincode_decode(addr, &e) != 0) {
        snprintf(msg, len, "that is not a join code (they look like BT1-XXXXX-XXXXX-XXXXX-XXXXXX)");
        return -1;
    }
    if (host)
        net_udp = udp_host(cfg->net_port, mode == 2, msg, len);
    else if (mode == 3)
        net_udp = udp_open(0, net_loopback, msg, len); /* --net-loopback: tests on one PC (no firewall prompt) */
    else
        net_udp = udp_open(0, 0, msg, len);
    if (!net_udp)
        return -1;
    if (mode == 3) {
        udp_add_candidate(net_udp, e.public_ip, e.public_port);
        udp_add_candidate(net_udp, e.local_ip, e.local_port);
    }
    pending_power = mode == 0;
    if (!pending_power)
        power_on(cfg->ppu_new ? PPU_MODEL_NEW : PPU_MODEL_OLD);
#ifdef BTDD_HAVE_MODS
    {
        int iwp = mods_find("wideplay");
        if (iwp >= 0 && mods_enabled(iwp)) {
            mods_enable(iwp, 0);
            SDL_Log("netplay: disabled offline-only wideplay mod for online compatibility");
        }
    }
#endif
    net_summary(cfg, sha1_hex, summary, sizeof summary);
    if (net_init(&net, &nes, host ? 0 : 1, cfg->net_delay, summary, udp_transport(net_udp), net_frame, net_confirmed,
                 NULL) != 0) {
        udp_close(net_udp);
        net_udp = NULL;
        snprintf(msg, len, "out of memory");
        return -1;
    }
    snprintf(net_sha1, sizeof net_sha1, "%.40s", sha1_hex);
    net_attach_slots();
    net_on = 1;
    attach_engine_hooks(); /* disable local-only widescreen walk-bounds hook during netplay */
    net_mode = mode;
    if (mode == 0) {
        if (strchr(addr, ':'))
            snprintf(direct_address, sizeof direct_address, "%s", addr);
        else
            snprintf(direct_address, sizeof direct_address, "%.110s:%d", addr, cfg->net_port);
        discovery = discovery_start(net_udp, DISC_DIRECT, addr, cfg->net_port);
    } else {
        udp_local_endpoint(net_udp, &endpoints.local_ip, &endpoints.local_port);
        if (mode != 2)
            discovery = discovery_start(net_udp, mode == 1 ? DISC_HOST : DISC_CODE, cfg->net_stun, cfg->net_port);
    }
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1"); /* the game window may not have the focus */
    pads_online = 1;
    SDL_Log("netplay: you are player %d; your player 1 keys and every gamepad play for you", host ? 1 : 2);
    net_port_used = cfg->net_port;
    net_started_ns = SDL_GetTicksNS();
    net_last_msg[0] = 0;
    if (host)
        snprintf(msg, len, "hosting on UDP port %d: %s", cfg->net_port,
                 discovery ? discovery->router : "waiting for player 2");
    else if (mode == 3)
        snprintf(msg, len, "trying the join code...");
    else
        snprintf(msg, len, "joining %s ...", addr);
    SDL_Log("netplay: %s (%s)", msg, summary);
    return 0;
}

/* the host pastes player 2's code: also send towards them (punching through the host's own NAT) */
static int net_add_peer_code(const char *code, char *msg, size_t len)
{
    JoinEndpoints e;
    if (!net_on || joincode_decode(code, &e) != 0) {
        snprintf(msg, len, "that is not a join code");
        return -1;
    }
    udp_add_candidate(net_udp, e.public_ip, e.public_port);
    udp_add_candidate(net_udp, e.local_ip, e.local_port);
    snprintf(msg, len, "trying player 2's join code...");
    return 0;
}

/* ---- settings overlay (Esc, or Guide / Back+Start on a gamepad): src/platform/menu.c pages built from the live
 * state; changes apply at once and are saved to btdd.cfg when the menu closes ---- */

enum {
    PG_MAIN, PG_STATES, PG_DISPLAY, PG_GRAPHICS, PG_AUDIO, PG_CONTROLS, PG_KEYS1, PG_KEYS2, PG_GAMEPLAY, PG_MODS, PG_CHEATS, PG_NET, PG_EXTRAS,
};
enum {
    ID_RESUME = 1, ID_RESET, ID_POWER, ID_QUIT, ID_SLOT, ID_SAVE, ID_LOAD, ID_SCALE, ID_FULLSCREEN, ID_ASPECT,
    ID_PRESENT_RATE, ID_SMOOTH_MOTION,
    ID_FILTER, ID_SCANLINES, ID_VIDEO, ID_SHADER, ID_HDPACK, ID_VOLUME, ID_AUDIO_TONE, ID_AUDIO_DSP, ID_REBIND_ALL, ID_RESET_KEYS,
    ID_HOLD_START, ID_HANDHELD_SHORTCUTS, ID_PAD_LAYOUT, ID_REWIND, ID_FF, ID_BACK,
    ID_EVEN, ID_CROP, ID_CRT_CURVE, ID_CRT_CORNERS, ID_CRT_SCAN, ID_CRT_MASK, ID_CRT_BRIGHT,
    ID_NET_HOST, ID_NET_ADDR, ID_NET_JOIN, ID_NET_DELAY, ID_NET_LEAVE, ID_NET_RESYNC, ID_NET_JOINCODE,
    ID_NET_COPY, ID_NET_PEERCODE, ID_NET_CHECK, ID_NET_SHOWCODE,
    ID_JB_SONG, ID_JB_PLAY, ID_JB_SFX, ID_JB_SFX_PLAY, ID_JB_STOP, ID_JB_LOBBY,
    ID_KEY_BASE = 100, /* + player * BTN_COUNT + button */
    ID_MOD_BASE = 200, /* + mod index */
};

typedef struct PlayCtx {
    Config *cfg;
    Video *video;
    SDL_AudioStream *audio;
    SDL_Gamepad **gp;
    Rebind *rb;
    int *slot, *quit;
    long *frame;
    const char *hash;
    int have_cfg, dirty;
    int capture; /* key being rebound: ID_KEY_BASE + ..., 0 = none */
    int text_edit; /* typing the join address */
    char text_backup[128];
    char status[64];
} PlayCtx;

static Menu menu;

/* ---- Extras: sound test (src/platform/jukebox.c: the game's own driver in a sandboxed machine) ---- */
static Jukebox jbox;
static int jb_ready, jb_playing, jb_song = 0x0E, jb_sfx;

static void jb_stop(SDL_AudioStream *audio)
{
    if (jb_playing) {
        jukebox_stop(&jbox);
        jb_playing = 0;
        audio_reset_stream(audio, 1);
    }
}

/* Keeps about 4 frames of jukebox sound queued while the Extras page is open (the game itself is paused). */
static void jb_feed(SDL_AudioStream *audio)
{
    static float buf[AUDIO_RATE / 10];
    int guard = 0;
    if (!jb_playing || !audio)
        return;
    while (SDL_GetAudioStreamQueued(audio) < (int)(4 * AUDIO_RATE / 60 * sizeof(float)) && guard++ < 8) {
        size_t n = jukebox_frame(&jbox, buf, sizeof buf / sizeof buf[0]);
        if (n)
            audio_submit_block(audio, buf, n, 0, 0, 1);
    }
}
static const int rewind_choices[] = {0, 10, 30, 60, 120, 300, 600};
static const int hold_start_choices[] = {0, 1000, 1500, 2000};

static const char *onoff(int v)
{
    return v ? "on" : "off";
}

static void add_back(Menu *m)
{
    menu_add(m, ITEM_INFO, 0, "", "", "");
    menu_add(m, ITEM_ACTION, ID_BACK, "Back", "", "Esc / B: back");
}

static char menu_hdpacks[HDPACK_MAX_PACKS][128];
static int menu_hdpacks_n = -1;

static void scan_menu_hdpacks(const Config *cfg)
{
    char dir[1024], cdir[960];
    const char *base;
    char *pref;
    const char *roots[2];
    int nr = 0, r;
    if (menu_hdpacks_n >= 0)
        return;
    menu_hdpacks_n = 0;
    if (config_dir_of(cfg, cdir, sizeof cdir)) {
        snprintf(dir, sizeof dir, "%s/hdpacks", cdir);
        menu_hdpacks_n += hdpack_scan_dir(dir, menu_hdpacks + menu_hdpacks_n, HDPACK_MAX_PACKS - menu_hdpacks_n);
    }
    base = SDL_GetBasePath();
    pref = data_dir_isolated() ? NULL : SDL_GetPrefPath(NULL, "btdd");
    if (base)
        roots[nr++] = base;
    if (pref)
        roots[nr++] = pref;
    for (r = 0; r < nr && menu_hdpacks_n < HDPACK_MAX_PACKS; r++) {
        char tmp[HDPACK_MAX_PACKS][128];
        int k, j, m;
        snprintf(dir, sizeof dir, "%shdpacks", roots[r]);
        m = hdpack_scan_dir(dir, tmp, HDPACK_MAX_PACKS);
        for (k = 0; k < m && menu_hdpacks_n < HDPACK_MAX_PACKS; k++) {
            int dup = 0;
            for (j = 0; j < menu_hdpacks_n; j++)
                if (!strcmp(menu_hdpacks[j], tmp[k]))
                    dup = 1;
            if (!dup)
                snprintf(menu_hdpacks[menu_hdpacks_n++], 128, "%s", tmp[k]);
        }
    }
    SDL_free(pref);
}

static void build_page(Menu *m, PlayCtx *c)
{
    char v[32], h[64];
    int i;
    switch (m->page) {
    case PG_STATES:
        menu_begin(m, "SAVE STATES");
        slot_describe(*c->slot, v, sizeof v);
        menu_add(m, ITEM_CHOICE, ID_SLOT, "Slot", v + 5, "left/right picks the slot (also 0-9 in game)");
        menu_add(m, ITEM_ACTION, ID_SAVE, "Save to this slot", "", net_on ? "F6: both players save" : "F6 in game");
        menu_add(m, ITEM_ACTION, ID_LOAD, "Load this slot", "",
                 net_on ? (net.local ? "F7: loads player 1's slot" : "F7: both players load") : "F7 in game");
        menu_add(m, ITEM_INFO, 0, "Hold Backspace: rewind", "", "");
        menu_add(m, ITEM_INFO, 0, "Hold Tab: fast forward", "", "");
        add_back(m);
        break;
    case PG_DISPLAY: {
        int ww = 0, wh = 0;
        int iw = mods_find("widescreen");
        int wide_on = (iw >= 0 && mods_enabled(iw));
        menu_begin(m, "DISPLAY");
        geometry_window(c->cfg->aspect, c->cfg->scale, wide_on ? WIDE_W : PPU_W,
                        PPU_H - (c->cfg->crop ? 2 * GEOMETRY_CROP : 0), &ww, &wh);
        snprintf(v, sizeof v, "%dx", c->cfg->scale);
        snprintf(h, sizeof h, "window %dx%d (clamped to screen)", ww, wh);
        menu_add(m, ITEM_CHOICE, ID_SCALE, "Window size", v, h);
        menu_add(m, ITEM_CHOICE, ID_FULLSCREEN, "Fullscreen", onoff(c->cfg->fullscreen), "F11 / Alt+Enter in game");
        {
            static const char *const pr_names[PRESENT_COUNT] = {"auto", "60 Hz", "match", "unlocked"};
            int pr = SDL_clamp(c->cfg->present_rate, 0, PRESENT_COUNT - 1);
            snprintf(h, sizeof h, "display %.0f Hz; game logic stays 60 Hz", pace.display_hz);
            menu_add(m, ITEM_CHOICE, ID_PRESENT_RATE, "Refresh rate", pr_names[pr], h);
            menu_add(m, ITEM_CHOICE, ID_SMOOTH_MOTION, "Smooth motion", onoff(c->cfg->smooth_motion),
                     "blend between 60 Hz frames on 90/120/144 Hz (+1f)");
        }
#ifdef BTDD_HAVE_MODS
        if (iw >= 0 && !mods_shelved(iw)) {
            int iwp = mods_find("wideplay"), ihud = mods_find("widehud"), ifade = mods_find("widefade");
            menu_add(m, ITEM_CHOICE, ID_MOD_BASE + iw, "Widescreen 16:9", onoff(wide_on),
                     "native 424x240 16:9 with margin sprites (F10)");
            if (wide_on && iwp >= 0 && !net_on)
                menu_add(m, ITEM_CHOICE, ID_MOD_BASE + iwp, "Wide playable (exp.)", onoff(mods_enabled(iwp)),
                         "experimental offline 424px walk bounds (alters gameplay)");
            if (wide_on && ihud >= 0)
                menu_add(m, ITEM_CHOICE, ID_MOD_BASE + ihud, "Wide status bar", onoff(mods_enabled(ihud)),
                         "move each player's HUD to the outer edges");
            if (wide_on && ifade >= 0)
                menu_add(m, ITEM_CHOICE, ID_MOD_BASE + ifade, "Wide edge fade", onoff(mods_enabled(ifade)),
                         "optional subtle vignette on outer edges");
        }
#endif
        add_back(m);
        break;
    }
    case PG_GRAPHICS:
        menu_begin(m, "GRAPHICS");
        snprintf(h, sizeof h, "%s",
                 (c->cfg->gpu != (c->video->gpu != NULL)) ? "applies at the next start"
                                                          : "gpu = shader presets (Direct3D 12)");
        menu_add(m, ITEM_CHOICE, ID_VIDEO, "Renderer", c->cfg->gpu ? "gpu" : "sdl", h);
        if (c->cfg->gpu) {
            menu_add(m, ITEM_CHOICE, ID_SHADER, "Shader", gpu_preset_names[c->cfg->shader],
                     c->video->gpu ? gpu_preset_help[c->cfg->shader] : "used with renderer = gpu");
        } else {
            menu_add(m, ITEM_CHOICE, ID_FILTER, "Filter", video_filter_names[c->cfg->filter],
                     "nearest / sharp / bilinear (F3)");
            menu_add(m, ITEM_CHOICE, ID_SCANLINES, "Scanlines", onoff(c->cfg->scanlines), "F4 in game");
        }
        menu_add(m, ITEM_CHOICE, ID_ASPECT, "Aspect", aspect_name(c->cfg->aspect),
                 c->cfg->aspect == ASPECT_8_7    ? "8:7 = the NES pixel shape on a TV (F2)"
                 : c->cfg->aspect == ASPECT_4_3  ? "the whole picture 4:3, like a TV (F2)"
                 : c->cfg->aspect == ASPECT_SQUARE ? "square pixels (F2)"
                                                 : "fills the window (F2)");
        menu_add(m, ITEM_CHOICE, ID_EVEN, "Even lines", onoff(c->cfg->even_lines),
                 "whole-number line height when it fills within 15%");
        menu_add(m, ITEM_CHOICE, ID_CROP, "Overscan crop", c->cfg->crop ? "8 px" : "off",
                 "hide 8 lines top and bottom, as most TVs did");
        scan_menu_hdpacks(c->cfg);
        menu_add(m, ITEM_CHOICE, ID_HDPACK, "Sprite pack", c->cfg->hd_pack[0] ? c->cfg->hd_pack : "off",
                 menu_hdpacks_n > 0 ? "Mesen-HD pack in hdpacks/ (applies live)"
                                    : "drop packs into hdpacks/ folder");
#ifdef BTDD_HAVE_MODS
        {
            int inl = mods_find("nolimit"), ilf = mods_find("lagfix");
            if (inl >= 0)
                menu_add(m, ITEM_CHOICE, ID_MOD_BASE + inl, "No sprite flicker", onoff(mods_enabled(inl)),
                         "no 8-sprites-per-line limit (F8)");
            if (ilf >= 0)
                menu_add(m, ITEM_CHOICE, ID_MOD_BASE + ilf, "Lag sprite fix", onoff(mods_enabled(ilf)),
                         "hide torn sprites on late game frames");
        }
#endif
        if (c->video->gpu && gpu_preset_is_crt(c->cfg->shader)) {
            static const char *const curves[3] = {"flat", "light", "strong"};
            menu_add(m, ITEM_CHOICE, ID_CRT_CURVE, "Curvature", curves[c->cfg->crt_curve], "a curved glass screen");
            menu_add(m, ITEM_CHOICE, ID_CRT_CORNERS, "Rounded corners", onoff(c->cfg->crt_corners),
                     "round the picture's corners like a tube");
            snprintf(v, sizeof v, "%d%%", c->cfg->crt_scanlines);
            menu_add(m, ITEM_CHOICE, ID_CRT_SCAN, "Scanlines", v, "how dark the gaps between lines are");
            snprintf(v, sizeof v, "%d%%", c->cfg->crt_mask);
            menu_add(m, ITEM_CHOICE, ID_CRT_MASK, "Mask", v, "strength of the red/green/blue stripes");
            snprintf(v, sizeof v, "%d%%", c->cfg->crt_bright);
            menu_add(m, ITEM_CHOICE, ID_CRT_BRIGHT, "Brightness", v, "makes up for the dark gaps and mask");
        }
        add_back(m);
        break;
    case PG_AUDIO: {
        static const char *const tone_names[APU_TONE_COUNT] = {"authentic", "warm", "crisp"};
        static const char *const tone_help[APU_TONE_COUNT] = {
            "NES front-loader output filter (90+440 Hz HP, 14 kHz LP)",
            "full bass & softer 7.5 kHz CRT-TV warmth (smoother drums)",
            "full bass & bright 16 kHz studio output",
        };
        int tn = SDL_clamp(c->cfg->audio_tone, 0, APU_TONE_COUNT - 1);
        menu_begin(m, "AUDIO");
        snprintf(v, sizeof v, "%d%%", (int)(c->cfg->volume * 100.0f + 0.5f));
        menu_add(m, ITEM_CHOICE, ID_VOLUME, "Volume", v, c->audio ? "left/right in 5% steps" : "no audio device");
        menu_add(m, ITEM_CHOICE, ID_AUDIO_TONE, "Audio tone", tone_names[tn], tone_help[tn]);
        menu_add(m, ITEM_CHOICE, ID_AUDIO_DSP, "Host audio DSP",
                 c->cfg->audio_dsp == AUDIO_DSP_CLEAN ? "band-limited" : "off",
                 "optional 14.5 kHz LP + DC block + soft limiter");
        menu_add(m, ITEM_CHOICE, ID_JB_LOBBY, "Lobby music",
                 c->cfg->lobby_music ? jukebox_song_name(c->cfg->lobby_music) : "off",
                 "music played while waiting online");
        menu_add(m, ITEM_PAGE, PG_EXTRAS, "Sound test", "", "play the game's songs and sound effects");
        add_back(m);
        break;
    }
    case PG_CONTROLS:
        menu_begin(m, "CONTROLS");
        if (c->cfg->pad_hold_start_ms > 0)
            snprintf(v, sizeof v, "%.1fs", (double)c->cfg->pad_hold_start_ms / 1000.0);
        else
            snprintf(v, sizeof v, "off");
        menu_add(m, ITEM_CHOICE, ID_HOLD_START, "Hold Start: menu", v, "hold Start on gamepad to open this menu");
        menu_add(m, ITEM_CHOICE, ID_HANDHELD_SHORTCUTS, "Shoulder shortcuts", onoff(c->cfg->pad_handheld_shortcuts),
                 "L1 rewind, R1 fast-fwd, L1+R1 menu");
        menu_add(m, ITEM_CHOICE, ID_PAD_LAYOUT, "Gamepad face btns",
                 c->cfg->pad_layout ? "Deck (X/A)" : "NES (B/A)",
                 c->cfg->pad_layout ? "A=South (jump), B=West (attack)" : "A=East (jump), B=South (attack)");
        menu_add(m, ITEM_PAGE, PG_KEYS1, "Player 1 keys", "", "");
        menu_add(m, ITEM_PAGE, PG_KEYS2, "Player 2 keys", "", "");
        menu_add(m, ITEM_ACTION, ID_REBIND_ALL, "Redefine all keys", "", "prompts for every key (F5)");
        menu_add(m, ITEM_ACTION, ID_RESET_KEYS, "Reset default keys", "", "restore default P1 and P2 bindings");
        for (i = 0; i < 2; i++) {
            snprintf(h, sizeof h, "Pad %d: %.20s", i + 1, c->gp[i] ? SDL_GetGamepadName(c->gp[i]) : "none");
            menu_add(m, ITEM_INFO, 0, h, "", "");
        }
        add_back(m);
        break;
    case PG_KEYS1:
    case PG_KEYS2: {
        int p = m->page == PG_KEYS2;
        menu_begin(m, p ? "PLAYER 2 KEYS" : "PLAYER 1 KEYS");
        for (i = 0; i < BTN_COUNT; i++) {
            int id = ID_KEY_BASE + p * BTN_COUNT + i;
            menu_add(m, ITEM_ACTION, id, button_labels[i],
                     c->capture == id ? "press a key" : SDL_GetScancodeName(c->cfg->keys[p][i]),
                     c->capture == id ? "Esc keeps the old key" : "Enter, then press the new key");
        }
        add_back(m);
        break;
    }
    case PG_NET:
        menu_begin(m, "ONLINE 2-PLAYER");
        if (net_on) {
            net_status(&net, h, sizeof h);
            menu_add(m, ITEM_INFO, 0, h, "", "");
            if (discovery && discovery->router[0])
                menu_add(m, ITEM_INFO, 0, discovery->router, "", "");
            if (net.state == NET_HANDSHAKE && net_code[0]) {
                menu_add(m, ITEM_INFO, 0, net_code, "", "");
                menu_add(m, ITEM_ACTION, ID_NET_COPY, "Copy my join code", "", "send it to the other player");
                menu_add(m, ITEM_ACTION, ID_NET_SHOWCODE, "Show my join code", "", "large, for reading it out");
                if (net.local == 0)
                    menu_add(m, ITEM_ACTION, ID_NET_PEERCODE, "Paste player 2's code", "",
                             "if they sent theirs back (strict routers)");
            }
            if ((net.state == NET_DESYNC || net.state == NET_RUNNING) && net.local == 0)
                menu_add(m, ITEM_ACTION, ID_NET_RESYNC, "Resync", "", "send your game to player 2; both continue");
            menu_add(m, ITEM_ACTION, ID_NET_LEAVE, "Leave online game", "", "back to playing alone");
        } else {
            snprintf(v, sizeof v, "port %d", c->cfg->net_port);
            menu_add(m, ITEM_ACTION, ID_NET_HOST, "Host game", v, "you are player 1: send your join code");
            menu_add(m, ITEM_ACTION, ID_NET_JOINCODE, "Join with code", "", "paste the host's join code (clipboard)");
            menu_add(m, ITEM_CHOICE, ID_NET_ADDR, "Address", c->text_edit ? "type, Enter" : c->cfg->net_join,
                     c->text_edit ? "IP or IP:port, then Enter" : "Enter to type the host's IP:port");
            menu_add(m, ITEM_ACTION, ID_NET_JOIN, "Join game", "", "you are player 2");
        }
        snprintf(v, sizeof v, "%d", c->cfg->net_delay);
        menu_add(m, ITEM_CHOICE, ID_NET_DELAY, "Input delay", v, "frames; 1-2 for most connections");
        if (!net_on)
            menu_add(m, ITEM_ACTION, ID_NET_CHECK, "Test my connection", "", "checks in background while menu is open");
        if (net_check_line[0][0]) {
            menu_add(m, ITEM_INFO, 0, net_check_line[0], "", "");
            menu_add(m, ITEM_INFO, 0, net_check_line[1], "", "");
        }
        menu_add(m, ITEM_INFO, 0, "Internet joins depend on", "", "");
        menu_add(m, ITEM_INFO, 0, "both routers. Try LAN/VPN.", "", "");
        menu_add(m, ITEM_INFO, 0, "(STUN sees your public IP)", "", "");
        add_back(m);
        break;
    case PG_GAMEPLAY:
        menu_begin(m, "GAMEPLAY");
        if (c->cfg->rewind_seconds)
            snprintf(v, sizeof v, "%d s", c->cfg->rewind_seconds);
        else
            snprintf(v, sizeof v, "off");
        menu_add(m, ITEM_CHOICE, ID_REWIND, "Rewind length", v, "about 1 MB of memory per second");
        snprintf(v, sizeof v, "%dx", c->cfg->ff_speed);
        menu_add(m, ITEM_CHOICE, ID_FF, "Fast forward", v, "speed while Tab is held");
#ifdef BTDD_HAVE_MODS
        {
            int il = mods_find("lives");
            if (il >= 0 && !mods_shelved(il)) {
                if (mods_enabled(il))
                    snprintf(v, sizeof v, "%d", mods_value(il));
                else
                    snprintf(v, sizeof v, "3 (std)");
                menu_add(m, ITEM_CHOICE, ID_MOD_BASE + il, "Starting lives", v,
                         "start and continue with N lives (F9)");
            }
        }
#endif
        menu_add(m, ITEM_PAGE, PG_CHEATS, "Cheats", "", "the game's own codes, entered for you");
        add_back(m);
        break;
    case PG_MODS:
    case PG_CHEATS: /* the game's own codes (mods named cheat_*) get their own page */
        menu_begin(m, m->page == PG_CHEATS ? "CHEATS (the game's codes)" : "MODS");
#ifdef BTDD_HAVE_MODS
        for (i = 0; i < mods_count() && i < MENU_MAX_ITEMS - 4; i++) {
            const ModDef *d = mods_def(i);
            if ((strncmp(d->id, "cheat_", 6) == 0) != (m->page == PG_CHEATS) || mods_shelved(i))
                continue;
            if (!strcmp(d->id, "widesprites"))
                continue; /* always on with native widescreen */
            if (d->value_min != d->value_max && mods_enabled(i))
                snprintf(v, sizeof v, "%d", mods_value(i));
            else
                snprintf(v, sizeof v, "%s", onoff(mods_enabled(i)));
            menu_add(m, ITEM_CHOICE, ID_MOD_BASE + i, d->name, v, d->help);
        }
#else
        menu_add(m, ITEM_INFO, 0, "No mods in this build", "", "");
#endif
        add_back(m);
        break;
    case PG_EXTRAS: {
        unsigned long heard = c->cfg->jukebox_heard;
        menu_begin(m, "EXTRAS: SOUND TEST");
        snprintf(v, sizeof v, "$%02X %s", jb_song, jukebox_song_name(jb_song));
        menu_add(m, ITEM_CHOICE, ID_JB_SONG, "Song", v,
                 jukebox_song_unused(jb_song) ? "unused: the game never plays it" : "Left/Right to choose");
        menu_add(m, ITEM_ACTION, ID_JB_PLAY, "Play song", "", jb_playing && jbox.song ? "playing" : "");
        snprintf(v, sizeof v, "%d of %d", jb_sfx + 1, JUKEBOX_SFX);
        menu_add(m, ITEM_CHOICE, ID_JB_SFX, "Sound effect", v, "the game's sound effects, by number");
        menu_add(m, ITEM_ACTION, ID_JB_SFX_PLAY, "Play effect", "", "");
        menu_add(m, ITEM_ACTION, ID_JB_STOP, "Stop", "", "");
        menu_add(m, ITEM_CHOICE, ID_JB_LOBBY, "Lobby music",
                 c->cfg->lobby_music ? jukebox_song_name(c->cfg->lobby_music) : "off",
                 "online until player 2 joins");
        if (jukebox_unlocked(heard))
            menu_add(m, ITEM_INFO, 0, "Unused songs: unlocked", "", "");
        else {
            snprintf(v, sizeof v, "Unused songs: play all %d", JUKEBOX_GAME_SONGS);
            menu_add(m, ITEM_INFO, 0, v, "", "");
            snprintf(v, sizeof v, "songs first (%d/%d)", jukebox_heard_count(heard), JUKEBOX_GAME_SONGS);
            menu_add(m, ITEM_INFO, 0, v, "", "");
        }
        menu_add(m, ITEM_INFO, 0, "The game's own sound driver;", "", "");
        menu_add(m, ITEM_INFO, 0, "the game stays paused.", "", "");
        add_back(m);
        break;
    }
    default:
        menu_begin(m, "SETTINGS");
        menu_add(m, ITEM_ACTION, ID_RESUME, "Resume", "", "Esc closes this menu");
        menu_add(m, ITEM_PAGE, PG_STATES, "Save states", "", "");
        menu_add(m, ITEM_PAGE, PG_DISPLAY, "Display", "", "");
        menu_add(m, ITEM_PAGE, PG_GRAPHICS, "Graphics", "", "");
        menu_add(m, ITEM_PAGE, PG_AUDIO, "Audio", "", "");
        menu_add(m, ITEM_PAGE, PG_CONTROLS, "Controls", "", "");
        menu_add(m, ITEM_PAGE, PG_GAMEPLAY, "Gameplay", "", "");
        menu_add(m, ITEM_PAGE, PG_MODS, "Mods", "", "");
        menu_add(m, ITEM_PAGE, PG_CHEATS, "Cheats", "", "the game's own codes, entered for you");
        menu_add(m, ITEM_PAGE, PG_NET, "Online 2-player", "", "play with a friend over the internet");
        menu_add(m, ITEM_PAGE, PG_EXTRAS, "Extras", "", "sound test: the game's music and sounds");
        menu_add(m, ITEM_INFO, 0, "", "", "");
        menu_add(m, ITEM_ACTION, ID_RESET, "Reset", "", "F1 in game");
        menu_add(m, ITEM_ACTION, ID_POWER, "Power cycle", "", "Ctrl+F1 in game");
        menu_add(m, ITEM_ACTION, ID_QUIT, "Quit", "", "settings are saved");
        if (c->status[0])
            menu_add(m, ITEM_INFO, 0, c->status, "", "");
        break;
    }
}

static int wrap(int v, int lo, int hi)
{
    return v < lo ? hi : v > hi ? lo : v;
}

static void menu_closed(PlayCtx *c)
{
    if (c->dirty && c->have_cfg && config_save(c->cfg) == 0)
        SDL_Log("settings saved: %s", c->cfg->path);
    c->dirty = 0;
    c->capture = 0;
    if (c->text_edit) {
        snprintf(c->cfg->net_join, sizeof c->cfg->net_join, "%s", c->text_backup);
        c->text_edit = 0;
        SDL_StopTextInput(c->video->win);
    }
    if (c->gp)
        pad_arb_reset_for_menu(c->gp);
}

static void menu_leave(PlayCtx *c)
{
    menu_close(&menu);
    menu_closed(c);
}

/* One menu event: apply it. */
static void menu_apply(PlayCtx *c, MenuEvent ev, int id, int dir)
{
    Config *cfg = c->cfg;
    int i;
    if (ev == MENU_EV_CLOSE) {
        menu_closed(c);
        return;
    }
    if (ev != MENU_EV_ACTIVATE && ev != MENU_EV_CHANGE)
        return;
    c->status[0] = 0;
    if (id == ID_BACK) {
        int d0, d1;
        MenuEvent back = menu_input(&menu, MENU_BACK, &d0, &d1);
        menu_apply(c, back, d0, d1);
        return;
    }
    if (id >= ID_KEY_BASE && id < ID_KEY_BASE + 2 * BTN_COUNT) {
        c->capture = id;
        return;
    }
#ifdef BTDD_HAVE_MODS
    if (id >= ID_MOD_BASE && id < ID_MOD_BASE + mods_count()) {
        const ModDef *d = mods_def(id - ID_MOD_BASE);
        i = id - ID_MOD_BASE;
        if (net_on && d->kind == MOD_LOGIC) {
            say("Gameplay mods cannot be changed during online play");
            return;
        }
        if (d->value_min == d->value_max) {
            mods_set_ui(&nes, i, !mods_enabled(i));
            if (!strcmp(mods_def(i)->id, "widescreen") && mods_enabled(i))
                wide_reset(&wide_state);
        } else { /* cycle: off, min..max */
            int v = mods_enabled(i) ? mods_value(i) : d->value_min - 1;
            v = wrap(v + dir, d->value_min - 1, d->value_max);
            mods_enable(i, v >= d->value_min);
            if (v >= d->value_min)
                mods_set_value(i, v);
        }
        attach_engine_hooks();
        screen_set_no_sprite_limit(mods_display_flags() & MODS_DISPLAY_NO_SPRITE_LIMIT);
        screen_set_lag_sprite_fix(mods_display_flags() & MODS_DISPLAY_LAG_SPRITES);
        make_picture(c->video, cfg);
        c->dirty = 1;
        return;
    }
#endif
    switch (id) {
    case ID_RESUME:
        menu_leave(c);
        break;
    case ID_RESET:
        if (net_on) {
            say("Reset is off during online play");
            break;
        }
        soft_reset();
        menu_leave(c);
        say("reset");
        break;
    case ID_POWER:
        if (net_on) {
            say("Power cycle is off during online play");
            break;
        }
        power_on(nes.ppu.model);
        menu_leave(c);
        say("power cycle");
        break;
    case ID_QUIT:
        menu_closed(c);
        *c->quit = 1;
        break;
    case ID_SLOT:
        *c->slot = wrap(*c->slot + dir, 0, 9);
        break;
    case ID_SAVE:
        if (net_on) {
            net_state_key(0, *c->slot);
            menu_leave(c);
            break;
        }
        slot_save(*c->slot, *c->frame, c->hash, c->status, sizeof c->status);
        say(c->status);
        break;
    case ID_LOAD:
        if (net_on) {
            net_state_key(1, *c->slot);
            menu_leave(c);
            break;
        }
        if (slot_load(*c->slot, c->frame, c->hash, c->status, sizeof c->status)) {
            rewind_record(*c->frame);
            smooth_reset_history();
            audio_reset_stream(c->audio, 1);
            menu_leave(c);
        }
        say(c->status);
        break;
    case ID_SCALE:
        cfg->scale = wrap(cfg->scale + dir, 1, 10);
        window_size(c->video, cfg);
        c->dirty = 1;
        break;
    case ID_FULLSCREEN:
        cfg->fullscreen = !cfg->fullscreen;
        SDL_SetWindowFullscreen(c->video->win, cfg->fullscreen);
        if (!cfg->fullscreen)
            window_size(c->video, cfg);
        pace_configure(&pace, query_display_hz(c->video->win), cfg->present_rate, cfg->smooth_motion);
        pace_rebase(&pace, SDL_GetTicksNS());
        c->dirty = 1;
        break;
    case ID_PRESENT_RATE:
        cfg->present_rate = wrap(cfg->present_rate + (dir ? dir : 1), 0, PRESENT_COUNT - 1);
        pace_configure(&pace, query_display_hz(c->video->win), cfg->present_rate, cfg->smooth_motion);
        pace_rebase(&pace, SDL_GetTicksNS());
        c->dirty = 1;
        break;
    case ID_SMOOTH_MOTION:
        cfg->smooth_motion = !cfg->smooth_motion;
        pace_configure(&pace, query_display_hz(c->video->win), cfg->present_rate, cfg->smooth_motion);
        pace_rebase(&pace, SDL_GetTicksNS());
        smooth_reset_history();
        c->dirty = 1;
        break;
    case ID_ASPECT:
        cfg->aspect = wrap(cfg->aspect + dir, 0, ASPECT_COUNT - 1);
        apply_look(c->video, cfg);
        window_size(c->video, cfg);
        c->dirty = 1;
        break;
    case ID_EVEN:
        cfg->even_lines = !cfg->even_lines;
        apply_look(c->video, cfg);
        c->dirty = 1;
        break;
    case ID_CROP:
        cfg->crop = !cfg->crop;
        apply_look(c->video, cfg);
        window_size(c->video, cfg);
        c->dirty = 1;
        break;
    case ID_CRT_CURVE:
        cfg->crt_curve = wrap(cfg->crt_curve + dir, 0, 2);
        apply_look(c->video, cfg);
        c->dirty = 1;
        break;
    case ID_CRT_CORNERS:
        cfg->crt_corners = !cfg->crt_corners;
        apply_look(c->video, cfg);
        c->dirty = 1;
        break;
    case ID_CRT_SCAN:
        cfg->crt_scanlines = SDL_clamp(cfg->crt_scanlines + 5 * (dir ? dir : 1), 0, 100);
        apply_look(c->video, cfg);
        c->dirty = 1;
        break;
    case ID_CRT_MASK:
        cfg->crt_mask = SDL_clamp(cfg->crt_mask + 5 * (dir ? dir : 1), 0, 100);
        apply_look(c->video, cfg);
        c->dirty = 1;
        break;
    case ID_CRT_BRIGHT:
        cfg->crt_bright = SDL_clamp(cfg->crt_bright + 5 * (dir ? dir : 1), 50, 200);
        apply_look(c->video, cfg);
        c->dirty = 1;
        break;
    case ID_FILTER:
        c->video->filter = cfg->filter = wrap(cfg->filter + dir, 0, FILTER_COUNT - 1);
        c->dirty = 1;
        break;
    case ID_SCANLINES:
        c->video->scanlines = cfg->scanlines = !cfg->scanlines;
        c->dirty = 1;
        break;
    case ID_VIDEO:
        cfg->gpu = !cfg->gpu;
        c->dirty = 1;
        break;
    case ID_SHADER:
        cfg->shader = wrap(cfg->shader + dir, 0, GPU_PRESET_COUNT - 1);
        c->video->preset = cfg->shader;
        c->dirty = 1;
        break;
    case ID_HDPACK: {
        int cur = -1, k;
        scan_menu_hdpacks(c->cfg);
        if (menu_hdpacks_n <= 0)
            break;
        for (k = 0; k < menu_hdpacks_n; k++)
            if (!strcmp(cfg->hd_pack, menu_hdpacks[k]))
                cur = k;
        cur = wrap(cur + (dir ? dir : 1), -1, menu_hdpacks_n - 1);
        if (cur < 0)
            cfg->hd_pack[0] = 0;
        else
            snprintf(cfg->hd_pack, sizeof cfg->hd_pack, "%s", menu_hdpacks[cur]);
        load_hdpack(cfg);
        smooth_reset_history();
        make_picture(c->video, cfg);
        c->dirty = 1;
        break;
    }
    case ID_JB_SONG:
        jb_song = jukebox_next_song(jb_song, dir ? dir : 1, cfg->jukebox_heard);
        break;
    case ID_JB_LOBBY: { /* off -> each song the sound test offers -> off */
        int d = dir ? dir : 1, cur = cfg->lobby_music, n = jukebox_next_song(cur, d, cfg->jukebox_heard);
        if (cur && ((d > 0 && n <= cur) || (d < 0 && n >= cur)))
            n = 0; /* wrapped around */
        cfg->lobby_music = n;
        c->dirty = 1;
        break;
    }
    case ID_JB_SFX:
        jb_sfx = wrap(jb_sfx + (dir ? dir : 1), 0, JUKEBOX_SFX - 1);
        break;
    case ID_JB_PLAY:
    case ID_JB_SFX_PLAY:
        if (!jb_ready) {
            jb_ready = jukebox_init(&jbox, &rom, AUDIO_RATE) == 0;
            if (jb_ready)
                apu_set_tone(&jbox.nes.apu, current_audio_tone);
        }
        if (!jb_ready || !c->audio) {
            say(c->audio ? "sound test unavailable" : "no audio device");
            break;
        }
        if (id == ID_JB_PLAY) {
            int before = jukebox_unlocked(cfg->jukebox_heard);
            jukebox_stop(&jbox);
            audio_reset_stream(c->audio, 1);
            jukebox_play_song(&jbox, jb_song);
            if (jukebox_song_is_game(jb_song) && !(cfg->jukebox_heard >> jb_song & 1)) {
                cfg->jukebox_heard |= 1ul << jb_song;
                c->dirty = 1;
                if (!before && jukebox_unlocked(cfg->jukebox_heard))
                    say("Unlocked: 4 songs the game never plays");
            }
        } else {
            jukebox_play_sfx(&jbox, jb_sfx);
        }
        jb_playing = 1;
        break;
    case ID_JB_STOP:
        jb_stop(c->audio);
        break;
    case ID_VOLUME: {
        int pct = (int)(cfg->volume * 100.0f + 0.5f) + 5 * dir;
        pct = SDL_clamp(pct, 0, 100);
        cfg->volume = (float)pct / 100.0f;
        if (c->audio)
            SDL_SetAudioStreamGain(c->audio, cfg->volume);
        c->dirty = 1;
        break;
    }
    case ID_AUDIO_TONE:
        cfg->audio_tone = wrap(cfg->audio_tone + (dir ? dir : 1), 0, APU_TONE_COUNT - 1);
        current_audio_tone = cfg->audio_tone;
        apu_set_tone(&nes.apu, current_audio_tone);
        if (jb_ready)
            apu_set_tone(&jbox.nes.apu, current_audio_tone);
        c->dirty = 1;
        break;
    case ID_AUDIO_DSP:
        cfg->audio_dsp = (cfg->audio_dsp == AUDIO_DSP_CLEAN) ? AUDIO_DSP_OFF : AUDIO_DSP_CLEAN;
        audio_dsp_set_mode(&audio_dsp, cfg->audio_dsp);
        c->dirty = 1;
        break;
    case ID_REBIND_ALL:
        menu_leave(c);
        c->rb->active = 1;
        c->rb->step = 0;
        memcpy(c->rb->backup, cfg->keys, sizeof c->rb->backup);
        break;
    case ID_RESET_KEYS: {
        Config def;
        config_defaults(&def);
        memcpy(cfg->keys, def.keys, sizeof cfg->keys);
        c->dirty = 1;
        say("default keys restored");
        break;
    }
    case ID_HOLD_START: {
        int n = (int)(sizeof hold_start_choices / sizeof hold_start_choices[0]), k = 2;
        for (i = 0; i < n; i++)
            if (hold_start_choices[i] == cfg->pad_hold_start_ms)
                k = i;
        cfg->pad_hold_start_ms = hold_start_choices[wrap(k + (dir ? dir : 1), 0, n - 1)];
        c->dirty = 1;
        break;
    }
    case ID_HANDHELD_SHORTCUTS:
        cfg->pad_handheld_shortcuts = !cfg->pad_handheld_shortcuts;
        c->dirty = 1;
        break;
    case ID_PAD_LAYOUT:
        cfg->pad_layout = !cfg->pad_layout;
        c->dirty = 1;
        break;
    case ID_REWIND: {
        int n = (int)(sizeof rewind_choices / sizeof rewind_choices[0]), k = 0;
        for (i = 0; i < n; i++)
            if (rewind_choices[i] == cfg->rewind_seconds)
                k = i;
        cfg->rewind_seconds = rewind_choices[wrap(k + dir, 0, n - 1)];
        if (rw_on)
            rewind_free(&rw);
        free(rw_blob);
        rw_blob = NULL;
        rewind_setup(cfg);
        rewind_record(*c->frame);
        c->dirty = 1;
        break;
    }
    case ID_NET_JOINCODE:
    case ID_NET_HOST:
    case ID_NET_JOIN: {
        char *clip = id == ID_NET_JOINCODE ? SDL_GetClipboardText() : NULL;
        int r = net_start(id == ID_NET_HOST ? 1 : id == ID_NET_JOINCODE ? 3 : 0, clip ? clip : cfg->net_join, cfg,
                          c->hash, c->status, sizeof c->status);
        SDL_free(clip);
        if (r == 0) {
            c->dirty = 1;
            menu_leave(c);
        }
        say(c->status);
        break;
    }
    case ID_NET_CHECK:
        say("checking the connection...");
        net_check(cfg);
        break;
    case ID_NET_SHOWCODE:
        net_card_until = SDL_GetTicksNS() + 15000000000ull;
        menu_leave(c);
        break;
    case ID_NET_COPY:
        if (net_code[0]) {
            code_copied = SDL_SetClipboardText(net_code);
            say(code_copied ? "join code copied" : "clipboard unavailable");
        }
        break;
    case ID_NET_PEERCODE: {
        char *clip = SDL_GetClipboardText();
        net_add_peer_code(clip ? clip : "", c->status, sizeof c->status);
        SDL_free(clip);
        say(c->status);
        break;
    }
    case ID_NET_ADDR:
        snprintf(c->text_backup, sizeof c->text_backup, "%s", cfg->net_join);
        c->text_edit = 1;
        SDL_StartTextInput(c->video->win);
        break;
    case ID_NET_DELAY:
        cfg->net_delay = wrap(cfg->net_delay + dir, 0, 3);
        c->dirty = 1;
        break;
    case ID_NET_RESYNC:
        if (net_resync(&net) == 0)
            menu_leave(c);
        break;
    case ID_NET_LEAVE:
        net_stop();
        if (!pending_power)
            power_on(cfg->ppu_new ? PPU_MODEL_NEW : PPU_MODEL_OLD);
        SDL_SetWindowTitle(c->video->win, TITLE);
        say("left the online game");
        menu_leave(c);
        break;
    case ID_FF:
        cfg->ff_speed = wrap(cfg->ff_speed + dir, 2, 16);
        c->dirty = 1;
        break;
    default:
        break;
    }
}

static void menu_do(PlayCtx *c, MenuInput in)
{
    MenuEvent ev;
    int id, dir;
    build_page(&menu, c);
    ev = menu_input(&menu, in, &id, &dir);
    menu_apply(c, ev, id, dir);
}

/* Keyboard while the menu is open (or a key is being rebound). */
static void menu_key(PlayCtx *c, SDL_Scancode sc, SDL_Keycode key)
{
    if (c->text_edit) { /* the join address: characters come as text events */
        size_t n = strlen(c->cfg->net_join);
        if (key == SDLK_BACKSPACE && n)
            c->cfg->net_join[n - 1] = 0;
        else if (key == SDLK_ESCAPE) {
            snprintf(c->cfg->net_join, sizeof c->cfg->net_join, "%s", c->text_backup);
            c->text_edit = 0;
            SDL_StopTextInput(c->video->win);
        } else if (key == SDLK_RETURN || key == SDLK_KP_ENTER) {
            c->text_edit = 0;
            c->dirty = 1;
            SDL_StopTextInput(c->video->win);
        }
        return;
    }
    if (c->capture) {
        int k = c->capture - ID_KEY_BASE;
        if (key != SDLK_ESCAPE) {
            c->cfg->keys[k / BTN_COUNT][k % BTN_COUNT] = sc;
            c->dirty = 1;
        }
        c->capture = 0;
        return;
    }
    switch (key) {
    case SDLK_UP: case SDLK_KP_8: menu_do(c, MENU_UP); break;
    case SDLK_DOWN: case SDLK_KP_2: menu_do(c, MENU_DOWN); break;
    case SDLK_LEFT: case SDLK_KP_4: menu_do(c, MENU_LEFT); break;
    case SDLK_RIGHT: case SDLK_KP_6: menu_do(c, MENU_RIGHT); break;
    case SDLK_RETURN: case SDLK_KP_ENTER: case SDLK_SPACE: menu_do(c, MENU_ACCEPT); break;
    case SDLK_ESCAPE: case SDLK_BACKSPACE: menu_do(c, MENU_BACK); break;
    default: break;
    }
}

/* Gamepad while the menu is open: d-pad, south = accept, east = back, Guide / Start = close.
 * Capture and text-edit modes give East, Guide, and Start first refusal to cancel cleanly without saving. */
static void menu_pad(PlayCtx *c, Uint8 button)
{
    if (c->capture) {
        if (button == SDL_GAMEPAD_BUTTON_EAST || button == SDL_GAMEPAD_BUTTON_GUIDE ||
            button == SDL_GAMEPAD_BUTTON_START)
            c->capture = 0;
        return;
    }
    if (c->text_edit) {
        if (button == SDL_GAMEPAD_BUTTON_EAST || button == SDL_GAMEPAD_BUTTON_GUIDE ||
            button == SDL_GAMEPAD_BUTTON_START) {
            snprintf(c->cfg->net_join, sizeof c->cfg->net_join, "%s", c->text_backup);
            c->text_edit = 0;
            SDL_StopTextInput(c->video->win);
        }
        return;
    }
    switch (button) {
    case SDL_GAMEPAD_BUTTON_DPAD_UP: menu_do(c, MENU_UP); break;
    case SDL_GAMEPAD_BUTTON_DPAD_DOWN: menu_do(c, MENU_DOWN); break;
    case SDL_GAMEPAD_BUTTON_DPAD_LEFT: menu_do(c, MENU_LEFT); break;
    case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: menu_do(c, MENU_RIGHT); break;
    case SDL_GAMEPAD_BUTTON_SOUTH: menu_do(c, MENU_ACCEPT); break;
    case SDL_GAMEPAD_BUTTON_EAST: menu_do(c, MENU_BACK); break;
    case SDL_GAMEPAD_BUTTON_GUIDE: case SDL_GAMEPAD_BUTTON_START: menu_leave(c); break;
    default: break;
    }
}

/* The audio device can take seconds to open on a busy machine; it is opened on its own thread while the window and
 * renderer are created. */
static SDL_AudioStream *audio_opened;

static int SDLCALL open_audio_thread(void *spec)
{
    audio_opened = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, (const SDL_AudioSpec *)spec, NULL, NULL);
    if (!audio_opened)
        SDL_Log("no audio (%s); pacing by timer", SDL_GetError());
    return 0;
}

/* startup timing: one log line with the time of each stage (the window/renderer stage can take seconds while the
 * GPU is busy) */
static Uint64 stage_t0, stage_last;
static char stage_text[400];

static void stage(const char *name)
{
    Uint64 now = SDL_GetTicksNS();
    size_t n = strlen(stage_text);
    if (!stage_t0)
        stage_t0 = stage_last = now;
    if (name && n + 40 < sizeof stage_text)
        snprintf(stage_text + n, sizeof stage_text - n, "%s%s %llu ms", n ? ", " : "", name,
                 (unsigned long long)((now - stage_last) / 1000000));
    stage_last = now;
}

/* SDL_clamp is a macro that evaluates its argument more than once: never pass argv[++i] to it */
static int arg_int(const char *s, int lo, int hi)
{
    int v = atoi(s);
    return v < lo ? lo : v > hi ? hi : v;
}

static int fail_code(int code, const char *what)
{
    const char *rl = getenv("RECOMPLAUNCHER");
    fprintf(stderr, "%s\n", what);
    fflush(stderr);
    /* double-clicked: nobody sees stderr, so a box (never for tests, launcher, or RecompLauncher) */
    if (!console_has_output() && !(rl && strcmp(rl, "1") == 0))
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "btdd", what, NULL);
    return code;
}

static int fail(const char *what)
{
    return fail_code(1, what);
}

static int run_host_selftest(void)
{
    static Video v;
    static float blk[799];
    static float pad[8000];
    SDL_AudioSpec spec = {SDL_AUDIO_F32, 1, AUDIO_RATE};
    SDL_AudioStream *st = NULL;
    int fail = 0;
    int target_bytes = (int)(QUEUE_TARGET_FRAMES * AUDIO_RATE / FRAME_HZ) * (int)sizeof(float);
    int max_gentle = (int)(6 * AUDIO_RATE / FRAME_HZ) * (int)sizeof(float);

#define HOST_CHK(cond, label)                                                                                          \
    do {                                                                                                               \
        int _ok = (cond) != 0;                                                                                         \
        printf("%s: %s\n", _ok ? "ok  " : "FAIL", (label));                                                            \
        if (!_ok)                                                                                                      \
            fail = 1;                                                                                                  \
    } while (0)

    if (!SDL_Init(SDL_INIT_AUDIO)) {
        fprintf(stderr, "FAIL: SDL_Init(AUDIO): %s\n", SDL_GetError());
        return 1;
    }

    /* 1. Save-state ABI lock: host DSP & pacing must never alter Nes layout */
    HOST_CHK(nes_state_size() == 16552u && nes_state_fingerprint() == 0x86439F3Cu,
             "ABI lock: nes_state_size == 16552 B and fingerprint == 0x86439F3C");

    /* 2. P2-1: Automation/movie exclusion prevents smooth capture, allocation & blending */
    {
        Fm2 mv = {0};
        Fm2Frame dummy = {0};
        mv.frames = &dummy;
        mv.count = 1;
        pace_init(&pace, FRAME_HZ, 144.0, PRESENT_UNLOCKED, 1, 0);
        cur_fb_w = 256;
        cur_fb_h = 240;
        cur_fb_valid = 1;
        display_pixels = pixels;
        int hi = interactive_high_refresh(0, &mv, NULL, 0, 0);
        int sm = smooth_motion_active(&v, hi);
        smooth_capture_prev(sm);
        HOST_CHK(!hi && !sm && prev_pixels == NULL && smooth_pixels_cap == 0,
                 "P2-1 movie exclusion: disables high-Hz/smooth with zero history allocation");
    }

    /* 3. P2-1: Cut/reset invalidates cur_fb_valid so pre-cut pixel never appears */
    {
        pace_init(&pace, FRAME_HZ, 120.0, PRESENT_AUTO, 1, 0);
        cur_fb_w = 256;
        cur_fb_h = 240;
        cur_fb_valid = 1;
        display_pixels = pixels;
        pixels[0] = 0xFF112233u;
        smooth_reset_history();
        smooth_capture_prev(1);
        pixels[0] = 0xFFCCDDEEu;
        cur_fb_valid = 1;
        pace_note_sim_frame(&pace, 1000000000ULL);
        HOST_CHK(present_pixels_for_now(&v, 1, 1000000000ULL)[0] == 0xFFCCDDEEu && pace.smooth_frames == 0,
                 "P2-1 cut invalidation: first frame after reset displays new pixel (no stale pre-cut frame)");

        /* Positive control: subsequent interactive high-refresh frame DOES blend and increments smooth_frames */
        smooth_capture_prev(1);
        pixels[0] = 0xFF000000u;
        const uint32_t *pos = present_pixels_for_now(&v, 1, 1000000000ULL + pace.sim_period_ns / 2);
        HOST_CHK(pos == blend_pixels && pos[0] == 0xFF666F77u && pace.smooth_frames == 1,
                 "P2-1 positive control: ordinary interactive high-refresh frame blends prev->cur");
    }

    /* 4. P2-1: Dynamic 256/424 x 1x..4x framebuffer transitions blend cleanly */
    {
        uint32_t *scratch = malloc(424u * 240u * 16u * sizeof(*scratch));
        unsigned bad = 0;
        if (!scratch) {
            HOST_CHK(0, "P2-1 dynamic buffers: allocation");
        } else {
            display_pixels = scratch;
            for (int k = 0; k < 64; k++) {
                int sc = 1 + (k / 2) % 4;
                cur_fb_w = (k % 2 ? 424 : 256) * sc;
                cur_fb_h = 240 * sc;
                cur_fb_valid = 1;
                size_t n = (size_t)cur_fb_w * (size_t)cur_fb_h;
                for (size_t j = 0; j < n; j++)
                    scratch[j] = 0xFF000000u;
                smooth_capture_prev(1);
                for (size_t j = 0; j < n; j++)
                    scratch[j] = 0xFFFFFFFFu;
                const uint32_t *out = present_pixels_for_now(&v, 1, 1000000000ULL + pace.sim_period_ns / 2);
                if (out[0] != 0xFF808080u || out[n - 1] != 0xFF808080u)
                    bad++;
            }
            HOST_CHK(bad == 0 && smooth_pixels_cap == 424u * 240u * 16u,
                     "P2-1 dynamic buffers: 64 alternating 256/424 x 1x..4x midpoint blends exact");
            free(scratch);
            display_pixels = pixels;
        }
    }

    /* 5. P3: Composite bypass applies only when v.idx != NULL (1x native); HD fallback blends */
    {
        v.gpu = (Gpu *)&v;
        v.preset = GPU_PRESET_CRT_COMPOSITE;
        v.idx = pixel_idx;
        int bypass_1x = !smooth_motion_active(&v, 1);
        v.idx = NULL;
        int blend_hd = smooth_motion_active(&v, 1);
        v.gpu = NULL;
        HOST_CHK(bypass_1x && blend_hd, "P3 composite: bypasses 1x palette carrier and allows HD RGB CRT blend");
    }

    /* 6-8. P2-2 + P2-3: Real SDL3 AudioStream lifecycle (cold start, drain, overflow skip, resets) */
    audio_dsp_init(&audio_dsp, AUDIO_RATE, AUDIO_DSP_CLEAN);
    st = SDL_CreateAudioStream(&spec, &spec);
    HOST_CHK(st != NULL, "SDL_CreateAudioStream created for host lifecycle check");
    if (st) {
        float readback[16];
        for (int i = 0; i < 799; i++)
            blk[i] = 0.4f;
        memset(pad, 0, sizeof pad);
        audio_submit_block(st, blk, 799, max_gentle, target_bytes, 1);
        HOST_CHK(SDL_GetAudioStreamQueued(st) == 799 * (int)sizeof(float) &&
                     audio_dsp.stats.queue_discontinuities == 0 && audio_dsp.stats.fades_applied == 0 &&
                     audio_dsp.stats.skipped_samples == 0,
                 "P2-2 cold start: enqueues cleanly with 0 spurious discontinuities or fades");

        /* Forced drain -> 1 discontinuity + 1 fade starting at 0.0f */
        SDL_ClearAudioStream(st);
        for (int i = 0; i < 799; i++)
            blk[i] = 0.4f;
        audio_submit_block(st, blk, 799, max_gentle, target_bytes, 1);
        int got_rb = SDL_GetAudioStreamData(st, readback, (int)sizeof readback);
        HOST_CHK(got_rb == (int)sizeof readback && readback[0] == 0.0f &&
                     audio_dsp.stats.queue_discontinuities == 1 && audio_dsp.stats.fades_applied == 1,
                 "P2-2 forced drain: records 1 discontinuity, starts fade at 0.0f, counts 1 fade");

        /* High-queue overflow (> 6 frames): skips BEFORE DSP, dedupes gap, sets 1.005x rate */
        SDL_PutAudioStreamData(st, pad, (int)sizeof pad);
        int q_pre = SDL_GetAudioStreamQueued(st);
        uint64_t proc_pre = audio_dsp.stats.samples_processed;
        for (int i = 0; i < 799; i++)
            blk[i] = 0.4f;
        audio_submit_block(st, blk, 799, max_gentle, target_bytes, 1);
        audio_submit_block(st, blk, 799, max_gentle, target_bytes, 1);
        HOST_CHK(SDL_GetAudioStreamQueued(st) == q_pre && audio_dsp.stats.samples_processed == proc_pre &&
                     audio_dsp.stats.skipped_samples == 1598 && audio_dsp.stats.queue_discontinuities == 2 &&
                     audio_dsp.stats.fades_applied == 1 && SDL_GetAudioStreamFrequencyRatio(st) > 1.0f,
                 "P2-2 overflow skip: skips before DSP, counts skipped_samples, dedupes gap, nudges rate");

        /* Reset from prefilled 1.005x stream (F1 / load) -> clears queue & restores 1.000x */
        audio_reset_stream(st, 1);
        HOST_CHK(SDL_GetAudioStreamQueued(st) == 0 && SDL_GetAudioStreamFrequencyRatio(st) == 1.0f,
                 "P2-3 reset from prefilled stream: clears queue & restores 1.000x ratio");

        /* Accounting conservation: delivered (2 * 799) + skipped (2 * 799) == total submitted (4 * 799) */
        HOST_CHK(audio_dsp.stats.samples_processed == 1598 && audio_dsp.stats.skipped_samples == 1598 &&
                     audio_dsp.stats.samples_processed + audio_dsp.stats.skipped_samples == 4u * 799u,
                 "P2-2 accounting conservation: processed + skipped equals exact total submitted samples");

        /* Reset from already-empty 0.995x stream (disconnect) -> restores 1.000x, dedupes gap */
        SDL_SetAudioStreamFrequencyRatio(st, 0.995f);
        uint64_t d_pre = audio_dsp.stats.queue_discontinuities;
        audio_reset_stream(st, 1);
        HOST_CHK(SDL_GetAudioStreamQueued(st) == 0 && SDL_GetAudioStreamFrequencyRatio(st) == 1.0f &&
                     audio_dsp.stats.queue_discontinuities == d_pre,
                 "P2-3 reset from empty 0.995x stream: restores 1.000x ratio without double-counting gap");

        /* Codex R2 P3: accept -> reject -> reject -> accept via real SDL rejection (odd 799 floats on stereo input) */
        {
            SDL_AudioSpec stereo = {SDL_AUDIO_F32, 2, AUDIO_RATE};
            SDL_ClearAudioStream(st);
            audio_dsp_init(&audio_dsp, AUDIO_RATE, AUDIO_DSP_CLEAN);
            for (int i = 0; i < 799; i++)
                blk[i] = 0.25f;
            audio_submit_block(st, blk, 799, 0, 0, 0); /* accept #1 */
            SDL_SetAudioStreamFormat(st, &stereo, &spec);
            audio_submit_block(st, blk, 799, 0, 0, 0); /* reject #1 (partial frame) */
            audio_submit_block(st, blk, 799, 0, 0, 0); /* reject #2 (same continuous gap) */
            SDL_SetAudioStreamFormat(st, &spec, &spec);
            for (int i = 0; i < 799; i++)
                blk[i] = 0.25f;
            audio_submit_block(st, blk, 799, 0, 0, 0); /* accept #2 (1 delivered recovery fade) */
            HOST_CHK(SDL_GetAudioStreamQueued(st) == 2 * 799 * (int)sizeof(float) &&
                         audio_dsp.stats.samples_processed == 2u * 799u &&
                         audio_dsp.stats.skipped_samples == 2u * 799u &&
                         audio_dsp.stats.queue_discontinuities == 1 && audio_dsp.stats.fades_applied == 1,
                     "P3 SDL rejection: accept/reject/reject/accept conserves processed+skipped with 1 gap & 1 fade");
        }

        SDL_DestroyAudioStream(st);
    }

    /* 9. P1: Display mode switch & stall recovery rebase cleanly without bursts */
    {
        pace_init(&pace, FRAME_HZ, 120.0, PRESENT_AUTO, 1, 0);
        (void)pace_should_present(&pace, 0);
        int burst_99 = 0;
        for (int k = 0; k < 12; k++)
            burst_99 += pace_should_present(&pace, 99000000ULL);
        pace_configure(&pace, 144.0, PRESENT_AUTO, 1);
        pace_rebase(&pace, 100000000ULL);
        int post_rebase = pace_should_present(&pace, 100000000ULL) + pace_should_present(&pace, 100000000ULL);
        HOST_CHK(burst_99 == 1 && post_rebase == 1 && pace.target_hz == 144.0,
                 "P1 rebase & stall: 99 ms stall emits 1 present; 120->144 Hz rebase emits 1 present");
    }

    /* 10-11. RecompLauncher integration: rom_load_mem validation + partial btdd.cfg env defaults */
    {
        static uint8_t fake_rom[ROM_FILE_BYTES];
        static Rom tmp_rom;
        char tmp_sha[41];
        memset(fake_rom, 0, sizeof fake_rom);
        RomResult r_sz = rom_load_mem(fake_rom, 16, &tmp_rom, tmp_sha);
        RomResult r_hd = rom_load_mem(fake_rom, sizeof fake_rom, &tmp_rom, tmp_sha);
        memcpy(fake_rom, "NES\x1A", 4);
        fake_rom[4] = ROM_BANKS * 2;
        fake_rom[6] = 7 << 4;
        RomResult r_hs = rom_load_mem(fake_rom, sizeof fake_rom, &tmp_rom, tmp_sha);
        HOST_CHK(r_sz == ROM_ERR_SIZE && r_hd == ROM_ERR_HEADER && r_hs == ROM_ERR_HASH,
                 "RecompLauncher rom_load_mem: rejects bad size, bad iNES header, and non-USA hash");
    }
    {
        char tdir[512], tcfg[600];
        const char *tmp_base = getenv("TEMP");
        Config tc;
        FILE *tf;
        int ok_partial = 0, ok_explicit = 0;
        if (!tmp_base || !tmp_base[0])
            tmp_base = getenv("TMPDIR");
        if (!tmp_base || !tmp_base[0])
            tmp_base = "/tmp";
        snprintf(tdir, sizeof tdir, "%s/btdd_rl_hosttest_%llu", tmp_base, (unsigned long long)SDL_GetTicksNS());
        SDL_CreateDirectory(tdir);
        snprintf(tcfg, sizeof tcfg, "%s/btdd.cfg", tdir);
        tf = fopen(tcfg, "w");
        if (tf) {
            fprintf(tf, "rom = sample.nes\n");
            fclose(tf);
            config_set_dir(NULL);
            SDL_SetEnvironmentVariable(SDL_GetEnvironment(), "RECOMPLAUNCHER_DATA", tdir, true);
            SDL_SetEnvironmentVariable(SDL_GetEnvironment(), "RECOMPLAUNCHER_MODE", "bigpicture", true);
            SDL_SetEnvironmentVariable(SDL_GetEnvironment(), "RECOMPLAUNCHER_PAD", "xbox", true);
            if (config_load(&tc) == 0)
                ok_partial = (tc.fullscreen == 1 && tc.pad_layout == 1 && strcmp(tc.rom, "sample.nes") == 0);
        }
        tf = fopen(tcfg, "w");
        if (tf) {
            fprintf(tf, "rom = sample.nes\nfullscreen = 0\npad_layout = nes\n");
            fclose(tf);
            if (config_load(&tc) == 0)
                ok_explicit = (tc.fullscreen == 0 && tc.pad_layout == 0);
        }
        SDL_UnsetEnvironmentVariable(SDL_GetEnvironment(), "RECOMPLAUNCHER_DATA");
        SDL_UnsetEnvironmentVariable(SDL_GetEnvironment(), "RECOMPLAUNCHER_MODE");
        SDL_UnsetEnvironmentVariable(SDL_GetEnvironment(), "RECOMPLAUNCHER_PAD");
        remove(tcfg);
        SDL_RemovePath(tdir);
        HOST_CHK(ok_partial && ok_explicit,
                 "RecompLauncher partial btdd.cfg: applies bigpicture/xbox defaults while honoring explicit keys");
    }

    free(prev_pixels);
    prev_pixels = NULL;
    free(blend_pixels);
    blend_pixels = NULL;
    smooth_pixels_cap = 0;
    SDL_Quit();
    printf("btdd_play --selftest-host: %s\n", fail ? "FAIL" : "PASS");
#undef HOST_CHK
    return fail;
}

int main(int argc, char **argv)
{
    Config cfg;
    Video video;
    Rebind rb;
    const char *movie_path = NULL, *dump_path = NULL;
    long max_frames = -1, frame = 0, dumped = 0;
    int i, quit = 0, paused = 0, have_cfg, no_audio = 0, no_log = 0, selftest_on = 0, seen[SELFTEST_STEPS] = {0};
    int net_cli = 0; /* 1 = --host, 2 = --join, 3 = --host-loopback */
    int slot = 0, states_test = 0, st_phase = 0, st_fail = 0, rewinding = 0, ff = 0, step, steps, pads_ready = 0;
    int menu_step = 0, menu_nav_ok = 0, menu_close_ok = 0; /* --selftest-gamepad, menu part */
    static uint8_t st_ram_a[0x800], st_ram_r[0x800];
    FILE *dump = NULL;
    SDL_Joystick *vjoy = NULL, *netpad = NULL, *netdead = NULL;
    const char *window_shot = NULL;
    int window_shot_ms = 0, shot_asked = 0;
    Uint64 start_ns = SDL_GetTicksNS();
    int jukebox_start = 0;
    int netsave_test = 0, ns_step = 0; /* --selftest-netsave: save / load / transfer online (two instances) */
    uint32_t netpad_frame = UINT32_MAX;
    int netpad_test = 0, loops = 0, np_local[SELFTEST_STEPS] = {0}, np_remote[SELFTEST_STEPS] = {0};
    char hash[41], msg[1400];
    Fm2 movie = {0};
    SDL_AudioStream *audio;
    SDL_AudioSpec spec = {SDL_AUDIO_F32, 1, AUDIO_RATE};
    SDL_Gamepad *gp[2] = {NULL, NULL};
    Uint64 next_tick;
    PlayCtx ctx;
    RomResult rr;

    {   /* GUI program: print to the terminal it was started from, or a console of its own with --console */
        int want_console = 0;
        for (i = 1; i < argc; i++) {
            want_console |= !strcmp(argv[i], "--console");
            if ((!strcmp(argv[i], "--config-dir") || !strcmp(argv[i], "--data")) && i + 1 < argc)
                config_set_dir(argv[++i]);
            else if (!strncmp(argv[i], "--config-dir=", 13))
                config_set_dir(argv[i] + 13);
            else if (!strncmp(argv[i], "--data=", 7))
                config_set_dir(argv[i] + 7);
        }
        console_setup(want_console);
    }
    for (i = 1; i < argc; i++)
        if (!strcmp(argv[i], "--selftest-host"))
            return run_host_selftest();
    memset(&rb, 0, sizeof rb);
    stage(NULL);
    /* Gamepads are initialized after the first frame is on screen (see the frame loop): their init enumerates
     * DirectInput devices, 1-3 s on a busy machine, and the game's first frames are a black boot screen anyway. */
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return 1;
    }
    stage("SDL_Init");
    have_cfg = config_load(&cfg) == 0;
    for (i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--console"))
            ; /* handled above */
        else if ((!strcmp(argv[i], "--config-dir") || !strcmp(argv[i], "--data")) && i + 1 < argc)
            i++; /* handled above */
        else if (!strncmp(argv[i], "--config-dir=", 13) || !strncmp(argv[i], "--data=", 7))
            ; /* handled above */
        else if ((!strcmp(argv[i], "--rom") || !strcmp(argv[i], "--game")) && i + 1 < argc)
            snprintf(cfg.rom, sizeof cfg.rom, "%s", argv[++i]);
        else if (!strncmp(argv[i], "--rom=", 6))
            snprintf(cfg.rom, sizeof cfg.rom, "%s", argv[i] + 6);
        else if (!strncmp(argv[i], "--game=", 7))
            snprintf(cfg.rom, sizeof cfg.rom, "%s", argv[i] + 7);
        else if (!strcmp(argv[i], "--movie") && i + 1 < argc)
            movie_path = argv[++i];
        else if (!strcmp(argv[i], "--frames") && i + 1 < argc)
            max_frames = strtol(argv[++i], NULL, 10);
        else if (!strcmp(argv[i], "--ppu") && i + 1 < argc)
            cfg.ppu_new = !strcmp(argv[++i], "new");
        else if (!strcmp(argv[i], "--scale") && i + 1 < argc)
            cfg.scale = arg_int(argv[++i], 1, 10);
        else if (!strcmp(argv[i], "--selftest-gamepad"))
            selftest_on = 1;
        else if (!strcmp(argv[i], "--jukebox")) /* open on Extras: sound test (the launcher's SOUND TEST) */
            jukebox_start = 1;
        else if (!strcmp(argv[i], "--selftest-states"))
            states_test = 1;
        else if (!strcmp(argv[i], "--host")) { /* M13: host an online game (optional port) */
            net_cli = 1;
            if (i + 1 < argc && argv[i + 1][0] >= '0' && argv[i + 1][0] <= '9')
                cfg.net_port = arg_int(argv[++i], 1, 65535);
        } else if (!strcmp(argv[i], "--host-loopback")) { /* tests on one PC */
            net_cli = 3;
            if (i + 1 < argc && argv[i + 1][0] >= '0' && argv[i + 1][0] <= '9')
                cfg.net_port = arg_int(argv[++i], 1, 65535);
        } else if (!strcmp(argv[i], "--join-code") && i + 1 < argc) { /* join with a join code */
            net_cli = 4;
            snprintf(cfg.net_join, sizeof cfg.net_join, "%s", argv[++i]);
        } else if (!strcmp(argv[i], "--join") && i + 1 < argc) {
            net_cli = 2;
            snprintf(cfg.net_join, sizeof cfg.net_join, "%s", argv[++i]);
        } else if (!strcmp(argv[i], "--window-shot") && i + 2 < argc) { /* tests: save the window after MS ms */
            window_shot = argv[++i];
            window_shot_ms = arg_int(argv[++i], 0, 600000);
        } else if (!strcmp(argv[i], "--selftest-netpad")) { /* online gamepad self-test (two instances) */
            netpad_test = 1;
            if (i + 1 < argc && !strcmp(argv[i + 1], "late")) { /* dead pad at startup, live pad plugged in later */
                netpad_test = 2;
                i++;
            }
            if (max_frames < 0)
                max_frames = 330;
        } else if (!strcmp(argv[i], "--selftest-netsave")) { /* with --movie: online save states, real UDP */
            netsave_test = 1;
            if (max_frames < 0)
                max_frames = 2400;
        } else if (!strcmp(argv[i], "--net-loopback")) { /* tests: the join-code socket on 127.0.0.1 only */
            net_loopback = 1;
        } else if (!strcmp(argv[i], "--net-delay") && i + 1 < argc)
            cfg.net_delay = arg_int(argv[++i], 0, 3);
        else if (!strcmp(argv[i], "--dump-ram") && i + 1 < argc)
            dump_path = argv[++i];
        else if (!strcmp(argv[i], "--mod") && i + 1 < argc) {
            if (mods_apply_arg(argv[++i]) != 0) {
                snprintf(msg, sizeof msg, "unknown mod: %s", argv[i]);
                return fail(msg);
            }
        }
        else if (!strcmp(argv[i], "--no-audio"))
            no_audio = 1;
        else if (!strcmp(argv[i], "--audio-dsp") && i + 1 < argc) {
            const char *dm = argv[++i];
            cfg.audio_dsp = (!SDL_strcasecmp(dm, "clean") || !SDL_strcasecmp(dm, "on") || !strcmp(dm, "1"))
                                ? AUDIO_DSP_CLEAN
                                : AUDIO_DSP_OFF;
        } else if (!strcmp(argv[i], "--present-rate") && i + 1 < argc) {
            int pr = pace_mode_from_name(argv[++i]);
            if (pr >= 0)
                cfg.present_rate = pr;
        } else if (!strcmp(argv[i], "--smooth-motion"))
            cfg.smooth_motion = 1;
        else if (!strcmp(argv[i], "--no-log"))
            no_log = 1;
#ifdef BTDD_HAVE_M15
        else if (!strcmp(argv[i], "--m15"))
            use_m15 = 1;
        else if (!strcmp(argv[i], "--no-m15"))
            use_m15 = 0;
#endif
        else if (!strcmp(argv[i], "--fullscreen"))
            cfg.fullscreen = 1;
        else if (argv[i][0] != '-')
            snprintf(cfg.rom, sizeof cfg.rom, "%s", argv[i]);
        else
            return fail("usage: btdd_play [ROM] [--rom FILE | --game FILE] [--config-dir DIR | --data DIR] [--movie X.fm2] [--frames N] [--ppu old|new] "
                        "[--scale S] [--fullscreen] [--no-audio] [--dump-ram out.bin] [--mod ID[=N]] [--selftest-gamepad] "
                        "[--selftest-states] [--console] | online: [--host [PORT]] [--join IP:PORT] [--join-code CODE] "
                        "[--net-delay 0-3] [--host-loopback [PORT]] [--net-loopback] [--selftest-netpad [late]] [--window-shot PNG MS]");
    }
    if (!cfg.rom[0]) {
        const char *env_rom = getenv("BTDD_ROM");
        if (env_rom && env_rom[0])
            snprintf(cfg.rom, sizeof cfg.rom, "%s", env_rom);
    }
    if (!no_log && have_cfg)
        session_log_open(&cfg);
    if (!have_cfg)
        SDL_Log("could not read or create btdd.cfg; using defaults");
    else
        SDL_Log("settings: %s", cfg.path);
    {
        const char *rl_env = SDL_getenv("RECOMPLAUNCHER");
        int rl_mode = rl_env && strcmp(rl_env, "1") == 0;
        if (!cfg.rom[0]) {
            snprintf(msg, sizeof msg, "No ROM given. Pass the path to your Battletoads-Double Dragon (USA).nes "
                                      "on the command line or set rom = ... in\n%s", cfg.path);
            return fail_code(rl_mode ? 20 : 1, msg);
        }
        rr = load_rom_or_zip(cfg.rom, &rom, hash);
        if (rr != ROM_OK) {
            snprintf(msg, sizeof msg, "%s:\n%s", cfg.rom, rom_result_text(rr));
            return fail_code(rl_mode ? 21 : 1, msg);
        }
    }
    if (movie_path) {
        if (fm2_load(movie_path, &movie, msg, sizeof msg) != 0)
            return fail(msg);
        if (movie.new_ppu)
            cfg.ppu_new = 1;
    }
    mods_finish_options();
    load_palette(cfg.palette);
    load_hdpack(&cfg);
    screen_set_no_sprite_limit(mods_display_flags() & MODS_DISPLAY_NO_SPRITE_LIMIT);
    screen_set_lag_sprite_fix(mods_display_flags() & MODS_DISPLAY_LAG_SPRITES);
    {
        char list[120];
        SDL_Log("mods: %s", mods_describe(list, sizeof list));
    }

    stage("config+rom");
    {
        /* the audio device opens on its own thread while the window and renderer are created */
        SDL_Thread *t = no_audio ? NULL : SDL_CreateThread(open_audio_thread, "btdd audio open", &spec);
        if (video_open(&video, TITLE, cfg.scale, cfg.aspect, cfg.fullscreen, cfg.filter, cfg.scanlines,
                       cfg.renderer, cfg.gpu, cfg.shader) != 0) {
            if (t)
                SDL_WaitThread(t, NULL);
            if (audio_opened)
                SDL_DestroyAudioStream(audio_opened);
            snprintf(msg, sizeof msg, "cannot open the window: %s", SDL_GetError());
            return fail(msg);
        }
        apply_look(&video, &cfg);
        if (mods_display_flags() & MODS_DISPLAY_WIDESCREEN)
            video_set_width(&video, WIDE_W);
        if (!cfg.fullscreen)
            window_size(&video, &cfg);
        stage("window+renderer");
        if (t)
            SDL_WaitThread(t, NULL);
        else if (!no_audio)
            open_audio_thread(&spec); /* no thread: open it here */
    }
    audio = audio_opened;
    if (audio) {
        SDL_SetAudioStreamGain(audio, cfg.volume);
        /* Keep device paused until gamepad init finishes and initial frames are pre-queued (no intro crackle). */
    } else if (no_audio) {
        SDL_Log("no audio (--no-audio); pacing by timer");
    }
    if (netpad_test)
        SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1"); /* test windows are usually not focused */
    if (selftest_on) {
        if (!SDL_InitSubSystem(SDL_INIT_GAMEPAD))
            return fail("cannot initialize gamepads");
        pads_ready = 1;
        /* the test window is usually not focused; SDL drops pad input for unfocused apps otherwise */
        SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
        vjoy = make_virtual_pad();
        if (!vjoy)
            return fail("cannot create the virtual gamepad");
        max_frames = 450;
    }
    stage("audio");
    if (pads_ready)
        open_gamepads(gp);
    if (vjoy) { /* the self-test pad is player 1 even if real pads are connected */
        if (gp[0])
            SDL_CloseGamepad(gp[0]);
        gp[0] = SDL_OpenGamepad(SDL_GetJoystickID(vjoy));
        SDL_Log("self-test pad: %s", gp[0] ? SDL_GetGamepadName(gp[0]) : SDL_GetError());
    }

    if (states_test && !movie.frames)
        return fail("--selftest-states needs --movie");
    if (dump_path && !(dump = fopen(dump_path, "wb")))
        return fail("cannot write the --dump-ram file");
    states_setup(&cfg, hash);
    if (states_test || netsave_test) { /* never touch the user's slots: <folder>\states-selftest\<sha1> */
        char *p = strstr(states_dir, "states/");
        if (p) {
            char tail[64];
            snprintf(tail, sizeof tail, "%s", p + 7);
            snprintf(p, sizeof states_dir - (size_t)(p - states_dir), "states-selftest/%s", tail);
        }
        if (cfg.rewind_seconds < 10)
            cfg.rewind_seconds = 10;
    }
    rewind_setup(&cfg);
    current_audio_tone = cfg.audio_tone;
    audio_dsp_init(&audio_dsp, AUDIO_RATE, cfg.audio_dsp);
    pace_init(&pace, FRAME_HZ, query_display_hz(video.win), cfg.present_rate, cfg.smooth_motion, SDL_GetTicksNS());
    power_on(cfg.ppu_new ? PPU_MODEL_NEW : PPU_MODEL_OLD);
#ifdef BTDD_HAVE_M15
    if (use_m15)
        SDL_Log("M15 exact dispatch active (%d/%d routines linked, reviewed paths only)", m15_routine_count(), m15_total_routines());
    else
        SDL_Log("M15 native C engine disabled (--no-m15); using reference interpreter");
#endif
    rewind_record(0);
    net_audio = audio;
    if (jukebox_start)
        menu_open(&menu, PG_EXTRAS);
    if (net_cli) {
        if (net_start(net_cli == 1 ? 1 : net_cli == 3 ? 2 : net_cli == 4 ? 3 : 0, cfg.net_join, &cfg, hash, msg,
                      sizeof msg) != 0)
            return fail(msg);
        net_dump = dump;
        say(msg);
        if (netsave_test) { /* host: slot 8 = the power-on state, saved "offline"; guest: no online copies yet */
            char path[1200];
            if (net.local == 0)
                slot_save(8, 0, hash, msg, sizeof msg);
            for (i = 7; i <= 8 && net.local == 1; i++) {
                snprintf(path, sizeof path, "%s/online/slot%d.state", states_dir, (int)i);
                remove(path);
            }
        }
    }
    stage("gamepads+console");
    SDL_Log("startup: %s; total %llu ms", stage_text, (unsigned long long)((SDL_GetTicksNS() - stage_t0) / 1000000));
    next_tick = SDL_GetTicksNS();
    memset(&ctx, 0, sizeof ctx);
    ctx.cfg = &cfg;
    ctx.video = &video;
    ctx.audio = audio;
    ctx.gp = gp;
    ctx.rb = &rb;
    ctx.slot = &slot;
    ctx.quit = &quit;
    ctx.frame = &frame;
    ctx.hash = hash;
    ctx.have_cfg = have_cfg;
    {
        int audio_paused = 1, minimized = 0, audio_was_empty = 0, was_held = 0;
        uint64_t audio_queue_empty = 0;
        int menu_stick_x = 0, menu_stick_y = 0;
        Uint64 menu_stick_x_ns = 0, menu_stick_y_ns = 0;
        memset(pad_arb, 0, sizeof pad_arb);

    while (!quit) {
        SDL_Event ev;
        net_background(menu.open && menu.page == PG_NET);
        if (!pads_ready && loops++ > 0) { /* the first frame is on screen (every path, online too): now the slow
                                            * gamepad init (see SDL_Init above) */
            Uint64 t = SDL_GetTicksNS();
            if (!SDL_InitSubSystem(SDL_INIT_GAMEPAD))
                SDL_Log("gamepad init: %s", SDL_GetError());
            pads_ready = 1;
            open_gamepads(gp);
            if (netpad_test == 1 && (netpad = make_virtual_pad()) != NULL) /* plugged in at startup */
                open_gamepads(gp);
            if (netpad_test == 2 && (netdead = make_virtual_pad()) != NULL) /* a second device that never sends input */
                open_gamepads(gp);
            SDL_Log("gamepads ready after %llu ms", (unsigned long long)((SDL_GetTicksNS() - t) / 1000000));
        }
        int run_frame, hold = paused || rb.active || menu.open || (minimized && !net_on && !movie.frames && !states_test && !vjoy);
        const char *lines[4];
        /* Update virtual hardware before event processing and arbitration, just like a real pad. */
        if (netpad_test && net_on && net.state == NET_RUNNING) {
            uint32_t f = net.have[net.local];
            if (netpad_test == 2 && !netpad && f >= 60)
                netpad = make_virtual_pad();
            if (netpad && f != netpad_frame) {
                netpad_frame = f;
                for (int k = 0; k < SELFTEST_STEPS; ++k) {
                    uint32_t first = NETPAD_START + 30u * (unsigned)k;
                    SDL_SetJoystickVirtualButton(netpad, selftest[k].button, f >= first && f < first + 8);
                }
                SDL_UpdateJoysticks();
                /* Two complete taps before the next poll must survive as two rising edges. */
                if (cfg.pad_hold_start_ms > 0 && f == NETPAD_START + 16) {
                    for (int edge = 0; edge < 4; ++edge) {
                        SDL_SetJoystickVirtualButton(netpad, SDL_GAMEPAD_BUTTON_START, !(edge & 1));
                        SDL_UpdateJoysticks();
                    }
                }
            }
        }
        while (SDL_PollEvent(&ev)) {
            switch (ev.type) {
            case SDL_EVENT_QUIT:
                quit = 1;
                break;
            case SDL_EVENT_WINDOW_MINIMIZED:
                minimized = 1;
                menu_stick_x = menu_stick_y = 0;
                menu_stick_x_ns = menu_stick_y_ns = 0;
                break;
            case SDL_EVENT_WINDOW_FOCUS_LOST:
                menu_stick_x = menu_stick_y = 0;
                menu_stick_x_ns = menu_stick_y_ns = 0;
                pad_arb_reset_for_menu(gp);
                break;
            case SDL_EVENT_WINDOW_RESTORED:
                minimized = 0;
                next_tick = SDL_GetTicksNS();
                pace_rebase(&pace, next_tick);
                break;
            case SDL_EVENT_WINDOW_DISPLAY_CHANGED:
                pace_configure(&pace, query_display_hz(video.win), cfg.present_rate, cfg.smooth_motion);
                pace_rebase(&pace, SDL_GetTicksNS());
                break;
            case SDL_EVENT_DISPLAY_CURRENT_MODE_CHANGED:
                if (ev.display.displayID == SDL_GetDisplayForWindow(video.win)) {
                    pace_configure(&pace, query_display_hz(video.win), cfg.present_rate, cfg.smooth_motion);
                    pace_rebase(&pace, SDL_GetTicksNS());
                }
                break;
            case SDL_EVENT_GAMEPAD_ADDED:
            case SDL_EVENT_GAMEPAD_REMOVED:
                SDL_Log("gamepad %s: %s", ev.type == SDL_EVENT_GAMEPAD_ADDED ? "plugged in" : "removed",
                        ev.type == SDL_EVENT_GAMEPAD_ADDED ? SDL_GetGamepadNameForID(ev.gdevice.which) : "");
                if (ev.type == SDL_EVENT_GAMEPAD_REMOVED) {
                    if (ctx.capture)
                        ctx.capture = 0;
                    if (ctx.text_edit) {
                        snprintf(cfg.net_join, sizeof cfg.net_join, "%s", ctx.text_backup);
                        ctx.text_edit = 0;
                        SDL_StopTextInput(video.win);
                    }
                    if (rb.active) {
                        memcpy(cfg.keys, rb.backup, sizeof rb.backup);
                        rb.active = 0;
                        say("key setup cancelled");
                    }
                    menu_stick_x = menu_stick_y = 0;
                    menu_stick_x_ns = menu_stick_y_ns = 0;
                }
                if (!vjoy) {
                    pads_online = net_on;
                    open_gamepads(gp);
                    pad_arb_reset_for_menu(gp);
                    if (ev.type == SDL_EVENT_GAMEPAD_ADDED)
                        say("gamepad connected");
                }
                break;
            case SDL_EVENT_GAMEPAD_BUTTON_UP:
            case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
                if (ev.gbutton.button == SDL_GAMEPAD_BUTTON_START && net_on && !vjoy && !movie.frames &&
                    !hold && !menu.open && !rb.active && cfg.pad_hold_start_ms > 0 &&
                    online_start_edge(gp, &ev.gbutton, cfg.pad_hold_start_ms)) {
                    menu_open(&menu, PG_MAIN);
                    pad_arb_reset_for_menu(gp);
                }
                if (ev.type == SDL_EVENT_GAMEPAD_BUTTON_UP)
                    break;
                if (menu.open) {
                    menu_pad(&ctx, ev.gbutton.button);
                    if (!menu.open) {
                        menu_stick_x = menu_stick_y = 0;
                        menu_stick_x_ns = menu_stick_y_ns = 0;
                    }
                } else if (rb.active) {
                    if (ev.gbutton.button == SDL_GAMEPAD_BUTTON_EAST ||
                        ev.gbutton.button == SDL_GAMEPAD_BUTTON_GUIDE ||
                        ev.gbutton.button == SDL_GAMEPAD_BUTTON_START) {
                        memcpy(cfg.keys, rb.backup, sizeof rb.backup);
                        rb.active = 0;
                        pad_arb_reset_for_menu(gp);
                        say("key setup cancelled");
                    }
                } else { /* Guide, symmetric Back+Start, or same-pad L1+R1 (handheld shortcut): settings */
                    SDL_Gamepad *pad = SDL_GetGamepadFromID(ev.gbutton.which);
                    int l1r1 = cfg.pad_handheld_shortcuts && pad &&
                               ((ev.gbutton.button == SDL_GAMEPAD_BUTTON_LEFT_SHOULDER &&
                                 SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER)) ||
                                (ev.gbutton.button == SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER &&
                                 SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER)));
                    int back_start = pad &&
                                     ((ev.gbutton.button == SDL_GAMEPAD_BUTTON_START &&
                                       SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_BACK)) ||
                                      (ev.gbutton.button == SDL_GAMEPAD_BUTTON_BACK &&
                                       SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_START)));
                    if (ev.gbutton.button == SDL_GAMEPAD_BUTTON_GUIDE || l1r1 || back_start) {
                        menu_open(&menu, PG_MAIN);
                        menu_stick_x = menu_stick_y = 0;
                        menu_stick_x_ns = menu_stick_y_ns = 0;
                        pad_arb_reset_for_menu(gp);
                    }
                }
                break;
            case SDL_EVENT_GAMEPAD_AXIS_MOTION:
                if (menu.open && !ctx.capture && !ctx.text_edit) {
                    Uint64 now_ns = SDL_GetTicksNS();
                    if (ev.gaxis.axis == SDL_GAMEPAD_AXIS_LEFTX) {
                        int d = menu_stick_x;
                        if (ev.gaxis.value > 20000) d = 1;
                        else if (ev.gaxis.value < -20000) d = -1;
                        else if (ev.gaxis.value > -10000 && ev.gaxis.value < 10000) d = 0;
                        if (d != menu_stick_x) {
                            menu_stick_x = d;
                            menu_stick_x_ns = now_ns + 350000000ULL;
                            if (d)
                                menu_do(&ctx, d > 0 ? MENU_RIGHT : MENU_LEFT);
                        }
                    } else if (ev.gaxis.axis == SDL_GAMEPAD_AXIS_LEFTY) {
                        int d = menu_stick_y;
                        if (ev.gaxis.value > 20000) d = 1;
                        else if (ev.gaxis.value < -20000) d = -1;
                        else if (ev.gaxis.value > -10000 && ev.gaxis.value < 10000) d = 0;
                        if (d != menu_stick_y) {
                            menu_stick_y = d;
                            menu_stick_y_ns = now_ns + 350000000ULL;
                            if (d)
                                menu_do(&ctx, d > 0 ? MENU_DOWN : MENU_UP);
                        }
                    }
                }
                break;
            case SDL_EVENT_TEXT_INPUT:
                if (menu.open && ctx.text_edit) { /* join address: digits, letters, dot, colon, dash */
                    const char *t = ev.text.text;
                    size_t n = strlen(cfg.net_join);
                    for (; *t && n + 1 < sizeof cfg.net_join; t++)
                        if ((*t >= '0' && *t <= '9') || (*t >= 'a' && *t <= 'z') || (*t >= 'A' && *t <= 'Z') ||
                            *t == '.' || *t == ':' || *t == '-') {
                            cfg.net_join[n++] = *t;
                            cfg.net_join[n] = 0;
                        }
                }
                break;
            case SDL_EVENT_KEY_DOWN:
                if (menu.open) { /* the settings menu takes the keyboard (repeats too, for scrolling) */
                    menu_key(&ctx, ev.key.scancode, ev.key.key);
                    break;
                }
                if (ev.key.repeat || rebind_key(&rb, &cfg, ev.key.scancode))
                    break;
                if (ev.key.key == SDLK_ESCAPE) {
                    menu_open(&menu, PG_MAIN); /* settings; Quit is in there */
                } else if (ev.key.key == SDLK_P) {
                    if (net_on) {
                        say("Pause is off during online play; use Start");
                    } else {
                        paused = !paused;
                        SDL_SetWindowTitle(video.win, paused ? TITLE " (paused)" : TITLE);
                    }
                } else if (ev.key.key == SDLK_F1) {
                    if (net_on) {
                        say("Reset is off during online play");
                    } else if (ev.key.mod & SDL_KMOD_CTRL) {
                        power_on(nes.ppu.model);
                        say("power cycle");
                    } else {
                        soft_reset();
                        say("reset");
                    }
                } else if (ev.key.key == SDLK_F11 ||
                           (ev.key.key == SDLK_RETURN && (ev.key.mod & SDL_KMOD_ALT))) {
                    cfg.fullscreen = !cfg.fullscreen;
                    SDL_SetWindowFullscreen(video.win, cfg.fullscreen);
                    if (!cfg.fullscreen)
                        window_size(&video, &cfg);
                    pace_configure(&pace, query_display_hz(video.win), cfg.present_rate, cfg.smooth_motion);
                    pace_rebase(&pace, SDL_GetTicksNS());
                    if (have_cfg)
                        config_save(&cfg);
                } else if (ev.key.key == SDLK_F2) { /* aspect: 8:7, stretch, square, 4:3 */
                    cfg.aspect = (cfg.aspect + 1) % ASPECT_COUNT;
                    apply_look(&video, &cfg);
                    window_size(&video, &cfg);
                    if (have_cfg)
                        config_save(&cfg);
                    snprintf(msg, sizeof msg, "aspect: %s", aspect_name(cfg.aspect));
                    say(msg);
                } else if (ev.key.key == SDLK_F3 && video.gpu) { /* GPU path: cycle the shader presets */
                    video.preset = cfg.shader = (cfg.shader + 1) % GPU_PRESET_COUNT;
                    if (have_cfg)
                        config_save(&cfg);
                    snprintf(msg, sizeof msg, "shader: %s", gpu_preset_names[cfg.shader]);
                    say(msg);
                } else if (ev.key.key == SDLK_F3) {
                    video.filter = cfg.filter = (cfg.filter + 1) % FILTER_COUNT;
                    if (have_cfg)
                        config_save(&cfg);
                    snprintf(msg, sizeof msg, "filter: %s", video_filter_names[cfg.filter]);
                    say(msg);
                } else if (ev.key.key == SDLK_F4) {
                    video.scanlines = cfg.scanlines = !cfg.scanlines;
                    if (have_cfg)
                        config_save(&cfg);
                    say(cfg.scanlines ? "scanlines on" : "scanlines off");
                } else if (ev.key.key == SDLK_F5) {
                    rb.active = 1;
                    rb.step = 0;
                    memcpy(rb.backup, cfg.keys, sizeof rb.backup);
                } else if (ev.key.key == SDLK_F8) {
                    toggle_mod("nolimit", &cfg, have_cfg);
                } else if (ev.key.key == SDLK_F9) {
                    if (net_on)
                        say("Gameplay mods cannot be changed during online play");
                    else
                        toggle_mod("lives", &cfg, have_cfg);
                } else if (ev.key.key == SDLK_F10 && !mods_shelved(mods_find("widescreen"))) {
                    toggle_mod("widescreen", &cfg, have_cfg); /* shelved for players (M9): developers only */
                } else if (ev.key.key == SDLK_F12) {
                    save_screenshot(&cfg);
                } else if (net_on && (ev.key.key == SDLK_F6 || ev.key.key == SDLK_F7) &&
                           !(ev.key.mod & SDL_KMOD_SHIFT)) {
                    net_state_key(ev.key.key == SDLK_F7, slot);
                } else if (net_on && (ev.key.key == SDLK_BACKSPACE || ev.key.key == SDLK_TAB) &&
                           !key_is_bound(&cfg, ev.key.scancode)) {
                    say(ev.key.key == SDLK_TAB ? "Fast forward is off during online play" : NET_NO_REWIND);
                } else if (ev.key.key == SDLK_F6 || ev.key.key == SDLK_F7) { /* online: only Shift (slot) gets here */
                    int is_f6 = ev.key.key == SDLK_F6;
                    if (ev.key.mod & SDL_KMOD_SHIFT) { /* Shift+F6 / Shift+F7: previous / next slot */
                        slot = (slot + (is_f6 ? 9 : 1)) % 10;
                        slot_describe(slot, msg, sizeof msg);
                    } else if (is_f6) {
                        slot_save(slot, frame, hash, msg, sizeof msg);
                    } else if (slot_load(slot, &frame, hash, msg, sizeof msg)) {
                        rewind_record(frame);
                        smooth_reset_history();
                        audio_reset_stream(audio, 1);
                    }
                    say(msg);
                } else if (ev.key.key >= SDLK_0 && ev.key.key <= SDLK_9 && !(ev.key.mod & SDL_KMOD_ALT) &&
                           !key_is_bound(&cfg, ev.key.scancode)) {
                    slot = (int)(ev.key.key - SDLK_0);
                    slot_describe(slot, msg, sizeof msg);
                    say(msg);
                }
                break;
            default:
                break;
            }
        }
        if (net_on && paused) {
            paused = 0;
            SDL_SetWindowTitle(video.win, TITLE);
        }
        /* Re-evaluate hold after processing events so menu opens take effect on this frame */
        hold = paused || rb.active || menu.open || (minimized && !net_on && !movie.frames && !states_test && !vjoy);
        if (!menu.open) {
            menu_stick_x = menu_stick_y = 0;
            menu_stick_x_ns = menu_stick_y_ns = 0;
        }
        if (hold || menu.open) { /* paused, redefining keys or in the settings: keep drawing the last picture with the overlay */
            pad_arb_reset_for_menu(gp);
            if (menu.open && !ctx.capture && !ctx.text_edit) {
                Uint64 now_ns = SDL_GetTicksNS();
                if (menu_stick_y && now_ns >= menu_stick_y_ns) {
                    menu_do(&ctx, menu_stick_y > 0 ? MENU_DOWN : MENU_UP);
                    menu_stick_y_ns = now_ns + 120000000ULL;
                }
                if (menu_stick_x && now_ns >= menu_stick_x_ns) {
                    menu_do(&ctx, menu_stick_x > 0 ? MENU_RIGHT : MENU_LEFT);
                    menu_stick_x_ns = now_ns + 120000000ULL;
                }
            }
            if (menu.open && menu.page == PG_EXTRAS && jb_playing) {
                if (audio && audio_paused) {
                    SDL_ResumeAudioStreamDevice(audio);
                    audio_paused = 0;
                }
                jb_feed(audio); /* sound test */
            } else {
                jb_stop(audio);
                if (audio && !audio_paused) {
                    SDL_PauseAudioStreamDevice(audio);
                    audio_paused = 1;
                }
                if (audio)
                    audio_reset_stream(audio, 1);
            }
            was_held = 1;
            if (net_on) { /* online: keep talking so the other player does not see a dropped connection */
                net_conn_tick(&cfg);
                net_idle(&net);
            }
            if (menu.open) {
                if (vjoy) { /* --selftest-gamepad, menu part: release Guide, d-pad down, then East (back = close) */
                    menu_step++;
                    SDL_SetJoystickVirtualButton(vjoy, SDL_GAMEPAD_BUTTON_GUIDE, 0);
                    SDL_SetJoystickVirtualButton(vjoy, SDL_GAMEPAD_BUTTON_DPAD_DOWN, menu_step >= 3 && menu_step < 6);
                    if (menu_step == 9)
                        menu_nav_ok = menu.page == PG_MAIN && menu.cursor[PG_MAIN] == 1;
                    SDL_SetJoystickVirtualButton(vjoy, SDL_GAMEPAD_BUTTON_EAST, menu_step >= 9 && menu_step < 12);
                    SDL_UpdateJoysticks();
                }
                build_page(&menu, &ctx);
                video_present_menu(&video, display_pixels, menu.lines, menu_render(&menu));
                if (window_shot && SDL_GetTicksNS() - start_ns > (Uint64)window_shot_ms * 1000000u) { /* tests */
                    if (!shot_asked) {
                        video_request_shot(window_shot);
                        shot_asked = 1;
                    } else if (!video_shot_pending())
                        quit = 1;
                }
            } else {
                video_present(&video, display_pixels, lines, overlay(&rb, &cfg, paused, lines));
            }
            next_tick = SDL_GetTicksNS();
            SDL_Delay(15);
            continue;
        }
        {
            const bool *keys = SDL_GetKeyboardState(NULL);
            int was_rewinding = rewinding, was_ff = ff;
            int pad_l1 = 0, pad_r1 = 0, opened_menu = 0, pi;
            Uint64 now_ns = SDL_GetTicksNS();
            int hold_start_en = (!vjoy && !movie.frames && !rb.active && cfg.pad_hold_start_ms > 0);
            int sh_en = (!net_on && !states_test && !vjoy && !netpad && cfg.pad_handheld_shortcuts);

            /* Per-pad Start buffering (zero pause leak on hold) & 50ms same-pad L1/R1 chord grace period */
            for (pi = 0; pi < MAX_TOTAL_PADS; pi++) {
                SDL_Gamepad *g = pad_slot(gp, pi);
                PadArb *a = &pad_arb[pi];
                if (!g) {
                    memset(a, 0, sizeof *a);
                    continue;
                }
                if (hold_start_en) {
                    int s = net_on ? a->start_down : SDL_GetGamepadButton(g, SDL_GAMEPAD_BUTTON_START);
                    if (s) {
                        if (!a->start_down) {
                            a->start_down = 1;
                            a->start_down_ns = now_ns;
                            a->start_hold_consumed = 0;
                        } else if (!a->start_hold_consumed && a->start_down_ns && now_ns >= a->start_down_ns) {
                            Uint64 held_ms = (now_ns - a->start_down_ns) / 1000000ULL;
                            if (held_ms >= (Uint64)cfg.pad_hold_start_ms) {
                                a->start_hold_consumed = 1;
                                menu_open(&menu, PG_MAIN);
                                pad_arb_reset_for_menu(gp);
                                opened_menu = 1;
                                break;
                            } else if (held_ms >= 350ULL) {
                                say("Hold Start for menu...");
                            }
                        }
                    } else {
                        if (!net_on && a->start_down && !a->start_hold_consumed)
                            a->start_tap_emit = 1; /* short tap: emit 1 clean Start frame on release */
                        a->start_down = 0;
                        a->start_down_ns = 0;
                        a->start_hold_consumed = 0;
                    }
                } else {
                    a->start_down = 0;
                    a->start_down_ns = 0;
                    a->start_hold_consumed = 0;
                    a->start_tap_emit = 0;
                }
                if (sh_en) {
                    int l1 = SDL_GetGamepadButton(g, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER);
                    int r1 = SDL_GetGamepadButton(g, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER);
                    if (l1 && r1) {
                        if (!a->lr_chord_consumed) {
                            a->lr_chord_consumed = 1;
                            menu_open(&menu, PG_MAIN);
                            pad_arb_reset_for_menu(gp);
                            opened_menu = 1;
                            break;
                        }
                    } else if (!l1 && !r1) {
                        a->lr_chord_consumed = 0;
                        a->l1_down_ns = 0;
                        a->r1_down_ns = 0;
                    } else if (!a->lr_chord_consumed) {
                        if (l1) {
                            a->r1_down_ns = 0;
                            if (!a->l1_down_ns)
                                a->l1_down_ns = now_ns;
                            else if (now_ns - a->l1_down_ns >= 50000000ULL)
                                pad_l1 = 1;
                        } else {
                            a->l1_down_ns = 0;
                            if (!a->r1_down_ns)
                                a->r1_down_ns = now_ns;
                            else if (now_ns - a->r1_down_ns >= 50000000ULL)
                                pad_r1 = 1;
                        }
                    }
                }
            }
            if (opened_menu)
                continue;
            rewinding = !states_test && rw_on &&
                        ((keys[SDL_SCANCODE_BACKSPACE] && !key_is_bound(&cfg, SDL_SCANCODE_BACKSPACE)) || pad_l1);
            ff = !states_test && ((keys[SDL_SCANCODE_TAB] && !key_is_bound(&cfg, SDL_SCANCODE_TAB)) || pad_r1);
            if (was_held) {
                was_held = 0;
                pace_rebase(&pace, now_ns);
                smooth_reset_history();
            }
            if (rewinding != was_rewinding) {
                SDL_Log("rewind %s at frame %ld", rewinding ? "start" : "stop", frame);
                if (!rewinding) {
                    pace_rebase(&pace, now_ns);
                    smooth_reset_history();
                }
            }
            if (ff != was_ff)
                SDL_Log("fast forward %s at frame %ld", ff ? "start" : "stop", frame);
        }

        if (net_on) { /* online: one session tick per 60 Hz display frame (not paced by the audio queue) */
            Uint64 now = SDL_GetTicksNS();
            int hi_hz = interactive_high_refresh(states_test, &movie, vjoy, netpad_test, netsave_test);
            int smooth_en = smooth_motion_active(&video, hi_hz);
            char st[160];
            if (audio && audio_paused && pads_ready) {
                SDL_ResumeAudioStreamDevice(audio);
                audio_paused = 0;
            }
            if (now < next_tick) {
                if (hi_hz && frame > 0 && pace_should_present(&pace, now))
                    video_present(&video, present_pixels_for_now(&video, smooth_en, now), lines,
                                  overlay(&rb, &cfg, 0, lines));
                {
                    Uint64 sl = hi_hz ? pace_sleep_ns(&pace, SDL_GetTicksNS(), next_tick) : 1000000ULL;
                    if (sl > 0)
                        SDL_DelayPrecise(sl);
                }
                continue;
            }
            next_tick = (now - next_tick > 100000000u) ? now : next_tick + (Uint64)(1e9 / FRAME_HZ);
            net_conn_tick(&cfg);
            {
                int l = net.local;
                int buffered = !vjoy && !rb.active && cfg.pad_hold_start_ms > 0;
                uint8_t pad = movie.frames
                                  ? (net.have[l] < (uint32_t)movie.count ? movie.frames[net.have[l]].pad[l] : 0)
                                  : read_local_online(&cfg, gp, buffered);
                if (net_tick(&net, pad))
                    frame = (long)net.frame;
                if (netpad) {
                    netpad_check(&net, l, buffered, np_local);
                    netpad_check(&net, !l, buffered, np_remote);
                }
                if (netsave_test && net.state == NET_RUNNING) { /* host saves 7 at 600; guest loads 7 at 1200; host
                                                                  * loads its offline 8 (transferred) at 1800 */
                    if (ns_step == 0 && l == 0 && net.reported >= 600 && net_request_save(&net, 7) == 0)
                        ns_step = 1;
                    else if (ns_step == 0 && l == 1 && net.reported >= 1200 && net_request_load(&net, 7) == 0)
                        ns_step = 2;
                    else if (ns_step == 1 && l == 0 && net.reported >= 1800 && net_request_load(&net, 8) == 0)
                        ns_step = 2;
                }
            }
            if (net.state == NET_HANDSHAKE && cfg.lobby_music && audio) { /* lobby music: the sandboxed driver */
                if (!jb_ready)
                    jb_ready = jukebox_init(&jbox, &rom, AUDIO_RATE) == 0;
                if (jb_ready && (!jb_playing || jbox.song != cfg.lobby_music)) {
                    jukebox_stop(&jbox);
                    jukebox_play_song(&jbox, cfg.lobby_music);
                    jb_playing = 1;
                }
                jb_feed(audio);
            } else if (jb_playing) {
                jb_stop(audio); /* player 2 is here: the game's own sound from now on */
            }
            if (audio && SDL_GetAudioStreamQueued(audio) > (int)(16 * AUDIO_RATE / FRAME_HZ) * (int)sizeof(float))
                audio_reset_stream(audio, 1); /* extreme safety valve only; normal drift is paced gently in net_frame */
            if (net.state == NET_DESYNC && net.stats.desync_frame >= 0 && net.stats.desync_frame != net_logged_desync) {
                char path[1200], *slash;
                net_logged_desync = net.stats.desync_frame;
                snprintf(path, sizeof path, "%s", cfg.path);
                slash = last_separator(path);
                if (slash) {
                    snprintf(slash + 1, sizeof path - (size_t)(slash + 1 - path), "netplay");
                    SDL_CreateDirectory(path);
                    snprintf(path + strlen(path), sizeof path - strlen(path), "/desync_f%d_p%d.state",
                             net.stats.desync_frame, net.local + 1);
                    nes_state_save(&nes, (uint64_t)net.frame, hash, path);
                    SDL_Log("netplay: desync at frame %d, our state saved to %s%s", net.stats.desync_frame, path,
                            net.local == 0 ? " (Resync is in the settings menu)" : "");
                }
            }
            if (strcmp(net.message, net_last_msg)) {
                snprintf(net_last_msg, sizeof net_last_msg, "%s", net.message);
                say(net.message);
            }
            if (net.state != NET_RUNNING) /* keep the state on screen, not just for 2.5 s */
                say(net_state_line(msg, sizeof msg));
            else if (net_loading(&net)) /* stopped at a load: "Loading slot N... waiting for player 2" */
                say(net.message);
            if ((frame % 60) == 0) {
                snprintf(st, sizeof st, TITLE " - online: %s", net_status(&net, msg, sizeof msg));
                SDL_SetWindowTitle(video.win, st);
            }
            if ((movie.frames && (long)net.reported >= movie.count) || (max_frames >= 0 && (long)net.reported >= max_frames) ||
                ((netsave_test || netpad_test) && net.state == NET_GONE)) /* the self-test's other instance finished first */
                quit = 1;
            smooth_capture_prev(smooth_en);
            make_picture(&video, &cfg);
            smooth_en = smooth_motion_active(&video, hi_hz);
            {
                Uint64 pnow = SDL_GetTicksNS();
                pace_note_sim_frame(&pace, pnow);
                net_card_update();
                if (!hi_hz) {
                    pace.present_frames++;
                    video_present(&video, display_pixels, lines, overlay(&rb, &cfg, 0, lines));
                } else if (pace_should_present(&pace, pnow)) {
                    video_present(&video, present_pixels_for_now(&video, smooth_en, pnow), lines,
                                  overlay(&rb, &cfg, 0, lines));
                }
            }
            if (window_shot && SDL_GetTicksNS() - start_ns > (Uint64)window_shot_ms * 1000000u) {
                if (!shot_asked) {
                    video_request_shot(window_shot);
                    shot_asked = 1;
                } else if (!video_shot_pending())
                    quit = 1;
            }
            continue;
        }

        if (rewinding) { /* one step back per frame period, sound muted */
            Uint64 now = SDL_GetTicksNS();
            if (audio)
                audio_reset_stream(audio, 1);
            smooth_reset_history();
            if (now < next_tick) {
                SDL_DelayPrecise(1000000);
                continue;
            }
            next_tick = (now - next_tick > 100000000u) ? now : next_tick + (Uint64)(1e9 / FRAME_HZ);
            if (rewind_pop(&rw, rw_blob)) {
                frame = blob_restore(rw_blob);
                say("<< rewind");
            } else {
                say("<< rewind: start of the history");
            }
            make_picture(&video, &cfg);
            video_present(&video, display_pixels, lines, overlay(&rb, &cfg, 0, lines));
            continue;
        }

        /* pacing: keep about QUEUE_TARGET_FRAMES of audio queued (fast-forward: ff_speed frames per frame of
         * sound, so the sound card still sets the pace and only one frame's sound in ff_speed is heard) */
        if (states_test) {
            run_frame = 1;
        } else if (audio) {
            int target_bytes = (int)(QUEUE_TARGET_FRAMES * AUDIO_RATE / FRAME_HZ) * (int)sizeof(float);
            int queued = SDL_GetAudioStreamQueued(audio);
            if (!audio_paused && queued == 0 && frame > QUEUE_TARGET_FRAMES) {
                if (!audio_was_empty) {
                    audio_was_empty = 1;
                    audio_queue_empty++;
                    audio_dsp_note_discontinuity(&audio_dsp, 0);
                }
            } else if (queued > 0) {
                audio_was_empty = 0;
            }
            if (audio_paused && pads_ready && queued >= target_bytes - (int)(AUDIO_RATE / FRAME_HZ * sizeof(float))) {
                SDL_ResumeAudioStreamDevice(audio);
                audio_paused = 0;
            }
            run_frame = queued < target_bytes;
        } else {
            Uint64 now = SDL_GetTicksNS();
            run_frame = now >= next_tick;
            if (run_frame) {
                next_tick += (Uint64)(1e9 / FRAME_HZ);
                if (now > next_tick + 100000000ULL)
                    next_tick = now; /* don't fast-forward after window drag or sleep */
            }
        }
        if (!run_frame) {
            int hi_hz = interactive_high_refresh(states_test, &movie, vjoy, netpad_test, netsave_test);
            int smooth_en = smooth_motion_active(&video, hi_hz);
            Uint64 now = SDL_GetTicksNS();
            if (hi_hz && frame > 0 && pace_should_present(&pace, now))
                video_present(&video, present_pixels_for_now(&video, smooth_en, now), lines,
                              overlay(&rb, &cfg, 0, lines));
            {
                Uint64 sl = hi_hz ? pace_sleep_ns(&pace, SDL_GetTicksNS(), audio ? 0 : next_tick) : 1000000ULL;
                if (sl > 0)
                    SDL_DelayPrecise(sl);
            }
            continue;
        }
        if (ff)
            say(">> fast forward");

        for (step = 0, steps = ff ? cfg.ff_speed : 1; step < steps; step++) {
            size_t n;
            if (movie.frames) {
                if (frame >= movie.count) {
                    quit = 1;
                    break;
                }
                nes_set_pads(&nes, movie.frames[frame].pad[0], movie.frames[frame].pad[1]);
            } else {
                if (vjoy) {
                    int k;
                    for (k = 0; k < SELFTEST_STEPS; k++)
                        SDL_SetJoystickVirtualButton(vjoy, selftest[k].button,
                                                     frame >= selftest[k].start && frame < selftest[k].start + 8);
                    SDL_SetJoystickVirtualButton(vjoy, SDL_GAMEPAD_BUTTON_GUIDE, frame == 435); /* opens the menu */
                    if (menu_step)
                        SDL_SetJoystickVirtualButton(vjoy, SDL_GAMEPAD_BUTTON_EAST, 0); /* East closed the menu */
                    SDL_UpdateJoysticks();
                    if (menu_step >= 9 && !menu.open)
                        menu_close_ok = 1;
                }
                {
                    int sup = (!vjoy && !rb.active && cfg.pad_hold_start_ms > 0);
                    int inj0 = pad_arb[0].start_tap_emit, inj1 = pad_arb[1].start_tap_emit;
                    pad_arb[0].start_tap_emit = 0;
                    pad_arb[1].start_tap_emit = 0;
                    nes_set_pads(&nes, read_pad_ex(&cfg, 0, gp[0], sup, inj0), read_pad_ex(&cfg, 1, gp[1], sup, inj1));
                }
            }
            nes_run_frame(&nes);
            frame++;
            if (!movie.frames && !states_test && !vjoy) {
                static int stall_cam = -1, stall_lvl = -1, stall_frames = 0;
                int cur_cam = ((int)nes.ram[0x8E] << 8) | nes.ram[0x8D];
                int cur_lvl = nes.ram[0x10];
                if (cur_lvl != 0 && nes.ram[0xA9] == 0x1Eu && cur_cam == stall_cam && cur_lvl == stall_lvl) {
                    stall_frames++;
                    if (stall_frames == 900 || stall_frames == 3600) {
                        int p0x = ((int)nes.ram[0x03EF] << 8) | nes.ram[0x03FE];
                        char ebuf[512];
                        int pos = 0;
                        ebuf[0] = '\0';
                        for (int s = 2; s < 15 && pos < (int)sizeof(ebuf) - 64; s++) {
                            uint8_t et = nes.ram[0x03C2 + s];
                            if (!et)
                                continue;
                            int ex = ((int)nes.ram[0x03EF + s] << 8) | nes.ram[0x03FE + s];
                            int nw = snprintf(ebuf + pos, sizeof(ebuf) - (size_t)pos,
                                              " s%d(t=%02X dx=%d 4a3=%02X 4b2=%02X 548=%02X 575=%02X spd=%02X)",
                                              s, (unsigned)et, ex - cur_cam, (unsigned)nes.ram[0x04A3 + s],
                                              (unsigned)nes.ram[0x04B2 + s], (unsigned)nes.ram[0x0548 + s],
                                              (unsigned)nes.ram[0x0575 + s], (unsigned)nes.ram[0x0566 + s]);
                            if (nw > 0)
                                pos += nw;
                        }
                        SDL_Log("diag: scroll-lock stall %ds | lvl=%02X cam=%d p1x=%d a9=%02X |%s",
                                stall_frames / 60, cur_lvl, cur_cam, p0x, (unsigned)nes.ram[0xA9], ebuf);
                    }
                } else {
                    stall_cam = cur_cam;
                    stall_lvl = cur_lvl;
                    stall_frames = 0;
                }
            }
            if (vjoy) {
                int k;
                for (k = 0; k < SELFTEST_STEPS; k++)
                    if (frame > selftest[k].start && frame <= selftest[k].start + 10 &&
                        nes.ram[0x30] == selftest[k].expect)
                        seen[k] = 1;
            }
            apu_render(&nes.apu, nes.cpu.cycles);
            n = apu_take(&nes.apu);
            if (audio && n && step == steps - 1) {
                audio_submit_block(audio, samples, n, 0, 0, !audio_paused && frame > QUEUE_TARGET_FRAMES);
                if (audio_paused && pads_ready &&
                    SDL_GetAudioStreamQueued(audio) >=
                        (int)((QUEUE_TARGET_FRAMES - 1) * AUDIO_RATE / FRAME_HZ) * (int)sizeof(float)) {
                    SDL_ResumeAudioStreamDevice(audio);
                    audio_paused = 0;
                }
            }
            apu_set_buffer(&nes.apu, samples, sizeof samples / sizeof samples[0]);
            rewind_record(frame);
            if (dump && frame > dumped) {
                uint8_t h[4] = {(uint8_t)frame, (uint8_t)(frame >> 8), (uint8_t)(frame >> 16), (uint8_t)(frame >> 24)};
                fwrite(h, 1, 4, dump);
                fwrite(nes.ram, 1, sizeof nes.ram, dump);
                dumped = frame;
            }
            if (states_test)
                st_phase = states_script(st_phase, &frame, hash, st_ram_a, st_ram_r, &st_fail, &cfg);
            if (states_test && st_phase == 4)
                steps = cfg.ff_speed; /* the rest of the movie with fast-forward's frame loop */
        }
        {
            int hi_hz = interactive_high_refresh(states_test, &movie, vjoy, netpad_test, netsave_test);
            int smooth_en = smooth_motion_active(&video, hi_hz);
            Uint64 pnow;
            smooth_capture_prev(smooth_en);
            make_picture(&video, &cfg);
            smooth_en = smooth_motion_active(&video, hi_hz);
            pnow = SDL_GetTicksNS();
            pace_note_sim_frame(&pace, pnow);
            if (!hi_hz) {
                pace.present_frames++;
                video_present(&video, display_pixels, lines, overlay(&rb, &cfg, 0, lines));
            } else if (pace_should_present(&pace, pnow)) {
                video_present(&video, present_pixels_for_now(&video, smooth_en, pnow), lines,
                              overlay(&rb, &cfg, 0, lines));
            }
        }
        if (window_shot && SDL_GetTicksNS() - start_ns > (Uint64)window_shot_ms * 1000000u) {
            if (!shot_asked) {
                video_request_shot(window_shot);
                shot_asked = 1;
            } else if (!video_shot_pending())
                quit = 1;
        }

        if (max_frames >= 0 && frame >= max_frames)
            quit = 1;
    }

    {
        double secs = (double)(SDL_GetTicksNS() - start_ns) / 1e9;
        double fps = secs > 0.05 ? (double)frame / secs : 0.0;
#ifdef BTDD_HAVE_M15
        uint64_t cc = 0, fc = 0;
        m15_get_stats(&cc, &fc);
        SDL_Log("session summary: %ld frames in %.2fs (%.1f fps) | lag_frames=%u | audio_dropped=%llu | "
                "audio_skipped=%llu | audio_queue_empty=%llu | audio_clipped=%llu | audio_discont=%llu | "
                "audio_fades=%llu | present_hz=%.1f | present_frames=%llu | m15_calls=%llu",
                frame, secs, fps, (unsigned)screen.lag_frames, (unsigned long long)nes.apu.samples_dropped,
                (unsigned long long)audio_dsp.stats.skipped_samples, (unsigned long long)audio_queue_empty,
                (unsigned long long)audio_dsp.stats.clipped_samples,
                (unsigned long long)audio_dsp.stats.queue_discontinuities,
                (unsigned long long)audio_dsp.stats.fades_applied, pace.target_hz,
                (unsigned long long)pace.present_frames, (unsigned long long)cc);
#else
        SDL_Log("session summary: %ld frames in %.2fs (%.1f fps) | lag_frames=%u | audio_dropped=%llu | "
                "audio_skipped=%llu | audio_queue_empty=%llu | audio_clipped=%llu | audio_discont=%llu | "
                "audio_fades=%llu | present_hz=%.1f | present_frames=%llu",
                frame, secs, fps, (unsigned)screen.lag_frames, (unsigned long long)nes.apu.samples_dropped,
                (unsigned long long)audio_dsp.stats.skipped_samples, (unsigned long long)audio_queue_empty,
                (unsigned long long)audio_dsp.stats.clipped_samples,
                (unsigned long long)audio_dsp.stats.queue_discontinuities,
                (unsigned long long)audio_dsp.stats.fades_applied, pace.target_hz,
                (unsigned long long)pace.present_frames);
#endif
    }
    }
    if (dump)
        fclose(dump);
    if (states_test) {
        if (st_phase != 4)
            st_fail = 1;
        printf("%s: states self-test (%s), ended at frame %ld\n", st_fail ? "FAIL" : "ok  ",
               st_phase == 4 ? "all steps ran" : "script did not finish", frame);
        if (st_fail)
            quit = 2;
    }
    if (rw_on)
        rewind_free(&rw);
    free(rw_blob);
    if (netsave_test) {
        NetStats *t = &net.stats;
        int ok = t->loads == 2 && !t->save_mismatches && (net.local ? t->transfers == 1 : t->saves == 1) &&
                 t->desync_frame < 0 && t->checks_ok > 0;
        printf("%s: online save states (%s): saves %u, loads %u, transfers %u, mismatches %u, RAM checks equal %u\n",
               ok ? "ok  " : "FAIL", net.local ? "player 2" : "player 1", t->saves, t->loads, t->transfers,
               t->save_mismatches, t->checks_ok);
        if (!ok)
            quit = 2;
    }
    if (netpad_test) {
        int k, ok = netpad != NULL;
        if (!netpad)
            printf("FAIL: no virtual pad (gamepad init did not run)\n");
        for (k = 0; k < SELFTEST_STEPS; k++) {
            printf("%s: online, gamepad %s -> local input $%02X; %s: it arrived at the other player\n",
                   np_local[k] == 1 ? "ok  " : "FAIL", SDL_GetGamepadStringForButton(selftest[k].button), netpad_bits[k],
                   np_remote[k] == 1 ? "ok  " : "FAIL");
            ok &= np_local[k] == 1 && np_remote[k] == 1;
        }
        if (netpad)
            SDL_CloseJoystick(netpad);
        if (netdead)
            SDL_CloseJoystick(netdead);
        if (!ok)
            quit = 2;
    }
    if (vjoy) {
        int k, ok = 1;
        for (k = 0; k < SELFTEST_STEPS; k++) {
            printf("%s: gamepad %s -> game input byte $%02X\n", seen[k] ? "ok  " : "FAIL",
                   SDL_GetGamepadStringForButton(selftest[k].button), selftest[k].expect);
            ok &= seen[k];
        }
        printf("%s: gamepad Guide opens the settings, d-pad down moves the cursor\n", menu_nav_ok ? "ok  " : "FAIL");
        printf("%s: gamepad East closes the settings, the game continues\n", menu_close_ok ? "ok  " : "FAIL");
        ok &= menu_nav_ok && menu_close_ok;
        SDL_CloseJoystick(vjoy);
        if (!ok)
            quit = 2;
    }
    for (i = 0; i < 2; i++)
        if (gp[i])
            SDL_CloseGamepad(gp[i]);
    for (i = 0; i < MAX_EXTRA_PADS; i++)
        if (extra_pads[i])
            SDL_CloseGamepad(extra_pads[i]);
    if (audio) {
        SDL_DestroyAudioStream(audio);
        net_audio = NULL;
    }
    video_close(&video);
    hdpack_free(&hdpack);
    free(hd_pixels);
    hd_pixels = NULL;
    free(prev_pixels);
    prev_pixels = NULL;
    free(blend_pixels);
    blend_pixels = NULL;
    fm2_free(&movie);
    net_stop();
    discovery_shutdown();
    session_log_close();
    SDL_Quit();
    return quit == 2 ? 1 : 0;
}
