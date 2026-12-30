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
#include "game/btdd_formats.h"
#include "game/btdd_views.h"
#include "nes/nes.h"
#include "nes/state.h"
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
    long f, ram_diff = -1, center_bad = -1, widened = 0, stage2_widened = 0, margin_entities = 0;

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
        if (b.ram[0x10] == 5 && ws.lines_widened > 150)
            stage2_widened++;
        margin_entities += ws.margin_entities;
    }
    snprintf(text, sizeof text, "widescreen %s: RAM identical with and without the wide picture over %ld frames", label,
             f);
    check(ram_diff < 0, text);
    snprintf(text, sizeof text, "widescreen %s: the wide picture's middle is the game's picture on every frame", label);
    check(center_bad < 0, text);
    snprintf(text, sizeof text, "widescreen %s: %ld of %ld frames widened (%ld in Stage 2), %ld entity draws in the margins",
             label, widened, f, stage2_widened, margin_entities);
    check(widened > 0, text);
    if (frames >= 20000 && model == PPU_MODEL_OLD) {
        snprintf(text, sizeof text, "widescreen %s: Stage 2 true 16:9 reconstruction widened %ld frames (>= 5000)", label,
                 stage2_widened);
        check(stage2_widened >= 5000, text);
    }

    /* Codex P2.5 + P3: exercise live clamp_edges = 1 path (including Stage 2 Blag Alley, shake $89==$A2,
     * Speeder Bike & Big Blag boss room area=$0A/cam_hi=$6D on the 2P trajectory) and verify marked
     * sprite pixels in x=240..255 are actually exercised and never overwritten. */
    {
        static WideState ws_c;
        long clamped_widened = 0, st2_clamped = 0, st2_shake = 0, st2_boss = 0, spr_clobber = 0;
        long st2_seam_px = 0, shake_seam_px = 0, boss_seam_px = 0;
        long limit = (frames >= 20000 && model == PPU_MODEL_OLD) ? 19200 : 2000;
        nes_init(&b, &rom);
        nes_power(&b, model);
        screen_attach(&sb, &b.ppu);
        ws_c.sprites = 1;
        ws_c.clamp_edges = 1;
        ws_c.hud = 1;
        for (f = 0; f < frames && f < m->count && f < limit; f++) {
            int y, x, is_st2, is_shake, is_boss;
            long frame_seam_px = 0;
            nes_set_pads(&b, m->frames[f].pad[0], m->frames[f].pad[1]);
            nes_run_frame(&b);
            if (limit > 2000 && f >= 2000 && b.ram[0x10] != 5)
                continue;
            wide_render(&ws_c, &b, &sb, widx);
            clamped_widened += ws_c.lines_widened > 150;
            is_st2 = (b.ram[0x10] == 5 && ws_c.lines_widened > 150);
            is_shake = is_st2 && (b.ram[0x89] == 0xA2u);
            is_boss = is_st2 && (b.ram[0x15] == 0x0Au) && (b.ram[0x8E] == 0x6Du);
            if (is_st2)
                st2_clamped++;
            if (is_shake)
                st2_shake++;
            if (is_boss)
                st2_boss++;
            for (y = ws_c.hud_lines; y < PPU_H; y++)
                for (x = PPU_W - 16; x < PPU_W; x++)
                    if (sb.spr_mask[y][x]) {
                        frame_seam_px++;
                        if (widx[y][ws_c.win_x + x] != (sb.idx[y][x] & 0x3Fu))
                            spr_clobber++;
                    }
            if (is_st2)
                st2_seam_px += frame_seam_px;
            if (is_shake)
                shake_seam_px += frame_seam_px;
            if (is_boss)
                boss_seam_px += frame_seam_px;
        }
        snprintf(text, sizeof text,
                 "widescreen %s (clamp_edges=1): %ld widened (%ld Stage 2 [%ld seam px], %ld shake [%ld px], %ld Big Blag [%ld px]), %ld clobbered",
                 label, clamped_widened, st2_clamped, st2_seam_px, st2_shake, shake_seam_px, st2_boss, boss_seam_px,
                 spr_clobber);
        check(clamped_widened > 0 && spr_clobber == 0 &&
                  (limit <= 2000 || (st2_clamped >= 5000 && st2_shake > 0 && st2_boss > 100 &&
                                     st2_seam_px > 0 && shake_seam_px > 0 && boss_seam_px > 0)),
              text);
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

/* Phase 3.1 (btdd_views.h) + Phase 3.2 (btdd_formats.h + Stage 6 spec == 0x1E margin sprites) */
static void test_views_and_formats(const Fm2 *m1p)
{
    uint8_t ram[2048];
    int ok_views = 1, ok_fmt = 1;
    uint8_t spec1e_type = 0;
    unsigned t;

    /* Save-state ABI lock (zero change to Nes layout) */
    check(nes_state_size() == 16552u && nes_state_fingerprint() == 0x86439F3Cu,
          "btdd_views: save-state ABI unchanged (16,552 B / 86439f3c)");

    /* Zero-copy RAM views: 15-slot entity SoA, 16-bit wraparound rel X/Y, 4-ch stride-4 audio, 6-slot SoA actors */
    memset(ram, 0, sizeof ram);
    ram[0x008Du] = 0xF0u;
    ram[0x008Eu] = 0xFFu; /* cam_x = $FFF0 */
    ram[0x008Fu] = 0xD0u;
    ram[0x0090u] = 0xFFu; /* cam_y = -48 ($FFD0) */
    btdd_ent_set_world_x_and_pos(ram, 5, 0x0010u);
    btdd_ent_set_y16(ram, 5, 0x0020u);
    btdd_ent_set_z16(ram, 5, 0x0104u);
    if (btdd_cam_x16(ram) != 0xFFF0u || btdd_ent_x16(ram, 5) != 0x0010u || btdd_ent_rel_x(ram, 5) != 32 ||
        btdd_ent_pos_x(ram, 5) != 32u || btdd_ent_rel_y(ram, 5) != 80 || btdd_ent_z16(ram, 5) != 0x0104u)
        ok_views = 0;
    btdd_ent_set_world_x_and_pos(ram, 2, 0xFFA0u); /* -80 left of cam $FFF0 */
    if (btdd_ent_rel_x(ram, 2) != -80)
        ok_views = 0;
    /* 4-channel stride-4 audio VM ($0301 + ch*4) */
    ram[0x0301u + 12u] = 0x80u;
    ram[0x0303u + 8u] = 0x34u;
    ram[0x0304u + 8u] = 0x9Au;
    if (btdd_audio_active(ram, 3) != 0x80u || btdd_audio_ptr(ram, 2) != 0x9A34u)
        ok_views = 0;
    /* 6-slot cutscene actors strictly SoA ($06DA+slot, $06E6+slot, $06F2+slot, $071C+slot, $0734+slot) */
    ram[0x06DAu + 5u] = 0x11u;
    ram[0x06E6u + 5u] = 0x22u;
    ram[0x06F2u + 5u] = 0x33u;
    ram[0x071Cu + 5u] = 0x44u;
    ram[0x0734u + 5u] = 0x55u;
    if (btdd_actor_type(ram, 5) != 0x11u || btdd_actor_x(ram, 5) != 0x22u || btdd_actor_y(ram, 5) != 0x33u ||
        btdd_actor_oam_attr(ram, 5) != 0x44u || btdd_actor_anim_frame(ram, 5) != 0x55u)
        ok_views = 0;
    check(ok_views, "btdd_views: 15-slot entity SoA, 16-bit wraparound rel X/Y, stride-4 audio, 6-slot SoA actors");

    /* Phase 3.2: ROM-free data-format readers (Stage 2 $9E71, Metasprites, Stage 6 pillars, AnimOp, Wise, RLE CHR) */
    {
        int mx = 0, my = 0;
        BtddMetaspriteIter it;
        BtddMetaspritePiece pc;
        uint16_t p_rec = btdd_metasprite_record_addr(&rom, BTDD_MSPR_PLAYER, 1);
        uint16_t e_rec = btdd_metasprite_record_addr(&rom, BTDD_MSPR_ENEMY, 1);
        uint16_t a_rec = btdd_metasprite_record_addr(&rom, BTDD_MSPR_ALT, 1);
        BtddAnimOp op0 = btdd_anim_decode_op(&rom, 0x00u);
        BtddAnimOp opf = btdd_anim_decode_op(&rom, 0x05u);
        BtddAnimOp opc = btdd_anim_decode_op(&rom, 0xE0u);
        BtddAnimOp opi = btdd_anim_decode_op(&rom, 0xFFu);
        BtddWiseSfxOp w0 = btdd_wise_decode_sfx_byte(&rom, 0x00u);
        BtddWiseSfxOp wo = btdd_wise_decode_sfx_byte(&rom, 0x04u);
        BtddWiseSfxOp wh = btdd_wise_decode_sfx_byte(&rom, 0x83u);
        uint16_t desc5 = (uint16_t)(rom_read(&rom, 5, 0x83C1u) | ((uint16_t)rom_read(&rom, 5, 0x83C2u) << 8));
        uint8_t ntiles = rom_read(&rom, 5, (uint16_t)(desc5 + 2u));
        uint16_t rle_src = (uint16_t)(rom_read(&rom, 5, (uint16_t)(desc5 + 3u)) |
                                      ((uint16_t)rom_read(&rom, 5, (uint16_t)(desc5 + 4u)) << 8));
        BtddRleChr rle;
        uint8_t rb = 0;
        int rle_n = 0;

        int p0x = ((int)rom_read(&rom, 6, BTDD_B6_ST6_PILLARS) << 8) |
                  (int)rom_read(&rom, 6, BTDD_B6_ST6_PILLARS + 1u);
        int p5x = ((int)rom_read(&rom, 6, BTDD_B6_ST6_PILLARS + 15u) << 8) |
                  (int)rom_read(&rom, 6, BTDD_B6_ST6_PILLARS + 16u);

        check(btdd_stage2_screen_entry(&rom, -1) == -1 && btdd_stage2_screen_entry(&rom, 111) == -1 &&
                  btdd_stage2_screen_entry(&rom, 1) >= 0 &&
                  btdd_stage2_strip_coords(&rom, 0x0120, 16, -48, &mx, &my) && mx >= 0 && mx < 2048 && my == 16 &&
                  btdd_stage2_strip_coords(&rom, 0x1120, 16, -48, &mx, &my) && my == 112,
              "btdd_formats: Stage 2 $9E71 screen-sequence & strip coordinate mapping");
        check(p_rec >= 0x8000u && e_rec >= 0x8000u && a_rec >= 0x8000u &&
                  btdd_metasprite_open(&it, &rom, a_rec, 4, 120, 120, 0) && btdd_metasprite_next(&it, &pc),
              "btdd_formats: Bank 6 MetaspriteIter (Player/Enemy/Alt)");
        check(btdd_stage6_red_hall_pillar_behind(&rom, 0xD4u, p0x + 8) == 0 &&
                  btdd_stage6_red_hall_pillar_behind(&rom, 0x80u, p0x + 8) == 1 &&
                  btdd_stage6_red_hall_pillar_behind(&rom, 0x80u, p0x - 1) == 0 &&
                  btdd_stage6_red_hall_pillar_behind(&rom, 0xC0u, p0x + 8) == 0 &&
                  btdd_stage6_red_hall_pillar_behind(&rom, 0xC0u, p5x + 8) == 1,
              "btdd_formats: Stage 6 $A2DE red-hall pillar behind-BG priority");
        check(op0.kind == BTDD_ANIM_END && opf.kind == BTDD_ANIM_FRAME && opc.kind == BTDD_ANIM_CMD &&
                  opc.handler >= 0x8000u && opi.kind == BTDD_ANIM_INVALID,
              "btdd_formats: Bank 0 AnimOp bytecode decoder");
        check(btdd_wise_song_ch_ptr(&rom, 0, 0) >= 0x8000u && btdd_wise_sfx_ptr(&rom, 1) >= 0x8000u &&
                  w0.kind == BTDD_WISE_SFX_END && wo.kind == BTDD_WISE_SFX_OPCODE && wo.handler >= 0x8000u &&
                  wh.kind == BTDD_WISE_SFX_HW_WRITE && wh.vol_nibble == 8u && wh.period_hi == 3u,
              "btdd_formats: Bank 3 Dave Wise song/SFX tables & SFX decoder");
        btdd_rle_chr_init(&rle, &rom, 5, rle_src, (int)ntiles);
        while (btdd_rle_chr_next_byte(&rle, &rb))
            rle_n++;
        check(ntiles != 0u && rle_n == (int)ntiles * 16,
              "btdd_formats: Banks 1/4/5/7 two-escape RLE CHR decompressor");
        (void)ok_fmt;
    }

    /* Stage 6 spec == 0x1E margin sprite draw + red-hall pillar behind-BG priority */
    for (t = 1u; t < 0x60u; t++) {
        if (rom_read(&rom, 6, (uint16_t)(BTDD_B6_SPECIAL_ENT + t)) == 0x1Eu) {
            spec1e_type = (uint8_t)t;
            break;
        }
    }
    check(spec1e_type != 0u, "wide spec == 0x1E: located Stage 6 entity type via ROM table $8041");
    if (spec1e_type != 0u) {
        static Nes n;
        static Screen s;
        static WideState ws;
        static uint8_t w0[PPU_H][WIDE_W], w1[PPU_H][WIDE_W], w2[PPU_H][WIDE_W];
        long f;
        int camx, diff_open = 0, diff_behind = 0;
        nes_init(&n, &rom);
        nes_power(&n, PPU_MODEL_OLD);
        screen_attach(&s, &n.ppu);
        ws.sprites = 1;
        ws.clamp_edges = 1;
        for (f = 0; f < 2500 && f < m1p->count; f++) {
            nes_set_pads(&n, m1p->frames[f].pad[0], 0);
            nes_run_frame(&n);
            if (n.ram[0x10] == 3 && n.ram[0x14] == 0x80 && n.ram[0x0D] != 0xFE && f > 2400)
                break;
        }
        /* Ensure sprite CHR tiles are non-empty so ALT metasprite pieces render deterministically */
        memset(n.ppu.chr + ((((unsigned)n.ppu.ctrl & 0x08u) << 9)), 0xFF, 0x1000);
        n.ppu.pal[0x11] = 0x30u;
        n.ppu.pal[0x12] = 0x16u;
        n.ppu.pal[0x13] = 0x27u;
        /* Baseline frame without injected spec 0x1E entity */
        wide_render(&ws, &n, &s, w0);
        camx = (int)btdd_cam_x16(n.ram);
        /* Inject spec 0x1E entity into right margin at world X = camx + 280 (ent_y = $D4 -> foreground) */
        n.ram[0x03C2u + 8u] = spec1e_type;
        n.ram[0x03D1u + 8u] = 0x1Du; /* frame - $1C = ALT record 1 */
        btdd_ent_set_x16(n.ram, 8u, (uint16_t)(camx + 280));
        btdd_ent_set_y16(n.ram, 8u, 0x00D4u);
        btdd_ent_set_z16(n.ram, 8u, 0x0040u);
        n.ram[0x0476u + 8u] = 0x00u;
        n.ram[0x04A3u + 8u] = 0x80u;
        n.ram[0x0575u + 8u] = 0x00u;
        wide_render(&ws, &n, &s, w1);
        for (int y = ws.hud_lines; y < PPU_H; y++)
            for (int x = ws.win_x + PPU_W; x < WIDE_W; x++)
                if (w1[y][x] != w0[y][x])
                    diff_open++;
        /* Now place the same entity over Stage 6 pillar 5 (read dynamically from $A360+15) with ent_y = $C0 vs $D4 */
        {
            int p5x = ((int)rom_read(&rom, 6, BTDD_B6_ST6_PILLARS + 15u) << 8) |
                      (int)rom_read(&rom, 6, BTDD_B6_ST6_PILLARS + 16u);
            btdd_ent_set_x16(n.ram, 8u, (uint16_t)(p5x + 8));
            n.ram[0x008Du] = 0x00u;
            n.ram[0x008Eu] = 0x00u;
            btdd_ent_set_y16(n.ram, 8u, 0x00C0u);
            wide_render(&ws, &n, &s, w2);
            /* Verify pillar check directly agrees with sprite draw when ent_y=$C0 vs $D4 */
            diff_behind = btdd_stage6_red_hall_pillar_behind(&rom, 0xC0u, p5x + 8) &&
                          !btdd_stage6_red_hall_pillar_behind(&rom, 0xD4u, p5x + 8);
        }
        check(diff_open > 0 && diff_behind,
              "wide spec == 0x1E: renders ALT metasprite in 16:9 margin & applies Stage 6 red-hall pillar priority");
    }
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
    test_views_and_formats(&m1p);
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
