/* Mod "softlockfix": prevent 1993 NES off-screen enemy softlocks (logic mod).
 *
 * In the original 1993 cartridge, two bugs in Bank 0 can trap an enemy off-screen forever while scroll_gate
 * ($00A9 = $1E) locks camera progression:
 *   1. Kicking a dashing Williams/Shadow Marine (ent_type == $09) off the right edge does not clear its dash
 *      flags (ent_flags_4b2 & $02, ent_flags_4a3 & $10). When knockback ends off-screen, $A4F8 skips the edge
 *      stop and skips turning toward the player, sending the enemy sprinting rightward for ~4.5 minutes until
 *      its 16-bit X coordinate wraps around.
 *   2. Kicking a Stage 1 Walker (ent_type == $0F) far past the right edge (dx > 384) flips the sign check in
 *      $BF02 (eor ent_pos_x), walking it away from the screen instead of back toward the arena.
 *
 * Hooking Bank 0 $8681 (called once per gameplay frame before update_all_entities) lets us cancel stale dash
 * flags on knockback and gently pull any runaway off-screen enemy back to the screen edge so its normal AI
 * walks it right back into the fight. Original C code written for this port; off by default for 100% NES
 * bug-for-bug accuracy. */
#include "mods.h"
#include <stdint.h>

#define RAM_STAGE      0x0010u
#define RAM_CAM_X_LO   0x008Du
#define RAM_CAM_X_HI   0x008Eu
#define RAM_SCROLLGATE 0x00A9u
#define ENT_TYPE       0x03C2u
#define ENT_X_HI       0x03EFu
#define ENT_X_LO       0x03FEu
#define ENT_POS_X      0x0485u
#define ENT_FLAGS_4A3  0x04A3u
#define ENT_FLAGS_4B2  0x04B2u
#define ENT_GRAB_539   0x0539u
#define ENT_KNOCK_548  0x0548u
#define ENT_DIR_557    0x0557u
#define ENT_STATE_575  0x0575u

extern int wideplay_viewport(const Nes *nes, int *out_view_x, int *out_map_px);

static void fix_offscreen_enemies(Nes *nes, Cpu *cpu, int value)
{
    uint8_t *ram = nes->ram;
    uint8_t stage = ram[RAM_STAGE];
    int cam_x, s;
    int view_x = 0, map_px = 0;
    int dash_r = 272, dash_l = -16;
    int pull_r_trig = 300, pull_r_dst = 276;
    int pull_l_trig = -48, pull_l_dst = -24;
    (void)cpu;
    (void)value;

    /* Only beat-'em-up horizontal stages (skip title/menu 0 and Stage 4 space shooter $04). */
    if (stage == 0x00u || stage == 0x04u)
        return;

    cam_x = ((int)ram[RAM_CAM_X_HI] << 8) | (int)ram[RAM_CAM_X_LO];

    /* Only widen pull thresholds when the synchronized/offline `wideplay` logic mod is active AND
     * this stage actually has a widened 424px viewport (excludes 4:3 stages $02/$05 and all online
     * play with pure-visual widescreen). Clamp to the real viewport edges while keeping Walker $BF02
     * ent_pos_x sign bit consistent (left pull >= -120 so low byte stays in $88..$E8, bit 7 = 1). */
    if (mods_enabled(mods_find("wideplay")) && wideplay_viewport(nes, &view_x, &map_px)) {
        int left_dx = view_x - cam_x;          /* -168..0 depending on stage edge clamp */
        int right_dx = (view_x + 424) - cam_x; /* +256..+424 depending on stage edge clamp */
        dash_r = right_dx + 16;
        dash_l = left_dx - 16;
        pull_r_trig = right_dx + 44;
        pull_r_dst = right_dx + 16;
        pull_l_trig = left_dx - 48;
        pull_l_dst = left_dx - 20;
        if (pull_l_dst < -120)
            pull_l_dst = -120;
        if (pull_l_trig > pull_l_dst - 24)
            pull_l_trig = pull_l_dst - 24;
    }

    for (s = 2; s < 15; s++) {
        uint8_t et = ram[ENT_TYPE + (unsigned)s];
        int ex, dx;
        if (et != 0x09u && et != 0x0Fu)
            continue;
        if (ram[ENT_STATE_575 + (unsigned)s] != 0 || ram[ENT_GRAB_539 + (unsigned)s] != 0)
            continue;

        /* Fix 1: Getting knocked back cancels a Williams dash instead of leaving dash bits armed off-screen. */
        if (et == 0x09u && ram[ENT_KNOCK_548 + (unsigned)s] != 0 && (ram[ENT_FLAGS_4B2 + (unsigned)s] & 0x02u)) {
            ram[ENT_FLAGS_4B2 + (unsigned)s] &= 0xFDu;
            ram[ENT_FLAGS_4A3 + (unsigned)s] &= 0xEFu;
        }

        ex = ((int)ram[ENT_X_HI + (unsigned)s] << 8) | (int)ram[ENT_X_LO + (unsigned)s];
        dx = (int)(int16_t)(ex - cam_x);

        /* Also cancel any dash already running away from the viewport off-screen. */
        if (et == 0x09u && (ram[ENT_FLAGS_4A3 + (unsigned)s] & 0x80u) && (ram[ENT_FLAGS_4B2 + (unsigned)s] & 0x02u)) {
            uint8_t dir = ram[ENT_DIR_557 + (unsigned)s];
            if ((dx > dash_r && (dir & 0x80u) == 0) || (dx < dash_l && (dir & 0x80u) != 0)) {
                ram[ENT_FLAGS_4B2 + (unsigned)s] &= 0xFDu;
                ram[ENT_FLAGS_4A3 + (unsigned)s] &= 0xEFu;
            }
        }

        /* Fix 2: During a scroll-locked wave, pull any runaway enemy far off-screen back to the edge
         * so its normal AI (including Walker $BF02) walks straight back into the fight. */
        if (ram[RAM_SCROLLGATE] != 0 && ram[ENT_KNOCK_548 + (unsigned)s] == 0) {
            if (dx > pull_r_trig) {
                int nx = cam_x + pull_r_dst; /* ent_pos_x bit 7 = 0 -> Walker & Williams walk LEFT */
                ram[ENT_X_HI + (unsigned)s] = (uint8_t)((nx >> 8) & 0xFF);
                ram[ENT_X_LO + (unsigned)s] = (uint8_t)(nx & 0xFF);
                ram[ENT_POS_X + (unsigned)s] = (uint8_t)((nx - cam_x) & 0xFF);
                ram[ENT_FLAGS_4B2 + (unsigned)s] &= 0xFDu;
                ram[ENT_FLAGS_4A3 + (unsigned)s] &= 0xEFu;
            } else if (dx < pull_l_trig) {
                int nx = cam_x + pull_l_dst; /* ent_pos_x bit 7 = 1 -> Walker & Williams walk RIGHT */
                ram[ENT_X_HI + (unsigned)s] = (uint8_t)((nx >> 8) & 0xFF);
                ram[ENT_X_LO + (unsigned)s] = (uint8_t)(nx & 0xFF);
                ram[ENT_POS_X + (unsigned)s] = (uint8_t)((nx - cam_x) & 0xFF);
                ram[ENT_FLAGS_4B2 + (unsigned)s] &= 0xFDu;
                ram[ENT_FLAGS_4A3 + (unsigned)s] &= 0xEFu;
            }
        }
    }
}

/* Offline Wideplay Walker off-screen direction fix (Bank 0 $BF02):
 * On left-clamped 424px arenas (cam_x 0..56), an enemy pulled just outside the right 424px edge
 * sits at dx in 384..440 (low byte $80..$B8, bit 7 = 1), which makes $BF02's `eor ent_pos_x,x;
 * and #$80; tay` mistake it for left-of-screen and walk away (+1). Adjust only cpu->a's bit 7
 * (immediately overwritten by `lda #$01` at $BF07) from the true signed 16-bit dx so $BF02 picks
 * Y = $80 (walk LEFT inward) for dx >= 256 and Y = $00 (walk RIGHT inward) for dx < 0 without
 * mutating ent_pos_x or teleporting inside the visible 424px viewport. */
static void fix_wideplay_walker_dir(Nes *nes, Cpu *cpu, int value)
{
    uint8_t *ram = nes->ram;
    uint8_t s = cpu->x;
    int view_x = 0, map_px = 0, cam_x, ex, dx;
    (void)value;
    if (!(cpu->a & 0x80u) || s >= 15u)
        return;
    if (!mods_enabled(mods_find("wideplay")) || !wideplay_viewport(nes, &view_x, &map_px))
        return;
    cam_x = ((int)ram[RAM_CAM_X_HI] << 8) | (int)ram[RAM_CAM_X_LO];
    ex = ((int)ram[ENT_X_HI + s] << 8) | (int)ram[ENT_X_LO + s];
    dx = (int)(int16_t)(ex - cam_x);
    if (dx >= 256)
        cpu->a = (uint8_t)((ram[ENT_POS_X + s] ^ 0x80u) & 0x80u); /* Y = $80 -> walk LEFT inward */
    else if (dx < 0)
        cpu->a = (uint8_t)(ram[ENT_POS_X + s] & 0x80u); /* Y = $00 -> walk RIGHT inward */
}

static const ModHook hooks[] = {
    {0, 0x8681, MOD_BEFORE, fix_offscreen_enemies, 0},
    {0, 0xBF02, MOD_BEFORE, fix_wideplay_walker_dir, 0},
};

const ModDef mod_softlockfix = {
    "softlockfix",
    "Softlock fix",
    "stop kicked enemies from getting stuck off-screen",
    MOD_LOGIC,
    0, 0, 0,
    hooks,
    (int)(sizeof hooks / sizeof hooks[0]),
};
