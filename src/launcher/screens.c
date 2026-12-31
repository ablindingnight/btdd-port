#include "screens.h"
#include "net/joincode.h"
#include "theme.h"
#include "mods/mods.h"
#ifdef BTDD_HAVE_M15
#include "game/m15.h"
#endif
#include "nes/apu.h"
#include "platform/gpu.h"
#include "platform/audio_dsp.h"
#include "platform/pace.h"
#include "platform/hdpack.h"
#include "platform/video.h"
#include "platform/menu.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---------------------------------------------------------------- immediate-mode focus */
typedef struct It {
    int idx, focused, hot, activate, dx;
    int clicked; /* activated by a mouse click (controls inside the row use the click position) */
} It;

static struct {
    App *a;
    UiIn *in;
    int scr, n;
    int n_prev[SCR_COUNT], prev_foc[SCR_COUNT], prev_foc_init;
    int nav_x_used;
    int sidebar_cur;
    int in_scroll;         /* 1 while drawing inside the clipped settings panel viewport */
    float vp_y0, vp_y1;    /* visible panel viewport vertical bounds */
    float foc_y0, foc_y1;  /* focused item's content Y bounds for auto-scroll */
    int has_foc_bounds;
    SDL_Window *win;
} U;

static char pending_rom[1024];
static SDL_AtomicInt pending_flag;

void screens_set_window(SDL_Window *w) { U.win = w; }

static const char *const SCR_NAMES[SCR_COUNT] = {"home", "first-run", "display", "graphics", "audio", "controls",
                                                 "gameplay", "mods", "online", "builds", "logs", "facts", "about", "simple",
                                                 "pad-check", "in-game"};
Screen screen_from_name(const char *n)
{
    int i;
    for (i = 0; i < SCR_COUNT; i++)
        if (!strcmp(n, SCR_NAMES[i]))
            return (Screen)i;
    return SCR_COUNT;
}
const char *screen_name(Screen s) { return s < SCR_COUNT ? SCR_NAMES[s] : "?"; }

static int inside(float x, float y, float w, float h)
{
    return U.in->mx >= x && U.in->mx < x + w && U.in->my >= y && U.in->my < y + h;
}

static It item(float x, float y, float w, float h)
{
    It it;
    int *f = &U.a->focus[U.scr];
    int osk_modal = (U.a->edit != 0 && U.a->osk_idx >= 0);
    int modal = (osk_modal || U.a->capture != 0);
    int blocked = U.a->sidebar_focus || modal;
    int vis = !U.in_scroll || (U.in->my >= U.vp_y0 && U.in->my <= U.vp_y1);
    it.idx = U.n++;
    it.hot = !modal && vis && inside(x, y, w, h);
    if (it.hot && U.in->mouse_moved && !blocked)
        *f = it.idx;
    it.focused = !blocked && *f == it.idx;
    if (it.focused && U.in_scroll) {
        U.foc_y0 = y;
        U.foc_y1 = y + h;
        U.has_foc_bounds = 1;
    }
    it.clicked = it.hot && U.in->click;
    it.activate = (it.focused && U.in->accept) || it.clicked;
    it.dx = it.focused ? U.in->nav_x : 0;
    if (it.activate) {
        if (it.clicked)
            U.a->sidebar_focus = 0;
        U.in->accept = 0;
        U.in->click = 0;
        *f = it.idx;
    }
    return it;
}

static void screens_commit_edit(App *a);

static void go(Screen s)
{
    if (U.a->edit && U.a->osk_idx < 0)
        screens_commit_edit(U.a);
    else
        screens_cancel_edit(U.a);
    U.a->screen = s;
    U.a->capture = 0;
    U.a->sidebar_focus = 0;
    if (s < SCR_COUNT)
        U.a->scroll_y[s] = 0.0f;
}

static double T(void) { return U.a->now; }

/* ---------------------------------------------------------------- shared pieces */
static void hints(const char *a_word)
{
    float x = KIT_W - 28, y = KIT_H - 36;
    const char *k_a = U.in->pad ? "A" : "ENTER", *k_b = U.in->pad ? "B" : "ESC";
    const char *k_l = U.in->pad ? "LB" : "PGUP", *k_r = U.in->pad ? "RB" : "PGDN";
    float w;
    theme_footer_dock();
    if (U.in->pad && U.scr != SCR_PADCHECK) {
        w = kit_text_width(FONT_LABEL, 17, "quit");
        x -= w;
        kit_text(FONT_LABEL, 17, x, y + 2, "quit", C_PAPER, 0.95f, ALIGN_LEFT);
        x -= theme_key_width("SEL+START", 24) + 6;
        theme_key(x, y, "SEL+START", 24);
        x -= 16;
    }
    if (U.scr >= SCR_FIRST_SETTINGS && U.scr != SCR_PADCHECK) {
        if (U.in->pad) {
            const char *sw = U.a->sidebar_focus ? "content" : "rail";
            const char *sk = U.a->sidebar_focus ? "RIGHT" : "X";
            w = kit_text_width(FONT_LABEL, 17, sw);
            x -= w;
            kit_text(FONT_LABEL, 17, x, y + 2, sw, C_PAPER, 0.95f, ALIGN_LEFT);
            x -= theme_key_width(sk, 24) + 6;
            theme_key(x, y, sk, 24);
            x -= 16;
        }
        w = kit_text_width(FONT_LABEL, 17, "page");
        x -= w;
        kit_text(FONT_LABEL, 17, x, y + 2, "page", C_PAPER, 0.95f, ALIGN_LEFT);
        x -= theme_key_width(k_r, 24) + 6;
        theme_key(x, y, k_r, 24);
        x -= theme_key_width(k_l, 24) + 4;
        theme_key(x, y, k_l, 24);
        x -= 16;
    }
    w = kit_text_width(FONT_LABEL, 17, "home");
    x -= w;
    kit_text(FONT_LABEL, 17, x, y + 2, "home", C_PAPER, 0.95f, ALIGN_LEFT);
    x -= theme_key_width(k_b, 24) + 6;
    theme_key(x, y, k_b, 24);
    x -= 16;
    w = kit_text_width(FONT_LABEL, 17, a_word);
    x -= w;
    kit_text(FONT_LABEL, 17, x, y + 2, a_word, C_PAPER, 0.95f, ALIGN_LEFT);
    x -= theme_key_width(k_a, 24) + 6;
    theme_key(x, y, k_a, 24);
}

static void toast(void)
{
    if (U.a->toast[0] && U.a->now < U.a->toast_until) {
        float w = kit_text_width(FONT_LABEL, 18, U.a->toast) + 32;
        theme_box((KIT_W - w) / 2, 60, w, 38, C_CYAN, 3, 5);
        kit_text(FONT_LABEL, 18, KIT_W / 2, 67, U.a->toast, C_INK, 1, ALIGN_CENTER);
    }
}

static void game_running_banner(void)
{
    if (U.a->game) {
        const char *t = "GAME RUNNING  ·  close the game window to come back";
        float w = kit_text_width(FONT_LABEL, 18, t) + 36;
        theme_box((KIT_W - w) / 2, KIT_H - 92, w, 36, C_YELLOW, 3, 5);
        kit_text(FONT_LABEL, 18, KIT_W / 2, KIT_H - 85, t, C_INK, 1, ALIGN_CENTER);
    }
}

static void open_rom_dialog(void);

/* ---------------------------------------------------------------- HOME */
static void home_row(float y, float deg, const char *label, const char *value, const char *badge, Rgb badge_c,
                     const char *small, const char *action, int *act)
{
    const ThemePalette *P = theme_pal();
    float x = 60, w = 684, h = 64, bx;
    It it;
    kit_push();
    kit_rotate_at(deg, x + w / 2, y + h / 2);
    theme_box(x, y, w, h, P->panel, 3, 6);
    kit_text(FONT_LABEL, 18, x + 18, y + 20, label, P->accent, 1, ALIGN_LEFT);
    bx = x + 168 + kit_text(FONT_LABEL, 23, x + 168, y + 6, value, P->text, 1, ALIGN_LEFT);
    if (badge)
        theme_badge(bx + 10, y + 8, badge, badge_c, badge_c == C_RED ? C_PAPER : C_INK);
    {
        char s[120];
        size_t n;
        snprintf(s, sizeof s, "%s", small);
        n = strlen(s);
        while (n > 6 && kit_text_width(FONT_BODY, 16, s) > 380) { /* keep the end of long paths */
            memmove(s + 3, s + 6, strlen(s + 6) + 1);
            s[0] = s[1] = s[2] = '.';
            n = strlen(s);
        }
        kit_text(FONT_BODY, 16, x + 168, y + 36, s, P->text_dim, 1.0f, ALIGN_LEFT);
    }
    {
        float aw = kit_text_width(FONT_DISPLAY, 20, action), ax = x + w - 18 - aw;
        float hit_w = aw + 32 > 124 ? aw + 32 : 124;
        it = item(x + w - hit_w, y, hit_w, h);
        if (it.focused) {
            kit_rect(ax - 8, y + 14, aw + 16, 36, C_YELLOW, 1);
            kit_frame(ax - 8, y + 14, aw + 16, 36, 2, C_INK, 1);
        }
        kit_text(FONT_DISPLAY, 20, ax, y + 19, action, it.focused ? C_INK : P->text, 1, ALIGN_LEFT);
        kit_rect(ax, y + 46, aw, 3, it.focused ? C_INK : P->accent, 1);
    }
    kit_pop();
    *act = it.activate;
}

/* Home banner: the one-time "check for new versions?" question, then "version X is available" with explicit
 * UPGRADE NOW (download + SHA-256 verify + apply) and RELEASES PAGE fallback. Nothing is ever downloaded
 * automatically without the player clicking UPGRADE NOW. */
static void update_banner(App *a, float by)
{
    const ThemePalette *P = theme_pal();
    char msg[160], st[160];
    int ph = UPD_IDLE;
    uint64_t done = 0, total = 0;
    update_snapshot(&a->upd, &ph, &done, &total, st, sizeof st);

    if (update_blocks_play(ph)) {
        float frac = (total > 0 && done <= total) ? (float)((double)done / (double)total)
                     : (ph == UPD_VERIFYING || ph == UPD_APPLYING || ph == UPD_READY_TO_QUIT) ? 1.0f
                                                                                              : 0.0f;
        theme_box(60, by, 760, 66, C_YELLOW, 3, 5);
        kit_text(FONT_LABEL, 19, 78, by + 8, st[0] ? st : "UPGRADING...", C_INK, 1, ALIGN_LEFT);
        kit_rect(78, by + 40, 724, 14, C_CARD, 1);
        if (frac > 0.0f)
            kit_rect(78, by + 40, 724.0f * frac, 14, C_GREEN_HI, 1);
        kit_frame(78, by + 40, 724, 14, 2, C_INK, 1);
        return;
    }

    if (update_managed_externally())
        return;
    if (a->updates < 0 && !app_update_available(a)) {
        It y = item(596, by + 13, 102, 40), n = item(708, by + 13, 102, 40);
        theme_box(60, by, 760, 66, P->panel, 3, 5);
        kit_text(FONT_LABEL, 19, 78, by + 8, "CHECK FOR NEW VERSIONS?", P->text, 1, ALIGN_LEFT);
        kit_text(FONT_BODY, 16, 78, by + 37, "Asks GitHub once a day. Nothing downloads automatically.",
                 P->text_dim, 1.0f, ALIGN_LEFT);
        theme_button(596, by + 13, 102, 40, "YES", C_YELLOW, C_INK, y.focused, 0);
        theme_button(708, by + 13, 102, 40, "NO", P->card, P->text, n.focused, 0);
        if (y.activate) {
            app_set_updates(a, 1);
            app_toast(a, "Update checks on: once a day");
        } else if (n.activate) {
            app_set_updates(a, 0);
            app_toast(a, "No update checks (Settings > About can turn them on)");
        }
    } else if (app_update_available(a)) {
        const char *t = a->update_tag + (a->update_tag[0] == 'v' || a->update_tag[0] == 'V');
        int can_up = update_can_upgrade(&a->upd);
        theme_box(60, by, 760, 66, C_YELLOW, 3, 5);
        snprintf(msg, sizeof msg, "VERSION %s IS AVAILABLE", t);
        kit_text(FONT_LABEL, 21, 78, by + 8, msg, C_INK, 1, ALIGN_LEFT);
        kit_text(FONT_BODY, 16, 78, by + 38,
                 ph == UPD_ERROR && st[0] ? st : "Current: " LAUNCHER_VERSION " · SHA-256 verified upgrade",
                 C_INK, 1, ALIGN_LEFT);
        if (can_up) {
            It up = item(498, by + 13, 162, 40);
            It g = item(670, by + 13, 138, 40);
            theme_button(498, by + 13, 162, 40, "UPGRADE NOW", C_GREEN_HI, C_INK, up.focused, 0);
            theme_button(670, by + 13, 138, 40, "RELEASES", C_CARD, C_INK, g.focused, 0);
            if (up.activate)
                app_start_upgrade(a);
            if (g.activate)
                SDL_OpenURL(UPDATE_PAGE);
        } else {
            It g = item(636, by + 13, 172, 40);
            theme_button(636, by + 13, 172, 40, "RELEASES PAGE", C_CARD, C_INK, g.focused, 0);
            if (g.activate)
                SDL_OpenURL(UPDATE_PAGE);
        }
    }
}

static void draw_home(void)
{
    App *a = U.a;
    const ThemePalette *P = theme_pal();
    int act[3], i;
    static const char *const tabs[6] = {"SETTINGS", "CONTROLS", "MODS", "ONLINE", "LOGS", "ABOUT"};
    static const Screen tab_to[6] = {SCR_DISPLAY, SCR_CONTROLS, SCR_MODS, SCR_ONLINE, SCR_LOGS, SCR_ABOUT};
    char build_small[160], game_small[1100];
    float x;
    const char *rom = a->cfg.rom;
    const char *base = strrchr(rom, '\\');
    if (!base || (strrchr(rom, '/') && strrchr(rom, '/') > base))
        base = strrchr(rom, '/');
    base = base ? base + 1 : rom;

    theme_backdrop(T(), 0);
    theme_titlebar(NULL, "v" LAUNCHER_VERSION);

    /* Top bar right-side utility pills: DID YOU KNOW?, Theme toggle, and unmistakable QUIT */
    {
        float ux = KIT_W - 22;
        const char *ql = "QUIT";
        const char *tl = a->theme_mode ? "OLED" : "ENAMEL";
        const char *fl = "DID YOU KNOW?";
        float qw = kit_text_width(FONT_LABEL, 16, ql) + 22;
        float tw = kit_text_width(FONT_LABEL, 16, tl) + 24;
        float fw = kit_text_width(FONT_LABEL, 16, fl) + 24;
        It q = item(ux - qw, 8, qw, 32);
        ux -= qw + 8;
        It tm = item(ux - tw, 8, tw, 32);
        ux -= tw + 8;
        It ff = item(ux - fw, 8, fw, 32);

        theme_box(KIT_W - 22 - qw, 8, qw, 32, q.focused ? C_YELLOW : C_RED, 2, 0);
        kit_text(FONT_LABEL, 16, KIT_W - 22 - qw * 0.5f, 14, ql, q.focused ? C_INK : C_PAPER, 1, ALIGN_CENTER);

        theme_box(KIT_W - 22 - qw - 8 - tw, 8, tw, 32, tm.focused ? C_YELLOW : (a->theme_mode ? 0x1b253b : P->rail_idle), 2, 0);
        kit_text(FONT_LABEL, 16, KIT_W - 22 - qw - 8 - tw * 0.5f, 14, tl, tm.focused ? C_INK : C_PAPER, 1, ALIGN_CENTER);

        theme_box(ux - fw, 8, fw, 32, ff.focused ? C_YELLOW : C_CYAN, 2, 0);
        kit_text(FONT_LABEL, 16, ux - fw * 0.5f, 14, fl, C_INK, 1, ALIGN_CENTER);

        if (q.activate)
            a->quit = 1;
        if (tm.activate) {
            app_set_theme(a, !a->theme_mode);
            theme_set_mode(a->theme_mode);
            app_toast(a, a->theme_mode ? "Theme: Midnight Arcade (OLED)" : "Theme: Enamel Print");
        }
        if (ff.activate)
            go(SCR_FACTS);
    }

    theme_sticker(60, 72, a->rom_ok ? (app_ready(a) ? "ROM VERIFIED · BUILD READY" : "ROM VERIFIED · FINISH SETUP")
                                    : "PICK YOUR ROM TO START",
                  -1.5f);
    kit_push();
    kit_rotate_at(-1.5f, 360, 200);
    kit_text_ink(FONT_DISPLAY, 64, 60, 114, "TWO BROTHERS,", C_PAPER, C_INK, 3, 5, 5, ALIGN_LEFT);
    kit_text_ink(FONT_DISPLAY, 64, 60, 174, "THREE TOADS...", C_PAPER, C_INK, 3, 5, 5, ALIGN_LEFT);
    kit_text_ink(FONT_DISPLAY, 64, 60, 234, "ZERO MERCY!", C_YELLOW, C_INK, 3, 5, 5, ALIGN_LEFT);
    kit_pop();

    snprintf(game_small, sizeof game_small, "%s · %s", rom[0] ? base : "no file yet", a->rom_msg);
    home_row(316, 0, "YOUR GAME", a->rom_ok ? "NES ROM, USA" : "No ROM yet", a->rom_ok ? "VERIFIED" : (rom[0] ? "CHECK" : NULL),
             a->rom_ok ? C_CYAN : C_RED, game_small, rom[0] ? "CHANGE" : "PICK", &act[0]);
    if (a->demo)
        snprintf(build_small, sizeof build_small, "built-in native C engine · self-check passed");
    else {
#ifdef BTDD_HAVE_M15
        snprintf(build_small, sizeof build_small, "%s · native C engine (%d routines)",
                 app_ready(a) ? "self-check passed" : "setup not finished", m15_routine_count());
#else
        char c[64];
        app_cache_info(a, c, sizeof c);
        snprintf(build_small, sizeof build_small, "%s · native cache %s", app_ready(a) ? "self-check passed" : "setup not finished", c);
#endif
    }
    home_row(392, 0, "YOUR BUILD", "Pond to Pavement " LAUNCHER_VERSION, NULL, 0, build_small, app_ready(a) ? "CHECK" : "SET UP", &act[1]);
    home_row(468, 0, "ONLINE", "2-player online", NULL, 0, "host a game, or join a friend by code or LAN IP", "HOST / JOIN", &act[2]);
    if (act[0])
        open_rom_dialog();
    if (act[1]) {
        go(SCR_FIRST_RUN);
        if (app_ready(a))
            app_start_first_run(a, STEP_COMPILE);
        else
            app_start_first_run(a, STEP_VERIFY);
    }
    if (act[2])
        go(SCR_ONLINE);
    update_banner(a, 558);

    /* Right hero column: upgraded Enamel Crest emblem + wordmark + Option 1 Beveled Arcade Plaque PLAY! */
    theme_emblem(1022, 206, 266);
    theme_logo(1022, 354, 48, 76, 1);

    /* Dedicated dark bottom dock (y=672..720): tabs on left, unified glyphs on right — ZERO collision! */
    theme_footer_dock();
    x = 24;
    for (i = 0; i < 6; i++) {
        float w = kit_text_width(FONT_LABEL, 17, tabs[i]) + 22;
        It it = item(x, 680, w, 32);
        theme_box(x, 680, w, 32, it.focused ? C_YELLOW : (P->dark ? 0x171e30 : P->rail_idle), 2, 0);
        kit_text(FONT_LABEL, 17, x + w * 0.5f, 685, tabs[i], it.focused ? C_INK : C_PAPER, 1, ALIGN_CENTER);
        if (it.activate)
            go(i == 0 && !a->advanced ? SCR_SIMPLE : tab_to[i]);
        x += w + 8;
    }

    {
        int play_idx = U.n;
        It it;
        int ready = app_ready(a);
        if (a->focus[SCR_HOME] < 0)
            a->focus[SCR_HOME] = play_idx;
        it = item(868, 560, 308, 74);
        theme_play_plaque(868, 560, 308, 74, "PLAY", U.in->pad ? "A" : "ENTER", ready, it.focused, T());
        if (it.activate) {
            if (ready)
                app_launch_game(a, "Play", NULL);
            else
                go(SCR_FIRST_RUN);
        }
        /* Unified right-aligned glyphs inside the bottom dock */
        {
            float rx = KIT_W - 24, hy = 684;
            if (U.in->pad) {
                float qw = kit_text_width(FONT_LABEL, 17, "quit");
                rx -= qw;
                kit_text(FONT_LABEL, 17, rx, hy + 2, "quit", C_PAPER, 0.95f, ALIGN_LEFT);
                rx -= theme_key_width("SEL+START", 24) + 6;
                theme_key(rx, hy, "SEL+START", 24);
                rx -= 16;
            }
            {
                const char *aw = U.a->focus[SCR_HOME] == play_idx ? "play" : "select";
                const char *ak = U.in->pad ? "A" : "ENTER";
                float aw_w = kit_text_width(FONT_LABEL, 17, aw);
                rx -= aw_w;
                kit_text(FONT_LABEL, 17, rx, hy + 2, aw, C_PAPER, 0.95f, ALIGN_LEFT);
                rx -= theme_key_width(ak, 24) + 6;
                theme_key(rx, hy, ak, 24);
            }
        }
    }
    game_running_banner();
}

/* ---------------------------------------------------------------- FIRST RUN */
static void draw_first_run(void)
{
    App *a = U.a;
#ifdef BTDD_HAVE_M15
    static const char *const titles[STEP_COUNT] = {"Pick your ROM", "Verify it", "Native C engine",
                                                   "Self-check", "Enhance my game", "Ready to play"};
#else
    static const char *const titles[STEP_COUNT] = {"Pick your ROM", "Verify it", "Compile the native build",
                                                   "Self-check", "Enhance my game", "Ready to play"};
#endif
    Step st[STEP_COUNT];
    int i, cur = 0;
    float y;
    char cap[48];
    for (i = 0; i < STEP_COUNT; i++)
        app_step_get(a, i, &st[i]);
    if (!a->cfg.rom[0])
        st[STEP_PICK].state = STEP_WAIT;
    else if (st[STEP_PICK].state == STEP_WAIT)
        st[STEP_PICK].state = STEP_DONE;
    for (i = 0; i < STEP_COUNT; i++)
        if (st[i].state == STEP_RUN || st[i].state == STEP_WAIT || st[i].state == STEP_FAIL) {
            cur = i;
            break;
        } else
            cur = STEP_COUNT - 1;

    theme_backdrop(T(), 0);
    theme_titlebar("FIRST RUN", "v" LAUNCHER_VERSION);
    snprintf(cap, sizeof cap, "STEP %d OF %d", cur + 1, STEP_COUNT);
    theme_sticker(60, 68, cap, -1.5f);
    kit_push();
    kit_rotate_at(-1.5f, 300, 166);
    kit_text_ink(FONT_DISPLAY, 74, 60, 102, "LET'S BUILD", C_PAPER, C_INK, 3, 5, 5, ALIGN_LEFT);
    kit_text_ink(FONT_DISPLAY, 74, 60, 174, "YOUR GAME.", C_YELLOW, C_INK, 3, 5, 5, ALIGN_LEFT);
    kit_pop();

    {
        const ThemePalette *P = theme_pal();
        theme_box(60, 260, 706, 396, P->panel, 3, 6);
        y = 272;
        for (i = 0; i < STEP_COUNT; i++) {
            float rowh = 63, alpha = st[i].state == STEP_WAIT ? 0.52f : 1.0f;
            char num[4];
            const char *note = st[i].note[0] ? st[i].note : "";
            static const char *const def_notes[STEP_COUNT] = {
                "Your .nes (or .zip holding it). Drag here or click the box on the right",
                "SHA-1 must match the USA cartridge",
#ifdef BTDD_HAVE_M15
                "Built-in native C engine — ready immediately",
#else
                "Turns your ROM's code into a PC program, about a minute",
#endif
                "Boot to the title; native and reference frames must match",
                "Upscaled tiles or a sprite pack. Optional",
                "",
            };
            if (!note[0])
                note = i == STEP_PICK && a->cfg.rom[0] ? a->cfg.rom : def_notes[i];
            kit_push();
            kit_alpha(alpha);
            snprintf(num, sizeof num, "%d", i + 1);
            kit_push();
            kit_rotate_at(-3, 98, y + rowh / 2);
            theme_box(78, y + 11, 40, 40,
                      st[i].state == STEP_DONE ? C_CYAN : st[i].state == STEP_RUN ? C_YELLOW : st[i].state == STEP_FAIL ? C_RED : P->card, 3, 0);
            kit_text(FONT_DISPLAY, 24, 98, y + 17, num, st[i].state == STEP_FAIL ? C_PAPER : C_INK, 1, ALIGN_CENTER);
            kit_pop();
            kit_text(FONT_LABEL, 20, 140, y + 8, titles[i], P->text, 1, ALIGN_LEFT);
            if (i == STEP_ENHANCE)
                theme_badge(140 + kit_text_width(FONT_LABEL, 20, titles[i]) + 10, y + 9, "OPTIONAL", C_GREY, C_INK);
            {
                char s[200];
                snprintf(s, sizeof s, "%s", note);
                while (strlen(s) > 8 && kit_text_width(FONT_BODY, 16, s) > 470) {
                    memmove(s + 3, s + 6, strlen(s + 6) + 1);
                    s[0] = s[1] = s[2] = '.';
                }
                kit_text(FONT_BODY, 16, 140, y + 34, s, P->text_dim, 1.0f, ALIGN_LEFT);
            }
            if (st[i].state == STEP_RUN)
                theme_halftone_bar(140, y + 51, 420, 11, st[i].progress < 0 ? 1.0f : st[i].progress, T(), 1);
            switch (st[i].state) {
            case STEP_DONE: theme_stamp(746, y + rowh / 2, i == STEP_VERIFY ? "VERIFIED" : i == STEP_READY ? "GO!" : "DONE", P->ok_text); break;
            case STEP_RUN: theme_stamp(746, y + rowh / 2, "WORKING", P->accent); break;
            case STEP_SKIP: theme_stamp(746, y + rowh / 2, "SKIPPED", P->text_dim); break;
            case STEP_FAIL: theme_stamp(746, y + rowh / 2, "PROBLEM", P->accent); break;
            default: theme_stamp(746, y + rowh / 2, i == cur ? "NEXT" : "SOON", P->text_dim); break;
            }
            kit_pop();
            if (i < STEP_COUNT - 1)
                kit_rect(78, y + rowh, 668, 2, P->text, 0.14f);
            y += rowh;
        }
    }

    {
        It it = item(816, 76, 404, 286);
        float dash;
        Rgb dash_c = it.focused ? C_YELLOW : C_PAPER;
        if (it.focused) {
            kit_glow_rrect(812, 72, 412, 294, 12.0f, C_YELLOW, 0.38f);
            kit_frame(809, 69, 418, 300, 4, C_CARD, 1);
            kit_frame(813, 73, 410, 292, 2, C_INK, 1);
        }
        kit_rect(816, 76, 404, 286, C_INK, it.focused ? 0.72f : 0.56f);
        for (dash = 0; dash < 404; dash += 22) {
            kit_rect(816 + dash, 76, 12, 4, dash_c, 1);
            kit_rect(816 + dash, 358, 12, 4, dash_c, 1);
        }
        for (dash = 0; dash < 286; dash += 22) {
            kit_rect(816, 76 + dash, 4, 12, dash_c, 1);
            kit_rect(1216, 76 + dash, 4, 12, dash_c, 1);
        }
        theme_rom_icon(1018, 134, 62, it.focused ? C_YELLOW : C_CYAN);
        kit_text_ink(FONT_DISPLAY, 34, 1018, 180, a->rom_ok ? "ROM ACCEPTED" : a->cfg.rom[0] ? "TRY ANOTHER ROM" : "DROP YOUR ROM HERE",
                     C_YELLOW, C_INK, 2, 0, 0, ALIGN_CENTER);
        {
            char bad[400];
            snprintf(bad, sizeof bad, "%s %s", a->rom_msg, a->rom_hint);
            kit_text_wrap(FONT_BODY, 17, 838, 232, 360, 22,
                          a->rom_ok ? "Drop a different .nes or .zip here, or press A / click to pick another. We only read it."
                          : a->cfg.rom[0] ? bad
                                          : "Press A or click to pick it. Supply your own USA cartridge backup; zero game files are included.",
                          C_PAPER, 1.0f);
        }
        if (it.activate)
            open_rom_dialog();
    }
    if (app_ready(a))
        theme_logo(1018, 392, 42, 66, 1);
    else { /* opt-in search + high-contrast dark helper & SmartScreen chips (AAA contrast!) */
        char found[ROMSCAN_MAX][1024], folder[256], line[300];
        int n = 0, checked = 0, k, sst = romscan_get(&a->scan, found, &n, folder, sizeof folder, &checked);
        It sb = item(816, 380, 404, 44);
        theme_button(816, 380, 404, 44, sst == 1 ? "LOOKING..." : "LOOK FOR IT FOR ME", C_YELLOW, C_INK, sb.focused, sst == 1);
        if (sb.activate && sst != 1 && !a->demo)
            romscan_start(&a->scan);
        if (n == 0) {
            theme_box(816, 434, 404, 52, C_INK, 2, 0);
            if (sst == 0)
                kit_text_wrap(FONT_BODY, 16, 828, 440, 380, 20, "Searches Downloads, Documents, Desktop, ROMs & Emulation folders.", C_PAPER, 1.0f);
            else if (sst == 1) {
                const char *f = strrchr(folder, '\\'), *f2 = strrchr(folder, '/');
                if (f2 && (!f || f2 > f))
                    f = f2;
                snprintf(line, sizeof line, "%d files checked · %s", checked, f ? f + 1 : folder);
                kit_text(FONT_BODY, 16, 828, 450, line, C_CYAN, 1.0f, ALIGN_LEFT);
            } else
                kit_text_wrap(FONT_BODY, 16, 828, 440, 380, 20, "Not found in usual folders. Select DROP YOUR ROM HERE above.", C_PAPER, 1.0f);
        }
        for (k = 0; k < n && k < 2; k++) {
            float yy = 434 + (float)k * 40;
            It u = item(816, yy, 404, 34);
            const char *base = strrchr(found[k], '\\'), *b2 = strrchr(found[k], '/');
            if (b2 && (!base || b2 > base))
                base = b2;
            snprintf(line, sizeof line, "USE  %s", base ? base + 1 : found[k]);
            if (u.focused)
                kit_frame(811, yy - 4, 414, 42, 4, C_YELLOW, 1);
            theme_box(816, yy, 404, 34, u.focused ? C_YELLOW : C_CARD, 2, 3);
            kit_text(FONT_LABEL, 17, 828, yy + 5, line, C_INK, 1, ALIGN_LEFT);
            if (u.activate)
                app_set_rom(a, found[k]);
        }
#ifdef _WIN32
        theme_box(816, 496, 404, 68, C_INK, 2, 0);
        theme_badge(826, 504, "WINDOWS", C_CYAN, C_INK);
        kit_text_wrap(FONT_BODY, 16, 922, 502, 288, 19,
                      "Saw SmartScreen? Click More info, then Run anyway.",
                      C_PAPER, 1.0f);
#endif
    }
    if (app_ready(a)) {
        It it = item(872, 578, 294, 70);
        theme_play_plaque(872, 578, 294, 70, "PLAY", U.in->pad ? "A" : "ENTER", 1, it.focused, T());
        if (it.activate) {
            go(SCR_HOME);
            app_launch_game(a, "Play", NULL);
        }
    } else {
        theme_play_plaque(872, 578, 294, 70, "PLAY", NULL, 0, 0, T());
    }
    theme_footer_dock();
    if (app_ready(a)) {
        It pc = item(988, 679, 266, 34);
        theme_box(988, 679, 266, 34, pc.focused ? C_YELLOW : C_CYAN, 2, 0);
        kit_text(FONT_LABEL, 17, 1121, 685, "CHECK CONTROLLERS", C_INK, 1, ALIGN_CENTER);
        if (pc.activate) {
            a->pad_return = SCR_FIRST_RUN;
            go(SCR_PADCHECK);
        }
    }
    if (U.in->back && app_ready(a))
        go(SCR_HOME);
    {
        float x = 28;
        theme_key(x, 684, U.in->pad ? "B" : "ESC", 24);
        x += theme_key_width(U.in->pad ? "B" : "ESC", 24) + 8;
        kit_text(FONT_LABEL, 17, x, 686, app_ready(a) ? "home   ·   run log is in Logs" : "D-pad / arrows to select   ·   A / Enter to pick", C_PAPER, 0.95f, ALIGN_LEFT);
    }
}

/* ---------------------------------------------------------------- SETTINGS shell + rows */
static const char *const PAGE_TITLE[SCR_COUNT] = {"", "", "DISPLAY", "GRAPHICS", "AUDIO", "CONTROLS", "GAMEPLAY", "MODS",
                                                  "ONLINE PLAY", "BUILDS", "LOGS", "DID YOU KNOW?", "ABOUT", "SETTINGS",
                                                  "CONTROLLER CHECK", ""};
static const Icon PAGE_ICON[SCR_COUNT] = {ICON_HOME, ICON_HOME, ICON_DISPLAY, ICON_GRAPHICS, ICON_AUDIO, ICON_CONTROLS,
                                          ICON_GAMEPLAY, ICON_MODS, ICON_ONLINE, ICON_BUILDS, ICON_LOGS, ICON_ABOUT,
                                          ICON_ABOUT, ICON_DISPLAY, ICON_CONTROLS, ICON_HOME};

#define PX 330.0f   /* panel content left */
#define PR 1216.0f  /* panel content right */
static float RY;

static void settings_shell(void)
{
    const ThemePalette *P = theme_pal();
    int i;
    theme_backdrop(T(), 1);
    theme_titlebar(PAGE_TITLE[U.scr], "v" LAUNCHER_VERSION);
    /* simple mode: a few big settings; advanced: every page. Followed by Simple/All toggle and QUIT. */
    static const Screen simple_pages[] = {SCR_HOME, SCR_SIMPLE, SCR_CONTROLS, SCR_FACTS, SCR_ABOUT};
    static const Screen adv_pages[] = {SCR_HOME, SCR_DISPLAY, SCR_GRAPHICS, SCR_AUDIO, SCR_CONTROLS, SCR_GAMEPLAY,
                                       SCR_MODS, SCR_ONLINE, SCR_BUILDS, SCR_LOGS, SCR_FACTS, SCR_ABOUT};
    const Screen *pages = U.a->advanced ? adv_pages : simple_pages;
    int n_pages = U.a->advanced ? (int)(sizeof adv_pages / sizeof adv_pages[0]) : (int)(sizeof simple_pages / sizeof simple_pages[0]);
    int total_sb = n_pages + 2; /* pages + Simple/All toggle + QUIT */
    int cur = -1;
    float step_y = U.a->advanced ? 40.0f : 48.0f;
    float btn_h = U.a->advanced ? 34.0f : 40.0f;
    for (i = 0; i < n_pages; i++)
        if ((int)pages[i] == U.scr)
            cur = i;
    U.sidebar_cur = cur >= 0 ? cur : 0;

    if (U.a->sidebar_focus && !U.a->capture && !U.a->edit && U.scr != SCR_PADCHECK) {
        if (U.a->sidebar_idx < 0 || U.a->sidebar_idx >= total_sb)
            U.a->sidebar_idx = U.sidebar_cur;
        if (U.in->nav_y) {
            U.a->sidebar_idx = (U.a->sidebar_idx + U.in->nav_y + total_sb) % total_sb;
            U.in->nav_y = 0;
        }
        if (U.in->nav_x > 0) {
            U.a->sidebar_focus = 0;
            U.in->nav_x = 0;
        }
    }

    for (i = 0; i < total_sb; i++) {
        int is_mode = i == n_pages, is_quit = i == n_pages + 1;
        int s = (is_mode || is_quit) ? -1 : (int)pages[i];
        float y = 66 + (float)i * step_y + (s >= SCR_BUILDS && s <= SCR_ABOUT && U.a->advanced ? 4 : 0) +
                  (is_mode ? 8 : is_quit ? 12 : 0), x = 28;
        int on = s == U.scr;
        int sb_foc = U.a->sidebar_focus && U.a->sidebar_idx == i;
        const char *t = is_quit ? "QUIT"
                        : is_mode ? (U.a->advanced ? "SIMPLE MODE" : "ALL SETTINGS")
                        : s == SCR_HOME ? "HOME" : PAGE_TITLE[s];
        int osk_modal = (U.a->edit != 0 && U.a->osk_idx >= 0);
        int hot = !osk_modal && !U.a->capture && inside(x, y, 240, btn_h);
        int activate = 0;
        Rgb fill = sb_foc ? C_YELLOW
                   : is_quit ? (hot ? C_YELLOW : C_RED)
                   : on ? C_YELLOW
                   : is_mode ? (hot ? P->card_focus : P->panel)
                   : hot ? P->rail_hover : P->rail_idle;
        Rgb fg = (sb_foc || on || (is_quit && hot)) ? C_INK
                 : is_mode ? P->text
                 : P->rail_fg;
        kit_push();
        if (on || sb_foc)
            kit_translate(10, 0);
        if (sb_foc) {
            kit_glow_rrect(x - 3, y - 3, 246, btn_h + 6, 8.0f, C_YELLOW, 0.40f);
            kit_frame(x - 4, y - 4, 248, btn_h + 8, 3, P->focus_ring, 1);
        }
        theme_box(x, y, 240, btn_h, fill, 2.5f, (on || sb_foc) ? 5.0f : 3.0f);
        if (on || sb_foc)
            kit_rect(x + 3, y + 4, 4, btn_h - 8, C_RED, 1);
        theme_icon(is_quit ? ICON_HOME : is_mode ? (U.a->advanced ? ICON_HOME : ICON_MODS) : PAGE_ICON[s],
                   x + 14, y + (btn_h - 18) * 0.5f, 18, fg);
        kit_text(FONT_LABEL, U.a->advanced ? 17.0f : 18.0f, x + 44, y + (btn_h - 20) * 0.5f, t, fg, 1, ALIGN_LEFT);
        kit_pop();
        if (hot && U.in->click) {
            U.in->click = 0;
            activate = 1;
        } else if (sb_foc && U.in->accept) {
            U.in->accept = 0;
            activate = 1;
        }
        if (activate) {
            U.a->sidebar_focus = 0;
            if (is_quit)
                U.a->quit = 1;
            else if (is_mode) {
                app_set_advanced(U.a, !U.a->advanced);
                go(U.a->advanced ? SCR_DISPLAY : SCR_SIMPLE);
            } else
                go((Screen)s);
        }
    }
    theme_box(300, 66, 946, 594, P->panel, 3, 6);
    kit_push();
    kit_rotate_at(-1.5f, 300, 76);
    {
        float w = kit_text_width(FONT_DISPLAY, 40, PAGE_TITLE[U.scr]) + 34;
        theme_box(290, 52, w, 50, C_RED, 3, 3);
        kit_text_ink(FONT_DISPLAY, 40, 307, 54, PAGE_TITLE[U.scr], C_YELLOW, C_INK, 2.5f, 3, 3, ALIGN_LEFT);
    }
    kit_pop();
    RY = 128.0f - U.a->scroll_y[U.scr];
    /* page switching */
    if (U.in->page && !U.a->capture && !U.a->edit && cur >= 0) { /* cycles the visible pages, HOME excluded */
        int k = cur + U.in->page;
        if (k < 1)
            k = n_pages - 1;
        if (k > n_pages - 1)
            k = 1;
        go(pages[k]);
    }
    if (U.in->back && !U.a->capture && !U.a->edit && U.scr != SCR_PADCHECK)
        go(SCR_HOME);
}

static void group(const char *t)
{
    const ThemePalette *P = theme_pal();
    kit_text(FONT_DISPLAY, 20, PX + 6, RY + 4, t, P->accent, 1, ALIGN_LEFT);
    RY += 30;
}

/* row frame; returns the item; draws label + hint */
static It row_begin(const char *label, const char *hint, int disabled)
{
    const ThemePalette *P = theme_pal();
    float h = hint && hint[0] ? 52.0f : 42.0f;
    It it = item(PX, RY, PR - PX, h);
    if (disabled) {
        it.activate = 0;
        it.dx = 0;
    }
    if (it.focused) {
        float p[6];
        kit_rect(PX, RY, PR - PX, h, C_YELLOW, P->dark ? 0.18f : 0.34f);
        kit_frame(PX, RY, PR - PX, h, 3, P->dark ? C_YELLOW : C_INK, 1);
        p[0] = PX - 22; p[1] = RY + h / 2 - 9; p[2] = PX - 7; p[3] = RY + h / 2; p[4] = PX - 22; p[5] = RY + h / 2 + 9;
        kit_poly(p, 3, P->accent, 1);
    }
    kit_push();
    if (disabled)
        kit_alpha(0.45f);
    kit_text(FONT_LABEL, 21, PX + 10, RY + 4, label, P->text, 1, ALIGN_LEFT);
    if (hint && hint[0])
        kit_text(FONT_BODY, 16, PX + 10, RY + 28, hint, P->text_dim, 1, ALIGN_LEFT);
    kit_pop();
    return it;
}
static void row_end(const char *hint)
{
    const ThemePalette *P = theme_pal();
    float h = hint && hint[0] ? 52.0f : 42.0f;
    RY += h;
    kit_rect(PX, RY, PR - PX, 2, P->text, 0.12f);
    RY += 2;
}

/* value control: returns -1 / +1 */
static float choice_w = 230;
static int ctl_choice(It it, float cy, const char *value, int disabled)
{
    const ThemePalette *P = theme_pal();
    float w = choice_w, x = PR - 10 - w, y = cy - 16;
    int d = it.dx;
    kit_push();
    if (disabled)
        kit_alpha(0.45f);
    theme_box(x, y, w, 32, P->card, 2.5f, 0);
    kit_text(FONT_LABEL, 20, x + 12, y + 2, "‹", P->accent, 1, ALIGN_LEFT);
    kit_text(FONT_LABEL, 20, x + w - 12, y + 2, "›", P->accent, 1, ALIGN_RIGHT);
    kit_text(FONT_LABEL, 18, x + w / 2, y + 5, value, P->text, 1, ALIGN_CENTER);
    kit_pop();
    if (disabled)
        return 0;
    if (it.focused && it.dx)
        U.nav_x_used = 1;
    if (it.clicked) /* the row took the click: only a click on the box changes the value, by its half */
        d = inside(x, y, w, 32) ? (U.in->mx < x + w / 2 ? -1 : 1) : 0;
    else if (it.activate)
        d = 1;
    return d;
}
static int ctl_toggle(It it, float cy, int on, int disabled)
{
    const ThemePalette *P = theme_pal();
    float x = PR - 10 - 112, y = cy - 15;
    kit_push();
    if (disabled)
        kit_alpha(0.45f);
    kit_rect(x, y, 112, 30, P->border, 1);
    kit_rect(x + 3, y + 3, 52, 24, on ? C_YELLOW : P->card, 1);
    kit_rect(x + 57, y + 3, 52, 24, on ? P->card : C_INK, 1);
    kit_text(FONT_LABEL, 16, x + 29, y + 5, "ON", on ? C_INK : P->text_dim, 1, ALIGN_CENTER);
    kit_text(FONT_LABEL, 16, x + 83, y + 5, "OFF", on ? P->text_dim : C_PAPER, 1, ALIGN_CENTER);
    kit_pop();
    if (disabled)
        return 0;
    if (it.focused && it.dx)
        U.nav_x_used = 1;
    if (it.clicked && inside(x, y, 112, 30)) {
        int want_on = U.in->mx < x + 56;
        return want_on != on;
    }
    return it.activate || (it.dx < 0 && !on) || (it.dx > 0 && on);
}

static int row_choice(const char *label, const char *hint, const char *value, int disabled)
{
    It it = row_begin(label, hint, disabled);
    int d = ctl_choice(it, RY + (hint && hint[0] ? 26 : 21), value, disabled);
    row_end(hint);
    return d;
}
static int row_toggle(const char *label, const char *hint, int on, int disabled)
{
    It it = row_begin(label, hint, disabled);
    int r = ctl_toggle(it, RY + (hint && hint[0] ? 26 : 21), on, disabled);
    row_end(hint);
    return r;
}
static int row_button(const char *label, const char *hint, const char *btn, Rgb fill)
{
    It it = row_begin(label, hint, 0);
    float h = hint && hint[0] ? 52.0f : 42.0f, w = kit_text_width(FONT_DISPLAY, 20, btn) + 30;
    theme_button(PR - 10 - w, RY + h / 2 - 16, w, 32, btn, fill, C_INK, 0, 0);
    row_end(hint);
    return it.activate;
}
static void row_info(const char *label, const char *hint, const char *value, KitFont vf)
{
    const ThemePalette *P = theme_pal();
    float h = hint && hint[0] ? 52.0f : 42.0f;
    kit_text(FONT_LABEL, 21, PX + 10, RY + 4, label, P->text, 1, ALIGN_LEFT);
    if (hint && hint[0])
        kit_text(FONT_BODY, 16, PX + 10, RY + 28, hint, P->text_dim, 1, ALIGN_LEFT);
    kit_text(vf, vf == FONT_MONO ? 15.0f : 17.0f, PR - 10, RY + h / 2 - 10, value, P->text, 1, ALIGN_RIGHT);
    row_end(hint);
}

static int mod_toggle_row(const char *id, const char *label, const char *hint)
{
    int i = mods_find(id);
    if (i < 0)
        return 0;
    if (row_toggle(label, hint, mods_enabled(i), 0)) {
        mods_set_ui(NULL, i, !mods_enabled(i));
        return 1;
    }
    return 0;
}

/* the window size for the scale, with the picture shape (geometry.h) */
static void window_text(const Config *c, char *v, size_t n)
{
    int ww, wh;
    int wi = mods_find("widescreen");
    int pic_w = (wi >= 0 && mods_enabled(wi)) ? 424 : 256;
    geometry_window(c->aspect, c->scale, pic_w, c->crop ? 240 - 2 * GEOMETRY_CROP : 240, &ww, &wh);
    snprintf(v, n, "%dx · %d × %d", c->scale, ww, wh);
}

/* ---------------------------------------------------------------- DISPLAY */
static void draw_display(void)
{
    App *a = U.a;
    Config *c = &a->cfg;
    const ThemePalette *P = theme_pal();
    char v[64];
    int d, ch = 0;
    int wi = mods_find("widescreen");
    int wide_on = (wi >= 0 && mods_enabled(wi));
    window_text(c, v, sizeof v);
    if ((d = row_choice("Window size", "in NES pixels; F11 or Alt+Enter switches to fullscreen in game", v, 0))) {
        c->scale = SDL_clamp(c->scale + d, 1, 10);
        ch = 1;
    }
    if (row_toggle("Fullscreen", "start the game fullscreen", c->fullscreen, 0))
        c->fullscreen = !c->fullscreen, ch = 1;
    {
        static const char *const pr_labels[PRESENT_COUNT] = {"Auto", "60 Hz", "Match display", "Unlocked (VRR)"};
        int pr = SDL_clamp(c->present_rate, 0, PRESENT_COUNT - 1);
        if ((d = row_choice("Refresh rate", "game physics stay at 60 Hz; smooths 90/120/144 Hz display pacing",
                            pr_labels[pr], 0))) {
            c->present_rate = (pr + d + PRESENT_COUNT) % PRESENT_COUNT;
            ch = 1;
        }
        if (row_toggle("Smooth motion", "optional sub-frame blend on 90/120/144 Hz screens (+1 frame)",
                       c->smooth_motion, 0))
            c->smooth_motion = !c->smooth_motion, ch = 1;
    }
    if (!mods_shelved(wi)) {
        RY += 8;
        group("WIDESCREEN");
        ch |= mod_toggle_row("widescreen", "Widescreen 16:9", "pure-visual 424x240 16:9 widescreen (F10)");
        ch |= mod_toggle_row("wideplay", "Playable 424px arena",
                             "experimental offline gameplay changes, enables 16:9");
        ch |= mod_toggle_row("widehud", "Status bar at the edges", "each player's half moves outward");
        ch |= mod_toggle_row("widefade", "Fade outer edges", "optional subtle vignette on the far outer edges");
    }
    RY += 8;
    group("LAUNCHER APPEARANCE");
    if ((d = row_choice("Launcher theme", "Enamel Print (default) or Midnight Arcade for dark rooms / OLED",
                        a->theme_mode ? "Midnight OLED" : "Enamel Print", 0))) {
        app_set_theme(a, !a->theme_mode);
        theme_set_mode(a->theme_mode);
    }
    if (row_toggle("Reduced motion", "freeze idle button sheen and rotating backdrop rays", a->reduced_motion, 0)) {
        app_set_reduced_motion(a, !a->reduced_motion);
        theme_set_reduced_motion(a->reduced_motion);
    }
    /* Compact original abstract 4:3 vs 16:9 frame diagram (zero game art) */
    RY += 10;
    {
        float bx = PX + 4, bw = PR - PX - 8, bh = 74;
        float fx = bx + 16, fy = RY + 11, fw = 128, fh = 52;
        theme_box(bx, RY, bw, bh, P->card, 2, 0);
        kit_rect(fx, fy, fw, fh, C_INK, 1);
        if (wide_on) {
            kit_rect(fx + 3, fy + 3, fw - 6, fh - 6, C_CYAN, 0.28f);
            kit_rect(fx + 26, fy + 3, fw - 52, fh - 6, C_YELLOW, 0.35f);
            kit_frame(fx + 26, fy + 3, fw - 52, fh - 6, 1.5f, C_YELLOW, 0.9f);
        } else {
            kit_rect(fx + 26, fy + 3, fw - 52, fh - 6, C_YELLOW, 0.40f);
            kit_frame(fx + 26, fy + 3, fw - 52, fh - 6, 1.5f, C_YELLOW, 0.9f);
        }
        kit_text(FONT_LABEL, 16, fx + fw * 0.5f, fy + 17, wide_on ? "16:9" : "4:3", C_PAPER, 1, ALIGN_CENTER);
        kit_text(FONT_LABEL, 18, fx + fw + 18, RY + 12,
                 wide_on ? "WIDESCREEN 16:9 ACTIVE (424 x 240)" : "CLASSIC 4:3 FRAME (256 x 240)", P->text, 1, ALIGN_LEFT);
        kit_text(FONT_BODY, 16, fx + fw + 18, RY + 38,
                 wide_on ? "Pure visual margins (online-safe). Shaders & HD packs are on the Graphics page."
                         : "Original aspect ratio. Turn on Widescreen 16:9 above or press F10 in game.",
                 P->text_dim, 1, ALIGN_LEFT);
        RY += bh + 8;
    }
    if (ch)
        app_save_settings(a);
}

/* ---------------------------------------------------------------- GRAPHICS */
static SDL_Texture *swatch_tex[2];
static void preset_swatch(int preset, float x, float y, float w, float h)
{
    static const Rgb pat[4] = {C_RED, C_CYAN, C_YELLOW, 0x16206b};
    int linear = preset == GPU_PRESET_BILINEAR || preset == GPU_PRESET_SMOOTH || preset == GPU_PRESET_SMOOTH_CRT ||
                 preset == GPU_PRESET_XBR || preset == GPU_PRESET_CRT_COMPOSITE;
    int crt = gpu_preset_is_crt(preset);
    float yy;
    if (!swatch_tex[0]) {
        int k;
        for (k = 0; k < 2; k++) {
            SDL_Surface *s = SDL_CreateSurface(12, 6, SDL_PIXELFORMAT_XRGB8888);
            int px, py;
            if (!s)
                return;
            for (py = 0; py < 6; py++)
                for (px = 0; px < 12; px++) {
                    int q = ((px / 2 + py / 2) & 1) * 2 + ((px + py) & 1);
                    ((uint32_t *)((uint8_t *)s->pixels + py * s->pitch))[px] = pat[q];
                }
            swatch_tex[k] = SDL_CreateTextureFromSurface(kit_renderer(), s);
            SDL_DestroySurface(s);
            if (swatch_tex[k])
                SDL_SetTextureScaleMode(swatch_tex[k], k ? SDL_SCALEMODE_LINEAR : SDL_SCALEMODE_NEAREST);
        }
    }
    kit_texture(swatch_tex[linear], x, y, w, h, 1);
    if (preset == GPU_PRESET_SHARP)
        kit_frame(x, y, w, h, 1, C_INK, 0.2f);
    if (crt)
        for (yy = y; yy < y + h; yy += 4)
            kit_rect(x, yy + 2, w, 2, C_INK, 0.35f);
}

static void draw_graphics(void)
{
    App *a = U.a;
    Config *c = &a->cfg;
    int d, i, ch = 0;
    static const char *const pnames[GPU_PRESET_COUNT] = {"NEAREST", "SHARP", "BILINEAR", "CRT", "SMOOTH",
                                                         "SMOOTH CRT", "MMPX", "XBR", "CRT+TV"};
    static const char *const aspects[ASPECT_COUNT] = {"Square pixels", "4:3 TV", "8:7 NES pixels", "Stretch"};
    static const char *const aspect_hints[ASPECT_COUNT] = {
        "square pixels: the picture as the NES draws it", "the whole picture 4:3, as a TV showed it",
        "the NES pixel shape on a TV (the default)", "fills the whole window or screen"};
    static const char *const curves[3] = {"Flat", "Light", "Strong"};
    char v[32];
    if ((d = row_choice("Renderer", c->gpu ? "GPU runs the shader presets (Direct3D 12)" : "SDL renderer: filters and scanlines below",
                        c->gpu ? "GPU" : "SDL", 0)))
        c->gpu = !c->gpu, ch = 1;
    if (c->gpu) {
        const ThemePalette *P = theme_pal();
        It it;
        float x = PX, w = (PR - PX - 10 * (GPU_PRESET_COUNT - 1)) / GPU_PRESET_COUNT;
        group("SHADER PRESET");
        it = item(PX, RY, PR - PX, 108);
        if (it.focused)
            kit_frame(PX - 6, RY - 6, PR - PX + 12, 120, 3, P->dark ? C_YELLOW : C_INK, 1);
        for (i = 0; i < GPU_PRESET_COUNT; i++) {
            int on = c->shader == i;
            float lift = on ? -3.0f : 0.0f;
            theme_box(x, RY + lift, w, 100, on ? C_YELLOW : P->card, 2.5f, on ? 4.0f : 0.0f);
            kit_frame(x + 6, RY + lift + 6, w - 12, 60, 2, P->border, 1);
            preset_swatch(i, x + 8, RY + lift + 8, w - 16, 56);
            kit_text(FONT_LABEL, 14.0f, x + w / 2, RY + lift + 72, pnames[i], on ? C_INK : P->text, 1, ALIGN_CENTER);
            if (it.clicked && inside(x, RY, w, 100)) {
                c->shader = i;
                ch = 1;
            }
            x += w + 10;
        }
        if (it.dx) {
            U.nav_x_used = 1;
            c->shader = (c->shader + it.dx + GPU_PRESET_COUNT) % GPU_PRESET_COUNT;
            ch = 1;
        }
        RY += 116;
        kit_text(FONT_BODY, 16, PX + 10, RY - 4, gpu_preset_help[c->shader], P->text_dim, 1, ALIGN_LEFT);
        RY += 24;
    } else {
        if ((d = row_choice("Filter", "F3 in game", video_filter_names[c->filter], 0))) {
            c->filter = (c->filter + d + 3) % 3;
            ch = 1;
        }
        if (row_toggle("Scanlines", "F4 in game", c->scanlines, 0))
            c->scanlines = !c->scanlines, ch = 1;
    }
    RY += 8;
    group("PICTURE SHAPE");
    if ((d = row_choice("Aspect", aspect_hints[c->aspect], aspects[c->aspect], 0))) {
        c->aspect = (c->aspect + d + ASPECT_COUNT) % ASPECT_COUNT;
        ch = 1;
    }
    if (row_toggle("Even lines", "every NES line the same height when it fills the screen within 15%", c->even_lines, 0))
        c->even_lines = !c->even_lines, ch = 1;
    if (row_toggle("Overscan crop", "hide 8 lines at the top and bottom, as most TVs did", c->crop, 0))
        c->crop = !c->crop, ch = 1;
    if (c->gpu) {
        int off = !gpu_preset_is_crt(c->shader);
        RY += 8;
        group(off ? "CRT (CRT PRESETS ONLY)" : "CRT");
        if ((d = row_choice("Curvature", "a curved glass screen", curves[c->crt_curve], off))) {
            c->crt_curve = (c->crt_curve + d + 3) % 3;
            ch = 1;
        }
        if (row_toggle("Rounded corners", "round the picture's corners like a picture tube", c->crt_corners, off))
            c->crt_corners = !c->crt_corners, ch = 1;
        snprintf(v, sizeof v, "%d%%", c->crt_scanlines);
        if ((d = row_choice("Scanlines", "how dark the gaps between the lines are", v, off))) {
            c->crt_scanlines = SDL_clamp(c->crt_scanlines + 5 * d, 0, 100);
            ch = 1;
        }
        snprintf(v, sizeof v, "%d%%", c->crt_mask);
        if ((d = row_choice("Mask", "strength of the red, green and blue stripes", v, off))) {
            c->crt_mask = SDL_clamp(c->crt_mask + 5 * d, 0, 100);
            ch = 1;
        }
        snprintf(v, sizeof v, "%d%%", c->crt_bright);
        if ((d = row_choice("Brightness", "makes up for the dark gaps and the mask", v, off))) {
            c->crt_bright = SDL_clamp(c->crt_bright + 5 * d, 50, 200);
            ch = 1;
        }
    }
    RY += 8;
    group("SPRITES");
    ch |= mod_toggle_row("nolimit", "No sprite flicker", "draw every sprite on every line (F8); picture only");
    ch |= mod_toggle_row("lagfix", "Lag sprite fix",
                         "when the game runs late, show the last complete sprites; picture only");
    {
        static char packs[HDPACK_MAX_PACKS][128];
        static int npacks = -1;
        if (npacks < 0) {
            char dir[1024];
            const char *base = SDL_GetBasePath();
            const char *rl_d = SDL_getenv("RECOMPLAUNCHER_DATA");
            const char *bt_d = SDL_getenv("BTDD_CONFIG_DIR");
            int isolated = config_get_dir() != NULL || (rl_d && rl_d[0]) || (bt_d && bt_d[0]);
            char *pref = isolated ? NULL : SDL_GetPrefPath(NULL, "btdd");
            const char *roots[3];
            int nr = 0, r;
            npacks = 0;
            if (a->data_dir[0]) {
                snprintf(dir, sizeof dir, "%s/hdpacks", a->data_dir);
                npacks += hdpack_scan_dir(dir, packs + npacks, HDPACK_MAX_PACKS - npacks);
            }
            if (base)
                roots[nr++] = base;
            if (pref)
                roots[nr++] = pref;
            for (r = 0; r < nr && npacks < HDPACK_MAX_PACKS; r++) {
                char tmp[HDPACK_MAX_PACKS][128];
                int k, j, m;
                snprintf(dir, sizeof dir, "%shdpacks", roots[r]);
                m = hdpack_scan_dir(dir, tmp, HDPACK_MAX_PACKS);
                for (k = 0; k < m && npacks < HDPACK_MAX_PACKS; k++) {
                    int dup = 0;
                    for (j = 0; j < npacks; j++)
                        if (!strcmp(packs[j], tmp[k]))
                            dup = 1;
                    if (!dup)
                        snprintf(packs[npacks++], 128, "%s", tmp[k]);
                }
            }
            if (pref)
                SDL_free(pref);
        }
        if (npacks == 0) {
            row_choice("Sprite pack", "Mesen-HD packs: place pack folders (with hires.txt) in hdpacks/",
                       c->hd_pack[0] ? c->hd_pack : "Off (none found)", 1);
        } else {
            int cur = 0, k;
            for (k = 0; k < npacks; k++)
                if (!strcmp(c->hd_pack, packs[k]))
                    cur = k + 1;
            if ((d = row_choice("Sprite pack", "Mesen-HD-compatible replacement sprites from hdpacks/",
                                cur == 0 ? "Off" : packs[cur - 1], 0))) {
                cur = (cur + d + (npacks + 1)) % (npacks + 1);
                snprintf(c->hd_pack, sizeof c->hd_pack, "%s", cur == 0 ? "" : packs[cur - 1]);
                ch = 1;
            }
        }
    }
    if (ch)
        app_save_settings(a);
}

/* ---------------------------------------------------------------- AUDIO */
static void draw_audio(void)
{
    App *a = U.a;
    const ThemePalette *P = theme_pal();
    It it = row_begin("Volume", "left / right in steps of 5%", 0);
    float x = PR - 10 - 300, y = RY + 15, w = 230;
    char v[16];
    int pct = (int)(a->cfg.volume * 100 + 0.5f);
    theme_halftone_bar(x, y, w, 22, a->cfg.volume, T(), 0);
    snprintf(v, sizeof v, "%d%%", pct);
    kit_text(FONT_LABEL, 18, PR - 10, y, v, P->text, 1, ALIGN_RIGHT);
    if (it.dx || (it.clicked && inside(x, y - 6, w, 34))) {
        if (it.dx) {
            U.nav_x_used = 1;
            pct = SDL_clamp(pct + 5 * it.dx, 0, 100);
        } else {
            pct = (int)((U.in->mx - x) / w * 100 + 0.5f);
            pct = SDL_clamp(pct, 0, 100);
        }
        a->cfg.volume = (float)pct / 100.0f;
        app_save_settings(a);
    }
    row_end("x");
    {
        static const char *const tones[APU_TONE_COUNT] = {"Authentic NES", "Warm TV", "Crisp"};
        static const char *const hints[APU_TONE_COUNT] = {
            "NES front-loader filter (90+440 Hz HP, 14 kHz LP)",
            "full bass & softer 7.5 kHz CRT-TV warmth (smoother drums)",
            "full bass & bright 16 kHz studio output",
        };
        int tn = SDL_clamp(a->cfg.audio_tone, 0, APU_TONE_COUNT - 1), d;
        if ((d = row_choice("Audio tone", hints[tn], tones[tn], 0))) {
            a->cfg.audio_tone = (tn + d + APU_TONE_COUNT) % APU_TONE_COUNT;
            app_save_settings(a);
        }
    }
    if (row_toggle("Host audio DSP", "optional band-limited low-pass + soft limiter (never alters gameplay)",
                   a->cfg.audio_dsp == AUDIO_DSP_CLEAN, 0)) {
        a->cfg.audio_dsp = (a->cfg.audio_dsp == AUDIO_DSP_CLEAN) ? AUDIO_DSP_OFF : AUDIO_DSP_CLEAN;
        app_save_settings(a);
    }
    if (row_toggle("Music while waiting online", "the title song until player 2 joins; only you hear it",
                   a->cfg.lobby_music != 0, 0)) {
        a->cfg.lobby_music = a->cfg.lobby_music ? 0 : 0x0E;
        app_save_settings(a);
    }
    if (row_button("Sound test", "every song and sound effect, played by the game's own sound driver", "OPEN", C_CYAN)) {
        const char *ex[] = {"--jukebox", NULL};
        if (!app_ready(a))
            app_toast(a, "Finish the first run first");
        else
            app_launch_game(a, "Sound test", ex);
    }
}

/* ---------------------------------------------------------------- CONTROLS */
static void draw_controls(void)
{
    App *a = U.a;
    const ThemePalette *P = theme_pal();
    static const char *const names[BTN_COUNT] = {"A", "B", "SELECT", "START", "UP", "DOWN", "LEFT", "RIGHT"};
    static const char *const pad_nes[BTN_COUNT] = {"East", "South", "Back", "Start", "D-pad up", "D-pad down", "D-pad left", "D-pad right"};
    static const char *const pad_deck[BTN_COUNT] = {"South", "West", "Back", "Start", "D-pad up", "D-pad down", "D-pad left", "D-pad right"};
    const char *const *pad = a->cfg.pad_layout ? pad_deck : pad_nes;
    int p, b;
    for (p = 0; p < 2; p++) {
        float x = PX + (float)p * 446, y = RY, w = 430;
        theme_box(x, y, w, 374, P->card, 2.5f, 0);
        kit_text(FONT_DISPLAY, 26, x + 14, y + 6, p ? "PLAYER 2" : "PLAYER 1", P->text, 1, ALIGN_LEFT);
        kit_text(FONT_LABEL, 16, x + w - 14, y + 12, p ? "keyboard · pad 2" : "keyboard · pad 1", P->text_dim, 1, ALIGN_RIGHT);
        kit_text(FONT_LABEL, 16, x + 130, y + 40, "KEY", P->accent, 1, ALIGN_LEFT);
        kit_text(FONT_LABEL, 16, x + 290, y + 40, "GAMEPAD", P->accent, 1, ALIGN_LEFT);
        for (b = 0; b < BTN_COUNT; b++) {
            float ry = y + 62 + (float)b * 38;
            int id = p * 16 + b + 1;
            It it = item(x + 6, ry, w - 12, 34);
            const char *kn = SDL_GetScancodeName(a->cfg.keys[p][b]);
            if (it.focused)
                kit_rect(x + 6, ry, w - 12, 34, C_YELLOW, P->dark ? 0.25f : 0.42f);
            kit_text(FONT_LABEL, 17, x + 16, ry + 7, names[b], P->text, 1, ALIGN_LEFT);
            if (a->capture == id) {
                kit_rect(x + 128, ry + 4, 140, 26, ((int)(T() * 2.5) & 1) ? C_YELLOW : C_CARD, 1);
                kit_frame(x + 128, ry + 4, 140, 26, 2, C_INK, 1);
                kit_text(FONT_LABEL, 16, x + 198, ry + 6, "PRESS A KEY", C_INK, 1, ALIGN_CENTER);
            } else
                theme_key(x + 128, ry + 4, kn && kn[0] ? kn : "none", 26);
            kit_text(FONT_LABEL, 16, x + 290, ry + 8, pad[b], P->text_dim, 1, ALIGN_LEFT);
            if (b < BTN_COUNT - 1)
                kit_rect(x + 10, ry + 36, w - 20, 1, P->text, 0.14f);
            if (it.activate && !a->capture) {
                a->capture = id;
                U.in->key = 0;
            }
        }
    }
    RY += 388;
    {
        static const int hs_vals[4] = {0, 1000, 1500, 2000};
        char hs_lbl[40], sh_lbl[40], fl_lbl[40];
        It hs = item(PX, RY, 286, 38);
        It sh = item(PX + 298, RY, 286, 38);
        It fl = item(PX + 596, RY, 280, 38);
        if (a->cfg.pad_hold_start_ms > 0)
            snprintf(hs_lbl, sizeof hs_lbl, "HOLD START MENU: %.1fs", (double)a->cfg.pad_hold_start_ms / 1000.0);
        else
            snprintf(hs_lbl, sizeof hs_lbl, "HOLD START MENU: OFF");
        snprintf(sh_lbl, sizeof sh_lbl, "L1/R1 SHORTCUTS: %s", a->cfg.pad_handheld_shortcuts ? "ON" : "OFF");
        snprintf(fl_lbl, sizeof fl_lbl, "PAD FACE: %s", a->cfg.pad_layout ? "DECK (X/A)" : "NES (B/A)");
        theme_button(PX, RY, 286, 38, hs_lbl, a->cfg.pad_hold_start_ms > 0 ? C_YELLOW : P->card, a->cfg.pad_hold_start_ms > 0 ? C_INK : P->text, hs.focused, 0);
        theme_button(PX + 298, RY, 286, 38, sh_lbl, a->cfg.pad_handheld_shortcuts ? C_YELLOW : P->card, a->cfg.pad_handheld_shortcuts ? C_INK : P->text, sh.focused, 0);
        theme_button(PX + 596, RY, 280, 38, fl_lbl, a->cfg.pad_layout ? C_CYAN : P->card, a->cfg.pad_layout ? C_INK : P->text, fl.focused, 0);
        if (hs.activate || hs.dx) {
            int k = 2, i;
            if (hs.dx)
                U.nav_x_used = 1;
            for (i = 0; i < 4; i++)
                if (hs_vals[i] == a->cfg.pad_hold_start_ms)
                    k = i;
            k = (k + (hs.dx ? hs.dx : 1) + 4) % 4;
            a->cfg.pad_hold_start_ms = hs_vals[k];
            app_save_settings(a);
        }
        if (sh.activate || sh.dx) {
            if (sh.dx)
                U.nav_x_used = 1;
            a->cfg.pad_handheld_shortcuts = !a->cfg.pad_handheld_shortcuts;
            app_save_settings(a);
        }
        if (fl.activate || fl.dx) {
            if (fl.dx)
                U.nav_x_used = 1;
            a->cfg.pad_layout = !a->cfg.pad_layout;
            app_save_settings(a);
        }
    }
    RY += 50;
    {
        It it = item(PX, RY, 232, 38);
        theme_button(PX, RY, 232, 38, "RESET TO DEFAULTS", P->card, P->text, it.focused, 0);
        if (it.activate) {
            Config d;
            config_defaults(&d);
            memcpy(a->cfg.keys, d.keys, sizeof d.keys);
            a->cfg.pad_hold_start_ms = d.pad_hold_start_ms;
            a->cfg.pad_handheld_shortcuts = d.pad_handheld_shortcuts;
            a->cfg.pad_layout = d.pad_layout;
            app_save_settings(a);
            app_toast(a, "Controls reset");
        }
        {
            It pc = item(PX + 244, RY, 232, 38);
            theme_button(PX + 244, RY, 232, 38, "CONTROLLER CHECK", C_CYAN, C_INK, pc.focused, 0);
            if (pc.activate) {
                a->pad_return = SCR_CONTROLS;
                go(SCR_PADCHECK);
            }
        }
        kit_text_wrap(FONT_BODY, 16, PX + 490, RY - 2, 396, 20,
                      "Pad: Hold Start or L1+R1 opens menu; L1 rewinds, R1 fast-forwards. Keys: F6/F7 save/load.", P->text_dim, 1);
    }
    RY += 52;
    /* key capture (gamepad East / Start / Guide cancels cleanly without saving) */
    if (a->capture) {
        if (U.in->pad && (U.in->back || U.in->play)) {
            a->capture = 0;
            U.in->back = 0;
            U.in->play = 0;
            U.in->accept = 0;
        } else if (U.in->key) {
            int p2 = (a->capture - 1) / 16, b2 = (a->capture - 1) % 16;
            if (U.in->key != SDL_SCANCODE_ESCAPE) {
                a->cfg.keys[p2][b2] = U.in->key;
                app_save_settings(a);
            }
            a->capture = 0;
            U.in->back = 0;
        }
    }
}

/* ---------------------------------------------------------------- GAMEPLAY */
static void draw_gameplay(void)
{
    App *a = U.a;
    Config *c = &a->cfg;
    int i, d, ch = 0;
    float x = PX, w = (PR - PX - 9 * 8) / 10;
    char v[32];
    group("SAVE STATES  ·  F6 saves, F7 loads, 0-9 picks a slot in game");
    for (i = 0; i < 10; i++) {
        const ThemePalette *P = theme_pal();
        char when[32] = "", n[4];
        int used = app_slot_info(a, i, when, sizeof when);
        theme_box(x, RY, w, 62, used ? C_CYAN : P->card, 2.5f, 0);
        snprintf(n, sizeof n, "%d", i);
        kit_text(FONT_DISPLAY, 24, x + w / 2, RY + 6, n, used ? C_INK : P->text, 1, ALIGN_CENTER);
        if (used)
            kit_text(FONT_LABEL, 16, x + w / 2, RY + 34, when, C_INK, 1, ALIGN_CENTER);
        x += w + 8;
    }
    RY += 74;
    snprintf(v, sizeof v, c->rewind_seconds ? "%d s" : "off", c->rewind_seconds);
    if ((d = row_choice("Rewind length", "hold Backspace in game; about 1 MB of memory per second", v, 0))) {
        static const int steps[] = {0, 10, 30, 60, 120, 300, 600};
        int k = 0;
        while (k < 6 && steps[k] < c->rewind_seconds)
            k++;
        k = SDL_clamp(k + d, 0, 6);
        c->rewind_seconds = steps[k];
        ch = 1;
    }
    snprintf(v, sizeof v, "%dx", c->ff_speed);
    if ((d = row_choice("Fast forward", "speed while Tab is held", v, 0)))
        c->ff_speed = SDL_clamp(c->ff_speed * (d > 0 ? 2 : 1) / (d < 0 ? 2 : 1), 2, 16), ch = 1;
    {
        int li = mods_find("lives");
        if (li >= 0) {
            if (mods_enabled(li))
                snprintf(v, sizeof v, "%d", mods_value(li));
            else
                snprintf(v, sizeof v, "3 (normal)");
            if ((d = row_choice("Starting lives", "start and continue with this many (F9 in game)", v, 0))) {
                int val = mods_enabled(li) ? mods_value(li) : 3;
                val += d;
                if (val == 3 || val < 1 || val > 9)
                    mods_enable(li, 0);
                else {
                    mods_enable(li, 1);
                    mods_set_value(li, val);
                }
                if (val < 1)
                    mods_enable(li, 1), mods_set_value(li, 9);
                ch = 1;
            }
        }
    }
    RY += 6;
    group("BUG FIXES");
    ch |= mod_toggle_row("softlockfix", "Off-screen softlock fix",
                         "stop kicked enemies from getting stuck off-screen (1993 NES bug)");
    RY += 6;
    group("CHEATS · THE GAME'S OWN CODES, ENTERED FOR YOU");
    ch |= mod_toggle_row("cheat_lives5", "Held code: 5 lives", "Up + A + B when you press Start, for every player");
    ch |= mod_toggle_row("cheat_code1", "Title code 1: 5 lives", "players joining later get 5 lives");
    ch |= mod_toggle_row("cheat_code2", "Title code 2: 10 lives", "players joining later get 10 lives");
    if (ch)
        app_save_settings(a);
}

/* ---------------------------------------------------------------- MODS (3-band fixed-height cards: zero overlap!) */
static void draw_mods(void)
{
    App *a = U.a;
    const ThemePalette *P = theme_pal();
    int i, k = 0, ch = 0;
    const float card_h = 124.0f, step_y = 136.0f;
    for (i = 0; i < mods_count(); i++) {
        const ModDef *m = mods_def(i);
        float cw = (PR - PX - 16) / 2, x = PX + (float)(k % 2) * (cw + 16), y = RY + (float)(k / 2) * step_y;
        It it;
        int on = mods_enabled(i);
        if (!strncmp(m->id, "cheat_", 6) || mods_shelved(i) || !strcmp(m->id, "widesprites"))
            continue;
        it = item(x, y, cw, card_h);
        if (on)
            kit_rect(x + 4, y + 4, cw, card_h, P->accent, 0.9f);
        theme_box(x, y, cw, card_h, it.focused ? P->card_focus : P->card, 2.5f, 0);
        if (it.focused)
            kit_frame(x - 4, y - 4, cw + 8, card_h + 8, 3, P->dark ? C_YELLOW : C_INK, 1);
        /* Band 1: Header (title left + ON/OFF toggle right) */
        kit_text(FONT_LABEL, 20, x + 14, y + 10, m->name, it.focused && !P->dark ? C_INK : P->text, 1, ALIGN_LEFT);
        /* Band 2: Body (cleanly separated 16px description, full card width) */
        kit_text_wrap(FONT_BODY, 16, x + 14, y + 44, cw - 28, 19, m->help, P->text_dim, 1);
        /* Band 3: Footer (badge left + optional numeric stepper right — never collides with body!) */
        theme_badge(x + 14, y + card_h - 32, m->kind == MOD_DISPLAY ? "PICTURE" : "GAMEPLAY",
                    m->kind == MOD_DISPLAY ? C_CYAN : C_RED, m->kind == MOD_DISPLAY ? C_INK : C_PAPER);
        {
            float tx = x + cw - 126, ty = y + 9;
            char v[16];
            kit_rect(tx, ty, 112, 28, P->border, 1);
            kit_rect(tx + 3, ty + 3, 52, 22, on ? C_YELLOW : P->panel, 1);
            kit_rect(tx + 57, ty + 3, 52, 22, on ? P->panel : C_INK, 1);
            kit_text(FONT_LABEL, 16, tx + 29, ty + 4, "ON", on ? C_INK : P->text_dim, 1, ALIGN_CENTER);
            kit_text(FONT_LABEL, 16, tx + 83, ty + 4, "OFF", on ? P->text_dim : C_PAPER, 1, ALIGN_CENTER);
            if (m->value_min != m->value_max && on) {
                snprintf(v, sizeof v, "‹ %d ›", mods_value(i));
                kit_text(FONT_LABEL, 18, x + cw - 16, y + card_h - 30, v, P->text, 1, ALIGN_RIGHT);
            }
            if (it.clicked && inside(tx, ty, 112, 28)) {
                int want_on = U.in->mx < tx + 56;
                if (want_on != on) {
                    mods_set_ui(NULL, i, want_on);
                    ch = 1;
                }
            } else if (it.clicked && m->value_min != m->value_max && on &&
                       inside(x + cw - 96, y + card_h - 36, 86, 28)) {
                int step = U.in->mx < x + cw - 53 ? -1 : 1;
                mods_set_value(i, mods_value(i) + step);
                ch = 1;
            } else if (it.activate) {
                mods_set_ui(NULL, i, !on);
                ch = 1;
            } else if (it.dx && m->value_min != m->value_max && on) {
                U.nav_x_used = 1;
                mods_set_value(i, mods_value(i) + it.dx);
                ch = 1;
            }
        }
        k++;
    }
    RY += (float)((k + 1) / 2) * step_y + 6;
    kit_text_wrap(FONT_BODY, 16, PX + 4, RY, PR - PX - 8, 22,
                  "Online play needs the same gameplay mods on both PCs; picture mods may differ. Cheats are on the "
                  "Gameplay page.", P->text_dim, 1);
    RY += 48;
    if (ch)
        app_save_settings(a);
}

/* ---------------------------------------------------------------- ONLINE */
enum { EDIT_CODE = 1, EDIT_ADDR = 2 };

static void screens_commit_edit(App *a)
{
    int was = a ? a->edit : 0;
    if (!was)
        return;
    a->edit = 0;
    a->osk_idx = -1;
    if (U.win)
        SDL_StopTextInput(U.win);
    if (was == EDIT_ADDR)
        app_save_settings(a);
}

void screens_cancel_edit(App *a)
{
    if (!a)
        return;
    if (a->edit == EDIT_CODE)
        snprintf(a->join_code, sizeof a->join_code, "%s", a->edit_backup);
    else if (a->edit == EDIT_ADDR)
        snprintf(a->cfg.net_join, sizeof a->cfg.net_join, "%s", a->edit_backup);
    if (a->edit) {
        a->edit = 0;
        a->osk_idx = -1;
        if (U.win)
            SDL_StopTextInput(U.win);
    }
}

static void paste_code(App *a, const char *text)
{
    JoinEndpoints e;
    if (!text || !text[0] || joincode_decode(text, &e)) {
        a->join_code[0] = 0;
        app_toast(a, text && text[0] ? "Copy the complete BT1 code" : "The clipboard is empty");
        return;
    }
    joincode_encode(&e, a->join_code);
}

static It text_field(int id, float x, float y, float w, char *buf, size_t len, const char *placeholder)
{
    App *a = U.a;
    /* Clicking outside an inline-edited text box commits it cleanly without consuming the click,
     * so buttons like JOIN, PASTE, or sidebar tabs respond on the first mouse click. */
    if (a->edit == id && a->osk_idx < 0 && U.in->click && !inside(x, y, w, 44))
        screens_commit_edit(a);
    It it = item(x, y, w, 44);
    int editing = a->edit == id;
    theme_box(x, y, w, 44, editing ? C_CARD : C_INK, 3, 0);
    if (it.focused && !editing)
        kit_frame(x - 4, y - 4, w + 8, 52, 3, C_YELLOW, 1);
    if (buf[0] || editing) {
        char shown[200];
        snprintf(shown, sizeof shown, "%s%s", buf, editing && ((int)(T() * 2) & 1) ? "_" : "");
        if (id == EDIT_CODE)
            kit_text_code(20, x + 14, y + 10, shown, editing ? C_INK : C_YELLOW, 1, ALIGN_LEFT);
        else
            kit_text(FONT_MONO, 20, x + 14, y + 10, shown, editing ? C_INK : C_YELLOW, 1, ALIGN_LEFT);
    } else
        kit_text(FONT_LABEL, 17, x + 14, y + 12, placeholder, C_GREY, 1, ALIGN_LEFT);
    if (it.activate && !editing) {
        if (a->edit)
            screens_commit_edit(a);
        snprintf(a->edit_backup, sizeof a->edit_backup, "%s", buf);
        a->edit = id;
        a->osk_idx = U.in->pad ? 0 : -1;
        if (id == EDIT_CODE && !buf[0] && U.in->pad)
            snprintf(buf, len, "BT1-");
        SDL_StartTextInput(U.win);
    } else if (editing) {
        size_t n = strlen(buf);
        if (!U.in->pad && (U.in->text[0] || U.in->backspace || U.in->paste || U.in->enter))
            a->osk_idx = -1;
        if (U.in->text[0] && n + strlen(U.in->text) < len - 1)
            strcat(buf, U.in->text);
        if ((U.in->backspace || U.in->west) && n)
            buf[n - 1] = 0;
        if (U.in->paste) {
            char *clip = SDL_GetClipboardText();
            if (id == EDIT_CODE)
                paste_code(a, clip);
            else if (clip) {
                const char *s = clip + strspn(clip, " \t\r\n");
                snprintf(buf, len, "%s", s);
                buf[strcspn(buf, " \t\r\n")] = 0;
            }
            SDL_free(clip);
        }
        if (U.in->back) {
            screens_cancel_edit(a);
            U.in->back = 0;
            U.in->accept = 0;
            U.in->enter = 0;
        } else if (U.in->enter && a->osk_idx < 0) {
            screens_commit_edit(a);
            U.in->accept = 0;
            U.in->enter = 0;
        }
    }
    return it;
}

/* Pad-friendly compact on-screen keypad for BT1 join codes (Crockford base32: zero look-alikes I/L/O/U)
 * and IP:port addresses (digits, '.', ':', plus 1-tap ':7845'). Returns 1 when DONE was pressed. */
static int draw_osk(int id, char *buf, size_t len, float x, float y)
{
    static const char *const code_keys[] = {
        "0", "1", "2", "3", "4", "5", "6", "7", "8",
        "9", "A", "B", "C", "D", "E", "F", "G", "H",
        "J", "K", "M", "N", "P", "Q", "R", "S", "T",
        "V", "W", "X", "Y", "Z", "-", "DEL", "CLR", "DONE",
    };
    static const char *const addr_keys[] = {
        "1", "2", "3", "DEL",
        "4", "5", "6", "CLR",
        "7", "8", "9", ":7845",
        "0", ".", ":", "DONE",
    };
    App *a = U.a;
    const ThemePalette *P = theme_pal();
    const char *const *keys = (id == EDIT_CODE) ? code_keys : addr_keys;
    int cols = (id == EDIT_CODE) ? 9 : 4;
    int rows = 4;
    int total = cols * rows;
    float bw = (id == EDIT_CODE) ? 50.0f : 104.0f;
    float bh = 48.0f, gap = 6.0f;
    float pad = 18.0f;
    float pw = pad * 2 + (float)cols * bw + (float)(cols - 1) * gap;
    float ph = 112.0f + (float)rows * bh + (float)(rows - 1) * gap + 22.0f;
    int i, pressed = -1;
    (void)x;
    (void)y;

    if (a->osk_idx < 0 && U.in->pad)
        a->osk_idx = 0;
    if (a->osk_idx < 0)
        return 0;

    if (U.in->nav_x) {
        int r = a->osk_idx / cols, c = (a->osk_idx % cols + U.in->nav_x + cols) % cols;
        a->osk_idx = r * cols + c;
        U.in->nav_x = 0;
    }
    if (U.in->nav_y) {
        int r = (a->osk_idx / cols + U.in->nav_y + rows) % rows, c = a->osk_idx % cols;
        a->osk_idx = r * cols + c;
        U.in->nav_y = 0;
    }
    if (U.in->accept) {
        pressed = a->osk_idx;
        U.in->accept = 0;
        U.in->enter = 0;
    }
    if (U.in->play) {
        pressed = total - 1; /* Start = DONE */
        U.in->play = 0;
    }

    /* L4 centered modal over 62% dark scrim (draws outside scroll clip so entire viewport is isolated!) */
    kit_clip_pop();
    kit_rect(0, 0, KIT_W, KIT_H, C_INK, 0.62f);
    x = (KIT_W - pw) * 0.5f;
    y = (KIT_H - ph) * 0.5f;
    kit_glow_rrect(x - 4, y - 4, pw + 8, ph + 8, 14.0f, C_YELLOW, 0.30f);
    theme_box(x, y, pw, ph, P->panel, 3, 8);
    kit_text(FONT_DISPLAY, 22, x + pad, y + 12,
             id == EDIT_CODE ? "PAD KEYPAD (0=ZERO, NO I/L/O/U)" : "PAD KEYPAD (LAN IP:PORT)", P->accent, 1, ALIGN_LEFT);
    /* Live formatted preview bar inside modal */
    theme_box(x + pad, y + 42, pw - 2 * pad, 38, C_INK, 2, 0);
    if (id == EDIT_CODE)
        kit_text_code(22, x + pad + 12, y + 48, buf[0] ? buf : "BT1-", C_YELLOW, 1, ALIGN_LEFT);
    else
        kit_text(FONT_MONO, 22, x + pad + 12, y + 48, buf[0] ? buf : "192.168.1.", C_YELLOW, 1, ALIGN_LEFT);
    kit_text(FONT_BODY, 16, x + pad, y + 86, "A type · X delete · Start done · B cancel", P->text_dim, 1, ALIGN_LEFT);

    for (i = 0; i < total; i++) {
        int r = i / cols, c = i % cols;
        float kx = x + pad + (float)c * (bw + gap);
        float ky = y + 114.0f + (float)r * (bh + gap);
        int hot = inside(kx, ky, bw, bh);
        int foc = (i == a->osk_idx);
        const char *lbl = keys[i];
        int special = strlen(lbl) > 1;
        Rgb fill = foc ? C_YELLOW : (!strcmp(lbl, "DONE") ? C_GREEN_HI : special ? C_CYAN : P->card);
        Rgb fg = (foc || !strcmp(lbl, "DONE") || special) ? C_INK : P->text;
        theme_box(kx, ky, bw, bh, fill, 2, 0);
        if (foc)
            kit_frame(kx - 2, ky - 2, bw + 4, bh + 4, 2.5f, P->accent, 1);
        if (!special && lbl[0] == '0')
            kit_text_code(21.0f, kx + bw * 0.5f, ky + 11.0f, lbl, fg, 1, ALIGN_CENTER);
        else
            kit_text(special ? FONT_LABEL : FONT_MONO, special ? 16.0f : 21.0f, kx + bw * 0.5f, ky + (special ? 14.0f : 11.0f),
                     lbl, fg, 1, ALIGN_CENTER);
        if (hot && U.in->mouse_moved)
            a->osk_idx = i;
        if (hot && U.in->click) {
            U.in->click = 0;
            pressed = i;
        }
    }
    kit_clip_push(304, 114, 938, 542);

    if (pressed >= 0 && pressed < total) {
        const char *k = keys[pressed];
        size_t n = strlen(buf);
        if (!strcmp(k, "DEL")) {
            if (n)
                buf[n - 1] = 0;
        } else if (!strcmp(k, "CLR")) {
            buf[0] = 0;
        } else if (!strcmp(k, "DONE")) {
            a->edit = 0;
            a->osk_idx = -1;
            SDL_StopTextInput(U.win);
            return 1;
        } else if (n + strlen(k) < len - 1) {
            strcat(buf, k);
        }
    }
    return 0;
}

/* The code of the game this launcher is hosting: written by btdd_play to <settings>/netplay/joincode.txt while it
 * waits or plays (removed when it ends). --demo shows BTDD_DEMO_JOINCODE (UI screenshots). */
static int host_code(App *a, char *out, size_t len)
{
    char path[1200];
    FILE *f;
    out[0] = 0;
    if (a->demo) {
        const char *d = SDL_getenv("BTDD_DEMO_JOINCODE");
        if (d)
            snprintf(out, len, "%s", d);
        return out[0] != 0;
    }
    if (!a->game)
        return 0;
    snprintf(path, sizeof path, "%s/netplay/joincode.txt", a->data_dir);
    if ((f = fopen(path, "r")) != NULL) {
        if (fgets(out, (int)len, f))
            out[strcspn(out, "\r\n")] = 0;
        fclose(f);
    }
    return strncmp(out, "BT1-", 4) == 0;
}

static void draw_online(void)
{
    App *a = U.a;
    Config *c = &a->cfg;
    const ThemePalette *P = theme_pal();
    float lx = PX, rx = PX + 470, y0 = RY;
    char port[16], v[32], code[40];
    int d, code_join_idx = -1, addr_join_idx = -1;
    It it;
    /* left: host / join */
    kit_text(FONT_DISPLAY, 20, lx + 2, y0, "HOST", P->accent, 1, ALIGN_LEFT);
    snprintf(port, sizeof port, "%d", c->net_port);
    it = item(lx, y0 + 30, 200, 40);
    theme_button(lx, y0 + 30, 200, 40, "HOST GAME", C_YELLOW, C_INK, it.focused, a->game != NULL);
    if (it.activate && app_ready(a)) {
        const char *ex[] = {"--host", port, NULL};
        if (a->edit && a->osk_idx < 0)
            screens_commit_edit(a);
        else
            screens_cancel_edit(a);
        if (app_launch_game(a, "Play · 2P online (host)", ex) == 0)
            app_toast(a, "Hosting: the join code is copied in the game");
    } else if (it.activate)
        app_toast(a, "Finish the first run first");
    kit_text_wrap(FONT_BODY, 16, lx + 214, y0 + 30, 230, 20, "You are player 1. Your join code shows below and in the game.", P->text_dim, 1);

    if (host_code(a, code, sizeof code)) { /* hosting: the code, large with guaranteed slashed zeros */
        if (a->edit == EDIT_CODE)
            screens_cancel_edit(a);
        size_t n = strlen(code);
        char l1[24], l2[24];
        snprintf(l1, sizeof l1, "%.15s", code);
        snprintf(l2, sizeof l2, "%s", n > 16 ? code + 16 : "");
        theme_box(lx, y0 + 92, 444, 152, C_INK, 3, 4.0f);
        kit_text(FONT_DISPLAY, 18, lx + 14, y0 + 100, "YOUR JOIN CODE: SEND IT TO PLAYER 2", C_YELLOW, 1, ALIGN_LEFT);
        kit_text_code(30, lx + 222, y0 + 130, l1, C_PAPER, 1, ALIGN_CENTER);
        kit_text_code(30, lx + 222, y0 + 166, l2, C_PAPER, 1, ALIGN_CENTER);
        kit_text(FONT_BODY, 16, lx + 14, y0 + 210, "0 = zero (never O) · dashes optional", C_GREY, 1, ALIGN_LEFT);
        it = item(lx + 310, y0 + 204, 120, 30);
        theme_button(lx + 310, y0 + 204, 120, 30, "COPY", C_CYAN, C_INK, it.focused, 0);
        if (it.activate) {
            app_toast(a, SDL_SetClipboardText(code) ? "Join code copied" : "Clipboard unavailable");
        }
        goto address;
    }
    kit_text(FONT_DISPLAY, 20, lx + 2, y0 + 92, "JOIN WITH A CODE", P->accent, 1, ALIGN_LEFT);
    {
        It tf = text_field(EDIT_CODE, lx, y0 + 118, 444, a->join_code, sizeof a->join_code,
                           U.in->pad ? "Press A for keypad (0=zero, dashes optional)" : "Enter, then Ctrl+V (dashes optional)");
        It j = item(lx, y0 + 190, 140, 38);
        It p = item(lx + 152, y0 + 190, 140, 38);
        (void)tf;
        code_join_idx = j.idx;
        kit_text(FONT_BODY, 16, lx + 2, y0 + 166, "0 = zero (never letter O) · dashes optional", P->text_dim, 1, ALIGN_LEFT);
        theme_button(lx, y0 + 190, 140, 38, "JOIN", C_YELLOW, C_INK, j.focused, !a->join_code[0]);
        theme_button(lx + 152, y0 + 190, 140, 38, "PASTE", C_CYAN, C_INK, p.focused, 0);
        if (j.focused && U.in->nav_x > 0) {
            a->focus[SCR_ONLINE] = p.idx;
            U.nav_x_used = 1;
        } else if (p.focused && U.in->nav_x < 0) {
            a->focus[SCR_ONLINE] = j.idx;
            U.nav_x_used = 1;
        }
        if (j.activate && a->join_code[0] && app_ready(a)) {
            const char *ex[] = {"--join-code", a->join_code, NULL};
            app_launch_game(a, "Play · 2P online (join code)", ex);
        }
        if (p.activate) {
            char *clip = SDL_GetClipboardText();
            paste_code(a, clip);
            SDL_free(clip);
        }
    }
address:
    kit_text(FONT_DISPLAY, 20, lx + 2, y0 + 256, "OR JOIN AN ADDRESS", P->accent, 1, ALIGN_LEFT);
    {
        It af = text_field(EDIT_ADDR, lx, y0 + 286, 300, c->net_join, sizeof c->net_join,
                           U.in->pad ? "Press A for IP:port keypad" : "IP:port");
        It aj = item(lx + 312, y0 + 289, 132, 38);
        addr_join_idx = aj.idx;
        theme_button(lx + 312, y0 + 289, 132, 38, "JOIN", P->card, P->text, aj.focused, !c->net_join[0]);
        if (af.focused && U.in->nav_x > 0) {
            a->focus[SCR_ONLINE] = aj.idx;
            U.nav_x_used = 1;
        } else if (aj.focused && U.in->nav_x < 0) {
            a->focus[SCR_ONLINE] = af.idx;
            U.nav_x_used = 1;
        }
        if (aj.activate && c->net_join[0] && app_ready(a)) {
            const char *ex[] = {"--join", c->net_join, NULL};
            app_save_settings(a);
            app_launch_game(a, "Play · 2P online (address)", ex);
        }
    }

    /* right: settings + how it connects */
    choice_w = 150;
    kit_rect(rx - 20, y0, 3, 470, P->text, 0.16f);
    {
        float save_px = RY;
        RY = y0;
        snprintf(v, sizeof v, "%d", c->net_delay);
        {
            It r = item(rx, RY, PR - rx, 54);
            if (r.focused)
                kit_rect(rx, RY, PR - rx, 54, C_YELLOW, P->dark ? 0.18f : 0.34f), kit_frame(rx, RY, PR - rx, 54, 3, P->dark ? C_YELLOW : C_INK, 1);
            kit_text(FONT_LABEL, 20, rx + 10, RY + 4, "Input delay", P->text, 1, ALIGN_LEFT);
            kit_text(FONT_BODY, 16, rx + 10, RY + 29, "frames; 2-3 on slow links", P->text_dim, 1, ALIGN_LEFT);
            d = ctl_choice(r, RY + 27, v, 0);
            if (d)
                c->net_delay = SDL_clamp(c->net_delay + d, 0, 3), app_save_settings(a);
            RY += 58;
        }
        {
            It r = item(rx, RY, PR - rx, 54);
            if (r.focused)
                kit_rect(rx, RY, PR - rx, 54, C_YELLOW, P->dark ? 0.18f : 0.34f), kit_frame(rx, RY, PR - rx, 54, 3, P->dark ? C_YELLOW : C_INK, 1);
            kit_text(FONT_LABEL, 20, rx + 10, RY + 4, "Host port", P->text, 1, ALIGN_LEFT);
            kit_text(FONT_BODY, 16, rx + 10, RY + 29, "UDP for hosting and LAN", P->text_dim, 1, ALIGN_LEFT);
            d = ctl_choice(r, RY + 27, port, 0);
            if (d)
                c->net_port = SDL_clamp(c->net_port + d, 1024, 65535), app_save_settings(a);
            RY += 58;
        }
        {
            It r = item(rx, RY, PR - rx, 54);
            int on = c->net_stun[0] != 0;
            if (r.focused)
                kit_rect(rx, RY, PR - rx, 54, C_YELLOW, P->dark ? 0.18f : 0.34f), kit_frame(rx, RY, PR - rx, 54, 3, P->dark ? C_YELLOW : C_INK, 1);
            kit_text(FONT_LABEL, 20, rx + 10, RY + 4, "Join codes (STUN)", P->text, 1, ALIGN_LEFT);
            kit_text(FONT_BODY, 16, rx + 10, RY + 29, "public server sees your IP", P->text_dim, 1, ALIGN_LEFT);
            if (ctl_toggle(r, RY + 27, on, 0)) {
                snprintf(c->net_stun, sizeof c->net_stun, "%s", on ? "" : "stun.l.google.com:19302");
                app_save_settings(a);
            }
            RY += 66;
        }
        kit_text(FONT_DISPLAY, 20, rx + 2, RY, "HOW IT CONNECTS", P->accent, 1, ALIGN_LEFT);
        kit_text_wrap(FONT_BODY, 16, rx + 4, RY + 30, PR - rx - 10, 22,
                      "On the same network, try the host's LAN address. Internet joins depend on both routers. "
                      "When joining by code, send your code back if prompted after 20 s. Use the same ROM, build and gameplay mods.",
                      P->text_dim, 1);
        RY = save_px + 480;
    }
    choice_w = 230;
    if (a->edit == EDIT_CODE) {
        if (draw_osk(EDIT_CODE, a->join_code, sizeof a->join_code, rx - 30, y0 + 50) && code_join_idx >= 0)
            a->focus[SCR_ONLINE] = code_join_idx; /* jump straight to JOIN (code) */
    } else if (a->edit == EDIT_ADDR && addr_join_idx >= 0) {
        if (draw_osk(EDIT_ADDR, c->net_join, sizeof c->net_join, rx - 16, y0 + 50))
            a->focus[SCR_ONLINE] = addr_join_idx; /* jump straight to JOIN (address) */
    }
}

/* ---------------------------------------------------------------- BUILDS */
static void draw_builds(void)
{
    App *a = U.a;
    int d;
    SDL_PathInfo pi;
    int have_play = SDL_GetPathInfo(a->play_exe, &pi);
    row_info("Game engine", "next to the launcher", have_play || a->demo ? "btdd_play · found" : "MISSING", FONT_LABEL);
#ifdef BTDD_HAVE_M15
    {
        char eng[64];
        snprintf(eng, sizeof eng, "M15 built-in · %d routines", m15_routine_count());
        row_info("Native C engine", "compiled directly into the executable (no runtime compiler)", eng, FONT_LABEL);
    }
#else
    {
        char cache[96];
        int have_jit = SDL_GetPathInfo(a->jit_exe, &pi);
        app_cache_info(a, cache, sizeof cache);
        row_info("Native compiler", "compiles your ROM's code on first run (M5)", have_jit || a->demo ? "btdd_jit · found" : "not in this download", FONT_LABEL);
        if (row_button("Native cache", cache, "REBUILD", C_YELLOW)) {
            app_clear_cache(a);
            go(SCR_FIRST_RUN);
            app_start_first_run(a, STEP_COMPILE);
        }
    }
#endif
    if (row_button("Self-check", "boots to the title in the background and compares frames", "RUN", C_PAPER)) {
        go(SCR_FIRST_RUN);
        app_start_first_run(a, STEP_CHECK);
    }
    if ((d = row_choice("Picture timing", "old = matches FCEUX (default); new = newer PPU model", a->cfg.ppu_new ? "New" : "Old", 0)))
        a->cfg.ppu_new = !a->cfg.ppu_new, app_save_settings(a);
    RY += 6;
    group("VERSIONS");
    row_info("Launcher", NULL, "Pond to Pavement " LAUNCHER_VERSION, FONT_MONO);
#ifdef BTDD_GIT_HASH
    row_info("Source", NULL, BTDD_GIT_HASH, FONT_MONO);
#endif
    row_info("Newest version", "update checks: Settings > About (once a day, only reads the version)",
             a->updates != 1 ? "checks off" : app_update_available(a) ? a->update_tag : a->update_tag[0] ? "you have it" : "not checked yet",
             FONT_LABEL);
}

/* ---------------------------------------------------------------- LOGS */
static int log_sel;
static void draw_logs(void)
{
    App *a = U.a;
    const ThemePalette *P = theme_pal();
    int i;
    float y;
    kit_text(FONT_LABEL, 16, PX + 10, RY, "WHEN", P->accent, 1, ALIGN_LEFT);
    kit_text(FONT_LABEL, 16, PX + 170, RY, "WHAT", P->accent, 1, ALIGN_LEFT);
    kit_text(FONT_LABEL, 16, PX + 560, RY, "RESULT", P->accent, 1, ALIGN_LEFT);
    kit_text(FONT_LABEL, 16, PX + 720, RY, "TIME", P->accent, 1, ALIGN_LEFT);
    kit_rect(PX, RY + 22, PR - PX, 3, P->text, 0.8f);
    y = RY + 28;
    if (!a->n_logs)
        kit_text(FONT_BODY, 16, PX + 10, y + 10, "No runs yet. Every game start and first run gets a log here.", P->text_dim, 1, ALIGN_LEFT);
    for (i = 0; i < a->n_logs && i < 6; i++) {
        LogEntry *e = &a->logs[i];
        It it = item(PX, y, PR - PX, 34);
        int ok = !strcmp(e->result, "ok");
        if (it.focused)
            log_sel = i;
        if (i == log_sel)
            kit_rect(PX, y, PR - PX, 34, C_YELLOW, P->dark ? 0.22f : 0.40f);
        kit_text(FONT_LABEL, 16, PX + 10, y + 6, e->when, P->text, 1, ALIGN_LEFT);
        kit_text(FONT_LABEL, 16, PX + 170, y + 6, e->what[0] ? e->what : "?", P->text, 1, ALIGN_LEFT);
        theme_badge(PX + 560, y + 5, e->result, ok ? C_CYAN : !strcmp(e->result, "running") ? C_YELLOW : C_RED, ok || !strcmp(e->result, "running") ? C_INK : C_PAPER);
        kit_text(FONT_LABEL, 16, PX + 720, y + 6, e->took, P->text, 1, ALIGN_LEFT);
        kit_rect(PX, y + 34, PR - PX, 1, P->text, 0.14f);
        y += 36;
    }
    /* tail of the selected log (15px crisp monospace) */
    y = RY + 248;
    theme_box(PX, y, PR - PX, 206, C_INK, 3, 0);
    if (a->demo) {
        static const char *const ex[] = {"# what: Play · 2P online (host)", "# started: 24 Nov 17:31",
                                         "net    upnp: port 7845 open, join code copied",
                                         "net    player 2 connected, ping 38 ms, settings match",
                                         "stop   frames 151,210  rollbacks avg 1.4  max 5", "# took: 42 min", "# result: ok"};
        int k;
        for (k = 0; k < 7; k++)
            kit_text(FONT_MONO, 15.0f, PX + 14, y + 12 + (float)k * 24, ex[k], ex[k][0] == '#' ? C_YELLOW : 0xd8d6e8, 1, ALIGN_LEFT);
    } else if (log_sel < a->n_logs) {
        size_t n = 0;
        char *buf = (char *)SDL_LoadFile(a->logs[log_sel].file, &n);
        if (buf) {
            const char *lines[8];
            int nl = 0, k;
            char *s = buf + n;
            const char *prof = SDL_getenv("USERPROFILE");
            while (s > buf && nl < 8) {
                s--;
                if (*s == '\n' || s == buf) {
                    if (s != buf)
                        *s = 0;
                    if (s[s == buf ? 0 : 1])
                        lines[nl++] = s == buf ? s : s + 1;
                }
            }
            for (k = nl - 1; k >= 0; k--) {
                char ln[220];
                const char *src = lines[k];
                size_t pl = prof ? strlen(prof) : 0;
                char *hit;
                snprintf(ln, sizeof ln, "%s", src);
                ln[strcspn(ln, "\r")] = 0;
                if (pl > 3 && (hit = strstr(ln, prof)) != NULL) {
                    char tail[220];
                    snprintf(tail, sizeof tail, "%s", hit + pl);
                    snprintf(hit, sizeof ln - (size_t)(hit - ln), "%%USERPROFILE%%%s", tail);
                }
                if (strlen(ln) > 92)
                    ln[92] = 0;
                kit_text(FONT_MONO, 15.0f, PX + 14, y + 12 + (float)(nl - 1 - k) * 23, ln,
                         ln[0] == '#' ? C_YELLOW : 0xd8d6e8, 1, ALIGN_LEFT);
            }
            SDL_free(buf);
        }
    }
    y += 220;
    {
        It s = item(PX, y, 190, 38), o = item(PX + 204, y, 190, 38);
        theme_button(PX, y, 190, 38, "SAVE REPORT", C_YELLOW, C_INK, s.focused, 0);
        theme_button(PX + 204, y, 190, 38, "OPEN FOLDER", P->card, P->text, o.focused, 0);
        kit_text_wrap(FONT_BODY, 16, PX + 414, y, 460, 20,
                      "A report saves recent logs and settings (user name removed). Nothing is sent anywhere.",
                      P->text_dim, 1);
        if (s.activate) {
            char dir[1300];
            if (app_save_report(a, dir, sizeof dir) == 0) {
                app_open_folder(dir);
                app_toast(a, "Report saved");
            } else
                app_toast(a, "Could not save the report");
        }
        if (o.activate) {
            char dir[1100];
            snprintf(dir, sizeof dir, "%s/logs", a->data_dir);
            app_open_folder(dir);
        }
    }
    RY = y + 52;
}

/* ---------------------------------------------------------------- DID YOU KNOW? (FUN FACTS) */
static void draw_facts(void)
{
    typedef struct Fact {
        int cat; /* 1=6502 Tricks, 2=Audio VM, 3=1993 Bugs, 4=Secrets */
        const char *tag;
        const char *title;
        const char *body;
        const char *extra;
    } Fact;
    static const char *const CATS[5] = {"ALL", "6502 TRICKS", "AUDIO VM", "1993 BUGS", "SECRETS"};
    static const Fact FACTS[] = {
        {
            4, "BANK 2  ·  PLAYTIME FORMATTER",
            "THE \"AGES\" PLAYTIME EASTER EGG",
            "When you finish the game, Bank 2 formats your total play time for the victory screen. If your run takes "
            "so long that the digits overflow the display clock, the 1993 code stops printing numbers altogether "
            "and copies a cheeky 8-character fallback message onto the screen saying it took ages!",
            "Verified in 100% byte-identical btdd-decomp (format_playtime_ascii_or_ages_str, zero ROM bytes shipped)."
        },
        {
            2, "BANK 3  ·  SOUND DRIVER DEBUG TRAP",
            "A LEFTOVER 1993 NES DEVKIT STROBE CRASH TRAP",
            "Hidden inside the sound bank sits an unreachable 9-byte infinite loop that rapidly toggles the "
            "NES PPUMASK register ($2001) at roughly 75 kHz -- flashing monochrome, blue tint, and display enable bits "
            "non-stop. On a 1993 CRT devkit without a modern debugger, a flashing grey-blue screen immediately told "
            "the programmer the audio driver had hit a fatal state.",
            "Named debug_flash_ppumask_hang in btdd-decomp (Bank 3)."
        },
        {
            1, "BANK 5  ·  VRAM STACK BLITTER",
            "HIJACKING THE 6502 HARDWARE STACK FOR SPEED",
            "The NES VBlank window is only ~2,273 CPU cycles wide. To blast scrolling background tile strips into "
            "video RAM fast enough, the engine saves the CPU stack pointer, points the hardware stack directly at a "
            "staged tile buffer in RAM page $0100, and streams tiles straight into PPU VRAM with PLA -> STA $2007 loops!",
            "Named vram_stack_blit_dispatch in btdd-decomp (Bank 5)."
        },
        {
            2, "BANK 3  ·  7-BIT SOFTWARE PCM DRUMS",
            "NO DMC DMA: RAW SOFTWARE PCM PERCUSSION",
            "Most NES games play 1-bit DPCM drum samples through hardware DMA. This 1993 engine skips DMC DMA "
            "completely -- instead, the 6502 synthesizes kick, tom, and snare waveforms on the fly in tightly "
            "cycle-counted loops and writes raw 7-bit PCM straight into $4011 for punchy, gritty percussion.",
            "Measured at over 649,000 raw $4011 writes across a single 2-player playthrough!"
        },
        {
            1, "BANK 6  ·  EXACT RASTER TIMING",
            "A SINGLE-CYCLE BINARY-WEIGHTED 6502 DELAY",
            "To swap graphics mid-screen cleanly without visual shimmer, Bank 6 includes a tiny 21-byte routine that "
            "delays by an exact number of CPU cycles encoded in the A register's bits: bit 0 uses the 1-cycle "
            "branch-taken penalty (lsr a / bcs +0 = +1 cycle!), bit 1 adds +2, bit 2 adds +4, and upper bits loop "
            "for +8 cycles each.",
            "Named delay_exact_cycles_from_a in btdd-decomp (Bank 6)."
        },
        {
            4, "BANK 6  ·  SECRET WARP ZONES",
            "THE 5-LIVES VS. 10-LIVES LEVEL-SELECT GATE",
            "Two hidden title-screen cheat codes unlock 5 lives or 10 lives plus the secret level-select menu. Inside "
            "the menu drawer, the code explicitly checks whether starting lives equals 10 before printing Stage 6 and "
            "beyond -- that single check is the exact difference between the two secret warp zones!",
            "Toggle starting lives cleanly under Gameplay -> Cheats or press F9 in game."
        },
        {
            1, "BANK 2 & BANK 7  ·  CHR-RAM STREAMING",
            "SELF-COPIED RAM CODE FOR HUGE FIGHTER ANIMATIONS",
            "The cartridge uses AxROM with 8 KB of writable CHR-RAM and zero hardware sprite bank-switching. To give "
            "all five fighters huge, expressive move sets simultaneously, Bank 7 copies an unrolled tile-copy routine "
            "into CPU RAM at $0782 so Bank 2 can stream 256 bytes of live player frames into video RAM every frame!",
            "Named init_sprite0_oam_and_install_ram_chr_copy in btdd-decomp (Bank 7)."
        },
        {
            1, "BANK 3  ·  CUSTOM HUFFMAN TEXT",
            "PACKED TO THE LAST BYTE WITH LETTER FREQUENCIES",
            "All 8 banks of the 256 KB cartridge are packed almost completely full with barely any spare padding. To "
            "fit all the story briefings and boss taunts, the developers built a custom Huffman compressor ordered by "
            "exact English letter frequency in the script: space, E, T, A, O, S, I, N, R, H, L...",
            "And menu strings in Bank 6 even drop null terminators by setting bit 7 on the final letter!"
        },
        {
            4, "BANK 0  ·  STAGE ROUTING",
            "INTERNAL STAGE NUMBERS ARE SCRAMBLED (3, 5, 2, 4, 8, 9, 6)",
            "Inside the engine, Stages 1 through 7 aren't numbered 1 to 7 at all -- they map to internal level IDs "
            "3, 5, 2, 4, 8, 9, and 6! That scrambled table is a classic fingerprint of rearranging level order "
            "and adding sub-areas during 1993 development.",
            "Bank 3's sound driver also indexes 24 song slots (including 5 unused slots!) and 127 SFX streams."
        },
        {
            3, "BANK 0  ·  ORIGINAL 1993 CARTRIDGE BUG",
            "THE STAGE 1 OFF-SCREEN RUNAWAY ENEMY SOFTLOCK",
            "If you jump-kick a dashing Stage 1 enemy off the right edge of the screen during a scroll-locked arena "
            "wave, the original 1993 code never clears his sprint bits -- sending him sprinting rightward into the "
            "void at 240 px/s until his 16-bit world X coordinate wraps past 65,535 pixels (~4.5 minutes later!).",
            "Our optional Off-screen softlock fix (Gameplay -> Bug Fixes) catches this cleanly while keeping pure mode!"
        }
    };
    const int n_all = (int)(sizeof FACTS / sizeof FACTS[0]);
    int matches[16], n_match = 0, i;
    App *a = U.a;
    const ThemePalette *P = theme_pal();

    /* Category filter pills (horizontal control sets U.nav_x_used = 1 per ENGINEERING_LESSONS §10!) */
    {
        float cx = PX;
        It cat_it = item(PX, RY, PR - PX, 36);
        if (cat_it.focused && cat_it.dx) {
            U.nav_x_used = 1;
            a->fact_cat = (a->fact_cat + cat_it.dx + 5) % 5;
            a->fact_idx = 0;
        }
        for (i = 0; i < 5; i++) {
            float cw = kit_text_width(FONT_LABEL, 16, CATS[i]) + 26;
            int on = (a->fact_cat == i);
            theme_box(cx, RY, cw, 32, on ? C_YELLOW : P->card, 2, 0);
            if (cat_it.focused && on)
                kit_frame(cx - 3, RY - 3, cw + 6, 38, 2.5f, P->accent, 1);
            kit_text(FONT_LABEL, 16, cx + cw * 0.5f, RY + 6, CATS[i], on ? C_INK : P->text, 1, ALIGN_CENTER);
            if (cat_it.clicked && inside(cx, RY, cw, 32)) {
                a->fact_cat = i;
                a->fact_idx = 0;
            }
            cx += cw + 8;
        }
        RY += 44;
    }

    for (i = 0; i < n_all; i++)
        if (a->fact_cat == 0 || FACTS[i].cat == a->fact_cat)
            matches[n_match++] = i;
    if (n_match == 0)
        matches[n_match++] = 0;

    {
        int idx = ((a->fact_idx % n_match) + n_match) % n_match;
        const Fact *f = &FACTS[matches[idx]];
        char num[48];
        float card_x = PX, card_y = RY, card_w = PR - PX, card_h = 372;
        float y = card_y + 18;

        if (U.in->nav_x && !U.nav_x_used) {
            U.nav_x_used = 1;
            idx = ((idx + U.in->nav_x) % n_match + n_match) % n_match;
            a->fact_idx = idx;
            f = &FACTS[matches[idx]];
            U.in->nav_x = 0;
        }

        theme_box(card_x, card_y, card_w, card_h, P->card, 3, 5);
        snprintf(num, sizeof num, "FACT %d OF %d", idx + 1, n_match);
        theme_badge(card_x + 24, y, num, C_YELLOW, C_INK);
        theme_badge(card_x + 24 + theme_badge_width(num) + 10, y, f->tag, C_CYAN, C_INK);
        y += 40;
        kit_text(FONT_DISPLAY, 31, card_x + 24, y, f->title, P->accent, 1, ALIGN_LEFT);
        y += 44;
        kit_rect(card_x + 24, y, card_w - 48, 3, P->text, 0.14f);
        y += 16;
        kit_text_wrap(FONT_BODY, 18, card_x + 24, y, card_w - 48, 27, f->body, P->text, 1);
        theme_box(card_x + 24, card_y + card_h - 78, card_w - 48, 56, P->panel, 2, 0);
        kit_text_wrap(FONT_BODY, 16, card_x + 38, card_y + card_h - 68, card_w - 76, 20, f->extra, P->text_dim, 1);

        {
            float by = card_y + card_h + 18;
            It prev = item(PX, by, 164, 42);
            It rnd = item(PX + 178, by, 188, 42);
            It next = item(PX + 380, by, 164, 42);
            theme_button(PX, by, 164, 42, "‹ PREV", P->card, P->text, prev.focused, 0);
            theme_button(PX + 178, by, 188, 42, "SURPRISE ME", C_CYAN, C_INK, rnd.focused, 0);
            theme_button(PX + 380, by, 164, 42, "NEXT ›", C_YELLOW, C_INK, next.focused, 0);
            kit_text(FONT_LABEL, 16, PR - 6, by + 12, "100% verified from btdd-decomp", P->text_dim, 1, ALIGN_RIGHT);
            if (prev.activate)
                a->fact_idx = (idx + n_match - 1) % n_match;
            if (next.activate)
                a->fact_idx = (idx + 1) % n_match;
            if (rnd.activate) {
                int r = (int)((SDL_GetTicks() / 17u + (Uint64)idx * 3u + 1u) % (Uint64)n_match);
                if (r == idx && n_match > 1)
                    r = (idx + 1) % n_match;
                a->fact_idx = r;
            }
            RY = by + 56;
        }
    }
}

/* ---------------------------------------------------------------- ABOUT */
static void draw_about(void)
{
    App *a = U.a;
    const ThemePalette *P = theme_pal();
    float x = PX + 266, y = RY;
    theme_emblem(PX + 118, RY + 108, 210);
    kit_text(FONT_DISPLAY, 30, PX + 118, RY + 224, "POND TO PAVEMENT", P->text, 1, ALIGN_CENTER);
    kit_text(FONT_LABEL, 16, PX + 118, RY + 260, "YOUR ROM. OUR ENGINE.", P->accent, 1, ALIGN_CENTER);
    y += kit_text_wrap(FONT_BODY, 16, x, y, PR - x - 10, 22,
                       "Pond to Pavement rebuilds a 1993 NES game as a native PC program from your own ROM. It ships no "
                       "game code, graphics, music or names; everything you see before you press PLAY is our own work.",
                       P->text, 1) + 10;
    y += kit_text_wrap(FONT_BODY, 16, x, y, PR - x - 10, 22,
                       "Not affiliated with or endorsed by the game's publishers or by Nintendo. It needs a legally "
                       "obtained ROM of Battletoads & Double Dragon (USA).",
                       P->text, 1) + 14;
    {
        static const char *const k[4] = {"CODE", "ART", "FONTS", "LIBRARIES"};
        static const char *const v[4] = {"MIT licence", "launcher art and logo: our own, MIT",
                                         "Bangers, Barlow (+Condensed), JetBrains Mono, Press Start 2P (OFL)",
#ifdef BTDD_HAVE_M15
                                         "SDL3 (zlib), stb_truetype (MIT), miniupnpc (BSD)"
#else
                                         "SDL3 (zlib), stb_truetype (MIT), miniupnpc (BSD), TinyCC (LGPL, separate DLL)"
#endif
        };
        int i;
        for (i = 0; i < 4; i++) {
            kit_text(FONT_LABEL, 16, x, y, k[i], P->accent, 1, ALIGN_LEFT);
            kit_text(FONT_LABEL, 16, x + 110, y, v[i], P->text, 1, ALIGN_LEFT);
            y += 26;
        }
    }
    y += 14;
    {
        It l = item(x, y, 180, 38), p = item(x + 194, y, 200, 38);
        theme_button(x, y, 180, 38, "LICENCES", P->card, P->text, l.focused, 0);
        theme_button(x + 194, y, 200, 38, "PROJECT PAGE", P->card, P->text, p.focused, 0);
        if (l.activate)
            app_open_folder(a->font_dir);
        if (p.activate)
            SDL_OpenURL("https://github.com/ablindingnight/btdd-port");
    }
    y += 54;
    if (update_managed_externally()) {
        kit_text_wrap(FONT_BODY, 16, x, y, PR - x - 20, 20,
                      "RecompLauncher keeps this up to date.", P->text_dim, 1);
    } else {
        int ph = UPD_IDLE;
        uint64_t done = 0, total = 0;
        char st[160], note[200];
        int busy, avail = app_update_available(a), can_up = update_can_upgrade(&a->upd);
        It u = item(x, y, 240, 38);
        It chk = item(x + 252, y, 158, 38);
        update_snapshot(&a->upd, &ph, &done, &total, st, sizeof st);
        busy = ph == UPD_CHECKING || update_blocks_play(ph);
        theme_button(x, y, 240, 38, a->updates == 1 ? "AUTO-CHECK: ON" : "AUTO-CHECK: OFF",
                     a->updates == 1 ? C_YELLOW : P->card, a->updates == 1 ? C_INK : P->text, u.focused, 0);
        theme_button(x + 252, y, 158, 38, ph == UPD_CHECKING ? "CHECKING..." : "CHECK NOW", C_CYAN, C_INK, chk.focused,
                     busy);
        if (avail && can_up) {
            It up = item(x + 422, y, 186, 38);
            theme_button(x + 422, y, 186, 38, "UPGRADE NOW", C_GREEN_HI, C_INK, up.focused, busy);
            if (up.activate && !busy)
                app_start_upgrade(a);
        }
        if (u.activate)
            app_set_updates(a, a->updates != 1);
        if (chk.activate && !busy)
            app_check_updates_now(a);
        y += 48;
        if (update_blocks_play(ph)) {
            float frac = (total > 0 && done <= total) ? (float)((double)done / (double)total)
                         : (ph == UPD_VERIFYING || ph == UPD_APPLYING || ph == UPD_READY_TO_QUIT) ? 1.0f
                                                                                                  : 0.0f;
            kit_text(FONT_BODY, 16, x, y, st[0] ? st : "Upgrading...", P->text, 1, ALIGN_LEFT);
            kit_rect(x, y + 26, PR - x - 20, 14, P->card, 1);
            if (frac > 0.0f)
                kit_rect(x, y + 26, (PR - x - 20) * frac, 14, C_GREEN_HI, 1);
            kit_frame(x, y + 26, PR - x - 20, 14, 2, P->border, 1);
        } else {
            if (st[0])
                snprintf(note, sizeof note, "%s", st);
            else if (avail)
                snprintf(note, sizeof note, "Version %s is available! Click UPGRADE NOW (SHA-256 verified) or open Releases.",
                         a->update_tag);
            else if (a->update_tag[0])
                snprintf(note, sizeof note, "Up to date (v" LAUNCHER_VERSION "). Auto-check asks GitHub once a day; upgrades only run when you click UPGRADE NOW.");
            else
                snprintf(note, sizeof note, "Click CHECK NOW anytime. Auto-check asks GitHub once a day; nothing downloads unless you click UPGRADE NOW.");
            kit_text_wrap(FONT_BODY, 16, x, y, PR - x - 20, 20, note, ph == UPD_ERROR ? P->accent : P->text_dim, 1);
        }
    }
    RY = y + 72;
}

/* ---------------------------------------------------------------- SIMPLE settings */
static void draw_simple(void)
{
    App *a = U.a;
    Config *c = &a->cfg;
    char v[64];
    int d, ch = 0;
    window_text(c, v, sizeof v);
    if ((d = row_choice("Window size", "how big the game window opens", v, 0))) {
        c->scale = SDL_clamp(c->scale + d, 1, 10);
        ch = 1;
    }
    if (row_toggle("Fullscreen", "fill the whole screen (F11 switches in game)", c->fullscreen, 0))
        c->fullscreen = !c->fullscreen, ch = 1;
    if (!mods_shelved(mods_find("widescreen"))) {
        ch |= mod_toggle_row("widescreen", "Widescreen 16:9", "pure-visual 424x240 16:9 widescreen (F10)");
    }
    {
        It it = row_begin("Volume", "left / right in steps of 5%", 0);
        const ThemePalette *P = theme_pal();
        float x = PR - 10 - 300, y = RY + 15, w = 230;
        int pct = (int)(c->volume * 100 + 0.5f);
        theme_halftone_bar(x, y, w, 22, c->volume, T(), 0);
        snprintf(v, sizeof v, "%d%%", pct);
        kit_text(FONT_LABEL, 18, PR - 10, y, v, P->text, 1, ALIGN_RIGHT);
        if (it.dx || (it.clicked && inside(x, y - 6, w, 34))) {
            if (it.dx)
                U.nav_x_used = 1;
            pct = it.dx ? SDL_clamp(pct + 5 * it.dx, 0, 100) : SDL_clamp((int)((U.in->mx - x) / w * 100 + 0.5f), 0, 100);
            c->volume = (float)pct / 100.0f;
            ch = 1;
        }
        row_end("x");
    }
    if (row_button("Keys and gamepads", "which key does what, for player 1 and player 2", "CONTROLS", C_PAPER))
        go(SCR_CONTROLS);
    if (row_button("Controller check", "press buttons and watch them light up", "CHECK", C_CYAN)) {
        a->pad_return = SCR_SIMPLE;
        go(SCR_PADCHECK);
    }
    RY += 10;
    if (row_button("All settings", "graphics presets, cheats, rewind, mods, online, logs and more", "SHOW", C_YELLOW)) {
        app_set_advanced(a, 1);
        go(SCR_DISPLAY);
    }
    if (ch)
        app_save_settings(a);
}

/* ---------------------------------------------------------------- CONTROLLER CHECK */
/* an original two-button pad: body, d-pad, select/start, B and A (lit = pressed) */
static void pad_drawing(float x, float y, const int *on, const char *name, const char *dev)
{
    float w = 420, h = 190, cx, cy;
    int k;
    theme_box(x, y, w, h, 0xd9d4c8, 3, 6);
    kit_rect(x + 3, y + 3, w - 6, 28, C_INK, 1);
    kit_text(FONT_DISPLAY, 22, x + 14, y + 4, name, C_YELLOW, 1, ALIGN_LEFT);
    kit_text(FONT_LABEL, 16, x + w - 12, y + 7, dev, C_PAPER, 1, ALIGN_RIGHT);
    cx = x + 90, cy = y + 112; /* d-pad */
    kit_rect(cx - 16, cy - 50, 32, 100, C_INK, 1);
    kit_rect(cx - 50, cy - 16, 100, 32, C_INK, 1);
    {
        static const float dx[4] = {0, 0, -33, 33}, dy[4] = {-33, 33, 0, 0};
        for (k = 0; k < 4; k++)
            if (on[BTN_UP + k])
                kit_rect(cx + dx[k] - 13, cy + dy[k] - 13, 26, 26, C_YELLOW, 1);
    }
    for (k = 0; k < 2; k++) { /* select, start */
        float px = x + 170 + (float)k * 62, py = y + 120;
        kit_rrect(px - 3, py - 3, 52, 22, 11, C_INK, 1);
        kit_rrect(px, py, 46, 16, 8, on[BTN_SELECT + k] ? C_YELLOW : 0x6a6a72, 1);
        kit_text(FONT_LABEL, 16, px + 23, py + 21, k ? "START" : "SELECT", C_INK, 1, ALIGN_CENTER);
    }
    for (k = 0; k < 2; k++) { /* B, A */
        float bx = x + 320 + (float)k * 62, by = y + 112;
        kit_circle(bx, by, 25, C_INK, 1);
        kit_circle(bx, by, 21, on[k ? BTN_A : BTN_B] ? C_YELLOW : C_RED, 1);
        kit_text(FONT_DISPLAY, 22, bx, by + 26, k ? "A" : "B", C_INK, 1, ALIGN_CENTER);
    }
}

static void draw_padcheck(void)
{
    App *a = U.a;
    const ThemePalette *P = theme_pal();
    const bool *keys = SDL_GetKeyboardState(NULL);
    SDL_JoystickID *ids;
    int count = 0, p, b, held_exit = 0;
    float y = RY + 76;
    ids = SDL_GetGamepads(&count);
    kit_text_wrap(FONT_BODY, 17, PX + 4, RY, PR - PX - 8, 24,
                  a->cfg.pad_layout
                      ? "Press buttons on your keyboard or gamepad (Deck layout: South=A, West=B). Player 1 uses "
                        "gamepad 1, player 2 gamepad 2. To finish: Esc, DONE, or hold START (or L1+R1)."
                      : "Press buttons on your keyboard or gamepad (NES layout: East=A, South=B). Player 1 uses "
                        "gamepad 1, player 2 gamepad 2. To finish: Esc, DONE, or hold START (or L1+R1).",
                  P->text, 1);
    for (p = 0; p < 2; p++) {
        int on[BTN_COUNT];
        char dev[96];
        SDL_Gamepad *gp = ids && p < count ? SDL_GetGamepadFromID(ids[p]) : NULL;
        for (b = 0; b < BTN_COUNT; b++)
            on[b] = keys && keys[a->cfg.keys[p][b]];
        if (gp) {
            Sint16 lx = SDL_GetGamepadAxis(gp, SDL_GAMEPAD_AXIS_LEFTX), ly = SDL_GetGamepadAxis(gp, SDL_GAMEPAD_AXIS_LEFTY);
            if (a->cfg.pad_layout == 1) {
                on[BTN_A] |= SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_SOUTH);
                on[BTN_B] |= SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_WEST);
            } else {
                on[BTN_A] |= SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_EAST);
                on[BTN_B] |= SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_SOUTH);
            }
            on[BTN_SELECT] |= SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_BACK);
            on[BTN_START] |= SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_START);
            on[BTN_UP] |= SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_DPAD_UP) || ly < -16000;
            on[BTN_DOWN] |= SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_DPAD_DOWN) || ly > 16000;
            on[BTN_LEFT] |= SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_DPAD_LEFT) || lx < -16000;
            on[BTN_RIGHT] |= SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_DPAD_RIGHT) || lx > 16000;
            held_exit |= SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_START) ||
                         (SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER) &&
                          SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER));
            snprintf(dev, sizeof dev, "keyboard + %.36s", SDL_GetGamepadName(gp) ? SDL_GetGamepadName(gp) : "gamepad");
        } else
            snprintf(dev, sizeof dev, "keyboard (no gamepad %d)", p + 1);
        if (a->demo && p == 0) /* screenshots: show a press */
            on[BTN_A] = on[BTN_RIGHT] = 1;
        pad_drawing(PX + (float)p * 466, y, on, p ? "PLAYER 2" : "PLAYER 1", dev);
    }
    /* Allow any connected gamepad (not just slots 0-1) to exit Controller Check cleanly. */
    for (p = 0; ids && p < count; p++) {
        SDL_Gamepad *gp = SDL_GetGamepadFromID(ids[p]);
        if (gp)
            held_exit |= SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_START) ||
                         SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_GUIDE) ||
                         (SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER) &&
                          SDL_GetGamepadButton(gp, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER));
    }
    SDL_free(ids);
    {
        It it = item(PX, y + 236, 180, 40);
        theme_button(PX, y + 236, 180, 40, "DONE", C_YELLOW, C_INK, it.focused || it.hot, 0);
        if (held_exit) {
            if (a->pad_hold == 0)
                a->pad_hold = a->now;
        } else
            a->pad_hold = 0;
        /* Visual Hold-START / L1+R1 exit fill bar */
        if (a->pad_hold > 0) {
            float frac = (float)((a->now - a->pad_hold) / 1.2);
            if (frac > 1.0f) frac = 1.0f;
            theme_box(PX + 196, y + 244, 240, 24, C_INK, 2, 0);
            kit_rect(PX + 199, y + 247, 234.0f * frac, 18, C_YELLOW, 1);
            kit_text(FONT_LABEL, 16, PX + 316, y + 246, "HOLD TO EXIT...", frac > 0.55f ? C_INK : C_PAPER, 1, ALIGN_CENTER);
        }
        if (it.clicked || (U.in->back && !U.in->pad) || (a->pad_hold > 0 && a->now - a->pad_hold > 1.2)) {
            a->pad_hold = 0;
            U.in->back = 0;
            go(a->pad_return ? a->pad_return : SCR_CONTROLS);
        }
    }
}

/* ---------------------------------------------------------------- IN-GAME (screenshots only) */
static void draw_ingame(void)
{
    static Menu m;
    SDL_Renderer *r = kit_renderer();
    float sx = 1, sy = 1, gx = (KIT_W - 768) / 2.0f, stripe;
    const char *toast[1] = {"SAVED TO SLOT 3"};
    int n;
    kit_rect(0, 0, KIT_W, KIT_H, 0x050508, 1);
    kit_rect(gx, 0, 768, 720, 0x1b1f3c, 1); /* placeholder for the game picture (never the real one here) */
    for (stripe = -720; stripe < 768; stripe += 48) {
        float p[8];
        p[0] = gx + stripe, p[1] = 0, p[2] = gx + stripe + 24, p[3] = 0;
        p[4] = gx + stripe + 24 + 720, p[5] = 720, p[6] = gx + stripe + 720, p[7] = 720;
        kit_quad(p, 0x161a34, 1);
    }
    kit_rect(0, 0, gx, KIT_H, 0x050508, 1);
    kit_rect(gx + 768, 0, gx, KIT_H, 0x050508, 1);
    kit_text(FONT_LABEL, 18, gx + 384, 600, "the game picture is here (256 x 240, shown at 3x)", 0x8890b0, 1, ALIGN_CENTER);
    menu_open(&m, 0);
    menu_begin(&m, "SETTINGS");
    menu_add(&m, ITEM_ACTION, 1, "Resume", "", "Esc closes this menu");
    menu_add(&m, ITEM_PAGE, 2, "Save states", "", "");
    menu_add(&m, ITEM_PAGE, 3, "Display", "", "window size, fullscreen, aspect");
    menu_add(&m, ITEM_PAGE, 4, "Graphics", "", "");
    menu_add(&m, ITEM_PAGE, 5, "Audio", "", "");
    menu_add(&m, ITEM_PAGE, 6, "Controls", "", "");
    menu_add(&m, ITEM_PAGE, 7, "Gameplay", "", "");
    menu_add(&m, ITEM_PAGE, 8, "Mods", "", "");
    menu_add(&m, ITEM_PAGE, 9, "Cheats", "", "the game's own codes, entered for you");
    menu_add(&m, ITEM_PAGE, 10, "Online 2-player", "", "play with a friend over the internet");
    menu_add(&m, ITEM_ACTION, 11, "Reset", "", "F1 in game");
    menu_add(&m, ITEM_ACTION, 12, "Power cycle", "", "Ctrl+F1 in game");
    menu_add(&m, ITEM_ACTION, 13, "Quit", "", "settings are saved");
    m.cursor[0] = 2;
    n = menu_render(&m);
    SDL_GetRenderScale(r, &sx, &sy);
    SDL_SetRenderScale(r, sx * 3, sy * 3);
    video_draw_overlay(r, gx / 3, 0, m.lines, n, 1);
    video_draw_overlay(r, gx / 3 + 150, 214, toast, 1, 0);
    SDL_SetRenderScale(r, sx, sy);
}

/* ---------------------------------------------------------------- ROM picking */
static void SDLCALL dialog_cb(void *ud, const char *const *files, int filter)
{
    (void)ud;
    (void)filter;
    if (files && files[0]) {
        snprintf(pending_rom, sizeof pending_rom, "%s", files[0]);
        SDL_SetAtomicInt(&pending_flag, 1);
    }
}

static void open_rom_dialog(void)
{
    static const SDL_DialogFileFilter f[] = {{"NES ROM (.nes or .zip)", "nes;zip"}, {"All files", "*"}};
    if (U.a->demo)
        return;
    SDL_ShowOpenFileDialog(dialog_cb, NULL, U.win, f, 2, NULL, false);
}

void screens_drop_file(App *a, const char *path)
{
    if (a->demo)
        return;
    a->screen = SCR_FIRST_RUN;
    app_set_rom(a, path);
}

void screens_poll(App *a)
{
    if (SDL_GetAtomicInt(&pending_flag)) {
        SDL_SetAtomicInt(&pending_flag, 0);
        screens_drop_file(a, pending_rom);
    }
}

/* ---------------------------------------------------------------- frame */
void screens_draw(App *a, UiIn *in)
{
    int *f;
    int entered_sidebar = 0, nav_moved = 0;
    if (!U.prev_foc_init) {
        int pi;
        for (pi = 0; pi < SCR_COUNT; pi++)
            U.prev_foc[pi] = -1;
        U.prev_foc_init = 1;
    }
    theme_set_mode(a->theme_mode);
    theme_set_reduced_motion(a->reduced_motion);
    U.a = a;
    U.in = in;
    U.scr = a->screen;
    U.n = 0;
    U.nav_x_used = 0;
    U.in_scroll = 0;
    U.has_foc_bounds = 0;
    f = &a->focus[U.scr];
    /* keyboard / pad focus moves (not while typing, capturing a key, or navigating the sidebar) */
    if (!a->capture && !a->edit && !a->sidebar_focus && U.n_prev[U.scr] > 0) {
        int n = U.n_prev[U.scr], step = in->nav_y;
        if ((U.scr == SCR_HOME || U.scr == SCR_FIRST_RUN) && in->nav_x)
            step = in->nav_x;
        if (step) {
            nav_moved = 1;
            if (U.scr == SCR_FIRST_RUN) {
                /* Clamp on first-run (2-item vertical stack: Down/Right -> Look For It, Up/Left -> Drop Box) */
                int nf = *f + (step > 0 ? 1 : -1);
                if (nf < 0)
                    nf = 0;
                if (nf >= n)
                    nf = n - 1;
                *f = nf;
            } else {
                *f = ((*f + step) % n + n) % n;
            }
            if (U.scr == SCR_HOME || U.scr == SCR_FIRST_RUN)
                in->nav_x = 0; /* home/first-run: left/right also move focus */
        }
        if (*f >= n)
            *f = n - 1;
    }
    if (a->capture)
        in->nav_x = in->nav_y = 0;
    if (a->screen == SCR_PADCHECK) { /* buttons are being tested: no play, no page keys, no pad "back" */
        in->play = 0;
        in->page = 0;
        in->accept = 0;
        if (in->pad)
            in->back = 0;
    }
    if (in->play && app_ready(a) && !a->edit && !a->capture && !a->sidebar_focus)
        app_launch_game(a, "Play", NULL);
    switch (a->screen) {
    case SCR_HOME:
        a->sidebar_focus = 0;
        if (in->back)
            in->back = 0; /* nothing above home */
        draw_home();
        break;
    case SCR_FIRST_RUN:
        a->sidebar_focus = 0;
        draw_first_run();
        break;
    case SCR_INGAME: draw_ingame(); break;
    default:
        if (!a->sidebar_focus && !a->capture && !a->edit && U.scr != SCR_PADCHECK && in->west) {
            a->sidebar_focus = 1;
            a->sidebar_idx = -1; /* settings_shell syncs to current page */
            entered_sidebar = 1;
            in->west = 0;
        }
        settings_shell();
        if ((int)a->screen != U.scr) /* page changed in the shell */
            break;
        /* Clipped scrollable viewport inside main panel (permanently eliminates Graphics clipping!) */
        U.in_scroll = 1;
        U.vp_y0 = 114.0f;
        U.vp_y1 = 656.0f;
        kit_clip_push(304, 114, 938, 542);
        switch (a->screen) {
        case SCR_DISPLAY: draw_display(); break;
        case SCR_GRAPHICS: draw_graphics(); break;
        case SCR_AUDIO: draw_audio(); break;
        case SCR_CONTROLS: draw_controls(); break;
        case SCR_GAMEPLAY: draw_gameplay(); break;
        case SCR_MODS: draw_mods(); break;
        case SCR_ONLINE: draw_online(); break;
        case SCR_BUILDS: draw_builds(); break;
        case SCR_LOGS: draw_logs(); break;
        case SCR_FACTS: draw_facts(); break;
        case SCR_ABOUT: draw_about(); break;
        case SCR_SIMPLE: draw_simple(); break;
        case SCR_PADCHECK: draw_padcheck(); break;
        default: break;
        }
        kit_clip_pop();
        U.in_scroll = 0;
        /* Update & clamp panel scroll (wheel + automatic keyboard/pad focus tracking) and draw sleek scrollbar */
        {
            float view_h = U.vp_y1 - U.vp_y0;
            float content_end = RY + a->scroll_y[U.scr] + 16.0f;
            float max_scroll = content_end > U.vp_y1 ? content_end - U.vp_y1 : 0.0f;
            float sy = a->scroll_y[U.scr];
            if (in->wheel && !a->edit && !a->capture && !a->sidebar_focus)
                sy -= (float)in->wheel * 54.0f;
            /* Auto-scroll to keep the focused control visible ONLY when keyboard/pad/programmatic
             * focus actually moved (never fight mouse-wheel scrolling on idle frames). When reaching
             * the last focusable item, reveal trailing info/diagrams down to max_scroll. */
            if ((nav_moved || a->focus[U.scr] != U.prev_foc[U.scr]) && !in->mouse_moved && !in->wheel &&
                U.has_foc_bounds && !a->sidebar_focus) {
                if (U.foc_y0 < U.vp_y0 + 10.0f)
                    sy -= (U.vp_y0 + 10.0f - U.foc_y0);
                else if (U.foc_y1 > U.vp_y1 - 10.0f)
                    sy += (U.foc_y1 - (U.vp_y1 - 10.0f));
                if (U.n > 0 && a->focus[U.scr] == U.n - 1 && sy < max_scroll)
                    sy = max_scroll;
            }
            if (sy < 0.0f) sy = 0.0f;
            if (sy > max_scroll) sy = max_scroll;
            a->scroll_y[U.scr] = sy;
            if (max_scroll > 2.0f) {
                float track_h = view_h - 16.0f;
                float thumb_h = track_h * (view_h / (view_h + max_scroll));
                float thumb_y;
                if (thumb_h < 34.0f) thumb_h = 34.0f;
                thumb_y = U.vp_y0 + 8.0f + (track_h - thumb_h) * (sy / max_scroll);
                kit_rrect(1232, U.vp_y0 + 8.0f, 6, track_h, 3, theme_pal()->text, 0.14f);
                kit_rrect(1232, thumb_y, 6, thumb_h, 3, theme_pal()->accent, 0.85f);
            }
        }
        /* Unmistakable sidebar focus scrim over content panel when rail has focus */
        if (a->sidebar_focus && !a->edit && !a->capture)
            kit_rect(303, 69, 940, 588, C_INK, 0.22f);
        /* Pressing Left on any non-stepper content item smoothly hands focus to the left sidebar */
        if (!entered_sidebar && !a->sidebar_focus && !a->capture && !a->edit && U.scr != SCR_PADCHECK &&
            in->nav_x < 0 && !U.nav_x_used) {
            a->sidebar_focus = 1;
            a->sidebar_idx = U.sidebar_cur;
        }
        hints(U.a->sidebar_focus ? "open" : U.scr == SCR_CONTROLS ? "rebind" : U.scr == SCR_FACTS ? "browse" : "change");
        game_running_banner();
        break;
    }
    toast();
    U.prev_foc[U.scr] = a->focus[U.scr];
    U.n_prev[U.scr] = U.n;
}
