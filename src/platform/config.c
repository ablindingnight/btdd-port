#include "config.h"
#include "audio_dsp.h"
#include "pace.h"
#include "nes/apu.h"
#include "video.h"
#include "mods/mods.h"
#include "gpu.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <unistd.h>
#endif

const char *const config_button_names[BTN_COUNT] = {"a", "b", "select", "start", "up", "down", "left", "right"};

void config_defaults(Config *c)
{
    static const SDL_Scancode p1[BTN_COUNT] = {
        SDL_SCANCODE_X, SDL_SCANCODE_Z, SDL_SCANCODE_RSHIFT, SDL_SCANCODE_RETURN,
        SDL_SCANCODE_UP, SDL_SCANCODE_DOWN, SDL_SCANCODE_LEFT, SDL_SCANCODE_RIGHT,
    };
    static const SDL_Scancode p2[BTN_COUNT] = {
        SDL_SCANCODE_H, SDL_SCANCODE_G, SDL_SCANCODE_T, SDL_SCANCODE_Y,
        SDL_SCANCODE_W, SDL_SCANCODE_S, SDL_SCANCODE_A, SDL_SCANCODE_D,
    };
    memset(c, 0, sizeof *c);
    c->scale = 3;
    c->volume = 1.0f;
    c->aspect = ASPECT_8_7; /* the default "Sharp" look: 8:7 pixels, even lines, sharp bilinear */
    c->even_lines = 1;
    c->filter = FILTER_SHARP;
    c->crt_scanlines = 85;
    c->crt_mask = 35;
    c->crt_bright = 135;
    snprintf(c->renderer, sizeof c->renderer, "auto");
    c->shader = GPU_PRESET_SHARP;
    c->rewind_seconds = 60;
    c->ff_speed = 4;
    c->pad_hold_start_ms = 1500;
    c->pad_handheld_shortcuts = 1;
    c->pad_layout = 0;
    c->net_port = 7845;
    c->net_delay = 1;
    snprintf(c->net_stun, sizeof c->net_stun, "stun.l.google.com:19302");
    memcpy(c->keys[0], p1, sizeof p1);
    memcpy(c->keys[1], p2, sizeof p2);
}

void config_look(const Config *c, GpuLook *look)
{
    look->scanlines = (float)c->crt_scanlines / 100.0f;
    look->mask = (float)c->crt_mask / 100.0f;
    look->bright = (float)c->crt_bright / 100.0f;
    look->curve = c->crt_curve;
    look->corners = c->crt_corners;
}

static void trim(char *s)
{
    char *e;
    while (*s == ' ' || *s == '\t')
        memmove(s, s + 1, strlen(s));
    e = s + strlen(s);
    while (e > s && (e[-1] == ' ' || e[-1] == '\t' || e[-1] == '\r' || e[-1] == '\n'))
        *--e = 0;
}

static void apply(Config *c, const char *key, const char *val)
{
    int p, b;
    if (!strcmp(key, "rom"))
        snprintf(c->rom, sizeof c->rom, "%s", val);
    else if (!strcmp(key, "scale"))
        c->scale = atoi(val) < 1 ? 1 : atoi(val) > 10 ? 10 : atoi(val);
    else if (!strcmp(key, "aspect")) {
        int a = aspect_from_name(val);
        if (a >= 0)
            c->aspect = a;
    } else if (!strcmp(key, "overscan_crop"))
        c->crop = atoi(val) != 0;
    else if (!strcmp(key, "even_lines"))
        c->even_lines = atoi(val) != 0;
    else if (!strcmp(key, "crt_scanlines"))
        c->crt_scanlines = SDL_clamp(atoi(val), 0, 100);
    else if (!strcmp(key, "crt_mask"))
        c->crt_mask = SDL_clamp(atoi(val), 0, 100);
    else if (!strcmp(key, "crt_brightness"))
        c->crt_bright = SDL_clamp(atoi(val), 50, 200);
    else if (!strcmp(key, "crt_curvature"))
        c->crt_curve = SDL_clamp(atoi(val), 0, 2);
    else if (!strcmp(key, "crt_corners"))
        c->crt_corners = atoi(val) != 0;
    else if (!strcmp(key, "fullscreen"))
        c->fullscreen = atoi(val) != 0;
    else if (!strcmp(key, "ppu"))
        c->ppu_new = !strcmp(val, "new");
    else if (!strcmp(key, "filter")) {
        int f = video_filter_from_name(val);
        if (f >= 0)
            c->filter = f;
    } else if (!strcmp(key, "scanlines"))
        c->scanlines = atoi(val) != 0;
    else if (!strcmp(key, "palette"))
        snprintf(c->palette, sizeof c->palette, "%s", val);
    else if (!strcmp(key, "hd_pack"))
        snprintf(c->hd_pack, sizeof c->hd_pack, "%s", val);
    else if (!strcmp(key, "renderer"))
        snprintf(c->renderer, sizeof c->renderer, "%s", val[0] ? val : "auto");
    else if (!strcmp(key, "video"))
        c->gpu = !SDL_strcasecmp(val, "gpu");
    else if (!strcmp(key, "shader")) {
        int preset = gpu_preset_from_name(val);
        if (preset >= 0)
            c->shader = preset;
    } else if (!strcmp(key, "volume")) {
        double v = atof(val);
        c->volume = isfinite(v) ? (float)SDL_clamp(v, 0.0, 1.0) : 1.0f;
    } else if (!strcmp(key, "audio_tone")) {
        if (!SDL_strcasecmp(val, "warm"))
            c->audio_tone = APU_TONE_WARM;
        else if (!SDL_strcasecmp(val, "crisp"))
            c->audio_tone = APU_TONE_CRISP;
        else
            c->audio_tone = APU_TONE_AUTHENTIC;
    } else if (!strcmp(key, "audio_dsp")) {
        c->audio_dsp = (!SDL_strcasecmp(val, "clean") || !SDL_strcasecmp(val, "on") || atoi(val) == 1)
                           ? AUDIO_DSP_CLEAN
                           : AUDIO_DSP_OFF;
    } else if (!strcmp(key, "present_rate")) {
        int pr = pace_mode_from_name(val);
        if (pr >= 0)
            c->present_rate = pr;
    } else if (!strcmp(key, "smooth_motion")) {
        c->smooth_motion = atoi(val) != 0;
    } else if (!strcmp(key, "rewind_seconds"))
        c->rewind_seconds = SDL_clamp(atoi(val), 0, 600);
    else if (!strcmp(key, "net_port"))
        c->net_port = SDL_clamp(atoi(val), 1, 65535);
    else if (!strcmp(key, "jukebox_heard"))
        c->jukebox_heard = strtoul(val, NULL, 16) & 0xFFFFFFul;
    else if (!strcmp(key, "lobby_music"))
        c->lobby_music = (int)(strtoul(val, NULL, 16) & 0x1F) < 24 ? (int)(strtoul(val, NULL, 16) & 0x1F) : 0;
    else if (!strcmp(key, "net_delay"))
        c->net_delay = SDL_clamp(atoi(val), 0, 3);
    else if (!strcmp(key, "net_stun"))
        snprintf(c->net_stun, sizeof c->net_stun, "%s", val);
    else if (!strcmp(key, "net_join"))
        snprintf(c->net_join, sizeof c->net_join, "%s", val);
    else if (!strcmp(key, "ff_speed"))
        c->ff_speed = SDL_clamp(atoi(val), 2, 16);
    else if (!strcmp(key, "pad_hold_start_ms"))
        c->pad_hold_start_ms = SDL_clamp(atoi(val), 0, 5000);
    else if (!strcmp(key, "pad_handheld_shortcuts"))
        c->pad_handheld_shortcuts = atoi(val) != 0;
    else if (!strcmp(key, "pad_layout"))
        c->pad_layout = (!SDL_strcasecmp(val, "deck") || !SDL_strcasecmp(val, "xbox") || atoi(val) == 1) ? 1 : 0;
    else if (mods_apply_setting(key, val))
        ; /* mod_<id> (src/mods) */
    else
        for (p = 0; p < 2; p++)
            for (b = 0; b < BTN_COUNT; b++) {
                char name[32];
                snprintf(name, sizeof name, "p%d_%s", p + 1, config_button_names[b]);
                if (!strcmp(key, name)) {
                    SDL_Scancode sc = SDL_GetScancodeFromName(val);
                    if (sc != SDL_SCANCODE_UNKNOWN)
                        c->keys[p][b] = sc;
                    else
                        SDL_Log("btdd.cfg: unknown key name \"%s\" for %s", val, name);
                }
            }
}

static int write_file(const Config *c, const char *path);

int config_save(const Config *c)
{
    return write_file(c, c->path);
}

static int write_file(const Config *c, const char *path)
{
    char tmp[1120];
    FILE *f;
    int p, b, ok;
#ifdef _WIN32
    unsigned long pid = (unsigned long)GetCurrentProcessId();
#else
    unsigned long pid = (unsigned long)getpid();
#endif
    if (snprintf(tmp, sizeof tmp, "%s.%lu.tmp", path, pid) >= (int)sizeof tmp)
        return -1;
    f = fopen(tmp, "w");
    if (!f)
        return -1;
    fprintf(f, "# btdd_play settings. Key names are SDL key names (e.g. X, Return, Left Shift, Up).\n");
    fprintf(f, "# rom = full path to your Battletoads-Double Dragon (USA).nes (or pass it on the command line)\n");
    fprintf(f, "rom = %s\n", c->rom);
    fprintf(f, "# aspect = 8:7 (NES pixel shape) | 4:3 | square | stretch; overscan_crop = 1 hides 8 lines top and\n");
    fprintf(f, "# bottom; even_lines = 1 uses a whole-number vertical scale when it fills the screen within 15 %%\n");
    fprintf(f, "scale = %d\naspect = %s\noverscan_crop = %d\neven_lines = %d\nfullscreen = %d\nppu = %s\nvolume = %.2f\n",
            c->scale, aspect_name(c->aspect), c->crop, c->even_lines, c->fullscreen, c->ppu_new ? "new" : "old",
            c->volume);
    fprintf(f, "# audio_tone = authentic (NES front-loader) | warm (CRT TV) | crisp (full bass, wide treble)\n");
    fprintf(f, "audio_tone = %s\n",
            c->audio_tone == APU_TONE_WARM ? "warm" : c->audio_tone == APU_TONE_CRISP ? "crisp" : "authentic");
    fprintf(f, "# audio_dsp = off (direct APU) | clean (optional host band-limited LP + DC blocker + soft limiter)\n");
    fprintf(f, "audio_dsp = %s\n", c->audio_dsp == AUDIO_DSP_CLEAN ? "clean" : "off");
    fprintf(f, "# present_rate = auto (60 Hz / match >=75 Hz) | 60 | match | unlocked; smooth_motion = 0 | 1\n");
    fprintf(f, "present_rate = %s\nsmooth_motion = %d\n",
            pace_mode_names[SDL_clamp(c->present_rate, 0, PRESENT_COUNT - 1)], c->smooth_motion);
    fprintf(f, "# filter = nearest | sharp | bilinear; scanlines = 0 | 1\n");
    fprintf(f, "filter = %s\nscanlines = %d\n", video_filter_names[c->filter], c->scanlines);
    fprintf(f, "# palette = path to a .pal file (64 or 512 RGB colors); empty = built-in palette\n");
    fprintf(f, "palette = %s\n", c->palette);
    fprintf(f, "# hd_pack = Mesen-HD-compatible pack folder under hdpacks/ (empty = off)\n");
    fprintf(f, "hd_pack = %s\n", c->hd_pack);
    fprintf(f, "# renderer = auto, direct3d11, direct3d12, direct3d, opengl, vulkan or software\n");
    fprintf(f, "renderer = %s\n", c->renderer);
    fprintf(f, "# video = sdl | gpu (GPU shader path, Direct3D 12; falls back to sdl); shader = nearest, sharp, bilinear,\n");
    fprintf(f, "# crt, smooth, smooth-crt, mmpx, xbr or crt-composite (used with video = gpu; F3 cycles them)\n");
    fprintf(f, "video = %s\nshader = %s\n", c->gpu ? "gpu" : "sdl", gpu_preset_names[c->shader]);
    fprintf(f, "# CRT presets: crt_scanlines, crt_mask 0-100; crt_brightness 50-200; crt_curvature 0-2; crt_corners 0|1\n");
    fprintf(f, "crt_scanlines = %d\ncrt_mask = %d\ncrt_brightness = %d\ncrt_curvature = %d\ncrt_corners = %d\n",
            c->crt_scanlines, c->crt_mask, c->crt_bright, c->crt_curve, c->crt_corners);
    fprintf(f, "# rewind_seconds = how far Backspace / L1 can rewind (0 = off; ~1 MB per second); ff_speed = Tab / R1 speed\n");
    fprintf(f, "rewind_seconds = %d\nff_speed = %d\n", c->rewind_seconds, c->ff_speed);
    fprintf(f, "# handheld / gamepad ergonomics: hold Start (ms, 0 = off) for menu, L1/R1 shortcuts, face layout (nes | deck)\n");
    fprintf(f, "pad_hold_start_ms = %d\npad_handheld_shortcuts = %d\npad_layout = %s\n",
            c->pad_hold_start_ms, c->pad_handheld_shortcuts, c->pad_layout ? "deck" : "nes");
    fprintf(f, "# online 2-player (docs/M13_NETPLAY.md): host on net_port (forward it on your router), join net_join\n");
    fprintf(f, "net_port = %d\nnet_delay = %d\nnet_join = %s\n", c->net_port, c->net_delay, c->net_join);
    fprintf(f, "# net_stun: STUN server used to make join codes (it sees your public IP; empty = off)\n");
    fprintf(f, "net_stun = %s\n", c->net_stun);
    fprintf(f, "# sound test (Esc -> Extras): songs played there (hex mask); lobby_music = song ID while waiting\n");
    fprintf(f, "# for player 2 online (hex, 0 = off; only you hear it)\n");
    fprintf(f, "jukebox_heard = %lx\nlobby_music = %x\n", c->jukebox_heard, (unsigned)c->lobby_music);
    mods_write_settings(f);
    for (p = 0; p < 2; p++)
        for (b = 0; b < BTN_COUNT; b++)
            fprintf(f, "p%d_%s = %s\n", p + 1, config_button_names[b], SDL_GetScancodeName(c->keys[p][b]));
    {
        int werr = ferror(f);
        int cerr = fclose(f);
        ok = !werr && cerr == 0;
    }
    if (!ok) {
        remove(tmp);
        return -1;
    }
#ifdef _WIN32
    if (!MoveFileExA(tmp, path, MOVEFILE_REPLACE_EXISTING)) {
        remove(tmp);
        return -1;
    }
#else
    if (rename(tmp, path) != 0) {
        remove(tmp);
        return -1;
    }
#endif
    return 0;
}

static int read_file(Config *c, const char *path)
{
    FILE *f = fopen(path, "r");
    char line[1200];
    if (!f)
        return -1;
    while (fgets(line, sizeof line, f)) {
        char *eq;
        trim(line);
        if (!line[0] || line[0] == '#' || !(eq = strchr(line, '=')))
            continue;
        *eq = 0;
        trim(line);
        trim(eq + 1);
        apply(c, line, eq + 1);
    }
    fclose(f);
    mods_finish_options();
    return 0;
}

static char cfg_dir_override[960];

void config_set_dir(const char *dir)
{
    size_t n;
    if (!dir || !dir[0]) {
        cfg_dir_override[0] = 0;
        return;
    }
    snprintf(cfg_dir_override, sizeof cfg_dir_override, "%s", dir);
    n = strlen(cfg_dir_override);
    while (n > 1 && (cfg_dir_override[n - 1] == '/' || cfg_dir_override[n - 1] == '\\'))
        cfg_dir_override[--n] = 0;
}

const char *config_get_dir(void)
{
    return cfg_dir_override[0] ? cfg_dir_override : NULL;
}

static int file_exists(const char *path)
{
    SDL_PathInfo pi;
    return SDL_GetPathInfo(path, &pi) && pi.type == SDL_PATHTYPE_FILE;
}

static void apply_launcher_env_defaults(Config *c)
{
    const char *mode = SDL_getenv("RECOMPLAUNCHER_MODE");
    const char *pad = SDL_getenv("RECOMPLAUNCHER_PAD");
    if (mode && !SDL_strcasecmp(mode, "bigpicture"))
        c->fullscreen = 1;
    if (pad && (!SDL_strcasecmp(pad, "xbox") || !SDL_strcasecmp(pad, "playstation") ||
                !SDL_strcasecmp(pad, "deck") || !SDL_strcasecmp(pad, "steam")))
        c->pad_layout = 1;
}

int config_load(Config *c)
{
    const char *rl_data = SDL_getenv("RECOMPLAUNCHER_DATA");
    const char *btdd_dir = SDL_getenv("BTDD_CONFIG_DIR");
    const char *dir = cfg_dir_override[0] ? cfg_dir_override
                      : (rl_data && rl_data[0]) ? rl_data
                      : (btdd_dir && btdd_dir[0]) ? btdd_dir
                      : NULL;
    const char *base = SDL_GetBasePath();
    char *pref;
    config_defaults(c);
    /* Apply RecompLauncher session defaults BEFORE reading btdd.cfg so a partial config
     * pre-created by the launcher (e.g. containing only rom = ...) still honors
     * RECOMPLAUNCHER_MODE=bigpicture and RECOMPLAUNCHER_PAD, while explicit keys saved
     * by the player or launcher Settings always override them in read_file(). */
    apply_launcher_env_defaults(c);
    if (dir && dir[0]) {
        size_t n = strlen(dir);
        const char *sep = (n > 0 && (dir[n - 1] == '/' || dir[n - 1] == '\\')) ? "" : "/";
        SDL_CreateDirectory(dir);
        snprintf(c->path, sizeof c->path, "%s%sbtdd.cfg", dir, sep);
        if (read_file(c, c->path) == 0)
            return 0;
        return write_file(c, c->path);
    }
    if (base) {
        char marker[1024];
        snprintf(c->path, sizeof c->path, "%sbtdd.cfg", base);
        if (read_file(c, c->path) == 0)
            return 0;
        snprintf(marker, sizeof marker, "%sportable.txt", base);
        if (file_exists(marker))
            return write_file(c, c->path);
    }
    pref = SDL_GetPrefPath(NULL, "btdd");
    if (!pref)
        return -1;
    snprintf(c->path, sizeof c->path, "%sbtdd.cfg", pref);
    SDL_free(pref);
    if (read_file(c, c->path) == 0)
        return 0;
    return write_file(c, c->path);
}
