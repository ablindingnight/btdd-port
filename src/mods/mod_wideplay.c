/* Mod "wideplay": True 424px Playable Widescreen (opt-in logic mod).
 *
 * Pure-Visual 16:9 widescreen ("widescreen") keeps gameplay 100% NES-authentic inside the 256px
 * window [camera_x + 22, camera_x + 237], which feels like invisible left/right walls ~84px inward
 * on scroll-locked waves.
 *
 * This opt-in logic mod eliminates those invisible walls on horizontal wide stages whenever
 * "widescreen" is active:
 *   1. Replaces Bank 0 $9C89 (player/entity horizontal screen clamp) to clamp 16-bit world X
 *      (ent_x/ent_x_hi) to the visible 424px viewport [view_x + 22, view_x + 405] instead of
 *      [camera_x + 22, camera_x + 237], while preserving original scroll_gate & speed physics.
 *   2. Before Bank 0 $8681 (camera scroll update), saturates 8-bit ent_pos_x ($0485/$0486) for
 *      players standing in the left (sx < 0 -> $01) or right (sx >= 256 -> $FE) margins so
 *      follow_players_horizontal_camera ($B618) and left-edge scroll_gate checks never suffer
 *      8-bit wraparound.
 *
 * Strictly ROM-free original C code: reads level map dimensions from Nes.rom at runtime.
 * Off by default (and blocked in online netplay like all MOD_LOGIC mods). */
#include "mods.h"
#include <stdint.h>

#define WIDEPLAY_W       424
#define WIDEPLAY_MARGIN  84
#define T_MAP_LO         0xA4D5u
#define T_MAP_HI         0xA4E2u

#define RAM_STAGE        0x0010u
#define RAM_MODE_14      0x0014u
#define RAM_TRANS_0D     0x000Du
#define RAM_CUR_SLOT     0x0088u
#define RAM_CAM_X_LO     0x008Du
#define RAM_CAM_X_HI     0x008Eu
#define RAM_SCROLLGATE   0x00A9u
#define RAM_BLOCKS_LO    0x00BCu
#define RAM_BLOCKS_HI    0x00BDu
#define RAM_MAP_COLS     0x00BEu
#define RAM_ST5_CA       0x00CAu
#define RAM_ST5_CB       0x00CBu
#define RAM_ST5_SUB      0x00EAu

#define ENT_TYPE         0x03C2u
#define ENT_SPRITE_FRAME 0x03D1u
#define ENT_X_HI         0x03EFu
#define ENT_X_LO         0x03FEu
#define ENT_POS_X        0x0485u
#define ENT_FLAGS_4A3    0x04A3u
#define ENT_MOVE_DIR     0x0557u
#define ENT_SPEED        0x0566u
#define ENT_STATE_575    0x0575u

static int wideplay_viewport(const Nes *nes, int *out_view_x, int *out_map_px)
{
    const uint8_t *ram = nes->ram;
    int idx, cols, map_px, camx, view_x;
    uint16_t map_addr, blocks;

    if (!(mods_display_flags() & MODS_DISPLAY_WIDESCREEN))
        return 0;
    if (ram[RAM_MODE_14] != 0x80u || ram[RAM_TRANS_0D] == 0xFEu)
        return 0;
    idx = ram[RAM_STAGE];
    /* Title/menu ($00), Stage 3 vertical shaft ($02), Stage 4 space ($04), Stage 2 256px-looping rooms ($05) */
    if (idx == 0x00 || idx == 0x02 || idx == 0x04 || idx == 0x05)
        return 0;
    if (ram[RAM_ST5_SUB] && !(ram[RAM_ST5_SUB] & 0x80u))
        idx = ram[RAM_ST5_SUB] + 9;
    if (idx < 0 || idx > 12)
        return 0;

    cols = ram[RAM_MAP_COLS];
    blocks = (uint16_t)(ram[RAM_BLOCKS_LO] | ((unsigned)ram[RAM_BLOCKS_HI] << 8));
    map_addr = (uint16_t)(rom_read(nes->rom, 5, (uint16_t)(T_MAP_LO + idx)) |
                          ((unsigned)rom_read(nes->rom, 5, (uint16_t)(T_MAP_HI + idx)) << 8));
    if (!cols || map_addr < 0x8000u || blocks <= map_addr)
        return 0;
    map_px = cols * 32;
    if (map_px < WIDEPLAY_W)
        return 0;

    camx = (int)(ram[RAM_CAM_X_LO] | ((unsigned)ram[RAM_CAM_X_HI] << 8));
    view_x = camx - WIDEPLAY_MARGIN;
    if (view_x < 0)
        view_x = 0;
    if (view_x > map_px - WIDEPLAY_W)
        view_x = map_px - WIDEPLAY_W;
    if (out_view_x)
        *out_view_x = view_x;
    if (out_map_px)
        *out_map_px = map_px;
    return 1;
}

int wideplay_active(const Nes *nes)
{
    return wideplay_viewport(nes, NULL, NULL);
}

/* Leaving an explicitly enabled arena can strand players outside the NES screen.
 * Project just those players once, before detaching. Never run this on config load. */
void wideplay_leave(Nes *nes)
{
    uint8_t *r = nes->ram;
    unsigned cam = r[RAM_CAM_X_LO] | ((unsigned)r[RAM_CAM_X_HI] << 8);
    if (!wideplay_active(nes))
        return;
    for (unsigned s = 0; s < 2; ++s) {
        unsigned wx = r[ENT_X_LO + s] | ((unsigned)r[ENT_X_HI + s] << 8);
        int dx = (int16_t)(wx - cam);
        if (!r[ENT_TYPE + s] || (dx >= 22 && dx <= 237))
            continue;
        wx = cam + (dx < 22 ? 22u : 237u);
        r[ENT_X_LO + s] = (uint8_t)wx;
        r[ENT_X_HI + s] = (uint8_t)(wx >> 8);
        r[ENT_POS_X + s] = (uint8_t)(wx - cam);
    }
}

static int entity_in_wide_view(const Nes *nes, uint8_t slot)
{
    int view_x = 0, map_px = 0, wx;
    if (slot >= 15u || !wideplay_viewport(nes, &view_x, &map_px))
        return 0;
    wx = (int)(int16_t)(nes->ram[ENT_X_LO + slot] | ((unsigned)nes->ram[ENT_X_HI + slot] << 8));
    return wx >= view_x - 16 && wx < view_x + WIDEPLAY_W + 16;
}

/* MOD_REPLACE for Bank 0 $9C89 (update_entity_speed_from_x_diff_and_level_load). */
static void wideplay_clamp_x(Nes *nes, Cpu *cpu, int value)
{
    uint8_t *ram = nes->ram;
    uint8_t slot = cpu->x;
    uint8_t stage = ram[RAM_STAGE];
    int camx = (int)(ram[RAM_CAM_X_LO] | ((unsigned)ram[RAM_CAM_X_HI] << 8));
    int view_x = 0, map_px = 0;
    int wx, min_wx, max_wx, gate_wx;
    int clamped = 0;
    (void)value;

    if (slot >= 15u)
        slot = ram[RAM_CUR_SLOT];
    if (slot >= 15u)
        return;

    wx = (int)(int16_t)(ram[ENT_X_LO + slot] | ((unsigned)ram[ENT_X_HI + slot] << 8));

    if (wideplay_viewport(nes, &view_x, &map_px)) {
        min_wx = view_x + 22;
        max_wx = view_x + WIDEPLAY_W - 19;
        if (max_wx > map_px - 19)
            max_wx = map_px - 19;
        if (min_wx < 22)
            min_wx = 22;
        gate_wx = view_x + 26;
    } else {
        /* Authentic 4:3 bounds whenever widescreen is off or on non-wide stages */
        min_wx = camx + 0x16;
        max_wx = camx + 0xED;
        gate_wx = camx + 0x1A;
    }

    if (wx < gate_wx) {
        if (stage == 0x05u) {
            if ((ram[RAM_ST5_CA] | ram[RAM_ST5_CB]) != 0) {
                wx = gate_wx;
                clamped = 1;
            }
        } else {
            ram[RAM_SCROLLGATE] = rom_read(nes->rom, 0, (uint16_t)(0x9C7Fu + stage));
        }
    }

    if (!clamped) {
        if (wx < min_wx) {
            wx = min_wx;
            clamped = 1;
        } else if (wx > max_wx) {
            wx = max_wx;
            clamped = 1;
        }
    }

    if (clamped) {
        ram[ENT_X_LO + slot] = (uint8_t)(wx & 0xFF);
        ram[ENT_X_HI + slot] = (uint8_t)((wx >> 8) & 0xFF);
        /* Match $9D6F (clear_entity_flag_and_set_speed) + $9CC1..$9CD4 */
        ram[ENT_FLAGS_4A3 + slot] &= 0xEFu;
        if (ram[ENT_SPEED + slot] > 0x80u)
            ram[ENT_SPEED + slot] = 0x80u;
        if (slot >= 2u || (stage != 0x02u && !(ram[ENT_MOVE_DIR + slot] & 0x78u)))
            ram[ENT_SPEED + slot] = 0x01u;
    }

    cpu->x = ram[RAM_CUR_SLOT];
}

/* MOD_BEFORE for Bank 0 $8681 (far_call_b4_update_stage_camera): prevent 8-bit ent_pos_x wrap
 * when players stand in the left (< 0) or right (>= 256) 16:9 margins. */
static void wideplay_saturate_pos_x(Nes *nes, Cpu *cpu, int value)
{
    uint8_t *ram = nes->ram;
    int view_x = 0, map_px = 0, camx, s;
    (void)cpu;
    (void)value;

    if (!wideplay_viewport(nes, &view_x, &map_px))
        return;

    camx = (int)(ram[RAM_CAM_X_LO] | ((unsigned)ram[RAM_CAM_X_HI] << 8));
    for (s = 0; s < 2; s++) {
        int wx, sx;
        if (!ram[ENT_TYPE + (unsigned)s])
            continue;
        wx = (int)(int16_t)(ram[ENT_X_LO + (unsigned)s] | ((unsigned)ram[ENT_X_HI + (unsigned)s] << 8));
        sx = wx - camx;
        if (sx < 0)
            ram[ENT_POS_X + (unsigned)s] = 0x01u;
        else if (sx >= 256)
            ram[ENT_POS_X + (unsigned)s] = 0xFEu;
    }
}

/* MOD_REPLACE for Bank 0 $91BA (check_entity_offscreen_or_adjust_z — floating score popups):
 * keep floating score popups ("1000", "2000", "1UP") alive inside the 16:9 margins instead of
 * silently deleting them on frame 1 when ent_flags_4a3 bit 7 is set. */
static void wideplay_score_popup(Nes *nes, Cpu *cpu, int value)
{
    uint8_t slot = cpu->x;
    (void)value;
    if (slot >= 15u)
        slot = nes->ram[RAM_CUR_SLOT];
    if (slot >= 15u)
        return;
    if ((nes->ram[ENT_FLAGS_4A3 + slot] & 0x80u) != 0 && !entity_in_wide_view(nes, slot)) {
        cpu->x = slot;
        cpu_call(cpu, 0xEE43u, 200000);
        return;
    }
    cpu->x = slot;
    cpu_call(cpu, 0xF0DAu, 200000);
    cpu->a = 0x00u;
    cpu->x = nes->ram[RAM_CUR_SLOT];
    cpu_call(cpu, 0x91A9u, 200000);
}

/* MOD_REPLACE for Bank 0 $A3F8 (update_enemy_death_or_stun_timer — enemy death blink & despawn):
 * let defeated enemies inside the 16:9 margins play their full blinking death animation before
 * despawning instead of vanishing silently on frame 1. */
static void wideplay_enemy_death(Nes *nes, Cpu *cpu, int value)
{
    uint8_t slot = cpu->x, st;
    (void)value;
    if (slot >= 15u)
        slot = nes->ram[RAM_CUR_SLOT];
    if (slot >= 15u)
        return;
    cpu->x = slot;
    cpu_call(cpu, 0x8F6Au, 200000);
    cpu->x = nes->ram[RAM_CUR_SLOT];
    cpu_call(cpu, 0x8EABu, 200000);
    cpu->x = nes->ram[RAM_CUR_SLOT];
    cpu_call(cpu, 0x89ADu, 200000);
    slot = nes->ram[RAM_CUR_SLOT];
    nes->ram[ENT_SPEED + slot] = 0x00u;
    if ((nes->ram[ENT_FLAGS_4A3 + slot] & 0x80u) != 0 && !entity_in_wide_view(nes, slot)) {
        cpu->x = slot;
        cpu_call(cpu, 0xA410u, 200000);
        return;
    }
    st = (uint8_t)(nes->ram[ENT_STATE_575 + slot] - 1u);
    nes->ram[ENT_STATE_575 + slot] = st;
    if (st & 0x80u) {
        cpu->x = slot;
        return;
    }
    cpu->x = slot;
    cpu_call(cpu, 0xA410u, 200000);
}

/* MOD_REPLACE for Bank 0 $DFCF (despawn_caller_if_offscreen_and_drawn):
 * keep enemies/projectiles alive across the 424px viewport instead of silently deleting them
 * as soon as they cross x=0 or x=256. */
static void wideplay_despawn_offscreen(Nes *nes, Cpu *cpu, int value)
{
    uint8_t slot = cpu->x;
    (void)value;
    if (slot >= 15u)
        slot = nes->ram[RAM_CUR_SLOT];
    if (slot >= 15u)
        return;
    if (nes->ram[ENT_SPRITE_FRAME + slot] != 0 && (nes->ram[ENT_FLAGS_4A3 + slot] & 0x80u) != 0 &&
        !entity_in_wide_view(nes, slot)) {
        cpu->x = slot;
        cpu_call(cpu, 0xEE43u, 200000);
        /* Pop $DFCF's own return address so mods.c RTS returns to entity caller (matches `pla; pla; jmp $EE43`) */
        cpu->s = (uint8_t)(cpu->s + 2u);
    }
}

/* MOD_BEFORE for Bank 0 `lda ent_flags_4a3,x; bmi ...` off-screen checks ($A627, $A95D, $BEC4, $F5EE, $F641):
 * while the entity is still visible inside the 424px widescreen viewport, clear CPU N flag so the
 * `bmi` branch treats it as on-screen (preventing premature despawn, mid-air Walker death, knockback
 * cutoff, and Abobo boss margin teleport/early clear). Once it genuinely exits the 424px viewport,
 * N stays set and the original 6502 branch runs unmodified. */
static void wideplay_clear_offscreen_n(Nes *nes, Cpu *cpu, int value)
{
    uint8_t slot = cpu->x;
    (void)value;
    if (!(cpu->p & CPU_N))
        return;
    if (slot >= 15u)
        slot = nes->ram[RAM_CUR_SLOT];
    if (slot < 15u && entity_in_wide_view(nes, slot))
        cpu->p &= (uint8_t)~CPU_N;
}

static const ModHook hooks[] = {
    {0, 0x9C89, MOD_REPLACE, wideplay_clamp_x, 42},
    {0, 0x8681, MOD_BEFORE, wideplay_saturate_pos_x, 0},
    {0, 0x91BA, MOD_REPLACE, wideplay_score_popup, 18},
    {0, 0xA3F8, MOD_REPLACE, wideplay_enemy_death, 45},
    {0, 0xDFCF, MOD_REPLACE, wideplay_despawn_offscreen, 18},
    /* Stage 1 off-screen bit-7 checks (knockback, hit-response, Walker, Abobo boss) */
    {0, 0xA627, MOD_BEFORE, wideplay_clear_offscreen_n, 0},
    {0, 0xA95D, MOD_BEFORE, wideplay_clear_offscreen_n, 0},
    {0, 0xBEC4, MOD_BEFORE, wideplay_clear_offscreen_n, 0},
    {0, 0xF5EE, MOD_BEFORE, wideplay_clear_offscreen_n, 0},
    {0, 0xF641, MOD_BEFORE, wideplay_clear_offscreen_n, 0},
    /* Stages 2-7 off-screen bit-7 checks (Blag Alley, Big Blag boss, Stage 5 deck, Stage 6/7) */
    {0, 0xD968, MOD_BEFORE, wideplay_clear_offscreen_n, 0},
    {0, 0xDF91, MOD_BEFORE, wideplay_clear_offscreen_n, 0},
    {0, 0xE5E5, MOD_BEFORE, wideplay_clear_offscreen_n, 0},
    {0, 0xF022, MOD_BEFORE, wideplay_clear_offscreen_n, 0},
    {0, 0xF092, MOD_BEFORE, wideplay_clear_offscreen_n, 0},
    {0, 0xF2A6, MOD_BEFORE, wideplay_clear_offscreen_n, 0},
    {0, 0xF33C, MOD_BEFORE, wideplay_clear_offscreen_n, 0},
};

const ModDef mod_wideplay = {
    "wideplay",
    "Wide playable (424px)",
    "walk & fight across the full 16:9 screen (no invisible 4:3 walls)",
    MOD_LOGIC,
    0, 0, 0,
    hooks,
    (int)(sizeof hooks / sizeof hooks[0]),
};
