/* Pond to Pavement launcher (M11): takes the player's ROM, runs the first-run checklist, holds every setting of
 * btdd_play (shared btdd.cfg) and starts the game with PLAY. Look: docs/LAUNCHER_STYLE.md.
 *
 *   PondToPavement [--demo]                              the launcher
 *   PondToPavement --ui-shot <screen> out.png [w h] [--demo]  render one screen offscreen to a PNG and exit
 *   PondToPavement --launch-game                         start the game as PLAY does and exit
 *   PondToPavement --selftest [--rom X.nes|X.zip]       run the first-run checklist without a window
 *   PondToPavement --rom-check FILE | --scan FOLDER     what the first run says about a file / the opt-in ROM search
 *   PondToPavement --update-json FILE | --update-live   the update check on a saved release JSON (tests; no network) /
 *                                                       one real check (by hand)
 *   PondToPavement --ui-test                            simulated clicks and keys on the value controls
 *   PondToPavement --console                            also open a console window for the log (debugging)
 * Screens: home, first-run, display, graphics, audio, controls, gameplay, mods, online, builds, logs, about.
 * --demo fills example values (verified ROM, used save slots) for screenshots; it never writes settings. */
#ifdef __linux__
#include "update_linux.h"
#elif defined(_WIN32)
#include "update_win.h"
#endif
#include "app.h"
#include "mods/mods.h"
#include "kit.h"
#include "screens.h"
#include "theme.h"
#include "platform/console.h"
#include "romcheck.h"
#include "romscan.h"
#include "platform/png.h"
#include "platform/video.h"
#include "platform/gpu.h"
#include <SDL3/SDL_main.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int ui_shot(App *a, SDL_Renderer *r, const char *name, const char *out, int w, int h)
{
    Screen s = screen_from_name(name);
    SDL_Texture *t;
    SDL_Surface *px, *conv;
    UiIn in;
    int rc = 1;
    if (s == SCR_COUNT) {
        SDL_Log("unknown screen \"%s\"", name);
        return 2;
    }
    t = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_TARGET, w, h);
    if (!t)
        return 1;
    SDL_SetRenderTarget(r, t);
    SDL_SetRenderScale(r, (float)w / KIT_W, (float)h / KIT_H);
    kit_set_pixel_scale((float)w / KIT_W);
    a->screen = s;
    a->advanced = s != SCR_SIMPLE; /* screenshots of the full settings show the full sidebar */
    a->now = 0.4; /* a moment into the idle animations */
    memset(&in, 0, sizeof in);
    in.mx = in.my = -1;
    if (a->demo) {
        if (SDL_getenv("BTDD_DEMO_PAD"))
            in.pad = 1;
        if (SDL_getenv("BTDD_DEMO_THEME"))
            a->theme_mode = atoi(SDL_getenv("BTDD_DEMO_THEME")) != 0;
        if (SDL_getenv("BTDD_DEMO_SIDEBAR")) {
            a->sidebar_focus = 1;
            a->sidebar_idx = 2;
        }
        if (SDL_getenv("BTDD_DEMO_OSK")) {
            a->edit = atoi(SDL_getenv("BTDD_DEMO_OSK"));
            a->osk_idx = 0;
            in.pad = 1;
            if (a->edit == 1 && !a->join_code[0])
                snprintf(a->join_code, sizeof a->join_code, "BT1-0A8K-");
            else if (a->edit == 2 && !a->cfg.net_join[0])
                snprintf(a->cfg.net_join, sizeof a->cfg.net_join, "192.168.1.");
        }
    }
    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
    SDL_RenderClear(r);
    screens_draw(a, &in);
    SDL_RenderClear(r); /* second frame: focus counts from the first one are known */
    screens_draw(a, &in);
    px = SDL_RenderReadPixels(r, NULL);
    if (px) {
        conv = SDL_ConvertSurface(px, SDL_PIXELFORMAT_XRGB8888);
        if (conv) {
            rc = png_write_rgb(out, (const uint32_t *)conv->pixels, conv->w, conv->h, conv->pitch / 4) ? 1 : 0;
            SDL_DestroySurface(conv);
        }
        SDL_DestroySurface(px);
    }
    SDL_SetRenderTarget(r, NULL);
    SDL_DestroyTexture(t);
    return rc;
}

/* --ui-test: simulated clicks and keys on the value controls (regression for "left arrow increases") */
static int ui_frame(App *a, int mx, int my, int click, int nav_x, int accept)
{
    UiIn in;
    memset(&in, 0, sizeof in);
    in.mx = (float)mx;
    in.my = (float)my;
    in.click = click;
    in.nav_x = nav_x;
    in.accept = accept;
    screens_draw(a, &in);
    return 0;
}

static int check(const char *what, int got, int want)
{
    printf("%s %s: got %d, want %d\n", got == want ? "ok  " : "FAIL", what, got, want);
    return got != want;
}

static int ui_test(App *a)
{
    int f = 0;
    /* Demo mode stops actual launches after the same guard used by every Play route. */
    a->upd.phase = UPD_FETCHING;
    f += check("cached upgrade excludes Play", app_launch_game(a, "test", NULL), -1);
    a->upd.phase = UPD_CHECKING;
    f += check("ordinary background check permits Play", app_launch_game(a, "test", NULL), 0);
    a->upd.phase = UPD_IDLE;
    a->toast_until = 0;
    /* Display: window size stepper, row 0 (box 976..1206 x 137..169) */
    a->screen = SCR_DISPLAY;
    a->cfg.scale = 3;
    a->focus[SCR_DISPLAY] = 0;
    ui_frame(a, -1, -1, 0, 0, 0);
    ui_frame(a, 990, 153, 1, 0, 0);
    f += check("window size: click left arrow", a->cfg.scale, 2);
    ui_frame(a, 1190, 153, 1, 0, 0);
    f += check("window size: click right arrow", a->cfg.scale, 3);
    ui_frame(a, 450, 153, 1, 0, 0);
    f += check("window size: click the label", a->cfg.scale, 3);
    ui_frame(a, -1, -1, 0, -1, 0);
    f += check("window size: left key", a->cfg.scale, 2);
    ui_frame(a, -1, -1, 0, 1, 0);
    f += check("window size: right key", a->cfg.scale, 3);
    ui_frame(a, -1, -1, 0, 0, 1);
    f += check("window size: accept = next", a->cfg.scale, 4);
    a->cfg.scale = 1;
    ui_frame(a, 990, 153, 1, 0, 0);
    f += check("window size: stays at 1", a->cfg.scale, 1);
    /* Audio: volume slider (track 906..1136) */
    a->screen = SCR_AUDIO;
    a->cfg.volume = 0.8f;
    a->focus[SCR_AUDIO] = 0;
    ui_frame(a, -1, -1, 0, 0, 0);
    ui_frame(a, 964, 153, 1, 0, 0);
    f += check("volume: click at a quarter", (int)(a->cfg.volume * 100 + 0.5f), 25);
    ui_frame(a, -1, -1, 0, -1, 0);
    f += check("volume: left key", (int)(a->cfg.volume * 100 + 0.5f), 20);
    /* Graphics: click the third preset card */
    a->screen = SCR_GRAPHICS;
    a->cfg.gpu = 1;
    a->cfg.shader = 0;
    ui_frame(a, -1, -1, 0, 0, 0);
    {
        float w = (1216.0f - 330 - 10 * (GPU_PRESET_COUNT - 1)) / GPU_PRESET_COUNT;
        ui_frame(a, (int)(330 + 2 * (w + 10) + w / 2), 260, 1, 0, 0);
    }
    f += check("shader preset: click card 3", a->cfg.shader, 2);
    /* simple mode: the window size stepper sits in the same place; Esc leaves the controller check */
    a->advanced = 0;
    a->screen = SCR_SIMPLE;
    a->cfg.scale = 4;
    a->focus[SCR_SIMPLE] = 0;
    ui_frame(a, -1, -1, 0, 0, 0);
    ui_frame(a, 990, 153, 1, 0, 0);
    f += check("simple: window size left arrow", a->cfg.scale, 3);
    a->screen = SCR_PADCHECK;
    a->pad_return = SCR_SIMPLE;
    ui_frame(a, -1, -1, 0, 0, 0);
    {
        UiIn in;
        memset(&in, 0, sizeof in);
        in.mx = in.my = -1;
        in.back = 1;
        screens_draw(a, &in);
    }
    f += check("controller check: Esc goes back", (int)a->screen, (int)SCR_SIMPLE);
    /* first-run (no ROM): Down/Right move focus from DROP YOUR ROM HERE (0) to LOOK FOR IT FOR ME (1) */
    a->demo = 0;
    a->rom_ok = 0;
    a->first_run_done = 0;
    a->cfg.rom[0] = 0;
    a->screen = SCR_FIRST_RUN;
    a->focus[SCR_FIRST_RUN] = 0;
    ui_frame(a, -1, -1, 0, 0, 0);
    {
        UiIn in;
        memset(&in, 0, sizeof in);
        in.mx = in.my = -1;
        in.nav_y = 1;
        screens_draw(a, &in);
    }
    f += check("first-run: Down moves to Look For It", a->focus[SCR_FIRST_RUN], 1);
    {
        UiIn in;
        memset(&in, 0, sizeof in);
        in.mx = in.my = -1;
        in.nav_y = 1;
        screens_draw(a, &in);
    }
    f += check("first-run: second Down stays on Look For It", a->focus[SCR_FIRST_RUN], 1);
    {
        UiIn in;
        memset(&in, 0, sizeof in);
        in.mx = in.my = -1;
        in.nav_y = -1;
        screens_draw(a, &in);
    }
    f += check("first-run: Up returns to Drop ROM", a->focus[SCR_FIRST_RUN], 0);
    ui_frame(a, -1, -1, 0, 1, 0);
    f += check("first-run: Right moves to Look For It", a->focus[SCR_FIRST_RUN], 1);
    /* Settings sidebar pad navigation & Quit reachable from any settings page */
    a->demo = 1;
    a->advanced = 1;
    a->screen = SCR_DISPLAY;
    a->focus[SCR_DISPLAY] = 0;
    a->sidebar_focus = 0;
    a->quit = 0;
    ui_frame(a, -1, -1, 0, 0, 0);
    {
        UiIn in;
        memset(&in, 0, sizeof in);
        in.mx = in.my = -1;
        in.pad = 1;
        in.west = 1;
        screens_draw(a, &in);
    }
    f += check("sidebar: West (X) focuses sidebar", a->sidebar_focus, 1);
    ui_frame(a, -1, -1, 0, 1, 0);
    f += check("sidebar: Right returns to content", a->sidebar_focus, 0);
    /* Sidebar Quit item (last entry: adv_pages has 12 pages, idx 12 = Simple Mode, idx 13 = QUIT) */
    a->sidebar_focus = 1;
    a->sidebar_idx = 13;
    ui_frame(a, -1, -1, 0, 0, 1);
    f += check("sidebar: Accept on QUIT sets quit", a->quit, 1);
    a->quit = 0;
    a->sidebar_focus = 0;
    a->screen = SCR_DISPLAY;
    a->cfg.scale = 3;
    a->focus[SCR_DISPLAY] = 0;
    a->sidebar_focus = 0;
    ui_frame(a, -1, -1, 0, 0, 0);
    ui_frame(a, -1, -1, 0, -1, 0);
    f += check("sidebar: Left on display stepper stays in content", a->sidebar_focus == 0 && a->cfg.scale == 2, 1);
    a->screen = SCR_GRAPHICS;
    a->cfg.gpu = 1;
    a->cfg.shader = 2;
    a->focus[SCR_GRAPHICS] = 1; /* shader preset cards */
    a->sidebar_focus = 0;
    ui_frame(a, -1, -1, 0, 0, 0);
    ui_frame(a, -1, -1, 0, -1, 0);
    f += check("sidebar: Left on shader preset stays in content", a->sidebar_focus == 0 && a->cfg.shader == 1, 1);
    a->advanced = 0;
    a->screen = SCR_SIMPLE;
    a->cfg.volume = 0.5f;
    a->focus[SCR_SIMPLE] = 3; /* Volume bar */
    a->sidebar_focus = 0;
    ui_frame(a, -1, -1, 0, 0, 0);
    ui_frame(a, -1, -1, 0, -1, 0);
    f += check("sidebar: Left on simple volume stays in content",
               a->sidebar_focus == 0 && (int)(a->cfg.volume * 100 + 0.5f) == 45, 1);
    a->advanced = 1;
    /* Online: Right from IP:port field lands directly on adjacent JOIN, and pad OSK types + closes cleanly */
    a->screen = SCR_ONLINE;
    a->cfg.net_join[0] = 0;
    a->focus[SCR_ONLINE] = 4; /* EDIT_ADDR when not hosting */
    ui_frame(a, -1, -1, 0, 0, 0);
    ui_frame(a, -1, -1, 0, 1, 0);
    f += check("online: Right from IP field lands on JOIN", a->focus[SCR_ONLINE], 5);
    ui_frame(a, -1, -1, 0, -1, 0);
    f += check("online: Left from JOIN returns to IP field", a->focus[SCR_ONLINE], 4);
    {
        UiIn in;
        memset(&in, 0, sizeof in);
        in.mx = in.my = -1;
        in.pad = 1;
        in.accept = 1;
        screens_draw(a, &in);
    }
    f += check("online: pad A opens OSK on IP field", a->edit, 2);
    {
        UiIn in;
        memset(&in, 0, sizeof in);
        in.mx = in.my = -1;
        in.pad = 1;
        in.accept = 1; /* key 0 = '1' */
        screens_draw(a, &in);
    }
    f += check("online: OSK types '1'", a->cfg.net_join[0] == '1' && a->cfg.net_join[1] == 0, 1);
    {
        UiIn in;
        memset(&in, 0, sizeof in);
        in.mx = in.my = -1;
        in.pad = 1;
        in.play = 1; /* Start = DONE */
        screens_draw(a, &in);
    }
    f += check("online: OSK Start finishes and focuses JOIN", a->edit == 0 && a->focus[SCR_ONLINE] == 5, 1);
    /* Online: B cancels OSK edit without saving (Codex P1.5 contract) */
    a->focus[SCR_ONLINE] = 4;
    {
        UiIn in;
        memset(&in, 0, sizeof in);
        in.mx = in.my = -1;
        in.pad = 1;
        in.accept = 1; /* re-enter EDIT_ADDR while net_join == "1" */
        screens_draw(a, &in);
    }
    {
        UiIn in;
        memset(&in, 0, sizeof in);
        in.mx = in.my = -1;
        in.pad = 1;
        in.accept = 1; /* types another '1' -> "11" */
        screens_draw(a, &in);
    }
    {
        UiIn in;
        memset(&in, 0, sizeof in);
        in.mx = in.my = -1;
        in.pad = 1;
        in.back = 1; /* B cancels and restores "1" */
        screens_draw(a, &in);
    }
    f += check("online: pad B cancels edit without saving", a->edit == 0 && strcmp(a->cfg.net_join, "1") == 0, 1);
    /* Online: keyboard arrow key inside EDIT_ADDR does NOT open OSK and keyboard Enter commits */
    {
        UiIn in;
        memset(&in, 0, sizeof in);
        in.mx = in.my = -1;
        in.accept = 1;
        in.enter = 1;
        screens_draw(a, &in);
    }
    {
        UiIn in;
        memset(&in, 0, sizeof in);
        in.mx = in.my = -1;
        in.nav_x = 1; /* keyboard arrow key */
        screens_draw(a, &in);
    }
    f += check("online: keyboard arrow does not open OSK", a->edit == 2 && a->osk_idx == -1, 1);
    {
        UiIn in;
        memset(&in, 0, sizeof in);
        in.mx = in.my = -1;
        in.accept = 1;
        in.enter = 1;
        screens_draw(a, &in);
    }
    f += check("online: keyboard Enter commits edit cleanly", a->edit == 0 && strcmp(a->cfg.net_join, "1") == 0, 1);
    /* Online: gamepad unplug during edit cancels without saving (Codex P1.5 contract) */
    {
        UiIn in;
        memset(&in, 0, sizeof in);
        in.mx = in.my = -1;
        in.pad = 1;
        in.accept = 1;
        screens_draw(a, &in);
    }
    {
        UiIn in;
        memset(&in, 0, sizeof in);
        in.mx = in.my = -1;
        in.pad = 1;
        in.accept = 1; /* "11" */
        screens_draw(a, &in);
    }
    screens_cancel_edit(a);
    f += check("online: pad unplug cancels edit without saving", a->edit == 0 && strcmp(a->cfg.net_join, "1") == 0, 1);
    /* Online: clicking an OSK key over right-column STUN toggle must NOT toggle STUN underneath (Carbon P1.3) */
    snprintf(a->cfg.net_stun, sizeof a->cfg.net_stun, "stun.l.google.com:19302");
    a->join_code[0] = 0;
    a->focus[SCR_ONLINE] = 1; /* EDIT_CODE */
    {
        UiIn in;
        memset(&in, 0, sizeof in);
        in.mx = in.my = -1;
        in.pad = 1;
        in.accept = 1; /* opens EDIT_CODE OSK */
        screens_draw(a, &in);
    }
    {
        UiIn in;
        memset(&in, 0, sizeof in);
        in.mx = 1150; /* over right-column STUN toggle & top row of OSK */
        in.my = 262;
        in.pad = 1;
        in.click = 1;
        screens_draw(a, &in);
    }
    f += check("online: OSK click does not toggle STUN underneath", a->cfg.net_stun[0] != 0, 1);
    screens_cancel_edit(a);
    /* Display: refresh rate stepper & launcher theme toggle work and stay in content */
    a->screen = SCR_DISPLAY;
    a->cfg.present_rate = 0;
    a->focus[SCR_DISPLAY] = 2; /* Refresh rate row */
    a->sidebar_focus = 0;
    ui_frame(a, -1, -1, 0, 0, 0);
    ui_frame(a, -1, -1, 0, 1, 0);
    f += check("display: Right cycles refresh rate from Auto to 60 Hz", a->cfg.present_rate, 1);
    a->cfg.present_rate = 0;
    a->theme_mode = 0;
    a->focus[SCR_DISPLAY] = 8; /* Launcher theme row */
    a->sidebar_focus = 0;
    ui_frame(a, -1, -1, 0, 0, 0);
    ui_frame(a, -1, -1, 0, 1, 0);
    f += check("display: Right switches launcher theme to Midnight OLED", a->theme_mode, 1);
    ui_frame(a, -1, -1, 0, -1, 0);
    f += check("display: Left returns launcher theme to Enamel Print without sidebar steal",
               a->theme_mode == 0 && a->sidebar_focus == 0, 1);
    /* Audio: Host audio DSP toggle works */
    a->screen = SCR_AUDIO;
    a->cfg.audio_dsp = 0;
    a->focus[SCR_AUDIO] = 2; /* Host audio DSP row */
    a->sidebar_focus = 0;
    ui_frame(a, -1, -1, 0, 0, 0);
    ui_frame(a, -1, -1, 0, 0, 1);
    f += check("audio: Accept toggles Host audio DSP on", a->cfg.audio_dsp, 1);
    a->cfg.audio_dsp = 0;
    /* Did You Know?: Left/Right on category filter switches category without sidebar steal */
    a->screen = SCR_FACTS;
    a->fact_cat = 0;
    a->focus[SCR_FACTS] = 0;
    a->sidebar_focus = 0;
    ui_frame(a, -1, -1, 0, 0, 0);
    ui_frame(a, -1, -1, 0, 1, 0);
    f += check("facts: Right switches category filter", a->fact_cat, 1);
    ui_frame(a, -1, -1, 0, -1, 0);
    f += check("facts: Left returns to ALL without sidebar steal", a->fact_cat == 0 && a->sidebar_focus == 0, 1);
    /* Graphics: focusing bottom item (Sprite pack) automatically scrolls viewport down */
    a->screen = SCR_GRAPHICS;
    a->cfg.gpu = 1;
    a->scroll_y[SCR_GRAPHICS] = 0.0f;
    a->focus[SCR_GRAPHICS] = 12; /* Sprite pack row at bottom */
    a->sidebar_focus = 0;
    ui_frame(a, -1, -1, 0, 0, 0);
    f += check("graphics: bottom focus scrolls viewport cleanly", a->scroll_y[SCR_GRAPHICS] > 10.0f, 1);
    /* Carbon P1-2: mouse wheel scrolling down must NOT snap back to top on subsequent idle frames */
    a->focus[SCR_GRAPHICS] = 0;
    a->scroll_y[SCR_GRAPHICS] = 0.0f;
    ui_frame(a, -1, -1, 0, 0, 0); /* settle prev_foc = 0 */
    {
        UiIn wh;
        memset(&wh, 0, sizeof wh);
        wh.mx = 600.0f;
        wh.my = 300.0f;
        wh.wheel = -2;
        screens_draw(a, &wh);
    }
    ui_frame(a, 600, 300, 0, 0, 0); /* idle frame after wheel */
    f += check("graphics: mouse-wheel scroll stays scrolled on idle frame", a->scroll_y[SCR_GRAPHICS] > 50.0f, 1);
    /* Carbon P1-1 + R2 P2: clicking sidebar while inline-editing EDIT_ADDR commits text & switches screen */
    a->screen = SCR_ONLINE;
    a->focus[SCR_ONLINE] = 4;
    snprintf(a->edit_backup, sizeof a->edit_backup, "%s", "192.168.1.1:7845");
    snprintf(a->cfg.net_join, sizeof a->cfg.net_join, "%s", "10.0.0.2:7845");
    a->edit = 2; /* EDIT_ADDR */
    a->osk_idx = -1; /* desktop mouse inline edit (no OSK modal) */
    a->sidebar_focus = 0;
    ui_frame(a, 120, 75, 1, 0, 0); /* click HOME in left sidebar */
    f += check("online: clicking sidebar while inline-editing commits EDIT_ADDR & switches screen",
               a->edit == 0 && a->screen == SCR_HOME && strcmp(a->cfg.net_join, "10.0.0.2:7845") == 0, 1);
    /* Carbon P1-3: clicking Band 3 stepper on Starting lives steps value without disabling mod */
    {
        int ml = mods_find("lives");
        a->screen = SCR_MODS;
        a->scroll_y[SCR_MODS] = 0.0f;
        a->sidebar_focus = 0;
        mods_enable(ml, 1);
        mods_set_value(ml, 5);
        ui_frame(a, -1, -1, 0, 0, 0);
        /* Card 1 (index 1, top-right column: x = 330 + 448 = 778, y = 128, cw = 432, card_h = 128)
         * Stepper rect: x + cw - 96 = 1114..1200, y + card_h - 36 = 220..248; right half increments */
        ui_frame(a, 1180, 232, 1, 0, 0);
        f += check("mods: clicking right half of Starting lives stepper increments value & keeps enabled",
                   mods_enabled(ml) == 1 && mods_value(ml) == 6, 1);
        ui_frame(a, 1130, 232, 1, 0, 0);
        f += check("mods: clicking left half of Starting lives stepper decrements value & keeps enabled",
                   mods_enabled(ml) == 1 && mods_value(ml) == 5, 1);
        mods_enable(ml, 0);
    }
    printf("%s\n", f ? "FAIL" : "PASS");
    return f ? 1 : 0;
}

static void stick(UiIn *in, int axis, int value, int *held, Uint64 *next_rep, Uint64 now_ms)
{
    int dir = *held;
    if (value > 20000)
        dir = 1;
    else if (value < -20000)
        dir = -1;
    else if (value > -10000 && value < 10000)
        dir = 0;
    if (dir != *held) {
        *held = dir;
        *next_rep = now_ms + 350ULL;
        if (dir) {
            if (axis == SDL_GAMEPAD_AXIS_LEFTX)
                in->nav_x = dir;
            else
                in->nav_y = dir;
        }
    }
}

int main(int argc, char **argv)
{
    static App app;
    App *a = &app;
    SDL_Window *win;
    SDL_Renderer *r;
    const char *shot = NULL, *shot_out = NULL, *rom_arg = NULL, *romcheck_arg = NULL, *scan_arg = NULL,
               *update_arg = NULL;
    int shot_w = KIT_W, shot_h = KIT_H, demo = 0, launch = 0, fullscreen = 0, i, rc = 0;
    int held_x = 0, held_y = 0, pad = 0, selftest = 0, uitest = 0, want_console = 0, win_w = KIT_W, win_h = KIT_H;
    Uint64 rep_x_ms = 0, rep_y_ms = 0;

    for (i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--ui-shot") && i + 2 < argc) {
            shot = argv[++i];
            shot_out = argv[++i];
            if (i + 2 < argc && argv[i + 1][0] != '-') {
                shot_w = atoi(argv[++i]);
                shot_h = atoi(argv[++i]);
            }
        } else if (!strcmp(argv[i], "--demo"))
            demo = 1;
        else if (!strcmp(argv[i], "--launch-game"))
            launch = 1;
        else if (!strcmp(argv[i], "--selftest"))
            selftest = 1;
        else if (!strcmp(argv[i], "--ui-test"))
            uitest = 1;
        else if (!strcmp(argv[i], "--console"))
            want_console = 1;
        else if (!strcmp(argv[i], "--rom-check") && i + 1 < argc)
            romcheck_arg = argv[++i];
        else if (!strcmp(argv[i], "--scan") && i + 1 < argc)
            scan_arg = argv[++i];
        else if (!strcmp(argv[i], "--update-json") && i + 1 < argc)
            update_arg = argv[++i];
        else if (!strcmp(argv[i], "--update-live")) /* one real check, by hand only (the gate never uses it) */
            update_arg = "";
        else if (!strcmp(argv[i], "--fullscreen"))
            fullscreen = 1;
        else if ((!strcmp(argv[i], "--rom") || !strcmp(argv[i], "--game")) && i + 1 < argc)
            rom_arg = argv[++i];
        else if (!strncmp(argv[i], "--rom=", 6))
            rom_arg = argv[i] + 6;
        else if (!strncmp(argv[i], "--game=", 7))
            rom_arg = argv[i] + 7;
        else if ((!strcmp(argv[i], "--config-dir") || !strcmp(argv[i], "--data")) && i + 1 < argc)
            config_set_dir(argv[++i]);
        else if (!strncmp(argv[i], "--config-dir=", 13))
            config_set_dir(argv[i] + 13);
        else if (!strncmp(argv[i], "--data=", 7))
            config_set_dir(argv[i] + 7);
    }
    if (!rom_arg) {
        const char *env_rom = getenv("BTDD_ROM");
        if (env_rom && env_rom[0])
            rom_arg = env_rom;
    }
    console_setup(want_console); /* GUI program: print to the starting terminal (or --console) */
    if (update_arg && !update_arg[0]) {
        static Update u;
        if (update_managed_externally()) {
            printf("updates disabled (managed by RecompLauncher)\n");
            return 0;
        }
        update_init(&u, ".");
        update_start(&u, 1);
        update_wait(&u);
        printf("ours: %s\ntag: %s\nnewer: %d\nasset: %s\nsha256: %s\n", LAUNCHER_VERSION,
               u.tag[0] ? u.tag : "(none)", update_newer(u.tag, LAUNCHER_VERSION),
               u.rel.asset_name[0] ? u.rel.asset_name : "(none)",
               u.rel.asset_sha256[0] ? u.rel.asset_sha256 : "(sums-fallback)");
        return u.tag[0] ? 0 : 1;
    }
    if (update_arg) { /* what the update check makes of a release JSON (tests feed canned files: no network) */
        size_t len;
        char *json = SDL_LoadFile(update_arg, &len), tag[32];
        int ok = json && update_parse(json, tag, sizeof tag) == 0;
        printf("ours: %s\ntag: %s\nnewer: %d\n", LAUNCHER_VERSION, ok ? tag : "(none)", ok && update_newer(tag, LAUNCHER_VERSION));
        SDL_free(json);
        return ok ? 0 : 1;
    }
    if (scan_arg) { /* the "look for it for me" search over one folder (tests) */
        static RomScan s;
        const char *roots[2];
        char found[ROMSCAN_MAX][1024];
        int n = 0, k, checked = 0;
        roots[0] = scan_arg;
        roots[1] = NULL;
        s.roots = roots;
        romscan_start(&s);
        romscan_wait(&s);
        romscan_get(&s, found, &n, NULL, 0, &checked);
        for (k = 0; k < n; k++)
            printf("found: %s\n", found[k]);
        printf("scan: %d found, %d files checked\n", n, checked);
        return 0;
    }
    if (romcheck_arg) { /* what the first-run checklist would say about this file (tests) */
        char t[200], h[200];
        RomCheck c = romcheck_file(romcheck_arg, t, sizeof t, h, sizeof h);
        printf("rom-check: %s: %s %s\n", romcheck_code(c), t, h);
        return 0;
    }
    if (shot_w < 64 || shot_h < 36)
        shot_w = KIT_W, shot_h = KIT_H;

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
        SDL_Log("SDL_Init: %s", SDL_GetError());
        return 1;
    }
    app_init(a, argv[0], demo || uitest); /* --ui-test never saves settings */
    if (selftest) { /* the first-run checklist without a window; prints each step (tests, check_all) */
        static const char *const st[] = {"wait", "run", "done", "skipped", "FAIL"};
        int fails = 0;
        if (rom_arg) /* picks this ROM (.nes or .zip) as the dialog would; saves it to btdd.cfg */
            app_set_rom(a, rom_arg);
        else
            app_start_first_run(a, STEP_VERIFY);
        if (a->worker)
            SDL_WaitThread(a->worker, NULL);
        a->worker = NULL;
        for (i = STEP_VERIFY; i < STEP_COUNT; i++) {
            Step s;
            app_step_get(a, i, &s);
            printf("step %d: %s  %s\n", i + 1, st[s.state], s.note);
            fails += s.state == STEP_FAIL || s.state == STEP_WAIT;
        }
        printf("ready: %s\n", app_ready(a) ? "yes" : "no");
        app_quit(a);
        SDL_Quit();
        return fails || !app_ready(a) ? 1 : 0;
    }
    if (launch) {
        if (rom_arg && rom_arg[0] && !demo && (strcmp(a->cfg.rom, rom_arg) != 0 || !app_ready(a))) {
            app_set_rom(a, rom_arg);
            if (a->worker) {
                SDL_WaitThread(a->worker, NULL);
                a->worker = NULL;
            }
        }
        rc = app_ready(a) ? app_launch_game(a, "Play (from --launch-game)", NULL) : 1;
        if (rc)
            SDL_Log("not ready: pick and check the ROM in the launcher first");
        a->game = NULL; /* leave it running */
        app_quit(a);
        SDL_Quit();
        return rc ? 1 : 0;
    }
    {
        /* opens at the 1280x720 design size (smaller only on small desktops); text stays sharp when resized */
        SDL_Rect ub;
        float f = 1.0f;
        if (!shot && !uitest && SDL_GetDisplayUsableBounds(SDL_GetPrimaryDisplay(), &ub)) {
            float fx = 0.95f * (float)ub.w / KIT_W, fy = 0.95f * (float)ub.h / KIT_H;
            f = fx < fy ? fx : fy;
            f = f > 1.0f ? 1.0f : f < 0.5f ? 0.5f : f;
        }
        win_w = (int)(KIT_W * f);
        win_h = (int)(KIT_H * f);
    }
    if (!SDL_CreateWindowAndRenderer("Pond to Pavement", win_w, win_h,
                                     SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY |
                                         (fullscreen && !shot && !uitest ? SDL_WINDOW_FULLSCREEN : 0) |
                                         (shot || uitest ? SDL_WINDOW_HIDDEN : 0),
                                     &win, &r)) {
        SDL_Log("window: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    SDL_SetWindowMinimumSize(win, 640, 360);
    if (!shot && !uitest)
        SDL_RaiseWindow(win);
    video_set_icon(win);
    SDL_SetRenderVSync(r, 1);
    screens_set_window(win);
    if (kit_init(r, a->font_dir) != 0)
        SDL_Log("%s", kit_error());
    theme_init();
    {
        char art[1200];
        snprintf(art, sizeof art, "%s/../art/emblem.png", a->font_dir);
        if (theme_load_logo(art) != 0)
            SDL_Log("no emblem artwork (%s): using the drawn one", art);
        snprintf(art, sizeof art, "%s/../art/icon.png", a->font_dir);
        theme_load_icon(art);
    }
    a->focus[SCR_HOME] = -1; /* draw_home snaps initial focus to PLAY! regardless of update banner */

    if (uitest)
        rc = ui_test(a);
    else if (shot) {
        rc = ui_shot(a, r, shot, shot_out, shot_w, shot_h);
        if (rc == 0)
            printf("wrote %s\n", shot_out);
    } else {
        SDL_SetRenderLogicalPresentation(r, KIT_W, KIT_H, SDL_LOGICAL_PRESENTATION_LETTERBOX);
        if (rom_arg && rom_arg[0] && !demo && (strcmp(a->cfg.rom, rom_arg) != 0 || !app_ready(a))) {
            app_set_rom(a, rom_arg);
            if (a->worker) {
                SDL_WaitThread(a->worker, NULL);
                a->worker = NULL;
            }
        }
        if (!app_ready(a)) {
            a->screen = SCR_FIRST_RUN;
            if (a->cfg.rom[0])
                app_start_first_run(a, STEP_VERIFY);
        }
        SDL_Gamepad *pads[8] = {0};
        while (!a->quit) {
            SDL_Event e;
            UiIn in;
            int got;
            memset(&in, 0, sizeof in);
            in.pad = pad;
            got = SDL_WaitEventTimeout(&e, a->game ? 100 : 15);
            while (got) {
                SDL_ConvertEventToRenderCoordinates(r, &e);
                switch (e.type) {
                case SDL_EVENT_QUIT: a->quit = 1; break;
                case SDL_EVENT_KEY_DOWN: {
                    SDL_Scancode sc = e.key.scancode;
                    pad = in.pad = 0;
                    if (!e.key.repeat)
                        in.key = sc;
                    if (a->capture)
                        break;
                    /* Ignore auto-repeat on navigation keys so 2-item screens never bounce back */
                    if (e.key.repeat && (sc == SDL_SCANCODE_UP || sc == SDL_SCANCODE_DOWN ||
                                         sc == SDL_SCANCODE_LEFT || sc == SDL_SCANCODE_RIGHT ||
                                         sc == SDL_SCANCODE_TAB))
                        break;
                    switch (sc) {
                    case SDL_SCANCODE_UP: in.nav_y = -1; break;
                    case SDL_SCANCODE_DOWN: in.nav_y = 1; break;
                    case SDL_SCANCODE_LEFT: in.nav_x = -1; break;
                    case SDL_SCANCODE_RIGHT: in.nav_x = 1; break;
                    case SDL_SCANCODE_TAB: in.nav_y = (e.key.mod & SDL_KMOD_SHIFT) ? -1 : 1; break;
                    case SDL_SCANCODE_RETURN: case SDL_SCANCODE_KP_ENTER: in.accept = 1; in.enter = 1; break;
                    case SDL_SCANCODE_SPACE: if (!a->edit) in.accept = 1; break;
                    case SDL_SCANCODE_ESCAPE: in.back = 1; break;
                    case SDL_SCANCODE_PAGEUP: in.page = -1; break;
                    case SDL_SCANCODE_PAGEDOWN: in.page = 1; break;
                    case SDL_SCANCODE_F5: in.play = 1; break;
                    case SDL_SCANCODE_BACKSPACE: in.backspace = 1; break;
                    case SDL_SCANCODE_V: if (e.key.mod & SDL_KMOD_CTRL) in.paste = 1; break;
                    default: break;
                    }
                    break;
                }
                case SDL_EVENT_TEXT_INPUT:
                    pad = in.pad = 0;
                    if (strlen(in.text) + strlen(e.text.text) < sizeof in.text)
                        strcat(in.text, e.text.text);
                    break;
                case SDL_EVENT_MOUSE_MOTION:
                    in.mouse_moved = 1;
                    break;
                case SDL_EVENT_MOUSE_BUTTON_DOWN:
                    if (e.button.button == SDL_BUTTON_LEFT) {
                        in.click = 1;
                        if (!a->edit) /* keep pad OSK active if user clicks an OSK key with mouse */
                            pad = in.pad = 0;
                    }
                    break;
                case SDL_EVENT_MOUSE_WHEEL:
                    in.wheel += (e.wheel.y > 0) ? 1 : (e.wheel.y < 0 ? -1 : 0);
                    break;
                case SDL_EVENT_GAMEPAD_ADDED: {
                    int pi;
                    for (pi = 0; pi < 8; pi++)
                        if (!pads[pi]) {
                            pads[pi] = SDL_OpenGamepad(e.gdevice.which);
                            break;
                        }
                    break;
                }
                case SDL_EVENT_GAMEPAD_REMOVED: {
                    int pi;
                    for (pi = 0; pi < 8; pi++)
                        if (pads[pi] && SDL_GetGamepadID(pads[pi]) == e.gdevice.which) {
                            SDL_CloseGamepad(pads[pi]);
                            pads[pi] = NULL;
                            break;
                        }
                    a->capture = 0;
                    screens_cancel_edit(a);
                    held_x = held_y = 0;
                    {
                        int any_pad = 0;
                        for (pi = 0; pi < 8; pi++)
                            if (pads[pi])
                                any_pad = 1;
                        if (!any_pad)
                            pad = in.pad = 0;
                    }
                    break;
                }
                case SDL_EVENT_GAMEPAD_BUTTON_DOWN: {
                    int pi, chord_quit = 0;
                    pad = in.pad = 1;
                    /* Back (Select) + Start pressed together exits the launcher cleanly (Batocera / handhelds) */
                    if (a->screen != SCR_PADCHECK && !a->game &&
                        (e.gbutton.button == SDL_GAMEPAD_BUTTON_START || e.gbutton.button == SDL_GAMEPAD_BUTTON_BACK)) {
                        for (pi = 0; pi < 8; pi++) {
                            if (pads[pi] && SDL_GetGamepadID(pads[pi]) == e.gbutton.which &&
                                SDL_GetGamepadButton(pads[pi], SDL_GAMEPAD_BUTTON_BACK) &&
                                SDL_GetGamepadButton(pads[pi], SDL_GAMEPAD_BUTTON_START)) {
                                chord_quit = 1;
                                break;
                            }
                        }
                    }
                    if (chord_quit) {
                        a->quit = 1;
                        break;
                    }
                    switch (e.gbutton.button) {
                    case SDL_GAMEPAD_BUTTON_DPAD_UP: in.nav_y = -1; break;
                    case SDL_GAMEPAD_BUTTON_DPAD_DOWN: in.nav_y = 1; break;
                    case SDL_GAMEPAD_BUTTON_DPAD_LEFT: in.nav_x = -1; break;
                    case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: in.nav_x = 1; break;
                    case SDL_GAMEPAD_BUTTON_SOUTH: in.accept = 1; in.enter = 1; break;
                    case SDL_GAMEPAD_BUTTON_WEST: in.west = 1; break;
                    case SDL_GAMEPAD_BUTTON_EAST:
                    case SDL_GAMEPAD_BUTTON_GUIDE: in.back = 1; break;
                    case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: in.page = -1; break;
                    case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: in.page = 1; break;
                    case SDL_GAMEPAD_BUTTON_START: in.play = 1; break;
                    default: break;
                    }
                    break;
                }
                case SDL_EVENT_GAMEPAD_AXIS_MOTION: {
                    int prev_nx = in.nav_x, prev_ny = in.nav_y;
                    if (e.gaxis.axis == SDL_GAMEPAD_AXIS_LEFTX)
                        stick(&in, e.gaxis.axis, e.gaxis.value, &held_x, &rep_x_ms, SDL_GetTicks());
                    else if (e.gaxis.axis == SDL_GAMEPAD_AXIS_LEFTY)
                        stick(&in, e.gaxis.axis, e.gaxis.value, &held_y, &rep_y_ms, SDL_GetTicks());
                    if (in.nav_x != prev_nx || in.nav_y != prev_ny)
                        pad = in.pad = 1;
                    break;
                }
                case SDL_EVENT_DROP_FILE:
                    if (e.drop.data)
                        screens_drop_file(a, e.drop.data);
                    break;
                default: break;
                }
                got = SDL_PollEvent(&e);
            }
            {
                float mx, my;
                SDL_GetMouseState(&mx, &my);
                SDL_RenderCoordinatesFromWindow(r, mx, my, &in.mx, &in.my);
            }
            {
                Uint64 now_ms = SDL_GetTicks();
                if (!a->capture) {
                    if (held_y && now_ms >= rep_y_ms) {
                        in.nav_y = held_y;
                        rep_y_ms = now_ms + 120ULL;
                    }
                    if (held_x && now_ms >= rep_x_ms) {
                        in.nav_x = held_x;
                        rep_x_ms = now_ms + 120ULL;
                    }
                }
            }
            a->now = (double)SDL_GetTicks() / 1000.0;
            app_poll(a);
            screens_poll(a);
            {
                int ow = KIT_W, oh = KIT_H;
                float sx, sy;
                SDL_GetCurrentRenderOutputSize(r, &ow, &oh);
                sx = (float)ow / KIT_W;
                sy = (float)oh / KIT_H;
                kit_set_pixel_scale(sx < sy ? sx : sy);
            }
            SDL_SetRenderDrawColor(r, 0x0b, 0x0b, 0x14, 255);
            SDL_RenderClear(r);
            screens_draw(a, &in);
            SDL_RenderPresent(r);
        }
        {
            int pi;
            for (pi = 0; pi < 8; pi++)
                if (pads[pi])
                    SDL_CloseGamepad(pads[pi]);
        }
    }
    theme_quit();
    kit_quit();
#if defined(__linux__) || defined(_WIN32)
    const int game_active = a->game != NULL; /* app_quit releases the process handle */
#endif
    app_quit(a);
    SDL_DestroyRenderer(r);
    SDL_DestroyWindow(win);
    SDL_Quit();
#ifdef __linux__
    if (a->upd.pending_install[0] && !update_managed_externally()) {
        if (game_active || update_linux_apply(a->upd.exe_dir, a->upd.pending_install) != 0)
            return 1;
    }
#elif defined(_WIN32)
    if (a->upd.pending_install[0] && !update_managed_externally()) {
        if (game_active || update_win_apply(a->upd.exe_dir, a->upd.pending_install) != 0)
            return 1;
    }
#endif
    return rc;
}
