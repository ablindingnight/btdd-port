/* M15 Bank 3 native C routines (generated from verified M6 C; contains no ROM data). */
#include "m15_api.h"
#include "m15_ram.h"

#if defined(__clang__)
#pragma clang diagnostic ignored "-Wunused-variable"
#pragma clang diagnostic ignored "-Wunused-parameter"
#pragma clang diagnostic ignored "-Wunused-label"
#pragma clang diagnostic ignored "-Wunused-but-set-variable"
#pragma clang diagnostic ignored "-Wsign-compare"
#pragma clang diagnostic ignored "-Wuninitialized"
#pragma clang diagnostic ignored "-Wbitwise-op-parentheses"
#elif defined(__GNUC__)
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wunused-label"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wparentheses"
#pragma GCC diagnostic ignored "-Wtype-limits"
#elif defined(_MSC_VER)
#pragma warning(disable: 4100 4101 4102 4189 4244 4245 4310 4700 4701 4702)
#endif

/* Forward declarations for all routines in bank 3 */
void b3_clear_apu_status_and_write_silence(M6 *m);
void b3_clear_entity_active_flag_and_call_handler(M6 *m);
void b3_decode_huffman_next_symbol(M6 *m);
void b3_decode_huffman_text_string(M6 *m);
void b3_dispatch_b3_slot03_init_music_track(M6 *m);
void b3_dispatch_b3_slot09_pcm_drum_tick(M6 *m);
void b3_dispatch_b3_slot18_pcm_drum_play(M6 *m);
void b3_dispatch_b3_slot1b_pcm_drum_play(M6 *m);
void b3_dispatch_b3_slot1e_enemy_spawn(M6 *m);
void b3_dispatch_b3_slot21_enemy_spawn_mid(M6 *m);
void b3_dispatch_b3_slot2a_load_stage_ptr(M6 *m);
void b3_dispatch_b3_slot2d_starfield_coords(M6 *m);
void b3_dispatch_b3_slot30_silence_apu(M6 *m);
void b3_dispatch_b3_slot33_decode_huffman(M6 *m);
void b3_dispatch_b3_slot36_stage1_ship_spr(M6 *m);
void b3_dispatch_b3_slot39_sprite_buf_dec(M6 *m);
void b3_dispatch_b3_slot3c_entity_anim_data(M6 *m);
void b3_dispatch_b3_slot45_update_hud_tiles(M6 *m);
void b3_dispatch_b3_slot48_hud_tiles_mid1(M6 *m);
void b3_dispatch_b3_slot4b_hud_tiles_mid2(M6 *m);
void b3_dispatch_pcm_drum_playback(M6 *m);
void b3_dmc_sample_player_tick(M6 *m);
void b3_e_8d5a(M6 *m);
void b3_e_8d5b(M6 *m);
void b3_e_8f79(M6 *m);
void b3_e_8f85(M6 *m);
void b3_e_92c2(M6 *m);
void b3_e_92e4(M6 *m);
void b3_e_930e(M6 *m);
void b3_e_9372(M6 *m);
void b3_e_9382(M6 *m);
void b3_e_93a6(M6 *m);
void b3_e_cfdd(M6 *m);
void b3_e_cfe1(M6 *m);
void b3_e_d0ed(M6 *m);
void b3_e_d164(M6 *m);
void b3_find_free_enemy_slot_b3(M6 *m);
void b3_generate_starfield_oam_coords(M6 *m);
void b3_init_entity_state_and_load_attack_id(M6 *m);
void b3_init_music_track(M6 *m);
void b3_load_entity_animation_data(M6 *m);
void b3_load_entity_collision_and_attack_data(M6 *m);
void b3_load_entity_data_from_rom_table(M6 *m);
void b3_load_entity_pointer_and_process_level_load(M6 *m);
void b3_load_entity_z_x_from_table(M6 *m);
void b3_load_ptr_3d_table_entry(M6 *m);
void b3_load_stage1_ship_entity_sprite_data(M6 *m);
void b3_load_stage_entity_z_and_x_from_table(M6 *m);
void b3_load_stage_pointer_and_process_level_load_step(M6 *m);
void b3_load_stage_table_entry(M6 *m);
void b3_loc_93b8(M6 *m);
void b3_music_clear_slide_and_update(M6 *m);
void b3_music_load_instrument_and_volume(M6 *m);
void b3_music_op_add_channel_transpose(M6 *m);
void b3_music_op_add_global_transpose(M6 *m);
void b3_music_op_call_subroutine(M6 *m);
void b3_music_op_clear_note_len(M6 *m);
void b3_music_op_clear_pitch_bend(M6 *m);
void b3_music_op_env_off(M6 *m);
void b3_music_op_env_preset(M6 *m);
void b3_music_op_jump(M6 *m);
void b3_music_op_load_env_loop_params(M6 *m);
void b3_music_op_loop_end(M6 *m);
void b3_music_op_set_all_ch_transpose(M6 *m);
void b3_music_op_set_envelope_param(M6 *m);
void b3_music_op_set_global_transpose(M6 *m);
void b3_music_op_set_note_len(M6 *m);
void b3_music_op_set_regs(M6 *m);
void b3_music_op_slide_down(M6 *m);
void b3_music_op_slide_up(M6 *m);
void b3_music_op_stop_channel(M6 *m);
void b3_music_op_toggle_channel_mute_or_env(M6 *m);
void b3_music_op_trigger_pcm_drum_1(M6 *m);
void b3_music_op_trigger_pcm_drum_2(M6 *m);
void b3_music_op_trigger_pcm_drum_3(M6 *m);
void b3_music_op_trigger_pcm_drum_4(M6 *m);
void b3_music_op_trigger_pcm_drum_5(M6 *m);
void b3_music_op_vibrato_off(M6 *m);
void b3_music_op_vibrato_on(M6 *m);
void b3_music_read_vibrato_params(M6 *m);
void b3_music_set_channel_volume(M6 *m);
void b3_music_tick_pitch_slide(M6 *m);
void b3_music_update_pitch_and_env(M6 *m);
void b3_music_write_channel_regs(M6 *m);
void b3_music_write_regs_branch_or_rts(M6 *m);
void b3_pcm_sample_out_indirect(M6 *m);
void b3_play_pcm_drum_by_id(M6 *m);
void b3_process_entity_data(M6 *m);
void b3_queue_sfx_ch0(M6 *m);
void b3_queue_sfx_ch1(M6 *m);
void b3_queue_sfx_ch2(M6 *m);
void b3_queue_sfx_ch3(M6 *m);
void b3_queue_sfx_channel(M6 *m);
void b3_read_3byte_stage_spawn_record(M6 *m);
void b3_read_spawn_record_and_select_bank(M6 *m);
void b3_run_sound_init_and_return_bank0(M6 *m);
void b3_set_pcm_drum_handler_ptr_4b(M6 *m);
void b3_sfx_op_clear_id_bit0(M6 *m);
void b3_sfx_write_channel_regs(M6 *m);
void b3_sound_driver_tick(M6 *m);
void b3_sound_driver_tick_entry(M6 *m);
void b3_sub_8009(M6 *m);
void b3_sub_8018(M6 *m);
void b3_sub_801b(M6 *m);
void b3_sub_896b(M6 *m);
void b3_sub_8977(M6 *m);
void b3_sub_899a(M6 *m);
void b3_sub_8cc8(M6 *m);
void b3_sub_8d58(M6 *m);
void b3_sub_910f(M6 *m);
void b3_sub_9180(M6 *m);
void b3_sub_9217(M6 *m);
void b3_sub_92b8(M6 *m);
void b3_sub_92e1(M6 *m);
void b3_sub_b320(M6 *m);
void b3_sub_b3bb(M6 *m);
void b3_sub_b41f(M6 *m);
void b3_sub_b50a(M6 *m);
void b3_sub_b57e(M6 *m);
void b3_sub_c63c(M6 *m);
void b3_sub_cfa7(M6 *m);
void b3_sub_d063(M6 *m);
void b3_sub_d073(M6 *m);
void b3_sub_d73f(M6 *m);
void b3_tick_sound_driver_and_restore_bank(M6 *m);
void b3_update_entity_flag_and_subtract_attack_id(M6 *m);
void b3_update_entity_sprite_buffer_and_decrement_y(M6 *m);
void b3_update_hud_score_and_lives_tiles(M6 *m);
void b3_update_music_stream(M6 *m);
void b3_update_rng_state_with_player1_vel_y(M6 *m);
void b3_update_stage2_ship_entity_fields_from_table(M6 *m);
void b3_update_vram_tile_data(M6 *m);

void b3_e_8d5a(M6 *m) { m6_call(m, 0x8D5Au); }
void b3_e_8d5b(M6 *m) { m6_call(m, 0x8D5Bu); }
void b3_e_8f79(M6 *m) { m6_call(m, 0x8F79u); }
void b3_e_8f85(M6 *m) { m6_call(m, 0x8F85u); }
void b3_e_92c2(M6 *m) { m6_call(m, 0x92C2u); }
void b3_e_92e4(M6 *m) { m6_call(m, 0x92E4u); }
void b3_e_930e(M6 *m) { m6_call(m, 0x930Eu); }
void b3_e_9372(M6 *m) { m6_call(m, 0x9372u); }
void b3_e_9382(M6 *m) { m6_call(m, 0x9382u); }
void b3_e_93a6(M6 *m) { m6_call(m, 0x93A6u); }
void b3_e_cfdd(M6 *m) { m6_call(m, 0xCFDDu); }
void b3_e_cfe1(M6 *m) { m6_call(m, 0xCFE1u); }
void b3_e_d0ed(M6 *m) { m6_call(m, 0xD0EDu); }
void b3_e_d164(M6 *m) { m6_call(m, 0xD164u); }
void b3_loc_93b8(M6 *m) { b3_music_op_trigger_pcm_drum_4(m); }
void b3_sub_899a(M6 *m) { b3_set_pcm_drum_handler_ptr_4b(m); }
void b3_sub_8cc8(M6 *m) { b3_sound_driver_tick(m); }
void b3_sub_8d58(M6 *m) { b3_load_entity_pointer_and_process_level_load(m); }
void b3_sub_910f(M6 *m) { b3_music_set_channel_volume(m); }
void b3_sub_9180(M6 *m) { b3_load_stage_table_entry(m); }
void b3_sub_9217(M6 *m) { b3_music_read_vibrato_params(m); }
void b3_sub_92b8(M6 *m) { b3_clear_entity_active_flag_and_call_handler(m); }
void b3_sub_92e1(M6 *m) { b3_music_op_env_preset(m); }
void b3_sub_b320(M6 *m) { b3_load_entity_animation_data(m); }
void b3_sub_b3bb(M6 *m) { b3_update_entity_sprite_buffer_and_decrement_y(m); }
void b3_sub_b41f(M6 *m) { b3_load_stage1_ship_entity_sprite_data(m); }
void b3_sub_b50a(M6 *m) { b3_decode_huffman_text_string(m); }
void b3_sub_b57e(M6 *m) { b3_decode_huffman_next_symbol(m); }
void b3_sub_c63c(M6 *m) { b3_generate_starfield_oam_coords(m); }
void b3_sub_cfa7(M6 *m) { b3_update_hud_score_and_lives_tiles(m); }
void b3_sub_d063(M6 *m) { b3_clear_apu_status_and_write_silence(m); }
void b3_sub_d073(M6 *m) { b3_load_stage_pointer_and_process_level_load_step(m); }
void b3_sub_d73f(M6 *m) { b3_read_3byte_stage_spawn_record(m); }

/* sub_8003 (bank 3 $8003-$8005) */
void b3_dispatch_b3_slot03_init_music_track(M6 *m)
{
    b3_init_music_track(m);
}

/* sub_801e (bank 3 $801E-$8020) */
void b3_dispatch_b3_slot1e_enemy_spawn(M6 *m) {
    b3_e_d0ed(m);
}

/* sub_8021 (bank 3 $8021-$8023) */
void b3_dispatch_b3_slot21_enemy_spawn_mid(M6 *m)
{
    b3_e_d164(m);
}

/* sub_802a (bank 3 $802A-$802C) */
void b3_dispatch_b3_slot2a_load_stage_ptr(M6 *m) {
    b3_sub_d073(m);
    return;
}

/* sub_802d (bank 3 $802D-$802F) */
void b3_dispatch_b3_slot2d_starfield_coords(M6 *m) {
    b3_sub_c63c(m);
    return;
}

/* sub_8030 (bank 3 $8030-$8032) */
void b3_dispatch_b3_slot30_silence_apu(M6 *m) {
    b3_sub_d063(m);
    return;
}

/* sub_8033 (bank 3 $8033-$8035) */
void b3_dispatch_b3_slot33_decode_huffman(M6 *m) {
    // Tail jump to sub_b50a
    b3_sub_b50a(m);
    return;
}

/* sub_8036 (bank 3 $8036-$8038) */
void b3_dispatch_b3_slot36_stage1_ship_spr(M6 *m) {
    // Tail jump to the main handler at $B41F
    b3_sub_b41f(m);
    return;
}

/* sub_8039 (bank 3 $8039-$803B) */
void b3_dispatch_b3_slot39_sprite_buf_dec(M6 *m) {
    b3_sub_b3bb(m);
    return;
}

/* sub_803c (bank 3 $803C-$803E) */
void b3_dispatch_b3_slot3c_entity_anim_data(M6 *m) {
    // Tail jump to sub_b320
    b3_sub_b320(m);
    return;
}

/* sub_8045 (bank 3 $8045-$8047) */
void b3_dispatch_b3_slot45_update_hud_tiles(M6 *m) {
    // Tail jump to sub_cfa7
    b3_sub_cfa7(m);
    return;
}

/* sub_8048 (bank 3 $8048-$804A) */
void b3_dispatch_b3_slot48_hud_tiles_mid1(M6 *m) {
    b3_e_cfdd(m);
}

/* sub_804b (bank 3 $804B-$804D) */
void b3_dispatch_b3_slot4b_hud_tiles_mid2(M6 *m) {
    // Direct jump to the implementation at $CFE1
    b3_e_cfe1(m);
    return;
}

#undef ptr_lo
/* update_vram_tile_data (bank 3 $8920-$8961) */
void b3_update_vram_tile_data(M6 *m) {
    m->a = 0x08;
    RAM(zp_temp_1b) = 0x08;

    while (RAM(zp_temp_1b) != 0) {
        // Fetch pointer to tile data from ROM tables
        uint8_t ptr_lo = bus_read(m, 0x86AF + m->x);
        uint8_t ptr_hi = bus_read(m, 0x877F + m->x);
        RAM(ptr_06) = ptr_lo;
        RAM(pointer_pair_06_hi) = ptr_hi;
        uint16_t tile_ptr = (ptr_hi << 8) | ptr_lo;

        // Set PPU address to the target VRAM location
        uint8_t vram_addr_byte = bus_read(m, 0x884F + m->x);
        bus_write(m, 0x2006, vram_addr_byte & 0x0F);
        bus_write(m, 0x2006, vram_addr_byte & 0xF0);

        // Transfer 16 bytes of tile data to PPU
        for (uint8_t i = 0; i < 16; i++) {
            bus_write(m, 0x2007, bus_read(m, tile_ptr + i));
        }

        // Update loop counters
        m->y = 16;
        m->x++;
        RAM(zp_temp_1b)--;
    }
}
#define ptr_lo 0x00AEu

/* sub_899a (bank 3 $899A-$89A5) */
void b3_set_pcm_drum_handler_ptr_4b(M6 *m) {
    // Clear carry flag
    m->c = 0;

    // Add 0xA9 to accumulator
    uint8_t val = m->a + 0xA9;
    m->c = ((uint16_t)m->a + 0xA9 > 0xFF) ? 1 : 0;
    m->a = val;
    RAM(unknown_004b) = m->a;

    // Load 0x89 into accumulator
    m->a = 0x89;

    // Add carry to accumulator
    val = m->a + m->c;
    m->c = ((uint16_t)m->a + m->c > 0xFF) ? 1 : 0;
    m->a = val;
    RAM(unknown_004c) = m->a;
}

/* sub_89a6 (bank 3 $89A6-$89A8) */
void b3_pcm_sample_out_indirect(M6 *m) {
    // Indirect jump to the 16-bit address stored at $004B/$004C
    uint16_t target = RAM(unknown_004b) | ((uint16_t)RAM(unknown_004b + 1) << 8);
    jump_to(m, target);
    return;
}

/* dmc_sample_player_tick (bank 3 $89A9-$89D0) */
void b3_dmc_sample_player_tick(M6 *m)
{
    uint8_t a = m->a, x, z = 0, n = 0;
    a >>= 1;
    a >>= 1;
    a >>= 1;
    bus_write(m, 0x4011, a);
    x = RAM(unknown_0045);
    do {
        x--;
    } while (x != 0);
    RAM(unknown_002f)++;
    a = RAM(unknown_0059);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (n) {
        m->a = a; m->x = x;
        return;
    }
    if (z) {
        a = RAM(unknown_0057);
        a &= bus_read(m, 0x2002);
        if (a == 0) {
            m->a = a; m->x = x;
            return;
        }
        a = 0x80;
        bus_write(m, 0x2000, a);
        a &= 0x7F;
        RAM(tmp_09) = a;
        RAM(unknown_0057) = x;
    }
    RAM(unknown_0059)--;
    m->a = a; m->x = x;
}

/* update_rng_state_with_player1_vel_y (bank 3 $8C4A-$8C5D) */
void b3_update_rng_state_with_player1_vel_y(M6 *m) {
    uint8_t a = m->a;
    uint8_t c = m->c;

    // Mix RNG state with unknown_002f
    a = RAM(rng_state) ^ RAM(unknown_002f);

    // Add player1_vel_y with carry
    uint16_t sum = (uint16_t)a + RAM(player1_vel_y) + c;
    a = (uint8_t)sum;
    c = (sum > 0xFF);

    // Save intermediate result
    RAM(unknown_002d) = a;

    // Rotate player1_vel_y left through carry
    a = RAM(player1_vel_y);
    uint8_t rol_carry = c;
    c = (a >> 7) & 1;
    a = (a << 1) | rol_carry;

    // Subtract unknown_002f with borrow
    uint8_t sub_val = RAM(unknown_002f);
    uint8_t borrow = 1 - c;
    c = (a >= (sub_val + borrow));
    a = (uint8_t)(a - sub_val - borrow);

    // Store modified velocity back
    RAM(player1_vel_y) = a;

    // Finalize RNG state
    a ^= RAM(unknown_002d);
    RAM(rng_state) = a;

    m->a = a;
    m->c = c;
}

/* loc_8eee (bank 3 $8EEE-$8F54) */
void b3_queue_sfx_channel(M6 *m)
{
    uint8_t a, x, y = m->y, c = 0, z = 0, n = 0, v = m->v, tmp;
    uint16_t ea;
    unsigned sum;
    uint8_t stk[16];
    int sp = 0;
    x = 0x00;
    if (x != 0) {
        x = 0x04;
        if (x != 0)
            goto L_8EFC;
        x = 0x08;
        if (x != 0)
            goto L_8EFC;
        x = 0x0C;
    }
L_8EFC:
    a = RAM(tmp_3f);
    tmp = RAM(unknown_0311 + x);
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        (void)m;
        return;
    }
    stk[sp++] = a;
    a &= 0xFE;
    y = a;
    RAM(unknown_0311 + x) = 0x00;
    a = RAM(tmp_1d);
    stk[sp++] = a;
    a = RAM(tmp_1e);
    stk[sp++] = a;
    if (((0x4D + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x9400 | ((0x4D + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x944D + y));
    RAM(tmp_1d) = a;
    if (((0x4E + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x9400 | ((0x4E + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x944E + y));
    RAM(tmp_1e) = a;
    y = 0x00;
    a = y;
    RAM(unknown_0361 + x) = a;
    ea = (uint16_t)((RAM(tmp_1d) | ((uint16_t)RAM(tmp_1e) << 8)) + y);
    if ((ea >> 8) != RAM(tmp_1e)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(tmp_1e) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    a &= 0x0F;
    RAM(unknown_0312 + x) = a;
    ea = (uint16_t)((RAM(tmp_1d) | ((uint16_t)RAM(tmp_1e) << 8)) + y);
    if ((ea >> 8) != RAM(tmp_1e)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(tmp_1e) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    a &= 0xF0;
    RAM(unknown_0323 + 14 + x) = a;
    y++;
    ea = (uint16_t)((RAM(tmp_1d) | ((uint16_t)RAM(tmp_1e) << 8)) + y);
    if ((ea >> 8) != RAM(tmp_1e)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(tmp_1e) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    RAM(sfx_apu_sweep + x) = a;
    y++;
    ea = (uint16_t)((RAM(tmp_1d) | ((uint16_t)RAM(tmp_1e) << 8)) + y);
    if ((ea >> 8) != RAM(tmp_1e)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(tmp_1e) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    RAM(sfx_apu_hi + x) = a;
    a = y;
    c = 1;
    tmp = RAM(tmp_1d);
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(unknown_0312 + 1 + x) = a;
    a = RAM(tmp_1e);
    tmp = 0x00;
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    RAM(unknown_0312 + 2 + x) = a;
    a = stk[--sp];
    RAM(tmp_1e) = a;
    a = stk[--sp];
    RAM(tmp_1d) = a;
    a = stk[--sp];
    RAM(unknown_0311 + x) = a;
    m->a = a; m->x = x; m->y = y;
}

/* sub_909a (bank 3 $909A-$90A1) */
void b3_music_op_stop_channel(M6 *m) {
    // Clear the accumulator
    m->a = 0;
    // Store it at $0301 + X
    RAM(unknown_0301 + m->x) = m->a;
    // Jump to the target routine
    b3_e_8f85(m);
}

/* sub_90a2 (bank 3 $90A2-$90AD) */
void b3_sfx_op_clear_id_bit0(M6 *m) {
    // Fetch byte from $0311 + X, clear its least significant bit, and write it back
    uint8_t val = RAM(unknown_0311 + m->x);
    m->a = val & 0xFE;
    RAM(unknown_0311 + m->x) = m->a;

    // Increment Y register (wraps at 256)
    m->y++;

    // Transfer control to the shared routine at $8F79
    b3_e_8f79(m);
}

/* sub_90ae (bank 3 $90AE-$90B5) */
void b3_music_op_clear_note_len(M6 *m) {
    m->a = 0;
    RAM(unknown_0351 + m->x) = m->a;
    b3_e_8d5a(m);
}

/* sub_90b6 (bank 3 $90B6-$90BE) */
void b3_music_op_set_note_len(M6 *m) {
    m->y++;

    // Load the 16-bit pointer from zero page and read the byte at offset Y
    uint16_t ptr = RAM(ptr_3d) | ((uint16_t)RAM(ptr_3d + 1) << 8);
    m->a = bus_read(m, ptr + m->y);

    // Store the read byte into the array at unknown_0351 indexed by X
    RAM(unknown_0351 + m->x) = m->a;

    // Jump to the target routine
    b3_e_8d5a(m);
}

/* sub_90bf (bank 3 $90BF-$90D8) */
void b3_music_op_set_regs(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, z = 0, n = 0;
    uint16_t ea;
    y++;
    ea = (uint16_t)((RAM(ptr_3d) | ((uint16_t)RAM(unknown_003e) << 8)) + y);
    if ((ea >> 8) != RAM(unknown_003e)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(unknown_003e) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    RAM(music_apu_ctrl + x) = a;
    a &= 0x1F;
    m->a = a;
    b3_sub_910f(m);
    y++;
    ea = (uint16_t)((RAM(ptr_3d) | ((uint16_t)RAM(unknown_003e) << 8)) + y);
    if ((ea >> 8) != RAM(unknown_003e)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(unknown_003e) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    RAM(ent_state_0322 + x) = a;
    y++;
    ea = (uint16_t)((RAM(ptr_3d) | ((uint16_t)RAM(unknown_003e) << 8)) + y);
    if ((ea >> 8) != RAM(unknown_003e)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(unknown_003e) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(unknown_0324 + x) = a;
    m->a = a; m->y = y; m->z = z; m->n = n;
    jump_to(m, 0x8D5A);
}

/* init_entity_state_and_load_attack_id (bank 3 $90D9-$90F8) */
void b3_init_entity_state_and_load_attack_id(M6 *m) {
    // Set initial state byte and call helper
    m->a = 0x1F;
    RAM(music_apu_ctrl + m->x) = m->a;
    b3_sub_910f(m);

    // Update entity state
    m->a = 0x43;
    RAM(ent_state_0322 + m->x) = m->a;

    // Read from indirect pointer and save Y register
    uint16_t ptr = RAM(ptr_3d) | ((uint16_t)RAM(ptr_3d + 1) << 8);
    m->a = bus_read(m, ptr + m->y);
    uint8_t saved_y = m->y;

    // Calculate index, fetch ROM table, and store result
    m->y = (uint8_t)(m->a - 0x44);
    m->a = bus_read(m, 0x9120 + m->y);
    RAM(unknown_0324 + m->x) = m->a;

    // Restore Y and jump to handler
    m->y = saved_y;
    b3_e_8d5a(m);
    return;
}

/* loc_90f9 (bank 3 $90F9-$910E) */
void b3_music_load_instrument_and_volume(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, z = 0, n = 0;
    uint16_t ea;
    uint8_t stk[16];
    int sp = 0;
    ea = (uint16_t)((RAM(ptr_3d) | ((uint16_t)RAM(unknown_003e) << 8)) + y);
    if ((ea >> 8) != RAM(unknown_003e)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(unknown_003e) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    stk[sp++] = a;
    y++;
    ea = (uint16_t)((RAM(ptr_3d) | ((uint16_t)RAM(unknown_003e) << 8)) + y);
    if ((ea >> 8) != RAM(unknown_003e)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(unknown_003e) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    RAM(music_apu_ctrl + x) = a;
    a &= 0x1F;
    m->a = a;
    b3_sub_910f(m);
    RAM(ent_state_0322 + x) = 0x43;
    a = stk[--sp];
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->y = y; m->z = z; m->n = n;
        jump_to(m, 0x90E8);
        return;
    }
    m->a = a; m->y = y;
    b3_sub_910f(m);
}

/* sub_910f (bank 3 $910F-$911F) */
void b3_music_set_channel_volume(M6 *m)
{
    uint8_t a = m->a, x = m->x;
    RAM(unknown_0352 + x) = a;
    a = RAM(unknown_0371 + x);
    if ((a & 0x80) == 0) {
        m->a = a;
        return;
    }
    a = RAM(unknown_0352 + x);
    a |= 0x80;
    RAM(unknown_0371 + x) = a;
    m->a = a;
}

/* sub_912f (bank 3 $912F-$913F) */
void b3_music_op_jump(M6 *m) {
    // Load the 16-bit pointer from zero page ($003D/$003E)
    uint16_t ptr = RAM(ptr_3d) | ((uint16_t)RAM(unknown_003e) << 8);

    // Increment Y and read the first byte from the pointer
    m->y++;
    uint8_t first_byte = bus_read(m, ptr + m->y);
    RAM(tmp_3f) = first_byte;

    // Increment Y again and read the second byte
    m->y++;
    uint8_t second_byte = bus_read(m, ptr + m->y);
    RAM(unknown_003e) = second_byte;

    // Update accumulator and the low byte of the pointer
    m->a = first_byte;
    RAM(ptr_3d) = m->a;

    // Tail jump to the next routine
    b3_sub_8d58(m); return;
}

/* load_entity_data_from_rom_table (bank 3 $9140-$917F) */
void b3_load_entity_data_from_rom_table(M6 *m) {
    uint8_t state_counter = RAM(ent_state_counter + m->x);
    m->a = state_counter;

    if ((state_counter & 0x80) == 0) {
        uint8_t y_save = m->y;
        RAM(unknown_03b1) = y_save;

        uint8_t rom_val = bus_read(m, (0x9D7C + m->x) & 0xFFFF);
        state_counter += rom_val;
        m->a = state_counter;

        m->y = state_counter;

        RAM(ent_state_index + m->y) = RAM(ent_state_0343 + m->x);
        RAM(ent_state_index + m->y + 1) = RAM(unknown_0341 + m->x);
        RAM(ent_state_index + m->y + 2) = RAM(unknown_0342 + m->x);

        m->y = y_save;
        state_counter = RAM(ent_state_counter + m->x);
        m->a = state_counter;
    }

    state_counter += 3;
    m->a = state_counter;
    RAM(ent_state_counter + m->x) = state_counter;

    m->y++;

    uint16_t ptr = RAM(ptr_3d) | ((uint16_t)RAM(unknown_003e) << 8);
    uint8_t read_val = bus_read(m, (ptr + m->y) & 0xFFFF);
    m->a = read_val;
    RAM(ent_state_0343 + m->x) = read_val;

    m->y++;

    uint16_t addr_sum = (uint16_t)m->y + RAM(ptr_3d);
    uint8_t low_byte = (uint8_t)addr_sum;
    uint8_t carry = (addr_sum > 0xFF);
    m->a = low_byte;
    RAM(unknown_0341 + m->x) = low_byte;

    uint8_t high_byte = (uint8_t)(RAM(unknown_003e) + carry);
    m->a = high_byte;
    RAM(unknown_0342 + m->x) = high_byte;

    b3_sub_9180(m); return;
}

/* load_stage_table_entry (bank 3 $9180-$918F) */
void b3_load_stage_table_entry(M6 *m) {
    // Load 16-bit pointer from zero page ($3D low, $3E high)
    uint16_t ptr = RAM(ptr_3d) | ((uint16_t)RAM(unknown_003e) << 8);

    // Read byte at ptr + y, save to tmp_3f
    uint8_t val1 = bus_read(m, ptr + m->y);
    RAM(tmp_3f) = val1;

    // Increment y (wraps at 255)
    m->y++;

    // Read byte at ptr + y, save to unknown_003e
    uint8_t val2 = bus_read(m, ptr + m->y);
    RAM(unknown_003e) = val2;

    // Restore first value to a, save to ptr_3d
    m->a = RAM(tmp_3f);
    RAM(ptr_3d) = m->a;

    // Call subroutine and return
    b3_sub_8d58(m);
    return;
}

/* sub_9190 (bank 3 $9190-$91D6) */
void b3_music_op_loop_end(M6 *m)
{
    uint8_t a, x = m->x, y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    tmp = (uint8_t)(RAM(ent_state_0343 + x) - 1);
    RAM(ent_state_0343 + x) = tmp;
    z = (tmp == 0);
    if (!z) {
        RAM(ptr_3d) = RAM(unknown_0341 + x);
        a = RAM(unknown_0342 + x);
        RAM(unknown_003e) = a;
        y = 0x00;
        m->a = a; m->y = y; m->c = c; m->v = v;
        b3_load_stage_table_entry(m);
        return;
    }
    RAM(ptr_3d) = RAM(unknown_0341 + x);
    RAM(unknown_003e) = RAM(unknown_0342 + x);
    c = 0;
    a = RAM(ent_state_counter + x);
    if (a != 0) {
        if (((0x7C + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x9D00 | ((0x7C + x) & 0xFF)));
        tmp = bus_read(m, (uint16_t)(0x9D7C + x));
        sum = (unsigned)a + tmp + c;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        y = a;
        RAM(ent_state_0343 + x) = RAM(ent_title_screen_state + 14 + y);
        RAM(unknown_0341 + x) = RAM(unknown_05fe + y);
        RAM(unknown_0342 + x) = RAM(ent_title_screen_counter + y);
        a = RAM(ent_state_counter + x);
    }
    tmp = 0x02;
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ent_state_counter + x) = a;
    y = 0x02;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    jump_to(m, 0x8D5B);
}

/* sub_91d7 (bank 3 $91D7-$91F5) */
void b3_music_op_call_subroutine(M6 *m) {
    uint8_t ptr_low = RAM(ptr_3d);
    uint8_t ptr_high = RAM(unknown_003e);
    uint8_t y = m->y;

    y++; // iny
    uint8_t a = y; // tya

    uint8_t c = 0; // clc

    // adc ptr_3d
    uint16_t sum = (uint16_t)a + ptr_low + c;
    a = (uint8_t)sum;
    c = (sum >> 8) & 1;
    RAM(unknown_03a4 + m->x) = a;

    // lda $3E
    a = ptr_high;
    // adc #$00
    sum = (uint16_t)a + c;
    a = (uint8_t)sum;
    c = (sum >> 8) & 1;
    RAM(unknown_03a3 + m->x) = a;

    // lda (ptr_3d),y  (y is initial + 1)
    uint16_t addr = (uint16_t)(ptr_low + y) + ((uint16_t)ptr_high << 8);
    a = bus_read(m, addr);
    RAM(tmp_3f) = a;

    y++; // iny
    // lda (ptr_3d),y  (y is initial + 2)
    addr = (uint16_t)(ptr_low + y) + ((uint16_t)ptr_high << 8);
    a = bus_read(m, addr);
    RAM(unknown_003e) = a;

    a = RAM(tmp_3f); // lda $3F
    RAM(ptr_3d) = a; // sta ptr_3d

    m->y = y;
    m->a = a;
    b3_sub_8d58(m);
    return;
}

/* load_stage_entity_z_and_x_from_table (bank 3 $91F6-$9204) */
void b3_load_stage_entity_z_and_x_from_table(M6 *m) {
    // Load byte from unknown_03a3 indexed by X, store in A and unknown_003e
    uint8_t val = RAM(unknown_03a3 + m->x);
    m->a = val;
    RAM(unknown_003e) = val;

    // Load byte from unknown_03a4 indexed by X, store in A and ptr_3d
    val = RAM(unknown_03a4 + m->x);
    m->a = val;
    RAM(ptr_3d) = val;

    // Set Y to 2 and call the subroutine
    m->y = 2;
    b3_e_8d5b(m);
}

/* sub_9205 (bank 3 $9205-$9210) */
void b3_music_op_set_envelope_param(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v;
    uint16_t ea;
    m->y = y; m->c = c; m->v = v;
    b3_sub_9217(m);
    y = m->y; c = m->c; v = m->v;
    y++;
    ea = (uint16_t)((RAM(ptr_3d) | ((uint16_t)RAM(unknown_003e) << 8)) + y);
    if ((ea >> 8) != RAM(unknown_003e)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(unknown_003e) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(unknown_0364 + x) = a;
    m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    jump_to(m, 0x8D5A);
}

/* sub_9211 (bank 3 $9211-$9216) */
void b3_music_op_vibrato_on(M6 *m) {
    b3_sub_9217(m);
    b3_e_8d5a(m); return;
}

/* sub_9217 (bank 3 $9217-$9238) */
void b3_music_read_vibrato_params(M6 *m) {
    uint16_t ptr = RAM(ptr_3d) | ((uint16_t)RAM(ptr_3d + 1) << 8);
    uint8_t x = m->x;
    uint8_t y = m->y;

    y++;
    uint8_t val = bus_read(m, ptr + y);
    RAM(unknown_0361 + x) = val;

    val >>= 1;
    RAM(unknown_0362 + x) = val;

    y++;
    val = bus_read(m, ptr + y);
    val += 1;
    RAM(unknown_0363 + x) = val;
    RAM(unknown_0364 + x) = val;

    y++;
    val = bus_read(m, ptr + y);
    val -= 1;
    val ^= 0xFF;
    RAM(unknown_0344 + x) = val;

    m->y = y;
}

/* sub_9239 (bank 3 $9239-$9240) */
void b3_music_op_vibrato_off(M6 *m) {
    m->a = 0;
    RAM(unknown_0361 + m->x) = m->a;
    b3_e_8d5a(m);
}

/* sub_9241 (bank 3 $9241-$9246) */
void b3_music_op_slide_up(M6 *m)
{
    uint8_t a = m->a, y = m->y, c = m->c, z = m->z, n = m->n, v = m->v;
    m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b3_load_entity_collision_and_attack_data(m);
    a = m->a; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    jump_to(m, 0x924F);
}

/* sub_9247 (bank 3 $9247-$925A) */
void b3_music_op_slide_down(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = 0, tmp;
    uint16_t ea;
    unsigned sum;
    m->a = a; m->y = y;
    b3_load_entity_collision_and_attack_data(m);
    a = m->a; y = m->y;
    tmp = 0x01;
    sum = (unsigned)a - tmp;
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    a ^= 0xFF;
    RAM(unknown_0383 + x) = a;
    y++;
    ea = (uint16_t)((RAM(ptr_3d) | ((uint16_t)RAM(unknown_003e) << 8)) + y);
    if ((ea >> 8) != RAM(unknown_003e)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(unknown_003e) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(unknown_0384 + x) = a;
    m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    jump_to(m, 0x8D5A);
}

/* load_entity_collision_and_attack_data (bank 3 $925B-$9276) */
void b3_load_entity_collision_and_attack_data(M6 *m) {
    // Reconstruct the 16-bit pointer from zero-page $003D/$003E
    uint16_t ptr = RAM(ptr_3d) | ((uint16_t)RAM(ptr_3d + 1) << 8);

    m->y++;
    uint8_t byte0 = bus_read(m, ptr + m->y);
    RAM(unknown_0382 + m->x) = byte0;

    m->y++;
    uint8_t byte1 = bus_read(m, ptr + m->y);
    m->a = byte1 + 1; // 8-bit wraparound matches 6502 ADC #$01
    RAM(unknown_03a1 + m->x) = m->a;
    RAM(unknown_0374 + m->x) = m->a;

    m->y++;
    uint8_t byte2 = bus_read(m, ptr + m->y);
    RAM(0x0381 + m->x) = byte2;

    m->y++;
    m->a = bus_read(m, ptr + m->y);
}

/* sub_9277 (bank 3 $9277-$929E) */
void b3_music_op_toggle_channel_mute_or_env(M6 *m) {
    uint8_t x = m->x;
    uint8_t a = RAM(unknown_03a3 + x) ^ 0x80;

    m->a = a;
    m->n = (a & 0x80) ? 1 : 0;
    m->z = (a == 0) ? 1 : 0;

    if (a & 0x80) {
        /* Original bit 7 was clear: set it and continue. */
        RAM(unknown_03a3 + x) = a;
        b3_e_8d5a(m);
        return;
    }

    /* Original bit 7 was set: clear it, toggle unknown_03a4, deactivate. */
    RAM(unknown_03a3 + x) = a;
    a ^= RAM(unknown_03a4 + x);

    m->a = a;
    m->n = (a & 0x80) ? 1 : 0;
    m->z = (a == 0) ? 1 : 0;
    RAM(unknown_03a4 + x) = a;

    b3_sub_910f(m);

    m->a = 0;
    m->n = 0;
    m->z = 1;
    RAM(ent_player_active + m->x) = 0;

    b3_e_8d5a(m);
}

/* loc_929f (bank 3 $929F-$92B7) */
void b3_music_op_load_env_loop_params(M6 *m) {
    uint16_t ptr = RAM(ptr_3d) | ((uint16_t)RAM(unknown_003e) << 8);
    
    m->y++;
    m->z = (m->y == 0);
    uint8_t v0 = bus_read(m, (uint16_t)(ptr + m->y));
    
    m->y++;
    m->z = (m->y == 0);
    uint8_t v1 = bus_read(m, (uint16_t)(ptr + m->y));
    
    m->a = v0 ^ v1;
    m->z = (m->a == 0);
    m->n = (m->a & 0x80) != 0;
    RAM(unknown_03a3 + m->x) = m->a;
    
    uint8_t v2 = bus_read(m, (uint16_t)(ptr + m->y));
    m->a = v2 | 0x10;
    m->z = (m->a == 0);
    m->n = (m->a & 0x80) != 0;
    RAM(unknown_03a4 + m->x) = m->a;
    
    m->a = 0;
    m->z = 1;
    m->n = 0;
    RAM(ent_player_active + m->x) = m->a;
    
    uint8_t v3 = bus_read(m, (uint16_t)(ptr + m->y));
    m->a = v3;
    m->z = (m->a == 0);
    m->n = (m->a & 0x80) != 0;
    
    if ((m->a & 0x80) == 0) {
        b3_e_92c2(m);
    } else {
        b3_sub_92b8(m);
    }
}

/* clear_entity_active_flag_and_call_handler (bank 3 $92B8-$92C9) */
void b3_clear_entity_active_flag_and_call_handler(M6 *m) {
    // Clear the active flag for the current player
    m->a = 0;
    RAM(ent_player_active + m->x) = m->a;

    // Load value from the pointer table at offset Y
    uint16_t ptr = RAM(ptr_3d) | ((uint16_t)RAM(ptr_3d + 1) << 8);
    m->a = bus_read(m, ptr + m->y);

    // Subtract 0x34 and force bit 4 high
    m->a -= 0x34;
    m->a |= 0x10;

    // Update player state and jump to the main entry point
    b3_sub_910f(m);
    b3_e_8d5a(m);
    return;
}

/* sub_92ca (bank 3 $92CA-$92D1) */
void b3_music_op_clear_pitch_bend(M6 *m) {
    m->a = 0;
    m->z = 1;
    m->n = 0;
    m->v = 0;
    m->c = 0;
    RAM(unknown_0371 + m->x) = m->a;
    b3_e_8d5a(m);
}

/* update_entity_flag_and_subtract_attack_id (bank 3 $92D2-$92E0) */
void b3_update_entity_flag_and_subtract_attack_id(M6 *m) {
    uint8_t x = m->x;
    uint8_t val = RAM(unknown_0352 + x);
    val |= 0x80;
    RAM(unknown_0371 + x) = val;

    uint16_t ptr = RAM(ptr_3d) | ((uint16_t)RAM(ptr_3d + 1) << 8);
    m->a = bus_read(m, ptr + m->y);

    // SEC SBC #$25
    m->a -= 0x25;

    // BPL: branch if result is positive (N flag clear)
    if ((m->a & 0x80) == 0) {
        b3_e_92e4(m);
        return;
    }
    b3_sub_92e1(m);
}

/* sub_92e1 (bank 3 $92E1-$9313) */
void b3_music_op_env_preset(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = 0, tmp;
    uint16_t ea;
    unsigned sum;
    y++;
    ea = (uint16_t)((RAM(ptr_3d) | ((uint16_t)RAM(unknown_003e) << 8)) + y);
    if ((ea >> 8) != RAM(unknown_003e)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(unknown_003e) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    RAM(tmp_3f) = y;
    y = a;
    RAM(ent_player_active + x) = 0x01;
    if (((0x14 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x9300 | ((0x14 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x9314 + y));
    a = (uint8_t)(a + 0x01);
    RAM(unknown_0353 + x) = a;
    RAM(unknown_0392 + x) = a;
    if (((0x24 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x9300 | ((0x24 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x9324 + y));
    tmp = 0x01;
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(unknown_0394 + x) = a;
    RAM(unknown_0371 + 2 + x) = a;
    if (((0x34 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x9300 | ((0x34 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x9334 + y));
    a |= 0x10;
    RAM(unknown_0391 + x) = a;
    y = RAM(tmp_3f);
    a = RAM(unknown_0352 + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    jump_to(m, 0x92C2);
}

/* update_stage2_ship_entity_fields_from_table (bank 3 $9344-$9367) */
void b3_update_stage2_ship_entity_fields_from_table(M6 *m) {
    uint16_t data_ptr = RAM(ptr_3d) | ((uint16_t)RAM(ptr_3d + 1) << 8);
    uint8_t idx = m->x;

    // Mark the current player as active
    m->a = 2;
    RAM(ent_player_active + idx) = m->a;

    // Read first byte, store to unknown_0353, shift right, store to unknown_0392
    m->y++;
    m->a = bus_read(m, data_ptr + m->y);
    RAM(unknown_0353 + idx) = m->a;
    m->a >>= 1;
    RAM(unknown_0392 + idx) = m->a;

    // Read second byte, increment, and store to unknown_0394 and 0x0373
    m->y++;
    m->a = bus_read(m, data_ptr + m->y);
    m->a++;
    RAM(unknown_0394 + idx) = m->a;
    RAM(0x0373 + idx) = m->a;

    // Read third byte and store to unknown_0391
    m->y++;
    m->a = bus_read(m, data_ptr + m->y);
    RAM(unknown_0391 + idx) = m->a;

    // Invoke helper routine
    b3_e_930e(m);
}

/* sub_9368 (bank 3 $9368-$936F) */
void b3_music_op_env_off(M6 *m) {
    m->a = 0;
    m->z = 1;
    m->n = 0;
    m->v = 0;
    m->c = 0;
    RAM(ent_player_active + m->x) = m->a;
    b3_e_8d5a(m);
}

/* sub_9370 (bank 3 $9370-$937A) */
void b3_music_op_set_global_transpose(M6 *m)
{
    uint8_t a, y = m->y, c = 0, z = 0, n = 0, v = 0, tmp;
    uint16_t ea;
    unsigned sum;
    a = 0x00;
    y++;
    ea = (uint16_t)((RAM(ptr_3d) | ((uint16_t)RAM(unknown_003e) << 8)) + y);
    if ((ea >> 8) != RAM(unknown_003e)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(unknown_003e) << 8) | (ea & 0xFF)));
    tmp = bus_read(m, ea);
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(unknown_003a) = a;
    m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    jump_to(m, 0x8D5A);
}

/* sub_937b (bank 3 $937B-$937F) */
void b3_music_op_add_global_transpose(M6 *m) {
    m->a = RAM(unknown_003a);
    m->z = (m->a == 0);
    m->n = (m->a & 0x80) != 0;
    b3_e_9372(m);
}

/* load_ptr_3d_table_entry (bank 3 $9380-$938B) */
void b3_load_ptr_3d_table_entry(M6 *m) {
    m->a = 0;
    m->y++;

    // Resolve indirect Y address from ptr_3D and fetch the byte
    uint16_t base = RAM(ptr_3d) | ((uint16_t)RAM(ptr_3d + 1) << 8);
    m->a = bus_read(m, base + m->y);

    // Store the fetched value to the X-offset address
    RAM(unknown_0354 + m->x) = m->a;

    // Call the target subroutine
    b3_e_8d5a(m);
}

/* sub_938c (bank 3 $938C-$9391) */
void b3_music_op_add_channel_transpose(M6 *m) {
    // Load the value from the unknown_0354 lookup table indexed by X.
    m->a = RAM(unknown_0354 + m->x);

    // Transfer control to the routine at $9382.
    b3_e_9382(m);
}

/* sub_9392 (bank 3 $9392-$93A3) */
void b3_music_op_set_all_ch_transpose(M6 *m)
{
    uint8_t a, y = m->y, z = 0, n = 0;
    uint16_t ea;
    y++;
    ea = (uint16_t)((RAM(ptr_3d) | ((uint16_t)RAM(unknown_003e) << 8)) + y);
    if ((ea >> 8) != RAM(unknown_003e)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(unknown_003e) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(unknown_0354) = a;
    RAM(unknown_0351 + 7) = a;
    RAM(unknown_0351 + 11) = a;
    RAM(unknown_0360) = a;
    m->a = a; m->y = y; m->z = z; m->n = n;
    jump_to(m, 0x8D5A);
}

/* sub_93a4 (bank 3 $93A4-$93AF) */
void b3_music_op_trigger_pcm_drum_1(M6 *m) {
    // Load constant $81 into A and store it to unknown_0046
    m->a = 0x81;
    RAM(unknown_0046) = m->a;

    // Increment Y register (wraps at 256)
    m->y++;

    // Fetch 16-bit pointer from ptr_3d, add Y, and read byte from hardware/ROM
    uint16_t base_addr = RAM(ptr_3d) | ((uint16_t)RAM(ptr_3d + 1) << 8);
    m->a = bus_read(m, base_addr + m->y);

    // Store the fetched byte to unknown_0045
    RAM(unknown_0045) = m->a;

    // Jump to entry point e_8d5a
    b3_e_8d5a(m);
    return;
}

/* loc_93b0 (bank 3 $93B0-$93B3) */
void b3_music_op_trigger_pcm_drum_2(M6 *m) {
    m->a = 0x82;
    m->n = 1;
    m->z = 0;
    b3_e_93a6(m);
}

/* sub_93b4 (bank 3 $93B4-$93B7) */
void b3_music_op_trigger_pcm_drum_3(M6 *m)
{
    uint8_t a, z = 0, n = 0;
    a = 0x83;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->z = z; m->n = n;
        b3_e_93a6(m);
        return;
    }
    m->a = a;
    b3_loc_93b8(m);
}

/* loc_93b8 (bank 3 $93B8-$93BB) */
void b3_music_op_trigger_pcm_drum_4(M6 *m) {
    m->a = 0x84;
    m->z = 0;
    m->n = 1;
    m->v = 0;
    m->c = 0;
    b3_e_93a6(m);
}

/* sub_93bc (bank 3 $93BC-$93BF) */
void b3_music_op_trigger_pcm_drum_5(M6 *m)
{
    uint8_t a, z = 0, n = 0;
    a = 0x85;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->z = z; m->n = n;
        b3_e_93a6(m);
        return;
    }
    m->a = a;
    b3_load_entity_z_x_from_table(m);
}

/* load_entity_z_x_from_table (bank 3 $93C0-$93D2) */
void b3_load_entity_z_x_from_table(M6 *m) {
    // Load 16-bit pointer from $003D
    uint16_t ptr = RAM(ptr_3d) | ((uint16_t)RAM(ptr_3d + 1) << 8);

    // Read three consecutive bytes from the pointer, incrementing Y each time.
    // First byte is stored to $0048, second to $0055, third remains in A.
    m->y++;
    m->a = bus_read(m, ptr + m->y);
    RAM(unknown_0048) = m->a;

    m->y++;
    m->a = bus_read(m, ptr + m->y);
    RAM(unknown_0055) = m->a;

    m->y++;
    m->a = bus_read(m, ptr + m->y);

    b3_sub_899a(m);
    b3_e_8d5a(m);
}

/* load_entity_animation_data (bank 3 $B320-$B35A) */
void b3_load_entity_animation_data(M6 *m) {
    RAM(unknown_073f) = 7;

    // Clamp the index to 0-5, then shift left by 4 to form a table offset
    uint8_t table_offset = RAM(unknown_073e);
    if (table_offset > 5) table_offset = 5;
    table_offset <<= 4;
    m->x = table_offset;

    // Read the first byte from the ROM table
    m->a = bus_read(m, 0xB35B + m->x);
    RAM(pointer_pair_a7_hi) = m->a;

    // Read 9 bytes into the unknown_04c0 array
    for (m->y = 0; m->y < 9; m->y++) {
        m->a = bus_read(m, 0xB35C + m->x);
        RAM(unknown_04c0 + m->y + 2) = m->a;
        m->x++;
    }

    // Read 3 pairs of bytes into ent_field_0681 and unknown_0685 arrays
    for (m->y = 0; m->y < 3; m->y++) {
        m->a = bus_read(m, 0xB35C + m->x);
        RAM(ent_field_0681 + m->y + 0x0C) = m->a;
        
        m->a = bus_read(m, 0xB35F + m->x);
        RAM(unknown_0685 + m->y + 0x0C) = m->a;
        
        m->x++;
    }
}

/* update_entity_sprite_buffer_and_decrement_y (bank 3 $B3BB-$B40A) */
void b3_update_entity_sprite_buffer_and_decrement_y(M6 *m) {
    uint8_t a = m->a;
    uint8_t x = m->x;
    uint8_t y = m->y;
    uint8_t c = m->c;
    uint8_t v = m->v;

    a = RAM(0x0724);
    if (a == 0) goto LB3CD;

    x = RAM(unknown_06d9);

    a = 0xCB;
    uint8_t cmp_val = RAM(0x0722 + x);
    uint8_t diff = a - cmp_val;
    c = (a >= cmp_val);
    if (diff == 0) goto LB3CE;
    RAM(0x0722 + x) = a;
    goto LB3CD;

LB3CE:
    a = 0x80;
    RAM(ent_field_71c + x) = a;

    a = 0x2C;
    RAM(oam_write_index) = a;

    y = 0x09;
    x = 0x28;

    a = RAM(unknown_06c5);
    a &= 0x0F;
    if (a == 0) goto LB3EA;

    c = (a & 1);
    a >>= 1;
    if (c) goto LB3CD;

    y = 0x03;
    x = 0x10;

LB3EA:
    while (1) {
        a = RAM(0x0203 + x);
        if (a != 0) {
            c = 0;
            uint8_t rom_val = bus_read(m, 0xB40B + y);
            uint8_t t = a + rom_val + c;
            v = ((a ^ rom_val) & (a ^ t) & 0x80) != 0;
            c = t < a;
            a = t;
            RAM(0x0203 + x) = a;

            a = RAM(oam_buffer + x);
            cmp_val = 0xF8;
            diff = a - cmp_val;
            c = (a >= cmp_val);
            if (c) goto LB403;

            rom_val = bus_read(m, 0xB415 + y);
            t = a + rom_val + c;
            v = ((a ^ rom_val) & (a ^ t) & 0x80) != 0;
            c = t < a;
            a = t;
            RAM(oam_buffer + x) = a;
        }

LB403:
        x -= 4;
        y--;
        if (!(y & 0x80)) continue;
        break;
    }

LB3CD:
    m->a = a;
    m->x = x;
    m->y = y;
}

/* load_stage1_ship_entity_sprite_data (bank 3 $B41F-$B47A) */
void b3_load_stage1_ship_entity_sprite_data(M6 *m) {
    uint8_t y = RAM(unknown_06d9);
    uint8_t a = RAM(unknown_06c5);

    if (a & 1) {
        a = RAM(ent_direction + y) + RAM(unknown_06d5);
        RAM(unknown_06d5) = a;
        if (a == 0xF0) {
            RAM(oam_buffer) = 0x90;
            RAM(0x06C7) = 0x01;
            RAM(unknown_06da + y) = 0;
            m->a = 0;
            m->y = y;
            return;
        }
    }

    RAM(unknown_06b8) = y;
    uint8_t x = RAM(unknown_06d5) >> 3;
    a = x | 0xE0;
    RAM(unknown_06e0 + y) = a;
    RAM(ent_field_71c + y) = a;
    RAM(unknown_06e6 + y) = 0x20;

    uint8_t diff = x - 0x13;
    RAM(zp_temp_1b) = diff;

    // Simulate 6502 ASL/ADC sequence: val = ((diff << 1) + diff + c) << 2 + diff + c
    uint8_t val = diff;
    uint8_t carry = (val >> 7) & 1;
    val = (val << 1) & 0xFF;
    uint16_t sum = val + RAM(zp_temp_1b) + carry;
    val = sum & 0xFF;
    carry = sum > 0xFF;

    carry = (val >> 7) & 1;
    val = (val << 1) & 0xFF;
    carry = (val >> 7) & 1;
    val = (val << 1) & 0xFF;
    sum = val + RAM(zp_temp_1b) + carry;
    val = sum & 0xFF;
    x = val;

    y = 0;
    for (int i = 0; i < 13; i++) {
        a = bus_read(m, 0xB47B + x);
        RAM(tmp_b2 + y) = a;
        x++;
        y++;
    }

    m->a = a;
    m->x = x;
    m->y = y;
}

/* sub_b50a (bank 3 $B50A-$B57D) */
void b3_decode_huffman_text_string(M6 *m)
{
    uint8_t a, x, y, c = 0, z = 0, n = 0, v = 0, tmp;
    uint16_t ea;
    unsigned sum;
    a = RAM(zp_temp_1b);
    a >>= 1;
    a &= 0xFE;
    y = a;
    a = bus_read(m, (uint16_t)(0xB67B + y));
    a &= 0x07;
    x = a;
    a = bus_read(m, (uint16_t)(0xB67B + y));
    a >>= 1;
    a >>= 1;
    a >>= 1;
    RAM(ptr_1f_hi) = a;
    a = bus_read(m, (uint16_t)(0xB67A + y));
    tmp = 0x8F;
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ptr_1f) = a;
    a = RAM(ptr_1f_hi);
    tmp = 0xB6;
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    RAM(ptr_1f_hi) = a;
    x++;
    a = x;
    a &= 0x07;
    RAM(tmp_1d) = a;
    a = 0x08;
    tmp = RAM(tmp_1d);
    sum = (unsigned)a - tmp;
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    a &= 0x07;
    if (a != 0) {
        x = a;
        y = 0x07;
        ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
        a = bus_read(m, ea);
L_B540:
        x--;
        if ((x & 0x80) == 0) {
            c = (a >> 7) & 1;
            a = (uint8_t)(a << 1);
            goto L_B540;
        }
        RAM(tmp_1c) = a;
        tmp = (uint8_t)(RAM(ptr_1f) + 1);
        RAM(ptr_1f) = tmp;
        z = (tmp == 0);
        if (!z)
            goto L_B54F;
        RAM(ptr_1f_hi)++;
    }
L_B54F:
    a = RAM(zp_temp_1b);
    a &= 0x03;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z)
        goto L_B56A;
    RAM(zp_temp_1b) = a;
    do {
        do {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b3_sub_b57e(m);
            a = m->a; x = m->x; y = m->y; v = m->v;
            tmp = 0xFD;
            c = (a >= tmp);
            z = (a == tmp);
            n = (((uint8_t)(a - tmp)) >> 7) & 1;
        } while (!z);
        tmp = (uint8_t)(RAM(zp_temp_1b) - 1);
        RAM(zp_temp_1b) = tmp;
        z = (tmp == 0);
        n = (tmp >> 7) & 1;
    } while (!z);
    if (z)
        goto L_B56A;
L_B564:
    tmp = (uint8_t)(RAM(ptr_26) + 1);
    RAM(ptr_26) = tmp;
    z = (tmp == 0);
    n = (tmp >> 7) & 1;
    if (z) {
        tmp = (uint8_t)(RAM(ptr_26_hi) + 1);
        RAM(ptr_26_hi) = tmp;
        z = (tmp == 0);
        n = (tmp >> 7) & 1;
    }
L_B56A:
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b3_sub_b57e(m);
    a = m->a; y = m->y; v = m->v;
    x = 0x00;
    ea = (uint16_t)(RAM((uint8_t)(ptr_26 + x)) | ((uint16_t)RAM((uint8_t)(ptr_26 + x + 1)) << 8));
    bus_write(m, ea, a);
    tmp = 0xFD;
    c = (a >= tmp);
    z = (a == tmp);
    if (!c)
        goto L_B564;
    if (z) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = 0xFD;
    z = (a == 0);
    ea = (uint16_t)(RAM((uint8_t)(ptr_26 + x)) | ((uint16_t)RAM((uint8_t)(ptr_26 + x + 1)) << 8));
    bus_write(m, ea, a);
    if (!z)
        goto L_B564;
    m->a = a; m->x = x; m->y = y;
}

/* sub_b57e (bank 3 $B57E-$B5A9) */
void b3_decode_huffman_next_symbol(M6 *m) {
    m->x = 0;

    for (;;) {
        uint8_t cnt = RAM(tmp_1d);
        cnt = (uint8_t)(cnt - 1);
        RAM(tmp_1d) = cnt;

        if (cnt & 0x80) {
            m->y = 7;
            RAM(tmp_1d) = 7;

            uint8_t lo = RAM(ptr_1f);
            uint8_t hi = RAM(ptr_1f_hi);
            uint16_t base = (uint16_t)lo | ((uint16_t)hi << 8);
            uint16_t ea = (uint16_t)(base + 7);

            if ((ea ^ base) & 0x100) {
                uint16_t extra = (uint16_t)(ea ^ 0x100);
                if (extra >= 0x2000)
                    bus_read(m, extra);
                else
                    (void)RAM(extra);
            }

            uint8_t a;
            if (ea >= 0x2000)
                a = bus_read(m, ea);
            else
                a = RAM(ea);

            m->a = a;
            RAM(tmp_1c) = a;

            lo = RAM(ptr_1f);
            lo = (uint8_t)(lo + 1);
            RAM(ptr_1f) = lo;

            if (lo == 0) {
                hi = RAM(ptr_1f_hi);
                hi = (uint8_t)(hi + 1);
                RAM(ptr_1f_hi) = hi;
            }
        }

        uint8_t buf = RAM(tmp_1c);
        uint8_t carry = (uint8_t)(buf >> 7);
        RAM(tmp_1c) = (uint8_t)(buf << 1);

        uint16_t table_base = carry ? 0xB5EF : 0xB5AA;
        uint16_t addr = (uint16_t)(table_base + m->x);

        if ((addr ^ table_base) & 0x100)
            bus_read(m, (uint16_t)(addr ^ 0x100));

        uint8_t a = bus_read(m, addr);
        m->a = a;
        m->x = a;

        if ((a & 0x80) == 0)
            continue;

        uint16_t final_addr = (uint16_t)(0xB5B4 + m->x);

        if ((final_addr ^ 0xB5B4) & 0x100)
            bus_read(m, (uint16_t)(final_addr ^ 0x100));

        m->a = bus_read(m, final_addr);
        m->z = (m->a == 0);
        m->n = (uint8_t)(m->a >> 7);
        m->c = carry;

        return;
    }
}

/* sub_c63c (bank 3 $C63C-$C68B) */
void b3_generate_starfield_oam_coords(M6 *m)
{
    uint8_t a, x, y = m->y, c = 0, z = 0, tmp;
    unsigned sum;
    x = RAM(player_1_input);
    RAM(unknown_0037) = 0x01;
    a = RAM(ent_field_94 + 7);
    if (a != 0x80) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    RAM(unknown_0037) = 0xFF;
    RAM(ent_timer_584 + x)--;
    y = 0x00;
    do {
        do {
            do {
                tmp = (uint8_t)(RAM(unknown_04fd + x) + 1);
                RAM(unknown_04fd + x) = tmp;
                z = (tmp == 0);
                if (z)
                    RAM(ent_field_50c + x)++;
                a = RAM(unknown_04fd + x);
                tmp = RAM(ent_counter_4df + x);
                sum = (unsigned)a + tmp;
                c = (sum > 0xFF);
                a = (uint8_t)sum;
                RAM(ent_counter_4df + x) = a;
                RAM(ent_0601 + y) = a;
                a = RAM(ent_field_50c + x);
                tmp = RAM(ent_player_dir + x);
                sum = (unsigned)a + tmp + c;
                a = (uint8_t)sum;
                a &= 0x0F;
                RAM(ent_player_dir + x) = a;
                a |= 0x10;
                RAM(ent_state_index + y) = a;
                tmp = 0x1E;
                c = (a >= tmp);
                z = (a == tmp);
                if (!c)
                    goto L_C683;
            } while (!z);
            a = RAM(ent_0601 + y);
        } while (a >= 0xE0);
L_C683:
        y++;
        y++;
        tmp = 0x80;
    } while (y != 0x48);
    m->a = a; m->x = x; m->y = y;
}

/* sub_cfa7 (bank 3 $CFA7-$D05C) */
void b3_update_hud_score_and_lives_tiles(M6 *m)
{
    uint8_t a, x, y;
    uint16_t sum, ea;
    uint8_t rom, lives;

    y = m->y;

    /* LDX #$01; LDA $EA; ASL A; BNE keep X=1, else LDX $10 */
    x = 0x01;
    a = RAM(0xEA);
    a = (uint8_t)(a << 1);
    if (a == 0)
        x = RAM(level_load_step);

    /* LDA $DF; BEQ skip; INC $DF */
    a = RAM(unknown_00df);
    if (a != 0)
        RAM(unknown_00df) = (uint8_t)(a + 1);

    /* CLC; ADC $CF99,X; CLC; ADC $89 */
    ea = (uint16_t)(0xCF99 + x);
    if ((ea ^ 0xCF99) & 0x100)
        bus_read(m, (uint16_t)(ea ^ 0x100));
    rom = bus_read(m, ea);

    sum = (uint16_t)a + rom;
    a = (uint8_t)sum;

    sum = (uint16_t)a + RAM(unknown_0089);
    a = (uint8_t)sum;

    /* BCS / CMP #$F0 / BCC: add #$0F with carry set in either taken path */
    if (sum >= 0x100 || a >= 0xF0) {
        sum = (uint16_t)a + 0x0F + 1;
        a = (uint8_t)sum;
    }

    RAM(unknown_008a) = a;

    /*
     * LDA $9B; CMP #$80; BNE done
     * LDA $9C; BEQ use_zero; LDA #$80
     * SBC $8A; CMP #$D0; BCC done
     * LDA #$82; STA $9B
     */
    a = RAM(0x9B);
    if (a == 0x80) {
        uint8_t sub_a = RAM(unknown_009c);
        if (sub_a != 0)
            sub_a = 0x80;

        /* Carry is set here, so SBC has no borrow. */
        sum = (uint16_t)sub_a - RAM(unknown_008a);
        a = (uint8_t)sum;

        if (a >= 0xD0)
            RAM(0x9B) = 0x82;
    }

    /* LDA $9B; CMP #$83; BEQ loop; CMP #$82; BNE other_state */
    int ran_loop = 0;
    a = RAM(0x9B);
    if (a == 0x83 || a == 0x82) {
        ran_loop = 1;
        x = 0x05;

        for (;;) {
            /* LDA $05F4,X; CLC; ADC #$F5; STA $01A9,X */
            sum = (uint16_t)RAM(ent_cycle_counter + x) + 0xF5;
            RAM(unknown_01a9 + x) = (uint8_t)sum;

            /* LDA $05FA,X; CLC; ADC #$F5; STA $01BF,X */
            sum = (uint16_t)RAM(unknown_05fa + x) + 0xF5;
            RAM(unknown_01bf + x) = (uint8_t)sum;

            /* LDA ent_hp; CMP $D05D,X; LDA #$F3; ADC #$00; STA $01C9,X */
            a = RAM(ent_hp);
            ea = (uint16_t)(0xD05D + x);
            if ((ea ^ 0xD05D) & 0x100)
                bus_read(m, (uint16_t)(ea ^ 0x100));
            rom = bus_read(m, ea);
            a = (uint8_t)(0xF3 + (a >= rom ? 1 : 0));
            RAM(unknown_01c9 + x) = a;

            /* LDA $051C; CMP $D05D,X; LDA #$F3; ADC #$00; STA $01DF,X */
            a = RAM(ent_hp + 1);
            ea = (uint16_t)(0xD05D + x);
            if ((ea ^ 0xD05D) & 0x100)
                bus_read(m, (uint16_t)(ea ^ 0x100));
            rom = bus_read(m, ea);
            a = (uint8_t)(0xF3 + (a >= rom ? 1 : 0));
            RAM(unknown_01df + x) = a;

            /* CPX #$05; BCS skip player-life updates */
            if (x < 0x05) {
                /*
                 * LDA #$F1
                 * CPX player_lives; BCS keep_F1
                 * LDY player_lives; BMI keep_F1
                 * LDA #$EF
                 */
                lives = RAM(player_lives);
                if (x < lives) {
                    y = lives;
                    a = (lives & 0x80) ? 0xF1 : 0xEF;
                } else {
                    a = 0xF1;
                }

                RAM(unknown_01b0 + x) = a;
                sum = (uint16_t)a + 1;
                a = (uint8_t)sum;
                RAM(unknown_01d0 + x) = a;

                /*
                 * LDA #$F1
                 * CPX player_lives+1; BCS keep_F1
                 * LDY player_lives+1; BMI keep_F1
                 * LDA #$EF
                 */
                lives = RAM(player_lives + 1);
                if (x < lives) {
                    y = lives;
                    a = (lives & 0x80) ? 0xF1 : 0xEF;
                } else {
                    a = 0xF1;
                }

                RAM(unknown_01b9 + x) = a;
                sum = (uint16_t)a + 1;
                a = (uint8_t)sum;
                RAM(unknown_01d9 + x) = a;
            }

            RAM(player_hit_cnt) = x;
            x = (uint8_t)(x - 1);

            /* DEX; BPL loop */
            if (x != 0xFF)
                continue;
            break;
        }
    } else {
        /* EOR #$88; BNE return */
        a ^= 0x88;

        /* If A was #$88, enter the alternate state and toggle bit 1 of $9C. */
        if (a == 0) {
            RAM(0x9B) = 0x81;
            a = (uint8_t)(RAM(unknown_009c) ^ 0x02);
            RAM(unknown_009c) = a;
        }
    }

    m->x = x;
    m->y = y;
    m->a = a;
#ifdef BTDD_M15_API_H
    m15_delay_cycles(m, ran_loop ? 750 : 76);
#endif
}

/* clear_apu_status_and_write_silence (bank 3 $D063-$D072) */
void b3_clear_apu_status_and_write_silence(M6 *m) {
    b3_sub_cfa7(m);

    // Clear accumulator and store 0 in unknown_009c
    m->a = 0;
    RAM(unknown_009c) = m->a;

    b3_e_cfdd(m);

    // Enable all APU channels by writing 0x0F to the status register
    m->a = 0x0F;
    bus_write(m, 0x4015, m->a);
}

/* load_stage_pointer_and_process_level_load_step (bank 3 $D073-$D0C1) */
void b3_load_stage_pointer_and_process_level_load_step(M6 *m)
{
    uint8_t a, x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    x = RAM(level_load_step);
    if (((0x30 + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xD300 | ((0x30 + x) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xD330 + x));
    RAM(ptr_lo) = a;
    if (((0x38 + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xD300 | ((0x38 + x) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xD338 + x));
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(unknown_00af) = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b3_e_d0ed(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b3_e_d0ed(m);
    y = m->y; c = m->c; v = m->v;
    x = RAM(area_id);
    if (((0xC1 + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xD000 | ((0xC1 + x) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xD0C1 + x));
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!n) {
        if (!z) {
            RAM(tmp_93) = a;
            do {
                m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
                b3_e_d0ed(m);
                a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
                tmp = (uint8_t)(RAM(tmp_93) - 1);
                RAM(tmp_93) = tmp;
                z = (tmp == 0);
                n = (tmp >> 7) & 1;
            } while (!z);
            x = RAM(area_id);
        }
        if (((0xCF + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xD000 | ((0xCF + x) & 0xFF)));
        a = bus_read(m, (uint16_t)(0xD0CF + x));
        RAM(ptr_lo) = a;
        if (((0xDD + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xD000 | ((0xDD + x) & 0xFF)));
        a = bus_read(m, (uint16_t)(0xD0DD + x));
        RAM(unknown_00af) = a;
    }
    a = RAM(level_load_step);
    if (a != 0x09) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = 0x20;
    RAM(ent_flags_4a3) = a;
    RAM(ent_flags_4a3 + 1) = a;
    a = 0x44;
    RAM(ent_flags_4b2) = a;
    RAM(unknown_04b3) = a;
    a = 0xE0;
    RAM(ent_field_548) = a;
    RAM(ent_field_548 + 1) = a;
    m->a = a; m->x = x; m->y = y;
}

/* process_entity_data (bank 3 $D0EC-$D1C0) */
void b3_process_entity_data(M6 *m)
{
}

#undef ptr_lo
/* sub_d73f (bank 3 $D73F-$D774) */
void b3_read_3byte_stage_spawn_record(M6 *m) {
    if (m->y == 0xFF) {
        m->y = RAM(zp_temp_1b);
        m->a = m->y;
        
        uint8_t ror_c = m->a & 1;
        m->a = (m->a >> 1) | (m->c << 7);
        m->c = ror_c;
        
        if (m->c) {
            uint8_t asl_c = m->a & 0x80;
            m->a = (m->a << 1) & 0xFF;
            m->c = asl_c;
            m->y = m->a;
            
            uint8_t ptr_lo = bus_read(m, (uint16_t)(0xD873 + m->y));
            uint8_t ptr_hi = bus_read(m, (uint16_t)(0xD874 + m->y));
            
            RAM(ptr_1f) = ptr_lo;
            RAM(ptr_1f + 1) = ptr_hi;
            
            if (ptr_hi == 0) {
                ptr_lo = bus_read(m, (uint16_t)(0xD773 + m->y));
                ptr_hi = bus_read(m, (uint16_t)(0xD774 + m->y));
                RAM(ptr_1f) = ptr_lo;
                RAM(ptr_1f + 1) = ptr_hi;
            }
        } else {
            uint8_t ptr_lo = bus_read(m, (uint16_t)(0xD773 + m->y));
            uint8_t ptr_hi = bus_read(m, (uint16_t)(0xD774 + m->y));
            RAM(ptr_1f) = ptr_lo;
            RAM(ptr_1f + 1) = ptr_hi;
        }
        
        m->y = RAM(ent_field_50c + m->x);
    }
    
    uint16_t base = RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f + 1) << 8);
    
    RAM(0x7E) = bus_read(m, (uint16_t)(base + m->y));
    m->y++;
    RAM(unknown_007f) = bus_read(m, (uint16_t)(base + m->y));
    m->y++;
    RAM(unknown_0080) = bus_read(m, (uint16_t)(base + m->y));
    m->y -= 2;
    
    m->a = 0;
}
#define ptr_lo 0x00AEu

/* sub_ff20 (bank 3 $FF20-$FF2D) */
void b3_find_free_enemy_slot_b3(M6 *m) {
    uint8_t x = 2;
    
    // Scan ent_field_3c2 from index 2 up to 14 for a zero value.
    while (x < 15) {
        m->a = RAM(ent_field_3c2 + x);
        if (m->a == 0) break;
        x++;
    }
    
    // If the loop finished without finding zero, X reached 15.
    // The 6502 code decrements it back to 14 before returning.
    if (x == 15) {
        x = 14;
    }
    
    m->x = x;
    m->z = (m->a == 0);
}

/* sub_ff71 (bank 3 $FF71-$FF77) */
void b3_read_spawn_record_and_select_bank(M6 *m) {
    b3_sub_d73f(m);
    bus_write(m, 0xFFB3, m->a);
}

/* sub_ff7b (bank 3 $FF7B-$FF83) */
void b3_run_sound_init_and_return_bank0(M6 *m) {
    b3_update_vram_tile_data(m);
    m->a = 0x00;
    bus_write(m, 0xFFB3, m->a);
}

/* sub_ff8e (bank 3 $FF8E-$FF97) */
void b3_tick_sound_driver_and_restore_bank(M6 *m) {
    // Execute the subroutine at $8CC8
    b3_sub_8cc8(m);

    // Load the byte at $0044 into the accumulator
    m->a = RAM(unknown_0044);

    // Copy the accumulator to the Y register
    m->y = m->a;

    // Write the accumulator to the hardware register at $FFB3 + Y
    bus_write(m, (uint16_t)(0xFFB3 + m->y), m->a);
}

/* ---- Native C hardware shell (b3_music_driver.c) ---- */
/* M15_SHELL: bank 3 $8006 $8CC8 $8CFB $8D58 $8DBB $8DDF $8DE4 $8EC8 $8F55 */
/* Private M15 native C implementation of Dave Wise's Bank 3 NES music & SFX engine
 * ($8CC8 sound_driver_tick, $8CFB update_music_stream, $8D58 music_read_stream,
 *  $8DBB/$8DDF/$8DE4 pitch/vibrato/envelope update, $8EC2 music_write_channel_regs,
 *  $8F55 sfx_write_channel_regs, and all 84 stream opcodes $8FF2..$93D0).
 * Pure RAM + ROM + APU $4000-$400F (zero $4011 PCM drums, zero PPU I/O).
 * Never commit or ship (lives in gitignored private/m6/shell/). */


static inline uint8_t rd3d(M6 *m, uint8_t y)
{
    uint16_t ptr = (uint16_t)m->ram[0x3D] | ((uint16_t)m->ram[0x3E] << 8);
    return bus_read(m, (uint16_t)(ptr + y));
}

static inline void music_set_vol_910f(M6 *m, uint8_t x, uint8_t a)
{
    m->ram[0x0352u + x] = a;
    if (m->ram[0x0371u + x] & 0x80u)
        m->ram[0x0371u + x] = (uint8_t)(m->ram[0x0352u + x] | 0x80u);
}

static void music_write_regs_impl(M6 *m, uint8_t x, int force_hi)
{
    if (force_hi)
        m->ram[0x40] = 0xFF;
    bus_write(m, (uint16_t)(0x4001u + x), m->ram[0x0322u + x]);
    uint8_t reg0 = (uint8_t)((m->ram[0x0321u + x] & 0xE0u) | m->ram[0x0352u + x]);
    bus_write(m, (uint16_t)(0x4000u + x), reg0);
    bus_write(m, (uint16_t)(0x4002u + x), m->ram[0x0323u + x]);
    uint8_t reg3 = m->ram[0x0324u + x];
    if (reg3 != m->ram[0x40])
        bus_write(m, (uint16_t)(0x4003u + x), reg3);
}

static void music_mod_update_impl(M6 *m, uint8_t x, int entry_8e0d)
{
    uint8_t a, y = 0xFF;
    unsigned sum;

    if (!entry_8e0d) {
        if (m->ram[0x0384u + x] != 0) {
            m->ram[0x0384u + x]--;
            a = (uint8_t)((uint8_t)(m->ram[0x0383u + x] - 1u) ^ 0xFFu);
        } else {
            a = m->ram[0x0383u + x];
        }
        if (!(a & 0x80u))
            y++;
        sum = (unsigned)a + m->ram[0x0323u + x];
        uint8_t c = (sum > 0xFFu);
        m->ram[0x0323u + x] = (uint8_t)sum;
        m->ram[0x0324u + x] = (uint8_t)(y + m->ram[0x0324u + x] + c);
    }

    if (m->ram[0x0361u + x] != 0) {
        if (--m->ram[0x0364u + x] == 0) {
            m->ram[0x0364u + x] = m->ram[0x0363u + x];
            if (((m->ram[0x0324u + x] & 0x07u) | m->ram[0x0323u + x]) != 0) {
                y = 0x00;
                a = m->ram[0x0344u + x];
                if (a & 0x80u)
                    y--;
                sum = (unsigned)a + m->ram[0x0323u + x];
                uint8_t c = (sum > 0xFFu);
                m->ram[0x0323u + x] = (uint8_t)sum;
                m->ram[0x0324u + x] = (uint8_t)(y + m->ram[0x0324u + x] + c);
                if (--m->ram[0x0362u + x] == 0) {
                    m->ram[0x0362u + x] = m->ram[0x0361u + x];
                    m->ram[0x0344u + x] = (uint8_t)((uint8_t)(m->ram[0x0344u + x] - 1u) ^ 0xFFu);
                }
            }
        }
    }

    a = m->ram[0x0393u + x];
    if (a != 0) {
        int do_step = 1;
        if (a != 0x02) {
            if (m->ram[0x0353u + x] != 0x01) {
                if (--m->ram[0x0353u + x] != 0)
                    do_step = 0;
            }
        }
        if (do_step) {
            if (--m->ram[0x0373u + x] == 0) {
                m->ram[0x0373u + x] = m->ram[0x0394u + x];
                if (m->ram[0x0393u + x] != 0x01) {
                    a = (uint8_t)(m->ram[0x0352u + x] + m->ram[0x0391u + x]);
                    m->ram[0x41] = a;
                    if (a & 0x10u)
                        m->ram[0x0352u + x] = a;
                    if (--m->ram[0x0392u + x] == 0) {
                        m->ram[0x0392u + x] = m->ram[0x0353u + x];
                        m->ram[0x0391u + x] = (uint8_t)((uint8_t)(m->ram[0x0391u + x] - 1u) ^ 0xFFu);
                    }
                } else {
                    if (m->ram[0x0352u + x] < m->ram[0x0391u + x])
                        m->ram[0x0352u + x]++;
                    else
                        m->ram[0x0352u + x]--;
                    if (((m->ram[0x0352u + x] ^ m->ram[0x0391u + x]) & 0x0Fu) == 0)
                        m->ram[0x0393u + x] = 0x00;
                }
            }
        }
    }

    if (m->ram[0x0311u + x] == 0)
        music_write_regs_impl(m, x, 0);
}

static void music_pitch_tick_8dbb(M6 *m, uint8_t x)
{
    m->ram[0x40] = m->ram[0x0324u + x];
    if (m->ram[0x03A1u + x] == 0) {
        music_mod_update_impl(m, x, 1);
        return;
    }
    if (m->ram[0x0382u + x] != 0) {
        if (--m->ram[0x0382u + x] != 0) {
            music_mod_update_impl(m, x, 1);
            return;
        }
    }
    if (--m->ram[0x0374u + x] != 0) {
        music_mod_update_impl(m, x, 1);
        return;
    }
    m->ram[0x0374u + x] = m->ram[0x03A1u + x];
    if (--m->ram[0x0381u + x] == 0)
        m->ram[0x03A1u + x] = 0x00;
    music_mod_update_impl(m, x, 0);
}

static inline void read_vib_9217(M6 *m, uint8_t x, uint8_t *py)
{
    uint8_t y = *py;
    y++;
    uint8_t a = rd3d(m, y);
    m->ram[0x0361u + x] = a;
    m->ram[0x0362u + x] = (uint8_t)(a >> 1);
    y++;
    a = (uint8_t)(rd3d(m, y) + 1u);
    m->ram[0x0363u + x] = a;
    m->ram[0x0364u + x] = a;
    y++;
    a = (uint8_t)((uint8_t)(rd3d(m, y) - 1u) ^ 0xFFu);
    m->ram[0x0344u + x] = a;
    *py = y;
}

static inline uint8_t read_slide_925b(M6 *m, uint8_t x, uint8_t *py)
{
    uint8_t y = *py;
    y++;
    m->ram[0x0382u + x] = rd3d(m, y);
    y++;
    uint8_t a = (uint8_t)(rd3d(m, y) + 1u);
    m->ram[0x03A1u + x] = a;
    m->ram[0x0374u + x] = a;
    y++;
    m->ram[0x0381u + x] = rd3d(m, y);
    y++;
    a = rd3d(m, y);
    *py = y;
    return a;
}

/* Execute music or SFX stream command opcode (< $80 for music, < $10 for SFX).
 * Returns: 0 = stream done (RTS), 1 = advance y++ and continue music loop ($8D5A),
 *          2 = continue music loop at current y ($8D5B), 3 = continue SFX loop at current y ($8F79). */
static int exec_stream_opcode(M6 *m, uint8_t x, uint8_t op, uint8_t *py, int *ops_done)
{
    uint8_t y = *py;
    uint8_t lo = m15_rom_read(m, 3, (uint16_t)(0x8FF2u + (op << 1)));
    uint8_t hi = m15_rom_read(m, 3, (uint16_t)(0x8FF3u + (op << 1)));
    uint16_t tgt = (uint16_t)lo | ((uint16_t)hi << 8);
    m->ram[0x3F] = x;
    m->ram[0x40] = lo;
    m->ram[0x41] = hi;
    (*ops_done)++;

    switch (tgt) {
    case 0x8FD0u: /* op 4: advance SFX ptr by y+1 and return */
    {
        unsigned s = (unsigned)y + m->ram[0x3D] + 1u;
        m->ram[0x0313u + x] = (uint8_t)s;
        m->ram[0x0314u + x] = (uint8_t)(m->ram[0x3E] + (s > 0xFFu));
        return 0;
    }
    case 0x909Au: /* op 0: stop music channel and silence APU channel */
        m->ram[0x0301u + x] = 0x00;
        bus_write(m, (uint16_t)(0x4000u + x), 0x10);
        return 0;
    case 0x90A2u: /* op 2: clear bit 0 of SFX id, y++, continue SFX loop ($8F79) */
        m->ram[0x0311u + x] &= 0xFEu;
        *py = (uint8_t)(y + 1u);
        return 3;
    case 0x90AEu: /* op 7: clear fixed note length */
        m->ram[0x0351u + x] = 0x00;
        return 1;
    case 0x90B6u: /* op 6: set fixed note length */
        y++;
        m->ram[0x0351u + x] = rd3d(m, y);
        *py = y;
        return 1;
    case 0x90BFu: /* op 3: set duty/vol, sweep, hi reg */
    {
        y++;
        uint8_t a = rd3d(m, y);
        m->ram[0x0321u + x] = a;
        music_set_vol_910f(m, x, (uint8_t)(a & 0x1Fu));
        y++;
        m->ram[0x0322u + x] = rd3d(m, y);
        y++;
        m->ram[0x0324u + x] = rd3d(m, y);
        *py = y;
        return 1;
    }
    case 0x90D9u: /* ops 68..76: quick noise/preset regs */
    {
        m->ram[0x0321u + x] = 0x1F;
        music_set_vol_910f(m, x, 0x1F);
        m->ram[0x0322u + x] = 0x43;
        uint8_t a = rd3d(m, y);
        m->ram[0x3F] = y;
        m->ram[0x0324u + x] = m15_rom_read(m, 3, (uint16_t)(0x9120u + (uint8_t)(a - 0x44u)));
        return 1;
    }
    case 0x90F9u: /* ops 77..83: preset regs with explicit $0321 byte */
    {
        uint8_t saved = rd3d(m, y);
        y++;
        uint8_t a = rd3d(m, y);
        m->ram[0x0321u + x] = a;
        music_set_vol_910f(m, x, (uint8_t)(a & 0x1Fu));
        m->ram[0x0322u + x] = 0x43;
        m->ram[0x3F] = y;
        m->ram[0x0324u + x] = m15_rom_read(m, 3, (uint16_t)(0x9120u + (uint8_t)(saved - 0x44u)));
        *py = y;
        return 1;
    }
    case 0x912Fu: /* op 1: jump stream to 16-bit target */
    {
        y++;
        uint8_t lo = rd3d(m, y);
        y++;
        uint8_t hi = rd3d(m, y);
        m->ram[0x3D] = lo;
        m->ram[0x3E] = hi;
        *py = 0x00;
        return 2;
    }
    case 0x9140u: /* op 30: push repeat loop + jump to target */
    {
        uint8_t sp = m->ram[0x03A2u + x];
        if (!(sp & 0x80u)) {
            m->ram[0x03B1] = y;
            uint8_t ty = (uint8_t)(sp + m15_rom_read(m, 3, (uint16_t)(0x9D7Cu + x)));
            m->ram[0x0600u + ty] = m->ram[0x0343u + x];
            m->ram[0x0601u + ty] = m->ram[0x0341u + x];
            m->ram[0x0602u + ty] = m->ram[0x0342u + x];
        }
        m->ram[0x03A2u + x] = (uint8_t)(sp + 3u);
        y++;
        m->ram[0x0343u + x] = rd3d(m, y);
        y++;
        unsigned s = (unsigned)y + m->ram[0x3D];
        m->ram[0x0341u + x] = (uint8_t)s;
        m->ram[0x0342u + x] = (uint8_t)(m->ram[0x3E] + (s > 0xFFu));
        uint8_t lo = rd3d(m, y);
        y++;
        uint8_t hi = rd3d(m, y);
        m->ram[0x3D] = lo;
        m->ram[0x3E] = hi;
        *py = 0x00;
        return 2;
    }
    case 0x9190u: /* op 5: end repeat loop */
    {
        if (--m->ram[0x0343u + x] != 0) {
            m->ram[0x3D] = m->ram[0x0341u + x];
            m->ram[0x3E] = m->ram[0x0342u + x];
            uint8_t lo = rd3d(m, 0);
            uint8_t hi = rd3d(m, 1);
            m->ram[0x3D] = lo;
            m->ram[0x3E] = hi;
            *py = 0x00;
            return 2;
        }
        m->ram[0x3D] = m->ram[0x0341u + x];
        m->ram[0x3E] = m->ram[0x0342u + x];
        uint8_t sp = m->ram[0x03A2u + x];
        if (sp != 0) {
            uint8_t ty = (uint8_t)(sp + m15_rom_read(m, 3, (uint16_t)(0x9D7Cu + x)));
            m->ram[0x0343u + x] = m->ram[0x05FDu + ty];
            m->ram[0x0341u + x] = m->ram[0x05FEu + ty];
            m->ram[0x0342u + x] = m->ram[0x05FFu + ty];
        }
        m->ram[0x03A2u + x] = (uint8_t)(sp - 3u);
        *py = 0x02;
        return 2;
    }
    case 0x91D7u: /* op 31: call music subroutine */
    {
        y++;
        unsigned s = (unsigned)y + m->ram[0x3D];
        m->ram[0x03A4u + x] = (uint8_t)s;
        m->ram[0x03A3u + x] = (uint8_t)(m->ram[0x3E] + (s > 0xFFu));
        uint8_t lo = rd3d(m, y);
        y++;
        uint8_t hi = rd3d(m, y);
        m->ram[0x3D] = lo;
        m->ram[0x3E] = hi;
        *py = 0x00;
        return 2;
    }
    case 0x91F6u: /* op 32: return from music subroutine */
        m->ram[0x3E] = m->ram[0x03A3u + x];
        m->ram[0x3D] = m->ram[0x03A4u + x];
        *py = 0x02;
        return 2;
    case 0x9205u: /* op 23: vibrato with initial delay */
        read_vib_9217(m, x, &y);
        y++;
        m->ram[0x0364u + x] = rd3d(m, y);
        *py = y;
        return 1;
    case 0x9211u: /* op 8: vibrato */
        read_vib_9217(m, x, &y);
        *py = y;
        return 1;
    case 0x9239u: /* op 9: vibrato off */
        m->ram[0x0361u + x] = 0x00;
        return 1;
    case 0x9241u: /* op 11: pitch slide up */
    {
        uint8_t a = read_slide_925b(m, x, &y);
        m->ram[0x0383u + x] = a;
        y++;
        m->ram[0x0384u + x] = rd3d(m, y);
        *py = y;
        return 1;
    }
    case 0x9247u: /* op 10: pitch slide down */
    {
        uint8_t a = read_slide_925b(m, x, &y);
        a = (uint8_t)((uint8_t)(a - 1u) ^ 0xFFu);
        m->ram[0x0383u + x] = a;
        y++;
        m->ram[0x0384u + x] = rd3d(m, y);
        *py = y;
        return 1;
    }
    case 0x9277u: /* op 36: toggle alternating volume */
    {
        uint8_t a = (uint8_t)(m->ram[0x03A3u + x] ^ 0x80u);
        if (a & 0x80u) {
            m->ram[0x03A3u + x] = 0x80;
            return 1;
        }
        m->ram[0x03A3u + x] = a;
        a ^= m->ram[0x03A4u + x];
        m->ram[0x03A4u + x] = a;
        music_set_vol_910f(m, x, a);
        m->ram[0x0393u + x] = 0x00;
        return 1;
    }
    case 0x9292u: /* op 35: clear fixed length + disable alt vol */
        m->ram[0x0351u + x] = 0x00;
        m->ram[0x03A3u + x] = 0x80;
        return 1;
    case 0x9297u: /* op 34: disable alt vol */
        m->ram[0x03A3u + x] = 0x80;
        return 1;
    case 0x929Fu: /* op 33: set alternating volume pair */
    {
        y++;
        uint8_t a = rd3d(m, y);
        y++;
        uint8_t b = rd3d(m, y);
        m->ram[0x03A3u + x] = (uint8_t)(a ^ b);
        m->ram[0x03A4u + x] = (uint8_t)(b | 0x10u);
        m->ram[0x0393u + x] = 0x00;
        *py = y;
        if (!(b & 0x80u)) {
            music_set_vol_910f(m, x, (uint8_t)(b | 0x10u));
            return 1;
        }
        music_set_vol_910f(m, x, (uint8_t)((uint8_t)(b - 0x34u) | 0x10u));
        return 1;
    }
    case 0x92B8u: /* ops 12, 52..67: set channel volume */
        m->ram[0x0393u + x] = 0x00;
        music_set_vol_910f(m, x, (uint8_t)((uint8_t)(rd3d(m, y) - 0x34u) | 0x10u));
        return 1;
    case 0x92CAu: /* op 21: disable note-retrigger envelope */
        m->ram[0x0371u + x] = 0x00;
        return 1;
    case 0x92D2u: /* ops 22, 37..51: set volume envelope preset (retriggered) */
    {
        m->ram[0x0371u + x] = (uint8_t)(m->ram[0x0352u + x] | 0x80u);
        uint8_t a = (uint8_t)(rd3d(m, y) - 0x25u);
        if (a & 0x80u) {
            y++;
            a = rd3d(m, y);
            *py = y;
        }
        m->ram[0x3F] = y;
        m->ram[0x0393u + x] = 0x01;
        uint8_t d1 = (uint8_t)(m15_rom_read(m, 3, (uint16_t)(0x9314u + a)) + 1u);
        m->ram[0x0353u + x] = d1;
        m->ram[0x0392u + x] = d1;
        uint8_t d2 = (uint8_t)(m15_rom_read(m, 3, (uint16_t)(0x9324u + a)) + 1u);
        m->ram[0x0394u + x] = d2;
        m->ram[0x0373u + x] = d2;
        m->ram[0x0391u + x] = (uint8_t)(m15_rom_read(m, 3, (uint16_t)(0x9334u + a)) | 0x10u);
        music_set_vol_910f(m, x, (uint8_t)(m->ram[0x0352u + x] | 0x10u));
        return 1;
    }
    case 0x92E1u: /* op 13: set volume envelope preset */
    {
        y++;
        uint8_t a = rd3d(m, y);
        *py = y;
        m->ram[0x3F] = y;
        m->ram[0x0393u + x] = 0x01;
        uint8_t d1 = (uint8_t)(m15_rom_read(m, 3, (uint16_t)(0x9314u + a)) + 1u);
        m->ram[0x0353u + x] = d1;
        m->ram[0x0392u + x] = d1;
        uint8_t d2 = (uint8_t)(m15_rom_read(m, 3, (uint16_t)(0x9324u + a)) + 1u);
        m->ram[0x0394u + x] = d2;
        m->ram[0x0373u + x] = d2;
        m->ram[0x0391u + x] = (uint8_t)(m15_rom_read(m, 3, (uint16_t)(0x9334u + a)) | 0x10u);
        music_set_vol_910f(m, x, (uint8_t)(m->ram[0x0352u + x] | 0x10u));
        return 1;
    }
    case 0x9344u: /* op 14: set triangle volume LFO */
    {
        m->ram[0x0393u + x] = 0x02;
        y++;
        uint8_t a = rd3d(m, y);
        m->ram[0x0353u + x] = a;
        m->ram[0x0392u + x] = (uint8_t)(a >> 1);
        y++;
        a = (uint8_t)(rd3d(m, y) + 1u);
        m->ram[0x0394u + x] = a;
        m->ram[0x0373u + x] = a;
        y++;
        m->ram[0x0391u + x] = rd3d(m, y);
        *py = y;
        music_set_vol_910f(m, x, (uint8_t)(m->ram[0x0352u + x] | 0x10u));
        return 1;
    }
    case 0x9368u: /* op 15: disable volume envelope */
        m->ram[0x0393u + x] = 0x00;
        return 1;
    case 0x9370u: /* op 16: set tempo */
        y++;
        m->ram[0x3A] = rd3d(m, y);
        *py = y;
        return 1;
    case 0x937Bu: /* op 17: relative tempo */
        y++;
        m->ram[0x3A] = (uint8_t)(m->ram[0x3A] + rd3d(m, y));
        *py = y;
        return 1;
    case 0x9380u: /* op 18: set channel transpose */
        y++;
        m->ram[0x0354u + x] = rd3d(m, y);
        *py = y;
        return 1;
    case 0x938Cu: /* op 19: relative channel transpose */
        y++;
        m->ram[0x0354u + x] = (uint8_t)(m->ram[0x0354u + x] + rd3d(m, y));
        *py = y;
        return 1;
    case 0x9392u: /* op 20: set global transpose */
    {
        y++;
        uint8_t a = rd3d(m, y);
        m->ram[0x0354] = a;
        m->ram[0x0358] = a;
        m->ram[0x035C] = a;
        m->ram[0x0360] = a;
        *py = y;
        return 1;
    }
    case 0x93A4u: /* op 24: queue PCM drum $81 */
    case 0x93B0u: /* op 25: queue PCM drum $82 */
    case 0x93B4u: /* op 26: queue PCM drum $83 */
    case 0x93B8u: /* op 27: queue PCM drum $84 */
    case 0x93BCu: /* op 29: queue PCM drum $85 */
    {
        uint8_t id = (tgt == 0x93A4u) ? 0x81u :
                     (tgt == 0x93B0u) ? 0x82u :
                     (tgt == 0x93B4u) ? 0x83u :
                     (tgt == 0x93B8u) ? 0x84u : 0x85u;
        m->ram[0x46] = id;
        y++;
        m->ram[0x45] = rd3d(m, y);
        *py = y;
        return 1;
    }
    case 0x93C0u: /* op 28: set PCM synth params ($48, $55, $4B/$4C) */
    {
        y++;
        m->ram[0x48] = rd3d(m, y);
        y++;
        m->ram[0x55] = rd3d(m, y);
        y++;
        unsigned s = (unsigned)rd3d(m, y) + 0xA9u;
        m->ram[0x4B] = (uint8_t)s;
        m->ram[0x4C] = (uint8_t)(0x89u + (s > 0xFFu));
        *py = y;
        return 1;
    }
    default:
        return 0;
    }
}

static void music_read_stream_8d58(M6 *m, uint8_t x, int *ops_done)
{
    uint8_t y = 0x00;
    for (;;) {
        uint8_t a = rd3d(m, y);
        if (!(a & 0x80u)) {
            int r = exec_stream_opcode(m, x, a, &y, ops_done);
            if (r == 0)
                return;
            if (r == 1)
                y++;
            continue;
        }
        if (a != 0x80u)
            a = (uint8_t)(a + m->ram[0x0354u + x]);
        a = (uint8_t)(a << 1);
        m->ram[0x3F] = y;
        uint8_t ty = a;
        uint8_t v61 = m->ram[0x0361u + x];
        m->ram[0x0362u + x] = (uint8_t)((v61 >> 1) + (v61 & 1u));
        a = m15_rom_read(m, 3, (uint16_t)(0x93D3u + ty));
        if (x == 0x0Cu) {
            a = ty;
            if (a != 0)
                a = (uint8_t)((uint8_t)(a - 0x82u) >> 1);
        }
        m->ram[0x0323u + x] = a;
        a = (uint8_t)(m->ram[0x0324u + x] & 0xF8u);
        if (x != 0x0Cu)
            a |= m15_rom_read(m, 3, (uint16_t)(0x93D4u + ty));
        m->ram[0x0324u + x] = a;
        if (m->ram[0x0311u + x] == 0)
            music_write_regs_impl(m, x, 1);
        y = m->ram[0x3F];
        a = m->ram[0x0351u + x];
        if (a == 0) {
            y++;
            a = rd3d(m, y);
        }
        m->ram[0x0302u + x] = a;
        y++;
        unsigned s = (unsigned)y + m->ram[0x3D];
        m->ram[0x0303u + x] = (uint8_t)s;
        m->ram[0x0304u + x] = (uint8_t)(m->ram[0x3E] + (s > 0xFFu));
        return;
    }
}

static void music_channel_tick_8cfb(M6 *m, uint8_t x, int *ops_done)
{
    uint8_t c3c = m->ram[0x3C];
    if (c3c != 0) {
        if (!(c3c & 0x80u)) {
            if (!(m->ram[0x3B] & 0x80u) || (x & 0x04u)) {
                music_pitch_tick_8dbb(m, x);
                return;
            }
        } else {
            if (!(x & 0x04u)) {
                music_pitch_tick_8dbb(m, x);
                return;
            }
        }
    } else if (!(m->ram[0x3B] & 0x80u)) {
        music_pitch_tick_8dbb(m, x);
        return;
    }

    if (--m->ram[0x0302u + x] != 0)
        return;

    m->ram[0x03A1u + x] = 0x00;
    uint8_t a = m->ram[0x03A3u + x];
    if (!(a & 0x80u)) {
        a ^= m->ram[0x03A4u + x];
        m->ram[0x03A4u + x] = a;
        music_set_vol_910f(m, x, a);
        m->ram[0x0393u + x] = 0x00;
    }
    a = m->ram[0x0371u + x];
    if (a != 0) {
        m->ram[0x0352u + x] = (uint8_t)(a & 0x7Fu);
        m->ram[0x0393u + x] = 0x01;
        m->ram[0x0353u + x] = m->ram[0x0392u + x];
    }
    m->ram[0x3D] = m->ram[0x0303u + x];
    m->ram[0x3E] = m->ram[0x0304u + x];
    music_read_stream_8d58(m, x, ops_done);
}

static void sfx_channel_tick_8f55(M6 *m, uint8_t x, int *ops_done)
{
    uint8_t a = m->ram[0x0312u + x];
    if (a >= 0x10u) {
        m->ram[0x0312u + x] = (uint8_t)(a - 0x10u);
        return;
    }
    a = (uint8_t)((a - 0x10u) << 4);
    m->ram[0x3F] = a;
    m->ram[0x0312u + x] = (uint8_t)(a | m->ram[0x0312u + x]);
    m->ram[0x3D] = m->ram[0x0313u + x];
    m->ram[0x3E] = m->ram[0x0314u + x];
    uint8_t y = 0x00;

    for (;;) {
        a = rd3d(m, y);
        if (a == 0) {
            m->ram[0x0311u + x] = 0x00;
            if (m->ram[0x0301u + x] != 0) {
                music_write_regs_impl(m, x, 1);
                return;
            }
            bus_write(m, (uint16_t)(0x4000u + x), 0x10);
            return;
        }
        if (a >= 0x10u) {
            m->ram[0x3F] = (uint8_t)(a >> 4);
            uint8_t r0 = (uint8_t)((m->ram[0x0331u + x] & 0xF0u) | m->ram[0x3F]);
            m->ram[0x0331u + x] = r0;
            bus_write(m, (uint16_t)(0x4000u + x), r0);
            bus_write(m, (uint16_t)(0x4001u + x), m->ram[0x0332u + x]);
            uint8_t hi = (uint8_t)(rd3d(m, y) & 0x07u);
            m->ram[0x3F] = hi;
            if ((m->ram[0x0334u + x] & 0x07u) != hi) {
                uint8_t r3 = (uint8_t)((m->ram[0x0334u + x] & 0xF8u) | hi);
                m->ram[0x0334u + x] = r3;
                bus_write(m, (uint16_t)(0x4003u + x), r3);
            }
            y++;
            uint8_t lo = rd3d(m, y);
            m->ram[0x0333u + x] = lo;
            bus_write(m, (uint16_t)(0x4002u + x), lo);
            unsigned s = (unsigned)y + m->ram[0x3D] + 1u;
            m->ram[0x0313u + x] = (uint8_t)s;
            m->ram[0x0314u + x] = (uint8_t)(m->ram[0x3E] + (s > 0xFFu));
            return;
        }
        int r = exec_stream_opcode(m, x, a, &y, ops_done);
        if (r == 3)
            continue;
        return;
    }
}

void b3_music_write_channel_regs(M6 *m) { music_write_regs_impl(m, m->x, 1); }
void b3_music_update_pitch_and_env(M6 *m) { music_mod_update_impl(m, m->x, 0); }
void b3_music_clear_slide_and_update(M6 *m) { m->ram[0x03A1u + m->x] = 0x00; music_mod_update_impl(m, m->x, 0); }
void b3_music_tick_pitch_slide(M6 *m) { music_pitch_tick_8dbb(m, m->x); }
void b3_load_entity_pointer_and_process_level_load(M6 *m) { int n = 0; music_read_stream_8d58(m, m->x, &n); m15_delay_cycles(m, 140 + n * 55); }
void b3_update_music_stream(M6 *m) { int n = 0; music_channel_tick_8cfb(m, m->x, &n); m15_delay_cycles(m, 120 + n * 55); }
void b3_sfx_write_channel_regs(M6 *m) { int n = 0; sfx_channel_tick_8f55(m, m->x, &n); m15_delay_cycles(m, 95 + n * 45); }

void b3_sound_driver_tick(M6 *m)
{
    unsigned sum = (unsigned)m->ram[0x39] + m->ram[0x3A];
    uint8_t carry = (sum > 0xFFu);
    uint8_t res = (uint8_t)sum;
    m->ram[0x39] = res;
    m->ram[0x3B] = (uint8_t)((res >> 1) | (carry << 7));

    int active_ch = 0, ops_done = 0;
    for (uint8_t x = 0; x < 0x10u; x = (uint8_t)(x + 4u)) {
        if (m->ram[0x0301u + x] != 0) {
            active_ch++;
            music_channel_tick_8cfb(m, x, &ops_done);
        }
        if (m->ram[0x0311u + x] != 0) {
            active_ch++;
            sfx_channel_tick_8f55(m, x, &ops_done);
        }
    }

    uint8_t x = 0x10;
    if (m->ram[0x3C] != 0) {
        x = (m->ram[0x3B] & 0x80u) ? 0x81u : 0x01u;
        m->ram[0x3C] = x;
    }
    m->x = x;
    m15_delay_cycles(m, 110 + active_ch * 135 + ops_done * 55);
}

void b3_sound_driver_tick_entry(M6 *m)
{
    b3_sound_driver_tick(m);
}

/* ---- Native C hardware shell (b3_pcm_drums.c) ---- */
/* M15_SHELL: bank 3 $8009 $8018 $801B $896B $8977 $8AF5 $8AFC $8B8D $8BF3 */
/* Private M15 native C hardware-shell implementation of Bank 3 $4011 PCM drum synthesizers
 * (kick $8AFC, tom $8B8D, snare $8BF3 + dispatchers $896B/$8977 + exit $8AF5).
 * Never commit or ship (lives in gitignored private/m6/shell/). */


static uint8_t pcm_rng(M6 *m, uint8_t *carry)
{
    unsigned sum;
    uint8_t a, old_c;
    a = (uint8_t)(m->ram[0x2C] ^ m->ram[0x2F]);
    sum = (unsigned)a + (unsigned)m->ram[0x2E] + *carry;
    *carry = (sum > 0xFFu);
    a = (uint8_t)sum;
    m->ram[0x2D] = a;
    a = m->ram[0x2E];
    old_c = *carry;
    *carry = (a >> 7) & 1;
    a = (uint8_t)((a << 1) | old_c);
    sum = (unsigned)a - (unsigned)m->ram[0x2F] - (unsigned)(1u - *carry);
    *carry = (sum < 0x100u);
    a = (uint8_t)sum;
    m->ram[0x2E] = a;
    a ^= m->ram[0x2D];
    m->ram[0x2C] = a;
    return a;
}

static void pcm_out(M6 *m, uint8_t a, uint8_t *carry)
{
    uint8_t shift = (m->ram[0x4B] >= 0xA9u && m->ram[0x4B] <= 0xACu) ? (uint8_t)(0xACu - m->ram[0x4B]) : 0u;
    uint8_t k;
    for (k = 0; k < shift; k++) {
        *carry = a & 1;
        a >>= 1;
    }
    bus_write(m, 0x4011, a);
    {
        int d = m->ram[0x45] ? (int)m->ram[0x45] : 256;
        m15_delay_cycles(m, d * 5 + 27);
    }
    m->ram[0x2F]++;
    if (!(m->ram[0x59] & 0x80u)) {
        if (m->ram[0x59] == 0) {
            if ((m->ram[0x57] & bus_read(m, 0x2002)) != 0) {
                bus_write(m, 0x2000, 0x80);
                m->ram[0x09] = 0x00;
                m->ram[0x57] = 0x00;
                m->ram[0x59]--;
            }
        } else {
            m->ram[0x59]--;
        }
    }
}

static void run_kick(M6 *m, uint8_t c)
{
    uint8_t y = 0x54, a, x;
    unsigned sum;
    do {
        a = pcm_rng(m, &c);
        a &= 0x0Fu;
        sum = (unsigned)a + 0x3Cu + c;
        c = (sum > 0xFFu);
        a = (uint8_t)sum;
        pcm_out(m, a, &c);
        y--;
    } while (y != 0);

    m->ram[0x49] = 0;
    m->ram[0x4A] = 0;
    m->ram[0x4F] = 0;
    m->ram[0x50] = 0;
    m->ram[0x51] = 0;
    m->ram[0x53] = 0;
    m->ram[0x52] = 0xF0;
    m->ram[0x54] = 0x3F;

    for (;;) {
        m->ram[0x56]--;
        if (m->ram[0x56] == 0)
            return;
        x = m->ram[0x47];
        a = m15_rom_read(m, 3, (uint16_t)(0x8AAFu + x));
        m->ram[0x4D] = a;
        a &= 0x7Fu;
        if (a == 0)
            return;
        m->ram[0x4E] = a;
        x++;
        m->ram[0x50] = 0;
        a = m15_rom_read(m, 3, (uint16_t)(0x8AAFu + x));
        if (a & 0x80u) {
            m->ram[0x50]--;
            a = (uint8_t)(0x80u - a);
        }
        x++;
        m->ram[0x47] = x;
        {
            uint8_t d = m->ram[0x4D];
            c = (d >> 7) & 1;
            m->ram[0x4D] = (uint8_t)(d << 1);
            {
                uint8_t old_c = c;
                c = (a >> 7) & 1;
                a = (uint8_t)((a << 1) | old_c);
            }
            {
                uint8_t v50 = m->ram[0x50];
                uint8_t old_c = c;
                c = (v50 >> 7) & 1;
                m->ram[0x50] = (uint8_t)((v50 << 1) | old_c);
            }
            c = (a >> 7) & 1;
            a <<= 1;
            {
                uint8_t v50 = m->ram[0x50];
                uint8_t old_c = c;
                c = (v50 >> 7) & 1;
                m->ram[0x50] = (uint8_t)((v50 << 1) | old_c);
            }
            c = (a >> 7) & 1;
            a <<= 1;
            {
                uint8_t v50 = m->ram[0x50];
                uint8_t old_c = c;
                c = (v50 >> 7) & 1;
                m->ram[0x50] = (uint8_t)((v50 << 1) | old_c);
            }
        }
        m->ram[0x4F] = a;
        sum = (unsigned)m->ram[0x4A] + (unsigned)m->ram[0x48] + c;
        c = (sum > 0xFFu);
        m->ram[0x4A] = (uint8_t)sum;
        if (c)
            m->ram[0x49]++;

        do {
            m->ram[0x4E]--;
            if (!(m->ram[0x4E] & 0x80u)) {
                sum = (unsigned)m->ram[0x51] + (unsigned)m->ram[0x4F];
                c = (sum > 0xFFu);
                m->ram[0x51] = (uint8_t)sum;
                sum = (unsigned)m->ram[0x52] + (unsigned)m->ram[0x50] + c;
                c = (sum > 0xFFu);
                m->ram[0x52] = (uint8_t)sum;
            }
            sum = (unsigned)m->ram[0x51] + (unsigned)m->ram[0x53];
            c = (sum > 0xFFu);
            m->ram[0x53] = (uint8_t)sum;
            a = m->ram[0x54];
            m->ram[0x4D] = a;
            sum = (unsigned)a + (unsigned)m->ram[0x52] + c;
            c = (sum > 0xFFu);
            a = (uint8_t)sum;
            m->ram[0x54] = a;
            pcm_out(m, (uint8_t)(a ^ m->ram[0x49]), &c);
        } while (((m->ram[0x54] ^ m->ram[0x4D]) & 0x40u) == 0);
    }
}

static void run_tom(M6 *m, uint8_t a_in, uint8_t c)
{
    uint8_t a, x;
    m->ram[0x4A] = 0x00;
    m->ram[0x49] = (a_in == 0) ? 0x1Fu : 0x0Fu;
    m->ram[0x54] = 0x3F;

    for (;;) {
        m->ram[0x56]--;
        if (m->ram[0x56] == 0)
            return;
        x = m->ram[0x47];
        a = m15_rom_read(m, 3, (uint16_t)(0x89D1u + x));
        if (a == 0) {
            a = m15_rom_read(m, 3, (uint16_t)(0x89D2u + x));
            if (a == 0)
                return;
            m->ram[0x50] = a;
            x = (uint8_t)(x + 2);
            a = m15_rom_read(m, 3, (uint16_t)(0x89D1u + x));
        }
        m->ram[0x4E] = (uint8_t)(a & m->ram[0x49]);
        a = m15_rom_read(m, 3, (uint16_t)(0x89D1u + x));
        x++;
        m->ram[0x47] = x;
        a >>= 4;
        if (m->ram[0x49] != 0x0Fu)
            a >>= 1;
        m->ram[0x52] = (uint8_t)(a ^ m->ram[0x4A]);
        m->ram[0x4A] ^= 0xFFu;

        do {
            unsigned sum = (unsigned)m->ram[0x52] + (unsigned)m->ram[0x54];
            c = (sum > 0xFFu);
            m->ram[0x54] = (uint8_t)sum;
            a = pcm_rng(m, &c);
            a = (uint8_t)((a & m->ram[0x50]) ^ m->ram[0x54]);
            pcm_out(m, a, &c);
            m->ram[0x4E]--;
        } while (!(m->ram[0x4E] & 0x80u));
    }
}

static void run_snare(M6 *m, uint8_t c)
{
    uint8_t a, x;
    unsigned sum;
    for (;;) {
        m->ram[0x56]--;
        if (m->ram[0x56] == 0)
            return;
        x = m->ram[0x47];
        a = m15_rom_read(m, 3, (uint16_t)(0x8A8Du + x));
        if (a == 0)
            return;
        m->ram[0x52] = a;
        m->ram[0x4F] = m15_rom_read(m, 3, (uint16_t)(0x8A8Eu + x));
        m->ram[0x4E] = m15_rom_read(m, 3, (uint16_t)(0x8A8Fu + x));
        m->ram[0x47] = (uint8_t)(x + 3);

        do {
            m->ram[0x4D] = 0x7Fu;
            a = m->ram[0x52];
            for (;;) {
                c = (a >> 7) & 1;
                a <<= 1;
                if (a & 0x80u)
                    break;
                c = m->ram[0x4D] & 1;
                m->ram[0x4D] >>= 1;
                if (c)
                    break;
            }
            a = (uint8_t)(pcm_rng(m, &c) & m->ram[0x4D]);
            do {
                sum = (unsigned)a - (unsigned)m->ram[0x52] - (unsigned)(1u - c);
                c = (sum < 0x100u);
                a = (uint8_t)sum;
            } while (c);
            sum = (unsigned)a + (unsigned)m->ram[0x52] + c;
            c = (sum > 0xFFu);
            m->ram[0x4D] = (uint8_t)sum;
            a = (uint8_t)(m->ram[0x52] ^ 0x7Fu);
            c = a & 1;
            a >>= 1;
            sum = (unsigned)a + (unsigned)m->ram[0x4D] + c;
            c = (sum > 0xFFu);
            pcm_out(m, (uint8_t)sum, &c);
            sum = (unsigned)m->ram[0x51] - (unsigned)m->ram[0x4F] - (unsigned)(1u - c);
            c = (sum < 0x100u);
            m->ram[0x51] = (uint8_t)sum;
            if (!c)
                m->ram[0x52]--;
            m->ram[0x4E]--;
        } while (m->ram[0x4E] != 0);
    }
}

static void pcm_dispatch(M6 *m, uint8_t kind, uint8_t c)
{
    uint8_t y = kind;
    m->ram[0x56] = m->ram[0x55];
    m->ram[0x47] = m15_rom_read(m, 3, (uint16_t)(0x8995u + y));
    y--;
    if (y == 0) {
        run_kick(m, c);
        return;
    }
    y--;
    if (y == 0) {
        run_snare(m, c);
        return;
    }
    run_tom(m, m->ram[0x47], c);
}

void b3_sub_896b(M6 *m)
{
    m->ram[0x4B] = 0xAC;
    m->ram[0x4C] = 0x89;
    pcm_dispatch(m, (uint8_t)(m->ram[0x46] & 0x7Fu), 0);
}

void b3_sub_8977(M6 *m)
{
    uint8_t a = (uint8_t)(m->ram[0x46] & 0x7Fu);
    m->ram[0x46] = a;
    pcm_dispatch(m, a, m->c);
}

void b3_sub_8009(M6 *m) { b3_sub_896b(m); }
void b3_sub_8018(M6 *m) { b3_sub_8977(m); }
void b3_sub_801b(M6 *m) { b3_sub_8977(m); }

/* ---- Native C hardware shell (b3_sfx_queue.c) ---- */
/* M15_SHELL: bank 3 $800C $800F $8012 $8015 */
/* Private M15 native C implementation of Bank 3 SFX channel queue entry points ($800C/$800F/$8012/$8015 -> $8EEE..$8F54).
 * Pure RAM+ROM, straight-line, zero hardware I/O. Never commit or ship (lives in gitignored private/m6/shell/). */

static void sfx_queue_ch(M6 *m, uint8_t x)
{
    uint8_t a = m->ram[0x3F];
    uint8_t prev = m->ram[0x0311u + x];
    uint8_t y = m->y;
    uint8_t c = (a >= prev);
    uint8_t z = (a == prev);
    uint8_t n = (uint8_t)((uint8_t)(a - prev) >> 7) & 1u;
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n;
        return;
    }
    uint8_t saved_a = a;
    uint8_t saved_1d = m->ram[0x1D];
    uint8_t saved_1e = m->ram[0x1E];
    y = (uint8_t)(a & 0xFEu);
    m->ram[0x0311u + x] = 0x00;
    uint8_t lo = m15_rom_read(m, 3, (uint16_t)(0x944Du + y));
    uint8_t hi = m15_rom_read(m, 3, (uint16_t)(0x944Eu + y));
    uint16_t ptr = (uint16_t)lo | ((uint16_t)hi << 8);
    m->ram[0x0361u + x] = 0x00;
    uint8_t b0 = bus_read(m, ptr);
    m->ram[0x0312u + x] = (uint8_t)(b0 & 0x0Fu);
    m->ram[0x0331u + x] = (uint8_t)(b0 & 0xF0u);
    m->ram[0x0332u + x] = bus_read(m, (uint16_t)(ptr + 1u));
    m->ram[0x0334u + x] = bus_read(m, (uint16_t)(ptr + 2u));
    unsigned sum = (unsigned)lo + 3u; /* y=2, sec, adc $1D */
    c = (sum > 0xFFu);
    m->ram[0x0313u + x] = (uint8_t)sum;
    m->ram[0x0314u + x] = (uint8_t)(hi + c);
    m->ram[0x1E] = saved_1e;
    m->ram[0x1D] = saved_1d;
    m->ram[0x0311u + x] = saved_a;
    m->a = saved_a;
    m->x = x;
    m->y = 0x02;
    m->c = c;
    m->z = (saved_a == 0);
    m->n = (saved_a >> 7) & 1u;
}

void b3_queue_sfx_ch0(M6 *m) { sfx_queue_ch(m, 0x00); }
void b3_queue_sfx_ch1(M6 *m) { sfx_queue_ch(m, 0x04); }
void b3_queue_sfx_ch2(M6 *m) { sfx_queue_ch(m, 0x08); }
void b3_queue_sfx_ch3(M6 *m) { sfx_queue_ch(m, 0x0C); }

/* ---- Native C hardware shell (b3_wave10_music_init.c) ---- */
/* M15_SHELL: bank 3 GAMEPLAY $8C5E */
/* Private M15 Wave 10 native C Bank 3 Dave Wise song track initializer ($8C5E -> unblocks 14 Bank 3 routines!).
 * Never commit or ship (lives in gitignored private/m6/shell/). */


void b3_init_music_track(M6 *m)
{
    uint8_t song = RAM(unknown_0039);
    uint8_t y = song;
    RAM(tmp_3f) = (uint8_t)(song << 3);
    RAM(unknown_0039) = 0x00u;
    RAM(unknown_0055) = 0x00u;
    RAM(unknown_0048) = 0x00u;

    uint8_t tempo = m15_rom_read(m, 3, (uint16_t)(0x9D89u + y));
    RAM(unknown_003a) = (uint8_t)(tempo & 0xFEu);
    RAM(unknown_003c) = (uint8_t)(tempo & 0x01u);

    m->a = 0x03u;
    m->x = 0x00u;
    m->y = y;
    b3_sub_899a(m);

    uint8_t x = 0x00u;
    y = m->y;
    do {
        RAM(unknown_0301 + x) = y;
        y = RAM(tmp_3f);
        RAM(music_ch_ptr_lo + x) = m15_rom_read(m, 3, (uint16_t)(0x9DA1u + y));
        RAM(music_ch_ptr_hi + x) = m15_rom_read(m, 3, (uint16_t)(0x9DA2u + y));
        RAM(music_ch_timer + x) = 0x01u;
        RAM(ent_state_counter + x) = 0xFDu;
        RAM(unknown_0351 + x) = 0x00u;
        RAM(unknown_0361 + x) = 0x00u;
        RAM(unknown_03a1 + x) = 0x00u;
        RAM(unknown_0354 + x) = 0x00u;
        RAM(unknown_0371 + x) = 0x00u;
        RAM(ent_player_active + x) = 0x00u;
        RAM(unknown_03a4 + x) = 0x00u;
        RAM(unknown_03a3 + x) = 0x80u;
        y = (uint8_t)(y + 2u);
        RAM(tmp_3f) = y;
        x = (uint8_t)(x + 4u);
    } while (x < 0x10u);

    m->a = 0x80u;
    m->x = x;
    m->y = y;
    m->c = 1u;
    m->z = 1;
    m->n = 0;
    m15_delay_cycles(m, 410);
}

/* ---- Native C hardware shell (b3_wave17_pure.c) ---- */
/* M15_SHELL: bank 3 GAMEPLAY $8EC5 */
/* Wave 17 (Bank 3 gameplay-safe): music_write_regs_branch_or_rts ($8EC5) -> 7/8 banks 100% real code in C11! */

void b3_music_write_regs_branch_or_rts(M6 *m)
{
    uint8_t a;
    unsigned diff;
    if (!m->z)
        return;
    a = (uint8_t)((RAM(music_apu_ctrl + m->x) & 0xE0u) | RAM(unknown_0352 + m->x));
    bus_write(m, (uint16_t)(0x4000u + m->x), a);
    a = RAM(unknown_0323 + m->x);
    bus_write(m, (uint16_t)(0x4002u + m->x), a);
    a = RAM(unknown_0324 + m->x);
    diff = (unsigned)a - (unsigned)RAM(0x0040u);
    m->a = a;
    m->c = (diff < 0x100u) ? 1u : 0u;
    m->z = ((uint8_t)diff == 0);
    m->n = ((uint8_t)diff >> 7) & 1u;
    if (!m->z)
        bus_write(m, (uint16_t)(0x4003u + m->x), a);
}
