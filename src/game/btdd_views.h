/* Zero-copy typed RAM views & 16-bit coordinate helpers over Nes.ram (2 KB).
 *
 * All addresses match btdd-decomp/src/ram.inc (462 strict 1:1 RAM symbols, 100% verified).
 * Strictly header-only inline views: zero extra bytes in Nes, zero change to FCEUX RAM dumps
 * or nes_state_fingerprint() (16,552 B / 86439f3c), and zero embedded ROM bytes. */
#ifndef BTDD_VIEWS_H
#define BTDD_VIEWS_H

#include <stdint.h>

#define BTDD_ENT_SLOTS      15u /* 0..1 = players, 2..14 = enemies/objects */
#define BTDD_AUDIO_CHANNELS 4u  /* 0=SQ1, 1=SQ2, 2=TRI, 3=NOISE (stride 4) */
#define BTDD_ACTOR_SLOTS    6u  /* 6-slot cutscene/screen actor SoA table ($06DA-$0739) */

/* ---- Camera & 16-bit world coordinate views ---- */

static inline uint16_t btdd_cam_x16(const uint8_t *ram)
{
    return (uint16_t)(ram[0x008Du] | ((uint16_t)ram[0x008Eu] << 8));
}

static inline uint16_t btdd_cam_y16(const uint8_t *ram)
{
    return (uint16_t)(ram[0x008Fu] | ((uint16_t)ram[0x0090u] << 8));
}

static inline uint8_t btdd_stage_id(const uint8_t *ram) { return ram[0x0010u]; }
static inline uint8_t btdd_level_id(const uint8_t *ram) { return ram[0x000Du]; }
static inline uint8_t btdd_area_id(const uint8_t *ram) { return ram[0x0015u]; }
static inline uint8_t btdd_scroll_gate(const uint8_t *ram) { return ram[0x00A9u]; }
static inline uint8_t btdd_stage5_subarea(const uint8_t *ram) { return ram[0x00EAu]; }

/* ---- 15-slot Entity Structure-of-Arrays ($03C2-$05BF) ---- */

static inline uint8_t btdd_ent_type(const uint8_t *ram, unsigned slot) { return ram[0x03C2u + slot]; }
static inline uint8_t btdd_ent_frame(const uint8_t *ram, unsigned slot) { return ram[0x03D1u + slot]; }

static inline uint16_t btdd_ent_x16(const uint8_t *ram, unsigned slot)
{
    return (uint16_t)(ram[0x03FEu + slot] | ((uint16_t)ram[0x03EFu + slot] << 8));
}

static inline void btdd_ent_set_x16(uint8_t *ram, unsigned slot, uint16_t wx)
{
    ram[0x03FEu + slot] = (uint8_t)(wx & 0xFFu);
    ram[0x03EFu + slot] = (uint8_t)(wx >> 8);
}

static inline uint16_t btdd_ent_y16(const uint8_t *ram, unsigned slot)
{
    return (uint16_t)(ram[0x041Cu + slot] | ((uint16_t)ram[0x040Du + slot] << 8));
}

static inline void btdd_ent_set_y16(uint8_t *ram, unsigned slot, uint16_t wy)
{
    ram[0x041Cu + slot] = (uint8_t)(wy & 0xFFu);
    ram[0x040Du + slot] = (uint8_t)(wy >> 8);
}

static inline uint16_t btdd_ent_z16(const uint8_t *ram, unsigned slot)
{
    return (uint16_t)(ram[0x043Au + slot] | ((uint16_t)ram[0x042Bu + slot] << 8));
}

static inline void btdd_ent_set_z16(uint8_t *ram, unsigned slot, uint16_t wz)
{
    ram[0x043Au + slot] = (uint8_t)(wz & 0xFFu);
    ram[0x042Bu + slot] = (uint8_t)(wz >> 8);
}

/* Signed 16-bit entity-to-camera distance (avoids 8-bit ent_pos_x $0485 wraparound). */
static inline int32_t btdd_ent_rel_x(const uint8_t *ram, unsigned slot)
{
    return (int32_t)(int16_t)(btdd_ent_x16(ram, slot) - btdd_cam_x16(ram));
}

static inline int32_t btdd_ent_rel_y(const uint8_t *ram, unsigned slot)
{
    return (int32_t)(int16_t)(btdd_ent_y16(ram, slot) - btdd_cam_y16(ram));
}

/* Update both 16-bit world X and 8-bit screen-relative ent_pos_x together. */
static inline void btdd_ent_set_world_x_and_pos(uint8_t *ram, unsigned slot, uint16_t wx)
{
    btdd_ent_set_x16(ram, slot, wx);
    ram[0x0485u + slot] = (uint8_t)(wx - btdd_cam_x16(ram));
}

static inline uint8_t btdd_ent_height(const uint8_t *ram, unsigned slot) { return ram[0x0476u + slot]; }
static inline uint8_t btdd_ent_pos_x(const uint8_t *ram, unsigned slot) { return ram[0x0485u + slot]; }
static inline uint8_t btdd_ent_pos_depth(const uint8_t *ram, unsigned slot) { return ram[0x0494u + slot]; }
static inline uint8_t btdd_ent_flags_a(const uint8_t *ram, unsigned slot) { return ram[0x04A3u + slot]; }
static inline uint8_t btdd_ent_flags_b(const uint8_t *ram, unsigned slot) { return ram[0x04B2u + slot]; }
static inline uint8_t btdd_ent_anim_id(const uint8_t *ram, unsigned slot) { return ram[0x04FDu + slot]; }
static inline uint8_t btdd_ent_anim_off(const uint8_t *ram, unsigned slot) { return ram[0x050Cu + slot]; }
static inline uint8_t btdd_ent_hp(const uint8_t *ram, unsigned slot) { return ram[0x051Bu + slot]; }
static inline uint8_t btdd_ent_grab(const uint8_t *ram, unsigned slot) { return ram[0x0539u + slot]; }
static inline uint8_t btdd_ent_knock(const uint8_t *ram, unsigned slot) { return ram[0x0548u + slot]; }
static inline uint8_t btdd_ent_move_dir(const uint8_t *ram, unsigned slot) { return ram[0x0557u + slot]; }
static inline uint8_t btdd_ent_speed(const uint8_t *ram, unsigned slot) { return ram[0x0566u + slot]; }
static inline uint8_t btdd_ent_state_575(const uint8_t *ram, unsigned slot) { return ram[0x0575u + slot]; }

/* ---- 4-Channel Stride-4 Dave Wise Audio VM ($0301-$03AF, X = ch * 4) ---- */

static inline unsigned btdd_audio_stride(unsigned ch) { return (ch & 3u) << 2; }

static inline uint8_t btdd_audio_active(const uint8_t *ram, unsigned ch) { return ram[0x0301u + btdd_audio_stride(ch)]; }
static inline uint8_t btdd_audio_timer(const uint8_t *ram, unsigned ch) { return ram[0x0302u + btdd_audio_stride(ch)]; }
static inline uint16_t btdd_audio_ptr(const uint8_t *ram, unsigned ch)
{
    unsigned o = btdd_audio_stride(ch);
    return (uint16_t)(ram[0x0303u + o] | ((uint16_t)ram[0x0304u + o] << 8));
}
static inline uint8_t btdd_audio_sfx_active(const uint8_t *ram, unsigned ch) { return ram[0x0311u + btdd_audio_stride(ch)]; }
static inline uint8_t btdd_audio_apu_ctrl(const uint8_t *ram, unsigned ch) { return ram[0x0321u + btdd_audio_stride(ch)]; }
static inline uint8_t btdd_audio_apu_sweep(const uint8_t *ram, unsigned ch) { return ram[0x0322u + btdd_audio_stride(ch)]; }
static inline uint8_t btdd_audio_apu_lo(const uint8_t *ram, unsigned ch) { return ram[0x0323u + btdd_audio_stride(ch)]; }
static inline uint8_t btdd_audio_apu_hi(const uint8_t *ram, unsigned ch) { return ram[0x0324u + btdd_audio_stride(ch)]; }
static inline uint8_t btdd_audio_vol(const uint8_t *ram, unsigned ch) { return ram[0x0352u + btdd_audio_stride(ch)]; }
static inline uint8_t btdd_audio_vib_depth(const uint8_t *ram, unsigned ch) { return ram[0x0361u + btdd_audio_stride(ch)]; }
static inline uint8_t btdd_audio_env_active(const uint8_t *ram, unsigned ch) { return ram[0x0393u + btdd_audio_stride(ch)]; }
static inline uint8_t btdd_audio_pitch_slide(const uint8_t *ram, unsigned ch) { return ram[0x03A1u + btdd_audio_stride(ch)]; }

/* ---- 6-Slot Cutscene / Screen Actor Table ($06DA-$0739, strictly SoA, NOT AoS!) ---- */

static inline uint8_t btdd_actor_type(const uint8_t *ram, unsigned slot) { return ram[0x06DAu + slot]; }
static inline uint8_t btdd_actor_x(const uint8_t *ram, unsigned slot) { return ram[0x06E6u + slot]; }
static inline uint8_t btdd_actor_y(const uint8_t *ram, unsigned slot) { return ram[0x06F2u + slot]; }
static inline uint8_t btdd_actor_script_id(const uint8_t *ram, unsigned slot) { return ram[0x06F8u + slot]; }
static inline uint8_t btdd_actor_param_6fe(const uint8_t *ram, unsigned slot) { return ram[0x06FEu + slot]; }
static inline uint8_t btdd_actor_state(const uint8_t *ram, unsigned slot) { return ram[0x0704u + slot]; }
static inline uint8_t btdd_actor_timer(const uint8_t *ram, unsigned slot) { return ram[0x070Au + slot]; }
static inline uint8_t btdd_actor_param_710(const uint8_t *ram, unsigned slot) { return ram[0x0710u + slot]; }
static inline uint8_t btdd_actor_anim_timer(const uint8_t *ram, unsigned slot) { return ram[0x0716u + slot]; }
static inline uint8_t btdd_actor_oam_attr(const uint8_t *ram, unsigned slot) { return ram[0x071Cu + slot]; }
static inline uint8_t btdd_actor_metasprite_id(const uint8_t *ram, unsigned slot) { return ram[0x0722u + slot]; }
static inline uint8_t btdd_actor_substate(const uint8_t *ram, unsigned slot) { return ram[0x0728u + slot]; }
static inline uint8_t btdd_actor_anim_step(const uint8_t *ram, unsigned slot) { return ram[0x072Eu + slot]; }
static inline uint8_t btdd_actor_anim_frame(const uint8_t *ram, unsigned slot) { return ram[0x0734u + slot]; }

#endif
