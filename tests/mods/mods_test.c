/* Per-mod checks (M7). Exit code 0 = all passed.
 *
 *   mods_test ROM 2P.fm2 1P.fm2 [--frames N]
 *
 * lives:   off -> both players start with 3 lives; lives=7 -> both start with 7 (after-hook on bank 6 $9888), and
 *          the hook fired once per player.
 * nolimit: two consoles run each movie in lockstep, one built with the mod: RAM identical on every frame (the
 *          mod is display only); on the old model our 64-sprite evaluation never disagrees with the PPU's 8; the
 *          pictures differ only on lines that have more than 8 sprites, and only by added sprite pixels.
 * lagfix:  two consoles in lockstep over the 2P movie, one with the lag-frame sprite fix: RAM identical on every frame;
 *          pictures differ only on frames whose sprite table was torn (the NMI interrupted the bank 6 build), and the
 *          known flashing frame 3773 is one of them. */
#include "mods/mods.h"
#include "nes/nes.h"
#include "platform/screen.h"
#include "platform/lagspr.h"
#include "platform/wide.h"
#include "rom/rom.h"
#include "runtime/fm2.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static Rom rom;
static int failed;

static void check(int ok, const char *what)
{
    printf("%s: %s\n", ok ? "ok  " : "FAIL", what);
    failed |= !ok;
}

static void run_to(Nes *n, const Fm2 *m, long *frame, long until)
{
    for (; *frame < until && *frame < m->count; (*frame)++) {
        nes_set_pads(n, m->frames[*frame].pad[0], m->frames[*frame].pad[1]);
        nes_run_frame(n);
    }
}

static void test_lives(const Fm2 *m2p)
{
    static Nes n;
    char text[200];
    long f = 0;
    uint64_t calls0;
    int i = mods_find("lives");

    mods_enable(i, 0);
    nes_init(&n, &rom);
    nes_power(&n, PPU_MODEL_OLD);
    mods_attach(&n);
    check(n.cpu.pc_hook_map == NULL, "lives off: no hook installed");
    run_to(&n, m2p, &f, 800);
    snprintf(text, sizeof text, "lives off: P1/P2 start with %d/%d (game default 3)", n.ram[0x11], n.ram[0x12]);
    check(n.ram[0x11] == 3 && n.ram[0x12] == 3, text);

    mods_apply_arg("lives=7");
    calls0 = mods_hook_calls();
    nes_init(&n, &rom);
    nes_power(&n, PPU_MODEL_OLD);
    mods_attach(&n);
    f = 0;
    run_to(&n, m2p, &f, 800);
    snprintf(text, sizeof text, "lives=7: P1/P2 start with %d/%d, after-hook ran %llu times", n.ram[0x11], n.ram[0x12],
             (unsigned long long)(mods_hook_calls() - calls0));
    check(n.ram[0x11] == 7 && n.ram[0x12] == 7 && mods_hook_calls() - calls0 == 2, text);
    mods_enable(i, 0);
}

/* BEFORE and REPLACE hooks, with test-only mods on the same routine (bank 6 $9888, player start lives) */
static int before_calls;
static void count_call(Nes *n, Cpu *c, int v)
{
    (void)n;
    (void)c;
    (void)v;
    before_calls++;
}
static void give_lives(Nes *n, Cpu *c, int v) /* our own replacement: player Y gets v lives */
{
    n->ram[0x11 + (c->y & 1)] = (uint8_t)v;
}
static const ModHook before_hooks[] = {{6, 0x9888, MOD_BEFORE, count_call, 0}};
static const ModHook replace_hooks[] = {{6, 0x9888, MOD_REPLACE, give_lives, 24}};
static const ModDef test_before = {"t_before", "test", "test", MOD_LOGIC, 0, 0, 0, before_hooks, 1};
static const ModDef test_replace = {"t_replace", "test", "test", MOD_LOGIC, 6, 1, 9, replace_hooks, 1};

static void test_before_replace(const Fm2 *m2p)
{
    static Nes n, ref;
    char text[200];
    long f = 0;
    int ib = mods_add(&test_before), ir = mods_add(&test_replace), il = mods_find("lives");

    /* reference: the lives mod (after-hook) with 6 lives */
    mods_enable(il, 1);
    mods_set_value(il, 6);
    nes_init(&ref, &rom);
    nes_power(&ref, PPU_MODEL_OLD);
    mods_attach(&ref);
    run_to(&ref, m2p, &f, 3000);
    mods_enable(il, 0);

    mods_enable(ib, 1);
    mods_enable(ir, 1);
    nes_init(&n, &rom);
    nes_power(&n, PPU_MODEL_OLD);
    mods_attach(&n);
    f = 0;
    run_to(&n, m2p, &f, 3000);
    snprintf(text, sizeof text, "before-hook ran %d times (2 players start)", before_calls);
    check(before_calls == 2, text);
    snprintf(text, sizeof text,
             "replace-hook (6 lives, original skipped): at frame 3000 lives %d/%d, level $%02X section $%02X; "
             "after-hook run with 6 lives: %d/%d, $%02X $%02X",
             n.ram[0x11], n.ram[0x12], n.ram[0x0D], n.ram[0x15], ref.ram[0x11], ref.ram[0x12], ref.ram[0x0D],
             ref.ram[0x15]);
    check(n.ram[0x11] == ref.ram[0x11] && n.ram[0x12] == ref.ram[0x12] && n.ram[0x0D] == ref.ram[0x0D] &&
              n.ram[0x15] == ref.ram[0x15],
          text);
    mods_enable(ib, 0);
    mods_enable(ir, 0);
}

/* widescreen (M9, display only): over a movie, two consoles in lockstep (one rendered wide, with sprites): RAM
 * identical; the wide picture's middle (columns 8-255) is the game's own picture on every frame; and some frames of
 * the widening stages get margins drawn from the map. */
/* cheats: the game's own codes entered by the cheat mods (2P movie). join = player 2 does not start at frame 680
 * (pad 2 released there) and presses Start at frame 1200 instead, i.e. joins later. */
static void run_cheat(const Fm2 *m, const char *mod, long until, int join, Nes *n)
{
    long f;
    int i;
    for (i = 0; i < mods_count(); i++)
        if (!strncmp(mods_def(i)->id, "cheat_", 6))
            mods_enable(i, 0);
    if (mod)
        mods_enable(mods_find(mod), 1);
    nes_init(n, &rom);
    nes_power(n, PPU_MODEL_OLD);
    mods_attach(n);
    for (f = 0; f < until && f < m->count; f++) {
        uint8_t p1 = m->frames[f].pad[0], p2 = m->frames[f].pad[1];
        if (join && (f == 679 || f == 680))
            p2 = 0;
        if (join && (f == 1200 || f == 1201))
            p2 = PAD_START;
        nes_set_pads(n, p1, p2);
        nes_run_frame(n);
    }
}

static void test_cheats(const Fm2 *m2p)
{
    static Nes n;
    char text[200];

    run_cheat(m2p, NULL, 800, 0, &n);
    snprintf(text, sizeof text, "cheats off: $17 = %d, lives %d/%d", n.ram[0x17], n.ram[0x11], n.ram[0x12]);
    check(n.ram[0x17] == 0 && n.ram[0x11] == 3 && n.ram[0x12] == 3, text);

    run_cheat(m2p, "cheat_lives5", 700, 0, &n);
    snprintf(text, sizeof text, "cheat_lives5 (held code on the Start frame): lives %d/%d", n.ram[0x11], n.ram[0x12]);
    check(n.ram[0x11] == 5 && n.ram[0x12] == 5, text);

    run_cheat(m2p, "cheat_code1", 800, 0, &n);
    snprintf(text, sizeof text, "cheat_code1 (B,A,Down,B,Up,Down fed to the game's checker): $17 = %d", n.ram[0x17]);
    check(n.ram[0x17] == 5, text);

    run_cheat(m2p, "cheat_code2", 800, 0, &n);
    snprintf(text, sizeof text, "cheat_code2 (Down,Up,Up,Down,A,B,B,A): $17 = %d", n.ram[0x17]);
    check(n.ram[0x17] == 10, text);

    run_cheat(m2p, "cheat_code2", 1300, 1, &n);
    snprintf(text, sizeof text, "cheat_code2, player 2 joins at frame 1200: P1 %d lives, P2 %d lives (game rule: joiners get $17)",
             n.ram[0x11], n.ram[0x12]);
    check(n.ram[0x11] == 3 && n.ram[0x12] == 10, text);

    run_cheat(m2p, NULL, 1300, 1, &n);
    snprintf(text, sizeof text, "no cheat, player 2 joins at frame 1200: P2 %d lives", n.ram[0x12]);
    check(n.ram[0x12] == 3, text);
    run_cheat(m2p, NULL, 0, 0, &n); /* all cheat mods off again */
}

static void test_widescreen(const Fm2 *m, PpuModel model, long frames, const char *label)
{
    static Nes a, b;
    static Screen sa, sb;
    static uint8_t widx[PPU_H][WIDE_W];
    static WideState ws;
    char text[300];
    long f, ram_diff = -1, center_bad = -1, widened = 0, margin_entities = 0;

    nes_init(&a, &rom);
    nes_power(&a, model);
    screen_attach(&sa, &a.ppu);
    nes_init(&b, &rom);
    nes_power(&b, model);
    screen_attach(&sb, &b.ppu);
    ws.sprites = 1;
    for (f = 0; f < frames && f < m->count; f++) {
        int y;
        nes_set_pads(&a, m->frames[f].pad[0], m->frames[f].pad[1]);
        nes_set_pads(&b, m->frames[f].pad[0], m->frames[f].pad[1]);
        nes_run_frame(&a);
        nes_run_frame(&b);
        wide_render(&ws, &b, &sb, widx);
        if (ram_diff < 0 && memcmp(a.ram, b.ram, sizeof a.ram))
            ram_diff = f + 1;
        for (y = 0; y < PPU_H && center_bad < 0; y++)
            if (memcmp(widx[y] + ws.win_x + 8, sa.idx[y] + 8, PPU_W - 8))
                center_bad = f + 1;
        widened += ws.lines_widened > 150;
        margin_entities += ws.margin_entities;
    }
    snprintf(text, sizeof text, "widescreen %s: RAM identical with and without the wide picture over %ld frames", label,
             f);
    check(ram_diff < 0, text);
    snprintf(text, sizeof text, "widescreen %s: the wide picture's middle is the game's picture on every frame", label);
    check(center_bad < 0, text);
    snprintf(text, sizeof text, "widescreen %s: %ld of %ld frames widened, %ld entity draws in the margins", label,
             widened, f, margin_entities);
    check(widened > 0, text);

    /* Codex P2.5: exercise live clamp_edges = 1 path and verify sprite pixels in x=240..255 are never overwritten */
    {
        static WideState ws_c;
        long clamped_widened = 0, spr_clobber = 0;
        nes_init(&b, &rom);
        nes_power(&b, model);
        screen_attach(&sb, &b.ppu);
        ws_c.sprites = 1;
        ws_c.clamp_edges = 1;
        ws_c.hud = 1;
        for (f = 0; f < frames && f < m->count && f < 2000; f++) {
            int y, x;
            nes_set_pads(&b, m->frames[f].pad[0], m->frames[f].pad[1]);
            nes_run_frame(&b);
            wide_render(&ws_c, &b, &sb, widx);
            clamped_widened += ws_c.lines_widened > 150;
            for (y = ws_c.hud_lines; y < PPU_H; y++)
                for (x = PPU_W - 16; x < PPU_W; x++)
                    if (sb.spr_mask[y][x] && widx[y][ws_c.win_x + x] != (sb.idx[y][x] & 0x3Fu))
                        spr_clobber++;
        }
        snprintf(text, sizeof text, "widescreen %s (clamp_edges=1): %ld widened frames, %ld sprite pixels clobbered in right seam",
                 label, clamped_widened, spr_clobber);
        check(clamped_widened > 0 && spr_clobber == 0, text);
    }
}

static void test_nolimit(const Fm2 *m, PpuModel model, long frames, const char *label)
{
    static Nes a, b;
    static Screen sa, sb;
    char text[300];
    long f, ram_diff = -1, bad_pixels = 0, diff_frames = 0, diff_pixels = 0;

    nes_init(&a, &rom);
    nes_power(&a, model);
    screen_attach(&sa, &a.ppu);
    nes_init(&b, &rom);
    nes_power(&b, model);
    screen_attach(&sb, &b.ppu);
    for (f = 0; f < frames && f < m->count; f++) {
        int y, x, frame_diff = 0;
        nes_set_pads(&a, m->frames[f].pad[0], m->frames[f].pad[1]);
        nes_set_pads(&b, m->frames[f].pad[0], m->frames[f].pad[1]);
        screen_set_no_sprite_limit(0);
        nes_run_frame(&a);
        screen_set_no_sprite_limit(1);
        nes_run_frame(&b);
        screen_set_no_sprite_limit(0);
        if (ram_diff < 0 && memcmp(a.ram, b.ram, sizeof a.ram))
            ram_diff = f + 1;
        for (y = 0; y < PPU_H; y++) {
            for (x = 0; x < PPU_W; x++) {
                if (sa.idx[y][x] == sb.idx[y][x])
                    continue;
                diff_pixels++;
                frame_diff = 1;
                if (!sb.line_extra[y])
                    bad_pixels++; /* a difference on a line without extra sprites */
            }
        }
        diff_frames += frame_diff;
    }
    snprintf(text, sizeof text, "nolimit %s: RAM identical with and without the mod over %ld frames", label, f);
    check(ram_diff < 0, text);
    if (model == PPU_MODEL_OLD) {
        /* lines where the sprite data changed mid-line fall back to the PPU's 8 (as without the mod); they
         * must stay rare */
        snprintf(text, sizeof text,
                 "nolimit %s: our sprite evaluation agreed with the PPU's first 8 on all but %u lines (those show the "
                 "PPU's 8)", label, (unsigned)sb.sprite_mismatch_lines);
        check(sb.sprite_mismatch_lines * 10000u <= (uint32_t)(f * PPU_H), text);
    }
    snprintf(text, sizeof text,
             "nolimit %s: %u lines had more than 8 sprites; %ld frames (%.1f%%) show extra sprite pixels (%ld pixels)",
             label, (unsigned)sb.extra_sprite_lines, diff_frames, 100.0 * diff_frames / (f ? f : 1), diff_pixels);
    check(sb.extra_sprite_lines > 0 && diff_frames > 0 && sa.extra_sprite_lines == 0, text);
    snprintf(text, sizeof text, "nolimit %s: pictures differ only on lines with more than 8 sprites (%ld other pixels)",
             label, bad_pixels);
    check(bad_pixels == 0, text);
}

static void test_lagfix(const Fm2 *m, long frames)
{
    static Nes a, b;
    static Screen sa, sb;
    char text[300];
    long f, ram_diff = -1, diff_frames = 0, bad_frames = 0, torn_frames = 0;
    int saw_3773 = 0;

    nes_init(&a, &rom);
    nes_power(&a, PPU_MODEL_OLD);
    screen_attach(&sa, &a.ppu);
    nes_init(&b, &rom);
    nes_power(&b, PPU_MODEL_OLD);
    screen_attach(&sb, &b.ppu);
    lagspr_attach(&b, &sb);
    for (f = 0; f < frames && f < m->count; f++) {
        int differs;
        nes_set_pads(&a, m->frames[f].pad[0], m->frames[f].pad[1]);
        nes_set_pads(&b, m->frames[f].pad[0], m->frames[f].pad[1]);
        screen_set_lag_sprite_fix(0);
        nes_run_frame(&a);
        screen_set_lag_sprite_fix(1);
        nes_run_frame(&b);
        screen_set_lag_sprite_fix(0);
        if (ram_diff < 0 && memcmp(a.ram, b.ram, sizeof a.ram))
            ram_diff = f + 1;
        differs = memcmp(sa.idx, sb.idx, sizeof sa.idx) != 0;
        diff_frames += differs;
        torn_frames += sb.lag_use;
        if (differs && !sb.lag_use)
            bad_frames++;
        if (f + 1 == 3773 && sb.lag_use && differs)
            saw_3773 = 1;
    }
    b.cpu.vector_hook = NULL;
    snprintf(text, sizeof text, "lagfix 2P: RAM identical with and without the fix over %ld frames", f);
    check(ram_diff < 0, text);
    snprintf(text, sizeof text, "lagfix 2P: %ld torn sprite tables, %ld frames drawn differently; none on other frames "
             "(%ld)", torn_frames, diff_frames, bad_frames);
    check(torn_frames > 0 && diff_frames > 0 && bad_frames == 0, text);
    if (f >= 3773)
        check(saw_3773, "lagfix 2P: frame 3773 (a known flashing frame) is torn and drawn from the last complete table");
}

static void test_wideplay(const Fm2 *m1p)
{
    static Nes a, b;
    static Screen sb;
    static uint8_t widx[PPU_H][WIDE_W];
    static WideState ws;
    char text[300];
    int iw = mods_find("widescreen"), iwp = mods_find("wideplay");
    long f;
    int max_dx_43 = 0, max_dx_wp = 0, min_wx_after_left = 9999;
    int snapped_back_43 = 0, cam_a0 = 0, cam_b0 = 0;

    check(iw >= 0 && iwp >= 0, "wideplay: mod registered alongside widescreen");
    if (iw < 0 || iwp < 0)
        return;

    for (int i = 0; i < mods_count(); ++i)
        mods_enable(i, 0);
    mods_set_ui(NULL, iw, 1);
    check(mods_enabled(iw) && mods_enabled(mods_find("widehud")) && mods_enabled(mods_find("widesprites")) &&
              !mods_enabled(iwp),
          "F10 and launcher toggles enable visual companions only");
    mods_apply_setting("mod_wideplay", "on");
    check(!mods_enabled(iwp), "legacy wideplay requires a fresh opt-in");
    mods_apply_setting("mod_wideplay", "explicit");
    mods_finish_options();
    check(mods_enabled(iwp), "explicit consent loads with widescreen");
    mods_set_ui(NULL, iw, 0);
    mods_set_ui(NULL, iw, 1);
    check(!mods_enabled(iwp), "turning widescreen back on cannot revive gameplay hooks");
    mods_set_ui(NULL, iw, 0);
    mods_apply_arg("wideplay");
    mods_finish_options();
    check(!mods_enabled(iwp), "standalone wideplay cannot run behind 4:3");
    nes_init(&b, &rom);
    nes_power(&b, PPU_MODEL_OLD);
    mods_set_ui(NULL, iwp, 1);
    mods_attach(&b);
    check(mods_enabled(iw) && b.cpu.pc_hook != NULL, "explicit UI opt-in enables the arena");
    if (b.cpu.pc_hook) {
        uint64_t calls = mods_hook_calls();
        b.cpu.pc = 0x9C89;
        b.prg_bank = 0;
        check(!b.cpu.pc_hook(&b, &b.cpu) && calls == mods_hook_calls() && b.cpu.pc == 0x9C89,
              "ineligible viewport executes the ROM instead of a billed replacement");
    }
    mods_set_ui(NULL, iw, 0);
    mods_attach(&b);
    check(!b.cpu.pc_hook && !b.cpu.pc_hook_map, "display off detaches the logic hook map");

    /* Run both machines cleanly into active Stage 1 gameplay */
    nes_init(&a, &rom);
    nes_power(&a, PPU_MODEL_OLD);
    nes_init(&b, &rom);
    nes_power(&b, PPU_MODEL_OLD);
    screen_attach(&sb, &b.ppu);
    ws.sprites = 1;
    ws.clamp_edges = 1;
    for (f = 0; f < 2500 && f < m1p->count; f++) {
        nes_set_pads(&a, m1p->frames[f].pad[0], 0);
        nes_set_pads(&b, m1p->frames[f].pad[0], 0);
        nes_run_frame(&a);
        nes_run_frame(&b);
        if (a.ram[0x10] == 1 && a.ram[0x14] == 0x80 && a.ram[0x0D] != 0xFE && a.ram[0x03C2] != 0 && f > 2400)
            break;
    }

    /* Hold RIGHT during a scroll-locked wave (scroll_gate = $1E):
     *   a = authentic 4:3 walls (wideplay OFF)
     *   b = True 424px Playable Widescreen (widescreen + wideplay ON) */
    mods_enable(iw, 1);
    mods_enable(iwp, 1);
    mods_attach(&b);
    cam_a0 = a.ram[0x8D] | (a.ram[0x8E] << 8);
    cam_b0 = b.ram[0x8D] | (b.ram[0x8E] << 8);

    for (f = 0; f < 220; f++) {
        int wx_a, wx_b, cam_a, cam_b;
        a.ram[0xA9] = 0x1E;
        b.ram[0xA9] = 0x1E;
        nes_set_pads(&a, 0x80, 0); /* PAD_RIGHT */
        nes_set_pads(&b, 0x80, 0);
        nes_run_frame(&a);
        nes_run_frame(&b);
        wide_render(&ws, &b, &sb, widx);
        cam_a = a.ram[0x8D] | (a.ram[0x8E] << 8);
        cam_b = b.ram[0x8D] | (b.ram[0x8E] << 8);
        wx_a = a.ram[0x03FE] | (a.ram[0x03EF] << 8);
        wx_b = b.ram[0x03FE] | (b.ram[0x03EF] << 8);
        if (wx_a - cam_a > max_dx_43)
            max_dx_43 = wx_a - cam_a;
        if (wx_b - cam_b > max_dx_wp)
            max_dx_wp = wx_b - cam_b;
    }
    snprintf(text, sizeof text, "wideplay: 4:3 stopped at dx=%d (<=240); 424px walked smoothly to dx=%d (>=290, cam %d->%d)",
             max_dx_43, max_dx_wp, cam_a0, cam_b0);
    check(max_dx_43 <= 240 && max_dx_wp >= 290, text);

    /* Walk LEFT back across the screen into the left 84px margin and verify no wraparound or stall */
    for (f = 0; f < 260; f++) {
        int wx_b, cam_b;
        b.ram[0xA9] = 0x1E;
        nes_set_pads(&b, 0x40, 0); /* PAD_LEFT */
        nes_run_frame(&b);
        wide_render(&ws, &b, &sb, widx);
        cam_b = b.ram[0x8D] | (b.ram[0x8E] << 8);
        wx_b = (int)(int16_t)(b.ram[0x03FE] | (b.ram[0x03EF] << 8));
        if (wx_b - cam_b < min_wx_after_left)
            min_wx_after_left = wx_b - cam_b;
    }
    snprintf(text, sizeof text, "wideplay: walking into left margin reached sx=%d (<=-50)", min_wx_after_left);
    check(min_wx_after_left <= -50, text);

    /* Verify floating score popup ($30) and dying enemy ($A3F8) survive in the right 16:9 margin */
    {
        int cam_b = b.ram[0x8D] | (b.ram[0x8E] << 8);
        int margin_wx = cam_b + 280;
        b.ram[0x03C2 + 5] = 0x30u; /* floating score popup */
        b.ram[0x03D1 + 5] = 0x04u; /* "1000" */
        b.ram[0x03FE + 5] = (uint8_t)(margin_wx & 0xFF);
        b.ram[0x03EF + 5] = (uint8_t)((margin_wx >> 8) & 0xFF);
        b.ram[0x04A3 + 5] = 0x80u; /* marked off-screen by 4:3NES bounds */
        b.ram[0x04DF + 5] = 0x10u; /* 16 frames remaining */
        b.ram[0x041C + 5] = 0x90u;
        b.ram[0x040D + 5] = 0x00u;
        for (f = 0; f < 4; f++) {
            b.ram[0xA9] = 0x1E;
            nes_set_pads(&b, 0, 0);
            nes_run_frame(&b);
        }
        check(b.ram[0x03C2 + 5] == 0x30u, "wideplay: floating score popup stays alive inside right 16:9 margin");
        b.ram[0x03C2 + 5] = 0x00u;
    }

    /* Verify offline Wideplay + softlockfix Walker $BF02 walks inward at left-clamped cam_x 0..84 (dx 356..440)
     * and right-clamped cam_x = map_px - 256 (dx = -240 -> -120). */
    {
        int islf = mods_find("softlockfix");
        const int cams[5] = {0, 1, 56, 57, 84};
        int all_ok = (islf >= 0), left_ok = (islf >= 0);
        static Nes w;
        for (int ci = 0; ci < 5 && islf >= 0; ci++) {
            int cam = cams[ci], s = 5, pulls = 1, dx0, wx1, end_dx = 9999;
            nes_init(&w, &rom);
            nes_power(&w, PPU_MODEL_OLD);
            cpu_step(&w.cpu);
            memcpy(w.ram, b.ram, sizeof w.ram);
            mods_enable(iw, 1);
            mods_enable(iwp, 1);
            mods_enable(islf, 1);
            mods_attach(&w);
            w.ram[0x008D] = (uint8_t)cam;
            w.ram[0x008E] = (uint8_t)(cam >> 8);
            w.ram[0x00A9] = 0x1Eu;
            w.ram[0x03C2 + s] = 0x0Fu;
            w.ram[0x0575 + s] = w.ram[0x0539 + s] = w.ram[0x0548 + s] = 0;
            w.ram[0x04A3 + s] = 0x80u;
            w.ram[0x03EF + s] = (uint8_t)((cam + 480) >> 8);
            w.ram[0x03FE + s] = (uint8_t)((cam + 480) & 0xFF);
            w.ram[0x0485 + s] = (uint8_t)(480 & 0xFF);
            w.prg_bank = 0;
            w.cpu.pc = 0x8681u;
            w.cpu.pc_hook(&w, &w.cpu);
            dx0 = (int)(int16_t)(((int)w.ram[0x03FE + s] | ((int)w.ram[0x03EF + s] << 8)) - cam);
            for (int k = 0; k < 120; k++) {
                int old_wx = (int)w.ram[0x03FE + s] | ((int)w.ram[0x03EF + s] << 8);
                int cur_dx = (int)(int16_t)(old_wx - cam);
                int steps = 0;
                if (cur_dx < 256)
                    break; /* Walker has re-entered the 4:3 screen */
                if (k > 0) {
                    w.ram[0x0485 + s] = (uint8_t)(cur_dx & 0xFF);
                    w.cpu.pc = 0x8681u;
                    w.cpu.pc_hook(&w, &w.cpu);
                    if (((int)w.ram[0x03FE + s] | ((int)w.ram[0x03EF + s] << 8)) != old_wx)
                        pulls++;
                    old_wx = (int)w.ram[0x03FE + s] | ((int)w.ram[0x03EF + s] << 8);
                }
                w.cpu.pc = 0xBF02u;
                w.cpu.x = (uint8_t)s;
                w.cpu.a = w.ram[0x04A3 + s];
                while (w.cpu.pc != 0xBF0Du && steps++ < 30) {
                    if (w.cpu.pc_hook_map && w.cpu.pc_hook_map[w.cpu.pc] && w.cpu.pc_hook(&w, &w.cpu))
                        continue;
                    cpu_step(&w.cpu);
                }
                wx1 = (int)w.ram[0x03FE + s] | ((int)w.ram[0x03EF + s] << 8);
                end_dx = (int)(int16_t)(wx1 - cam);
                if (w.cpu.pc != 0xBF0Du || wx1 - old_wx != -1)
                    all_ok = 0;
            }
            if (pulls != 1 || dx0 < 356 || dx0 > 440 || end_dx > dx0 - 100)
                all_ok = 0;
        }
        if (islf >= 0) {
            int cam = (int)b.ram[0x00BE] * 32 - 256, s = 5, steps = 0, old_wx, wx1;
            nes_init(&w, &rom);
            nes_power(&w, PPU_MODEL_OLD);
            cpu_step(&w.cpu);
            memcpy(w.ram, b.ram, sizeof w.ram);
            mods_enable(iw, 1);
            mods_enable(iwp, 1);
            mods_enable(islf, 1);
            mods_attach(&w);
            w.ram[0x008D] = (uint8_t)(cam & 0xFF);
            w.ram[0x008E] = (uint8_t)((cam >> 8) & 0xFF);
            w.ram[0x00A9] = 0x1Eu;
            w.ram[0x03C2 + s] = 0x0Fu;
            w.ram[0x0575 + s] = w.ram[0x0539 + s] = w.ram[0x0548 + s] = 0;
            w.ram[0x04A3 + s] = 0x80u;
            w.ram[0x03EF + s] = (uint8_t)(((cam - 240) >> 8) & 0xFF);
            w.ram[0x03FE + s] = (uint8_t)((cam - 240) & 0xFF);
            w.ram[0x0485 + s] = (uint8_t)((-240) & 0xFF);
            w.prg_bank = 0;
            w.cpu.pc = 0x8681u;
            w.cpu.pc_hook(&w, &w.cpu);
            old_wx = (int)w.ram[0x03FE + s] | ((int)w.ram[0x03EF + s] << 8);
            w.cpu.pc = 0xBF02u;
            w.cpu.x = (uint8_t)s;
            w.cpu.a = w.ram[0x04A3 + s];
            while (w.cpu.pc != 0xBF0Du && steps++ < 30) {
                if (w.cpu.pc_hook_map && w.cpu.pc_hook_map[w.cpu.pc] && w.cpu.pc_hook(&w, &w.cpu))
                    continue;
                cpu_step(&w.cpu);
            }
            wx1 = (int)w.ram[0x03FE + s] | ((int)w.ram[0x03EF + s] << 8);
            if (w.cpu.pc != 0xBF0Du || wx1 - old_wx != +1)
                left_ok = 0;
        }
        mods_enable(islf, 0);
        mods_attach(&b);
        check(all_ok && left_ok, "wideplay + softlockfix: Walker $BF02 walks inward (-1 right / +1 left, 1 pull) at clamped edges");
    }

    /* Walk back into the right margin, then toggle widescreen OFF: player must snap cleanly back inside 4:3 */
    for (f = 0; f < 200; f++) {
        b.ram[0xA9] = 0x1E;
        nes_set_pads(&b, 0x80, 0);
        nes_run_frame(&b);
    }
    mods_set_ui(&b, iw, 0);
    mods_attach(&b);
    for (f = 0; f < 5; f++) {
        b.ram[0xA9] = 0x1E;
        nes_set_pads(&b, 0x80, 0);
        nes_run_frame(&b);
    }
    {
        int cam_b = b.ram[0x8D] | (b.ram[0x8E] << 8);
        int wx_b = b.ram[0x03FE] | (b.ram[0x03EF] << 8);
        snapped_back_43 = (wx_b - cam_b) <= 240;
        snprintf(text, sizeof text, "wideplay: turning widescreen off snaps player back inside 4:3 (dx=%d)", wx_b - cam_b);
        check(snapped_back_43, text);
    }

    mods_enable(iwp, 0);
    mods_set_ui(&b, iw, 0);
    mods_attach(&b);
    check(b.cpu.pc_hook_map == NULL, "wideplay: disabling widescreen+wideplay detaches all CPU hooks");
    mods_enable(iw, 1);
    mods_attach(&b);
    check(b.cpu.pc_hook_map == NULL, "widescreen visual-only: keeps pc_hook_map NULL (zero gameplay hooks)");
    mods_set_ui(&b, iw, 0);
    mods_attach(&b);
}

int main(int argc, char **argv)
{
    char hash[41], err[256];
    Fm2 m2p = {0}, m1p = {0};
    long frames = 20000;
    int i;
    if (argc < 4) {
        fprintf(stderr, "usage: mods_test ROM 2P.fm2 1P.fm2 [--frames N]\n");
        return 2;
    }
    for (i = 4; i < argc; i++)
        if (!strcmp(argv[i], "--frames") && i + 1 < argc)
            frames = strtol(argv[++i], NULL, 10);
    if (rom_load(argv[1], &rom, hash) != ROM_OK || fm2_load(argv[2], &m2p, err, sizeof err) ||
        fm2_load(argv[3], &m1p, err, sizeof err)) {
        fprintf(stderr, "cannot load the ROM or a movie\n");
        return 2;
    }
    test_lives(&m2p);
    test_before_replace(&m2p);
    test_cheats(&m2p);
    test_nolimit(&m2p, PPU_MODEL_OLD, frames, "2P old PPU");
    test_nolimit(&m1p, PPU_MODEL_NEW, frames, "1P new PPU");
    test_lagfix(&m2p, frames);
    test_widescreen(&m2p, PPU_MODEL_OLD, 60000, "2P old PPU");
    test_widescreen(&m1p, PPU_MODEL_NEW, frames, "1P new PPU");
    test_wideplay(&m1p);
    printf("%s\n", failed ? "FAIL" : "PASS");
    fm2_free(&m2p);
    fm2_free(&m1p);
    return failed;
}
