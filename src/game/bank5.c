/* M15 Bank 5 native C routines (generated from verified M6 C; contains no ROM data). */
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

/* Forward declarations for all routines in bank 5 */
void b5_apply_stage1_floor_height(M6 *m);
void b5_begin_entity_pit_fall(M6 *m);
void b5_calc_entity_rel_speed_and_dir(M6 *m);
void b5_calc_metatile_map_ptr(M6 *m);
void b5_calc_stage2_ship_entity_z_diff(M6 *m);
void b5_calc_stage4_player_dir_from_joy(M6 *m);
void b5_calc_stage_floor_table_ptr(M6 *m);
void b5_calc_wrapped_nametable_tile_addr(M6 *m);
void b5_call_vram_blit_and_return_bank0(M6 *m);
void b5_check_entity_floor_and_pit(M6 *m);
void b5_check_entity_z_threshold_and_call_handler(M6 *m);
void b5_check_scroll_strip_attr_bounds(M6 *m);
void b5_check_stage1_ship_entity_x_alignment(M6 *m);
void b5_check_stage2_stage8_floor_drop(M6 *m);
void b5_check_stage3_shaft_entity_flags_and_call_handler(M6 *m);
void b5_check_stage3_shaft_entity_z_and_call_handler(M6 *m);
void b5_check_stage4_asteroid_wall_collision(M6 *m);
void b5_check_stage5_entity_flag_and_call_handler(M6 *m);
void b5_check_stage5_entity_state_and_call_handler(M6 *m);
void b5_check_stage_climbable_tile_entry(M6 *m);
void b5_check_stage_floor_drop_done(M6 *m);
void b5_clamp_entity_x_for_boss_tether(M6 *m);
void b5_clamp_entity_y_to_table_bounds(M6 *m);
void b5_clamp_player_y_on_stage2_ledge(M6 *m);
void b5_clamp_stage1_player_min_x(M6 *m);
void b5_clamp_stage1_ship_entity_x_and_speed(M6 *m);
void b5_clear_entity_climb_on_tether_land(M6 *m);
void b5_code_83ae(M6 *m);
void b5_code_ad80(M6 *m);
void b5_code_b209(M6 *m);
void b5_code_b4fe(M6 *m);
void b5_continue_metatile_collision_scan(M6 *m);
void b5_decelerate_entity_speed(M6 *m);
void b5_decompress_chr_rle_done(M6 *m);
void b5_decompress_chr_rle_emit_run(M6 *m);
void b5_decompress_chr_rle_inc_src_hi(M6 *m);
void b5_decompress_chr_rle_next_chunk(M6 *m);
void b5_decompress_chr_rle_start_run(M6 *m);
void b5_decompress_chr_rle_table_entry(M6 *m);
void b5_delay_x_loop_b5(M6 *m);
void b5_dispatch_b5_slot03_nt_scroll_strip(M6 *m);
void b5_dispatch_b5_slot06_init_entity_state(M6 *m);
void b5_dispatch_b5_slot09_load_entity_xy(M6 *m);
void b5_dispatch_b5_slot0c_decompress_chr_rle(M6 *m);
void b5_dispatch_b5_slot0f_calc_rel_speed(M6 *m);
void b5_dispatch_b5_slot12_floor_check(M6 *m);
void b5_dispatch_b5_slot15_init_entity_z_from_cam(M6 *m);
void b5_dispatch_b5_slot18_stage4_wall_collide(M6 *m);
void b5_dispatch_b5_slot1b_prep_nt_scroll_strip(M6 *m);
void b5_dispatch_b5_slot1e_load_stage4_ent_state(M6 *m);
void b5_dispatch_b5_slot21_stage1_vram_tile_step(M6 *m);
void b5_dispatch_b5_slot24_stage4_players_update(M6 *m);
void b5_dispatch_b5_slot27_stage4_players_update(M6 *m);
void b5_dispatch_b5_slot2a_stage4_ship_physics(M6 *m);
void b5_dispatch_stage6_hall_collision(M6 *m);
void b5_e_8342(M6 *m);
void b5_e_8384(M6 *m);
void b5_e_a21d(M6 *m);
void b5_e_a236(M6 *m);
void b5_e_a24f(M6 *m);
void b5_e_a2e3(M6 *m);
void b5_e_ac6c(M6 *m);
void b5_e_ad1d(M6 *m);
void b5_e_ad23(M6 *m);
void b5_e_ad55(M6 *m);
void b5_e_adaf(M6 *m);
void b5_e_af42(M6 *m);
void b5_e_af97(M6 *m);
void b5_e_afb9(M6 *m);
void b5_e_afbe(M6 *m);
void b5_e_afcb(M6 *m);
void b5_e_b080(M6 *m);
void b5_e_b086(M6 *m);
void b5_e_b0ef(M6 *m);
void b5_e_b0f0(M6 *m);
void b5_e_b254(M6 *m);
void b5_e_b337(M6 *m);
void b5_e_b875(M6 *m);
void b5_e_ba12(M6 *m);
void b5_e_ba18(M6 *m);
void b5_e_ba99(M6 *m);
void b5_enforce_boss_tether_distance(M6 *m);
void b5_eval_stage_slope_carry_hi(M6 *m);
void b5_eval_stage_slope_offset(M6 *m);
void b5_fetch_scroll_strip_metatile_ptr(M6 *m);
void b5_init_entity_state_index_and_load_fields(M6 *m);
void b5_init_entity_z_and_x_from_camera(M6 *m);
void b5_jump_check_stage_floor_drop(M6 *m);
void b5_jump_update_stage4_background_data(M6 *m);
void b5_land_entity_on_stage_metatile_floor(M6 *m);
void b5_load_entity_xy_from_stage_table(M6 *m);
void b5_load_entity_z_and_x_ptrs(M6 *m);
void b5_load_stage4_entity_state(M6 *m);
void b5_loc_8323(M6 *m);
void b5_loc_83a1(M6 *m);
void b5_loc_83ae(M6 *m);
void b5_loc_83b0(M6 *m);
void b5_loc_9d7c(M6 *m);
void b5_loc_9da1(M6 *m);
void b5_loc_9e06(M6 *m);
void b5_loc_a21e(M6 *m);
void b5_loc_ad94(M6 *m);
void b5_loc_aec9(M6 *m);
void b5_loc_aed1(M6 *m);
void b5_loc_af49(M6 *m);
void b5_loc_b120(M6 *m);
void b5_loc_b261(M6 *m);
void b5_loc_b4fe(M6 *m);
void b5_loc_ba8c(M6 *m);
void b5_lookup_stage_metatile_collision_type(M6 *m);
void b5_merge_scroll_strip_attr_nibbles(M6 *m);
void b5_nudge_entity_x_from_left_bound(M6 *m);
void b5_nudge_stage1_entity_near_center(M6 *m);
void b5_pack_scroll_strip_attr_buffer(M6 *m);
void b5_prep_nametable_scroll_strip(M6 *m);
void b5_record_floor_contact_and_advance(M6 *m);
void b5_snap_entity_z_to_next_tile_row(M6 *m);
void b5_snap_stage2_entity_x_and_vel_y(M6 *m);
void b5_stage2_ship_z_check_noop(M6 *m);
void b5_stage4_players_collide_by_joy(M6 *m);
void b5_stage4_players_collide_by_speed(M6 *m);
void b5_stage_floor_check_b3df(M6 *m);
void b5_step_metatile_row_up_and_continue(M6 *m);
void b5_store_clamped_stage1_player_x(M6 *m);
void b5_store_stage4_slot_and_restore_xy(M6 *m);
void b5_sub_8003(M6 *m);
void b5_sub_8012(M6 *m);
void b5_sub_802d(M6 *m);
void b5_sub_8077(M6 *m);
void b5_sub_80bb(M6 *m);
void b5_sub_80ea(M6 *m);
void b5_sub_831e(M6 *m);
void b5_sub_8322(M6 *m);
void b5_sub_839e(M6 *m);
void b5_sub_840e(M6 *m);
void b5_sub_8415(M6 *m);
void b5_sub_850e(M6 *m);
void b5_sub_9d68(M6 *m);
void b5_sub_9f08(M6 *m);
void b5_sub_a274(M6 *m);
void b5_sub_a452(M6 *m);
void b5_sub_acfa(M6 *m);
void b5_sub_ada4(M6 *m);
void b5_sub_af5e(M6 *m);
void b5_sub_b0e9(M6 *m);
void b5_sub_b13d(M6 *m);
void b5_sub_b143(M6 *m);
void b5_sub_b1cd(M6 *m);
void b5_sub_b1d0(M6 *m);
void b5_sub_b24b(M6 *m);
void b5_sub_b2f5(M6 *m);
void b5_sub_b4c3(M6 *m);
void b5_sub_b501(M6 *m);
void b5_sub_b79f(M6 *m);
void b5_sub_ba8e(M6 *m);
void b5_sub_fe1d(M6 *m);
void b5_sub_fe26(M6 *m);
void b5_sub_row_stride_from_metatile_ptr(M6 *m);
void b5_swap_stage4_collide_winner_slot(M6 *m);
void b5_toggle_climbable_tile_grab(M6 *m);
void b5_toggle_stage2_entity_climb_flag(M6 *m);
void b5_trigger_stage8_floor_drop(M6 *m);
void b5_update_attack_id_and_process_entity_state(M6 *m);
void b5_update_entity_attack_id_and_timer_bits(M6 *m);
void b5_update_noise_volume_and_frequency(M6 *m);
void b5_update_stage1_floor_collision(M6 *m);
void b5_update_stage1_vram_tile_queue_step(M6 *m);
void b5_update_stage2_ship_entity_z_state(M6 *m);
void b5_update_stage2_ship_sprite_buffer(M6 *m);
void b5_update_stage2_slope_and_scroll_gate(M6 *m);
void b5_update_stage3_shaft_entity_collision_buffer(M6 *m);
void b5_update_stage3_shaft_entity_data(M6 *m);
void b5_update_stage3_shaft_entity_x_and_call_handler(M6 *m);
void b5_update_stage3_shaft_entity_z_threshold(M6 *m);
void b5_update_stage3_stage5_metatile_collision(M6 *m);
void b5_update_stage4_background_data(M6 *m);
void b5_update_stage4_players_input_and_collide(M6 *m);
void b5_update_stage4_ship_physics(M6 *m);
void b5_update_stage4_space_entity_sprite_depth(M6 *m);
void b5_update_stage4_thruster_noise_loop(M6 *m);
void b5_update_stage4_thruster_noise_sfx(M6 *m);
void b5_update_stage6_entity_x_and_clamp_y(M6 *m);
void b5_update_stage6_red_hall_entity_x_and_move_dir(M6 *m);
void b5_vram_stack_blit_dispatch(M6 *m);
void b5_wait_ppu_sync_delay_48(M6 *m);

void b5_loc_a215(M6 *m);
void b5_loc_ad6b(M6 *m);
void b5_loc_ae61(M6 *m);
void b5_loc_b4eb(M6 *m);
void b5_sub_acfb(M6 *m);
void b5_sub_b412(M6 *m);
void b5_unknown_a35e(M6 *m);

void b5_code_83ae(M6 *m) { b5_loc_83ae(m); }
void b5_code_ad80(M6 *m) { b5_snap_stage2_entity_x_and_vel_y(m); }
void b5_code_b209(M6 *m) { b5_toggle_climbable_tile_grab(m); }
void b5_code_b4fe(M6 *m) { b5_loc_b4fe(m); }
void b5_e_8342(M6 *m) { m6_call(m, 0x8342u); }
void b5_e_8384(M6 *m) { m6_call(m, 0x8384u); }
void b5_e_a21d(M6 *m) { (void)m; }
void b5_e_a236(M6 *m) { m6_call(m, 0xA236u); }
void b5_e_a24f(M6 *m) { m6_call(m, 0xA24Fu); }
void b5_e_a2e3(M6 *m) { m6_call(m, 0xA2E3u); }
void b5_e_ac6c(M6 *m) { m6_call(m, 0xAC6Cu); }
void b5_e_ad1d(M6 *m) { m6_call(m, 0xAD1Du); }
void b5_e_ad23(M6 *m) { m6_call(m, 0xAD23u); }
void b5_e_ad55(M6 *m) { m6_call(m, 0xAD55u); }
void b5_e_adaf(M6 *m) { m6_call(m, 0xADAFu); }
void b5_e_af42(M6 *m) { m6_call(m, 0xAF42u); }
void b5_e_af97(M6 *m) { m6_call(m, 0xAF97u); }
void b5_e_afb9(M6 *m) { m6_call(m, 0xAFB9u); }
void b5_e_afbe(M6 *m) { m6_call(m, 0xAFBEu); }
void b5_e_afcb(M6 *m) { m6_call(m, 0xAFCBu); }
void b5_e_b080(M6 *m) { m6_call(m, 0xB080u); }
void b5_e_b086(M6 *m) { m6_call(m, 0xB086u); }
void b5_e_b0ef(M6 *m) { m6_call(m, 0xB0EFu); }
void b5_e_b0f0(M6 *m) { m6_call(m, 0xB0F0u); }
void b5_e_b254(M6 *m) { m6_call(m, 0xB254u); }
void b5_e_b337(M6 *m) { m6_call(m, 0xB337u); }
void b5_e_b875(M6 *m) { m6_call(m, 0xB875u); }
void b5_loc_8323(M6 *m) { b5_decompress_chr_rle_table_entry(m); }
void b5_loc_83a1(M6 *m) { b5_decompress_chr_rle_start_run(m); }
void b5_loc_83b0(M6 *m) { b5_decompress_chr_rle_emit_run(m); }
void b5_loc_a215(M6 *m) { b5_check_scroll_strip_attr_bounds(m); }
void b5_loc_a21e(M6 *m) { b5_merge_scroll_strip_attr_nibbles(m); }
void b5_loc_ad6b(M6 *m) { b5_clamp_player_y_on_stage2_ledge(m); }
void b5_loc_ad94(M6 *m) { b5_toggle_stage2_entity_climb_flag(m); }
void b5_loc_ae61(M6 *m) { b5_clamp_entity_x_for_boss_tether(m); }
void b5_loc_aec9(M6 *m) { b5_nudge_entity_x_from_left_bound(m); }
void b5_loc_aed1(M6 *m) { b5_enforce_boss_tether_distance(m); }
void b5_loc_af49(M6 *m) { b5_clear_entity_climb_on_tether_land(m); }
void b5_loc_b120(M6 *m) { b5_snap_entity_z_to_next_tile_row(m); }
void b5_loc_b4eb(M6 *m) { b5_clamp_stage1_player_min_x(m); }
void b5_sub_802d(M6 *m) { b5_update_stage4_background_data(m); }
void b5_sub_8077(M6 *m) { b5_calc_entity_rel_speed_and_dir(m); }
void b5_sub_80ea(M6 *m) { b5_vram_stack_blit_dispatch(m); }
void b5_sub_8322(M6 *m) { b5_decompress_chr_rle_done(m); }
void b5_sub_839e(M6 *m) { b5_decompress_chr_rle_next_chunk(m); }
void b5_sub_8415(M6 *m) { b5_load_stage4_entity_state(m); }
void b5_sub_850e(M6 *m) { b5_update_stage1_vram_tile_queue_step(m); }
void b5_sub_9f08(M6 *m) { b5_prep_nametable_scroll_strip(m); }
void b5_sub_a274(M6 *m) { b5_pack_scroll_strip_attr_buffer(m); }
void b5_sub_a452(M6 *m) { b5_init_entity_state_index_and_load_fields(m); }
void b5_sub_acfb(M6 *m) { b5_update_stage2_ship_entity_z_state(m); }
void b5_sub_ada4(M6 *m) { b5_update_stage2_slope_and_scroll_gate(m); }
void b5_sub_af5e(M6 *m) { b5_update_stage3_stage5_metatile_collision(m); }
void b5_sub_b0e9(M6 *m) { b5_record_floor_contact_and_advance(m); }
void b5_sub_b13d(M6 *m) { b5_step_metatile_row_up_and_continue(m); }
void b5_sub_b143(M6 *m) { b5_sub_row_stride_from_metatile_ptr(m); }
void b5_sub_b1cd(M6 *m) { b5_continue_metatile_collision_scan(m); }
void b5_sub_b1d0(M6 *m) { b5_jump_check_stage_floor_drop(m); }
void b5_sub_b24b(M6 *m) { b5_check_stage5_entity_flag_and_call_handler(m); }
void b5_sub_b2f5(M6 *m) { b5_begin_entity_pit_fall(m); }
void b5_sub_b412(M6 *m) { b5_calc_stage_floor_table_ptr(m); }
void b5_sub_b4c3(M6 *m) { b5_nudge_stage1_entity_near_center(m); }
void b5_sub_b501(M6 *m) { b5_update_stage1_floor_collision(m); }
void b5_sub_b79f(M6 *m) { b5_clamp_entity_y_to_table_bounds(m); }
void b5_sub_ba8e(M6 *m) { b5_check_stage4_asteroid_wall_collision(m); }
void b5_sub_fe1d(M6 *m) { b5_decelerate_entity_speed(m); }
void b5_sub_fe26(M6 *m) { b5_update_stage4_ship_physics(m); }
void b5_unknown_a35e(M6 *m) { b5_calc_wrapped_nametable_tile_addr(m); }

/* sub_8006 (bank 5 $8006-$8008) */
void b5_dispatch_b5_slot06_init_entity_state(M6 *m) {
    b5_sub_a452(m);
}

/* sub_8009 (bank 5 $8009-$800B) */
void b5_dispatch_b5_slot09_load_entity_xy(M6 *m)
{
    b5_load_entity_xy_from_stage_table(m);
}

/* sub_800c (bank 5 $800C-$800E) */
void b5_dispatch_b5_slot0c_decompress_chr_rle(M6 *m)
{
    b5_loc_8323(m);
}

/* sub_800f (bank 5 $800F-$8011) */
void b5_dispatch_b5_slot0f_calc_rel_speed(M6 *m)
{
    b5_sub_8077(m);
}

/* sub_8015 (bank 5 $8015-$8017) */
void b5_dispatch_b5_slot15_init_entity_z_from_cam(M6 *m)
{
    b5_e_b337(m);
}

/* sub_8018 (bank 5 $8018-$801A) */
void b5_dispatch_b5_slot18_stage4_wall_collide(M6 *m)
{
    b5_e_ba99(m);
}

/* sub_801b (bank 5 $801B-$801D) */
void b5_dispatch_b5_slot1b_prep_nt_scroll_strip(M6 *m)
{
    b5_sub_9f08(m);
}

/* sub_801e (bank 5 $801E-$8020) */
void b5_dispatch_b5_slot1e_load_stage4_ent_state(M6 *m) {
    b5_sub_8415(m);
    return;
}

/* sub_8021 (bank 5 $8021-$8023) */
void b5_dispatch_b5_slot21_stage1_vram_tile_step(M6 *m) {
    // Tail jump to sub_850e
    b5_sub_850e(m);
    return;
}

/* sub_8024 (bank 5 $8024-$8026) */
void b5_dispatch_b5_slot24_stage4_players_update(M6 *m) {
    b5_loc_9da1(m);
    return;
}

/* sub_8027 (bank 5 $8027-$8029) */
void b5_dispatch_b5_slot27_stage4_players_update(M6 *m)
{
    b5_loc_9da1(m);
}

/* sub_802a (bank 5 $802A-$802C) */
void b5_dispatch_b5_slot2a_stage4_ship_physics(M6 *m) {
    // Tail jump to the handler at $FE26
    b5_sub_fe26(m);
    return;
}

/* update_stage4_background_data (bank 5 $802D-$8046) */
void b5_update_stage4_background_data(M6 *m) {
    m->y = 0;
    m->x = 0;
    do {
        m->a = RAM(ent_state_index + m->y);
        bus_write(m, 0x2006, m->a);
        m->a = RAM(ent_0601 + m->y);
        bus_write(m, 0x2006, m->a);
        bus_write(m, 0x2007, m->x);
        m->y += 2;
    } while (m->y != 0x48);
}

/* update_noise_volume_and_frequency (bank 5 $8047-$8076) */
void b5_update_noise_volume_and_frequency(M6 *m) {
    uint8_t a_val = RAM(zp_temp_1b);
    uint8_t c_val = RAM(tmp_1c);
    uint8_t y_val = RAM(unknown_00e9);
    uint8_t d_val = RAM(tmp_1d);
    uint8_t e_val = RAM(tmp_1e);

    // Carry flag from comparing a_val and c_val (inverted borrow)
    uint8_t cmp_carry = (a_val >= c_val);

    // a_val = max(a_val, c_val)
    if (a_val < c_val) {
        a_val = c_val;
    }

    // If y_val is non-zero, add 4 plus the comparison carry
    if (y_val != 0) {
        a_val += 4 + cmp_carry;
    }

    // Set upper nibble to 7 and write to hardware register $400C
    a_val |= 0x70;
    bus_write(m, 0x400C, a_val);

    // Compute sum of tmp_1d and tmp_1e
    a_val = d_val + e_val;

    // If sum is 10 or greater, shift right once
    if (a_val >= 0x0A) {
        a_val >>= 1;
    }

    // If y_val is non-zero, shift right again
    if (y_val != 0) {
        a_val >>= 1;
    }

    // Write result to hardware register $400E
    bus_write(m, 0x400E, a_val);

    // Write constants to hardware registers $400D and $400F
    bus_write(m, 0x400D, 0x18);
    bus_write(m, 0x400F, 0x10);

    // Set final outputs
    m->a = 0x10;
    m->y = y_val;
}

/* sub_8077 (bank 5 $8077-$8092) */
void b5_calc_entity_rel_speed_and_dir(M6 *m)
{
    uint8_t a, x, y, c = 0, tmp;
    unsigned sum;
    uint8_t stk[16];
    int sp = 0;
    x = RAM(zp_temp_1b);
    a = RAM(ent_speed + x);
    tmp = RAM(ent_field_5a2 + x);
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    y = RAM(ent_move_dir + x);
    if (!c) {
        a ^= 0xFF;
        stk[sp++] = a;
        a = y;
        a ^= 0x80;
        y = a;
        a = stk[--sp];
    }
    RAM((uint8_t)(zp_temp_1b + x)) = a;
    a = y;
    RAM((uint8_t)(tmp_1d + x)) = a;
    m->a = a; m->x = x; m->y = y;
}

/* sub_80cc (bank 5 $80CC-$80CE) */
void b5_jump_update_stage4_background_data(M6 *m) {
    // Tail jump to sub_802d
    b5_sub_802d(m);
    return;
}

/* update_stage2_ship_sprite_buffer (bank 5 $82D0-$8301) */
void b5_update_stage2_ship_sprite_buffer(M6 *m) {
    // Configure PPU control register and store the value in zero-page
    bus_write(m, 0x2000, 4);
    RAM(zp_temp_1b) = 4;

    // Derive the pattern table offset from the camera's horizontal position
    m->y = (RAM(camera_x_lo) & 0x18) >> 1;

    // Fetch and write pattern data for four tiles
    for (int i = 0; i < 4; ++i) {
        // Set PPU address high byte
        bus_write(m, 0x2006, 0x21);
        // Set PPU address low byte from the ROM table
        bus_write(m, 0x2006, bus_read(m, 0x8305 + m->y));

        // Write the three bytes of tile data to the PPU data register
        bus_write(m, 0x2007, bus_read(m, 0x8302 + m->y));
        bus_write(m, 0x2007, bus_read(m, 0x8303 + m->y));
        bus_write(m, 0x2007, bus_read(m, 0x8304 + m->y));

        // Advance to the next tile's data block
        m->y += 4;
    }
}

/* sub_8322 (bank 5 $8322-$8322) */
void b5_decompress_chr_rle_done(M6 *m) {
    return; /* rts */
}

/* loc_8323 (bank 5 $8323-$839D) */
void b5_decompress_chr_rle_table_entry(M6 *m)
{
    uint8_t a, x, y, c = 0, z = 0, n = 0, v = 0, tmp;
    uint16_t ea;
    unsigned sum;
    x = RAM(zp_temp_1b);
    (void)bus_read(m, 0x2002);
    if (((0xC1 + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8300 | ((0xC1 + x) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x83C1 + x));
    RAM(ptr_01) = a;
    if (((0xC2 + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8300 | ((0xC2 + x) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x83C2 + x));
    RAM(ptr_01_hi) = a;
    y = 0x00;
    ea = (uint16_t)((RAM(ptr_01) | ((uint16_t)RAM(ptr_01_hi) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_01_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_01_hi) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    x = a;
    y++;
    ea = (uint16_t)((RAM(ptr_01) | ((uint16_t)RAM(ptr_01_hi) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_01_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_01_hi) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    bus_write(m, 0x2006, a);
    bus_write(m, 0x2006, x);
    RAM(tmp_00) = y;
    y = RAM(tmp_00);
    y++;
    ea = (uint16_t)((RAM(ptr_01) | ((uint16_t)RAM(ptr_01_hi) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_01_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_01_hi) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    if (a == 0) {
        m->a = a; m->x = x; m->y = y;
        b5_sub_8322(m);
        return;
    }
    RAM(tmp_05) = a;
    y++;
    ea = (uint16_t)((RAM(ptr_01) | ((uint16_t)RAM(ptr_01_hi) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_01_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_01_hi) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    RAM(ptr_06) = a;
    y++;
    ea = (uint16_t)((RAM(ptr_01) | ((uint16_t)RAM(ptr_01_hi) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_01_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_01_hi) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    RAM(ptr_06_hi) = a;
    RAM(tmp_00) = y;
    y = 0x00;
    ea = (uint16_t)((RAM(ptr_06) | ((uint16_t)RAM(ptr_06_hi) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_06_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_06_hi) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    RAM(ptr_21) = a;
    y++;
    ea = (uint16_t)((RAM(ptr_06) | ((uint16_t)RAM(ptr_06_hi) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_06_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_06_hi) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    RAM(ptr_21_hi) = a;
    y++;
    RAM(ptr_1f_hi) = 0x00;
    a = RAM(tmp_05);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    tmp = RAM(ptr_1f_hi);
    sum = ((unsigned)tmp << 1) | c;
    tmp = (uint8_t)sum;
    RAM(ptr_1f_hi) = tmp;
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    tmp = RAM(ptr_1f_hi);
    sum = ((unsigned)tmp << 1) | c;
    tmp = (uint8_t)sum;
    RAM(ptr_1f_hi) = tmp;
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    tmp = RAM(ptr_1f_hi);
    sum = ((unsigned)tmp << 1) | c;
    tmp = (uint8_t)sum;
    RAM(ptr_1f_hi) = tmp;
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    tmp = RAM(ptr_1f_hi);
    sum = ((unsigned)tmp << 1) | c;
    tmp = (uint8_t)sum;
    RAM(ptr_1f_hi) = tmp;
    RAM(ptr_1f) = a;
    a = 0x00;
    tmp = RAM(ptr_1f);
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ptr_1f) = a;
    a = 0x00;
    tmp = RAM(ptr_1f_hi);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    RAM(ptr_1f_hi) = a;
    do {
        do {
            ea = (uint16_t)((RAM(ptr_06) | ((uint16_t)RAM(ptr_06_hi) << 8)) + y);
            if ((ea >> 8) != RAM(ptr_06_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_06_hi) << 8) | (ea & 0xFF)));
            a = bus_read(m, ea);
            y++;
            if (y == 0)
                RAM(ptr_06_hi)++;
            tmp = RAM(ptr_21);
            c = (a >= tmp);
            z = (a == tmp);
            n = (((uint8_t)(a - tmp)) >> 7) & 1;
            if (z) {
                m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
                jump_to(m, 0x83A5);
                return;
            }
            tmp = RAM(ptr_21_hi);
            c = (a >= tmp);
            z = (a == tmp);
            if (z) {
                m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
                b5_loc_83a1(m);
                return;
            }
            bus_write(m, 0x2007, a);
            tmp = (uint8_t)(RAM(ptr_1f) + 1);
            RAM(ptr_1f) = tmp;
            z = (tmp == 0);
        } while (!z);
        tmp = (uint8_t)(RAM(ptr_1f_hi) + 1);
        RAM(ptr_1f_hi) = tmp;
        z = (tmp == 0);
        n = (tmp >> 7) & 1;
    } while (!z);
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b5_sub_839e(m);
}

/* sub_839e (bank 5 $839E-$83A0) */
void b5_decompress_chr_rle_next_chunk(M6 *m) {
    // Unconditional jump to the routine at $8342
    b5_e_8342(m);
    return;
}

/* loc_83a1 (bank 5 $83A1-$83AD) */
void b5_decompress_chr_rle_start_run(M6 *m) {
    m->x = 0xFF;
    m->z = 0; // ldx #$FF clears Z, so bne $83A7 is always taken

    uint16_t base = RAM(ptr_06) | ((uint16_t)RAM(ptr_06 + 1) << 8);
    uint16_t addr = base + m->y;
    // Indirect indexed page wrap (cycle effect only, address unchanged)
    if ((addr ^ base) & 0x100) {
        // page crossed
    }
    m->a = bus_read(m, addr);
    m->z = (m->a == 0);
    m->n = (m->a >> 7) & 1;

    RAM(tmp_05) = m->a;

    m->y++;
    m->z = (m->y == 0);
    m->n = (m->y >> 7) & 1;

    if (m->y != 0) {
        b5_loc_83b0(m);
    } else {
        b5_code_83ae(m);
    }
}

/* loc_83b0 (bank 5 $83B0-$83C0) */
void b5_decompress_chr_rle_emit_run(M6 *m) {
    uint8_t cnt = RAM(tmp_05);
    do {
        bus_write(m, 0x2007, m->x);
        
        uint8_t lo = RAM(ptr_1f);
        lo++;
        RAM(ptr_1f) = lo;
        if (lo == 0) {
            uint8_t hi = RAM(ptr_1f_hi);
            hi++;
            RAM(ptr_1f_hi) = hi;
            if (hi == 0) {
                b5_sub_839e(m);
                return;
            }
        }
        
        cnt--;
        RAM(tmp_05) = cnt;
    } while (cnt != 0);

    b5_e_8384(m);
}

/* load_stage4_entity_state (bank 5 $8415-$8448) */
void b5_load_stage4_entity_state(M6 *m) {
    uint8_t x = m->x;
    uint8_t a = m->a;
    uint8_t y = m->y;

    x = RAM(player_1_input);
    a = RAM(ent_hp + x);
    a += 0x10;
    if (a & 0x80) a = 0;
    a >>= 4;
    a += RAM(tmp_84 + x);
    y = a;
    a = bus_read(m, 0x8449 + y);
    y = a;

    for (;;) {
        x = bus_read(m, 0x846A + y);
        if (x == 0) break;
        a = bus_read(m, 0x846B + y);
        RAM(ent_state_index + x) = a;
        a = bus_read(m, 0x846C + y);
        RAM(ent_0601 + x) = a;
        y += 3;
        if (y == 0) break;
    }

    a = 0x0C;
    RAM(tmp_c7) = a;

    m->a = a;
    m->x = x;
    m->y = y;
}

/* sub_850e (bank 5 $850E-$8599) */
void b5_update_stage1_vram_tile_queue_step(M6 *m)
{
    uint8_t a, x, y, c = 0, z = 0, tmp;
    unsigned sum;
    x = RAM(player_1_input);
    a = RAM(game_timer);
    if ((uint8_t)(a & 0x03) == 0)
        RAM(ent_x + x)--;
    y = RAM(ent_field_5a2 + x);
    a = bus_read(m, (uint16_t)(0x84DA + y));
    a = (uint8_t)(a + RAM(ent_counter_4df + x));
    RAM(zp_temp_1b) = a;
    a = (uint8_t)(a + RAM(camera_x_lo));
    a >>= 1;
    a >>= 1;
    a >>= 1;
    RAM(0x0184) = a;
    RAM(0x0180) = 0x08;
    a = bus_read(m, (uint16_t)(0x84F4 + y));
    tmp = RAM(ent_player_dir + x);
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(tmp_1c) = a;
    tmp = RAM(unknown_0089);
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    a = (uint8_t)(a - 0x07);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    tmp = RAM(0x0180);
    sum = ((unsigned)tmp << 1) | c;
    tmp = (uint8_t)sum;
    RAM(0x0180) = tmp;
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    tmp = RAM(0x0180);
    sum = ((unsigned)tmp << 1) | c;
    tmp = (uint8_t)sum;
    RAM(0x0180) = tmp;
    a &= 0xE0;
    a |= RAM(0x0184);
    RAM(0x0184) = a;
    RAM(ptr_a9_hi) = 0x80;
    RAM(unknown_00ac) = 0x01;
    y = RAM(ent_timer_584 + x);
    a = bus_read(m, (uint16_t)(0x850F + y));
    RAM(0x0190) = a;
    RAM(ptr_ab) = 0x63;
    RAM(ent_field_94 + 7) = 0x85;
    RAM(ent_field_5a2 + x)++;
    a = RAM(ent_field_5a2 + x);
    a ^= 0x1A;
    if (a == 0) {
        RAM(ent_field_5a2 + x) = a;
        a = RAM(ent_counter_4df + x);
        a = (uint8_t)(a - 0x10);
        RAM(ent_counter_4df + x) = a;
        a = RAM(ent_player_dir + x);
        a = (uint8_t)(a + 0x10);
        RAM(ent_player_dir + x) = a;
    }
    tmp = (uint8_t)(RAM(ent_timer_584 + x) + 1);
    RAM(ent_timer_584 + x) = tmp;
    z = (tmp == 0);
    if (!z) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = 0x00;
    RAM(unknown_04fd + x) = a;
    RAM(ent_counter_4df + x) = a;
    RAM(ent_player_dir + x) = a;
    m->a = a; m->x = x; m->y = y;
}

/* loc_9e15 (bank 5 $9E15-$9E18) */
void b5_swap_stage4_collide_winner_slot(M6 *m)
{
    uint8_t a, x = m->x, y = m->y;
    x--;
    y++;
    a = RAM(zp_temp_1b);
    m->a = a; m->x = x; m->y = y;
    b5_update_stage4_space_entity_sprite_depth(m);
}

/* update_stage4_space_entity_sprite_depth (bank 5 $9E19-$9E32) */
void b5_update_stage4_space_entity_sprite_depth(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, tmp;
    unsigned sum;
    tmp = 0x20;
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    RAM(ent_facing_dir_5 + y) = a;
    a = RAM((uint8_t)(tmp_1d + x));
    RAM(unknown_05b3 + y) = a;
    a ^= 0x80;
    RAM(unknown_05b3 + x) = a;
    a = RAM((uint8_t)(zp_temp_1b + x));
    c = a & 1;
    a >>= 1;
    tmp = RAM((uint8_t)(zp_temp_1b + x));
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ent_facing_dir_5 + x) = a;
    RAM(tmp_93)--;
    m->a = a; m->c = c;
}

/* update_stage3_shaft_entity_collision_buffer (bank 5 $9EE0-$9F07) */
void b5_update_stage3_shaft_entity_collision_buffer(M6 *m)
{
    uint8_t a, c = 0, tmp;
    unsigned sum;
    RAM(tmp_93) = RAM(level_load_step);
    a = RAM(ptr_23_hi);
    a &= 0x0F;
    RAM(ptr_23_hi) = a;
    a = (uint8_t)(a << 1);
    a = (uint8_t)(a << 1);
    a = (uint8_t)(a << 1);
    a = (uint8_t)(a << 1);
    RAM(ptr_03) = a;
    a = RAM(ptr_1f_hi);
    a &= 0x0F;
    RAM(ptr_1f_hi) = a;
    a |= RAM(ptr_03);
    tmp = 0xF5;
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ptr_03) = a;
    a = 0xF0;
    tmp = 0x00;
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ptr_03 + 1) = a;
    a = 0x00;
    RAM(ptr_1f_hi) = a;
    m->a = a; m->c = c;
}

/* sub_a159 (bank 5 $A159-$A18D) */
void b5_fetch_scroll_strip_metatile_ptr(M6 *m)
{
    uint8_t a, y = m->y, c = 0, z = 0, n = 0, v = 0, tmp;
    uint16_t ea;
    unsigned sum;
    a = RAM(ptr_03);
    tmp = RAM(pointer_pair_06_hi);
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ptr_03) = a;
    if (!c)
        RAM(ptr_03 + 1)--;
    ea = (uint16_t)((RAM(ptr_03) | ((uint16_t)RAM(ptr_03 + 1) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_03 + 1)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_03 + 1) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    RAM(ptr_1f) = y;
    c = a & 1;
    a >>= 1;
    tmp = RAM(ptr_1f);
    sum = (tmp >> 1) | ((unsigned)c << 7);
    tmp = (uint8_t)sum;
    RAM(ptr_1f) = tmp;
    c = a & 1;
    a >>= 1;
    tmp = RAM(ptr_1f);
    sum = (tmp >> 1) | ((unsigned)c << 7);
    tmp = (uint8_t)sum;
    RAM(ptr_1f) = tmp;
    RAM(ptr_1f_hi) = a;
    y = RAM(level_load_step);
    a = RAM(ptr_21);
    if (((0xD5 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xA400 | ((0xD5 + y) & 0xFF)));
    a = (uint8_t)(a - bus_read(m, (uint16_t)(0xA4D5 + y)));
    a &= 0x3F;
    a |= RAM(ptr_1f);
    if (((0xD5 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xA400 | ((0xD5 + y) & 0xFF)));
    tmp = bus_read(m, (uint16_t)(0xA4D5 + y));
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ptr_21) = a;
    a = RAM(ptr_1f_hi);
    if (((0xE2 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xA400 | ((0xE2 + y) & 0xFF)));
    tmp = bus_read(m, (uint16_t)(0xA4E2 + y));
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ptr_21_hi) = a;
    y = 0x00;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    jump_to(m, 0xA0DF);
}

/* update_attack_id_and_process_entity_state (bank 5 $A18E-$A1DA) */
void b5_update_attack_id_and_process_entity_state(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    a = RAM(unknown_009e);
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    if (c)
        goto L_A1A0;
    m->a = a; m->x = x; m->y = y;
    return;
L_A194:
    a = x;
    a &= 0x07;
    a |= 0x10;
    x = a;
    RAM(ptr_21)--;
    y = 0x03;
    if (y != 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b5_loc_a21e(m);
        return;
    }
L_A1A0:
    RAM(unknown_00ad) = 0x81;
    a = RAM(unknown_0089);
    tmp = 0x08;
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    tmp = 0xF0;
    c = (a >= tmp);
    if (c) {
        tmp = 0xF0;
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum < 0x100);
        a = (uint8_t)sum;
    }
    RAM(ent_field_94 + 11) = a;
    a = 0x9F;
    RAM(ptr_21) = a;
    y = 0x01;
    z = (y == 0);
    n = (y >> 7) & 1;
    RAM(ptr_21_hi) = y;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b5_e_a2e3(m);
    x = m->x; y = m->y; v = m->v;
    a = RAM(unknown_0089);
    tmp = 0xE8;
    c = (a >= tmp);
    if (c)
        a ^= 0x10;
    a ^= RAM(camera_y_lo);
    a &= 0x10;
    RAM(zp_cur_atk_id) = a;
    m->x = x; m->c = c; m->v = v;
    b5_update_entity_attack_id_and_timer_bits(m);
    x = m->x; c = m->c; v = m->v;
    if ((RAM(unknown_0037) & 0x80) != 0)
        goto L_A194;
    a = RAM(zp_cur_atk_id);
    if (a != 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b5_loc_a21e(m);
        return;
    }
    a = RAM(ptr_26_hi);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b5_e_a236(m);
        return;
    }
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b5_e_a24f(m);
        return;
    }
    m->a = a; m->x = x; m->y = y;
    b5_update_entity_attack_id_and_timer_bits(m);
}

/* update_entity_attack_id_and_timer_bits (bank 5 $A1DB-$A214) */
void b5_update_entity_attack_id_and_timer_bits(M6 *m)
{
    uint8_t a, x = m->x, c = 0, z = 0, tmp;
    unsigned sum;
    a = RAM(ptr_26_hi);
    z = (a == 0);
    RAM(unknown_00fc) = a;
    if (z) {
        RAM(ptr_21)++;
        a = RAM(unknown_01a0);
        a >>= 1;
        a >>= 1;
        a >>= 1;
        a >>= 1;
        RAM(unknown_01a8) = a;
        m->a = a; m->x = x;
        return;
    }
    tmp = 0x08;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        a = RAM(zp_cur_atk_id);
        if (a != 0) {
            m->a = a; m->x = x;
            return;
        }
        a = x;
        tmp = 0x07;
        sum = (unsigned)a + tmp + c;
        a = (uint8_t)sum;
        a &= 0x3F;
        x = a;
        m->a = a; m->x = x;
        return;
    }
    if (a == 0x10) {
        m->a = a; m->x = x;
        return;
    }
    a = RAM(0x01A7);
    a >>= 1;
    a >>= 1;
    a >>= 1;
    a >>= 1;
    RAM(zp_temp_1b) = a;
    a = RAM(unknown_01a0);
    a &= 0xF0;
    a |= RAM(zp_temp_1b);
    RAM(unknown_01a0) = a;
    m->a = a; m->x = x;
}

/* loc_a215 (bank 5 $A215-$A21D) */
void b5_check_scroll_strip_attr_bounds(M6 *m) {
    // Load value from $9E and mask to 6 bits
    m->a = RAM(unknown_009e) & 0x3F;

    // If the masked value is >= 0x20, call the handler and return
    if (m->a >= 0x20) {
        b5_sub_a274(m);
        return;
    }
}

/* loc_a21e (bank 5 $A21E-$A26F) */
void b5_merge_scroll_strip_attr_nibbles(M6 *m) {
    uint16_t ptr21 = (RAM(ptr_21_hi) << 8) | RAM(ptr_21);
    uint8_t ptr26_val = RAM(ptr_26);
    uint8_t val;
    int next_block = 0; // 0: LA21E, 1: LA24F, 2: LA236

    while (1) {
        if (next_block == 0) {
            // @LA21E
            val = RAM(unknown_0120 + m->x);
            val &= ptr26_val;
            val |= bus_read(m, ptr21 + m->y);
            RAM(unknown_0120 + m->x) = val;
            m->a = val;

            m->y--;
            if (m->y == 0) { b5_e_a21d(m); return; }

            uint8_t carry = (m->x >= 8) ? 1 : 0;
            m->x = (m->x - 8) & 0x3F;
            m->c = carry;
            next_block = carry ? 0 : 1;
        }
        else if (next_block == 1) {
            // @LA24F
            val = ptr26_val;
            val |= 0xF0;
            val &= RAM(unknown_0120 + m->x);
            RAM(unknown_0120 + m->x) = val;
            m->a = val;

            val = bus_read(m, ptr21 + m->y);
            val >>= 4;
            val |= RAM(unknown_0120 + m->x);
            RAM(unknown_0120 + m->x) = val;
            m->a = val;

            uint8_t carry = (m->x >= 8) ? 1 : 0;
            m->x = (m->x - 8) & 0x3F;
            m->c = carry;
            next_block = carry ? 2 : 0;
        }
        else {
            // @LA236
            val = ptr26_val;
            val |= 0x0F;
            val &= RAM(unknown_0120 + m->x);
            RAM(unknown_0120 + m->x) = val;
            m->a = val;

            val = bus_read(m, ptr21 + m->y);
            val <<= 4;
            val |= RAM(unknown_0120 + m->x);
            RAM(unknown_0120 + m->x) = val;
            m->a = val;

            m->y--;
            if (m->y == 0) { b5_e_a21d(m); return; }

            next_block = 1;
        }
    }
}

/* sub_a274 (bank 5 $A274-$A2E0) */
void b5_pack_scroll_strip_attr_buffer(M6 *m)
{
    uint8_t a = m->a, x = m->x, y, z = 0, n = 0, tmp;
    a &= 0x03;
    y = a;
    if ((uint8_t)(a & 0x02) == 0) {
        a = RAM(unknown_01a0);
        tmp = 0x01;
        z = (y == tmp);
        if (z)
            goto L_A294;
        if (!z)
            goto L_A297;
    }
    a = RAM(unknown_01a8);
    a &= 0x33;
    RAM(unknown_01a8) = a;
    a = RAM(unknown_01a0);
    a &= 0xCC;
    a |= RAM(unknown_01a8);
L_A294:
    RAM(unknown_01a8) = a;
L_A297:
    RAM(unknown_00ad) = 0x81;
    a = RAM(unknown_009e);
    a ^= RAM(ptr_26);
    a &= 0x40;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        x = 0x08;
        if ((RAM(ptr_26) & 0x80) == 0) {
            do {
                a = RAM(unknown_01a0 + x);
                a = (uint8_t)(a << 1);
                a = (uint8_t)(a << 1);
                a = (uint8_t)(a << 1);
                a = (uint8_t)(a << 1);
                RAM(unknown_01a0 + x) = a;
                x--;
                n = (x >> 7) & 1;
            } while (!n);
            if (n)
                goto L_A2C5;
        }
        do {
            a = RAM(unknown_01a0 + x);
            a >>= 1;
            a >>= 1;
            a >>= 1;
            a >>= 1;
            RAM(unknown_01a0 + x) = a;
            x--;
            n = (x >> 7) & 1;
        } while (!n);
    }
L_A2C5:
    m->x = x; m->y = y; m->n = n;
    b5_update_stage3_shaft_entity_z_threshold(m);
    x = m->x; y = m->y;
L_A2C8:
    a = RAM(unknown_0120 + x);
    a &= RAM(ptr_26);
    a |= RAM(unknown_01a0 + y);
    RAM(unknown_0120 + x) = a;
    y--;
    if (y == 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    x--;
    a = x;
    a &= 0x07;
    a |= RAM(tmp_29);
    x = a;
    goto L_A2C8;
    m->a = a; m->x = x; m->y = y;
}

/* update_stage3_shaft_entity_z_threshold (bank 5 $A2E1-$A304) */
void b5_update_stage3_shaft_entity_z_threshold(M6 *m) {
    if (m->n) goto LA2E9;
    
    m->a = RAM(ptr_26);
    m->a ^= 0xFF;
    RAM(ptr_26) = m->a;
    
LA2E9:
    m->a = RAM(0x9F);
    m->a >>= 1;
    m->a >>= 1;
    m->a &= 0x38;
    RAM(0x9F) = m->a;
    
    m->a = RAM(unknown_009e);
    m->a >>= 1;
    m->a >>= 1;
    
    uint8_t val = bus_read(m, 0xA270 + m->y);
    uint8_t old_a = m->a;
    m->a -= val;
    m->c = (old_a >= val) ? 1 : 0;
    m->v = ((old_a ^ val) & (val ^ m->a) & 0x80) ? 1 : 0;
    m->n = (m->a & 0x80) ? 1 : 0;
    m->z = (m->a == 0) ? 1 : 0;
    
    m->a &= 0x07;
    m->a |= RAM(0x9F);
    m->x = m->a;
    m->a &= 0x38;
    RAM(tmp_29) = m->a;
    m->y = 8;
}

/* sub_a305 (bank 5 $A305-$A35D) */
void b5_calc_metatile_map_ptr(M6 *m)
{
    uint8_t a, x, c = m->c, z = 0, n = 0, tmp;
    unsigned sum;
    x = RAM(level_load_step);
    a = RAM(unknown_00e5 + 5);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        if (n)
            goto L_A311;
        tmp = 0x09;
        sum = (unsigned)a + tmp;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        x = a;
    }
L_A311:
    a = RAM(ptr_1f_hi);
    tmp = RAM(ptr_1f);
    sum = ((unsigned)tmp << 1) | c;
    c = (tmp >> 7) & 1;
    tmp = (uint8_t)sum;
    RAM(ptr_1f) = tmp;
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    tmp = RAM(ptr_1f);
    sum = ((unsigned)tmp << 1) | c;
    c = (tmp >> 7) & 1;
    tmp = (uint8_t)sum;
    RAM(ptr_1f) = tmp;
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    tmp = RAM(ptr_1f);
    sum = ((unsigned)tmp << 1) | c;
    c = (tmp >> 7) & 1;
    tmp = (uint8_t)sum;
    RAM(ptr_1f) = tmp;
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    tmp = bus_read(m, (uint16_t)(0xA4D5 + x));
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ptr_21) = a;
    a = bus_read(m, (uint16_t)(0xA4E2 + x));
    tmp = 0x00;
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ptr_21_hi) = a;
    a = RAM(ptr_23_hi);
    tmp = RAM(ptr_23);
    sum = ((unsigned)tmp << 1) | c;
    c = (tmp >> 7) & 1;
    tmp = (uint8_t)sum;
    RAM(ptr_23) = tmp;
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    tmp = RAM(ptr_23);
    sum = ((unsigned)tmp << 1) | c;
    c = (tmp >> 7) & 1;
    tmp = (uint8_t)sum;
    RAM(ptr_23) = tmp;
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    tmp = RAM(ptr_23);
    sum = ((unsigned)tmp << 1) | c;
    c = (tmp >> 7) & 1;
    tmp = (uint8_t)sum;
    RAM(ptr_23) = tmp;
    tmp = (uint8_t)((a << 1) | c);
    a = tmp;
    RAM(ptr_23) = a;
    RAM(ptr_23)--;
    a = RAM(ptr_23);
    tmp = 0xF0;
    c = (a >= tmp);
    if (c) {
        m->a = a; m->x = x;
#ifdef BTDD_M15_API_H
        m15_delay_cycles(m, 96);
#endif
        return;
    }
    RAM(ptr_23_hi) = RAM(unknown_00be);
    a = 0x00;
    x = 0x08;
    do {
        tmp = RAM(ptr_23_hi);
        sum = (tmp >> 1) | ((unsigned)c << 7);
        c = tmp & 1;
        tmp = (uint8_t)sum;
        RAM(ptr_23_hi) = tmp;
        if (c) {
            tmp = RAM(ptr_23);
            sum = (unsigned)a + tmp + c;
            c = (sum > 0xFF);
            a = (uint8_t)sum;
        }
        tmp = (uint8_t)((a >> 1) | (c << 7));
        c = a & 1;
        a = tmp;
        x--;
    } while (x != 0);
    x = a;
    a = RAM(ptr_23_hi);
    tmp = (uint8_t)((a >> 1) | (c << 7));
    a = tmp;
    tmp = RAM(ptr_21);
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ptr_21) = a;
    a = x;
    tmp = RAM(ptr_21_hi);
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    RAM(ptr_21_hi) = a;
    m->a = a; m->x = x;
#ifdef BTDD_M15_API_H
    m15_delay_cycles(m, 252);
#endif
}

/* unknown_a35e (bank 5 $A35E-$A38C) */
void b5_calc_wrapped_nametable_tile_addr(M6 *m) {
    uint8_t a = m->a;
    uint8_t c = 0;

    // Subtract 0xF0 if a >= 0xF0
    if (a >= 0xF0) {
        a -= 0xF0;
    }

    // Add unknown_0089
    uint16_t sum = a + RAM(unknown_0089);
    c = (sum >> 8) & 1;
    a = sum & 0xFF;

    // Add 0x10 if carry was set or a >= 0xF0
    if (c || a >= 0xF0) {
        sum = a + 0x10;
        c = (sum >> 8) & 1;
        a = sum & 0xFF;
    }

    // Store X to ptr_a0, AND with A, store result to $9F
    RAM(ptr_a0) = m->x;
    a &= RAM(ptr_a0);
    RAM(0x9F) = a;

    // Set ptr_a0 to 0x08
    RAM(ptr_a0) = 0x08;

    // Shift A left by 2, shift ptr_a0 left by 2, feeding A's bit 6 into ptr_a0's bit 0.
    // Carry becomes ptr_a0's original bit 7.
    uint8_t ptr_val = RAM(ptr_a0);
    c = (ptr_val >> 7) & 1;
    RAM(ptr_a0) = (ptr_val << 2) | ((a >> 6) & 3);
    a = (a << 2) & 0xFF;

    // Mask A to upper 3 bits, store to $A1
    a &= 0xE0;
    RAM(ptr_a0_hi) = a;

    // Load ptr_1f, add 0x08 and carry
    a = RAM(ptr_1f);
    sum = a + 0x08 + c;
    c = (sum >> 8) & 1;
    a = sum & 0xFF;

    // Shift A right by 3, carry gets bit 2 (last bit shifted out)
    c = (a >> 2) & 1;
    a >>= 3;

    // OR with $A1
    a |= RAM(ptr_a0_hi);

    m->a = a;
    m->x = 0x08;
    m->c = c;
    m->z = (a == 0);
    m->n = (a >> 7) & 1;
}

/* load_entity_xy_from_stage_table (bank 5 $A3F0-$A451) */
void b5_load_entity_xy_from_stage_table(M6 *m) {
    // Initialize subsystem
    b5_sub_a452(m);

    // Call far routine at bank 3, slot 0x2A
    m->x = 0x2A;
    m->y = 0x03;
    far_call(m, 0x03, 0x2A);

    // Load area ID and fetch ROM table offset
    m->x = RAM(area_id);
    m->y = bus_read(m, 0xA38C + m->x);

    // If ROM offset is zero, skip entity setup and return
    if (m->y == 0) {
        m->a = 0;
        RAM(tmp_34) = 0;
        return;
    }

    // Special handling for area 7
    if (m->x == 0x07) {
        RAM(0x0586) = 0;
        RAM(unknown_03e2) = 0x80;
        RAM(ent_title_screen_stage) = 0x06;
    }

    // Process up to 2 entities
    for (m->x = 0; m->x < 2; m->x++) {
        if (RAM(ent_field_3c2 + m->x) != 0) {
            RAM(tmp_84 + m->x) = 0;
            RAM(ent_x_hi + m->x) = bus_read(m, 0xA39B + m->y);
            RAM(ent_x + m->x) = bus_read(m, 0xA39C + m->y);
            RAM(ent_y_hi + m->x) = bus_read(m, 0xA39D + m->y);
            RAM(ent_y + m->x) = bus_read(m, 0xA39E + m->y);
            RAM(ent_z_hi + m->x) = bus_read(m, 0xA39F + m->y);
            RAM(ent_z + m->x) = bus_read(m, 0xA3A0 + m->y);
        }
        m->y += 6;
    }

    // Finalize
    m->a = 0;
    RAM(tmp_34) = 0;
}

/* init_entity_state_index_and_load_fields (bank 5 $A452-$A4A0) */
void b5_init_entity_state_index_and_load_fields(M6 *m) {
    // Clear $0120-$015F to $FF
    for (uint8_t i = 0x3F; ; i--) {
        RAM(unknown_0120 + i) = 0xFF;
        if (i == 0) break;
    }

    // Determine X offset from $EA
    uint8_t ea_val = RAM(0xEA);
    if (ea_val != 0) {
        m->x = (ea_val + 9) & 0xFF;
    } else {
        // Copy 20 bytes from $9E55 to $05D3
        for (uint8_t i = 0x13; ; i--) {
            RAM(unknown_05d3 + i) = bus_read(m, 0x9E55 + i);
            if (i == 0) break;
        }

        // Check level_load_step
        m->x = RAM(level_load_step);
        if (m->x == 4) {
            // Fill $0600-$067F (ent_state_index)
            for (uint8_t i = 0; i < 128; i++) {
                uint8_t val = 0;
                if (i >= 0x24 && i < 0x48) {
                    val = bus_read(m, 0xF1D1 + i);
                }
                RAM(ent_state_index + i) = val;
            }
        }
    }

    // Read from ROM tables and write to RAM using X as offset
    m->a = bus_read(m, 0xA4A1 + m->x);
    RAM(unknown_00bc) = m->a;

    m->a = bus_read(m, 0xA4AE + m->x);
    RAM(0x00BD) = m->a;

    m->a = bus_read(m, 0xA4BB + m->x);
    RAM(0x00BA) = m->a;

    m->a = bus_read(m, 0xA4C8 + m->x);
    RAM(0x00BB) = m->a;
}

/* check_stage5_entity_state_and_call_handler (bank 5 $AC52-$ACD9) */
void b5_check_stage5_entity_state_and_call_handler(M6 *m) {
    // Determine entity index (0 or 1) from player number
    uint8_t idx = m->x ^ 1;
    m->y = idx;

    // Load the entity's field value
    uint8_t field_val = RAM(ent_field_3c2 + idx);
    m->a = field_val;

    // If the field value is zero, clear accumulator and flag, then call handler and exit
    if (field_val == 0) {
        m->a = 0;
        RAM(0xEA) = 0;
        b5_e_b875(m);
        return;
    }

    // Combine the entity's flag bit (bit 5) with its state value
    uint8_t flag_val = RAM(ent_flags_4a3 + idx);
    m->a = flag_val & 0x20;

    uint8_t state_val = RAM(ent_state_575 + idx);
    m->a |= state_val;

    // If the combined value is non-zero, call handler and exit
    if (m->a != 0) {
        b5_e_b875(m);
        return;
    }

    // Otherwise, clear accumulator and flag, then call handler
    m->a = 0;
    RAM(0xEA) = 0;
    b5_e_b875(m);
}

/* calc_stage2_ship_entity_z_diff (bank 5 $ACE1-$ACF9) */
void b5_calc_stage2_ship_entity_z_diff(M6 *m) {
    m->y = RAM(ent_x_hi + m->x);
    m->z = (m->y == 0);
    m->n = (m->y & 0x80) ? 1 : 0;

    m->a = bus_read(m, 0x9E71 + m->y);
    m->z = (m->a == 0);
    m->n = (m->a & 0x80) ? 1 : 0;

    m->a &= 0x0F;
    m->z = (m->a == 0);
    m->n = (m->a & 0x80) ? 1 : 0;

    b5_e_ad55(m);

    m->a = bus_read(m, 0xACDA + m->y);
    m->z = (m->a == 0);
    m->n = (m->a & 0x80) ? 1 : 0;

    m->c = 1;
    uint8_t sub = RAM(ent_z + m->x);
    uint8_t old_a = m->a;
    m->a = old_a - sub;
    m->c = (old_a >= sub) ? 1 : 0;
    m->v = ((old_a ^ sub) & (old_a ^ m->a) & 0x80) ? 1 : 0;
    m->z = (m->a == 0);
    m->n = (m->a & 0x80) ? 1 : 0;

    RAM(ptr_23) = m->a;

    m->a = 0;
    m->z = 1;
    m->n = 0;

    b5_e_afb9(m);
}

/* sub_acfb (bank 5 $ACFB-$AD51) */
void b5_update_stage2_ship_entity_z_state(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(ent_flags_4b2 + x);
    if ((uint8_t)(a & 0x10) != 0) {
        m->x = x; m->y = y; m->c = c; m->v = v;
        b5_calc_stage2_ship_entity_z_diff(m);
        x = m->x; y = m->y;
        a = RAM(ent_z + x);
        if (a >= 0x86) {
            a = 0x86;
            RAM(ent_z + x) = a;
        }
        if (a >= 0x40)
            goto L_AD44;
        a = RAM(ent_flags_4b2 + x);
        a &= 0xEF;
        RAM(ent_flags_4b2 + x) = a;
        a = RAM(ent_player_state + x);
        c = (a >> 7) & 1;
        a = (uint8_t)(a << 1);
        tmp = 0x66;
        sum = (unsigned)a + tmp + c;
        a = (uint8_t)sum;
        RAM(unknown_04fd + x) = a;
        a = 0x00;
        RAM(ent_field_50c + x) = a;
        m->a = a; m->x = x; m->y = y;
        return;
    }
    m->x = x; m->y = y; m->c = c; m->v = v;
    b5_calc_stage2_ship_entity_z_diff(m);
    x = m->x; y = m->y;
    a = RAM(unknown_00cd);
    if (a == 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(ent_player_state + x);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    tmp = 0x6A;
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b5_e_ad23(m);
    x = m->x; y = m->y;
    a = RAM(ent_flags_4b2 + x);
    a |= 0x10;
    RAM(ent_flags_4b2 + x) = a;
L_AD44:
    a = 0x08;
    RAM(tmp_87) = a;
    RAM(ent_height + x) = a;
    a |= RAM(ent_flags_4a3 + x);
    RAM(ent_flags_4a3 + x) = a;
    m->a = a; m->x = x; m->y = y;
}

/* load_entity_z_and_x_ptrs (bank 5 $AD52-$AD6A) */
void b5_load_entity_z_and_x_ptrs(M6 *m) {
    uint8_t entity_idx = m->x;

    // Load entity X coordinate into ptr_1f
    m->a = RAM(ent_x_hi + entity_idx);
    RAM(ptr_1f_hi) = m->a;

    m->a = RAM(ent_x + entity_idx);
    RAM(ptr_1f) = m->a;

    // Load entity Z coordinate into ptr_23, with bit inversions
    m->a = RAM(ent_z + entity_idx);
    m->a ^= 0xFF;
    RAM(ptr_23) = m->a;

    m->a = RAM(ent_z_hi + entity_idx);
    m->a ^= 0x3F;
    RAM(ptr_23_hi) = m->a;

    // Update negative flag for the final value
    m->n = (m->a >> 7) & 1;
}

/* loc_ad6b (bank 5 $AD6B-$AD7F) */
void b5_clamp_player_y_on_stage2_ledge(M6 *m) {
    m->c = (m->x >= 2);
    if (m->c) {
        b5_e_adaf(m);
        return;
    }

    m->a = 0xFA;
    m->z = 0;
    m->n = 1;
    RAM(ent_y + m->x) = m->a;

    m->a = 0x80;
    m->z = 0;
    m->n = 1;
    RAM(ent_y_frac + m->x) = m->a;

    m->a = RAM(tmp_b2 + m->x);
    m->z = (m->a == 0);
    m->n = (m->a & 0x80) != 0;

    m->a &= 0x10;
    m->z = (m->a == 0);
    m->n = (m->a & 0x80) != 0;

    if (m->z) {
        b5_sub_ada4(m);
    } else {
        b5_code_ad80(m);
    }
}

/* loc_ad80 (bank 5 $AD80-$AD93) */
void b5_snap_stage2_entity_x_and_vel_y(M6 *m)
{
    uint8_t a, x = m->x;
    RAM(ent_vel_y + x) = 0xFF;
    a = RAM(ent_x + x);
    a &= 0xE0;
    a |= 0x08;
    RAM(ent_x + x) = a;
    a = RAM(ent_z + x);
    if ((a & 0x80) == 0) {
        m->a = a;
        b5_sub_ada4(m);
        return;
    }
    m->a = a;
    b5_loc_ad94(m);
}

/* loc_ad94 (bank 5 $AD94-$ADA3) */
void b5_toggle_stage2_entity_climb_flag(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v;
    a = RAM(ent_flags_4b2 + x);
    a ^= 0x10;
    RAM(ent_flags_4b2 + x) = a;
    a = 0x00;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ent_speed + x) = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b5_e_ad1d(m);
    a = m->a; x = m->x; y = m->y; v = m->v;
    m->a = a; m->x = x; m->y = y; m->v = v;
    b5_sub_ada4(m);
}

/* sub_ada4 (bank 5 $ADA4-$AE2E) */
void b5_update_stage2_slope_and_scroll_gate(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(ent_pos_x + x);
    if (a < 0x2E)
        RAM(scroll_gate) = 0x1E;
    a = RAM(ent_z_hi + x);
    tmp = 0x3E;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b5_e_ba18(m);
        return;
    }
    if (a == 0x40) {
        RAM(ent_z_hi + x)--;
        RAM(ent_z + x) = 0xFF;
    }
    a = RAM(ent_x_hi + x);
    tmp = 0x10;
    c = (a >= tmp);
    z = (a == tmp);
    if (c) {
        if (z) {
            a = RAM(ent_x + x);
            if (a < 0x78)
                goto L_ADF8;
        }
        a = RAM(ent_x + x);
        tmp = 0x78;
        sum = (unsigned)a - tmp;
        c = (sum < 0x100);
        a = (uint8_t)sum;
        y = a;
        a = RAM(ent_x_hi + x);
        tmp = 0x10;
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        a = (uint8_t)sum;
        z = (a == 0);
        if (z) {
            if (y < 0xA8)
                goto L_ADE6;
        }
        y = 0xA8;
L_ADE6:
        a = y;
        a >>= 1;
        a ^= 0x7F;
        tmp = RAM(ent_z + x);
        c = (a >= tmp);
        z = (a == tmp);
        n = (((uint8_t)(a - tmp)) >> 7) & 1;
        if (!c) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b5_e_ba18(m);
            return;
        }
        RAM(ent_z + x) = a;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b5_e_ba12(m);
        return;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b5_e_ba18(m);
        return;
    }
L_ADF8:
    a = RAM(ent_field_3c2 + x);
    tmp = 0x35;
    c = (a >= tmp);
    z = (a == tmp);
    if (!z) {
        tmp = 0x3F;
        c = (a >= tmp);
        z = (a == tmp);
        if (z) {
            a = RAM(unknown_04fd + x);
            tmp = 0x47;
            c = (a >= tmp);
            z = (a == tmp);
            n = (((uint8_t)(a - tmp)) >> 7) & 1;
            if (z) {
                m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
                b5_e_ba18(m);
                return;
            }
        }
        if ((RAM(ent_vel_y + x) & 0x80) != 0)
            goto L_AE26;
        a = RAM(ent_z + x);
        tmp = 0x74;
        c = (a >= tmp);
        if (c)
            goto L_AE26;
        tmp = 0x68;
        c = (a >= tmp);
        if (!c)
            goto L_AE26;
        a = RAM(ent_flags_4b2 + x);
        if ((uint8_t)(a & 0x10) != 0)
            goto L_AE26;
        RAM(ent_vel_y + x) = 0xFF;
    }
L_AE26:
    a = RAM(ent_flags_4b2 + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ent_stage_2_timer + 8) = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b5_e_af97(m);
    a = m->a; x = m->x; y = m->y;
    m->a = a; m->x = x; m->y = y;
}

/* check_stage3_shaft_entity_z_and_call_handler (bank 5 $AE2F-$AE60) */
void b5_check_stage3_shaft_entity_z_and_call_handler(M6 *m) {
    // Verify the entity's Z high byte matches the expected value
    if (RAM(ent_z_hi + m->x) == 0x2A) {
        uint8_t x_hi = RAM(ent_x_hi + m->x);
        
        // Ensure X high byte is within the valid range [0x1E, 0x22]
        if (x_hi >= 0x1E && x_hi < 0x23) {
            uint8_t vel_y = RAM(ent_vel_y + m->x);
            uint8_t z = RAM(ent_z + m->x);
            
            // For entity type 0x1E, also require X coordinate >= 0x98
            if (x_hi == 0x1E && RAM(ent_x + m->x) < 0x98) {
                // Condition not met, skip velocity update
            } else if (vel_y < 0x80 && z >= 0x6C) {
                // Set Y velocity to -1 (0xFF)
                RAM(ent_vel_y + m->x) = 0xFF;
            }
        }
    }
    
    b5_e_af42(m);
}

/* loc_ae61 (bank 5 $AE61-$AEC8) */
void b5_clamp_entity_x_for_boss_tether(M6 *m)
{
    uint8_t a, x = m->x, y, c = 0, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = 0x00;
    RAM(unknown_0096) = a;
    y = RAM(ent_x_hi + x);
    if ((y & 0x80) != 0) {
        RAM(ent_x_hi + x) = a;
        RAM(ent_x + x) = a;
    }
    tmp = 0x02;
    c = (x >= tmp);
    z = (x == tmp);
    n = (((uint8_t)(x - tmp)) >> 7) & 1;
    if (c) {
        m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xAE5E);
        return;
    }
    a = RAM(ent_is_boss + x);
    if (a == 0) {
        m->a = a; m->y = y; m->v = v;
        b5_check_stage3_shaft_entity_z_and_call_handler(m);
        return;
    }
    y = RAM(unknown_00e5 + 3);
    a = RAM(ent_flags_4a3 + y);
    if ((uint8_t)(a & 0x03) == 0) {
        a = 0xD8;
        if (a >= RAM(ent_x + x))
            goto L_AE8C;
        RAM(ent_x + x) = a;
    }
L_AE8C:
    a = RAM(ent_z + y);
    a = (uint8_t)(a - RAM(ent_z + x));
    RAM(ptr_1f) = a;
    a = RAM(ent_z_hi + y);
    tmp = RAM(ent_z_hi + x);
    sum = (unsigned)a - tmp;
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    z = (a == 0);
    if (!z) {
        m->a = a; m->y = y; m->v = v;
        b5_check_stage3_shaft_entity_z_and_call_handler(m);
        return;
    }
    a = RAM(ent_flags_4a3 + y);
    a &= 0x03;
    if (a != 0) {
        m->a = a; m->y = y;
        b5_loc_aed1(m);
        return;
    }
    if ((RAM(unknown_00e6) & 0x80) != 0)
        RAM(ent_hit_state + x) = 0x02;
    a = RAM(ent_move_dir + x);
    if ((a & 0x80) == 0) {
        m->a = a; m->y = y;
        b5_loc_aed1(m);
        return;
    }
    a = RAM(ent_x_hi + x);
    if (a == 0x1E) {
        a = RAM(ent_x + x);
        tmp = 0x4C;
        c = (a >= tmp);
    } else {
        a = RAM(ent_x + x);
        tmp = 0x2C;
        c = (a >= tmp);
    }
    if (c) {
        m->a = a; m->y = y;
        b5_loc_aed1(m);
        return;
    }
    m->a = a; m->y = y; m->c = c;
    b5_loc_aec9(m);
}

/* loc_aec9 (bank 5 $AEC9-$AED0) */
void b5_nudge_entity_x_from_left_bound(M6 *m)
{
    uint8_t a = m->a, x = m->x, c = m->c, tmp;
    unsigned sum;
    tmp = 0x02;
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    RAM(ent_x + x) = a;
    tmp = RAM(ent_speed + x);
    tmp >>= 1;
    RAM(ent_speed + x) = tmp;
    m->a = a;
    b5_loc_aed1(m);
}

/* loc_aed1 (bank 5 $AED1-$AF48) */
void b5_enforce_boss_tether_distance(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    a = RAM(ptr_1f);
    tmp = 0x1C;
    sum = (unsigned)a - tmp;
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!c) {
        m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xAE5E);
        return;
    }
    RAM(ptr_1f) = a;
    if (a < 0x18) {
        a = RAM(ent_z + y);
        tmp = 0x34;
        sum = (unsigned)a - tmp;
        c = (sum < 0x100);
        a = (uint8_t)sum;
        RAM(ent_z + x) = a;
        a = RAM(ent_z_hi + y);
        tmp = 0x00;
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        a = (uint8_t)sum;
        RAM(ent_z_hi + x) = a;
        RAM(ptr_1f) = 0x18;
    }
    a = RAM(ent_x + x);
    tmp = RAM(ent_x + y);
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ptr_1f_hi) = a;
    a = RAM(ent_x_hi + x);
    tmp = RAM(ent_x_hi + y);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ptr_21) = a;
    a = RAM(ptr_1f);
    if (c) {
        tmp = RAM(ptr_1f_hi);
        c = (a >= tmp);
        if (c)
            goto L_AF42;
        tmp = RAM(ent_x + y);
        sum = (unsigned)a + tmp + c;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        RAM(ent_x + x) = a;
        a = RAM(ent_x_hi + y);
        tmp = 0x00;
        sum = (unsigned)a + tmp + c;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        a = (uint8_t)sum;
    } else {
        tmp = RAM(ptr_1f_hi);
        sum = (unsigned)a + tmp + c;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        if (c)
            goto L_AF42;
        a = RAM(ent_x + y);
        tmp = RAM(ptr_1f);
        sum = (unsigned)a - tmp;
        c = (sum < 0x100);
        a = (uint8_t)sum;
        RAM(ent_x + x) = a;
        a = RAM(ent_x_hi + y);
        tmp = 0x00;
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        a = (uint8_t)sum;
    }
    RAM(ent_x_hi + x) = a;
    a = RAM(ptr_21);
    a ^= 0x80;
    a &= 0x80;
    RAM(ent_move_dir + x) = a;
    a = 0x60;
    tmp = RAM(ent_speed + x);
    c = (a >= tmp);
    if (!c)
        RAM(ent_speed + x) = a;
L_AF42:
    a = RAM(ent_flags_4b2 + x);
    a &= 0x10;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z) {
        m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xAF5F);
        return;
    }
    m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
    b5_loc_af49(m);
}

/* loc_af49 (bank 5 $AF49-$AF5D) */
void b5_clear_entity_climb_on_tether_land(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, z = m->z, n = m->n, v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b5_e_af97(m);
    x = m->x; y = m->y;
    a = RAM(unknown_0096);
    if (a != 0) {
        m->a = a; m->x = x; m->y = y;
        b5_sub_af5e(m);
        return;
    }
    RAM(ent_speed + x) = a;
    RAM(ent_height + x) = a;
    a = RAM(ent_flags_4b2 + x);
    a &= 0xEF;
    RAM(ent_flags_4b2 + x) = a;
    m->a = a; m->x = x; m->y = y;
    b5_sub_af5e(m);
}

/* sub_af5e (bank 5 $AF5E-$B09A) */
void b5_update_stage3_stage5_metatile_collision(M6 *m)
{
}

/* loc_b09b (bank 5 $B09B-$B0E8) */
void b5_land_entity_on_stage_metatile_floor(M6 *m)
{
    uint8_t a, x = m->x, c = 0, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    tmp = 0x02;
    c = (x >= tmp);
    if (!c) {
        if ((RAM(ent_state_575 + x) & 0x80) != 0) {
            a = RAM(ent_is_boss + x);
            z = (a == 0);
            n = (a >> 7) & 1;
            if (!z) {
                m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
                b5_e_b086(m);
                return;
            }
        }
        a = RAM(ent_hit_state + x);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!z) {
            m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
            b5_e_b086(m);
            return;
        }
    }
    a = RAM(ent_vel_y + x);
    tmp = 0x04;
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    a = 0x18;
    if (c)
        a = 0x14;
    tmp = RAM(ptr_26_hi);
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (c) {
        m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
        b5_e_b086(m);
        return;
    }
    a = 0x00;
    RAM(ent_height + x) = a;
    RAM(ent_field_467 + x) = a;
    if (x < 0x02) {
        a = RAM(ent_flags_4b2 + x);
        a &= 0xEF;
        RAM(ent_flags_4b2 + x) = a;
        a = RAM(ent_is_boss + x);
        if (a != 0) {
            m->a = a;
            b5_loc_b120(m);
            return;
        }
    }
    a |= RAM(ent_field_548 + x);
    if (a != 0) {
        m->a = a;
        b5_loc_b120(m);
        return;
    }
    RAM(ent_vel_y + x) = 0xFD;
    a = 0x00;
    RAM(ent_field_4d0 + x) = a;
    m->a = a;
    b5_loc_b120(m);
}

/* sub_b0e9 (bank 5 $B0E9-$B0F3) */
void b5_record_floor_contact_and_advance(M6 *m) {
    uint8_t temp = RAM(zp_temp_1b);
    
    /* Store the value to $CD and increment it */
    RAM(unknown_00cd) = temp;
    RAM(unknown_00cd)++;
    
    /* Advance Y by 2 */
    m->y += 2;
    
    /* Preserve A from the initial load */
    m->a = temp;
    
    /* Jump to the target routine */
    b5_e_afcb(m);
    return;
}

/* update_stage3_shaft_entity_data (bank 5 $B0F4-$B11F) */
void b5_update_stage3_shaft_entity_data(M6 *m) {
    uint8_t a = m->a;
    a &= 0x1F;
    RAM(tmp_1e) = a;

    uint8_t v = bus_read(m, 0xFD89 + m->y);
    v >>= 3;
    v &= 0x7E;
    RAM(tmp_1c) = v;

    a = RAM(tmp_1e);
    uint8_t tmp_1c_val = RAM(tmp_1c);
    if (a < tmp_1c_val) {
        m->a = a;
        m->c = 0;
        return;
    }

    v = bus_read(m, 0xFD88 + m->y);
    v >>= 3;
    v |= 0x01;
    RAM(tmp_1d) = v;

    if (v < RAM(tmp_1e)) {
        m->a = v;
        m->c = 0;
        return;
    }

    v = bus_read(m, 0xFD89 + m->y);
    v &= 0x0F;
    v <<= 1;
    RAM(ptr_26) = v;

    m->a = v;
    m->c = 1;
}

/* loc_b120 (bank 5 $B120-$B130) */
void b5_snap_entity_z_to_next_tile_row(M6 *m)
{
    uint8_t a, x = m->x, c = 0, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    RAM(unknown_00cd) = 0x01;
    a = RAM(ent_z + x);
    tmp = 0x20;
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    a &= 0xE0;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ent_z + x) = a;
    if (!c) {
        m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
        b5_sub_b13d(m);
        return;
    }
    m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
    jump_to(m, 0xB131);
}

/* sub_b13d (bank 5 $B13D-$B142) */
void b5_step_metatile_row_up_and_continue(M6 *m) {
    b5_sub_b143(m);
    b5_e_afbe(m); return;
}

#undef ptr_lo
/* sub_b143 (bank 5 $B143-$B150) */
void b5_sub_row_stride_from_metatile_ptr(M6 *m) {
    // Invert the value at unknown_00be and add it to ptr_21.
    // SEC sets carry to 1, so ADC effectively adds 1.
    uint8_t val = RAM(unknown_00be) ^ 0xFF;
    uint8_t ptr_lo = RAM(ptr_21);
    uint16_t sum = (uint16_t)val + ptr_lo + 1;

    // Store the low byte back to ptr_21 and update the A register.
    m->a = sum & 0xFF;
    RAM(ptr_21) = m->a;

    // If the addition did not overflow (carry is clear), decrement the high byte.
    if (sum <= 0xFF) {
        RAM(ptr_21_hi) -= 1;
    }
    // X and Y registers remain unchanged.
}
#define ptr_lo 0x00AEu

/* sub_b151 (bank 5 $B151-$B181) */
void b5_lookup_stage_metatile_collision_type(M6 *m)
{
    uint8_t a, x, y, c = 0, tmp;
    uint16_t ea;
    y = 0x00;
    ea = (uint16_t)((RAM(ptr_21) | ((uint16_t)RAM(ptr_21_hi) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_21_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_21_hi) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    x = RAM(level_load_step);
    if (x != 0x08) {
        if (x != 0x05)
            goto L_B178;
        tmp = 0x12;
        c = (a >= tmp);
        if (c)
            a = 0x00;
        y = a;
        if (((0x48 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xFD00 | ((0x48 + y) & 0xFF)));
        a = bus_read(m, (uint16_t)(0xFD48 + y));
        if (a != 0)
            goto L_B17E;
    }
    tmp = 0x2E;
    c = (a >= tmp);
    if (c)
        a = 0x00;
    y = a;
    if (((0x5A + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xFD00 | ((0x5A + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xFD5A + y));
    goto L_B17E;
L_B178:
    tmp = 0x3E;
    c = (a >= tmp);
    y = a;
    if (((0x0A + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xFD00 | ((0x0A + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xFD0A + y));
L_B17E:
    y = a;
    x = RAM(player_1_input);
    m->a = a; m->x = x; m->y = y; m->c = c;
}

/* update_stage3_shaft_entity_x_and_call_handler (bank 5 $B182-$B197) */
void b5_update_stage3_shaft_entity_x_and_call_handler(M6 *m) {
    uint8_t field_val = RAM(ent_field_548 + m->x);
    m->a = field_val;

    if (field_val == 0) {
        uint8_t x_lo = RAM(ent_x + m->x);
        uint16_t sum = x_lo + 2;
        uint8_t carry = (sum > 0xFF);
        uint8_t new_x = sum;
        
        m->a = new_x;
        RAM(ent_x + m->x) = new_x;
        
        if (carry) {
            RAM(ent_x_hi + m->x)++;
        }
    }
    
    b5_e_b0f0(m);
}

/* check_stage3_shaft_entity_flags_and_call_handler (bank 5 $B198-$B1CC) */
void b5_check_stage3_shaft_entity_flags_and_call_handler(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = 0, z = 0, n = 0, tmp;
    y--;
    tmp = 0x02;
    c = (x >= tmp);
    z = (x == tmp);
    n = (((uint8_t)(x - tmp)) >> 7) & 1;
    if (c) {
        m->a = a; m->y = y; m->c = c; m->z = z; m->n = n;
        b5_sub_b1cd(m);
        return;
    }
    a = RAM(level_load_step);
    tmp = 0x02;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (!z) {
        m->a = a; m->y = y; m->c = c; m->z = z; m->n = n;
        b5_sub_b1cd(m);
        return;
    }
    a = RAM(ent_flags_4b2 + x);
    a &= 0x10;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z) {
        a = RAM(ent_state_575 + x);
        tmp = 0x7C;
        c = (a >= tmp);
        if (c) {
            m->a = a; m->y = y;
            b5_sub_b1d0(m);
            return;
        }
        a = RAM(unknown_0539 + x);
        a &= 0xE0;
        a |= RAM(ent_height + x);
        a |= RAM(ent_field_548 + x);
        if (a != 0) {
            m->a = a; m->y = y;
            b5_sub_b1d0(m);
            return;
        }
        a = RAM((uint8_t)(joy_held + x));
        a &= 0x08;
        z = (a == 0);
        n = (a >> 7) & 1;
        if (z) {
            m->a = a; m->y = y; m->c = c; m->z = z; m->n = n;
            (void)m;
            return;
        }
        c = (a >> 7) & 1;
        a = (uint8_t)(a << 1);
        a |= RAM(ent_flags_4b2 + x);
        z = (a == 0);
        n = (a >> 7) & 1;
        RAM(ent_flags_4b2 + x) = a;
    }
    RAM(unknown_0096) = a;
    m->a = a; m->y = y; m->c = c; m->z = z; m->n = n;
    b5_sub_b1cd(m);
}

/* sub_b1cd (bank 5 $B1CD-$B1CF) */
void b5_continue_metatile_collision_scan(M6 *m) {
    b5_e_b0ef(m);
}

/* sub_b1d0 (bank 5 $B1D0-$B1D2) */
void b5_jump_check_stage_floor_drop(M6 *m) {
    b5_loc_b261(m);
    return;
}

/* loc_b1d3 (bank 5 $B1D3-$B208) */
void b5_check_stage_climbable_tile_entry(M6 *m) {
    uint8_t val = RAM(unknown_0539 + m->x);
    val &= 0xE0;
    if (val != 0) {
        b5_sub_b1cd(m);
        return;
    }

    m->a = 0;
    RAM(unknown_00cd) = m->a;

    m->a = bus_read(m, 0xFD89 + m->y);
    RAM(ent_facing_dir + m->x) = m->a;

    uint8_t diff = m->a - 0x0C;
    m->c = (m->a >= 0x0C) ? 1 : 0;
    m->z = (diff == 0) ? 1 : 0;
    m->n = (diff & 0x80) ? 1 : 0;
    if (m->z) {
        goto LB1EB;
    }
    b5_sub_b0e9(m);
    return;

LB1EB:
    m->a = RAM(ent_x + m->x);
    m->a &= 0x10;
    if (m->a != 0) {
        b5_sub_b1cd(m);
        return;
    }

    m->a = RAM(level_load_step);
    diff = m->a - 0x08;
    m->c = (m->a >= 0x08) ? 1 : 0;
    m->z = (diff == 0) ? 1 : 0;
    m->n = (diff & 0x80) ? 1 : 0;
    if (!m->z) {
        b5_e_b254(m);
        return;
    }

    diff = m->x - 0x02;
    m->c = (m->x >= 0x02) ? 1 : 0;
    m->z = (diff == 0) ? 1 : 0;
    m->n = (diff & 0x80) ? 1 : 0;
    if (m->c) {
        b5_sub_b1cd(m);
        return;
    }

    m->a = RAM(ent_state_575 + m->x);
    diff = m->a - 0x7C;
    m->c = (m->a >= 0x7C) ? 1 : 0;
    m->z = (diff == 0) ? 1 : 0;
    m->n = (diff & 0x80) ? 1 : 0;
    if (m->c) {
        b5_sub_b24b(m);
        return;
    }

    m->a = RAM(joy_held + m->x);
    m->a &= 0x0C;
    if (m->a == 0) {
        b5_sub_b24b(m);
        return;
    }

    b5_code_b209(m);
}

/* loc_b209 (bank 5 $B209-$B24A) */
void b5_toggle_climbable_tile_grab(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    tmp = 0x08;
    c = (a >= tmp);
    a = 0x40;
    if (!c)
        a = 0xC0;
    RAM(ptr_26_hi) = a;
    a = bus_read(m, (uint16_t)(0xFD88 + y));
    RAM(ptr_26) = a;
    a = RAM(ent_z + x);
    a &= 0x1F;
    tmp = RAM(ptr_26);
    sum = ((unsigned)tmp << 1) | c;
    c = (tmp >> 7) & 1;
    tmp = (uint8_t)sum;
    RAM(ptr_26) = tmp;
    if (c) {
        tmp = 0x1A;
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        a = (uint8_t)sum;
    }
    tmp = 0x06;
    c = (a >= tmp);
    if (c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b5_check_stage5_entity_flag_and_call_handler(m);
        return;
    }
    a = RAM(ent_flags_4b2 + x);
    a &= 0x10;
    if (a != 0)
        a = 0x80;
    a ^= RAM(ptr_26_hi);
    a ^= bus_read(m, (uint16_t)(0xFD88 + y));
    a &= 0xC0;
    if (a != 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b5_check_stage5_entity_flag_and_call_handler(m);
        return;
    }
    a = RAM(ent_flags_4b2 + x);
    a ^= 0x10;
    RAM(ent_flags_4b2 + x) = a;
    a &= 0x10;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b5_check_stage5_entity_flag_and_call_handler(m);
        return;
    }
    RAM(ent_speed + x) = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b5_e_ad1d(m);
    a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b5_check_stage5_entity_flag_and_call_handler(m);
}

/* check_stage5_entity_flag_and_call_handler (bank 5 $B24B-$B260) */
void b5_check_stage5_entity_flag_and_call_handler(M6 *m) {
    // If bit 4 of tmp_b2 is clear for this entity, call e_b0ef and exit.
    if ((RAM(tmp_b2 + m->x) & 0x10) == 0) {
        b5_e_b0ef(m);
        return;
    }

    // Set Y register to 5.
    m->y = 5;

    // Clear the lower 5 bits of the entity's X position, then set bit 3.
    m->a = (RAM(ent_x + m->x) & 0xE0) | 0x08;

    b5_e_b080(m);
}

/* sub_b2dc (bank 5 $B2DC-$B2DC) */
void b5_check_stage_floor_drop_done(M6 *m) {
    // sub_b2dc: rts
    // This routine simply returns to the caller.
    // No operations are performed.
    // Registers and flags are left unchanged as per the RTS semantics
    // (which are handled by the caller's return mechanism, not this routine).
}

/* loc_b2dd (bank 5 $B2DD-$B2F4) */
void b5_trigger_stage8_floor_drop(M6 *m)
{
    uint8_t a = m->a, x = m->x, c = 0, tmp;
    tmp = 0x02;
    c = (x >= tmp);
    if (c) {
        m->a = a; m->c = c;
        b5_sub_b0e9(m);
        return;
    }
    a = RAM((uint8_t)(joy_held + x));
    a &= 0x04;
    a |= RAM(ent_is_boss + x);
    a |= RAM(ent_field_548 + x);
    if (a != 0) {
        m->a = a; m->c = c;
        b5_sub_b0e9(m);
        return;
    }
    a = 0xA1;
    m->a = a;
    b5_sub_b2f5(m);
    a = m->a;
    m->a = a; m->c = c;
    b5_sub_b0e9(m);
}

/* sub_b2f5 (bank 5 $B2F5-$B312) */
void b5_begin_entity_pit_fall(M6 *m)
{
    uint8_t a = m->a, x = m->x;
    RAM(ent_z + x) = a;
    a = RAM(ent_flags_4a3 + x);
    a &= 0xEF;
    RAM(ent_flags_4a3 + x) = a;
    RAM(ent_vel_y + x) = 0x01;
    RAM(ent_field_5a2 + x) = 0x30;
    a = RAM(ent_flags_4b2 + x);
    a |= 0x08;
    RAM(ent_flags_4b2 + x) = a;
    m->a = a;
}

/* init_entity_z_and_x_from_camera (bank 5 $B313-$B352) */
void b5_init_entity_z_and_x_from_camera(M6 *m)
{
    uint8_t a, x = m->x, c = 0, n = 0, tmp;
    unsigned sum;
    RAM(ent_z + x) = 0x40;
    RAM(ent_z_hi + x) = 0x00;
    RAM(ent_state_575 + x) = 0x50;
    a = RAM(unknown_0539 + x);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    n = (a >> 7) & 1;
    if (!n) {
        m->a = a;
        return;
    }
    a = RAM(camera_x_lo);
    tmp = 0x40;
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ent_x + x) = a;
    a = RAM(camera_x_hi);
    tmp = 0x00;
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    RAM(ent_x_hi + x) = a;
    m->a = a;
    return;
    m->a = a;
}

/* sub_b412 (bank 5 $B412-$B46A) */
void b5_calc_stage_floor_table_ptr(M6 *m)
{
    uint8_t a, x = m->x, y, c = 0, z = 0, tmp;
    unsigned sum;
    RAM(zp_temp_1b) = 0xC0;
    y = RAM(ent_x_hi + x);
    RAM(ptr_21) = 0x02;
    a = RAM(level_load_step);
    a ^= 0x05;
    if (a == 0) {
        RAM(tmp_1d) = a;
        y = a;
        z = (y == 0);
        if (z)
            goto L_B455;
    }
    RAM(zp_temp_1b) = y;
    a = RAM(ent_x + x);
    a &= 0xE0;
    tmp = RAM(zp_temp_1b);
    c = tmp & 1;
    tmp >>= 1;
    RAM(zp_temp_1b) = tmp;
    tmp = (uint8_t)((a >> 1) | (c << 7));
    a = tmp;
    tmp = RAM(zp_temp_1b);
    c = tmp & 1;
    tmp >>= 1;
    RAM(zp_temp_1b) = tmp;
    tmp = (uint8_t)((a >> 1) | (c << 7));
    a = tmp;
    tmp = RAM(zp_temp_1b);
    c = tmp & 1;
    tmp >>= 1;
    RAM(zp_temp_1b) = tmp;
    tmp = (uint8_t)((a >> 1) | (c << 7));
    a = tmp;
    RAM(tmp_1d) = a;
    y = RAM(zp_temp_1b);
    a = RAM(level_load_step);
    if (a != 0x08) {
        RAM(ptr_21)++;
        y = 0x00;
        tmp = RAM(zp_temp_1b);
        c = tmp & 1;
        tmp >>= 1;
        RAM(zp_temp_1b) = tmp;
        if (c)
            y++;
        a = RAM(tmp_1d);
        tmp = (uint8_t)((a >> 1) | (c << 7));
        c = a & 1;
        a = tmp;
        tmp = RAM(tmp_1d);
        sum = (unsigned)a + tmp + c;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        RAM(tmp_1d) = a;
        if (!c)
            goto L_B455;
        y++;
    }
L_B455:
    RAM(ptr_1f_hi) = y;
    y = RAM(level_load_step);
    a = RAM(tmp_1d);
    tmp = bus_read(m, (uint16_t)(0xBA41 + y));
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ptr_1f) = a;
    a = RAM(ptr_1f_hi);
    tmp = bus_read(m, (uint16_t)(0xBA4D + y));
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    RAM(ptr_1f_hi) = a;
    y = 0x00;
    m->a = a; m->y = y;
}

/* clamp_stage1_ship_entity_x_and_speed (bank 5 $B4AC-$B4C2) */
void b5_clamp_stage1_ship_entity_x_and_speed(M6 *m) {
    uint8_t idx = m->x;
    uint8_t x_hi = RAM(ent_x_hi + idx);
    
    m->a = x_hi;
    m->c = (x_hi >= 0x08);

    if (x_hi == 0x08) {
        uint8_t target_x = 0x60;
        uint8_t current_x = RAM(ent_x + idx);

        // Clamp entity X to the boundary and zero its speed if it exceeds it.
        if (current_x > target_x) {
            RAM(ent_x + idx) = target_x;
            RAM(ent_speed + idx) = 0x00;
            m->a = 0x00;
        } else {
            m->a = target_x;
        }
        // Carry indicates whether the entity was already within bounds.
        m->c = (current_x <= target_x);
    }
}

/* sub_b4c3 (bank 5 $B4C3-$B4EA) */
void b5_nudge_stage1_entity_near_center(M6 *m) {
    uint8_t x = m->x;
    uint8_t carry_in = m->c;

    if ((RAM(unknown_0539 + x) & 0x20) == 0) {
        m->x = x;
        m->a = 0;
        m->z = 1;
        m->n = 0;
        return;
    }

    uint8_t pos = RAM(ent_pos_x + x);

    /* ADC #$28 uses the carry flag on entry. */
    uint16_t sum = (uint16_t)pos + 0x28 + carry_in;
    uint8_t a = (uint8_t)sum;
    uint8_t v = ((~(pos ^ 0x28) & (pos ^ a) & 0x80) != 0);

    /* CMP #$50 / BCS: stop if the adjusted position is >= $50. */
    if (a >= 0x50) {
        m->x = x;
        m->a = a;
        m->c = 1;
        m->z = (a == 0x50) ? 1 : 0;
        m->n = (((uint8_t)(a - 0x50)) & 0x80) ? 1 : 0;
        m->v = v;
        return;
    }

    /*
     * CMP #$28 selects the increment form:
     *   A >= $28: Y = 0,  A = 1,  carry = 1  -> add 2
     *   A <  $28: Y = FF, A = FF, carry = 0  -> add -1
     */
    uint8_t carry28 = (a >= 0x28) ? 1 : 0;
    uint8_t y = carry28 ? 0x00 : 0xFF;
    uint8_t a2 = carry28 ? 0x01 : 0xFF;

    uint8_t low = RAM(ent_x + x);
    sum = (uint16_t)a2 + low + carry28;
    uint8_t low_res = (uint8_t)sum;
    uint8_t low_carry = (sum > 0xFF) ? 1 : 0;
    RAM(ent_x + x) = low_res;

    uint8_t high = RAM(ent_x_hi + x);
    sum = (uint16_t)y + high + low_carry;
    uint8_t high_res = (uint8_t)sum;
    uint8_t high_carry = (sum > 0xFF) ? 1 : 0;
    RAM(ent_x_hi + x) = high_res;

    m->x = x;
    m->y = y;
    m->a = high_res;
    m->c = high_carry;
    m->z = (high_res == 0) ? 1 : 0;
    m->n = (high_res & 0x80) ? 1 : 0;
    m->v = ((~(y ^ high) & (y ^ high_res) & 0x80) != 0);
}

/* loc_b4eb (bank 5 $B4EB-$B4FD) */
void b5_clamp_stage1_player_min_x(M6 *m) {
    uint8_t d = (uint8_t)(m->x - 2u);
    m->c = (m->x >= 2u) ? 1u : 0u;
    m->z = (d == 0u) ? 1u : 0u;
    m->n = (d >> 7) & 1u;
    if (m->x >= 2u) {
        b5_sub_b501(m);
        return;
    }
    b5_sub_b4c3(m);
    m->a = RAM(ent_x_hi + m->x);
    m->z = (m->a == 0u) ? 1u : 0u;
    m->n = (m->a >> 7) & 1u;
    if (m->a != 0u) {
        b5_sub_b501(m);
        return;
    }
    m->a = 0x54u;
    {
        uint8_t ex = RAM(ent_x + m->x);
        uint8_t cmp = (uint8_t)(0x54u - ex);
        m->c = (0x54u >= ex) ? 1u : 0u;
        m->z = (cmp == 0u) ? 1u : 0u;
        m->n = (cmp >> 7) & 1u;
        if (!m->c) {
            b5_sub_b501(m);
            return;
        }
    }
    b5_code_b4fe(m);
}

/* update_stage6_entity_x_and_clamp_y (bank 5 $B77B-$B792) */
void b5_update_stage6_entity_x_and_clamp_y(M6 *m) {
    // Skip processing if the entity's high X coordinate is non-zero.
    if (RAM(ent_x_hi + m->x) != 0) {
        m->y = 4;
        b5_sub_b79f(m);
        return;
    }

    // Calculate target X position based on current Y.
    uint8_t current_y = RAM(ent_y + m->x);
    uint8_t target_x = 10 - current_y;
    if (current_y == 0) {
        target_x++;
    }

    // Update entity X if the target position is not less than the current X.
    uint8_t current_x = RAM(ent_x + m->x);
    if (target_x >= current_x) {
        RAM(ent_x + m->x) = target_x;
    }

    // Prepare Y register and jump to the next routine.
    m->y = 4;
    b5_sub_b79f(m);
}

/* clamp_entity_y_to_table_bounds (bank 5 $B79F-$B7B7) */
void b5_clamp_entity_y_to_table_bounds(M6 *m) {
    // Skip if the entity's high Y coordinate is non-zero (matches BNE after CMP #$00)
    if (RAM(ent_y_hi + m->x) != 0) return;

    uint8_t current_y = RAM(ent_y + m->x);
    uint8_t candidate;

    // Check first ROM table value
    candidate = bus_read(m, 0xB792 + m->y);
    if (candidate >= current_y) {
        RAM(ent_y + m->x) = candidate;
        return;
    }

    // Check second ROM table value
    candidate = bus_read(m, 0xB798 + m->y);
    if (candidate >= current_y) return;

    // Use the second value if it's smaller than current Y
    RAM(ent_y + m->x) = candidate;
}

/* sub_b7b8 (bank 5 $B7B8-$B7C2) */
void b5_dispatch_stage6_hall_collision(M6 *m) {
    // Entry at $B7B8: immediate tail call to $AC6C
    b5_e_ac6c(m); return;
}

/* sub_ba5a (bank 5 $BA5A-$BA8B) */
void b5_eval_stage_slope_offset(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = 0, tmp;
    uint16_t ea;
    unsigned sum;
    a = 0x00;
    tmp = RAM(zp_temp_1b);
    c = (tmp >> 7) & 1;
    tmp = (uint8_t)(tmp << 1);
    RAM(zp_temp_1b) = tmp;
    tmp = (uint8_t)((a << 1) | c);
    a = tmp;
    tmp = RAM(zp_temp_1b);
    c = (tmp >> 7) & 1;
    tmp = (uint8_t)(tmp << 1);
    RAM(zp_temp_1b) = tmp;
    tmp = (uint8_t)((a << 1) | c);
    a = tmp;
    RAM(tmp_1c) = a;
    ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_1f_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_1f_hi) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    a &= 0x0F;
    z = (a == 0);
    RAM(tmp_97) = a;
    if (z) {
        m->a = a;
        b5_sub_ba8e(m);
        return;
    }
    if (a != 0x01) {
        if (a != 0x02) {
            m->a = a;
            b5_sub_ba8e(m);
            return;
        }
        a = RAM(ent_x + x);
        a ^= 0x1F;
    } else {
        a = RAM(ent_x + x);
    }
    a &= 0x1F;
    RAM(zp_temp_91) = a;
    a = RAM(zp_temp_91);
    tmp = RAM(zp_temp_1b);
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(zp_temp_1b) = a;
    if (!c) {
        m->a = a;
        b5_sub_ba8e(m);
        return;
    }
    /* $BA8C: INC $1C; RTS */
    tmp = (uint8_t)(RAM(tmp_1c) + 1);
    RAM(tmp_1c) = tmp;
    z = (tmp == 0);
    n = (tmp >> 7) & 1;
    m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
}

/* sub_ba8e (bank 5 $BA8E-$BB48) */
void b5_check_stage4_asteroid_wall_collision(M6 *m)
{
}

/* sub_fe1d (bank 5 $FE1D-$FE25) */
void b5_decelerate_entity_speed(M6 *m) {
    uint8_t speed = RAM(ent_speed + m->x);
    if (speed != 0) {
        RAM(ent_speed + m->x) = speed - 1;
    }
}

/* sub_fe26 (bank 5 $FE26-$FF2B) */
void b5_update_stage4_ship_physics(M6 *m)
{
    uint8_t a, x, y = m->y, c = 0, z = 0, tmp;
    unsigned sum;
    x = RAM(player_1_input);
    a = RAM(unknown_00da);
    if (a != 0) {
        if (a == 0x02)
            RAM(unknown_00da) = 0xFF;
        y = 0xF0;
        a = RAM(ent_move_dir + x);
        tmp = 0xF4;
        c = (a >= tmp);
        z = (a == tmp);
        if (!z) {
            tmp = 0x02;
            sum = (unsigned)a - tmp - (unsigned)(1 - c);
            a = (uint8_t)sum;
            a &= 0xFE;
            RAM(ent_move_dir + x) = a;
            y = 0x30;
        }
        a = 0x06;
    } else {
        m->x = x;
        b5_sub_fe1d(m);
        if (RAM(ent_timer_584 + x) == 0) {
            a = RAM((uint8_t)(joy_held + x));
            a |= RAM(unknown_05cd + x);
            if ((a & 0x80) == 0) {
                a &= 0x04;
                if (a != 0)
                    goto L_FE6B;
            }
            if (RAM(ent_field_5a2 + x) == 0)
                goto L_FE76;
            m->x = x;
            b5_sub_fe1d(m);
            m->x = x;
            b5_sub_fe1d(m);
            a = 0xFC;
L_FE6B:
            a = (uint8_t)(a + RAM(ent_field_5a2 + x));
            if (a >= 0x64)
                goto L_FE76;
            RAM(ent_field_5a2 + x) = a;
        }
L_FE76:
        if ((RAM(ent_state_575 + x) & 0x80) == 0) {
            y = RAM(ent_title_screen_stage);
            tmp = 0x06;
            c = (y >= tmp);
            z = (y == tmp);
            if (!z)
                goto L_FEB7;
            RAM(ent_state_575 + x) = 0x18;
        }
        RAM(ent_facing_dir_5 + x)++;
        RAM(ent_facing_dir_5 + x)++;
        a = RAM(ent_move_dir + x);
        a = (uint8_t)(a + 0x06);
        RAM(ent_move_dir + x) = a;
        RAM(ent_field_548 + x)++;
        a = RAM(ent_field_548 + x);
        if (a < 0x30) {
            a &= 0x03;
            RAM(ent_flags_4a3 + x) = a;
            x = 0x80;
            m->a = a; m->x = x; m->y = y;
            return;
        }
        a = RAM(ent_state_575 + x);
        if ((a & 0x80) != 0) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
        RAM(ent_state_575 + x) = 0x50;
        a = 0x00;
        RAM(ent_field_548 + x) = a;
        m->a = a; m->x = x; m->y = y;
        return;
L_FEB7:
        a = RAM(unknown_05cd + x);
        if ((a & 0x80) != 0) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
        a = RAM(ent_timer_584 + x);
        if (a != 0) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
        RAM(zp_temp_1b) = RAM((uint8_t)(joy_held + x));
        a = 0x00;
        tmp = RAM(zp_temp_1b);
        sum = (tmp >> 1) | ((unsigned)c << 7);
        c = tmp & 1;
        tmp = (uint8_t)sum;
        RAM(zp_temp_1b) = tmp;
        if (c) {
            tmp = 0x03;
            sum = (unsigned)a - tmp - (unsigned)(1 - c);
            c = (sum < 0x100);
            a = (uint8_t)sum;
        }
        tmp = RAM(zp_temp_1b);
        sum = (tmp >> 1) | ((unsigned)c << 7);
        c = tmp & 1;
        tmp = (uint8_t)sum;
        RAM(zp_temp_1b) = tmp;
        if (c) {
            tmp = 0x02;
            sum = (unsigned)a + tmp + c;
            a = (uint8_t)sum;
        }
        a = (uint8_t)(a + RAM(ent_move_dir + x));
        RAM(ent_move_dir + x) = a;
        if (RAM(unknown_03b2 + x) != 0)
            RAM(unknown_03b2 + x)--;
        if ((RAM((uint8_t)(joy_held + x)) & 0x80) == 0) {
            a = RAM(ent_flags_4a3 + x);
            a &= 0xEF;
            RAM(ent_flags_4a3 + x) = a;
            a = 0x60;
            if (a != 0)
                goto L_FF23;
        }
        if ((RAM((uint8_t)(joy_pressed + x)) & 0x80) != 0) {
            if (RAM(unknown_03b2 + x) != 0) {
                a = RAM(ent_flags_4a3 + x);
                a |= 0x10;
                RAM(ent_flags_4a3 + x) = a;
            }
            RAM(unknown_03b2 + x) = 0x30;
        }
        y = 0xA0;
        a = RAM(ent_flags_4a3 + x);
        a >>= 1;
        a &= 0x08;
        if (a != 0)
            goto L_FF1B;
        y = RAM(unknown_05f0 + x);
        a = bus_read(m, (uint16_t)(0xFF2C + y));
        y = a;
        a = 0x04;
    }
L_FF1B:
    a = (uint8_t)(a + RAM(ent_speed + x));
    RAM(ent_speed + x) = a;
    a = y;
L_FF23:
    if (a >= RAM(ent_speed + x)) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    RAM(ent_speed + x) = a;
    m->a = a; m->x = x; m->y = y;
}

/* sub_ff7b (bank 5 $FF7B-$FF83) */
void b5_call_vram_blit_and_return_bank0(M6 *m) {
    // Execute the subroutine at $80EA
    b5_sub_80ea(m);

    // Clear the accumulator
    m->a = 0;

    // Write zero to address $FFB3
    bus_write(m, 0xFFB3, 0);
}

/* ---- Native C hardware shell (b5_nt_prep.c) ---- */
/* M15_SHELL: bank 5 GAMEPLAY $8003 $9F08 $A004 $A150 */
/* Private M15 native C hardware-shell implementation of Bank 5 nametable scroll-strip staging
 * (sub_9f08 + loc_a004 + loc_a150). Uses a local `sp` instead of 6502 TXS/PHA stack tricks.
 * Never commit or ship (lives in gitignored private/m6/shell/). */



extern void b5_update_stage3_shaft_entity_collision_buffer(M6 *m); /* $9EE0 */
extern void b5_unknown_a35e(M6 *m);                                /* $A35E */
extern void b5_calc_metatile_map_ptr(M6 *m);                         /* $A305 */
extern void b5_update_attack_id_and_process_entity_state(M6 *m);   /* $A18E */
extern void b5_loc_a215(M6 *m);                                    /* $A215 */

static inline uint8_t rd16(M6 *m, uint8_t zp_lo, uint8_t y)
{
    uint16_t base = (uint16_t)m->ram[zp_lo] | ((uint16_t)m->ram[(uint8_t)(zp_lo + 1)] << 8);
    return bus_read(m, (uint16_t)(base + y));
}

static void nt_prep_entry(M6 *m, uint8_t init_x)
{
    uint8_t a, x = init_x, y = 0x13, c = 0, sp;
    unsigned sum;
    int tiles = 0;

    do {
        m->ram[0x05D3 + y] = m15_rom_read(m, 5, (uint16_t)(0x9E55u + x));
        x--;
        y--;
    } while (!(y & 0x80u));

    m->ram[0xAD] = 0x00;
    if (m->ram[0x10] == 0x04) {
        a = m->ram[0xC7];
        if (a != 0) {
            if (a == 0xFF) {
                m->ram[0x37] = a;
                m->a = a; m->x = x; m->y = y;
                m15_delay_cycles(m, 375);
                return;
            }
            a = (uint8_t)((a << 3) - m->ram[0x8F]);
            m->ram[0x05E4] = a;
            a = (uint8_t)(m->ram[0xC7] + 1);
            m->ram[0xC7] = a;
            if (a < 0x1A) {
                a = 0x10;
                goto L_9F86;
            }
            a ^= 0x40;
            if (a == 0)
                m->ram[0xC7] = a;
            m->a = a; m->x = x; m->y = y;
            m15_delay_cycles(m, 405);
            return;
        }
    }

    a = m->ram[0x8D];
    x = a;
    if (((a ^ m->ram[0x99]) & 0xF8u) != 0) {
        c = (a >= m->ram[0x99]);
        a = (uint8_t)(a - m->ram[0x99]);
        c = (a >> 7) & 1;
        m->ram[0x99] = x;
        a = 0x00;
        if (!c)
            a = (uint8_t)(a + 4);
        goto L_9F86;
    }
    a = m->ram[0x10];
    if (a == 0x04 || a == 0x05 || a == 0x08) {
        m->a = a; m->x = x; m->y = y;
        m15_delay_cycles(m, 385);
        return;
    }
    a = m->ram[0x8F];
    x = a;
    if (((a ^ m->ram[0x9A]) & 0xF8u) == 0) {
        m->a = a; m->x = x; m->y = y;
        m15_delay_cycles(m, 400);
        return;
    }
    c = (a >= m->ram[0x9A]);
    a = (uint8_t)(a - m->ram[0x9A]);
    c = (a >> 7) & 1;
    m->ram[0x9A] = x;
    a = 0x08;
    if (!c)
        a = (uint8_t)(a + 4);

L_9F86:
    y = a;
    m->ram[0x36] = m15_get_s(m);
    m->ram[0xAD]++;
    m->ram[0xE0] = m->ram[0x89];
    x = 0x33;
    sum = (unsigned)(m->ram[0x8D] & 0xF8u) + (unsigned)m->ram[0x05D3 + y];
    c = (sum > 0xFFu);
    a = (uint8_t)sum;
    m->ram[0x1F] = a;
    if (a & 0x10u)
        x = 0xCC;
    sum = (unsigned)m->ram[0x8E] + (unsigned)m->ram[0x05D6 + y] + c;
    c = (sum > 0xFFu);
    m->ram[0x20] = (uint8_t)sum;
    m->ram[0x28] = x;
    if (m->ram[0x10] == 0x05) {
        x = m->ram[0x20];
        a = m15_rom_read(m, 5, (uint16_t)(0x9E71u + x));
        m->ram[0x20] = (uint8_t)(a & 0x0Fu);
        if (m->ram[0x05D5 + y] & 0x80u) {
            a = (uint8_t)(m15_rom_read(m, 5, (uint16_t)(0x9E71u + x)) & 0xF0u);
            m->ram[0x05D4] = a;
            m->ram[0x05D8] = a;
        }
    }
    sum = (unsigned)m->ram[0x8F] + (unsigned)m->ram[0x05D4 + y];
    c = (sum > 0xFFu);
    m->ram[0x23] = (uint8_t)sum;
    m->ram[0x24] = (uint8_t)(m->ram[0x90] + c);
    if (m->ram[0x10] == 0x02) {
        x = m->ram[0x05D5 + y];
        if (x < 0x01) {
            a = 0x07;
            x = 0x01;
        } else {
            a = 0x38;
            x = (m->ram[0x10] < 0x03) ? 0x10 : 0x80;
        }
        m->ram[0x06] = a;
        m->ram[0x07] = x;
        m->a = a; m->x = x; m->y = y;
        b5_update_stage3_shaft_entity_collision_buffer(m);
        a = m->a; x = m->x; y = m->y;
        if (m->ram[0x10] != 0)
            goto L_A002;
    }
    a = 0x00;
L_A002:
    m->ram[0x08] = a;

    /* ---- loc_a004 ---- */
    x = m->ram[0x28];
    m->ram[0x28] = m->ram[0xBE];
    a = m->ram[0x05D5 + y];
    m->ram[0x37] = a;
    if (a & 0x80u) {
        y = x;
        x = 0x0C;
        goto L_A053;
    }
    if (a != 0) {
        y = x;
        x = 0x1D;
        goto L_A053;
    }
    m->ram[0x28] = 0x01;
    a = (uint8_t)((m->ram[0x23] >> 1) & 0x0Cu);
    m->ram[0x1B] = a;
    a |= 0x01;
    m->ram[0x1C] = a;
    a ^= 0x03;
    m->ram[0x1D] = a;
    a |= 0x01;
    m->ram[0x1E] = a;
    x = 0xFF;
    a = m->ram[0x05D4 + y];
    m->a = a; m->x = x; m->y = y;
    b5_unknown_a35e(m);
    a = m->a; x = m->x; y = m->y;
    m->ram[0x9E] = a;
    m->ram[0x9D] = m->ram[0xA0];
    x = 0x1F;
    y = (m->ram[0x23] & 0x10u) ? 0xF0 : 0x0F;
    a = m->ram[0x1F];
    goto L_A06C;

L_A053:
    a = (uint8_t)(m->ram[0x1F] >> 3);
    m->ram[0x9E] = a;
    a &= 0x03;
    m->ram[0x1B] = a;
    a |= 0x04;
    m->ram[0x1C] = a;
    a ^= 0x0C;
    m->ram[0x1D] = a;
    a |= 0x04;
    m->ram[0x1E] = a;
    a = m->ram[0x23];
L_A06C:
    m->ram[0x27] = (uint8_t)(a & 0x18u);
    m->ram[0x26] = y;
    m->ram[0x01A4] = x;
    if (m->ram[0x10] == 0x04 && (m->ram[0x20] & 0x80u)) {
        m->ram[0x1F] = 0x00;
        m->ram[0x20] = 0x00;
    }
    m->a = a; m->x = x; m->y = y;
    b5_calc_metatile_map_ptr(m);
    sp = m->ram[0x01A4];
    x = 0x01;
    y = m->ram[0x08];
    if (y != 0) {
        y = 0x00;
        goto L_A164;
    }
    goto L_A0DF;

L_A099:
    m->ram[0x01A8] = m->ram[0x01A0];
    if (m->ram[0x37] & 0x80u) {
        x = 0x03;
        goto L_A0CB;
    }
    x = 0x08;
    a = m->ram[0x27];
    if (a == 0)
        goto L_A0CB;
    if (m->ram[0x37] != 0) {
        x--;
        m->ram[0x01A7] = m->ram[0x01A0];
    }
    if (a == 0x08)
        goto L_A0C6;
    if (a == 0x10)
        goto L_A0C1;
L_A0BC:
    m->ram[0x100u + (sp--)] = rd16(m, 0x1F, m->ram[0x1E]);
L_A0C1:
    m->ram[0x100u + (sp--)] = rd16(m, 0x1F, m->ram[0x1D]);
L_A0C6:
    m->ram[0x100u + (sp--)] = rd16(m, 0x1F, m->ram[0x1C]);
L_A0CB:
    m->ram[0x100u + (sp--)] = rd16(m, 0x1F, m->ram[0x1B]);

    {
        unsigned sub = (unsigned)m->ram[0x21] - (unsigned)m->ram[0x28];
        m->ram[0x21] = (uint8_t)sub;
        if (sub > 0xFFu)
            m->ram[0x22]--;
    }
    y = m->ram[0x08];
    if (y != 0) {
        a = (uint8_t)(m->ram[0x21] - m15_rom_read(m, 5, (uint16_t)(0xA4D5u + y)));
        if (((a & m->ram[0x06]) ^ m->ram[0x06]) != 0) {
            y = 0x00;
            goto L_A0DF;
        }
        y = 0x00;
        if (m->ram[0x06] == 0x07) {
            /* cmp #$07 -> C=1, adc $21 adds +1 */
            m->ram[0x21] = (uint8_t)(0x07u + m->ram[0x21] + 1u);
            goto L_A159;
        }
        if (m->ram[0x93] == 0)
            m->ram[0x04] = (uint8_t)(m->ram[0x04] + 5);
L_A159:
        {
            unsigned sub = (unsigned)m->ram[0x03] - (unsigned)m->ram[0x07];
            m->ram[0x03] = (uint8_t)sub;
            if (sub > 0xFFu)
                m->ram[0x04]--;
        }
L_A164:
        a = rd16(m, 0x03, y);
        {
            uint8_t lo = y;
            uint8_t b0 = a & 1;
            a >>= 1;
            lo = (uint8_t)((lo >> 1) | (b0 << 7));
            b0 = a & 1;
            a >>= 1;
            lo = (uint8_t)((lo >> 1) | (b0 << 7));
            m->ram[0x1F] = lo;
            m->ram[0x20] = a;
        }
        y = m->ram[0x10];
        a = (uint8_t)((uint8_t)(m->ram[0x21] - m15_rom_read(m, 5, (uint16_t)(0xA4D5u + y))) & 0x3Fu);
        a |= m->ram[0x1F];
        sum = (unsigned)a + (unsigned)m15_rom_read(m, 5, (uint16_t)(0xA4D5u + y));
        c = (sum > 0xFFu);
        m->ram[0x21] = (uint8_t)sum;
        m->ram[0x22] = (uint8_t)(m->ram[0x20] + m15_rom_read(m, 5, (uint16_t)(0xA4E2u + y)) + c);
        y = 0x00;
    }

L_A0DF:
    tiles++;
    a = rd16(m, 0x21, y);
    {
        uint16_t v = (uint16_t)a << 4;
        uint16_t base = (uint16_t)m->ram[0xBC] | ((uint16_t)m->ram[0xBD] << 8);
        /* Note: original sets $20 = y (which is 0) before 4x (asl a; rol $20), then 16-bit add $BC/$BD */
        uint16_t res = (uint16_t)(v + base);
        m->ram[0x1F] = (uint8_t)res;
        m->ram[0x20] = (uint8_t)(res >> 8);
    }
    y = rd16(m, 0x21, y);
    a = (uint8_t)(rd16(m, 0xBA, y) & m->ram[0x26]);
    m->ram[0x019F + x] = a;
    x--;
    if (x != 0)
        goto L_A0BC;

    if (sp & 0x80u)
        goto L_A12A;
    if (sp >= 0x0Cu)
        goto L_A099;
    m->ram[0x100u + (sp--)] = rd16(m, 0x1F, m->ram[0x1E]);
    if (sp & 0x80u)
        goto L_A12A;
    m->ram[0x100u + (sp--)] = rd16(m, 0x1F, m->ram[0x1D]);
    if (sp & 0x80u)
        goto L_A12A;
    m->ram[0x100u + (sp--)] = rd16(m, 0x1F, m->ram[0x1C]);
    if (sp & 0x80u)
        goto L_A12A;
    m->ram[0x100u + (sp--)] = rd16(m, 0x1F, m->ram[0x1B]);

L_A12A:
    m15_delay_cycles(m, 560 + tiles * 92);
    a = m->ram[0x37];
    m->a = a; m->x = m->ram[0x36]; m->y = y;
    m->z = (a == 0);
    m->n = (a >> 7) & 1;
    if (a != 0)
        b5_update_attack_id_and_process_entity_state(m);
    else
        b5_loc_a215(m);
}

void b5_prep_nametable_scroll_strip(M6 *m)
{
    nt_prep_entry(m, 0x27);
}

void b5_e_9f0c(M6 *m)
{
    nt_prep_entry(m, 0x13);
}

void b5_sub_8003(M6 *m)
{
    nt_prep_entry(m, 0x13);
}

/* ---- Native C hardware shell (b5_stage1_floor.c) ---- */
/* M15_SHELL: bank 5 GAMEPLAY $8012 $B501 $B5EC $B66E $B856 */
/* Private M15 native C implementation of Bank 5 floor & slope collision:
 *   $8012 sub_8012 (far_call entry -> $B886 per-stage floor/pit dispatcher + loop)
 *   $B856 check_entity_floor_and_pit (entry -> $AD6B)
 *   $B501 update_stage1_floor_collision + $B5EC check_stage1_ship_entity_x_alignment
 *   $B66E/$B6BC apply_stage1_floor_height + $B966-$BA35 floor tail ($BA12/$BA18 entries).
 * 100% pure RAM+ROM, cycle-instrumented. Never commit or ship (lives in gitignored private/m6/shell/). */


extern void b5_clamp_stage1_ship_entity_x_and_speed(M6 *m); /* $B4AC */
extern void b5_loc_ad6b(M6 *m);                             /* $AD6B */
extern void b5_loc_b4eb(M6 *m);                             /* $B4EB */
extern void b5_loc_ae61(M6 *m);                             /* $AE61 */
extern void b5_update_stage6_red_hall_entity_x_and_move_dir(M6 *m); /* $B7C3 */
extern void b5_check_entity_z_threshold_and_call_handler(M6 *m);    /* $B83C */
extern void b5_clamp_entity_y_to_table_bounds(M6 *m);       /* $B79F */
extern void b5_sub_acfb(M6 *m);                             /* $ACFB */
extern void b5_sub_b412(M6 *m);                             /* $B412 */
extern void b5_eval_stage_slope_offset(M6 *m);              /* $BA5A */

static void b5_b66e_impl(M6 *m, uint8_t a, uint8_t x, uint8_t y, uint8_t v, int at_b6bc);

static void b5_floor_tail_b966(M6 *m, uint8_t a, uint8_t x, uint8_t y, uint8_t v, int entry_mode)
{
    unsigned sum;
    uint8_t c = 0, z = 0, n = 0;
    if (entry_mode == 1) goto L_BA12;
    if (entry_mode == 2) goto L_BA18;

    a = m->ram[0x26];
    m->ram[0xCE] = a;
    if (a == 0) goto L_B985;
    if (a == 0xF0) goto L_B9A2;
    sum = (unsigned)m->ram[0x043Au + x] - a;
    c = (sum < 0x100u);
    a = (uint8_t)sum;
    m->ram[0x0476u + x] = a;
    sum = (unsigned)m->ram[0x042Bu + x] - (unsigned)(1u - c);
    c = (sum < 0x100u);
    a = (uint8_t)sum;
    if (!c) goto L_B997;
    if (a != 0) goto L_BA18;
    goto L_BA27;

L_B985:
    if (m->ram[0xEA] != 0) goto L_BA18;
    {
        uint16_t base = (uint16_t)m->ram[0x1F] | ((uint16_t)m->ram[0x20] << 8);
        a = bus_read(m, (uint16_t)(base + y));
    }
    m->ram[0x26] = a;
    m->ram[0xA4] = a;
    a = m->ram[0x1B];
    b5_b66e_impl(m, a, x, y, v, 0);
    return;

L_B997:
    if (m->ram[0xA5] != 0) goto L_BA17;
    if (m->ram[0xA4] >= m->ram[0x26]) goto L_B9F3;

L_B9A2:
    m->ram[0xCD] = 0x80;
    m->ram[0x041Cu + x] = m->ram[0x1D];
    m->ram[0x040Du + x] = m->ram[0x1E];
    if (m->ram[0x98] != 0) {
        if (x >= 2 || m->ram[0x0548u + x] != 0)
            m->ram[0x0566u + x] = 0x00;
    }
    m->ram[0x04A3u + x] &= 0xEFu;
    if (x < 2) {
        y = m->ram[0x10];
        a = m15_rom_read(m, 5, (uint16_t)(0xBA35u + y));
        if (a < m->ram[0x0566u + x])
            m->ram[0x0566u + x] = a;
    }
    y = m->ram[0x042Bu + x];
    if (y == 0) {
        a = m->ram[0x27];
        if (a == 0) goto L_BA18;
        m->ram[0x26] = a;
    }
    sum = (unsigned)m->ram[0x043Au + x] - m->ram[0x27];
    c = (sum < 0x100u);
    a = (uint8_t)sum;
    y = m->ram[0x042Bu + x];
    if (y != 0) goto L_BA14;
    if (c) goto L_BA24;

L_B9F3:
    m->ram[0x043Au + x] = m->ram[0x26];
    if (m->ram[0x0548u + x] == 0) {
        y = m->ram[0x10];
        if (y != 3) {
            a = 0x00;
            m->ram[0x04C1u + x] = a;
            m->ram[0x04D0u + x] = a;
        } else if (!(m->ram[0x04B2u + x] & 0x10u)) {
            a = 0xFD;
            m->ram[0x04C1u + x] = a;
            m->ram[0x04D0u + x] = a;
        }
    }

L_BA12:
    a = 0x00;
L_BA14:
    m->ram[0x0476u + x] = a;
L_BA17:
    z = (a == 0);
    n = (a >> 7) & 1u;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    return;

L_BA18:
    m->ram[0x04A3u + x] |= 0x08u;
    a = 0x08;
    goto L_BA14;

L_BA24:
    m->ram[0x0476u + x] = a;
L_BA27:
    if (m->ram[0xA5] != 0) goto L_BA17;
    a = m->ram[0xA4];
    c = (a >= 0x08);
    if (!c) goto L_BA17;
    sum = (unsigned)a - m->ram[0x26];
    c = (sum < 0x100u);
    a = (uint8_t)sum;
    if (!c) goto L_B9F3;
    goto L_BA17;
}

static void b5_b66e_impl(M6 *m, uint8_t a, uint8_t x, uint8_t y, uint8_t v, int at_b6bc)
{
    uint8_t c = 0, z = 0, n = 0, tmp;
    unsigned sum;

    if (at_b6bc) {
        m->ram[0x1B] = a;
        if ((m->ram[0x04B2u + x] & 0x08u) != 0)
            m->ram[0x041Cu + x] = m->ram[0x1B];
        goto L_B6CA;
    }

    m->ram[0x93] = a;
    a = m->ram[0x03C2u + x];
    if (a == 0x3E || a == 0x0F) {
        b5_floor_tail_b966(m, a, x, y, v, 1);
        return;
    }
    m->ram[0x041Cu + x] = m->ram[0x93];
    if ((m->ram[0x04B2u + x] & 0x09u) == 0) {
        a = 0x00;
        c = (x >= 0x02);
        if (!c) {
            if (m->ram[0x0539u + x] != 0)
                goto L_B6CA;
            a = (uint8_t)(m->ram[0x05B7u + x] + 0x02);
            m->ram[0x05B7u + x] = a;
            if (a < 0x08)
                goto L_B6CA;
            a = 0x00;
            m->ram[0x05B7u + x] = a;
        }
        m->ram[0x05A2u + x] = a;
        m->ram[0x04D0u + x] = a;
        m->ram[0x04FDu + x] = a;
        m->ram[0x04B2u + x] |= 0x08u;
        m->ram[0x04C1u + x] = 0x01;
    }

L_B6CA:
    if (m->ram[0x10] == 0x03) {
        a = m->ram[0x1D];
        tmp = m15_rom_read(m, 5, (uint16_t)(0xB46Cu + y));
        sum = (unsigned)a - tmp;
        c = (sum < 0x100u);
        a = (uint8_t)sum;
        m->ram[0x1B] = a;
        a = m->ram[0x1E];
        tmp = m15_rom_read(m, 5, (uint16_t)(0xB46Bu + y));
        sum = (unsigned)a - tmp - (unsigned)(1u - c);
        v = (((a ^ tmp) & (a ^ sum)) & 0x80u) != 0;
        c = (sum < 0x100u);
        a = (uint8_t)sum;
        if (a == 0) {
            a = m15_rom_read(m, 5, (uint16_t)(0xB46Du + y));
            tmp = m15_rom_read(m, 5, (uint16_t)(0xB472u + y));
            c = (a >= tmp);
            if (c) {
                a = 0x19;
                tmp = m->ram[0x041Cu + x];
                sum = (unsigned)a - tmp;
                v = (((a ^ tmp) & (a ^ sum)) & 0x80u) != 0;
                c = (sum < 0x100u);
                a = (uint8_t)sum;
                if (a & 0x80u) goto L_B71A;
                m->ram[0x1C] = a;
                a = (uint8_t)(a << 1);
                if (a < m->ram[0x1B]) {
                    a = m->ram[0x1B];
                    tmp = m->ram[0x1C];
                    sum = (unsigned)a - tmp;
                    v = (((a ^ tmp) & (a ^ sum)) & 0x80u) != 0;
                    a = (uint8_t)sum;
                    c = (a >> 7) & 1u;
                    a = (uint8_t)(a << 1);
                    if (c) goto L_B71A;
                    m->ram[0x1B] = a;
                }
                m->ram[0x1B] >>= 1;
                a = m15_rom_read(m, 5, (uint16_t)(0xB46Du + y));
                tmp = m->ram[0x1B];
                sum = (unsigned)a - tmp;
                v = (((a ^ tmp) & (a ^ sum)) & 0x80u) != 0;
                c = (sum < 0x100u);
                a = (uint8_t)sum;
                if (!c) goto L_B71A;
                tmp = m15_rom_read(m, 5, (uint16_t)(0xB472u + y));
                c = (a >= tmp);
                if (!c) goto L_B71A;
                goto L_B71D;
            }
            tmp = m->ram[0x1B];
            sum = (unsigned)a + tmp + c;
            v = ((~(a ^ tmp) & (a ^ sum)) & 0x80u) != 0;
            c = (sum > 0xFFu);
            a = (uint8_t)sum;
            if (c) goto L_B71A;
            tmp = m15_rom_read(m, 5, (uint16_t)(0xB472u + y));
            c = (a >= tmp);
            if (!c) goto L_B71D;
        }
L_B71A:
        a = m15_rom_read(m, 5, (uint16_t)(0xB472u + y));
L_B71D:
        m->ram[0x26] = a;
        m->ram[0xA4] = a;
    }

    if ((m->ram[0x04B2u + x] & 0x08u) == 0) {
        if (m->ram[0x10] != 0x03) {
            m->ram[0x041Cu + x]--;
            b5_floor_tail_b966(m, a, x, y, v, 0);
            return;
        }
        if (m->ram[0xC7] != 0x02 || m->ram[0x042Bu + x] != 0) {
            b5_floor_tail_b966(m, a, x, y, v, 0);
            return;
        }
        /* CMP #$02 left C=1, LDA $042B,X did not touch C -> SEC-equivalent SBC #$0A */
        a = m->ram[0x26];
        sum = (unsigned)a - 0x0Au;
        c = (sum < 0x100u);
        a = (uint8_t)sum;
        tmp = m->ram[0x043Au + x];
        sum = (unsigned)a - tmp - (unsigned)(1u - c);
        v = (((a ^ tmp) & (a ^ sum)) & 0x80u) != 0;
        c = (sum < 0x100u);
        a = (uint8_t)sum;
        if (!c) {
            b5_floor_tail_b966(m, a, x, y, v, 0);
            return;
        }
        a = m->ram[0x041Cu + x];
        sum = (unsigned)a + 0x10u + c;
        v = ((~(a ^ 0x10u) & (a ^ sum)) & 0x80u) != 0;
        c = (sum > 0xFFu);
        a = (uint8_t)sum;
        if (!c) {
            b5_floor_tail_b966(m, a, x, y, v, 0);
            return;
        }
        m->ram[0x0584u + x] = 0x00;
        c = (x >= 0x02);
        if (c)
            m->ram[0x05B1u + x] = 0x00;
        m->ram[0x041Cu + x] = 0xF7;
        m->ram[0x0557u + x] = m->ram[0x97];
        m->ram[0x0566u + x] = m->ram[0x98];
        m->x = x; m->y = y; m->c = c;
        b5_clamp_stage1_ship_entity_x_and_speed(m);
        c = m->c;
        m->ram[0x26] = 0x90;
        b5_floor_tail_b966(m, 0x90, x, y, v, 0);
        return;
    }

    a = m->ram[0x26];
    m->ram[0x04EEu + x] = a;
    b5_floor_tail_b966(m, a, x, y, v, 2);
}

static void b5_b5ec_impl(M6 *m, uint8_t x, uint8_t y, uint8_t c, uint8_t z, uint8_t v)
{
    uint8_t a, tmp;
    unsigned sum;

    if (!z)
        goto L_B624;
    a = m15_rom_read(m, 5, (uint16_t)(0xB473u + y));
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1u;
    a = tmp;
    if (c) {
        a = m->ram[0x03EFu + x];
        c = (a >= 0x04);
        z = (a == 0x04);
        if (c) {
            if (!z) goto L_B613;
            a = 0x10;
            tmp = m->ram[0x03FEu + x];
            sum = (unsigned)a - tmp - (unsigned)(1u - c);
            v = (((a ^ tmp) & (a ^ sum)) & 0x80u) != 0;
            c = (sum < 0x100u);
            a = (uint8_t)sum;
            if (c) goto L_B60E;
            tmp = m15_rom_read(m, 5, (uint16_t)(0xB46Eu + y));
            sum = (unsigned)a + tmp + c;
            v = ((~(a ^ tmp) & (a ^ sum)) & 0x80u) != 0;
            a = (uint8_t)sum;
            tmp = m15_rom_read(m, 5, (uint16_t)(0xB473u + y));
            c = (a >= tmp);
            if (c) goto L_B616;
            goto L_B613;
        }
L_B60E:
        a = m15_rom_read(m, 5, (uint16_t)(0xB46Eu + y));
        if (a != 0) goto L_B616;
    }
L_B613:
    a = m15_rom_read(m, 5, (uint16_t)(0xB473u + y));
L_B616:
    tmp = m->ram[0x041Cu + x];
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        b5_b66e_impl(m, a, x, y, v, 1);
        return;
    }
    if (c) {
        b5_b66e_impl(m, a, x, y, v, 0);
        return;
    }
    b5_b66e_impl(m, a, x, y, v, 1);
    return;

L_B620:
    a = 0x18;
    goto L_B669;

L_B624:
    a = m15_rom_read(m, 5, (uint16_t)(0xB474u + y));
    c = a & 1u;
    a >>= 1;
    if (c) {
        if (a == 0x0C) {
            a = m->ram[0x03EFu + x];
            c = (a >= 0x04);
            z = (a == 0x04);
            if (!z) goto L_B662;
            a = m->ram[0x03FEu + x];
            tmp = 0x30;
            sum = (unsigned)a - tmp - (unsigned)(1u - c);
            c = (sum < 0x100u);
            a = (uint8_t)sum;
            if (!c) goto L_B662;
            c = (a >= 0x40);
            if (c) {
                a ^= 0x7Fu;
                if (a & 0x80u) goto L_B662;
            }
            c = (a >= 0x20);
            if (c) a = 0x1F;
            sum = (unsigned)a + 0x18u + c;
            v = ((~(a ^ 0x18u) & (a ^ sum)) & 0x80u) != 0;
            a = (uint8_t)sum;
            if (a != 0) goto L_B669;
        }
        a = m->ram[0x03EFu + x];
        c = (a >= 0x05);
        z = (a == 0x05);
        if (!z) goto L_B662;
        a = m->ram[0x03FEu + x];
        tmp = 0xD0;
        sum = (unsigned)a - tmp - (unsigned)(1u - c);
        v = (((a ^ tmp) & (a ^ sum)) & 0x80u) != 0;
        c = (sum < 0x100u);
        a = (uint8_t)sum;
        if (!c) goto L_B620;
        sum = (unsigned)a + 0x17u + c;
        v = ((~(a ^ 0x17u) & (a ^ sum)) & 0x80u) != 0;
        a = (uint8_t)sum;
        c = (a >= 0x38);
        if (!c) goto L_B669;
    }
L_B662:
    a = m15_rom_read(m, 5, (uint16_t)(0xB474u + y));
    sum = (unsigned)a + 0x02u + c;
    v = ((~(a ^ 0x02u) & (a ^ sum)) & 0x80u) != 0;
    a = (uint8_t)sum;
    a &= 0xF8u;
L_B669:
    tmp = m->ram[0x041Cu + x];
    c = (a >= tmp);
    if (c) {
        b5_b66e_impl(m, a, x, y, v, 1);
        return;
    }
    b5_b66e_impl(m, a, x, y, v, 0);
}

void b5_apply_stage1_floor_height(M6 *m)
{
    b5_b66e_impl(m, m->a, m->x, m->y, m->v, 0);
    m15_delay_cycles(m, 145);
}

void b5_check_stage1_ship_entity_x_alignment(M6 *m)
{
    b5_b5ec_impl(m, m->x, m->y, m->c, m->z, m->v);
    m15_delay_cycles(m, 185);
}

void b5_update_stage1_floor_collision(M6 *m)
{
    uint8_t x = m->x;
    uint8_t move_dir = m->ram[0x0557u + x];
    m->ram[0x97] = move_dir;
    m->ram[0x98] = m->ram[0x0566u + x];

    if (x < 0x02) {
        uint8_t facing = m->ram[0x05B1u + x];
        if (facing != 0)
            m->ram[0x05B1u + x] = (uint8_t)(facing - 1);
    }

    uint8_t low = (uint8_t)(0x80u - m->ram[0x0458u + x]);
    uint8_t carry = (0x80u >= m->ram[0x0458u + x]);
    m->ram[0xA5] = low;

    uint16_t res = (uint16_t)0x08u - m->ram[0x041Cu + x] - (1u - carry);
    uint8_t mid = (uint8_t)res;
    carry = (res <= 0xFFu);
    m->ram[0x1D] = mid;

    res = (uint16_t)0x01u - m->ram[0x040Du + x] - (1u - carry);
    uint8_t high = (uint8_t)res;

    uint8_t c_low = (low >> 7) & 1u;
    low = (uint8_t)(low << 1);
    m->ram[0xA5] = low;
    uint8_t c_mid = (mid >> 7) & 1u;
    mid = (uint8_t)((mid << 1) | c_low);
    m->ram[0x1D] = mid;
    high = (uint8_t)((high << 1) | c_mid);
    m->ram[0x1E] = high;

    res = (uint16_t)low + m->ram[0x0449u + x];
    low = (uint8_t)res;
    uint8_t adc_carry = (res > 0xFFu);

    res = (uint16_t)mid + m->ram[0x03FEu + x] + adc_carry;
    mid = (uint8_t)res;
    m->ram[0x1D] = mid;
    adc_carry = (res > 0xFFu);

    res = (uint16_t)high + m->ram[0x03EFu + x] + adc_carry;
    high = (uint8_t)res;
    m->ram[0x1E] = high;
    m->ram[0xA5] = 0x00;

    uint8_t y = 0x00;
    uint8_t end_carry = 0;
    int iters = 0;

    for (;;) {
        iters++;
        uint8_t rom_hi = m15_rom_read(m, 5, (uint16_t)(0xB471u + y));
        res = (uint16_t)rom_hi - mid;
        uint8_t high_carry = (res <= 0xFFu);
        uint8_t rom_lo = m15_rom_read(m, 5, (uint16_t)(0xB470u + y));

        if (rom_lo & 0x80u) {
            if (m->ram[0xC7] == 0x02) {
                uint8_t y_plus = (uint8_t)(m->ram[0x041Cu + x] + 0x09u);
                if (y_plus < 0x20u) {
                    m->a = y_plus; m->x = x; m->y = y; m->c = 0; m->z = 0; m->n = 0; m->v = 0;
                    b5_clamp_stage1_ship_entity_x_and_speed(m);
                    y = 0x37;
                    uint8_t yh = m->ram[0x040Du + x];
                    b5_b5ec_impl(m, x, y, m->c, (yh == 0), m->v);
                    m15_delay_cycles(m, 330 + iters * 30);
                    return;
                }
            }

            uint8_t cpx_carry = (x >= 0x02);
            uint8_t a = m->ram[0x05B1u + x];
            if (cpx_carry) {
                uint8_t f3c2 = m->ram[0x03C2u + x];
                if (f3c2 != 0x4F) {
                    end_carry = (f3c2 >= 0x4F);
                    uint8_t yh = m->ram[0x040Du + x];
                    b5_b5ec_impl(m, x, y, end_carry, (yh == 0), m->v);
                    m15_delay_cycles(m, 330 + iters * 30);
                    return;
                }
                a = m->ram[0x0584u + x];
            }

            if (a != 0) {
                end_carry = cpx_carry;
            } else {
                uint8_t dir = m->ram[0x0557u + x];
                end_carry = (dir >= 0x40);
                if (dir == 0x40) {
                    if (m->ram[0x0476u + x] != 0)
                        m->ram[0x0566u + x] = 0x60;
                    else
                        goto lb59c;
                }
                m->ram[0x0557u + x] = 0x00;
            }

lb59c:
            if (x >= 0x02) m->ram[0x0584u + x] = 0x08;
            else m->ram[0x05B1u + x] = 0x08;

            {
                uint8_t dir = m->ram[0x0557u + x];
                end_carry = (dir >= 0x80);
                if (dir != 0x80 && m->ram[0x0476u + x] != 0) {
                    uint8_t yh = m->ram[0x040Du + x];
                    b5_b5ec_impl(m, x, y, end_carry, (yh == 0), m->v);
                    m15_delay_cycles(m, 350 + iters * 30);
                    return;
                }
                dir = m->ram[0x0557u + x];
                end_carry = (dir >= 0x80);
                if (dir == 0x80) {
                    uint16_t s = (uint16_t)0x0Cu + m->ram[0x0566u + x];
                    uint8_t ns = (uint8_t)s;
                    end_carry = (s > 0xFFu);
                    if (!(ns & 0x80u)) m->ram[0x0566u + x] = ns;
                } else {
                    uint8_t spd = m->ram[0x0566u + x];
                    if (spd >= 0x02) {
                        m->ram[0x0566u + x] = (uint8_t)(spd - 0x02u);
                        end_carry = 1;
                    } else {
                        m->ram[0x0557u + x] = 0x80;
                        m->ram[0x0566u + x] = 0x20;
                        end_carry = 0;
                    }
                }
            }
            {
                uint8_t yh = m->ram[0x040Du + x];
                b5_b5ec_impl(m, x, y, end_carry, (yh == 0), m->v);
                m15_delay_cycles(m, 360 + iters * 30);
                return;
            }
        }

        res = (uint16_t)rom_lo - high - (1u - high_carry);
        if (res <= 0xFFu) {
            end_carry = 1;
            break;
        }
        uint16_t y_sum = (uint16_t)y + 0x05u;
        y = (uint8_t)y_sum;
        if (y == 0x00) {
            end_carry = (y_sum > 0xFFu);
            break;
        }
    }

    {
        uint8_t yh = m->ram[0x040Du + x];
        b5_b5ec_impl(m, x, y, end_carry, (yh == 0), m->v);
        m15_delay_cycles(m, 300 + iters * 30);
    }
}

void b5_e_ba12(M6 *m)
{
    b5_floor_tail_b966(m, m->a, m->x, m->y, m->v, 1);
}

void b5_e_ba18(M6 *m)
{
    b5_floor_tail_b966(m, m->a, m->x, m->y, m->v, 2);
}

void b5_check_entity_floor_and_pit(M6 *m)
{
    b5_loc_ad6b(m);
}

static void b5_b8af_impl(M6 *m)
{
    uint8_t x = m->x;
    uint8_t stg = m->ram[0x10];
    if (stg == 0x04) { m->a = stg; m->c = 1; m->z = 1; m->n = 0; m6_call(m, 0xBA99u); return; }
    if (stg == 0x03) { m->a = stg; m->c = 1; m->z = 1; m->n = 0; b5_loc_b4eb(m); return; }
    if (stg == 0x06) { m->a = stg; m->c = 1; m->z = 1; m->n = 0; m6_call(m, 0xB7C6u); return; }
    if (stg == 0x02) { m->a = stg; m->c = 1; m->z = 1; m->n = 0; b5_loc_ae61(m); return; }
    if (stg == 0x08) {
        uint8_t y = m->ram[0xEA];
        m->y = y;
        if (y != 0) {
            m->a = stg; m->c = 1; m->z = 0; m->n = (y >> 7) & 1u;
            m6_call(m, 0xB7BBu);
            return;
        }
        if (m->ram[0x041Cu + x] == 0xFAu || (m->ram[0x04B2u + x] & 0x10u) != 0) {
            b5_loc_ad6b(m);
            return;
        }
        b5_floor_tail_b966(m, 0, x, y, m->v, 1);
        return;
    }
    if (stg == 0x09) {
        m->a = stg; m->c = 1; m->z = 1; m->n = 0;
        b5_update_stage6_red_hall_entity_x_and_move_dir(m);
        return;
    }

    /* @LB8CD: default / Stage 1, 5, etc. */
    if (x < 0x02 && m->ram[0x0584u + x] != 0) {
        b5_floor_tail_b966(m, m->ram[0x0584u + x], x, m->y, m->v, 1);
        m15_delay_cycles(m, 45);
        return;
    }
    if (m->ram[0x8E] >= 0x06) {
        m->a = 0x40; m->c = 1; m->z = 0; m->n = 0;
        b5_check_entity_z_threshold_and_call_handler(m);
        m->y = 0x05;
        b5_clamp_entity_y_to_table_bounds(m);
        m15_delay_cycles(m, 120);
        return;
    }
    if (x < 0x02) {
        int do_acfb = 0;
        if (m->ram[0x04B2u + x] & 0x10u) {
            do_acfb = 1;
        } else if (m->ram[0x041Cu + x] < 0xA4u) {
            uint8_t f = (uint8_t)(((m->ram[0x052Au + x] | m->ram[0x0539u + x]) & 0xE0u) | m->ram[0x0476u + x]);
            if (f == 0) do_acfb = 1;
        }
        if (do_acfb) {
            m->x = x;
            b5_sub_acfb(m);
            x = m->x;
            uint8_t f4b2 = (uint8_t)(m->ram[0x04B2u + x] & 0x10u);
            if (f4b2 != 0) {
                m->a = f4b2; m->z = 0; m->n = 0;
                m15_delay_cycles(m, 110);
                return;
            }
        }
    }

    /* @LB913 */
    m->x = x;
    b5_sub_b412(m);
    x = m->x;
    uint8_t y = 0x00;
    m->ram[0x26] = 0x00;
    m->ram[0x1B] = 0x00;
    m->ram[0x1C] = 0x00;
    m->ram[0x1D] = 0x00;
    m->ram[0x1E] = 0x00;

    int iters = 0;
    uint8_t a = 0;
    for (;;) {
        iters++;
        uint16_t base = (uint16_t)m->ram[0x1F] | ((uint16_t)m->ram[0x20] << 8);
        uint8_t b0 = bus_read(m, (uint16_t)(base + y));
        m->ram[0x1B] = b0;
        y = (uint8_t)(y + 1u);
        uint8_t b1 = bus_read(m, (uint16_t)(base + y));
        a = (uint8_t)(b0 | b1);
        if (a == 0) break;

        m->a = a; m->x = x; m->y = y;
        b5_eval_stage_slope_offset(m);
        x = m->x; y = m->y;

        unsigned s1 = (unsigned)m->ram[0x041Cu + x] - m->ram[0x1B];
        unsigned c1 = (s1 < 0x100u) ? 1u : 0u;
        unsigned s2 = (unsigned)m->ram[0x040Du + x] - m->ram[0x1C] - (1u - c1);
        unsigned c2 = (s2 < 0x100u) ? 1u : 0u;
        a = (uint8_t)s2;
        if (c2) break;

        m->ram[0x27] = m->ram[0x26];
        base = (uint16_t)m->ram[0x1F] | ((uint16_t)m->ram[0x20] << 8);
        a = (uint8_t)(bus_read(m, (uint16_t)(base + y)) & 0xF0u);
        m->ram[0x26] = a;
        /* c2 is 0 here: sbc #$0A subtracts 0x0A + 1 = 0x0B */
        unsigned z1 = (unsigned)a - 0x0Bu;
        unsigned zc1 = (z1 < 0x100u) ? 1u : 0u;
        a = (uint8_t)z1;
        unsigned z2 = (unsigned)a - m->ram[0x043Au + x] - (1u - zc1);
        unsigned zc2 = (z2 < 0x100u) ? 1u : 0u;
        a = (uint8_t)z2;
        if (zc2 && m->ram[0x042Bu + x] == 0) {
            m->ram[0x21] = 0x01;
        }
        m->ram[0x1D] = m->ram[0x1B];
        m->ram[0x1E] = m->ram[0x1C];
        m->ram[0x98] = m->ram[0x97];
        y = (uint8_t)(y + 1u);
        m->ram[0x21] = (uint8_t)(m->ram[0x21] - 1u);
        if (m->ram[0x21] == 0) break;
    }

    b5_floor_tail_b966(m, a, x, y, m->v, 0);
    m15_delay_cycles(m, 145 + iters * 95);
}

void b5_e_b886(M6 *m)
{
    m->ram[0xCD] = 0x00;
    m->ram[0xCE] = 0x00;
    uint8_t x = m->ram[0x88];
    m->x = x;
    if (x < 0x02) {
        if (m->ram[0xDA] != 0 && (m->ram[0x04A3u + x] & 0x80u) != 0) {
            b5_floor_tail_b966(m, m->ram[0x04A3u + x], x, m->y, m->v, 2);
            m15_delay_cycles(m, 45);
            return;
        }
        if (m->ram[0x05C1u + x] != 0) {
            m->ram[0x05C1u + x]--;
            if (m->ram[0x10] == 0x04) {
                m->a = 0x04; m->c = 1; m->z = 1; m->n = 0;
                m6_call(m, 0xBA99u);
                return;
            }
            b5_b8af_impl(m);
            b5_floor_tail_b966(m, m->a, m->x, m->y, m->v, 2);
            return;
        }
    }
    b5_b8af_impl(m);
}

void b5_sub_8012(M6 *m)
{
    b5_e_b886(m);
}

/* ---- Native C hardware shell (b5_vram_blit.c) ---- */
/* M15_SHELL: bank 5 $80EA $812A $8094 $80CF $82AA $82BA */
/* Private M15 native C hardware-shell implementation of Bank 5 stack-pop VRAM blitter.
 * Replaces the 32x unrolled (PLA; STA $2007) + TXS stack-pointer trick with a local `sp` index.
 * Never commit or ship (lives in gitignored private/m6/shell/). */


static void blit_slide(M6 *m, uint8_t *sp, int count)
{
    int i;
    for (i = 0; i < count; i++) {
        (*sp)++;
        bus_write(m, 0x2007, m->ram[0x100 + *sp]);
    }
}

void b5_vram_stack_blit_dispatch(M6 *m)
{
    uint8_t sp = m15_get_s(m);
    uint8_t a, x, y;
    uint16_t target;

    m->ram[0x36] = sp;
    a = m->ram[0x37];
    if (a == 0)
        goto L_8094;
    if (a & 0x80)
        goto L_80CF;

    bus_write(m, 0x2000, 0x04);
    m->ram[0x1B] = 0x04;
    bus_write(m, 0x2006, 0x20);
    bus_write(m, 0x2006, m->ram[0x9E]);
    y = 0x02;
    {
        unsigned d = 0xE7u - m->ram[0xE0];
        a = (d <= 0xFFu) ? (uint8_t)d : (uint8_t)(d - 0x10u);
    }
    a = (uint8_t)((a & 0xF8u) >> 1);
    m->ram[0x1D] = a;
    sp = (uint8_t)((a >> 2) + m->ram[0x9F]);
    goto L_811C;

L_8094:
    m->ram[0x1B] = 0x00;
    bus_write(m, 0x2000, 0x00);
    sp = m->ram[0x9F];
    y = 0x02;
    bus_write(m, 0x2006, m->ram[0x9D]);
    bus_write(m, 0x2006, m->ram[0x9E]);
    a = (uint8_t)((m->ram[0x9E] & 0x1Fu) << 2);
    m->ram[0x1C] = a;
L_80AE:
    target = (uint16_t)(0x812Au + a);
    m->ram[0x26] = (uint8_t)target;
    m->ram[0x27] = (uint8_t)(target >> 8);
    goto L_SLIDE;

L_80CF:
    if (a == 0xFFu) {
        for (y = 0; y != 0x48u; y = (uint8_t)(y + 2)) {
            bus_write(m, 0x2006, m->ram[0x600 + y]);
            bus_write(m, 0x2006, m->ram[0x601 + y]);
            bus_write(m, 0x2007, 0x00);
        }
        return;
    }
    /* $82D0 helper: 4 columns of 3 tiles */
    bus_write(m, 0x2000, 0x04);
    m->ram[0x1B] = 0x04;
    y = (uint8_t)((m->ram[0x8D] & 0x18u) >> 1);
    for (x = 4; x != 0; x--) {
        bus_write(m, 0x2006, 0x21);
        bus_write(m, 0x2006, m15_rom_read(m, 5, (uint16_t)(0x8305u + y)));
        bus_write(m, 0x2007, m15_rom_read(m, 5, (uint16_t)(0x8302u + y)));
        bus_write(m, 0x2007, m15_rom_read(m, 5, (uint16_t)(0x8303u + y)));
        bus_write(m, 0x2007, m15_rom_read(m, 5, (uint16_t)(0x8304u + y)));
        y = (uint8_t)(y + 4);
    }
    bus_write(m, 0x2006, 0x20);
    bus_write(m, 0x2006, (uint8_t)(m->ram[0x9E] & 0x1Fu));
    sp = 0xFFu;
    y = 0x01;
    target = 0x817Au;
    goto L_SLIDE;

L_811C:
    target = (uint16_t)(0x8132u + a);
    m->ram[0x26] = (uint8_t)target;
    m->ram[0x27] = (uint8_t)(target >> 8);
L_SLIDE:
    if (target >= 0x812Au && target <= 0x81AAu)
        blit_slide(m, &sp, (int)((0x81AAu - target) / 4u));
    y--;
    if (y == 0)
        goto L_821C;
    a = m->ram[0x1B];
    if (a & 0x80u) {
        target = 0x812Au;
        goto L_SLIDE;
    }
    if (a != 0) {
        sp = m->ram[0x9F];
        if (0x78u >= m->ram[0x1D]) {
            a = (uint8_t)(0x78u - m->ram[0x1D]);
            goto L_811C;
        }
        goto L_821C;
    }
    bus_write(m, 0x2006, m->ram[0x9D]);
    bus_write(m, 0x2006, (uint8_t)(m->ram[0x9E] & 0xE0u));
    a = (uint8_t)(0x80u - m->ram[0x1C]);
    goto L_80AE;

L_821C:
    bus_write(m, 0x2000, 0x10);
    if ((m->ram[0x1B] & 0x80u) || !(m->ram[0x9F] & 0x80u))
        return;
    y = 0x02;
    a = m->ram[0x9B];
    m->ram[0x1B] = a;
    if (a >= 0x84u) {
        m->ram[0x9B] = 0x80u;
        if (a < 0x86u) {
            if (a == 0x84u) {
                /* Palette fade/upload ($8271) */
                bus_write(m, 0x2006, 0x3F);
                x = m->ram[0xC1];
                bus_write(m, 0x2006, x);
                for (y = 0x10; y != 0; y--) {
                    int diff = (int)m->ram[(uint8_t)(0x5Bu + x)] - (int)m->ram[0xBF];
                    bus_write(m, 0x2007, diff >= 0 ? (uint8_t)diff : 0x0Fu);
                    x++;
                }
                bus_write(m, 0x2006, 0x00);
                bus_write(m, 0x2006, 0x00);
                return;
            }
            /* Block VRAM blit ($81EB / $81CB) */
            y = m->ram[0xAA];
            if (y & 0x80u) {
                sp = 0x8Fu;
                do {
                    bus_write(m, 0x2006, m->ram[0x100u + y]);
                    bus_write(m, 0x2006, m->ram[0x104u + y]);
                    x = m->ram[0xAC];
                    do {
                        sp++;
                        bus_write(m, 0x2007, m->ram[0x100u + sp]);
                        x--;
                    } while (x != 0);
                    y--;
                } while (y & 0x80u);
            } else {
                sp = 0x5Fu;
                do {
                    bus_write(m, 0x2006, m->ram[0x176u + y]);
                    bus_write(m, 0x2006, m->ram[0x17Bu + y]);
                    x = m->ram[0xAC];
                    do {
                        sp++;
                        bus_write(m, 0x2007, m->ram[0x100u + sp]);
                        x--;
                    } while (x != 0);
                    y--;
                } while (!(y & 0x80u));
            }
            return;
        }
        bus_write(m, 0x2006, 0x17);
        bus_write(m, 0x2006, 0xD0);
        sp = 0x5Fu;
        target = 0x812Au;
        goto L_SLIDE;
    }
    if (a >= 0x81u) {
        y = a;
        bus_write(m, 0x2006, (uint8_t)(m15_rom_read(m, 5, (uint16_t)(0x8042u + y)) ^ m->ram[0x9C]));
        m->ram[0x9B] = m15_rom_read(m, 5, (uint16_t)(0x8045u + y));
        bus_write(m, 0x2006, 0x62);
        bus_write(m, 0xFFC8, 0x15);
        x = m15_rom_read(m, 5, (uint16_t)(0x8048u + y));
        sp = x;
        if (!(x & 0x80u)) {
            for (y = 0x1E; y != 0; y--) {
                bus_write(m, 0x2007, 0x00);
                bus_write(m, 0x2007, 0x00);
            }
            goto L_821C;
        }
        y = 0x02;
        target = 0x813Au;
        goto L_SLIDE;
    }
    bus_write(m, 0x2006, 0x23);
    bus_write(m, 0x2006, 0xC0);
    sp = 0x1Fu;
    target = 0x812Au;
    goto L_SLIDE;
}

/* ---- Native C hardware shell (b5_wave12_collision.c) ---- */
/* M15_SHELL: bank 5 GAMEPLAY $B7C3 $B83C */
/* M15_HOOK: bank 5 LIVE $BA99=b5_e_ba99:95 */
/* Wave 12: Multi-stage Bank 5 collision routines — Stage 4 asteroid-wall metatile check ($BA99)
 * and Stage 7 red-hall bounds/Z-threshold ($B7C3/$B83C). */

/* $BA99-$BB48 (mid-entry of b5:$BA8E): Stage 4 space asteroid-wall metatile collision */
void b5_e_ba99(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c;
    if (RAM(ent_hit_state + x) != 0) {
        unsigned s = 0x08u + (unsigned)RAM(ent_move_dir + x);
        c = (s > 0xFFu) ? 1u : 0u;
        a = (uint8_t)s;
        RAM(ent_move_dir + x) = a;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = (a == 0); m->n = (a >> 7) & 1u;
        return;
    }
    if (RAM(tmp_c7) == 0xFFu) {
        m->a = 0xFFu; m->x = x; m->y = y; m->c = 1u; m->z = 1u; m->n = 0u;
        return;
    }
    {
        unsigned sx = (unsigned)RAM(ent_x + x) + (unsigned)RAM(tmp_8d);
        c = (sx > 0xFFu) ? 1u : 0u;
        a = (uint8_t)sx;
        RAM(zp_temp_1b) = a;
        RAM(ptr_21) = a;
        unsigned hi = (unsigned)RAM(unknown_008e) + c;
        c = (hi > 0xFFu) ? 1u : 0u;
        a = (uint8_t)hi;
        for (int i = 0; i < 3; i++) {
            uint8_t b = RAM(zp_temp_1b);
            uint8_t nc = (b >> 7) & 1u;
            RAM(zp_temp_1b) = (uint8_t)(b << 1);
            uint8_t na = (uint8_t)((a << 1) | nc);
            c = (a >> 7) & 1u;
            a = na;
        }
        c = (a >= 0x09u) ? 1u : 0u;
        if (c) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = (a == 0x09u); m->n = (((uint8_t)(a - 0x09u)) >> 7) & 1u;
            return;
        }
        RAM(tmp_1d) = a;
    }
    {
        unsigned sy1 = (unsigned)RAM(ent_y + x) + 0x08u + c;
        unsigned sy2 = (sy1 & 0xFFu) + (unsigned)RAM(unknown_008f);
        c = (sy2 > 0xFFu) ? 1u : 0u;
        RAM(tmp_1c) = (uint8_t)sy2;
        unsigned yhi = (unsigned)RAM(ent_field_0090) + c;
        c = (yhi > 0xFFu) ? 1u : 0u;
        a = (uint8_t)yhi;
        if (a != 0) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = (a >> 7) & 1u;
            return;
        }
    }
    {
        uint8_t t = (RAM(tmp_1c) & 0xE0u) >> 2;
        RAM(tmp_1e) = t;
        uint8_t c_lsr = t & 1u;
        unsigned idx1 = (unsigned)(t >> 1) + (unsigned)t + c_lsr;
        c = (idx1 > 0xFFu) ? 1u : 0u;
        unsigned idx2 = (idx1 & 0xFFu) + (unsigned)RAM(tmp_1d) + c;
        c = (idx2 > 0xFFu) ? 1u : 0u;
        a = (uint8_t)idx2;
        if ((a & 0x80u) != 0) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = 1;
            return;
        }
        y = a;
    }
    RAM(ptr_1f_hi) = 0x00u;
    a = RAM(ent_state_index + y);
    if (a == 0) {
        m->a = 0; m->x = x; m->y = y; m->c = c; m->z = 1; m->n = 0;
        return;
    }
    {
        uint8_t hi = 0;
        for (int i = 0; i < 4; i++) {
            uint8_t nc = (a >> 7) & 1u;
            a = (uint8_t)(a << 1);
            uint8_t nh = (uint8_t)((hi << 1) | nc);
            c = (hi >> 7) & 1u;
            hi = nh;
        }
        unsigned lo = (unsigned)a + (unsigned)RAM(unknown_00bc) + c;
        c = (lo > 0xFFu) ? 1u : 0u;
        RAM(ptr_1f) = (uint8_t)lo;
        unsigned fhi = (unsigned)hi + (unsigned)RAM(0x00BDu) + c;
        c = (fhi > 0xFFu) ? 1u : 0u;
        RAM(ptr_1f_hi) = (uint8_t)fhi;
    }
    {
        uint8_t tc = (RAM(tmp_1c) & 0x18u) >> 1;
        RAM(tmp_1c) = tc;
        y = ((RAM(ptr_21) >> 3) & 0x03u) | tc;
        uint16_t ptr = (uint16_t)((unsigned)RAM(ptr_1f) | ((unsigned)RAM(ptr_1f_hi) << 8));
        a = bus_read(m, (uint16_t)(ptr + y));
        if (a == 0) {
            m->a = 0; m->x = x; m->y = y; m->c = 0; m->z = 1; m->n = 0;
            return;
        }
    }
    RAM(unknown_00cd)++;
    RAM(tmp_1d) = 0x0Cu;
    RAM(ent_speed + x) = 0x00u;
    RAM(ent_field_5a2 + x) = 0x00u;
    RAM(tmp_1c) = 0x00u;
    RAM(ent_field_5b1 + x) = 0x80u;
    RAM(ent_hit_state + x) = 0x20u;
    a = RAM(unknown_03e2) ^ 0x81u;
    if (a == 0) {
        y = RAM(0x04E1u);
        if (y != 0) {
            RAM(0x04FFu) = 0x0Au;
            a = RAM(0x0559u) ^ 0x80u;
            RAM(0x0559u) = a;
        }
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = (a == 0); m->n = (a >> 7) & 1u;
}

/* $B83C-$B855: Stage 7 Z-threshold check and floor/pit dispatch */
void b5_check_entity_z_threshold_and_call_handler(M6 *m)
{
    uint8_t x = m->x;
    uint8_t thr = m->a;
    RAM(zp_temp_1b) = thr;
    uint8_t zhi = RAM(ent_z_hi + x);
    if (zhi != 0) {
        m->a = zhi; m->z = 0; m->n = (zhi >> 7) & 1u;
        m6_call(m, 0xB865u);
        return;
    }
    uint8_t ez = RAM(ent_z + x);
    uint8_t c = (thr >= ez) ? 1u : 0u;
    if (c) {
        m->a = thr; m->c = c; m->z = (thr == ez); m->n = (((uint8_t)(thr - ez)) >> 7) & 1u;
        m6_call(m, 0xB9F5u);
        return;
    }
    unsigned diff = (unsigned)ez - (unsigned)thr;
    uint8_t res = (uint8_t)diff;
    m->a = res;
    m->c = (diff < 0x100u) ? 1u : 0u;
    m->z = (res == 0);
    m->n = (res >> 7) & 1u;
    m->v = (((ez ^ thr) & (ez ^ res)) & 0x80u) ? 1u : 0u;
    m6_call(m, 0xBA14u);
}

/* $B7C3-$B83B: Stage 7 red-hall X/Y bounds and Z-threshold dispatcher */
void b5_update_stage6_red_hall_entity_x_and_move_dir(M6 *m)
{
    b5_update_stage6_entity_x_and_clamp_y(m);
    uint8_t x = m->x;
    m->y = 0x06u;
    if (RAM(level_load_step) != 0x06u) {
        m->a = 0x40u; m->z = 0; m->n = 0;
        b5_check_entity_z_threshold_and_call_handler(m);
        return;
    }
    if (x < 0x02u) {
        b5_sub_b4c3(m);
        x = m->x;
    }
    if ((RAM(ent_x_hi + x) & 0x80u) != 0) {
        RAM(ent_x_hi + x)++;
        RAM(ent_x + x) = 0x00u;
    }
    b5_clamp_entity_y_to_table_bounds(m);
    x = m->x;
    if (RAM(ent_x_hi + x) == 0) {
        m->a = 0x40u; m->z = 0; m->n = 0;
        b5_check_entity_z_threshold_and_call_handler(m);
        return;
    }
    if (RAM(tmp_c7) != 0 && x >= 0x02u) {
        if (0x20u >= RAM(ent_x + x)) {
            RAM(ent_x + x) = 0x20u;
            RAM(ent_move_dir + x) = 0x00u;
        }
    }
    uint8_t et = RAM(ent_field_3c2 + x);
    if (et == 0x0Eu) {
        m->a = 0x40u; m->z = 0; m->n = 0;
        b5_check_entity_z_threshold_and_call_handler(m);
        return;
    }
    if (et == 0x0Bu) {
        if (RAM(ent_x + x) >= 0xC0u && (RAM(ent_state_575 + x) & 0x80u) != 0) {
            m->a = RAM(ent_state_575 + x); m->c = 1u; m->z = 0; m->n = 1;
            b5_e_ba12(m);
            return;
        }
        m->a = 0x40u; m->z = 0; m->n = 0;
        b5_check_entity_z_threshold_and_call_handler(m);
        return;
    }
    {
        unsigned s1 = (unsigned)RAM(ent_y + x) - 0xB6u;
        uint8_t c1 = (s1 < 0x100u) ? 1u : 0u;
        unsigned s2 = (s1 & 0xFFu) + 0xB8u + c1;
        uint8_t lim = (uint8_t)s2;
        if (lim < RAM(ent_x + x)) {
            RAM(ent_x + x) = lim;
            if (x >= 0x02u)
                RAM(ent_move_dir + x) = 0x80u;
        }
    }
    if (RAM(ent_field_3c2 + x) == 0x3Cu) {
        m->a = 0x3Cu; m->c = 1u; m->z = 1u; m->n = 0;
        return;
    }
    m->a = 0x40u; m->z = 0; m->n = 0;
    b5_check_entity_z_threshold_and_call_handler(m);
}

/* ---- Native C hardware shell (b5_wave13_floor.c) ---- */
/* M15_SHELL: bank 5 GAMEPLAY $B261 */
/* Wave 13: Stage 3 & Stage 5 platform/ledge metatile floor snap ($B261). */

void b5_loc_b261(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c;
    a = RAM(lives_or_score);
    if (a == 0x08u) {
        if (x >= 0x02u)
            goto done;
        if ((RAM(joy_held + x) & 0x04u) | RAM(ent_field_548 + x))
            goto done;
        if (RAM(ent_pos_x + x) & 0x80u)
            goto done;
        m->x = x; m->y = y; m->c = c;
        m6_call(m, 0xB143u);
        x = m->x; c = m->c;
        {
            uint16_t ptr = (uint16_t)(RAM(ptr_21) | ((uint16_t)RAM(ptr_21_hi) << 8));
            a = (ptr < 0x0800u) ? RAM(ptr) : m15_rom_read(m, 5, ptr);
            y = 0;
        }
        if (a != 0x13u && a != 0x12u)
            goto done;
        a = RAM(ent_z + x) & 0x18u;
        if (a != 0x08u) {
            c = (a >= 0x08u) ? 1u : 0u;
            goto done;
        }
        /* $B2D2-$B2DB: lda ent_z,x; and #$E0; ora #$0C; jsr $B2F5 */
        a = (RAM(ent_z + x) & 0xE0u) | 0x0Cu;
        m->a = a; m->x = x; m->y = y; m->c = 1; m->z = (a == 0); m->n = (a >> 7) & 1u;
        m6_call(m, 0xB2F5u);
        return;
    }
    if (a != 0x02u)
        goto done;
    if (RAM(tmp_b2 + x) & 0x08u)
        goto done;
    a = RAM(ent_z + x) & 0xE0u;
    if (a != 0xA0u) {
        if (a != 0x40u)
            goto done;
        a = RAM(ent_x_hi + x);
        if (a != 0x0Bu && a != 0x1Du)
            goto done;
    }
    if (RAM(ent_pos_x + x) & 0x80u)
        goto done;
    m->x = x; m->y = y; m->c = c;
    m6_call(m, 0xB143u);
    m6_call(m, 0xB151u);
    x = m->x; y = m->y; c = m->c;
    if (c)
        goto done;
    a = m15_rom_read(m, 5, (uint16_t)(0xFD8Eu + y));
    if (a != 0xBBu)
        goto done;
    RAM(ent_pos_x + x) = 0xFFu;
    RAM(unknown_00cd) = 0x0Au;
    a = 0x0Au;
    c = 1;
done:
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = (a == 0); m->n = (a >> 7) & 1u;
    m15_delay_cycles(m, 75);
}

/* ---- Native C hardware shell (b5_wave14.c) ---- */
/* M15_SHELL: bank 5 GAMEPLAY $80BB $831E $83AE $840E $ACFA $B3DF $B4FE $BA8C */
/* Wave 14: Completes 100% of real non-vector Bank 5 code in native C11! */



void b5_sub_80bb(M6 *m)
{
    /* ldx #$48; ldy #$01; jsr @delay_5_loop ($FFEB); rts */
    m->x = 0x00u;
    m->y = 0x00u;
    m->z = 1;
    m->n = 0;
    m15_delay_cycles(m, 379);
}

void b5_sub_831e(M6 *m)
{
    int count = (m->x == 0) ? 256 : (int)m->x;
    m->x = 0x00u;
    m->z = 1;
    m->n = 0;
    m15_delay_cycles(m, count * 5 + 5);
}

void b5_loc_83ae(M6 *m)
{
    uint8_t v = (uint8_t)(RAM(ptr_06_hi) + 1u);
    RAM(ptr_06_hi) = v;
    m->z = (v == 0);
    m->n = (v >> 7) & 1u;
    b5_loc_83b0(m);
}

void b5_sub_840e(M6 *m)
{
    RAM(tmp_34) = m->a;
    m->y = RAM(0x0086u);
    m->x = RAM(player_1_input);
    m->z = (m->x == 0);
    m->n = (m->x >> 7) & 1u;
}

void b5_sub_acfa(M6 *m)
{
    (void)m;
}

void b5_stage_floor_check_b3df(M6 *m)
{
    /* $B3DF: jmp $B352 (which is the rts of init_entity_z_and_x_from_camera) */
    (void)m;
}

void b5_loc_b4fe(M6 *m)
{
    RAM(ent_x + m->x) = m->a;
    b5_update_stage1_floor_collision(m);
}

void b5_loc_ba8c(M6 *m)
{
    uint8_t v = (uint8_t)(RAM(tmp_1c) + 1u);
    RAM(tmp_1c) = v;
    m->z = (v == 0);
    m->n = (v >> 7) & 1u;
    b5_check_stage4_asteroid_wall_collision(m);
}

/* ---- Native C hardware shell (b5_wave9_space.c) ---- */
/* M15_SHELL: bank 5 GAMEPLAY $9D68 $9D7C $9DA1 $9DFC $9E06 $9E33 */
/* Private M15 Wave 9 native C Bank 5 Stage 4 space-level helpers:
 *   - $9D68 sub_9d68, $9D7C loc_9d7c (2-player thrust noise volume/freq calc)
 *   - $9DA1 loc_9da1, b5_code_9dfc ($9DFC), $9E06 loc_9e06, b5_e_8079 ($8079)
 *   - Eliminates ALL Bank 5 blockers of b0:$8688 update_all_entities!
 * Never commit or ship (lives in gitignored private/m6/shell/). */


void b5_e_8079(M6 *m)
{
    uint8_t x = m->x;
    unsigned sum = (unsigned)RAM(ent_speed + x) - RAM(ent_field_5a2 + x);
    uint8_t c = (sum < 0x100u) ? 1u : 0u;
    uint8_t a = (uint8_t)sum;
    uint8_t y = RAM(ent_move_dir + x);
    if (!c) {
        a ^= 0xFFu;
        y ^= 0x80u;
    }
    RAM((uint8_t)(zp_temp_1b + x)) = a;
    RAM((uint8_t)(tmp_1d + x)) = y;
    m->a = y; m->y = y; m->c = c; m->z = (y == 0); m->n = (y >> 7) & 1u;
}

void b5_calc_stage4_player_dir_from_joy(M6 *m)
{
    uint8_t x = m->x;
    uint8_t y = (uint8_t)(RAM((uint8_t)(0x30u + x)) & 0x0Fu);
    uint8_t a = m15_rom_read(m, 5, (uint16_t)(0x9E45u + y));
    RAM((uint8_t)(tmp_1d + x)) = a;
    y--;
    if ((y & 0x80u) == 0) {
        a = 0x40u;
        m->z = 0;
        m->n = 0;
    } else {
        m->z = 0;
        m->n = 1;
    }
    RAM((uint8_t)(zp_temp_1b + x)) = a;
    m->a = a;
    m->y = y;
}

static void b5_helper_9e33(M6 *m)
{
    b5_calc_stage4_player_dir_from_joy(m);
}

static void b5_tail_9e0d(M6 *m)
{
    uint8_t x = m->x;
    uint8_t y = 0x00u;
    uint8_t a = RAM(tmp_1c);
    uint8_t v1b = RAM(zp_temp_1b);
    uint8_t c = (a >= v1b) ? 1u : 0u;
    if (!c) {
        x--;
        y++;
        a = v1b;
    }
    /* $9E19 update_stage4_space_entity_sprite_depth */
    unsigned sum = (unsigned)a + 0x20u + c;
    c = (sum > 0xFFu) ? 1u : 0u;
    RAM(ent_field_5b1 + y) = (uint8_t)sum;
    a = RAM((uint8_t)(tmp_1d + x));
    RAM(unknown_05b3 + y) = a;
    a ^= 0x80u;
    RAM(unknown_05b3 + x) = a;
    a = RAM((uint8_t)(zp_temp_1b + x));
    c = a & 1u;
    a >>= 1;
    sum = (unsigned)a + RAM((uint8_t)(zp_temp_1b + x)) + c;
    RAM(ent_field_5b1 + x) = (uint8_t)sum;
    RAM(tmp_93)--;
    m->a = (uint8_t)sum;
    m->x = x;
    m->y = y;
    m->c = (sum > 0xFFu) ? 1u : 0u;
    m->z = (RAM(tmp_93) == 0);
    m->n = (RAM(tmp_93) >> 7) & 1u;
}

void b5_stage4_players_collide_by_joy(M6 *m)
{
    b5_helper_9e33(m);
    m->x++;
    b5_helper_9e33(m);
    b5_tail_9e0d(m);
}

void b5_code_9dfc(M6 *m)
{
    b5_stage4_players_collide_by_joy(m);
}

void b5_loc_9e06(M6 *m)
{
    b5_e_8079(m);
    m->x++;
    b5_e_8079(m);
    b5_tail_9e0d(m);
}

void b5_loc_9d7c(M6 *m)
{
    uint8_t a = m->a, x = m->x, c = m->c;
    unsigned sum;
    for (;;) {
        uint8_t j = RAM((uint8_t)(joy_held + x));
        if ((j & 0x80u) == 0 && RAM(unknown_00da) == 0) {
            sum = (unsigned)a - 0x30u - (unsigned)(1u - c);
            c = (sum < 0x100u) ? 1u : 0u;
            a = c ? (uint8_t)sum : 0x10u;
        }
        a >>= 4;
        RAM((uint8_t)(zp_temp_1b + x)) = a;
        c = (0x0Au >= RAM(ent_field_5a2 + x)) ? 1u : 0u;
        RAM((uint8_t)(tmp_1d + x)) = c ? 0x0Du : 0x0Au;
        x--;
        if ((x & 0x80u) != 0)
            break;
        /* Loop back to $9D6A: */
        RAM((uint8_t)(zp_temp_1b + x)) = 0x00u;
        RAM((uint8_t)(tmp_1d + x)) = 0x00u;
        sum = (unsigned)RAM(ent_field_5a2 + x) + RAM(ent_speed + x) + c;
        c = (sum > 0xFFu) ? 1u : 0u;
        a = (uint8_t)sum;
        if (c || (a & 0x80u) != 0)
            a = 0x7Fu;
    }
    m->a = a; m->x = x; m->c = c;
    b5_update_noise_volume_and_frequency(m);
    m15_delay_cycles(m, 110);
}

void b5_sub_9d68(M6 *m)
{
    uint8_t x = 0x01u;
    uint8_t c = m->c;
    RAM((uint8_t)(zp_temp_1b + x)) = 0x00u;
    RAM((uint8_t)(tmp_1d + x)) = 0x00u;
    unsigned sum = (unsigned)RAM(ent_field_5a2 + x) + RAM(ent_speed + x) + c;
    c = (sum > 0xFFu) ? 1u : 0u;
    uint8_t a = (uint8_t)sum;
    if (c || (a & 0x80u) != 0)
        a = 0x7Fu;
    m->a = a; m->x = x; m->c = c;
    b5_loc_9d7c(m);
}

void b5_loc_9da1(M6 *m)
{
    uint8_t a, x, y, c;
    unsigned sum;
    if (RAM(unknown_00da) != 0) {
        for (x = 3;; x--) {
            RAM((uint8_t)(joy_held + x)) &= 0x10u;
            if (x == 0) break;
        }
    }
    if ((RAM(0x031Du) | RAM(0x030Du)) == 0) {
        b5_sub_9d68(m);
    }
    x = 0x00u;
    RAM(tmp_93) = 0x00u;
    y = 0x01u;
    m->x = x; m->y = y;
    if (RAM(game_mode) == 0x02u || RAM(ent_type) == 0 || RAM(0x03C3u) == 0) {
        m15_delay_cycles(m, 55);
        return;
    }
    if ((RAM(ent_state_575) | RAM(0x0576u) | RAM(ent_timer_584)) != 0) {
        m15_delay_cycles(m, 65);
        return;
    }
    sum = (unsigned)RAM(ent_x + x) - RAM(ent_x + y);
    c = (sum < 0x100u) ? 1u : 0u;
    sum = (unsigned)(uint8_t)sum + 0x0Au + c;
    if ((uint8_t)sum >= 0x14u) {
        m15_delay_cycles(m, 80);
        return;
    }
    sum = (unsigned)RAM(ent_y + x) - RAM(ent_y + y);
    c = (sum < 0x100u) ? 1u : 0u;
    sum = (unsigned)(uint8_t)sum + 0x08u + c;
    if ((uint8_t)sum >= 0x10u) {
        m15_delay_cycles(m, 95);
        return;
    }
    if (RAM(area_id) != 0x07u) {
        b5_loc_9e06(m);
    } else {
        b5_code_9dfc(m);
    }
    m15_delay_cycles(m, 145);
}
