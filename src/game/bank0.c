/* M15 Bank 0 native C routines (generated from verified M6 C; contains no ROM data). */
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

/* Forward declarations for all routines in bank 0 */
void b0_add_score_bcd_and_check_1up(M6 *m);
void b0_advance_rng_state(M6 *m);
void b0_anim_op_add_speed_clamped_f0(M6 *m);
void b0_anim_op_check_stage_facing_and_bounds(M6 *m);
void b0_anim_op_decode_hitbox_and_attack(M6 *m);
void b0_anim_op_flip_facing_and_continue(M6 *m);
void b0_anim_op_land_entity_and_clear_vel_y(M6 *m);
void b0_anim_op_loop_if_scroll_gate_clear(M6 *m);
void b0_anim_op_play_sfx_or_dual_sfx(M6 *m);
void b0_anim_op_set_field_3e0_from_arg(M6 *m);
void b0_anim_op_set_flags_4a3_bit2(M6 *m);
void b0_anim_op_set_flags_4a3_bits56(M6 *m);
void b0_anim_op_set_speed_from_arg(M6 *m);
void b0_anim_op_skip_1_byte_and_continue(M6 *m);
void b0_anim_op_skip_hitbox_and_continue(M6 *m);
void b0_anim_op_spawn_projectile_or_weapon(M6 *m);
void b0_anim_op_trigger_knockback_if_hit_bit7(M6 *m);
void b0_animate_rising_explosion_smoke_e617(M6 *m);
void b0_animate_spark_palette_flash_f821(M6 *m);
void b0_apply_cur_entity_speed_and_dir(M6 *m);
void b0_apply_entity_speed_and_direction(M6 *m);
void b0_apply_grapple_damage_and_pick_anim(M6 *m);
void b0_apply_grapple_slam_hit_if_flag_bit2(M6 *m);
void b0_apply_gravity_speed_and_floor_check(M6 *m);
void b0_apply_hazard_hit_damage_20(M6 *m);
void b0_apply_hazard_hit_e1_to_player(M6 *m);
void b0_apply_jump_impulse_fe_and_move(M6 *m);
void b0_apply_player_floor_and_speed_after_hurt(M6 *m);
void b0_apply_player_jump_vel_from_flag_4b2(M6 *m);
void b0_apply_upward_bounce_fc_and_move(M6 *m);
void b0_apply_vel_y_from_zp3f_slot2(M6 *m);
void b0_apply_vertical_impulse_e8(M6 *m);
void b0_apply_vertical_vel_dc_or_24_by_carry(M6 *m);
void b0_arm_entity_5a2_and_flag_4b2_bit5(M6 *m);
void b0_attach_hazard_to_target_entity(M6 *m);
void b0_award_points_and_spawn_popup(M6 *m);
void b0_bank0_trampoline_bank3_ff6e(M6 *m);
void b0_bounce_ent_vel_y_half(M6 *m);
void b0_bounce_player_off_hazard_and_score_hit(M6 *m);
void b0_branch_apply_hazard_hit_e17f(M6 *m);
void b0_branch_entity_vel_y_done_8ea0(M6 *m);
void b0_branch_skip_enemy_grapple_damage(M6 *m);
void b0_branch_skip_entity_scan_if_zero(M6 *m);
void b0_branch_store_clamped_stage4_boss_x(M6 *m);
void b0_calc_boss_target_angle_and_move(M6 *m);
void b0_calc_entity_state_index_and_handle_collision(M6 *m);
void b0_calc_entity_target_dx_dy_and_heading(M6 *m);
void b0_calc_entity_vertical_distance_and_call_handler(M6 *m);
void b0_calc_entity_x_diff_and_set_dir(M6 *m);
void b0_calc_entity_xy_diff_and_check_lives(M6 *m);
void b0_calc_entity_z_diff_and_set_sign(M6 *m);
void b0_calc_entity_z_diff_and_set_vel_y(M6 *m);
void b0_calc_entity_z_height_and_apply_offset(M6 *m);
void b0_calc_entity_z_offset_and_clear_if_low(M6 *m);
void b0_calc_hp_level_from_entity_hp(M6 *m);
void b0_calc_mounted_entity_z_offset_from_frame(M6 *m);
void b0_call_sound_driver_from_bank0(M6 *m);
void b0_cap_entity_speed_at_80_f3cb(M6 *m);
void b0_cap_stage4_pod_speed_and_drift_y(M6 *m);
void b0_check_attack_flags_and_upgrade_hit_id(M6 *m);
void b0_check_attack_hit_confirmed_or_next(M6 *m);
void b0_check_attack_z_hitbox_overlap(M6 *m);
void b0_check_boss_melee_range_and_trigger_atk(M6 *m);
void b0_check_boss_speed_zero_for_turn(M6 *m);
void b0_check_boss_timer_ge_20_for_special(M6 *m);
void b0_check_camera_x_hi_and_call_handlers(M6 *m);
void b0_check_dark_queen_random_teleport(M6 *m);
void b0_check_dark_queen_script_51_active(M6 *m);
void b0_check_defender_frame_27_for_hit(M6 *m);
void b0_check_enemy_attack_range_fallback(M6 *m);
void b0_check_enemy_hit_sound_trigger(M6 *m);
void b0_check_enemy_target_in_attack_range(M6 *m);
void b0_check_enemy_target_player_switch(M6 *m);
void b0_check_ent_counter_4df_nonzero(M6 *m);
void b0_check_entity_action_and_call_attack_handler(M6 *m);
void b0_check_entity_attack_id_and_increment_timer(M6 *m);
void b0_check_entity_data_block_for_zero(M6 *m);
void b0_check_entity_flags_and_init_player_2(M6 *m);
void b0_check_entity_movement_direction_and_speed_sign(M6 *m);
void b0_check_entity_offscreen_or_adjust_z(M6 *m);
void b0_check_entity_offscreen_or_frame_zero(M6 *m);
void b0_check_entity_speed_and_call_handler(M6 *m);
void b0_check_entity_state_and_call_attack_handler(M6 *m);
void b0_check_entity_state_and_call_handler(M6 *m);
void b0_check_entity_state_and_call_hit_response(M6 *m);
void b0_check_entity_state_and_handle_player_1_input(M6 *m);
void b0_check_entity_state_and_hp(M6 *m);
void b0_check_entity_x_alignment_and_set_flag(M6 *m);
void b0_check_entity_y_threshold_call_handler(M6 *m);
void b0_check_entity_y_vs_cam_eca7(M6 *m);
void b0_check_floor_and_toggle_flag_on_timer(M6 *m);
void b0_check_game_timer_bit_and_toggle_entity_flag(M6 *m);
void b0_check_grapple_x_alignment_and_table(M6 *m);
void b0_check_hazard_hit_on_player_c313(M6 *m);
void b0_check_hazard_slot_matches_593(M6 *m);
void b0_check_hazard_speed_ff_trigger(M6 *m);
void b0_check_hazard_type_08_and_52a_bit7(M6 *m);
void b0_check_hazard_vel_y_and_z_overlap(M6 *m);
void b0_check_hazard_vel_y_fc_skip_hit(M6 *m);
void b0_check_hazard_xy_overlap_with_player(M6 *m);
void b0_check_hazard_z_overlap_with_player(M6 *m);
void b0_check_level_load_step_and_set_entity_flag(M6 *m);
void b0_check_level_load_step_and_swap_ram(M6 *m);
void b0_check_mine_detonate_or_move(M6 *m);
void b0_check_player_combo_chain_frame(M6 *m);
void b0_check_player_grapple_or_pickup_target(M6 *m);
void b0_check_player_grounded_for_jump_or_run(M6 *m);
void b0_check_player_in_boss_grab_zone_fd44(M6 *m);
void b0_check_player_standing_on_platform_d037(M6 *m);
void b0_check_player_y_threshold_94(M6 *m);
void b0_check_scroll_lock_and_player_trigger(M6 *m);
void b0_check_spawner_counter_48_68_b0(M6 *m);
void b0_check_stage1_ship_entity_speed(M6 *m);
void b0_check_stage2_pickup_or_hazard_hit_f2cf(M6 *m);
void b0_check_stage2_ship_entity_flag_and_call_handler(M6 *m);
void b0_check_stage2_ship_entity_speed_and_call_handler(M6 *m);
void b0_check_stage3_entity_flag_and_call_handler(M6 *m);
void b0_check_stage3_shaft_entity_flag_and_call_handler(M6 *m);
void b0_check_stage3_shaft_entity_state(M6 *m);
void b0_check_stage3_shaft_entity_x_range(M6 *m);
void b0_check_stage3_shaft_z_flag_and_call_handler(M6 *m);
void b0_check_stage4_boss_min_x_b0(M6 *m);
void b0_check_stage4_entity_in_bounds_or_despawn(M6 *m);
void b0_check_stage4_space_laser_hits(M6 *m);
void b0_check_stage6_red_hall_hazard_spawn(M6 *m);
void b0_check_stage_end_timer_and_player_pos(M6 *m);
void b0_check_stomp_or_knockdown_hit_e197(M6 *m);
void b0_check_thrown_weapon_entity_hits(M6 *m);
void b0_clamp_boss_height_from_floor_z_fd1e(M6 *m);
void b0_clamp_dark_queen_x_and_run_a473(M6 *m);
void b0_clamp_entity_min_screen_x_18(M6 *m);
void b0_clamp_entity_screen_x_18_to_e7(M6 *m);
void b0_clamp_player_z_on_ledge_ab02(M6 *m);
void b0_clamp_stage4_entity_position(M6 *m);
void b0_clear_chr_bytes_11xx_from_f6(M6 *m);
void b0_clear_chr_bytes_and_stream_player_tiles(M6 *m);
void b0_clear_entity_collision_buffer(M6 *m);
void b0_clear_entity_flag_and_calc_x_distance(M6 *m);
void b0_clear_entity_flag_and_set_speed(M6 *m);
void b0_clear_entity_flag_bit5_and_reset_fields(M6 *m);
void b0_clear_entity_height(M6 *m);
void b0_clear_entity_speed_bit_and_init_state(M6 *m);
void b0_clear_entity_status_and_call_handler(M6 *m);
void b0_clear_grapple_pair_flags(M6 *m);
void b0_clear_hit_bit7_and_spawn_d824(M6 *m);
void b0_clear_player_flag_bit4_and_step_abfa(M6 *m);
void b0_clear_ppu_ctrl_and_wait_for_vblank(M6 *m);
void b0_code_8cee(M6 *m);
void b0_code_8f68(M6 *m);
void b0_code_9e5c(M6 *m);
void b0_code_a029(M6 *m);
void b0_code_a2dc(M6 *m);
void b0_code_a3c9(M6 *m);
void b0_code_adad(M6 *m);
void b0_code_b1da(M6 *m);
void b0_code_b1f7(M6 *m);
void b0_code_b213(M6 *m);
void b0_code_b22c(M6 *m);
void b0_code_b237(M6 *m);
void b0_code_b23b(M6 *m);
void b0_code_b335(M6 *m);
void b0_code_b372(M6 *m);
void b0_code_b48b(M6 *m);
void b0_code_b4bb(M6 *m);
void b0_code_b9cc(M6 *m);
void b0_code_ba82(M6 *m);
void b0_code_c318(M6 *m);
void b0_code_c382(M6 *m);
void b0_code_c408(M6 *m);
void b0_code_c426(M6 *m);
void b0_code_c45f(M6 *m);
void b0_code_c4b3(M6 *m);
void b0_code_c82f(M6 *m);
void b0_code_caad(M6 *m);
void b0_code_cc80(M6 *m);
void b0_code_da74(M6 *m);
void b0_code_da85(M6 *m);
void b0_code_dad6(M6 *m);
void b0_code_db43(M6 *m);
void b0_code_dc6c(M6 *m);
void b0_code_e105(M6 *m);
void b0_code_e15c(M6 *m);
void b0_code_e7d6(M6 *m);
void b0_code_e82b(M6 *m);
void b0_code_e90d(M6 *m);
void b0_code_e929(M6 *m);
void b0_code_f078(M6 *m);
void b0_code_f312(M6 *m);
void b0_code_f3cb(M6 *m);
void b0_code_f3e0(M6 *m);
void b0_code_f5cb(M6 *m);
void b0_confirm_attack_hit_and_clear_sfx_cf(M6 *m);
void b0_copy_entity_dir_and_coords_y_to_x(M6 *m);
void b0_count_active_stage4_pod_and_branch(M6 *m);
void b0_dark_queen_teleport_noop_rts(M6 *m);
void b0_dec_abobo_entry_timer_584(M6 *m);
void b0_dec_ent_548_twice_and_shake_x_4(M6 *m);
void b0_dec_ent_counter_4df_or_despawn(M6 *m);
void b0_dec_stage4_boss_state_and_hp(M6 *m);
void b0_decrement_entity_state_bit_and_call_handler(M6 *m);
void b0_decrement_entity_state_timer_and_handle_zero(M6 *m);
void b0_decrement_entity_timer_and_handle_attack(M6 *m);
void b0_decrement_entity_timer_and_toggle_move_dir(M6 *m);
void b0_decrement_entity_x_and_call_state_handler(M6 *m);
void b0_decrement_entity_z_and_fall_threshold(M6 *m);
void b0_decrement_stage_timer_and_call_handlers(M6 *m);
void b0_delay_xy_busy_wait(M6 *m);
void b0_despawn_entity_ba50(M6 *m);
void b0_despawn_entity_c7f7(M6 *m);
void b0_despawn_entity_cba9(M6 *m);
void b0_despawn_entity_cc83(M6 *m);
void b0_despawn_entity_dc81(M6 *m);
void b0_despawn_entity_e07f(M6 *m);
void b0_despawn_entity_e82b(M6 *m);
void b0_despawn_entity_e867(M6 *m);
void b0_despawn_entity_eb53(M6 *m);
void b0_despawn_entity_f2b0(M6 *m);
void b0_despawn_entity_fd85(M6 *m);
void b0_despawn_projectile_c35c(M6 *m);
void b0_dispatch_b0_slot03_set_ent_x_from_cam(M6 *m);
void b0_dispatch_b0_slot09_set_ent_x_from_cam(M6 *m);
void b0_dispatch_b0_slot0c_gravity(M6 *m);
void b0_dispatch_b0_slot0f_clear_col(M6 *m);
void b0_dispatch_b0_slot12_fill_initial_nametable(M6 *m);
void b0_dispatch_b0_slot15_set_ent_x_from_cam(M6 *m);
void b0_dispatch_b0_slot18_set_ent_x_from_cam(M6 *m);
void b0_dispatch_b0_slot1b_set_ent_x_from_cam(M6 *m);
void b0_dispatch_b0_slot1e_set_ent_x_from_cam(M6 *m);
void b0_dispatch_b0_slot21_apply_cur_ent_speed(M6 *m);
void b0_dispatch_b0_slot24_set_ent_x_from_cam(M6 *m);
void b0_dispatch_b0_slot27_play_music_and_bank2(M6 *m);
void b0_dispatch_b0_slot2a_set_ent_x_from_cam(M6 *m);
void b0_dispatch_b0_slot2d_set_ent_x_from_cam(M6 *m);
void b0_dispatch_boss_phase_52a_action(M6 *m);
void b0_dispatch_entity_type_handler(M6 *m);
void b0_dispatch_hazard_collision_by_type(M6 *m);
void b0_dispatch_player_grapple_action(M6 *m);
void b0_drop_held_weapon_entity_on_hit(M6 *m);
void b0_drop_held_weapon_preserve_slot(M6 *m);
void b0_e_8109(M6 *m);
void b0_e_820b(M6 *m);
void b0_e_837a(M6 *m);
void b0_e_8384(M6 *m);
void b0_e_84b5(M6 *m);
void b0_e_84b7(M6 *m);
void b0_e_84b9(M6 *m);
void b0_e_8793(M6 *m);
void b0_e_8a2e(M6 *m);
void b0_e_8a3b(M6 *m);
void b0_e_8b63(M6 *m);
void b0_e_8b94(M6 *m);
void b0_e_8bad(M6 *m);
void b0_e_8c49(M6 *m);
void b0_e_8c4e(M6 *m);
void b0_e_8cfb(M6 *m);
void b0_e_8d3e(M6 *m);
void b0_e_8d6c(M6 *m);
void b0_e_8eab(M6 *m);
void b0_e_8ec7(M6 *m);
void b0_e_8ed1(M6 *m);
void b0_e_8f0a(M6 *m);
void b0_e_8f0d(M6 *m);
void b0_e_8f17(M6 *m);
void b0_e_8f67(M6 *m);
void b0_e_8f6d(M6 *m);
void b0_e_91b7(M6 *m);
void b0_e_91ca(M6 *m);
void b0_e_9277(M6 *m);
void b0_e_9457(M6 *m);
void b0_e_9461(M6 *m);
void b0_e_946a(M6 *m);
void b0_e_9472(M6 *m);
void b0_e_9476(M6 *m);
void b0_e_947a(M6 *m);
void b0_e_9495(M6 *m);
void b0_e_94a3(M6 *m);
void b0_e_9c4e(M6 *m);
void b0_e_9c51(M6 *m);
void b0_e_9c53(M6 *m);
void b0_e_9c5b(M6 *m);
void b0_e_9c68(M6 *m);
void b0_e_9c6a(M6 *m);
void b0_e_9cb9(M6 *m);
void b0_e_9cbc(M6 *m);
void b0_e_9d1a(M6 *m);
void b0_e_9d2c(M6 *m);
void b0_e_9d54(M6 *m);
void b0_e_9d5e(M6 *m);
void b0_e_9d63(M6 *m);
void b0_e_9d79(M6 *m);
void b0_e_9e54(M6 *m);
void b0_e_9fdb(M6 *m);
void b0_e_a128(M6 *m);
void b0_e_a2fb(M6 *m);
void b0_e_a307(M6 *m);
void b0_e_a32d(M6 *m);
void b0_e_a345(M6 *m);
void b0_e_a35e(M6 *m);
void b0_e_a3f1(M6 *m);
void b0_e_a406(M6 *m);
void b0_e_a431(M6 *m);
void b0_e_a43a(M6 *m);
void b0_e_a4d6(M6 *m);
void b0_e_a4dc(M6 *m);
void b0_e_a4e0(M6 *m);
void b0_e_a4e5(M6 *m);
void b0_e_a4ed(M6 *m);
void b0_e_a4f0(M6 *m);
void b0_e_a4f3(M6 *m);
void b0_e_a739(M6 *m);
void b0_e_a761(M6 *m);
void b0_e_a7bc(M6 *m);
void b0_e_a7df(M6 *m);
void b0_e_abfa(M6 *m);
void b0_e_ae3a(M6 *m);
void b0_e_b003(M6 *m);
void b0_e_b083(M6 *m);
void b0_e_b08d(M6 *m);
void b0_e_b090(M6 *m);
void b0_e_b169(M6 *m);
void b0_e_b16c(M6 *m);
void b0_e_b203(M6 *m);
void b0_e_b231(M6 *m);
void b0_e_b27a(M6 *m);
void b0_e_b36d(M6 *m);
void b0_e_b379(M6 *m);
void b0_e_b38c(M6 *m);
void b0_e_b395(M6 *m);
void b0_e_b3b2(M6 *m);
void b0_e_b3ce(M6 *m);
void b0_e_b45f(M6 *m);
void b0_e_b46d(M6 *m);
void b0_e_b475(M6 *m);
void b0_e_b480(M6 *m);
void b0_e_b4d0(M6 *m);
void b0_e_b529(M6 *m);
void b0_e_b557(M6 *m);
void b0_e_b563(M6 *m);
void b0_e_b56f(M6 *m);
void b0_e_b574(M6 *m);
void b0_e_b58c(M6 *m);
void b0_e_b5ab(M6 *m);
void b0_e_b602(M6 *m);
void b0_e_b605(M6 *m);
void b0_e_b60d(M6 *m);
void b0_e_b7d5(M6 *m);
void b0_e_b7da(M6 *m);
void b0_e_b7e2(M6 *m);
void b0_e_b842(M6 *m);
void b0_e_b968(M6 *m);
void b0_e_b973(M6 *m);
void b0_e_b9a5(M6 *m);
void b0_e_ba3f(M6 *m);
void b0_e_bb37(M6 *m);
void b0_e_bb4b(M6 *m);
void b0_e_bb81(M6 *m);
void b0_e_bbfa(M6 *m);
void b0_e_bbfd(M6 *m);
void b0_e_bc1d(M6 *m);
void b0_e_bc2a(M6 *m);
void b0_e_bea4(M6 *m);
void b0_e_bea7(M6 *m);
void b0_e_bebe(M6 *m);
void b0_e_bf40(M6 *m);
void b0_e_bf50(M6 *m);
void b0_e_bfb4(M6 *m);
void b0_e_bfc1(M6 *m);
void b0_e_bfdf(M6 *m);
void b0_e_c01d(M6 *m);
void b0_e_c0e3(M6 *m);
void b0_e_c100(M6 *m);
void b0_e_c110(M6 *m);
void b0_e_c1bf(M6 *m);
void b0_e_c1c2(M6 *m);
void b0_e_c2c2(M6 *m);
void b0_e_c36d(M6 *m);
void b0_e_c473(M6 *m);
void b0_e_c47d(M6 *m);
void b0_e_c495(M6 *m);
void b0_e_c4cf(M6 *m);
void b0_e_c4da(M6 *m);
void b0_e_c578(M6 *m);
void b0_e_c595(M6 *m);
void b0_e_c642(M6 *m);
void b0_e_c691(M6 *m);
void b0_e_c7b5(M6 *m);
void b0_e_c7f1(M6 *m);
void b0_e_c8de(M6 *m);
void b0_e_c8f2(M6 *m);
void b0_e_c9cf(M6 *m);
void b0_e_c9ea(M6 *m);
void b0_e_cad7(M6 *m);
void b0_e_cbff(M6 *m);
void b0_e_cc01(M6 *m);
void b0_e_cc42(M6 *m);
void b0_e_cc7b(M6 *m);
void b0_e_ccce(M6 *m);
void b0_e_cccf(M6 *m);
void b0_e_cd34(M6 *m);
void b0_e_cd7b(M6 *m);
void b0_e_ced3(M6 *m);
void b0_e_cf13(M6 *m);
void b0_e_cf2b(M6 *m);
void b0_e_cf42(M6 *m);
void b0_e_cf60(M6 *m);
void b0_e_cf68(M6 *m);
void b0_e_cf86(M6 *m);
void b0_e_cfc7(M6 *m);
void b0_e_d007(M6 *m);
void b0_e_d016(M6 *m);
void b0_e_d290(M6 *m);
void b0_e_d316(M6 *m);
void b0_e_d31a(M6 *m);
void b0_e_d320(M6 *m);
void b0_e_d36e(M6 *m);
void b0_e_d4f2(M6 *m);
void b0_e_d555(M6 *m);
void b0_e_d573(M6 *m);
void b0_e_d5af(M6 *m);
void b0_e_d5cd(M6 *m);
void b0_e_d5cf(M6 *m);
void b0_e_d649(M6 *m);
void b0_e_d66d(M6 *m);
void b0_e_d74c(M6 *m);
void b0_e_d7e6(M6 *m);
void b0_e_d824(M6 *m);
void b0_e_d906(M6 *m);
void b0_e_d90d(M6 *m);
void b0_e_d920(M6 *m);
void b0_e_d9e4(M6 *m);
void b0_e_da7e(M6 *m);
void b0_e_dace(M6 *m);
void b0_e_daf8(M6 *m);
void b0_e_db6f(M6 *m);
void b0_e_df61(M6 *m);
void b0_e_e094(M6 *m);
void b0_e_e0e3(M6 *m);
void b0_e_e189(M6 *m);
void b0_e_e194(M6 *m);
void b0_e_e1a2(M6 *m);
void b0_e_e1ac(M6 *m);
void b0_e_e1d9(M6 *m);
void b0_e_e22f(M6 *m);
void b0_e_e26a(M6 *m);
void b0_e_e324(M6 *m);
void b0_e_e4be(M6 *m);
void b0_e_e4c9(M6 *m);
void b0_e_e5e7(M6 *m);
void b0_e_e62a(M6 *m);
void b0_e_e783(M6 *m);
void b0_e_e809(M6 *m);
void b0_e_e846(M6 *m);
void b0_e_e987(M6 *m);
void b0_e_eb47(M6 *m);
void b0_e_ec06(M6 *m);
void b0_e_ec42(M6 *m);
void b0_e_ec44(M6 *m);
void b0_e_ec6e(M6 *m);
void b0_e_ec7f(M6 *m);
void b0_e_ec90(M6 *m);
void b0_e_ecbd(M6 *m);
void b0_e_ecc7(M6 *m);
void b0_e_eccb(M6 *m);
void b0_e_ecd4(M6 *m);
void b0_e_edaa(M6 *m);
void b0_e_edf4(M6 *m);
void b0_e_ee12(M6 *m);
void b0_e_eec6(M6 *m);
void b0_e_eeda(M6 *m);
void b0_e_ef7a(M6 *m);
void b0_e_ef82(M6 *m);
void b0_e_efaa(M6 *m);
void b0_e_efb6(M6 *m);
void b0_e_efb9(M6 *m);
void b0_e_efc5(M6 *m);
void b0_e_f094(M6 *m);
void b0_e_f0d7(M6 *m);
void b0_e_f2af(M6 *m);
void b0_e_f334(M6 *m);
void b0_e_f346(M6 *m);
void b0_e_f3ce(M6 *m);
void b0_e_f3d1(M6 *m);
void b0_e_f3d9(M6 *m);
void b0_e_f3dc(M6 *m);
void b0_e_f4bf(M6 *m);
void b0_e_f595(M6 *m);
void b0_e_f718(M6 *m);
void b0_e_f860(M6 *m);
void b0_e_f90f(M6 *m);
void b0_e_fa31(M6 *m);
void b0_e_fd43(M6 *m);
void b0_e_fdd8(M6 *m);
void b0_entity_z_action_noop_rts(M6 *m);
void b0_execute_grapple_strike_or_finisher(M6 *m);
void b0_face_target_and_step_boss_anim_f6b9(M6 *m);
void b0_far_call_b4_slot18_if_entity_alive(M6 *m);
void b0_far_call_b4_update_stage_camera(M6 *m);
void b0_far_call_b5_and_restore_cur_slot_x(M6 *m);
void b0_far_call_b5_prep_nametable_scroll_strip(M6 *m);
void b0_far_call_bank3_sfx(M6 *m);
void b0_far_call_bank3_spawn_wave(M6 *m);
void b0_far_call_bank5_floor_check(M6 *m);
void b0_fill_chr_tiles_11a0_from_0700(M6 *m);
void b0_fill_initial_nametable_scroll_strips(M6 *m);
void b0_find_boss_partner_entity_type0a(M6 *m);
void b0_find_free_or_popup_entity_slot(M6 *m);
void b0_flip_entity_flags_from_table_bd5a(M6 *m);
void b0_get_entity_flag_from_game_timer_bit(M6 *m);
void b0_get_linked_entity_slot_y_from_a(M6 *m);
void b0_handle_boss_hurt_timer_and_reset_dedf(M6 *m);
void b0_handle_entity_hit(M6 *m);
void b0_handle_entity_hit_and_toggle_move_dir(M6 *m);
void b0_handle_entity_hit_response(M6 *m);
void b0_handle_entity_landing(M6 *m);
void b0_handle_entity_state_switch(M6 *m);
void b0_handle_player_1_input_for_state(M6 *m);
void b0_handle_player_action_state(M6 *m);
void b0_handle_player_action_state_and_entity_logic(M6 *m);
void b0_handle_player_attack_button_b_press(M6 *m);
void b0_handle_player_hit_response(M6 *m);
void b0_handle_stage3_shaft_entity_state(M6 *m);
void b0_hazard_attach_noop_rts(M6 *m);
void b0_hazard_hit_noop_rts(M6 *m);
void b0_inc_boss_phase_counter_548(M6 *m);
void b0_increment_24bit_playtime_counter(M6 *m);
void b0_increment_entity_collision_buffer(M6 *m);
void b0_increment_player_1_input_timer_and_call_handler(M6 *m);
void b0_increment_stage3_shaft_entity_x_threshold(M6 *m);
void b0_increment_stage_timer_and_wrap(M6 *m);
void b0_increment_title_screen_stage_and_clear_collision(M6 *m);
void b0_init_entity_from_player_1_input(M6 *m);
void b0_init_entity_position_and_call_handler(M6 *m);
void b0_init_entity_state_and_call_input_handler(M6 *m);
void b0_init_entity_vel_y_and_move_dir(M6 *m);
void b0_init_explosion_state_30(M6 *m);
void b0_init_ff18_entry(M6 *m);
void b0_init_or_tick_abobo_boss_entry_f59d(M6 *m);
void b0_init_player_1_facing_and_state(M6 *m);
void b0_init_player_1_state_and_fields(M6 *m);
void b0_init_player_2_state_and_flags(M6 *m);
void b0_init_player_jump_velocity(M6 *m);
void b0_init_player_state_and_direction(M6 *m);
void b0_init_ppu_scroll_and_mask(M6 *m);
void b0_init_ship_entity_flags_and_scroll(M6 *m);
void b0_init_ship_entity_state(M6 *m);
void b0_init_stage1_ship_entity(M6 *m);
void b0_init_stage2_ship_entity_attack_timer(M6 *m);
void b0_init_stage2_ship_entity_state(M6 *m);
void b0_init_stage3_shaft_entity_state_and_flags(M6 *m);
void b0_init_stage4_boss_tail_segment(M6 *m);
void b0_init_stage4_projectile_type24(M6 *m);
void b0_init_stage5_entity_action_from_state(M6 *m);
void b0_init_stage5_entity_and_call_handler(M6 *m);
void b0_init_stage5_entity_and_call_handlers(M6 *m);
void b0_init_stage5_entity_mode_02(M6 *m);
void b0_init_stage5_entity_state_and_move(M6 *m);
void b0_init_stage6_red_hall_entity_state_and_flags(M6 *m);
void b0_jmp_attack_hitbox_body_check(M6 *m);
void b0_jmp_attack_scan_next_slot_a(M6 *m);
void b0_jmp_attack_scan_next_slot_b(M6 *m);
void b0_jmp_player_air_or_hurt_handler(M6 *m);
void b0_jmp_player_attack_and_jump_input(M6 *m);
void b0_jmp_player_check_grapple_or_attack(M6 *m);
void b0_jmp_player_default_melee_attack(M6 *m);
void b0_jmp_player_held_weapon_attack(M6 *m);
void b0_jmp_player_start_combo_finisher(M6 *m);
void b0_jmp_start_player_grapple_type57(M6 *m);
void b0_jmp_update_grabbed_enemy_pos(M6 *m);
void b0_jump_anim_script_continue_d746(M6 *m);
void b0_jump_apply_entity_speed_and_dir(M6 *m);
void b0_jump_boss_anim_step_a473(M6 *m);
void b0_jump_check_hazard_hit_c313(M6 *m);
void b0_jump_dark_queen_action_check_e920(M6 *m);
void b0_jump_dispatch_player_grapple_action(M6 *m);
void b0_jump_kill_entity_a410_efd2(M6 *m);
void b0_jump_lift_grappled_enemy_b171(M6 *m);
void b0_jump_next_attack_target_slot(M6 *m);
void b0_jump_next_hazard_collision_e0e3(M6 *m);
void b0_jump_player_combat_finish_b003(M6 *m);
void b0_jump_player_idle_anim_eeda(M6 *m);
void b0_jump_player_pickup_check_b38c(M6 *m);
void b0_jump_player_walk_anim_eec6(M6 *m);
void b0_jump_select_grapple_knee_or_throw(M6 *m);
void b0_jump_set_hazard_flag_and_hit_cbd6(M6 *m);
void b0_jump_spawn_explosion_c7f1(M6 *m);
void b0_jump_spawn_stage4_laser_9fa5(M6 *m);
void b0_jump_stage3_bike_hazard_f07d(M6 *m);
void b0_jump_stage4_boss_chase_a345(M6 *m);
void b0_jump_stage4_boss_retreat_a32d(M6 *m);
void b0_jump_stage4_boss_update_a128(M6 *m);
void b0_jump_stage7_boss_handler_d97e(M6 *m);
void b0_jump_start_entity_anim_script_d266(M6 *m);
void b0_jump_sync_attached_boss_part_e576(M6 *m);
void b0_jump_walker_attack_step_f43b(M6 *m);
void b0_jump_walker_fall_check_f48c(M6 *m);
void b0_launch_detached_boss_part_left(M6 *m);
void b0_lift_grappled_enemy_and_start_throw(M6 *m);
void b0_load_area_music_track_id(M6 *m);
void b0_load_cur_slot_y_and_add_score_bcd(M6 *m);
void b0_load_ent_566_and_update_facing_dir(M6 *m);
void b0_load_entity_speed_and_flags_from_table(M6 *m);
void b0_load_entity_speed_from_table_and_call_handler(M6 *m);
void b0_load_player_action_data_and_decrement_timer(M6 *m);
void b0_load_stage25_entity_action_data(M6 *m);
void b0_load_stage4_entity_xy_from_table(M6 *m);
void b0_load_stage_chr_and_palettes(M6 *m);
void b0_loc_8bb3(M6 *m);
void b0_loc_8c3b(M6 *m);
void b0_loc_8e20(M6 *m);
void b0_loc_903a(M6 *m);
void b0_loc_91c6(M6 *m);
void b0_loc_93d9(M6 *m);
void b0_loc_9491(M6 *m);
void b0_loc_9a5e(M6 *m);
void b0_loc_9c70(M6 *m);
void b0_loc_9e57(M6 *m);
void b0_loc_9ef4(M6 *m);
void b0_loc_9f15(M6 *m);
void b0_loc_9f72(M6 *m);
void b0_loc_a016(M6 *m);
void b0_loc_a1b0(M6 *m);
void b0_loc_a1b3(M6 *m);
void b0_loc_a377(M6 *m);
void b0_loc_a3c2(M6 *m);
void b0_loc_a3c9(M6 *m);
void b0_loc_a3f8(M6 *m);
void b0_loc_a5ee(M6 *m);
void b0_loc_a9cb(M6 *m);
void b0_loc_aa2b(M6 *m);
void b0_loc_abba(M6 *m);
void b0_loc_ad6f(M6 *m);
void b0_loc_adba(M6 *m);
void b0_loc_ae15(M6 *m);
void b0_loc_ae29(M6 *m);
void b0_loc_ae32(M6 *m);
void b0_loc_b1c2(M6 *m);
void b0_loc_b1da(M6 *m);
void b0_loc_b237(M6 *m);
void b0_loc_b242(M6 *m);
void b0_loc_b291(M6 *m);
void b0_loc_b308(M6 *m);
void b0_loc_b372(M6 *m);
void b0_loc_b398(M6 *m);
void b0_loc_b3e9(M6 *m);
void b0_loc_b448(M6 *m);
void b0_loc_b486(M6 *m);
void b0_loc_b4a2(M6 *m);
void b0_loc_b4bb(M6 *m);
void b0_loc_b4be(M6 *m);
void b0_loc_b52c(M6 *m);
void b0_loc_b566(M6 *m);
void b0_loc_b5d5(M6 *m);
void b0_loc_b5e0(M6 *m);
void b0_loc_b7cf(M6 *m);
void b0_loc_b8f7(M6 *m);
void b0_loc_b8f8(M6 *m);
void b0_loc_b976(M6 *m);
void b0_loc_b9d4(M6 *m);
void b0_loc_ba78(M6 *m);
void b0_loc_ba9d(M6 *m);
void b0_loc_baa7(M6 *m);
void b0_loc_bb45(M6 *m);
void b0_loc_bb86(M6 *m);
void b0_loc_bdb3(M6 *m);
void b0_loc_bdc9(M6 *m);
void b0_loc_be71(M6 *m);
void b0_loc_beae(M6 *m);
void b0_loc_c25e(M6 *m);
void b0_loc_c313(M6 *m);
void b0_loc_c382(M6 *m);
void b0_loc_c385(M6 *m);
void b0_loc_c3c4(M6 *m);
void b0_loc_c3ee(M6 *m);
void b0_loc_c408(M6 *m);
void b0_loc_c7ab(M6 *m);
void b0_loc_c82f(M6 *m);
void b0_loc_c919(M6 *m);
void b0_loc_c925(M6 *m);
void b0_loc_cbd6(M6 *m);
void b0_loc_cc3e(M6 *m);
void b0_loc_cc80(M6 *m);
void b0_loc_cc86(M6 *m);
void b0_loc_d08f(M6 *m);
void b0_loc_d975(M6 *m);
void b0_loc_d97e(M6 *m);
void b0_loc_da74(M6 *m);
void b0_loc_da79(M6 *m);
void b0_loc_dacf(M6 *m);
void b0_loc_df33(M6 *m);
void b0_loc_e0f8(M6 *m);
void b0_loc_e14b(M6 *m);
void b0_loc_e15c(M6 *m);
void b0_loc_e15e(M6 *m);
void b0_loc_e176(M6 *m);
void b0_loc_e197(M6 *m);
void b0_loc_e1b3(M6 *m);
void b0_loc_e4a9(M6 *m);
void b0_loc_e576(M6 *m);
void b0_loc_e5b8(M6 *m);
void b0_loc_e906(M6 *m);
void b0_loc_e920(M6 *m);
void b0_loc_efd5(M6 *m);
void b0_loc_f2b0(M6 *m);
void b0_loc_f3cb(M6 *m);
void b0_loc_f3e3(M6 *m);
void b0_loc_f48c(M6 *m);
void b0_loc_f561(M6 *m);
void b0_loc_f5cb(M6 *m);
void b0_loc_f6c2(M6 *m);
void b0_loc_faa7(M6 *m);
void b0_loc_fd13(M6 *m);
void b0_loc_fdb6(M6 *m);
void b0_lock_scroll_32_and_move_entity(M6 *m);
void b0_move_ent_x_by_a_dir_y(M6 *m);
void b0_mul8_ya_hi_to_1b(M6 *m);
void b0_offset_boss_frame_plus_21(M6 *m);
void b0_oscillate_entity_vel_y_wave(M6 *m);
void b0_pick_random_boss_special_attack_4c_3a(M6 *m);
void b0_play_boss_music_track_12(M6 *m);
void b0_play_footstep_sfx_e6_if_moving(M6 *m);
void b0_play_hit_sfx_06_or_08_by_zp87(M6 *m);
void b0_play_music_track(M6 *m);
void b0_play_music_track_and_restore_slot_x(M6 *m);
void b0_play_music_track_and_select_bank2(M6 *m);
void b0_play_sfx_1c_and_queue_1e(M6 *m);
void b0_play_sfx_57_slot12(M6 *m);
void b0_play_sfx_5b_and_04(M6 *m);
void b0_play_sfx_9b_and_despawn_entity(M6 *m);
void b0_play_sfx_ch3_preserve_x(M6 *m);
void b0_play_sfx_dc_if_boss_aligned_x(M6 *m);
void b0_player_airborne_noop_rts(M6 *m);
void b0_prep_stage4_shot_speed_f0(M6 *m);
void b0_prepare_stage4_spread_shot_spawn(M6 *m);
void b0_process_entity_movement(M6 *m);
void b0_process_entity_state_and_handle_death(M6 *m);
void b0_queue_boss_hit_sfx_51_and_53(M6 *m);
void b0_queue_dual_channel_sfx(M6 *m);
void b0_queue_dual_sfx_56(M6 *m);
void b0_queue_dual_sfx_a1(M6 *m);
void b0_queue_sfx_49(M6 *m);
void b0_randomize_flash_palette_color(M6 *m);
void b0_read_controllers(M6 *m);
void b0_reflect_dir_and_continue_c4cf(M6 *m);
void b0_reflect_entity_move_dir_on_wall(M6 *m);
void b0_release_or_fire_stage4_tethered_pod(M6 *m);
void b0_reset_anim_script_if_539_positive(M6 *m);
void b0_reset_entity_frame_and_run_9e0b(M6 *m);
void b0_reset_entity_script_if_548_zero(M6 *m);
void b0_reset_players_links_and_anim(M6 *m);
void b0_reset_spawner_counter_4df(M6 *m);
void b0_reset_stage1_ship_entity_timer_and_state(M6 *m);
void b0_reset_stage6_hazard_state_and_hp_08(M6 *m);
void b0_resolve_entity_attack_hit_and_score(M6 *m);
void b0_restore_cur_slot_x_return_ff(M6 *m);
void b0_rotate_entity_attack_flag_and_increment_timer(M6 *m);
void b0_rotate_entity_z_threshold_bits(M6 *m);
void b0_rotate_game_timer_and_call_subroutine(M6 *m);
void b0_rts_enemy_death_done(M6 *m);
void b0_scan_entity_flags(M6 *m);
void b0_scan_entity_flags_and_set_x_threshold_result(M6 *m);
void b0_scan_nearby_enemy_for_player_grapple(M6 *m);
void b0_scan_weapon_hit_starting_slot_1(M6 *m);
void b0_select_boss_anim_script_39(M6 *m);
void b0_select_boss_frame_from_subarea_ea(M6 *m);
void b0_select_enemy_target_player_and_chase(M6 *m);
void b0_select_grapple_action_18_or_16(M6 *m);
void b0_select_grapple_knee_or_throw_action(M6 *m);
void b0_select_player_action_sprite_frame(M6 *m);
void b0_select_player_boss_hurt_anim_speed(M6 *m);
void b0_select_player_boss_hurt_blink_frame(M6 *m);
void b0_select_player_jump_or_crouch_frame(M6 *m);
void b0_select_player_pickup_or_melee_attack(M6 *m);
void b0_select_player_type50_or_ground_attack(M6 *m);
void b0_select_player_type57_grapple_or_knee(M6 *m);
void b0_select_player_walk_cycle_frame(M6 *m);
void b0_select_player_walk_frame_from_x(M6 *m);
void b0_select_player_walk_or_idle_sprite_eec3(M6 *m);
void b0_select_player_weapon_or_melee_frame(M6 *m);
void b0_set_anim_dir_from_ent_x_bit7(M6 *m);
void b0_set_boss_active_flag_c7_and_sfx_cf(M6 *m);
void b0_set_boss_cooldown_5a2_60(M6 *m);
void b0_set_boss_frame_and_push_if_timer_lt_f0(M6 *m);
void b0_set_boss_jump_frame_52_and_check_z(M6 *m);
void b0_set_boss_lunge_anim_script_03(M6 *m);
void b0_set_boss_palette_shift_from_timer(M6 *m);
void b0_set_ent_x_from_camera_plus_a(M6 *m);
void b0_set_ent_z_from_slot_y_plus_a(M6 *m);
void b0_set_entity_facing_dir_and_call_handler(M6 *m);
void b0_set_entity_frame_9f_plus_carry(M6 *m);
void b0_set_entity_hit_connected_bit7(M6 *m);
void b0_set_entity_left_hit_flag_and_call_handler(M6 *m);
void b0_set_entity_move_dir_speed_vel_y(M6 *m);
void b0_set_entity_speed_and_call_handler(M6 *m);
void b0_set_entity_speed_and_clear_action(M6 *m);
void b0_set_entity_speed_to_max(M6 *m);
void b0_set_entity_sprite_frame(M6 *m);
void b0_set_entity_state_and_facing(M6 *m);
void b0_set_entity_state_and_toggle_level_load_step(M6 *m);
void b0_set_entity_state_facing_f0(M6 *m);
void b0_set_entity_vel_y_or_speed_from_attack_id(M6 *m);
void b0_set_entity_y_velocity_if_no_input(M6 *m);
void b0_set_hazard_flag_40_and_prep_hit(M6 *m);
void b0_set_mine_burst_start_angle_20(M6 *m);
void b0_set_player_knockback_dir_and_state_18(M6 *m);
void b0_set_stage2_ship_offset_mode_02(M6 *m);
void b0_set_stage4_space_entity_speed_and_call_handler(M6 *m);
void b0_set_stage_clear_flag_da_1(M6 *m);
void b0_shake_and_elevate_carried_target_z(M6 *m);
void b0_shake_boss_x_and_clear_height_df33(M6 *m);
void b0_shake_entity_x_by_1_on_game_timer(M6 *m);
void b0_shake_entity_x_by_y_every_4_frames(M6 *m);
void b0_shake_entity_x_stage4(M6 *m);
void b0_sign_of_a_to_plus_or_minus_1(M6 *m);
void b0_spawn_4way_mine_shrapnel_and_despawn(M6 *m);
void b0_spawn_bouncing_debris_type2d(M6 *m);
void b0_spawn_explosion_and_kill_entity(M6 *m);
void b0_spawn_falling_bomb_type21(M6 *m);
void b0_spawn_stage3_falling_rock_f719(M6 *m);
void b0_spawn_stage4_homing_or_spread_shot(M6 *m);
void b0_spawn_stage4_missile_burst_entity(M6 *m);
void b0_spawn_stage4_space_laser_or_spark(M6 *m);
void b0_spawn_type50_entities_on_timer(M6 *m);
void b0_stage4_burst_noop_rts(M6 *m);
void b0_stage4_projectile_noop_rts(M6 *m);
void b0_stage_clear_flag_noop_rts(M6 *m);
void b0_start_dark_queen_teleport_charge(M6 *m);
void b0_start_player_grapple_knee_hit(M6 *m);
void b0_start_player_grapple_move(M6 *m);
void b0_start_player_grapple_type0f_enemy(M6 *m);
void b0_start_player_grapple_type1d_enemy(M6 *m);
void b0_start_player_grapple_type57_enemy(M6 *m);
void b0_start_player_pickup_or_throw_anim(M6 *m);
void b0_start_player_random_combo_hit(M6 *m);
void b0_start_player_throw_e8_anim(M6 *m);
void b0_steer_stage4_tethered_pod_by_joy(M6 *m);
void b0_step_bg_palette_fade_timer_b0(M6 *m);
void b0_step_boss_charge_speed_f0_and_sfx_e8(M6 *m);
void b0_step_entity_anim_script(M6 *m);
void b0_stir_random_seed(M6 *m);
void b0_store_clamped_stage4_boss_x(M6 *m);
void b0_store_counter_4df_and_flip_flags(M6 *m);
void b0_store_ent_3e0_and_get_grapple_target(M6 *m);
void b0_store_mine_palette_flash_flags(M6 *m);
void b0_sub_2_from_tethered_pod_y(M6 *m);
void b0_sub_8071(M6 *m);
void b0_sub_836b(M6 *m);
void b0_sub_8378(M6 *m);
void b0_sub_84c0(M6 *m);
void b0_sub_8624(M6 *m);
void b0_sub_8688(M6 *m);
void b0_sub_89ad(M6 *m);
void b0_sub_8a22(M6 *m);
void b0_sub_8aac(M6 *m);
void b0_sub_8b5f(M6 *m);
void b0_sub_8bb0(M6 *m);
void b0_sub_8cf6(M6 *m);
void b0_sub_8e1b(M6 *m);
void b0_sub_8e1f(M6 *m);
void b0_sub_8e26(M6 *m);
void b0_sub_8ea3(M6 *m);
void b0_sub_8f68(M6 *m);
void b0_sub_8f6a(M6 *m);
void b0_sub_9157(M6 *m);
void b0_sub_9160(M6 *m);
void b0_sub_91a9(M6 *m);
void b0_sub_91c8(M6 *m);
void b0_sub_9280(M6 *m);
void b0_sub_92d3(M6 *m);
void b0_sub_937e(M6 *m);
void b0_sub_9389(M6 *m);
void b0_sub_938a(M6 *m);
void b0_sub_944d(M6 *m);
void b0_sub_945f(M6 *m);
void b0_sub_9468(M6 *m);
void b0_sub_9470(M6 *m);
void b0_sub_9718(M6 *m);
void b0_sub_9726(M6 *m);
void b0_sub_97a3(M6 *m);
void b0_sub_9c3c(M6 *m);
void b0_sub_9c89(M6 *m);
void b0_sub_9d6a(M6 *m);
void b0_sub_9de4(M6 *m);
void b0_sub_9e0b(M6 *m);
void b0_sub_9e52(M6 *m);
void b0_sub_9e76(M6 *m);
void b0_sub_9ef1(M6 *m);
void b0_sub_9f6a(M6 *m);
void b0_sub_9fa5(M6 *m);
void b0_sub_a04b(M6 *m);
void b0_sub_a1ad(M6 *m);
void b0_sub_a3bf(M6 *m);
void b0_sub_a3e8(M6 *m);
void b0_sub_a410(M6 *m);
void b0_sub_a423(M6 *m);
void b0_sub_a42f(M6 *m);
void b0_sub_a473(M6 *m);
void b0_sub_a483(M6 *m);
void b0_sub_a492(M6 *m);
void b0_sub_a4e2(M6 *m);
void b0_sub_a4eb(M6 *m);
void b0_sub_a5b0(M6 *m);
void b0_sub_a702(M6 *m);
void b0_sub_a7d9(M6 *m);
void b0_sub_a8a0(M6 *m);
void b0_sub_aa0e(M6 *m);
void b0_sub_ad7c(M6 *m);
void b0_sub_ad90(M6 *m);
void b0_sub_ae24(M6 *m);
void b0_sub_b009(M6 *m);
void b0_sub_b00c(M6 *m);
void b0_sub_b080(M6 *m);
void b0_sub_b166(M6 *m);
void b0_sub_b1a1(M6 *m);
void b0_sub_b1b4(M6 *m);
void b0_sub_b1f9(M6 *m);
void b0_sub_b23f(M6 *m);
void b0_sub_b272(M6 *m);
void b0_sub_b28c(M6 *m);
void b0_sub_b305(M6 *m);
void b0_sub_b332(M6 *m);
void b0_sub_b335(M6 *m);
void b0_sub_b375(M6 *m);
void b0_sub_b465(M6 *m);
void b0_sub_b483(M6 *m);
void b0_sub_b495(M6 *m);
void b0_sub_b49f(M6 *m);
void b0_sub_b4d2(M6 *m);
void b0_sub_b554(M6 *m);
void b0_sub_b7b9(M6 *m);
void b0_sub_b962(M6 *m);
void b0_sub_b9ce(M6 *m);
void b0_sub_b9d1(M6 *m);
void b0_sub_ba50(M6 *m);
void b0_sub_ba70(M6 *m);
void b0_sub_ba9c(M6 *m);
void b0_sub_baf5(M6 *m);
void b0_sub_bb29(M6 *m);
void b0_sub_bbe9(M6 *m);
void b0_sub_bbed(M6 *m);
void b0_sub_bc14(M6 *m);
void b0_sub_bc19(M6 *m);
void b0_sub_bda0(M6 *m);
void b0_sub_bf3b(M6 *m);
void b0_sub_bf41(M6 *m);
void b0_sub_bfbf(M6 *m);
void b0_sub_bfc6(M6 *m);
void b0_sub_bfc8(M6 *m);
void b0_sub_c078(M6 *m);
void b0_sub_c0cd(M6 *m);
void b0_sub_c0fd(M6 *m);
void b0_sub_c106(M6 *m);
void b0_sub_c329(M6 *m);
void b0_sub_c35c(M6 *m);
void b0_sub_c35f(M6 *m);
void b0_sub_c3d4(M6 *m);
void b0_sub_c40a(M6 *m);
void b0_sub_c426(M6 *m);
void b0_sub_c429(M6 *m);
void b0_sub_c435(M6 *m);
void b0_sub_c464(M6 *m);
void b0_sub_c479(M6 *m);
void b0_sub_c4c7(M6 *m);
void b0_sub_c593(M6 *m);
void b0_sub_c646(M6 *m);
void b0_sub_c7e7(M6 *m);
void b0_sub_c7f7(M6 *m);
void b0_sub_c8e6(M6 *m);
void b0_sub_c941(M6 *m);
void b0_sub_caad(M6 *m);
void b0_sub_cba9(M6 *m);
void b0_sub_cbe6(M6 *m);
void b0_sub_cc83(M6 *m);
void b0_sub_cca1(M6 *m);
void b0_sub_ccfc(M6 *m);
void b0_sub_ced1(M6 *m);
void b0_sub_cee9(M6 *m);
void b0_sub_cef0(M6 *m);
void b0_sub_cf5d(M6 *m);
void b0_sub_d19b(M6 *m);
void b0_sub_d1a4(M6 *m);
void b0_sub_d1cd(M6 *m);
void b0_sub_d266(M6 *m);
void b0_sub_d282(M6 *m);
void b0_sub_d376(M6 *m);
void b0_sub_d394(M6 *m);
void b0_sub_d46c(M6 *m);
void b0_sub_d4a0(M6 *m);
void b0_sub_d4a9(M6 *m);
void b0_sub_d55e(M6 *m);
void b0_sub_d6a8(M6 *m);
void b0_sub_d6ab(M6 *m);
void b0_sub_d73d(M6 *m);
void b0_sub_d746(M6 *m);
void b0_sub_d7e4(M6 *m);
void b0_sub_da76(M6 *m);
void b0_sub_dabe(M6 *m);
void b0_sub_daf6(M6 *m);
void b0_sub_db09(M6 *m);
void b0_sub_db49(M6 *m);
void b0_sub_dc11(M6 *m);
void b0_sub_dc66(M6 *m);
void b0_sub_dc6e(M6 *m);
void b0_sub_dc7a(M6 *m);
void b0_sub_dc81(M6 *m);
void b0_sub_dfcf(M6 *m);
void b0_sub_e07f(M6 *m);
void b0_sub_e082(M6 *m);
void b0_sub_e092(M6 *m);
void b0_sub_e10d(M6 *m);
void b0_sub_e148(M6 *m);
void b0_sub_e17f(M6 *m);
void b0_sub_e1ef(M6 *m);
void b0_sub_e239(M6 *m);
void b0_sub_e30e(M6 *m);
void b0_sub_e373(M6 *m);
void b0_sub_e375(M6 *m);
void b0_sub_e4c5(M6 *m);
void b0_sub_e4dd(M6 *m);
void b0_sub_e536(M6 *m);
void b0_sub_e569(M6 *m);
void b0_sub_e62e(M6 *m);
void b0_sub_e722(M6 *m);
void b0_sub_e724(M6 *m);
void b0_sub_e7e1(M6 *m);
void b0_sub_e82b(M6 *m);
void b0_sub_e867(M6 *m);
void b0_sub_e877(M6 *m);
void b0_sub_e91f(M6 *m);
void b0_sub_e97b(M6 *m);
void b0_sub_ea26(M6 *m);
void b0_sub_ea2c(M6 *m);
void b0_sub_eb44(M6 *m);
void b0_sub_eb53(M6 *m);
void b0_sub_ec3d(M6 *m);
void b0_sub_ec40(M6 *m);
void b0_sub_ec51(M6 *m);
void b0_sub_ecb4(M6 *m);
void b0_sub_ecb6(M6 *m);
void b0_sub_ecc2(M6 *m);
void b0_sub_ecc5(M6 *m);
void b0_sub_ecd3(M6 *m);
void b0_sub_ed19(M6 *m);
void b0_sub_ed3e(M6 *m);
void b0_sub_ed40(M6 *m);
void b0_sub_ee2d(M6 *m);
void b0_sub_ee43(M6 *m);
void b0_sub_eec3(M6 *m);
void b0_sub_ef4a(M6 *m);
void b0_sub_ef72(M6 *m);
void b0_sub_ef7d(M6 *m);
void b0_sub_ef87(M6 *m);
void b0_sub_efa7(M6 *m);
void b0_sub_efad(M6 *m);
void b0_sub_efd2(M6 *m);
void b0_sub_f07d(M6 *m);
void b0_sub_f0da(M6 *m);
void b0_sub_f0e7(M6 *m);
void b0_sub_f0f7(M6 *m);
void b0_sub_f1d8(M6 *m);
void b0_sub_f314(M6 *m);
void b0_sub_f3dd(M6 *m);
void b0_sub_f4a3(M6 *m);
void b0_sub_f4ad(M6 *m);
void b0_sub_f4c0(M6 *m);
void b0_sub_f580(M6 *m);
void b0_sub_f593(M6 *m);
void b0_sub_f5ce(M6 *m);
void b0_sub_f6b9(M6 *m);
void b0_sub_f6ef(M6 *m);
void b0_sub_fa57(M6 *m);
void b0_sub_fac4(M6 *m);
void b0_sub_fac7(M6 *m);
void b0_sub_faec(M6 *m);
void b0_sub_fd1e(M6 *m);
void b0_sub_fd44(M6 *m);
void b0_sub_fd6c(M6 *m);
void b0_sub_fd85(M6 *m);
void b0_sub_fd9c(M6 *m);
void b0_sub_fda3(M6 *m);
void b0_sub_fdb8(M6 *m);
void b0_sub_fdc3(M6 *m);
void b0_sub_fdd1(M6 *m);
void b0_sub_feda(M6 *m);
void b0_sub_ff63(M6 *m);
void b0_sub_ff6e(M6 *m);
void b0_sub_ff84(M6 *m);
void b0_sub_ffcb(M6 *m);
void b0_sub_ffeb(M6 *m);
void b0_swap_camera_x_and_y(M6 *m);
void b0_swap_entity_fields_between_players(M6 *m);
void b0_sync_attached_boss_part_with_parent(M6 *m);
void b0_sync_entity_5a2_with_target_climb_flag(M6 *m);
void b0_tick_dark_queen_reappear_timer_50c(M6 *m);
void b0_tick_stage4_mine_countdown_timer(M6 *m);
void b0_toggle_entity_move_dir_and_set_flags(M6 *m);
void b0_toggle_hazard_flag_and_set_frame_39(M6 *m);
void b0_trigger_boss_lunge_after_charge_50(M6 *m);
void b0_unknown_bc19(M6 *m);
void b0_unknown_f580(M6 *m);
void b0_update_1up_or_bonus_pickup_float_e639(M6 *m);
void b0_update_abobo_or_big_blag_boss_ai(M6 *m);
void b0_update_all_entities(M6 *m);
void b0_update_arena_boss_walk_and_script(M6 *m);
void b0_update_attack_id_and_timer_bits(M6 *m);
void b0_update_beatemup_enemy_ai(M6 *m);
void b0_update_big_blag_boss_entry_and_ai_f204(M6 *m);
void b0_update_boss_arena_lock_and_hp_phase(M6 *m);
void b0_update_boss_dash_and_transition_anim(M6 *m);
void b0_update_boss_explosion_overlay_fa03(M6 *m);
void b0_update_boss_low_hp_enrage_state(M6 *m);
void b0_update_bouncing_hazard_vel_and_hit(M6 *m);
void b0_update_camera_scroll_and_check_flag(M6 *m);
void b0_update_dark_queen_fireball_eb56(M6 *m);
void b0_update_dark_queen_main_ai_ea2c(M6 *m);
void b0_update_dark_queen_teleport_and_reappear(M6 *m);
void b0_update_dark_queen_whirlwind_attack(M6 *m);
void b0_update_dark_queen_z_and_gravity(M6 *m);
void b0_update_enemy_ai_approach_or_attack(M6 *m);
void b0_update_enemy_death_or_stun_timer(M6 *m);
void b0_update_enemy_knockback_frame(M6 *m);
void b0_update_ent_z_threshold(M6 *m);
void b0_update_entity_facing_direction(M6 *m);
void b0_update_entity_facing_from_move_dir(M6 *m);
void b0_update_entity_gravity_and_z(M6 *m);
void b0_update_entity_hp_and_call_handler(M6 *m);
void b0_update_entity_hp_and_call_handlers(M6 *m);
void b0_update_entity_move_dir_and_call_facing(M6 *m);
void b0_update_entity_move_dir_and_flags_from_joystick(M6 *m);
void b0_update_entity_move_dir_and_increment_direction(M6 *m);
void b0_update_entity_move_dir_and_speed(M6 *m);
void b0_update_entity_move_dir_and_state_from_facing(M6 *m);
void b0_update_entity_move_dir_from_state_and_joystick(M6 *m);
void b0_update_entity_position_and_decrement_timers(M6 *m);
void b0_update_entity_speed(M6 *m);
void b0_update_entity_speed_and_call_hit_death(M6 *m);
void b0_update_entity_speed_and_decrement_cooldown(M6 *m);
void b0_update_entity_speed_and_flags(M6 *m);
void b0_update_entity_speed_and_move_dir(M6 *m);
void b0_update_entity_speed_from_x_diff_and_level_load(M6 *m);
void b0_update_entity_state_575_and_call_handler(M6 *m);
void b0_update_entity_state_and_movement(M6 *m);
void b0_update_entity_state_and_z_from_hit_response(M6 *m);
void b0_update_entity_status_and_decrement_speed(M6 *m);
void b0_update_entity_vel_y_from_joystick_and_y_diff(M6 *m);
void b0_update_entity_x_and_call_handlers(M6 *m);
void b0_update_entity_x_and_call_scan_flags(M6 *m);
void b0_update_entity_x_diff_and_set_dir(M6 *m);
void b0_update_entity_xy_and_call_handler(M6 *m);
void b0_update_entity_y_velocity_and_field(M6 *m);
void b0_update_entity_z_and_call_attack_handler(M6 *m);
void b0_update_entity_z_and_decrement_state(M6 *m);
void b0_update_entity_z_and_decrement_state_timer(M6 *m);
void b0_update_entity_z_and_flags_from_action(M6 *m);
void b0_update_entity_z_threshold(M6 *m);
void b0_update_exploding_mine_frame_5c(M6 *m);
void b0_update_falling_hazard_and_anim_30(M6 *m);
void b0_update_hanging_hazard_timer_and_frame(M6 *m);
void b0_update_homing_hazard_or_spark_c3a1(M6 *m);
void b0_update_player_1_input_timer(M6 *m);
void b0_update_player_accel_decel_and_turn(M6 *m);
void b0_update_player_action_and_platform_router(M6 *m);
void b0_update_player_airborne_and_landing(M6 *m);
void b0_update_player_airborne_physics_and_fall(M6 *m);
void b0_update_player_boss_platform_hurt_state(M6 *m);
void b0_update_player_entity_main(M6 *m);
void b0_update_player_ground_combat_dispatch(M6 *m);
void b0_update_player_hurt_or_knockback(M6 *m);
void b0_update_player_movement_and_jump(M6 *m);
void b0_update_player_riding_platform_or_vehicle(M6 *m);
void b0_update_player_z_and_stage_router(M6 *m);
void b0_update_robo_manus_boss_ai_e23c(M6 *m);
void b0_update_roper_or_shadow_boss_ai_d97e(M6 *m);
void b0_update_scroll_gate_and_entity_collision(M6 *m);
void b0_update_shadow_boss_or_rat_ship_ai_f838(M6 *m);
void b0_update_ship_entity_state_and_input(M6 *m);
void b0_update_stage1_boss_fade_and_script_f561(M6 *m);
void b0_update_stage1_ship_entity_flags_and_handlers(M6 *m);
void b0_update_stage1_ship_entity_position_and_collision(M6 *m);
void b0_update_stage1_ship_entity_state(M6 *m);
void b0_update_stage1_ship_entity_state_and_flags(M6 *m);
void b0_update_stage1_ship_entity_timer_and_flags(M6 *m);
void b0_update_stage1_ship_entity_z_and_flags(M6 *m);
void b0_update_stage1_ship_entity_z_and_vel_y(M6 *m);
void b0_update_stage2_and_stage6_boss_ai_fb13(M6 *m);
void b0_update_stage2_or_stage5_boss_ai_e37b(M6 *m);
void b0_update_stage2_or_stage5_moving_platform(M6 *m);
void b0_update_stage2_ship_camera_and_attack_offset(M6 *m);
void b0_update_stage2_ship_entity_logic(M6 *m);
void b0_update_stage2_ship_entity_offsets(M6 *m);
void b0_update_stage2_ship_entity_state_and_call_handler(M6 *m);
void b0_update_stage2_ship_entity_state_and_flags(M6 *m);
void b0_update_stage2_ship_entity_timer_and_state(M6 *m);
void b0_update_stage2_ship_entity_z_and_timer(M6 *m);
void b0_update_stage2_timer_and_x_frac(M6 *m);
void b0_update_stage3_barrier_hazard_f7aa(M6 *m);
void b0_update_stage3_hoverbike_enemy_ai(M6 *m);
void b0_update_stage3_mine_or_spark_dfdf(M6 *m);
void b0_update_stage3_or_stage4_projectile(M6 *m);
void b0_update_stage3_shaft_boss_and_hazard_flags(M6 *m);
void b0_update_stage3_shaft_camera_check(M6 *m);
void b0_update_stage3_shaft_entity_direction_and_state(M6 *m);
void b0_update_stage3_shaft_entity_flag_and_call_handler(M6 *m);
void b0_update_stage3_shaft_entity_move_dir_and_state(M6 *m);
void b0_update_stage3_shaft_entity_speed_and_state(M6 *m);
void b0_update_stage3_shaft_entity_state(M6 *m);
void b0_update_stage3_shaft_entity_state_and_flags(M6 *m);
void b0_update_stage3_shaft_entity_state_and_timer(M6 *m);
void b0_update_stage3_shaft_entity_state_and_z(M6 *m);
void b0_update_stage3_shaft_entity_timer_and_state(M6 *m);
void b0_update_stage3_shaft_entity_x_and_flags(M6 *m);
void b0_update_stage3_shaft_entity_y_velocity_and_speed(M6 *m);
void b0_update_stage3_shaft_entity_z_and_move_dir(M6 *m);
void b0_update_stage3_shaft_entity_z_and_speed(M6 *m);
void b0_update_stage3_shaft_entity_z_x_diff_and_move_dir(M6 *m);
void b0_update_stage3_shaft_z_threshold(M6 *m);
void b0_update_stage3_tunnel_or_palette_flash(M6 *m);
void b0_update_stage4_asteroid_or_drone_ai(M6 *m);
void b0_update_stage4_boss_attack_pattern(M6 *m);
void b0_update_stage4_boss_core_attack_ai(M6 *m);
void b0_update_stage4_boss_pod_and_laser_ai(M6 *m);
void b0_update_stage4_boss_random_strafe(M6 *m);
void b0_update_stage4_boss_y_and_hp_phase(M6 *m);
void b0_update_stage4_entity_position_from_table(M6 *m);
void b0_update_stage4_or_stage5_boss_ai(M6 *m);
void b0_update_stage4_space_enemy_and_laser_hit(M6 *m);
void b0_update_stage4_space_entity_collision_buffer(M6 *m);
void b0_update_stage4_space_entity_flag_and_call_handler(M6 *m);
void b0_update_stage4_space_entity_flag_from_table(M6 *m);
void b0_update_stage4_space_entity_hit_response(M6 *m);
void b0_update_stage4_space_entity_hp_and_call_handlers(M6 *m);
void b0_update_stage4_space_entity_hp_and_position(M6 *m);
void b0_update_stage4_space_entity_movement_and_state(M6 *m);
void b0_update_stage4_space_entity_state_and_flags(M6 *m);
void b0_update_stage4_space_entity_state_and_scroll_gate(M6 *m);
void b0_update_stage4_space_entity_z_and_call_handler(M6 *m);
void b0_update_stage4_space_player_ship(M6 *m);
void b0_update_stage4_spinner_frame_and_dir(M6 *m);
void b0_update_stage5_boss_phase_and_timer_fa6d(M6 *m);
void b0_update_stage5_boss_projectile_ai_f950(M6 *m);
void b0_update_stage5_entity_attack_id_and_state(M6 *m);
void b0_update_stage5_entity_behavior(M6 *m);
void b0_update_stage5_entity_facing_dir_and_x(M6 *m);
void b0_update_stage5_entity_speed_and_flags(M6 *m);
void b0_update_stage5_entity_speed_and_z(M6 *m);
void b0_update_stage5_entity_state_and_flags(M6 *m);
void b0_update_stage5_laser_beam_hazard_eb85(M6 *m);
void b0_update_stage5_or_stage6_boss_ai_de3d(M6 *m);
void b0_update_stage5_turret_or_hazard_f0ff(M6 *m);
void b0_update_stage6_entity_state_and_call_handlers(M6 *m);
void b0_update_stage6_red_hall_entity_state_and_flags(M6 *m);
void b0_update_stage6_red_hall_entity_y_and_timer(M6 *m);
void b0_update_stage6_walker_or_boss_ai_f32d(M6 *m);
void b0_update_stage7_boss_dive_and_laser(M6 *m);
void b0_update_stage7_entity_movement_and_call_handler(M6 *m);
void b0_update_stage7_entity_timer(M6 *m);
void b0_update_stage7_entity_x_alignment_and_flag(M6 *m);
void b0_update_stage_door_or_warp_trigger_ent(M6 *m);
void b0_update_stage_warp_or_door_entity_cad4(M6 *m);
void b0_update_walker_air_velocity_f48c(M6 *m);
void b0_update_walker_or_abobo_charge_f3e3(M6 *m);
void b0_wait_and_set_ppuscroll_822b(M6 *m);
void b0_wait_sprite0_and_set_split_scroll(M6 *m);
void b0_write_ppumask_and_tick_sound(M6 *m);

void b0_e_8d08(M6 *m);
void b0_loc_8ce4(M6 *m);
void b0_loc_a5a5(M6 *m);
void b0_loc_b171(M6 *m);
void b0_loc_b20a(M6 *m);
void b0_sub_8c35(M6 *m);
void b0_sub_8c38(M6 *m);
void b0_sub_8ce1(M6 *m);
void b0_sub_92de(M6 *m);
void b0_sub_9c4d(M6 *m);
void b0_sub_ba43(M6 *m);

void b0_code_8cee(M6 *m) { b0_check_defender_frame_27_for_hit(m); }
void b0_code_8f68(M6 *m) { b0_sub_8f68(m); }
void b0_code_9e5c(M6 *m) { b0_spawn_stage4_missile_burst_entity(m); }
void b0_code_a029(M6 *m) { b0_init_stage4_projectile_type24(m); }
void b0_code_a2dc(M6 *m) { m6_call(m, 0xA2DCu); }
void b0_code_a3c9(M6 *m) { b0_loc_a3c9(m); }
void b0_code_adad(M6 *m) { b0_select_player_boss_hurt_anim_speed(m); }
void b0_code_b1da(M6 *m) { b0_apply_grapple_damage_and_pick_anim(m); }
void b0_code_b335(M6 *m) { b0_sub_b335(m); }
void b0_code_b372(M6 *m) { b0_loc_b372(m); }
void b0_code_b48b(M6 *m) { b0_start_player_grapple_knee_hit(m); }
void b0_code_ba82(M6 *m) { b0_attach_hazard_to_target_entity(m); }
void b0_code_c318(M6 *m) { b0_apply_hazard_hit_damage_20(m); }
void b0_code_c382(M6 *m) { b0_loc_c382(m); }
void b0_code_c408(M6 *m) { b0_loc_c408(m); }
void b0_code_c426(M6 *m) { b0_sub_c426(m); }
void b0_code_c45f(M6 *m) { b0_store_mine_palette_flash_flags(m); }
void b0_code_c4b3(M6 *m) { b0_check_stage4_entity_in_bounds_or_despawn(m); }
void b0_code_c82f(M6 *m) { b0_loc_c82f(m); }
void b0_code_caad(M6 *m) { b0_sub_caad(m); }
void b0_code_cc80(M6 *m) { b0_loc_cc80(m); }
void b0_code_da74(M6 *m) { b0_loc_da74(m); }
void b0_code_da85(M6 *m) { b0_update_stage7_boss_dive_and_laser(m); }
void b0_code_dad6(M6 *m) { b0_pick_random_boss_special_attack_4c_3a(m); }
void b0_code_db43(M6 *m) { b0_store_counter_4df_and_flip_flags(m); }
void b0_code_dc6c(M6 *m) { m6_call(m, 0xDC6Cu); }
void b0_code_e105(M6 *m) { b0_check_hazard_slot_matches_593(m); }
void b0_code_e15c(M6 *m) { b0_loc_e15c(m); }
void b0_code_e7d6(M6 *m) { b0_reset_stage6_hazard_state_and_hp_08(m); }
void b0_code_e82b(M6 *m) { b0_sub_e82b(m); }
void b0_code_e90d(M6 *m) { b0_start_dark_queen_teleport_charge(m); }
void b0_code_e929(M6 *m) { b0_update_dark_queen_whirlwind_attack(m); }
void b0_code_f078(M6 *m) { m6_call(m, 0xF078u); }
void b0_code_f312(M6 *m) { m6_call(m, 0xF312u); }
void b0_code_f3cb(M6 *m) { b0_loc_f3cb(m); }
void b0_code_f3e0(M6 *m) { b0_jump_walker_attack_step_f43b(m); }
void b0_code_f5cb(M6 *m) { b0_loc_f5cb(m); }
void b0_e_8109(M6 *m) { m6_call(m, 0x8109u); }
void b0_e_820b(M6 *m) { m6_call(m, 0x820Bu); }
void b0_e_837a(M6 *m) { m6_call(m, 0x837Au); }
void b0_e_8384(M6 *m) { m6_call(m, 0x8384u); }
void b0_e_84b5(M6 *m) { m6_call(m, 0x84B5u); }
void b0_e_84b7(M6 *m) { m6_call(m, 0x84B7u); }
void b0_e_84b9(M6 *m) { m6_call(m, 0x84B9u); }
void b0_e_8793(M6 *m) { m6_call(m, 0x8793u); }
void b0_e_8a2e(M6 *m) { m6_call(m, 0x8A2Eu); }
void b0_e_8b63(M6 *m) { m6_call(m, 0x8B63u); }
void b0_e_8d3e(M6 *m) { m6_call(m, 0x8D3Eu); }
void b0_e_8f0a(M6 *m) { m6_call(m, 0x8F0Au); }
void b0_e_8f0d(M6 *m) { m6_call(m, 0x8F0Du); }
void b0_e_8f17(M6 *m) { m6_call(m, 0x8F17u); }
void b0_e_8f67(M6 *m) { (void)m; }
void b0_e_91b7(M6 *m) { m6_call(m, 0x91B7u); }
void b0_e_91ca(M6 *m) { m6_call(m, 0x91CAu); }
void b0_e_9277(M6 *m) { m6_call(m, 0x9277u); }
void b0_e_9457(M6 *m) { m6_call(m, 0x9457u); }
void b0_e_9461(M6 *m) { m6_call(m, 0x9461u); }
void b0_e_946a(M6 *m) { m6_call(m, 0x946Au); }
void b0_e_9472(M6 *m) { m6_call(m, 0x9472u); }
void b0_e_9476(M6 *m) { m6_call(m, 0x9476u); }
void b0_e_947a(M6 *m) { m6_call(m, 0x947Au); }
void b0_e_94a3(M6 *m) { m6_call(m, 0x94A3u); }
void b0_e_9c4e(M6 *m) { m6_call(m, 0x9C4Eu); }
void b0_e_9c51(M6 *m) { m6_call(m, 0x9C51u); }
void b0_e_9c53(M6 *m) { m6_call(m, 0x9C53u); }
void b0_e_9c5b(M6 *m) { m6_call(m, 0x9C5Bu); }
void b0_e_9c68(M6 *m) { m6_call(m, 0x9C68u); }
void b0_e_9c6a(M6 *m) { m6_call(m, 0x9C6Au); }
void b0_e_9cb9(M6 *m) { m6_call(m, 0x9CB9u); }
void b0_e_9cbc(M6 *m) { m6_call(m, 0x9CBCu); }
void b0_e_9d1a(M6 *m) { m6_call(m, 0x9D1Au); }
void b0_e_9d2c(M6 *m) { m6_call(m, 0x9D2Cu); }
void b0_e_9d54(M6 *m) { m6_call(m, 0x9D54u); }
void b0_e_9d5e(M6 *m) { m6_call(m, 0x9D5Eu); }
void b0_e_9d79(M6 *m) { m6_call(m, 0x9D79u); }
void b0_e_9e54(M6 *m) { m6_call(m, 0x9E54u); }
void b0_e_9fdb(M6 *m) { m6_call(m, 0x9FDBu); }
void b0_e_a128(M6 *m) { m6_call(m, 0xA128u); }
void b0_e_a2fb(M6 *m) { m6_call(m, 0xA2FBu); }
void b0_e_a307(M6 *m) { m6_call(m, 0xA307u); }
void b0_e_a32d(M6 *m) { m6_call(m, 0xA32Du); }
void b0_e_a345(M6 *m) { m6_call(m, 0xA345u); }
void b0_e_a35e(M6 *m) { m6_call(m, 0xA35Eu); }
void b0_e_a3f1(M6 *m) { m6_call(m, 0xA3F1u); }
void b0_e_a406(M6 *m) { m6_call(m, 0xA406u); }
void b0_e_a431(M6 *m) { m6_call(m, 0xA431u); }
void b0_e_a43a(M6 *m) { m6_call(m, 0xA43Au); }
void b0_e_a4e0(M6 *m) { m6_call(m, 0xA4E0u); }
void b0_e_a4ed(M6 *m) { m6_call(m, 0xA4EDu); }
void b0_e_a4f3(M6 *m) { m6_call(m, 0xA4F3u); }
void b0_e_a739(M6 *m) { m6_call(m, 0xA739u); }
void b0_e_a7bc(M6 *m) { m6_call(m, 0xA7BCu); }
void b0_e_abfa(M6 *m) { m6_call(m, 0xABFAu); }
void b0_e_ae3a(M6 *m) { m6_call(m, 0xAE3Au); }
void b0_e_b083(M6 *m) { m6_call(m, 0xB083u); }
void b0_e_b08d(M6 *m) { m6_call(m, 0xB08Du); }
void b0_e_b090(M6 *m) { m6_call(m, 0xB090u); }
void b0_e_b16c(M6 *m) { m6_call(m, 0xB16Cu); }
void b0_e_b36d(M6 *m) { m6_call(m, 0xB36Du); }
void b0_e_b379(M6 *m) { m6_call(m, 0xB379u); }
void b0_e_b3b2(M6 *m) { m6_call(m, 0xB3B2u); }
void b0_e_b842(M6 *m) { m6_call(m, 0xB842u); }
void b0_e_b968(M6 *m) { m6_call(m, 0xB968u); }
void b0_e_bb37(M6 *m) { m6_call(m, 0xBB37u); }
void b0_e_bb4b(M6 *m) { m6_call(m, 0xBB4Bu); }
void b0_e_bb81(M6 *m) { m6_call(m, 0xBB81u); }
void b0_e_bbfa(M6 *m) { (void)m; }
void b0_e_bbfd(M6 *m) { m6_call(m, 0xBBFDu); }
void b0_e_bc1d(M6 *m) { m6_call(m, 0xBC1Du); }
void b0_e_bc2a(M6 *m) { m6_call(m, 0xBC2Au); }
void b0_e_bea4(M6 *m) { m6_call(m, 0xBEA4u); }
void b0_e_bebe(M6 *m) { m6_call(m, 0xBEBEu); }
void b0_e_bf40(M6 *m) { (void)m; }
void b0_e_bf50(M6 *m) { m6_call(m, 0xBF50u); }
void b0_e_bfb4(M6 *m) { m6_call(m, 0xBFB4u); }
void b0_e_bfc1(M6 *m) { m6_call(m, 0xBFC1u); }
void b0_e_bfdf(M6 *m) { m6_call(m, 0xBFDFu); }
void b0_e_c01d(M6 *m) { m6_call(m, 0xC01Du); }
void b0_e_c0e3(M6 *m) { m6_call(m, 0xC0E3u); }
void b0_e_c100(M6 *m) { m6_call(m, 0xC100u); }
void b0_e_c1bf(M6 *m) { m6_call(m, 0xC1BFu); }
void b0_e_c1c2(M6 *m) { (void)m; }
void b0_e_c2c2(M6 *m) { (void)m; }
void b0_e_c36d(M6 *m) { (void)m; }
void b0_e_c473(M6 *m) { m6_call(m, 0xC473u); }
void b0_e_c47d(M6 *m) { m6_call(m, 0xC47Du); }
void b0_e_c495(M6 *m) { m6_call(m, 0xC495u); }
void b0_e_c4cf(M6 *m) { m6_call(m, 0xC4CFu); }
void b0_e_c4da(M6 *m) { m6_call(m, 0xC4DAu); }
void b0_e_c578(M6 *m) { m6_call(m, 0xC578u); }
void b0_e_c595(M6 *m) { m6_call(m, 0xC595u); }
void b0_e_c642(M6 *m) { m6_call(m, 0xC642u); }
void b0_e_c7b5(M6 *m) { m6_call(m, 0xC7B5u); }
void b0_e_c7f1(M6 *m) { m6_call(m, 0xC7F1u); }
void b0_e_c8de(M6 *m) { m6_call(m, 0xC8DEu); }
void b0_e_c8f2(M6 *m) { m6_call(m, 0xC8F2u); }
void b0_e_c9cf(M6 *m) { m6_call(m, 0xC9CFu); }
void b0_e_c9ea(M6 *m) { m6_call(m, 0xC9EAu); }
void b0_e_cad7(M6 *m) { m6_call(m, 0xCAD7u); }
void b0_e_cbff(M6 *m) { m6_call(m, 0xCBFFu); }
void b0_e_cc01(M6 *m) { m6_call(m, 0xCC01u); }
void b0_e_cc42(M6 *m) { m6_call(m, 0xCC42u); }
void b0_e_cc7b(M6 *m) { m6_call(m, 0xCC7Bu); }
void b0_e_ccce(M6 *m) { m6_call(m, 0xCCCEu); }
void b0_e_cccf(M6 *m) { (void)m; }
void b0_e_cd34(M6 *m) { m6_call(m, 0xCD34u); }
void b0_e_cd7b(M6 *m) { m6_call(m, 0xCD7Bu); }
void b0_e_ced3(M6 *m) { m6_call(m, 0xCED3u); }
void b0_e_cf13(M6 *m) { m6_call(m, 0xCF13u); }
void b0_e_cf2b(M6 *m) { (void)m; }
void b0_e_cf42(M6 *m) { m6_call(m, 0xCF42u); }
void b0_e_cf60(M6 *m) { m6_call(m, 0xCF60u); }
void b0_e_cf68(M6 *m) { m6_call(m, 0xCF68u); }
void b0_e_cf86(M6 *m) { m6_call(m, 0xCF86u); }
void b0_e_cfc7(M6 *m) { m6_call(m, 0xCFC7u); }
void b0_e_d007(M6 *m) { m6_call(m, 0xD007u); }
void b0_e_d016(M6 *m) { (void)m; }
void b0_e_d316(M6 *m) { m6_call(m, 0xD316u); }
void b0_e_d31a(M6 *m) { m6_call(m, 0xD31Au); }
void b0_e_d320(M6 *m) { m6_call(m, 0xD320u); }
void b0_e_d36e(M6 *m) { m6_call(m, 0xD36Eu); }
void b0_e_d555(M6 *m) { m6_call(m, 0xD555u); }
void b0_e_d573(M6 *m) { m6_call(m, 0xD573u); }
void b0_e_d5af(M6 *m) { m6_call(m, 0xD5AFu); }
void b0_e_d5cd(M6 *m) { m6_call(m, 0xD5CDu); }
void b0_e_d5cf(M6 *m) { m6_call(m, 0xD5CFu); }
void b0_e_d649(M6 *m) { m6_call(m, 0xD649u); }
void b0_e_d7e6(M6 *m) { m6_call(m, 0xD7E6u); }
void b0_e_d824(M6 *m) { m6_call(m, 0xD824u); }
void b0_e_d906(M6 *m) { (void)m; }
void b0_e_d90d(M6 *m) { m6_call(m, 0xD90Du); }
void b0_e_d920(M6 *m) { m6_call(m, 0xD920u); }
void b0_e_d9e4(M6 *m) { m6_call(m, 0xD9E4u); }
void b0_e_da7e(M6 *m) { m6_call(m, 0xDA7Eu); }
void b0_e_dace(M6 *m) { (void)m; }
void b0_e_daf8(M6 *m) { m6_call(m, 0xDAF8u); }
void b0_e_db6f(M6 *m) { m6_call(m, 0xDB6Fu); }
void b0_e_df61(M6 *m) { m6_call(m, 0xDF61u); }
void b0_e_e094(M6 *m) { m6_call(m, 0xE094u); }
void b0_e_e0e3(M6 *m) { m6_call(m, 0xE0E3u); }
void b0_e_e189(M6 *m) { m6_call(m, 0xE189u); }
void b0_e_e194(M6 *m) { m6_call(m, 0xE194u); }
void b0_e_e1a2(M6 *m) { m6_call(m, 0xE1A2u); }
void b0_e_e1ac(M6 *m) { m6_call(m, 0xE1ACu); }
void b0_e_e1d9(M6 *m) { m6_call(m, 0xE1D9u); }
void b0_e_e22f(M6 *m) { m6_call(m, 0xE22Fu); }
void b0_e_e26a(M6 *m) { m6_call(m, 0xE26Au); }
void b0_e_e324(M6 *m) { m6_call(m, 0xE324u); }
void b0_e_e4be(M6 *m) { m6_call(m, 0xE4BEu); }
void b0_e_e4c9(M6 *m) { m6_call(m, 0xE4C9u); }
void b0_e_e62a(M6 *m) { m6_call(m, 0xE62Au); }
void b0_e_e783(M6 *m) { m6_call(m, 0xE783u); }
void b0_e_e809(M6 *m) { m6_call(m, 0xE809u); }
void b0_e_e846(M6 *m) { m6_call(m, 0xE846u); }
void b0_e_e987(M6 *m) { m6_call(m, 0xE987u); }
void b0_e_eb47(M6 *m) { m6_call(m, 0xEB47u); }
void b0_e_ec06(M6 *m) { m6_call(m, 0xEC06u); }
void b0_e_ec42(M6 *m) { m6_call(m, 0xEC42u); }
void b0_e_ec6e(M6 *m) { m6_call(m, 0xEC6Eu); }
void b0_e_ec7f(M6 *m) { m6_call(m, 0xEC7Fu); }
void b0_e_ec90(M6 *m) { m6_call(m, 0xEC90u); }
void b0_e_ecc7(M6 *m) { m6_call(m, 0xECC7u); }
void b0_e_eccb(M6 *m) { m6_call(m, 0xECCBu); }
void b0_e_edf4(M6 *m) { m6_call(m, 0xEDF4u); }
void b0_e_ef82(M6 *m) { m6_call(m, 0xEF82u); }
void b0_e_f094(M6 *m) { m6_call(m, 0xF094u); }
void b0_e_f0d7(M6 *m) { m6_call(m, 0xF0D7u); }
void b0_e_f2af(M6 *m) { (void)m; }
void b0_e_f334(M6 *m) { m6_call(m, 0xF334u); }
void b0_e_f346(M6 *m) { m6_call(m, 0xF346u); }
void b0_e_f3ce(M6 *m) { m6_call(m, 0xF3CEu); }
void b0_e_f3d1(M6 *m) { m6_call(m, 0xF3D1u); }
void b0_e_f3d9(M6 *m) { m6_call(m, 0xF3D9u); }
void b0_e_f3dc(M6 *m) { (void)m; }
void b0_e_f4bf(M6 *m) { (void)m; }
void b0_e_f595(M6 *m) { m6_call(m, 0xF595u); }
void b0_e_f718(M6 *m) { (void)m; }
void b0_e_f860(M6 *m) { m6_call(m, 0xF860u); }
void b0_e_f90f(M6 *m) { m6_call(m, 0xF90Fu); }
void b0_e_fa31(M6 *m) { m6_call(m, 0xFA31u); }
void b0_e_fd43(M6 *m) { (void)m; }
void b0_e_fdd8(M6 *m) { m6_call(m, 0xFDD8u); }
void b0_loc_8bb3(M6 *m) { b0_check_attack_flags_and_upgrade_hit_id(m); }
void b0_loc_8c3b(M6 *m) { b0_check_entity_state_and_call_attack_handler(m); }
void b0_loc_8ce4(M6 *m) { b0_check_enemy_attack_range_fallback(m); }
void b0_loc_8e20(M6 *m) { b0_check_player_y_threshold_94(m); }
void b0_loc_903a(M6 *m) { b0_update_entity_position_and_decrement_timers(m); }
void b0_loc_93d9(M6 *m) { b0_calc_mounted_entity_z_offset_from_frame(m); }
void b0_loc_9491(M6 *m) { b0_spawn_stage4_space_laser_or_spark(m); }
void b0_loc_9a5e(M6 *m) { m6_call(m, 0x9A5Eu); }
void b0_loc_9c70(M6 *m) { b0_check_stage3_shaft_entity_x_range(m); }
void b0_loc_9e57(M6 *m) { b0_check_ent_counter_4df_nonzero(m); }
void b0_loc_9ef4(M6 *m) { b0_update_stage4_boss_y_and_hp_phase(m); }
void b0_loc_9f15(M6 *m) { b0_dec_stage4_boss_state_and_hp(m); }
void b0_loc_9f72(M6 *m) { b0_update_stage4_boss_attack_pattern(m); }
void b0_loc_a016(M6 *m) { b0_prepare_stage4_spread_shot_spawn(m); }
void b0_loc_a1b0(M6 *m) { b0_jump_stage4_boss_chase_a345(m); }
void b0_loc_a1b3(M6 *m) { b0_update_stage4_boss_core_attack_ai(m); }
void b0_loc_a377(M6 *m) { b0_update_stage4_boss_random_strafe(m); }
void b0_loc_a3c2(M6 *m) { b0_check_stage4_boss_min_x_b0(m); }
void b0_loc_a3f8(M6 *m) { b0_update_enemy_death_or_stun_timer(m); }
void b0_loc_a5a5(M6 *m) { b0_update_enemy_knockback_frame(m); }
void b0_loc_adba(M6 *m) { b0_update_player_boss_platform_hurt_state(m); }
void b0_loc_ae15(M6 *m) { b0_select_player_boss_hurt_blink_frame(m); }
void b0_loc_ae29(M6 *m) { b0_apply_player_floor_and_speed_after_hurt(m); }
void b0_loc_ae32(M6 *m) { b0_update_player_airborne_physics_and_fall(m); }
void b0_loc_b171(M6 *m) { b0_lift_grappled_enemy_and_start_throw(m); }
void b0_loc_b1c2(M6 *m) { b0_select_grapple_knee_or_throw_action(m); }
void b0_loc_b1da(M6 *m) { b0_apply_grapple_damage_and_pick_anim(m); }
void b0_loc_b20a(M6 *m) { b0_execute_grapple_strike_or_finisher(m); }
void b0_loc_b237(M6 *m) { b0_select_grapple_action_18_or_16(m); }
void b0_loc_b242(M6 *m) { b0_dispatch_player_grapple_action(m); }
void b0_loc_b308(M6 *m) { b0_init_stage3_shaft_entity_state_and_flags(m); }
void b0_loc_b398(M6 *m) { b0_update_stage3_shaft_entity_move_dir_and_state(m); }
void b0_loc_b3e9(M6 *m) { b0_scan_nearby_enemy_for_player_grapple(m); }
void b0_loc_b448(M6 *m) { b0_check_grapple_x_alignment_and_table(m); }
void b0_loc_b486(M6 *m) { b0_select_player_type57_grapple_or_knee(m); }
void b0_loc_b4a2(M6 *m) { b0_check_player_combo_chain_frame(m); }
void b0_loc_b4be(M6 *m) { b0_start_player_random_combo_hit(m); }
void b0_loc_b52c(M6 *m) { b0_check_entity_state_and_handle_player_1_input(m); }
void b0_loc_b566(M6 *m) { b0_select_player_pickup_or_melee_attack(m); }
void b0_loc_b5d5(M6 *m) { b0_check_player_grounded_for_jump_or_run(m); }
void b0_loc_b5e0(M6 *m) { b0_update_player_movement_and_jump(m); }
void b0_loc_b7cf(M6 *m) { b0_update_player_airborne_and_landing(m); }
void b0_loc_b8f8(M6 *m) { b0_select_player_action_sprite_frame(m); }
void b0_loc_b976(M6 *m) { b0_select_player_jump_or_crouch_frame(m); }
void b0_loc_b9d4(M6 *m) { b0_select_player_walk_cycle_frame(m); }
void b0_loc_ba78(M6 *m) { b0_check_hazard_speed_ff_trigger(m); }
void b0_loc_ba9d(M6 *m) { b0_check_stage3_shaft_entity_flag_and_call_handler(m); }
void b0_loc_baa7(M6 *m) { b0_update_stage3_shaft_camera_check(m); }
void b0_loc_bb45(M6 *m) { b0_trigger_boss_lunge_after_charge_50(m); }
void b0_loc_bb86(M6 *m) { b0_set_boss_lunge_anim_script_03(m); }
void b0_loc_bdb3(M6 *m) { b0_flip_entity_flags_from_table_bd5a(m); }
void b0_loc_bdc9(M6 *m) { b0_shake_and_elevate_carried_target_z(m); }
void b0_loc_beae(M6 *m) { b0_handle_player_action_state_and_entity_logic(m); }
void b0_loc_c25e(M6 *m) { b0_play_sfx_9b_and_despawn_entity(m); }
void b0_loc_c313(M6 *m) { b0_check_hazard_hit_on_player_c313(m); }
void b0_loc_c385(M6 *m) { b0_spawn_falling_bomb_type21(m); }
void b0_loc_c3c4(M6 *m) { b0_apply_upward_bounce_fc_and_move(m); }
void b0_loc_c3ee(M6 *m) { b0_update_exploding_mine_frame_5c(m); }
void b0_loc_c7ab(M6 *m) { b0_release_or_fire_stage4_tethered_pod(m); }
void b0_loc_c919(M6 *m) { b0_count_active_stage4_pod_and_branch(m); }
void b0_loc_c925(M6 *m) { b0_cap_stage4_pod_speed_and_drift_y(m); }
void b0_loc_cbd6(M6 *m) { b0_set_hazard_flag_40_and_prep_hit(m); }
void b0_loc_cc3e(M6 *m) { b0_load_entity_speed_and_flags_from_table(m); }
void b0_loc_cc86(M6 *m) { b0_check_hazard_xy_overlap_with_player(m); }
void b0_loc_d08f(M6 *m) { b0_dispatch_boss_phase_52a_action(m); }
void b0_loc_d975(M6 *m) { b0_set_boss_palette_shift_from_timer(m); }
void b0_loc_d97e(M6 *m) { b0_update_roper_or_shadow_boss_ai_d97e(m); }
void b0_loc_da79(M6 *m) { b0_set_boss_jump_frame_52_and_check_z(m); }
void b0_loc_dacf(M6 *m) { b0_check_boss_timer_ge_20_for_special(m); }
void b0_loc_df33(M6 *m) { b0_shake_boss_x_and_clear_height_df33(m); }
void b0_loc_e0f8(M6 *m) { b0_check_hazard_type_08_and_52a_bit7(m); }
void b0_loc_e14b(M6 *m) { b0_check_hazard_vel_y_and_z_overlap(m); }
void b0_loc_e15e(M6 *m) { b0_dispatch_hazard_collision_by_type(m); }
void b0_loc_e176(M6 *m) { b0_check_hazard_vel_y_fc_skip_hit(m); }
void b0_loc_e197(M6 *m) { b0_check_stomp_or_knockdown_hit_e197(m); }
void b0_loc_e1b3(M6 *m) { b0_bounce_player_off_hazard_and_score_hit(m); }
void b0_loc_e4a9(M6 *m) { b0_update_stage2_ship_entity_logic(m); }
void b0_loc_e576(M6 *m) { b0_sync_attached_boss_part_with_parent(m); }
void b0_loc_e5b8(M6 *m) { b0_jump_sync_attached_boss_part_e576(m); }
void b0_loc_e906(M6 *m) { b0_check_dark_queen_random_teleport(m); }
void b0_loc_e920(M6 *m) { b0_check_dark_queen_script_51_active(m); }
void b0_loc_efd5(M6 *m) { b0_jump_stage3_bike_hazard_f07d(m); }
void b0_loc_f2b0(M6 *m) { b0_despawn_entity_f2b0(m); }
void b0_loc_f3e3(M6 *m) { b0_update_walker_or_abobo_charge_f3e3(m); }
void b0_loc_f48c(M6 *m) { b0_update_walker_air_velocity_f48c(m); }
void b0_loc_f561(M6 *m) { b0_update_stage1_boss_fade_and_script_f561(m); }
void b0_loc_f6c2(M6 *m) { b0_update_entity_hp_and_call_handlers(m); }
void b0_loc_faa7(M6 *m) { b0_step_boss_charge_speed_f0_and_sfx_e8(m); }
void b0_loc_fd13(M6 *m) { b0_play_sfx_dc_if_boss_aligned_x(m); }
void b0_sub_8071(M6 *m) { b0_clear_chr_bytes_11xx_from_f6(m); }
void b0_sub_836b(M6 *m) { b0_play_music_track_and_select_bank2(m); }
void b0_sub_8378(M6 *m) { b0_play_music_track(m); }
void b0_sub_84c0(M6 *m) { b0_far_call_bank3_sfx(m); }
void b0_sub_8624(M6 *m) { b0_advance_rng_state(m); }
void b0_sub_8688(M6 *m) { b0_update_all_entities(m); }
void b0_sub_89ad(M6 *m) { b0_far_call_bank5_floor_check(m); }
void b0_sub_8a22(M6 *m) { b0_update_entity_facing_from_move_dir(m); }
void b0_sub_8aac(M6 *m) { b0_check_attack_z_hitbox_overlap(m); }
void b0_sub_8b5f(M6 *m) { b0_update_attack_id_and_timer_bits(m); }
void b0_sub_8bb0(M6 *m) { b0_jump_next_attack_target_slot(m); }
void b0_sub_8c35(M6 *m) { b0_jmp_attack_hitbox_body_check(m); }
void b0_sub_8c38(M6 *m) { b0_jmp_attack_scan_next_slot_a(m); }
void b0_sub_8ce1(M6 *m) { b0_jmp_attack_scan_next_slot_b(m); }
void b0_sub_8e1f(M6 *m) { b0_stage_clear_flag_noop_rts(m); }
void b0_sub_8e26(M6 *m) { b0_apply_vel_y_from_zp3f_slot2(m); }
void b0_sub_8ea3(M6 *m) { b0_update_entity_gravity_and_z(m); }
void b0_sub_8f6a(M6 *m) { b0_apply_entity_speed_and_direction(m); }
void b0_sub_9160(M6 *m) { b0_award_points_and_spawn_popup(m); }
void b0_sub_91a9(M6 *m) { b0_update_entity_z_and_decrement_state(m); }
void b0_sub_9280(M6 *m) { b0_update_stage1_ship_entity_z_and_vel_y(m); }
void b0_sub_92de(M6 *m) { b0_update_player_riding_platform_or_vehicle(m); }
void b0_sub_937e(M6 *m) { b0_apply_jump_impulse_fe_and_move(m); }
void b0_sub_9389(M6 *m) { b0_entity_z_action_noop_rts(m); }
void b0_sub_938a(M6 *m) { b0_update_entity_z_and_flags_from_action(m); }
void b0_sub_944d(M6 *m) { b0_get_entity_flag_from_game_timer_bit(m); }
void b0_sub_945f(M6 *m) { b0_init_stage2_ship_entity_attack_timer(m); }
void b0_sub_9468(M6 *m) { b0_play_sfx_ch3_preserve_x(m); }
void b0_sub_9470(M6 *m) { b0_load_player_action_data_and_decrement_timer(m); }
void b0_sub_9718(M6 *m) { b0_arm_entity_5a2_and_flag_4b2_bit5(m); }
void b0_sub_9726(M6 *m) { b0_process_entity_movement(m); }
void b0_sub_97a3(M6 *m) { b0_check_boss_melee_range_and_trigger_atk(m); }
void b0_sub_9c4d(M6 *m) { b0_clamp_entity_screen_x_18_to_e7(m); }
void b0_sub_9c89(M6 *m) { b0_update_entity_speed_from_x_diff_and_level_load(m); }
void b0_sub_9d6a(M6 *m) { b0_queue_dual_sfx_a1(m); }
void b0_sub_9de4(M6 *m) { b0_randomize_flash_palette_color(m); }
void b0_sub_9e0b(M6 *m) { b0_load_stage4_entity_xy_from_table(m); }
void b0_sub_9e52(M6 *m) { b0_queue_sfx_49(m); }
void b0_sub_9e76(M6 *m) { b0_stage4_burst_noop_rts(m); }
void b0_sub_9ef1(M6 *m) { b0_jump_spawn_stage4_laser_9fa5(m); }
void b0_sub_9f6a(M6 *m) { b0_far_call_b5_and_restore_cur_slot_x(m); }
void b0_sub_9fa5(M6 *m) { b0_spawn_stage4_homing_or_spread_shot(m); }
void b0_sub_a04b(M6 *m) { b0_stage4_projectile_noop_rts(m); }
void b0_sub_a1ad(M6 *m) { b0_jump_stage4_boss_retreat_a32d(m); }
void b0_sub_a3bf(M6 *m) { b0_jump_stage4_boss_update_a128(m); }
void b0_sub_a3e8(M6 *m) { b0_increment_stage_timer_and_wrap(m); }
void b0_sub_a410(M6 *m) { b0_increment_entity_collision_buffer(m); }
void b0_sub_a423(M6 *m) { b0_check_enemy_hit_sound_trigger(m); }
void b0_sub_a42f(M6 *m) { b0_update_entity_speed_and_call_hit_death(m); }
void b0_sub_a473(M6 *m) { b0_load_entity_speed_from_table_and_call_handler(m); }
void b0_sub_a483(M6 *m) { b0_rotate_entity_attack_flag_and_increment_timer(m); }
void b0_sub_a492(M6 *m) { b0_update_enemy_ai_approach_or_attack(m); }
void b0_sub_a4e2(M6 *m) { b0_apply_gravity_speed_and_floor_check(m); }
void b0_sub_a4eb(M6 *m) { b0_set_entity_speed_to_max(m); }
void b0_sub_a5b0(M6 *m) { b0_check_enemy_target_player_switch(m); }
void b0_sub_a702(M6 *m) { b0_set_entity_sprite_frame(m); }
void b0_sub_a7d9(M6 *m) { b0_calc_entity_target_dx_dy_and_heading(m); }
void b0_sub_a8a0(M6 *m) { b0_clear_entity_flag_and_calc_x_distance(m); }
void b0_sub_aa0e(M6 *m) { b0_calc_entity_z_height_and_apply_offset(m); }
void b0_sub_ad7c(M6 *m) { b0_apply_player_jump_vel_from_flag_4b2(m); }
void b0_sub_ad90(M6 *m) { b0_jmp_player_air_or_hurt_handler(m); }
void b0_sub_ae24(M6 *m) { b0_jump_player_combat_finish_b003(m); }
void b0_sub_b009(M6 *m) { b0_jmp_player_attack_and_jump_input(m); }
void b0_sub_b00c(M6 *m) { b0_init_ship_entity_state(m); }
void b0_sub_b080(M6 *m) { b0_handle_player_hit_response(m); }
void b0_sub_b166(M6 *m) { b0_store_ent_3e0_and_get_grapple_target(m); }
void b0_sub_b1a1(M6 *m) { b0_start_player_grapple_type1d_enemy(m); }
void b0_sub_b1b4(M6 *m) { b0_start_player_grapple_type57_enemy(m); }
void b0_sub_b1f9(M6 *m) { b0_start_player_grapple_move(m); }
void b0_sub_b23f(M6 *m) { b0_jump_select_grapple_knee_or_throw(m); }
void b0_sub_b272(M6 *m) { b0_init_stage1_ship_entity(m); }
void b0_sub_b28c(M6 *m) { b0_start_player_throw_e8_anim(m); }
void b0_sub_b305(M6 *m) { b0_jmp_player_check_grapple_or_attack(m); }
void b0_sub_b332(M6 *m) { b0_jump_dispatch_player_grapple_action(m); }
void b0_sub_b375(M6 *m) { b0_select_player_weapon_or_melee_frame(m); }
void b0_sub_b465(M6 *m) { b0_select_player_type50_or_ground_attack(m); }
void b0_sub_b483(M6 *m) { b0_jmp_start_player_grapple_type57(m); }
void b0_sub_b495(M6 *m) { b0_start_player_grapple_type0f_enemy(m); }
void b0_sub_b49f(M6 *m) { b0_jmp_player_held_weapon_attack(m); }
void b0_sub_b4d2(M6 *m) { b0_jmp_player_default_melee_attack(m); }
void b0_sub_b554(M6 *m) { b0_start_player_pickup_or_throw_anim(m); }
void b0_sub_b7b9(M6 *m) { b0_init_player_jump_velocity(m); }
void b0_sub_b962(M6 *m) { b0_select_player_walk_frame_from_x(m); }
void b0_sub_b9ce(M6 *m) { b0_jump_player_idle_anim_eeda(m); }
void b0_sub_b9d1(M6 *m) { b0_jump_player_walk_anim_eec6(m); }
void b0_sub_ba43(M6 *m) { b0_play_footstep_sfx_e6_if_moving(m); }
void b0_sub_ba50(M6 *m) { b0_despawn_entity_ba50(m); }
void b0_sub_ba70(M6 *m) { b0_toggle_hazard_flag_and_set_frame_39(m); }
void b0_sub_ba9c(M6 *m) { b0_hazard_attach_noop_rts(m); }
void b0_sub_baf5(M6 *m) { b0_set_entity_left_hit_flag_and_call_handler(m); }
void b0_sub_bb29(M6 *m) { b0_update_stage3_shaft_entity_y_velocity_and_speed(m); }
void b0_sub_bbe9(M6 *m) { b0_check_stage3_shaft_z_flag_and_call_handler(m); }
void b0_sub_bbed(M6 *m) { b0_decrement_entity_z_and_fall_threshold(m); }
void b0_sub_bc14(M6 *m) { b0_check_stage2_ship_entity_flag_and_call_handler(m); }
void b0_sub_bc19(M6 *m) { b0_apply_vertical_vel_dc_or_24_by_carry(m); }
void b0_sub_bda0(M6 *m) { b0_handle_player_action_state(m); }
void b0_sub_bf3b(M6 *m) { b0_clear_entity_height(m); }
void b0_sub_bf41(M6 *m) { b0_update_boss_dash_and_transition_anim(m); }
void b0_sub_bfbf(M6 *m) { b0_play_sfx_57_slot12(m); }
void b0_sub_bfc8(M6 *m) { b0_set_entity_state_and_facing(m); }
void b0_sub_c078(M6 *m) { b0_init_player_1_state_and_fields(m); }
void b0_sub_c0cd(M6 *m) { b0_update_entity_state_575_and_call_handler(m); }
void b0_sub_c0fd(M6 *m) { b0_check_entity_movement_direction_and_speed_sign(m); }
void b0_sub_c106(M6 *m) { b0_move_ent_x_by_a_dir_y(m); }
void b0_sub_c329(M6 *m) { b0_hazard_hit_noop_rts(m); }
void b0_sub_c35c(M6 *m) { b0_despawn_projectile_c35c(m); }
void b0_sub_c35f(M6 *m) { b0_check_entity_offscreen_or_frame_zero(m); }
void b0_sub_c3d4(M6 *m) { b0_reflect_entity_move_dir_on_wall(m); }
void b0_sub_c40a(M6 *m) { b0_spawn_4way_mine_shrapnel_and_despawn(m); }
void b0_sub_c429(M6 *m) { b0_init_explosion_state_30(m); }
void b0_sub_c435(M6 *m) { b0_reflect_dir_and_continue_c4cf(m); }
void b0_sub_c464(M6 *m) { b0_check_mine_detonate_or_move(m); }
void b0_sub_c479(M6 *m) { b0_lock_scroll_32_and_move_entity(m); }
void b0_sub_c4c7(M6 *m) { b0_update_stage4_space_enemy_and_laser_hit(m); }
void b0_sub_c593(M6 *m) { b0_init_stage4_boss_tail_segment(m); }
void b0_sub_c646(M6 *m) { b0_set_stage4_space_entity_speed_and_call_handler(m); }
void b0_sub_c7e7(M6 *m) { b0_spawn_explosion_and_kill_entity(m); }
void b0_sub_c7f7(M6 *m) { b0_despawn_entity_c7f7(m); }
void b0_sub_c8e6(M6 *m) { b0_sign_of_a_to_plus_or_minus_1(m); }
void b0_sub_c941(M6 *m) { b0_update_stage4_boss_pod_and_laser_ai(m); }
void b0_sub_cbe6(M6 *m) { b0_clear_entity_status_and_call_handler(m); }
void b0_sub_cc83(M6 *m) { b0_despawn_entity_cc83(m); }
void b0_sub_cca1(M6 *m) { b0_check_hazard_z_overlap_with_player(m); }
void b0_sub_ccfc(M6 *m) { b0_decrement_entity_timer_and_handle_attack(m); }
void b0_sub_ced1(M6 *m) { b0_calc_entity_x_diff_and_set_dir(m); }
void b0_sub_cee9(M6 *m) { b0_check_boss_speed_zero_for_turn(m); }
void b0_sub_cef0(M6 *m) { b0_update_entity_move_dir_and_state_from_facing(m); }
void b0_sub_cf5d(M6 *m) { b0_update_stage2_or_stage5_moving_platform(m); }
void b0_sub_d1a4(M6 *m) { b0_sync_entity_5a2_with_target_climb_flag(m); }
void b0_sub_d1cd(M6 *m) { b0_calc_hp_level_from_entity_hp(m); }
void b0_sub_d266(M6 *m) { b0_clear_entity_flag_bit5_and_reset_fields(m); }
void b0_sub_d282(M6 *m) { b0_step_entity_anim_script(m); }
void b0_sub_d376(M6 *m) { b0_anim_op_skip_1_byte_and_continue(m); }
void b0_sub_d394(M6 *m) { b0_anim_op_set_speed_from_arg(m); }
void b0_sub_d46c(M6 *m) { b0_anim_op_skip_hitbox_and_continue(m); }
void b0_sub_d4a0(M6 *m) { b0_set_entity_hit_connected_bit7(m); }
void b0_sub_d4a9(M6 *m) { b0_resolve_entity_attack_hit_and_score(m); }
void b0_sub_d55e(M6 *m) { b0_restore_cur_slot_x_return_ff(m); }
void b0_sub_d6a8(M6 *m) { b0_jump_anim_script_continue_d746(m); }
void b0_sub_d6ab(M6 *m) { b0_update_entity_move_dir_from_state_and_joystick(m); }
void b0_sub_d73d(M6 *m) { b0_clear_grapple_pair_flags(m); }
void b0_sub_d746(M6 *m) { b0_set_entity_move_dir_speed_vel_y(m); }
void b0_sub_d7e4(M6 *m) { b0_increment_player_1_input_timer_and_call_handler(m); }
void b0_sub_da76(M6 *m) { b0_jump_start_entity_anim_script_d266(m); }
void b0_sub_dabe(M6 *m) { b0_update_stage7_entity_timer(m); }
void b0_sub_daf6(M6 *m) { b0_set_boss_cooldown_5a2_60(m); }
void b0_sub_db09(M6 *m) { b0_set_entity_speed_and_clear_action(m); }
void b0_sub_db49(M6 *m) { b0_update_stage3_shaft_entity_state(m); }
void b0_sub_dc11(M6 *m) { b0_update_stage6_red_hall_entity_state_and_flags(m); }
void b0_sub_dc6e(M6 *m) { b0_shake_entity_x_by_y_every_4_frames(m); }
void b0_sub_dc7a(M6 *m) { b0_shake_entity_x_by_1_on_game_timer(m); }
void b0_sub_dfcf(M6 *m) { m6_call(m, 0xDFCFu); }
void b0_sub_e092(M6 *m) { b0_update_stage5_entity_attack_id_and_state(m); }
void b0_sub_e10d(M6 *m) { b0_set_entity_speed_and_call_handler(m); }
void b0_sub_e148(M6 *m) { b0_jump_next_hazard_collision_e0e3(m); }
void b0_sub_e17f(M6 *m) { b0_apply_hazard_hit_e1_to_player(m); }
void b0_sub_e1ef(M6 *m) { b0_set_player_knockback_dir_and_state_18(m); }
void b0_sub_e239(M6 *m) { b0_jump_stage7_boss_handler_d97e(m); }
void b0_sub_e30e(M6 *m) { b0_init_entity_state_and_call_input_handler(m); }
void b0_sub_e375(M6 *m) { b0_play_music_track_and_restore_slot_x(m); }
void b0_sub_e4c5(M6 *m) { b0_set_entity_frame_9f_plus_carry(m); }
void b0_sub_e569(M6 *m) { b0_launch_detached_boss_part_left(m); }
void b0_sub_e62e(M6 *m) { b0_update_ent_z_threshold(m); }
void b0_sub_e724(M6 *m) { b0_check_thrown_weapon_entity_hits(m); }
void b0_sub_e7e1(M6 *m) { b0_init_stage6_red_hall_entity_state_and_flags(m); }
void b0_sub_e877(M6 *m) { b0_jump_dark_queen_action_check_e920(m); }
void b0_sub_e91f(M6 *m) { b0_dark_queen_teleport_noop_rts(m); }
void b0_sub_e97b(M6 *m) { b0_clamp_dark_queen_x_and_run_a473(m); }
void b0_sub_ea26(M6 *m) { b0_update_dark_queen_z_and_gravity(m); }
void b0_sub_ea2c(M6 *m) { b0_update_dark_queen_main_ai_ea2c(m); }
void b0_sub_eb44(M6 *m) { b0_toggle_entity_move_dir_and_set_flags(m); }
void b0_sub_ec40(M6 *m) { b0_update_entity_facing_direction(m); }
void b0_sub_ec51(M6 *m) { b0_check_entity_x_alignment_and_set_flag(m); }
void b0_sub_ecb6(M6 *m) { b0_queue_dual_channel_sfx(m); }
void b0_sub_ecc5(M6 *m) { b0_check_game_timer_bit_and_toggle_entity_flag(m); }
void b0_sub_ecd3(M6 *m) { b0_drop_held_weapon_entity_on_hit(m); }
void b0_sub_ed19(M6 *m) { b0_spawn_bouncing_debris_type2d(m); }
void b0_sub_ed40(M6 *m) { b0_init_stage5_entity_and_call_handler(m); }
void b0_sub_ee2d(M6 *m) { b0_update_entity_speed(m); }
void b0_sub_ee43(M6 *m) { b0_clear_entity_collision_buffer(m); }
void b0_sub_eec3(M6 *m) { b0_select_player_walk_or_idle_sprite_eec3(m); }
void b0_sub_ef4a(M6 *m) { b0_bounce_ent_vel_y_half(m); }
void b0_sub_ef72(M6 *m) { b0_play_hit_sfx_06_or_08_by_zp87(m); }
void b0_sub_ef7d(M6 *m) { b0_play_sfx_1c_and_queue_1e(m); }
void b0_sub_ef87(M6 *m) { b0_apply_grapple_slam_hit_if_flag_bit2(m); }
void b0_sub_efa7(M6 *m) { b0_copy_entity_dir_and_coords_y_to_x(m); }
void b0_sub_efad(M6 *m) { b0_swap_entity_fields_between_players(m); }
void b0_sub_efd2(M6 *m) { b0_jump_kill_entity_a410_efd2(m); }
void b0_sub_f07d(M6 *m) { b0_update_stage2_ship_entity_z_and_timer(m); }
void b0_sub_f0da(M6 *m) { b0_update_stage2_timer_and_x_frac(m); }
void b0_sub_f0e7(M6 *m) { b0_check_entity_speed_and_call_handler(m); }
void b0_sub_f0f7(M6 *m) { b0_rotate_entity_z_threshold_bits(m); }
void b0_sub_f1d8(M6 *m) { b0_handle_player_1_input_for_state(m); }
void b0_sub_f314(M6 *m) { m6_call(m, 0xF314u); }
void b0_sub_f3dd(M6 *m) { b0_jump_walker_fall_check_f48c(m); }
void b0_sub_f4a3(M6 *m) { b0_play_sfx_5b_and_04(m); }
void b0_sub_f4ad(M6 *m) { b0_calc_entity_z_offset_and_clear_if_low(m); }
void b0_sub_f4c0(M6 *m) { b0_drop_held_weapon_preserve_slot(m); }
void b0_sub_f580(M6 *m) { b0_set_boss_active_flag_c7_and_sfx_cf(m); }
void b0_sub_f593(M6 *m) { b0_queue_boss_hit_sfx_51_and_53(m); }
void b0_sub_f5ce(M6 *m) { b0_update_stage1_ship_entity_state(m); }
void b0_sub_f6b9(M6 *m) { b0_face_target_and_step_boss_anim_f6b9(m); }
void b0_sub_f6ef(M6 *m) { b0_offset_boss_frame_plus_21(m); }
void b0_sub_fa57(M6 *m) { b0_set_boss_frame_and_push_if_timer_lt_f0(m); }
void b0_sub_fac4(M6 *m) { b0_jump_boss_anim_step_a473(m); }
void b0_sub_fac7(M6 *m) { b0_calc_boss_target_angle_and_move(m); }
void b0_sub_faec(M6 *m) { b0_select_boss_frame_from_subarea_ea(m); }
void b0_sub_fd1e(M6 *m) { b0_clamp_boss_height_from_floor_z_fd1e(m); }
void b0_sub_fd44(M6 *m) { b0_check_player_in_boss_grab_zone_fd44(m); }
void b0_sub_fd6c(M6 *m) { b0_find_boss_partner_entity_type0a(m); }
void b0_sub_fd85(M6 *m) { b0_despawn_entity_fd85(m); }
void b0_sub_fd9c(M6 *m) { b0_far_call_bank3_spawn_wave(m); }
void b0_sub_fdb8(M6 *m) { b0_scan_entity_flags_and_set_x_threshold_result(m); }
void b0_sub_fdc3(M6 *m) { b0_scan_entity_flags(m); }
void b0_sub_fdd1(M6 *m) { b0_check_entity_data_block_for_zero(m); }
void b0_sub_feda(M6 *m) { b0_update_stage2_ship_camera_and_attack_offset(m); }
void b0_sub_ff63(M6 *m) { b0_clear_ppu_ctrl_and_wait_for_vblank(m); }
void b0_sub_ff84(M6 *m) { m6_call(m, 0xFF84u); }
void b0_sub_ffcb(M6 *m) { m6_call(m, 0xFFCBu); }
void b0_sub_ffeb(M6 *m) { b0_delay_xy_busy_wait(m); }
void b0_unknown_bc19(M6 *m) { b0_apply_vertical_vel_dc_or_24_by_carry(m); }
void b0_unknown_f580(M6 *m) { b0_set_boss_active_flag_c7_and_sfx_cf(m); }

/* sub_8003 (bank 0 $8003-$8005) */
void b0_dispatch_b0_slot03_set_ent_x_from_cam(M6 *m)
{
    b0_set_ent_x_from_camera_plus_a(m);
}

/* sub_8009 (bank 0 $8009-$800B) */
void b0_dispatch_b0_slot09_set_ent_x_from_cam(M6 *m)
{
    b0_set_ent_x_from_camera_plus_a(m);
}

/* sub_800c (bank 0 $800C-$800E) */
void b0_dispatch_b0_slot0c_gravity(M6 *m)
{
    b0_sub_8e26(m);
}

/* sub_800f (bank 0 $800F-$8011) */
void b0_dispatch_b0_slot0f_clear_col(M6 *m)
{
    b0_clear_entity_collision_buffer(m);
}

/* sub_8015 (bank 0 $8015-$8017) */
void b0_dispatch_b0_slot15_set_ent_x_from_cam(M6 *m)
{
    b0_set_ent_x_from_camera_plus_a(m);
}

/* sub_8018 (bank 0 $8018-$801A) */
void b0_dispatch_b0_slot18_set_ent_x_from_cam(M6 *m)
{
    b0_set_ent_x_from_camera_plus_a(m);
}

/* sub_801b (bank 0 $801B-$801D) */
void b0_dispatch_b0_slot1b_set_ent_x_from_cam(M6 *m)
{
    b0_set_ent_x_from_camera_plus_a(m);
}

/* sub_801e (bank 0 $801E-$8020) */
void b0_dispatch_b0_slot1e_set_ent_x_from_cam(M6 *m)
{
    b0_set_ent_x_from_camera_plus_a(m);
}

/* sub_8021 (bank 0 $8021-$8023) */
void b0_dispatch_b0_slot21_apply_cur_ent_speed(M6 *m)
{
    b0_code_8f68(m);
}

/* sub_8024 (bank 0 $8024-$8026) */
void b0_dispatch_b0_slot24_set_ent_x_from_cam(M6 *m)
{
    b0_set_ent_x_from_camera_plus_a(m);
}

/* sub_8027 (bank 0 $8027-$8029) */
void b0_dispatch_b0_slot27_play_music_and_bank2(M6 *m)
{
    b0_sub_836b(m);
}

/* sub_802a (bank 0 $802A-$802C) */
void b0_dispatch_b0_slot2a_set_ent_x_from_cam(M6 *m)
{
    b0_set_ent_x_from_camera_plus_a(m);
}

/* sub_802d (bank 0 $802D-$802F) */
void b0_dispatch_b0_slot2d_set_ent_x_from_cam(M6 *m)
{
    b0_set_ent_x_from_camera_plus_a(m);
}

/* loc_80a7 (bank 0 $80A7-$80AC) */
void b0_clear_chr_bytes_and_stream_player_tiles(M6 *m) {
    // Call subroutine at $8071
    b0_sub_8071(m);
    // Jump to entry point at $8109 (does not return)
    b0_e_8109(m);
    return;
}

/* init_entity_position_and_call_handler (bank 0 $8249-$8252) */
void b0_init_entity_position_and_call_handler(M6 *m) {
    // Initialize a 16-bit counter in X:Y to 0x3001
    m->x = 0x30;
    m->y = 1;

    // Decrement the counter until it reaches zero
    b0_sub_ffeb(m);

    // Jump to the $820B entry point
    b0_e_820b(m);
}

/* update_camera_scroll_and_check_flag (bank 0 $8261-$8290) */
void b0_update_camera_scroll_and_check_flag(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, z = 0;
    if (a == 0x05) {
        a = RAM(camera_x_hi);
        if (a >= 0x06) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
        a = RAM(scroll_gate);
        if (a == 0x1E) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
        x = 0x44;
        y = 0x03;
        m->x = x; m->y = y;
        b0_sub_ffeb(m);
        x = m->x; y = m->y;
        (void)bus_read(m, 0x2002);
        a = RAM(camera_x_lo);
        bus_write(m, 0x2005, a);
        RAM(player1_vel_x) = a;
        a = RAM(camera_x_hi);
        RAM(unknown_00b7) = a;
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(unknown_00e5 + 5);
    a = (uint8_t)(a << 1);
    z = (a == 0);
    if (z) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = 0x00;
    RAM(unknown_00c2) = a;
    m->a = a; m->x = x; m->y = y;
}

/* sub_835d (bank 0 $835D-$836A) */
void b0_load_stage_chr_and_palettes(M6 *m) {
    m->x = 0x15;
    m->y = 0x07;
    far_call(m, 0x07, 0x15);
    m->x = 0x12;
    m->y = 0x04;
    b0_sub_ffcb(m);
    return;
}

/* sub_836b (bank 0 $836B-$8372) */
void b0_play_music_track_and_select_bank2(M6 *m) {
    b0_e_837a(m);
    m->a = 2;
    m->z = (m->a == 0);
    m->n = (m->a & 0x80);
    RAM(tmp_34) = m->a;
}

/* sub_8373 (bank 0 $8373-$8377) */
void b0_load_area_music_track_id(M6 *m) {
    uint8_t area_index = RAM(area_id);
    uint8_t rom_value = bus_read(m, 0x8388 + area_index);

    m->y = area_index;
    m->a = rom_value;

    b0_sub_8378(m);
    return;
}

/* play_music_track (bank 0 $8378-$8388) */
void b0_play_music_track(M6 *m) {
    // Store the accumulator into the game variable
    RAM(unknown_0039) = m->a;

    // Invoke the far call trampoline (slot 3, bank index 3)
    far_call(m, 0x03, 0x03);

    // Call the routine at $8384
    b0_e_8384(m);

    // Clear A before jumping to the tail routine
    m->a = 0x00;
    b0_sub_ff84(m);
    return;
}

/* sub_83eb (bank 0 $83EB-$83F9) */
void b0_increment_24bit_playtime_counter(M6 *m) {
    RAM(irq_frame_counter)++;
    if (RAM(irq_frame_counter) != 0) return;
    RAM(0x19)++;
    if (RAM(0x19) != 0) return;
    RAM(0x1A)++;
    if (RAM(0x1A) != 0) return;
    RAM(0x1A)--;
}

/* sub_84a6 (bank 0 $84A6-$84BF) */
void b0_step_bg_palette_fade_timer_b0(M6 *m)
{
    uint8_t a, c = m->c, z = 0, tmp;
    unsigned sum;
    a = 0x03;
    a &= RAM(game_timer);
    if (a != 0) {
        m->a = a; m->c = c;
        return;
    }
    a = RAM(unknown_00bf);
    tmp = 0x00;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        m->a = a; m->c = c;
        return;
    }
    tmp = 0x10;
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(unknown_00bf) = a;
    RAM(unknown_00c1) = 0x00;
    a = 0x84;
    RAM(ent_field_94 + 7) = a;
    m->a = a; m->c = c;
}

/* swap_camera_x_and_y (bank 0 $8550-$855E) */
void b0_swap_camera_x_and_y(M6 *m) {
    uint8_t load_step = RAM(level_load_step);
    m->a = load_step;
    
    // CMP #4: sets carry if load_step >= 4
    m->c = (load_step >= 4);
    
    if (load_step == 4) {
        uint8_t cam_x = RAM(camera_x_lo);
        uint8_t field_val = RAM(0xF8);
        
        // Swap camera_x_lo and RAM(0xF8)
        RAM(camera_x_lo) = field_val;
        RAM(0xF8) = cam_x;
        
        m->a = cam_x;
        m->y = field_val;
    }
}

/* wait_sprite0_and_set_split_scroll (bank 0 $855F-$85B5) */
void b0_wait_sprite0_and_set_split_scroll(M6 *m) {
    uint8_t vel = RAM(player1_vel_x);      /* $B6 */
    uint8_t b7  = RAM(unknown_00b7);       /* $B7 */

    /*
     * Horizontal scroll offset:
     *   lda $B6; and #$1F; sec; sbc #$18; sta ptr_26
     */
    uint8_t v5 = (uint8_t)(vel & 0x1F);
    RAM(ptr_26) = (uint8_t)(v5 - 0x18);

    /*
     * Vertical-ish offset:
     *   lda $B6; and #$1F; asl a; asl a; sec; sbc #$40; sta tmp_29
     */
    uint16_t shifted = (uint16_t)v5 << 2;
    uint8_t c_after_shift = (shifted >= 0x40) ? 1 : 0;
    RAM(tmp_29) = (uint8_t)(shifted - 0x40);

    /*
     * lda #$00; sbc #$00; sta zp_cur_atk_id
     * Uses the carry left by the previous SBC.
     */
    uint8_t atk_id;
    uint8_t carry;
    if (c_after_shift) {
        atk_id = 0x00;
        carry = 1;
    } else {
        atk_id = 0xFF;
        carry = 0;
    }
    RAM(zp_cur_atk_id) = atk_id;

    /*
     * Build the value later written to PPUSCROLL:
     *   lda $B7; ror a
     *   lda $B6; ror a
     *   clc; adc $B6
     *   sec; sbc #$20; sta $D2
     */
    uint8_t a = b7;
    uint8_t old_carry = carry;
    carry = a & 0x01;
    a = (uint8_t)((a >> 1) | (old_carry << 7));

    a = vel;
    old_carry = carry;
    carry = a & 0x01;
    a = (uint8_t)((a >> 1) | (old_carry << 7));

    uint16_t sum = (uint16_t)a + vel;   /* CLC; ADC $B6 */
    a = (uint8_t)sum;

    RAM(0xD2) = (uint8_t)(a - 0x20);    /* SEC; SBC #$20 */

    /*
     * Wait for the PPU vblank flag.
     * BIT sets N/V/Z from PPUSTATUS and does not change C.
     */
    uint8_t status;
    do {
        status = bus_read(m, 0x2002);
        m->n = (status & 0x80) ? 1 : 0;
        m->v = (status & 0x40) ? 1 : 0;
        m->z = (status & a) == 0 ? 1 : 0;
    } while (!m->v);

    m->y = 0xF8;

    /*
     * If scroll_gate >= $1D, skip the sub_feda adjustment.
     * CMP sets C=1 for unsigned >=; BCS branches on that.
     */
    uint8_t gate = RAM(scroll_gate);
    if (gate >= 0x1D) {
        carry = 1;
    } else {
        carry = 0;

        RAM(ptr_26_hi) = 0x00;
        RAM(zp_temp_1b) = (uint8_t)(vel & 0x07);
        RAM(tmp_1e) = 0x1F;

        /*
         * State at the JSR $FEDA.
         * C is still the carry from SEC; SBC #$20 above.
         */
        m->a = 0x1F;
        m->y = 0xF8;
        m->c = carry;
        m->z = 0;
        m->n = 0;
        m->v = 1;

        b0_sub_feda(m);

        /* ldy $D2 */
        m->y = RAM(0xD2);
        m->z = (m->y == 0);
        m->n = (m->y & 0x80) ? 1 : 0;
    }

    /*
     * Final PPUSTATUS read, then write Y to PPUSCROLL.
     * LDA does not affect C.
     */
    status = bus_read(m, 0x2002);
    bus_write(m, 0x2005, m->y);

    m->a = status;
    m->z = (status == 0);
    m->n = (status & 0x80) ? 1 : 0;
    m->c = carry;
}

/* check_level_load_step_and_swap_ram (bank 0 $85B6-$85CE) */
void b0_check_level_load_step_and_swap_ram(M6 *m)
{
    uint8_t a = m->a, x = m->x, y, c = 0, z = 0, v = m->v, tmp;
    y = RAM(level_load_step);
    tmp = 0x05;
    c = (y >= tmp);
    z = (y == tmp);
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
    m->y = y; m->c = c; m->v = v;
    b0_wait_sprite0_and_set_split_scroll(m);
    y = m->y; c = m->c; v = m->v;
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_8688(m);
    x = m->x; y = m->y; c = m->c;
    a = RAM(game_paused);
    if (a != 0) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
    a = RAM(unknown_00f6);
    y = RAM(unknown_00cf);
    RAM(unknown_00cf) = a;
    RAM(unknown_00f6) = y;
    m->a = a; m->x = x; m->y = y; m->c = c;
}

/* stir_random_seed (bank 0 $8609-$8623) */
void b0_stir_random_seed(M6 *m)
{
    uint8_t a, x, c = m->c, tmp;
    unsigned sum;
    x = 0x03;
    do {
        a = RAM((uint8_t)(rng_state + x));
        tmp = RAM(game_timer);
        sum = (unsigned)a + tmp + c;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        tmp = RAM(ent_x);
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        c = (sum < 0x100);
        a = (uint8_t)sum;
        a ^= RAM(ent_y_frac);
        a ^= RAM((uint8_t)(unknown_002d + x));
        tmp = RAM((uint8_t)(unknown_002b + x));
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        c = (sum < 0x100);
        a = (uint8_t)sum;
        tmp = RAM(ent_y + x);
        sum = (unsigned)a + tmp + c;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        tmp = RAM(game_timer);
        sum = (unsigned)a + tmp + c;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        RAM((uint8_t)(rng_state + x)) = a;
        x--;
    } while ((x & 0x80) == 0);
    m->a = a; m->x = x; m->c = c;
}

/* sub_8624 (bank 0 $8624-$8637) */
void b0_advance_rng_state(M6 *m)
{
    uint8_t a, c = m->c, tmp;
    unsigned sum;
    a = RAM(rng_state);
    a ^= RAM(unknown_002f);
    tmp = RAM(player1_vel_y);
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(unknown_002d) = a;
    a = RAM(player1_vel_y);
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    tmp = RAM(unknown_002f);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(player1_vel_y) = a;
    a ^= RAM(unknown_002d);
    RAM(rng_state) = a;
    m->a = a; m->c = c; m->z = (a == 0); m->n = (a >> 7) & 1;
}

/* sub_8638 (bank 0 $8638-$8643) */
void b0_far_call_b5_prep_nametable_scroll_strip(M6 *m) {
    m->x = 3;
    m->y = 5;
    b0_sub_ffcb(m);
    m->a = 0xFF;
    RAM(0x9F) = 0xFF;
}

/* sub_8681 (bank 0 $8681-$8687) */
void b0_far_call_b4_update_stage_camera(M6 *m) {
    // Prepare registers for the called routine
    m->x = 0x0F;
    m->y = 0x04;
    
    // Tail jump to $FFCB
    b0_sub_ffcb(m);
    return;
}

/* update_stage7_entity_movement_and_call_handler (bank 0 $8777-$879F) */
void b0_update_stage7_entity_movement_and_call_handler(M6 *m) {
    // Load entity speed and check for negative value
    m->a = RAM(ent_speed + m->x);
    if (m->a & 0x80) {
        b0_e_d5cd(m);
        return;
    }

    // Run helper routines (may modify carry)
    b0_sub_c0fd(m);
    b0_sub_8a22(m);
    b0_sub_f4ad(m);

    // Load entity X position
    m->a = RAM(ent_x + m->x);

    // SBC #$10
    uint8_t sbc_borrow = 1 - m->c;
    m->c = (m->a >= 0x10 + sbc_borrow) ? 1 : 0;
    m->a = m->a - 0x10 - sbc_borrow;

    // CMP #$B8
    m->c = (m->a >= 0xB8) ? 1 : 0;
    if (m->c) {
        b0_e_d5cd(m);
        return;
    }

    // LDA #$1A
    m->a = 0x1A;

    // JSR $E094
    b0_e_e094(m);

    // LDA $0C
    m->a = RAM(ent_field_000c);

    // ROR A
    uint8_t ror_c = m->c;
    m->c = m->a & 1;
    m->a = (m->a >> 1) | (ror_c << 7);

    // LDA #$5A
    m->a = 0x5A;

    // ADC #$00
    uint16_t adc_sum = m->a + m->c;
    m->c = (adc_sum > 0xFF) ? 1 : 0;
    m->a = adc_sum & 0xFF;

    // JMP $A702
    b0_sub_a702(m);
    return;
}

/* handle_entity_hit (bank 0 $87A0-$88B7) */
void b0_handle_entity_hit(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = 0, z = 0, tmp;
    unsigned sum;
    uint8_t stk[16];
    int sp = 0;
    RAM(zp_cur_atk_id) = y;
    y = a;
    if (((0xBA + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8800 | ((0xBA + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x88BA + y));
    a &= 0x0F;
    RAM(zp_temp_91) = a;
    RAM(zp_temp_1b) = RAM(ent_speed + x);
    if (((0xBA + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8800 | ((0xBA + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x88BA + y));
    a &= 0xF0;
    if (a != 0)
        RAM(ent_speed + x) = a;
    if (((0xB9 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8800 | ((0xB9 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x88B9 + y));
    a &= 0xF0;
    if (a != 0) {
        a >>= 1;
        a >>= 1;
        a >>= 1;
        a >>= 1;
        if (a >= 0x09)
            a |= 0xF0;
        RAM(ent_vel_y + x) = a;
    }
    if (x < 0x02) {
        if (RAM(ent_is_boss + x) == 0)
            goto L_87E4;
        a = RAM(ent_move_dir + x);
        stk[sp++] = a;
        a = x;
        x = RAM(zp_cur_atk_id);
        RAM(ent_field_593 + x) = a;
        a = stk[--sp];
        goto L_87F9;
    }
L_87E4:
    if (RAM(ent_field_548 + x) != 0) {
        x = RAM(zp_cur_atk_id);
        goto L_87FC;
    }
    a = RAM(ent_flags_4a3 + x);
    a &= 0x40;
    a = (uint8_t)(a << 1);
    RAM(ent_move_dir + x) = a;
    x = RAM(zp_cur_atk_id);
L_87F9:
    RAM(ent_move_dir + x) = a;
L_87FC:
    if (((0xB8 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8800 | ((0xB8 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x88B8 + y));
    if (a != 0x02) {
        if (a == 0x01)
            a = RAM(zp_temp_1b);
        RAM(ent_speed + x) = a;
    }
    if (((0xB9 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8800 | ((0xB9 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x88B9 + y));
    a &= 0x0F;
    if (a >= 0x09)
        a |= 0xF0;
    RAM(ent_vel_y + x) = a;
    RAM(ent_field_4d0 + x) = 0x00;
    a = RAM(ent_hp + x);
    if (((0xBB + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8800 | ((0xBB + y) & 0xFF)));
    tmp = bus_read(m, (uint16_t)(0x88BB + y));
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(zp_temp_1b) = a;
    if (c) {
        a ^= RAM(ent_hp + x);
        if ((uint8_t)(a & 0xF0) == 0)
            goto L_8852;
        a = RAM(zp_temp_1b);
        a |= 0x0F;
        z = (a == 0);
        RAM(zp_temp_1b) = a;
        if (!z)
            goto L_8852;
    }
    RAM(ent_state_575 + x) = 0xC0;
    if (x < 0x02) {
        if (RAM(ent_is_boss + x) == 0)
            goto L_884C;
        RAM(ent_state_575 + x) = 0x81;
    }
L_884C:
    a = 0x00;
    z = (a == 0);
    RAM(zp_temp_1b) = a;
    if (z)
        goto L_885B;
L_8852:
    a = RAM(zp_temp_1b);
    a ^= RAM(ent_hp + x);
    if ((uint8_t)(a & 0x38) == 0)
        goto L_8861;
L_885B:
    if (x < 0x02)
        RAM(player_hit_cnt)++;
L_8861:
    RAM(ent_hp + x) = RAM(zp_temp_1b);
    tmp = 0x02;
    c = (x >= tmp);
    if (!c) {
        if (((0xBC + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8800 | ((0xBC + y) & 0xFF)));
        a = bus_read(m, (uint16_t)(0x88BC + y));
        tmp = 0xD6;
        c = (a >= tmp);
        z = (a == tmp);
        if (!z)
            goto L_888E;
        if (RAM(ent_is_boss + x) != 0) {
            x = RAM(player_1_input);
            a = RAM(ent_field_3c2 + x);
            x = RAM(zp_cur_atk_id);
            a ^= 0x1B;
            if (a != 0) {
                a = 0x00;
                RAM(ent_speed + x) = a;
            }
            RAM(ent_vel_y + x) = a;
        }
        RAM(ent_state_5bd + x) = 0x38;
    }
L_888E:
    if (RAM(ent_state_575 + x) != 0) {
        if (((0xBC + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8800 | ((0xBC + y) & 0xFF)));
        a = bus_read(m, (uint16_t)(0x88BC + y));
        tmp = 0x40;
        c = (a >= tmp);
        if (!c) {
            a = 0x78;
            tmp = 0x02;
            c = (x >= tmp);
            if (c)
                goto L_88A7;
            RAM(ent_vel_y + x) = 0x03;
            a = 0xD4;
        }
L_88A7:
        RAM(ent_field_548 + x) = a;
    } else {
        if (((0xBC + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8800 | ((0xBC + y) & 0xFF)));
        a = bus_read(m, (uint16_t)(0x88BC + y));
        RAM(ent_field_548 + x) = a;
    }
    y = RAM(zp_cur_atk_id);
    x = RAM(player_1_input);
    m->a = a; m->x = x; m->y = y; m->c = c;
}

/* sub_89ad (bank 0 $89AD-$89B3) */
void b0_far_call_bank5_floor_check(M6 *m)
{
    uint8_t x, y, z = 0, n = 0;
    x = 0x12;
    y = 0x05;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->z = z; m->n = n;
    far_call(m, y, x);
}

/* update_stage4_space_entity_flag_and_call_handler (bank 0 $89B4-$89D8) */
void b0_update_stage4_space_entity_flag_and_call_handler(M6 *m) {
    b0_sub_89ad(m);
    m->x = RAM(player_1_input);
    m->a = RAM(unknown_00cd);
    if (m->a == 0) return;
    
    m->y = 2;
    m->a = 0x30;
    b0_e_a7df(m);
    
    m->a = bus_read(m, 0xA86E + m->y);
    m->a ^= 0x80;
    RAM(unknown_05b3 + m->x) = m->a;
    
    m->a = 1;
    RAM(zp_temp_1b) = m->a;
    
    m->a = 8;
    b0_e_edaa(m);
    
    b0_sub_c7e7(m);
}

/* loc_89d9 (bank 0 $89D9-$8A21) */
void b0_check_stage_end_timer_and_player_pos(M6 *m) {
    RAM(tmp_84 + m->x)--;
    if (RAM(tmp_84 + m->x) != 0) return;

    m->a = RAM(ent_x + m->x);
    if (m->a == 0) {
        m->a = RAM(level_load_step);
        if (m->a == 4) {
            RAM(tmp_84 + m->x) = 0x20;
            m->a = 0x2A;
            b0_sub_fdd1(m);
            if (m->z) return;
        }
        goto call_a410;
    }

    if ((m->a & 0x80) == 0) {
        goto call_a410;
    }

    RAM(tmp_84 + m->x)++;
    m->x = 1;

    while (1) {
        m->a = RAM(ent_field_3c2 + m->x);
        if (m->a == 0) break;

        m->a = RAM(ent_x_hi + m->x);
        if (m->a != 3) return;

        m->a = RAM(ent_x + m->x);
        if (m->a < 0xD8) return;

        m->a = RAM(ent_state_575 + m->x) | RAM(ent_field_548 + m->x);
        if (m->a != 0) return;

        m->x--;
        if (m->x >= 128) break;
    }

    RAM(unknown_00da)--;

call_a410:
    b0_sub_a410(m);
    return;
}

/* sub_8a22 (bank 0 $8A22-$8A44) */
void b0_update_entity_facing_from_move_dir(M6 *m) {
    uint8_t a = RAM(ent_field_557 + m->x);
    a &= 0x7F;
    m->c = 1;
    a = a - 0x31;
    m->c = (a >= 0x20) ? 1 : 0;
    if (m->c == 0) {
        // bcc taken, skip to rts
    } else {
        uint8_t flags = RAM(ent_flags_4a3 + m->x);
        flags &= 0xBF;
        RAM(ent_flags_4a3 + m->x) = flags;
        
        a = RAM(ent_field_557 + m->x);
        uint16_t sum = (uint16_t)a + 0x2F + m->c;
        m->c = (sum > 0xFF);
        a = sum & 0xFF;
        
        m->c = a & 1;
        a >>= 1;
        
        a &= 0x40;
        a |= flags;
        RAM(ent_flags_4a3 + m->x) = a;
    }
    m->a = a;
}

/* sub_8aac (bank 0 $8AAC-$8B04) */
void b0_check_attack_z_hitbox_overlap(M6 *m)
{
    uint8_t a, x = m->x, y, c = m->c, z = 0, tmp;
    unsigned sum;
    y = RAM(unknown_00d1);
    if (((0x05 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8B00 | ((0x05 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x8B05 + y));
    tmp = RAM(ent_z + x);
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ent_stage_2_timer + 8) = a;
    a = RAM(ent_z_hi + x);
    tmp = 0x00;
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    RAM(unknown_00d3) = a;
    if (((0x41 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8B00 | ((0x41 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x8B41 + y));
    RAM(unknown_00d5) = a;
    if (((0x23 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8B00 | ((0x23 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x8B23 + y));
    RAM(ent_stage_2_timer + 10) = a;
    y = RAM(zp_cur_atk_id);
    a = RAM(ent_flags_4b2 + y);
    a &= 0x40;
    tmp = 0x40;
    c = (a >= tmp);
    a = 0x0E;
    if (!c) {
        if (y >= 0x02)
            goto L_8AE7;
        if (RAM(ent_player_state + y) == 0)
            goto L_8AE7;
        a = RAM(unknown_00d1);
        if (a >= 0x08)
            goto L_8AE7;
        a = 0x2C;
    }
    RAM(unknown_00d5) = a;
L_8AE7:
    a = RAM(ent_stage_2_timer + 8);
    tmp = RAM(ent_z + y);
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ent_stage_2_timer + 8) = a;
    a = RAM(unknown_00d3);
    tmp = RAM(ent_z_hi + y);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    a = (uint8_t)sum;
    z = (a == 0);
    if (z) {
        a = RAM(unknown_00d5);
        tmp = RAM(ent_stage_2_timer + 8);
        c = (a >= tmp);
        m->a = a; m->y = y; m->c = c;
        return;
    }
    tmp = 0xFF;
    c = (a >= tmp);
    z = (a == tmp);
    if (!z) {
        m->a = a; m->y = y; m->c = c;
        return;
    }
    a = RAM(ent_stage_2_timer + 8);
    tmp = RAM(ent_stage_2_timer + 10);
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    m->a = a; m->y = y; m->c = c;
}

/* update_attack_id_and_timer_bits (bank 0 $8B5F-$8BAF) */
void b0_update_attack_id_and_timer_bits(M6 *m)
{
    uint8_t a = m->a, x = m->x, y, c = 0, z = 0, n = 0, tmp;
    y = 0x0E;
    tmp = 0x02;
    c = (x >= tmp);
    RAM(ptr_26) = a;
    a = 0xFF;
    if (c) {
        y = 0x00;
        a = 0x01;
    }
    RAM(ent_field_94) = a;
    int iters = 0;
    do {
        iters++;
        RAM(zp_cur_atk_id) = y;
        if (RAM(ent_field_3c2 + y) != 0) {
            a = RAM(ent_player_action + y);
            a &= 0x40;
            if ((uint8_t)(a | RAM(ent_state_575 + y)) != 0)
                goto L_8B94;
            tmp = RAM(player_1_input);
            c = (y >= tmp);
            z = (y == tmp);
            if (z)
                goto L_8B94;
            a = RAM(ent_field_3c2 + y);
            y = a;
            if (((0xE0 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x9B00 | ((0xE0 + y) & 0xFF)));
            a = bus_read(m, (uint16_t)(0x9BE0 + y));
            a &= RAM(ptr_26);
            if (a == 0)
                goto L_8B94;
            y = RAM(zp_cur_atk_id);
            z = (y == 0);
            n = (y >> 7) & 1;
            m->a = a; m->y = y; m->c = c; m->z = z; m->n = n;
#ifdef BTDD_M15_API_H
            m15_delay_cycles(m, 25 + iters * 28);
#endif
            b0_loc_8bb3(m);
            return;
        }
L_8B94:
        y = RAM(zp_cur_atk_id);
        if ((RAM(ent_field_94) & 0x80) != 0) {
            if (x < 0x02) {
                if (y != 0x02)
                    goto L_8BA6;
                tmp = RAM(game_mode);
                c = (y >= tmp);
                z = (y == tmp);
                if (z)
                    goto L_8BAD;
            }
L_8BA6:
            y--;
            y--;
        }
        y++;
        tmp = 0x0F;
        c = (y >= tmp);
    } while (!c);
L_8BAD:
    a = 0x80;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->y = y; m->c = c; m->z = z; m->n = n;
#ifdef BTDD_M15_API_H
    m15_delay_cycles(m, 25 + iters * 28);
#endif
}

/* sub_8bb0 (bank 0 $8BB0-$8BB2) */
void b0_jump_next_attack_target_slot(M6 *m)
{
    b0_update_entity_speed_and_move_dir(m);
}

/* loc_8bb3 (bank 0 $8BB3-$8BD5) */
void b0_check_attack_flags_and_upgrade_hit_id(M6 *m)
{
    uint8_t a = m->a, c = m->c, z = 0, n = 0, tmp;
    RAM(ptr_26_hi) = a;
    a &= 0x04;
    if (a != 0) {
        m->a = a; m->c = c;
        b0_sub_8bb0(m);
        return;
    }
    a = RAM(ptr_26_hi);
    a &= 0x40;
    if (a == 0) {
        m->a = a;
        b0_check_entity_state_and_call_attack_handler(m);
        return;
    }
    a = RAM(unknown_00d1);
    if (a == 0x03) {
        m->a = a;
        b0_check_entity_state_and_call_attack_handler(m);
        return;
    }
    tmp = 0x08;
    c = (a >= tmp);
    if (!c) {
        m->a = a; m->c = c;
        b0_check_entity_flags_and_init_player_2(m);
        return;
    }
    RAM(unknown_00d1) = 0x0A;
    RAM(unknown_00d1)++;
    a = 0x03;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ptr_26_hi) = a;
    m->a = a; m->c = c; m->z = z; m->n = n;
    b0_e_8c49(m);
}

/* check_entity_flags_and_init_player_2 (bank 0 $8BD6-$8C0E) */
void b0_check_entity_flags_and_init_player_2(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    a = RAM(ent_flags_4b2 + y);
    a &= 0x08;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_8b94(m);
        return;
    }
    a = 0x10;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_calc_entity_vertical_distance_and_call_handler(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_8b94(m);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_sub_8aac(m);
    a = m->a; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    if (!c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_8b94(m);
        return;
    }
    a = 0x3A;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_calc_entity_xy_diff_and_check_lives(m);
    a = m->a; c = m->c; z = m->z; n = m->n; v = m->v;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_8b94(m);
        return;
    }
    a = RAM(ptr_21);
    a ^= RAM(ent_move_dir + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!n) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_8b94(m);
        return;
    }
    a = RAM(ptr_26_hi);
    if ((uint8_t)(a & 0x03) == 0) {
        a = RAM(ent_type + y);
        tmp = 0x2E;
        c = (a >= tmp);
        z = (a == tmp);
        if (z)
            goto L_8C0C;
        a = RAM(unknown_04fd + x);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_8bad(m);
            return;
        }
        m->a = a; m->x = x; m->y = y;
        b0_init_player_2_state_and_flags(m);
        return;
    }
L_8C0C:
    a = RAM(ent_flags_4b2 + y);
    m->a = a; m->x = x; m->y = y; m->v = v;
    b0_check_entity_attack_id_and_increment_timer(m);
}

/* check_entity_attack_id_and_increment_timer (bank 0 $8C0F-$8C34) */
void b0_check_entity_attack_id_and_increment_timer(M6 *m) {
    uint8_t val = RAM(unknown_0539 + m->x);

    // If bit 6 is set in A or the loaded value, clear A and exit
    if ((m->a & 0x40) || (val & 0x40)) {
        m->a = 0;
        return;
    }

    // Only process for player 0 or 1
    if (m->x >= 2) {
        m->a = 0;
        return;
    }

    val = RAM(unknown_04fd + m->x);

    // Certain values mean no action
    if (val == 0 || val == 0x42 || val == 0x13) {
        m->a = 0;
        return;
    }

    // If not the expected value, call helper and exit
    if (val != 0x1A) {
        b0_loc_8c3b(m);
        return;
    }

    // Increment tmp_29 by 0x11, store back, and clear A
    m->a = RAM(tmp_29) + 0x11;
    RAM(tmp_29) = m->a;
    m->a = 0;
}

/* sub_8c35 (bank 0 $8C35-$8C37) */
void b0_jmp_attack_hitbox_body_check(M6 *m) {
    b0_e_8c4e(m);
}

/* sub_8c38 (bank 0 $8C38-$8C3A) */
void b0_jmp_attack_scan_next_slot_a(M6 *m) {
    b0_e_8b94(m);
}

/* sub_8ce1 (bank 0 $8CE1-$8CE3) */
void b0_jmp_attack_scan_next_slot_b(M6 *m) {
    // Jump to the routine at $8B94
    b0_e_8b94(m);
    return;
}

/* loc_8ce4 (bank 0 $8CE4-$8CED) */
void b0_check_enemy_attack_range_fallback(M6 *m) {
    if (m->x < 2) {
        b0_sub_8cf6(m);
        return;
    }
    m->a = RAM(ptr_26_hi);
    if (m->a != 2) {
        b0_sub_8cf6(m);
        return;
    }
    b0_code_8cee(m);
}

/* loc_8cee (bank 0 $8CEE-$8CF5) */
void b0_check_defender_frame_27_for_hit(M6 *m)
{
    uint8_t a, y = m->y, c = 0, z = 0, n = 0, tmp;
    a = RAM(ent_sprite_frame + y);
    a >>= 1;
    tmp = 0x27;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (!z) {
        m->a = a; m->c = c; m->z = z; m->n = n;
        b0_e_8cfb(m);
        return;
    }
    m->a = a; m->c = c;
    b0_sub_8cf6(m);
}

/* init_player_2_state_and_flags (bank 0 $8D3C-$8D5A) */
void b0_init_player_2_state_and_flags(M6 *m) {
    uint8_t entity_idx = m->y;

    // Reset entity state and set default facing/direction flags
    RAM(ent_facing_dir_2 + entity_idx) = 0x60;
    RAM(ent_field_3c2 + entity_idx) = 0x04;
    RAM(ent_player_dir + entity_idx) = 0x02;
    RAM(ent_state + entity_idx) = 0x00;
    RAM(unknown_0476 + entity_idx) = 0x00;
    RAM(ent_field_50c + entity_idx) = 0x00;

    // Echo the entity index back to the caller via A and Y registers
    m->a = entity_idx;
    m->y = entity_idx;
}

/* calc_entity_xy_diff_and_check_lives (bank 0 $8D5B-$8D92) */
void b0_calc_entity_xy_diff_and_check_lives(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = 0, z = 0, tmp;
    unsigned sum;
    RAM(ptr_21_hi) = a;
    a = RAM(ent_x + x);
    tmp = RAM(ent_x + y);
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ptr_21) = a;
    a = RAM(ent_x_hi + x);
    tmp = RAM(ent_x_hi + y);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    a = (uint8_t)sum;
    z = (a == 0);
L_8D6C:
    RAM(unknown_0095) = a;
    if (z) {
        a = RAM(ptr_21_hi);
        tmp = RAM(ptr_21);
        c = (a >= tmp);
        z = (a == tmp);
        goto L_8D7F;
    }
    tmp = 0xFF;
    c = (a >= tmp);
    z = (a == tmp);
    if (!z)
        goto L_8D84;
L_8D7B:
    a = RAM(ptr_21);
    tmp = RAM(ptr_21_hi);
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    z = (a == 0);
L_8D7F:
    if (!c) {
        m->a = a; m->c = c; m->z = z;
        return;
    }
    a = 0x00;
    z = (a == 0);
    m->a = a; m->c = c; m->z = z;
    return;
L_8D84:
    a = RAM(level_load_step);
    tmp = 0x05;
    c = (a >= tmp);
    z = (a == tmp);
    if (!z) {
        m->a = a; m->c = c; m->z = z;
        return;
    }
    a = RAM(unknown_0095);
    a &= 0x01;
    z = (a == 0);
    if (z)
        goto L_8D6C;
    if (!z)
        goto L_8D7B;
    m->a = a; m->c = c; m->z = z;
}

/* calc_entity_vertical_distance_and_call_handler (bank 0 $8D93-$8DA6) */
void b0_calc_entity_vertical_distance_and_call_handler(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    RAM(ptr_21_hi) = a;
    a = RAM(ent_y + x);
    tmp = RAM(ent_y + y);
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ptr_21) = a;
    a = RAM(ent_y_hi + x);
    tmp = RAM(ent_y_hi + y);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8d6c(m);
}

/* calc_entity_z_diff_and_set_sign (bank 0 $8DA7-$8DD1) */
void b0_calc_entity_z_diff_and_set_sign(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = 0, z = 0, tmp;
    unsigned sum;
    RAM(ptr_21_hi) = a;
    a = RAM(ent_z + x);
    tmp = RAM(ent_z + y);
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ptr_21) = a;
    a = RAM(ent_z_hi + x);
    tmp = RAM(ent_z_hi + y);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    a = (uint8_t)sum;
    z = (a == 0);
    RAM(tmp_93) = a;
    RAM(unknown_0095) = a;
    if (z) {
        a = RAM(ptr_21_hi);
        tmp = RAM(ptr_21);
        c = (a >= tmp);
        z = (a == tmp);
    } else {
        tmp = 0xFF;
        c = (a >= tmp);
        z = (a == tmp);
        if (!z) {
            m->a = a; m->z = z;
            return;
        }
        a = RAM(ptr_21);
        tmp = RAM(ptr_21_hi);
        sum = (unsigned)a + tmp + c;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        z = (a == 0);
    }
    if (!c) {
        m->a = a; m->z = z;
        return;
    }
    a = 0x00;
    z = (a == 0);
    m->a = a; m->z = z;
}

/* sub_8e1f (bank 0 $8E1F-$8E1F) */
void b0_stage_clear_flag_noop_rts(M6 *m) {
    return; /* rts */
}

/* loc_8e20 (bank 0 $8E20-$8E23) */
void b0_check_player_y_threshold_94(M6 *m)
{
    uint8_t y = m->y, c = 0, z = 0, n = 0, tmp;
    tmp = 0x94;
    c = (y >= tmp);
    z = (y == tmp);
    n = (((uint8_t)(y - tmp)) >> 7) & 1;
    if (!z) {
        m->c = c;
        b0_sub_8ea3(m);
        return;
    }
    m->c = c; m->z = z; m->n = n;
    b0_branch_entity_vel_y_done_8ea0(m);
}

/* sub_8e26 (bank 0 $8E26-$8E2C) */
void b0_apply_vel_y_from_zp3f_slot2(M6 *m) {
    m->a = RAM(tmp_3f);
    m->z = (m->a == 0);
    m->n = (m->a & 0x80);
    
    m->x = 2;
    m->z = (m->x == 0);
    m->n = (m->x & 0x80);
    
    b0_e_8ec7(m);
}

/* update_entity_vel_y_from_joystick_and_y_diff (bank 0 $8E2D-$8EA2) */
void b0_update_entity_vel_y_from_joystick_and_y_diff(M6 *m)
{
    uint8_t a = m->a, x = m->x, y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    y = RAM(ent_is_boss + x);
    if (y != 0) {
        a = RAM(ent_timer_584 + x);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_8eab(m);
            return;
        }
        a = RAM(unknown_0539 + x);
        a &= 0x20;
        if (a != 0) {
            m->a = a; m->x = x; m->y = y; m->c = c;
            b0_sub_8e1f(m);
            return;
        }
        a = RAM((uint8_t)(joy_held + x));
        a &= 0x0C;
        RAM(zp_temp_1b) = a;
        a = RAM(ent_y + x);
        a = (uint8_t)(a - RAM(ent_z + x));
        tmp = RAM(camera_y_lo);
        sum = (unsigned)a - tmp;
        v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        a = (uint8_t)sum;
        y = a;
        a = RAM(zp_temp_1b);
        tmp = 0xE0;
        c = (y >= tmp);
        if (c) {
            RAM(ent_field_4d0 + x) = 0x00;
            a = 0x01;
            z = (a == 0);
            n = (a >> 7) & 1;
            RAM(ent_vel_y + x) = a;
            if (!z) {
                m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
                b0_e_8eab(m);
                return;
            }
        }
        tmp = 0x44;
        c = (y >= tmp);
        z = (y == tmp);
        n = (((uint8_t)(y - tmp)) >> 7) & 1;
        if (!c) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_8eab(m);
            return;
        }
        y = a;
        tmp = 0x08;
        c = (a >= tmp);
        z = (a == tmp);
        if (!z) {
            tmp = 0x04;
            c = (a >= tmp);
            z = (a == tmp);
            n = (((uint8_t)(a - tmp)) >> 7) & 1;
            if (z) {
                m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
                b0_e_8eab(m);
                return;
            }
            tmp = 0x00;
            c = (a >= tmp);
            z = (a == tmp);
            if (!z)
                goto L_8E7C;
        }
        if ((RAM(ent_vel_y + x) & 0x80) != 0) {
            if (((0x06 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8E00 | ((0x06 + y) & 0xFF)));
            a = bus_read(m, (uint16_t)(0x8E06 + y));
            z = (a == 0);
            n = (a >> 7) & 1;
            if (!z) {
                m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
                b0_e_8ec7(m);
                return;
            }
        }
L_8E7C:
        if (((0x05 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8E00 | ((0x05 + y) & 0xFF)));
        a = bus_read(m, (uint16_t)(0x8E05 + y));
        tmp = RAM(ent_facing_dir_2 + x);
        sum = (unsigned)a + tmp;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        RAM(ent_facing_dir_2 + x) = a;
        if (((0x03 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8E00 | ((0x03 + y) & 0xFF)));
        a = bus_read(m, (uint16_t)(0x8E03 + y));
        RAM(ent_vel_y + x) = a;
        if (((0x04 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8E00 | ((0x04 + y) & 0xFF)));
        a = bus_read(m, (uint16_t)(0x8E04 + y));
        RAM(ent_field_4d0 + x) = a;
        a = 0x00;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_8ec7(m);
        a = m->a; x = m->x; y = m->y; c = m->c;
        RAM(ent_vel_y + x)++;
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
    y = RAM(unknown_04fd + x);
    if (y != 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_loc_8e20(m);
        return;
    }
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_8eab(m);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c;
    b0_sub_8ea3(m);
}

/* sub_8ea3 (bank 0 $8EA3-$8F67) */
void b0_update_entity_gravity_and_z(M6 *m)
{
    uint8_t a, x = m->x, y, c = 0, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    uint8_t stk[16];
    int sp = 0;
    RAM(zp_temp_1b) = 0xB0;
    if (0xD8 == 0) {
        a = 0xD8;
        RAM(zp_temp_1b) = a;
        if (x >= 0x02)
            goto L_8EC7;
    }
    y = RAM(unknown_0539 + x);
    if ((y & 0x80) != 0)
        goto L_8EC9;
    if (y < 0x40)
        goto L_8EC9;
    a = 0xE8;
    if ((RAM(unknown_03bc + x) & 0x80) != 0)
        a = 0xF9;
L_8EC7:
    RAM(zp_temp_1b) = a;
L_8EC9:
    y = RAM(ent_field_3c2 + x);
    if (((0x85 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x9B00 | ((0x85 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x9B85 + y));
    a &= 0x0F;
    RAM(ptr_26) = a;
    RAM(ptr_a5 + 1) = RAM(ent_height + x);
    a = RAM(zp_temp_1b);
    tmp = 0x80;
    c = (a >= tmp);
    if (!c) {
        tmp = RAM(ent_field_4d0 + x);
        sum = (unsigned)a + tmp + c;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        RAM(ent_field_4d0 + x) = a;
        if (!c)
            goto L_8F0D;
        a = RAM(ent_vel_y + x);
        a ^= RAM(ptr_26);
        z = (a == 0);
        if (z)
            goto L_8F02;
        RAM(ent_vel_y + x)++;
        goto L_8F0A;
    }
    tmp = RAM(ent_field_4d0 + x);
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ent_field_4d0 + x) = a;
    if (c)
        goto L_8F0D;
    a = RAM(ptr_26);
    tmp = RAM(ent_vel_y + x);
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    z = (a == 0);
    if (!z)
        goto L_8F07;
L_8F02:
    RAM(ent_field_4d0 + x) = a;
    if (z)
        goto L_8F0D;
L_8F07:
    RAM(ent_vel_y + x)--;
L_8F0A:
    a = RAM(ent_field_4d0 + x);
L_8F0D:
    tmp = RAM(ent_field_467 + x);
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ent_field_467 + x) = a;
    a = RAM(ent_vel_y + x);
    RAM(zp_temp_1b) = a;
    tmp = RAM(ent_z + x);
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ent_z + x) = a;
    stk[sp++] = (uint8_t)(0x30 | (c ? 1 : 0) | (z ? 2 : 0) | (v ? 0x40 : 0) | (n ? 0x80 : 0));
    a = 0x80;
    tmp = RAM(zp_temp_1b);
    c = (a >= tmp);
    a = 0x00;
    tmp = 0x00;
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    a = (uint8_t)sum;
    tmp = stk[--sp];
    c = tmp & 1;
    tmp = RAM(ent_z_hi + x);
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    n = (a >> 7) & 1;
    RAM(ent_z_hi + x) = a;
    if (!n) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
    if (a == 0xFF) {
        a = 0xA0;
        tmp = RAM(ent_z + x);
        c = (a >= tmp);
        if (!c) {
            m->a = a; m->x = x; m->y = y; m->c = c;
            return;
        }
    }
    a = RAM(ent_state_575 + x);
    a &= 0x80;
    tmp = 0x02;
    c = (x >= tmp);
    if (!c)
        a |= RAM(ent_stage_2_timer + 13);
    if ((uint8_t)(a | RAM(unknown_00da)) == 0) {
        RAM(ent_state_575 + x) = 0xD0;
        RAM(ent_hp + x) = 0x00;
        tmp = 0x02;
        c = (x >= tmp);
        if (c)
            goto L_8F62;
        RAM(player_hit_cnt)++;
        RAM(ent_field_0098) = x;
        m->y = y; m->c = c; m->v = v;
        b0_sub_9d6a(m);
        y = m->y; c = m->c;
        x = RAM(ent_field_0098);
    }
L_8F62:
    a = 0x00;
    RAM(ent_field_548 + x) = a;
    m->a = a; m->x = x; m->y = y; m->c = c;
}

/* sub_8f6a (bank 0 $8F6A-$9039) */
static void set_zn(M6 *m, uint8_t v)
{
    m->z = (v == 0);
    m->n = (v & 0x80) ? 1 : 0;
}

static uint8_t rom_read_abs_y(M6 *m, uint16_t base, uint8_t y)
{
    uint16_t addr = (uint16_t)(base + y);
    if ((addr ^ base) & 0x100)
        bus_read(m, (uint16_t)(addr ^ 0x100));
    return bus_read(m, addr);
}

static uint8_t add8(uint8_t a, uint8_t b, uint8_t carry, uint8_t *out_carry)
{
    uint16_t s = (uint16_t)a + b + carry;
    *out_carry = (uint8_t)(s >> 8);
    return (uint8_t)s;
}

static uint8_t sub8(uint8_t a, uint8_t b, uint8_t carry, uint8_t *out_carry)
{
    uint16_t d = (uint16_t)a - b - (uint16_t)(1 - carry);
    *out_carry = (d >> 8) == 0 ? 1 : 0;
    return (uint8_t)d;
}

void b0_apply_entity_speed_and_direction(M6 *m)
{
    uint8_t x = m->x;

    uint8_t speed = (uint8_t)(RAM(ent_speed + x) & 0xF0);
    if (speed == 0) {
        m->a = 0;
        set_zn(m, 0);
        b0_e_8f67(m);
        return;
    }

    RAM(zp_temp_1b) = speed;

    uint8_t dir = RAM(ent_move_dir + x);
    uint8_t tmp1d = (uint8_t)((dir >> 2) & 0x0F);
    RAM(tmp_1d) = tmp1d;

    uint8_t table1;
    if (tmp1d != 0) {
        uint8_t idx = (uint8_t)(tmp1d | speed);
        m->y = idx;
        table1 = rom_read_abs_y(m, 0x9056, idx);
        m->a = table1;
        set_zn(m, table1);
    } else {
        table1 = 0;
        m->a = 0;
        m->y = 0;
        set_zn(m, 0);
    }

    m->y = table1;
    set_zn(m, table1);

    uint8_t cur_atk = (uint8_t)(table1 & 0x07);
    RAM(zp_cur_atk_id) = cur_atk;
    m->a = cur_atk;
    set_zn(m, cur_atk);

    uint8_t tmp29 = (uint8_t)(table1 & 0xF8);
    RAM(tmp_29) = tmp29;
    m->a = tmp29;
    set_zn(m, tmp29);

    uint8_t idx2 = (uint8_t)((tmp1d ^ 0x0F) | speed);
    m->y = idx2;
    uint8_t table2 = rom_read_abs_y(m, 0x9057, idx2);
    m->a = table2;
    set_zn(m, table2);

    m->y = table2;
    set_zn(m, table2);

    uint8_t ptr21 = (uint8_t)(table2 & 0x07);
    RAM(ptr_21) = ptr21;
    m->a = ptr21;
    set_zn(m, ptr21);

    uint8_t ptr21_hi = (uint8_t)(table2 & 0xF8);
    RAM(ptr_21_hi) = ptr21_hi;
    m->a = ptr21_hi;
    set_zn(m, ptr21_hi);

    uint8_t dirmask = (uint8_t)(dir & 0xC0);
    m->a = dirmask;
    set_zn(m, dirmask);

    if (dirmask == 0x00) {
        uint8_t carry;
        uint8_t res;

        carry = 0;
        res = add8(RAM(ent_x_frac + x), ptr21_hi, carry, &carry);
        RAM(ent_x_frac + x) = res;
        res = add8(RAM(ent_x + x), ptr21, carry, &carry);
        RAM(ent_x + x) = res;
        if (carry)
            RAM(ent_x_hi + x) = (uint8_t)(RAM(ent_x_hi + x) + 1);

        carry = 1;
        res = sub8(RAM(ent_y_frac + x), tmp29, carry, &carry);
        RAM(ent_y_frac + x) = res;
        res = sub8(RAM(ent_y + x), cur_atk, carry, &carry);
        RAM(ent_y + x) = res;
        if (!carry)
            RAM(ent_y_hi + x) = (uint8_t)(RAM(ent_y_hi + x) - 1);

        m->a = res;
        m->c = carry;
        set_zn(m, res);
        return;
    }

    if (dirmask == 0xC0) {
        uint8_t carry;
        uint8_t res;

        carry = 0;
        res = add8(RAM(ent_x_frac + x), tmp29, carry, &carry);
        RAM(ent_x_frac + x) = res;
        res = add8(RAM(ent_x + x), cur_atk, carry, &carry);
        RAM(ent_x + x) = res;
        if (carry)
            RAM(ent_x_hi + x) = (uint8_t)(RAM(ent_x_hi + x) + 1);

        carry = 0;
        res = add8(RAM(ent_y_frac + x), ptr21_hi, carry, &carry);
        RAM(ent_y_frac + x) = res;
        res = add8(RAM(ent_y + x), ptr21, carry, &carry);
        RAM(ent_y + x) = res;
        if (carry)
            RAM(ent_y_hi + x) = (uint8_t)(RAM(ent_y_hi + x) + 1);

        m->a = res;
        m->c = carry;
        set_zn(m, res);
        return;
    }

    if (dirmask == 0x80) {
        uint8_t carry;
        uint8_t res;

        carry = 1;
        res = sub8(RAM(ent_x_frac + x), ptr21_hi, carry, &carry);
        RAM(ent_x_frac + x) = res;
        res = sub8(RAM(ent_x + x), ptr21, carry, &carry);
        RAM(ent_x + x) = res;
        if (!carry)
            RAM(ent_x_hi + x) = (uint8_t)(RAM(ent_x_hi + x) - 1);

        carry = 0;
        res = add8(RAM(ent_y_frac + x), tmp29, carry, &carry);
        RAM(ent_y_frac + x) = res;
        res = add8(RAM(ent_y + x), cur_atk, carry, &carry);
        RAM(ent_y + x) = res;
        if (carry)
            RAM(ent_y_hi + x) = (uint8_t)(RAM(ent_y_hi + x) + 1);

        m->a = res;
        m->c = carry;
        set_zn(m, res);
        return;
    }

    m->c = 0;
    b0_loc_903a(m);
}

/* update_entity_position_and_decrement_timers (bank 0 $903A-$9066) */
void b0_update_entity_position_and_decrement_timers(M6 *m)
{
    uint8_t a, x = m->x, c = 0, tmp;
    unsigned sum;
    a = RAM(ent_x_frac + x);
    tmp = RAM(tmp_29);
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ent_x_frac + x) = a;
    a = RAM(ent_x + x);
    tmp = RAM(zp_cur_atk_id);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ent_x + x) = a;
    if (!c) {
        RAM(ent_x_hi + x)--;
        c = 1;
    }
    a = RAM(ent_y_frac + x);
    tmp = RAM(ptr_21_hi);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ent_y_frac + x) = a;
    a = RAM(ent_y + x);
    tmp = RAM(ptr_21);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ent_y + x) = a;
    if (c) {
        m->a = a; m->c = c;
        return;
    }
    RAM(ent_y_hi + x)--;
    m->a = a; m->c = c;
}

/* update_entity_z_and_decrement_state (bank 0 $91A9-$91B9) */
void b0_update_entity_z_and_decrement_state(M6 *m) {
    // Increment the entity's low timer byte
    uint8_t timer_lo = RAM(ent_z + m->x) + 1;
    RAM(ent_z + m->x) = timer_lo;

    // If the low byte wrapped around, increment the high timer byte
    if (timer_lo == 0) {
        RAM(ent_z_hi + m->x) = RAM(ent_z_hi + m->x) + 1;
    }

    // Decrement the entity's state counter
    uint8_t state = RAM(ent_state + m->x) - 1;
    RAM(ent_state + m->x) = state;
    m->z = (state == 0);
    m->n = (state >> 7) & 1;

    // If the state counter reached zero, trigger the state change routine
    if (state == 0) {
        b0_sub_ee43(m);
        return;
    }
}

/* loc_91ba (bank 0 $91BA-$91C5) */
void b0_check_entity_offscreen_or_adjust_z(M6 *m) {
    m->a = RAM(ent_flags_4a3 + m->x);
    if (m->a & 0x80) {
        b0_e_91b7(m);
        return;
    }
    b0_sub_f0da(m);
    m->a = 0;
    b0_sub_91a9(m);
}

/* check_level_load_step_and_set_entity_flag (bank 0 $926C-$927F) */
void b0_check_level_load_step_and_set_entity_flag(M6 *m)
{
    uint8_t a, x = m->x, c = 0, z = 0, tmp;
    a = RAM(level_load_step);
    tmp = 0x03;
    c = (a >= tmp);
    z = (a == tmp);
    if (!z) {
        m->a = a; m->c = c;
        return;
    }
    a = RAM(ent_y_hi + x);
    if (a != 0) {
        m->a = a; m->c = c;
        return;
    }
    a = RAM(ent_flags_4a3 + x);
    a |= 0x20;
    RAM(ent_flags_4a3 + x) = a;
    m->a = a; m->c = c;
}

/* update_stage1_ship_entity_z_and_vel_y (bank 0 $9280-$92D2) */
void b0_update_stage1_ship_entity_z_and_vel_y(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    m->x = x; m->c = c;
    b0_check_level_load_step_and_set_entity_flag(m);
    c = m->c;
    if ((RAM(ent_state_575 + x) & 0x80) != 0) {
        RAM(ent_field_5a2 + x)++;
        a = RAM(ent_field_5a2 + x);
        tmp = 0x55;
        sum = (unsigned)a - tmp;
        v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        a = (uint8_t)sum;
        tmp = 0x60;
        c = (a >= tmp);
        if (!c)
            goto L_929B;
        a = 0x00;
        RAM(ent_flags_4b2 + x) = a;
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
L_929B:
    a = 0xB0;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8ec7(m);
    x = m->x; y = m->y; c = m->c;
    a = RAM(ent_state_575 + x);
    if ((a & 0x80) != 0) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
    a = RAM(ent_z_hi + x);
    if (a != 0) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
    a = RAM(ent_player_dir + x);
    a = (uint8_t)(a - 0x1A);
    tmp = RAM(ent_z + x);
    c = (a >= tmp);
    if (!c) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
    RAM(ent_z + x) = a;
    RAM(ent_field_5a2 + x) = 0x30;
    a = RAM(ent_vel_y + x);
    if ((a & 0x80) == 0) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
    tmp = 0x02;
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    a = 0xFE;
    if (!c)
        a = 0x01;
    RAM(ent_vel_y + x) = a;
    a = 0x80;
    RAM(ent_field_4d0 + x) = a;
    m->a = a; m->x = x; m->y = y; m->c = c;
}

/* sub_92de (bank 0 $92DE-$937D) */
void b0_update_player_riding_platform_or_vehicle(M6 *m)
{
    uint8_t a, x = m->x, y, c = 0, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(ent_player_action + x);
    a &= 0x1F;
    y = a;
    y--;
    a = RAM(ent_field_3c2 + y);
    tmp = 0x34;
    c = (a >= tmp);
    z = (a == tmp);
    if (!z) {
        tmp = 0x1D;
        c = (a >= tmp);
        z = (a == tmp);
        if (!z)
            goto L_9367;
    }
    if (RAM(ent_field_5a2 + x) == 0)
        RAM(unknown_00cf) = 0x18;
    a = 0x04;
    RAM(ent_field_5a2 + x) = a;
    RAM(ent_player_dir + y) = a;
    a = RAM((uint8_t)(joy_held + x));
    if ((uint8_t)(a & 0x04) != 0) {
        RAM(ent_vel_y + x) = 0xFE;
        a = 0x00;
        RAM(ent_player_action + x) = a;
        RAM(ent_speed + x) = a;
    }
    a = RAM(level_load_step);
    a ^= 0x09;
    if (a == 0) {
        RAM(ent_flags_4a3 + x) = a;
        a = RAM(ent_z + y);
        tmp = 0x04;
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum < 0x100);
        a = (uint8_t)sum;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_efb6(m);
        a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; v = m->v;
        if (!z)
            goto L_9345;
    }
    a = RAM(ent_z + y);
    tmp = 0x1E;
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_efb6(m);
    x = m->x; y = m->y;
    a = RAM(ent_flags_4a3 + y);
    a ^= 0x40;
    a &= 0x40;
    RAM(tmp_87) = a;
    a = RAM(ent_sprite_frame + y);
    tmp = 0x40;
    sum = (unsigned)a - tmp;
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    a = (uint8_t)(a << 1);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    y = RAM(tmp_87);
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_move_ent_x_by_a_dir_y(m);
    a = m->a; y = m->y; c = m->c; v = m->v;
L_9345:
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_89ad(m);
    x = m->x; y = m->y; v = m->v;
    m->x = x; m->y = y; m->v = v;
    b0_update_entity_speed_from_x_diff_and_level_load(m);
    x = m->x; y = m->y; v = m->v;
    if (RAM(unknown_04fd + x) == 0) {
        a = RAM((uint8_t)(joy_pressed + x));
        a &= 0x40;
        if (a == 0) {
            m->a = a; m->x = x; m->y = y;
            b0_sub_b962(m);
            return;
        }
        a = RAM(ent_player_state + x);
        c = (a >> 7) & 1;
        a = (uint8_t)(a << 1);
        tmp = 0x29;
        sum = (unsigned)a + tmp + c;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        a = (uint8_t)sum;
        m->a = a; m->x = x;
        b0_clear_entity_flag_bit5_and_reset_fields(m);
    }
    a = 0x01;
    m->a = a; m->x = x; m->y = y; m->v = v;
    b0_step_entity_anim_script(m);
    return;
L_9367:
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_937e(m);
    x = m->x; v = m->v;
    y = RAM(ent_player_state + x);
    a = RAM(tmp_00);
    tmp = 0x33;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        a = bus_read(m, (uint16_t)(0x92DC + y));
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_ba3f(m);
            return;
        }
    }
    a = bus_read(m, (uint16_t)(0x92D8 + y));
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_ba3f(m);
}

/* sub_937e (bank 0 $937E-$9388) */
void b0_apply_jump_impulse_fe_and_move(M6 *m) {
    m->a = 0xFE;
    b0_sub_ee2d(m);
    b0_sub_8f6a(m);
    b0_sub_938a(m);
}

/* sub_9389 (bank 0 $9389-$9389) */
void b0_entity_z_action_noop_rts(M6 *m) {
    // $9389: rts
}

/* update_entity_z_and_flags_from_action (bank 0 $938A-$93D8) */
void b0_update_entity_z_and_flags_from_action(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = 0xB0;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8ec7(m);
    x = m->x; y = m->y; v = m->v;
    a = RAM(ent_player_action + x);
    if (a == 0) {
        m->a = a; m->x = x; m->y = y;
        b0_sub_9389(m);
        return;
    }
    a &= 0x1F;
    y = a;
    y--;
    a = RAM(ent_field_3c2 + y);
    RAM(tmp_00) = a;
    tmp = 0x33;
    c = (a >= tmp);
    z = (a == tmp);
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_loc_93d9(m);
        return;
    }
    a = RAM(ent_z + y);
    tmp = 0x0C;
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    RAM(ent_z + x) = a;
    tmp = 0x40;
    sum = (unsigned)a - tmp;
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ent_height + x) = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_efb9(m);
    a = RAM(ent_flags_4a3 + y);
    a &= 0x40;
    RAM(ent_flags_4a3 + x) = a;
    x = 0x10;
    a = RAM(ent_sprite_frame + y);
    tmp = 0x85;
    c = (a >= tmp);
    z = (a == tmp);
    if (z)
        x = 0x0C;
    a = RAM(ent_flags_4a3 + y);
    a &= 0x40;
    y = a;
    z = (y == 0);
    if (!z) {
        a = x;
        a ^= 0xFF;
        x = a;
        y = 0xFF;
    }
    a = x;
    x = RAM(player_1_input);
    z = (x == 0);
    n = (x >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_c110(m);
}

/* loc_93d9 (bank 0 $93D9-$941C) */
void b0_calc_mounted_entity_z_offset_from_frame(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    RAM(ent_height + x) = 0x00;
    a = RAM(ent_vel_y + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!n) {
        m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_efc5(m);
        return;
    }
    m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_efb9(m);
    a = RAM(ent_player_action + y);
    tmp = 0x01;
    c = (a >= tmp);
    a = 0x0A;
    if (c) {
        m->a = a; m->c = c;
        b0_set_ent_z_from_slot_y_plus_a(m);
        return;
    }
    tmp = 0x02;
    c = (y >= tmp);
    if (!c) {
        a = 0x02;
        tmp = RAM(unknown_05f0 + y);
        c = (a >= tmp);
    }
    a = 0x00;
    if (!c)
        a = 0x8B;
    RAM(zp_temp_1b) = a;
    a = (uint8_t)(a + RAM(ent_sprite_frame + y));
    tmp = 0x11;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        a = 0x22;
        if (a != 0)
            goto L_9417;
    }
    tmp = 0x10;
    c = (a >= tmp);
    a = 0x21;
    if (!c)
        a = 0x1C;
L_9417:
    tmp = RAM(zp_temp_1b);
    sum = ((unsigned)tmp << 1) | c;
    c = (tmp >> 7) & 1;
    tmp = (uint8_t)sum;
    RAM(zp_temp_1b) = tmp;
    if (!c) {
        m->a = a; m->c = c;
        b0_set_ent_z_from_slot_y_plus_a(m);
        return;
    }
    tmp = 0x05;
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    m->a = a; m->c = c;
    b0_set_ent_z_from_slot_y_plus_a(m);
}

/* set_ent_z_from_slot_y_plus_a (bank 0 $941D-$942B) */
void b0_set_ent_z_from_slot_y_plus_a(M6 *m) {
    // Add carry to A and the low byte of the source enemy's Z coordinate.
    uint8_t low = RAM(ent_z + m->y);
    uint16_t sum = m->a + low + m->c;
    m->a = sum & 0xFF;
    uint8_t carry = (sum > 0xFF);
    RAM(ent_z + m->x) = m->a;

    // Add the carry to the high byte of the source enemy's Z coordinate.
    uint8_t high = RAM(ent_z_hi + m->y);
    sum = high + carry;
    m->a = sum & 0xFF;
    RAM(ent_z_hi + m->x) = m->a;
}

/* calc_entity_state_index_and_handle_collision (bank 0 $942C-$944C) */
void b0_calc_entity_state_index_and_handle_collision(M6 *m) {
    uint8_t x = m->x;

    // Add facing direction to field_593, store result if no carry
    uint8_t facing = RAM(ent_facing_dir + x);
    uint8_t field_593 = RAM(ent_field_593 + x);
    uint16_t sum = (uint16_t)facing + field_593;
    m->a = sum & 0xFF;
    if (sum <= 0xFF) {
        RAM(ent_field_593 + x) = m->a;
    }

    // Add player direction to state, compare with facing_dir_2
    uint8_t player_dir = RAM(ent_player_dir + x);
    uint8_t state = RAM(ent_state + x);
    sum = (uint16_t)player_dir + state;
    m->a = sum & 0xFF;

    uint8_t facing_dir_2 = RAM(ent_facing_dir_2 + x);
    if (m->a >= facing_dir_2) {
        b0_sub_ee43(m);
        return;
    } else {
        RAM(ent_state + x) = m->a;
        b0_sub_a702(m);
        return;
    }
}

/* get_entity_flag_from_game_timer_bit (bank 0 $944D-$945E) */
void b0_get_entity_flag_from_game_timer_bit(M6 *m) {
    // Pick an index (0 or 1) from the least significant bit of the game timer.
    uint8_t y = RAM(game_timer) & 1;
    uint8_t a = RAM(ent_field_3c2 + y);

    // If the chosen field is empty, switch to the other index.
    if (a == 0) {
        y ^= 1;
        a = RAM(ent_field_3c2 + y);
    }

    // Return the selected field value and index.
    m->a = a;
    m->x = m->x;
    m->y = y;
    m->c = m->c;
    m->z = (a == 0);
}

/* init_stage2_ship_entity_attack_timer (bank 0 $945F-$9467) */
void b0_init_stage2_ship_entity_attack_timer(M6 *m) {
    // Initialize the title screen stage variable
    m->a = 0xFC;
    RAM(unknown_00df) = m->a;

    // Execute the first helper routine
    b0_e_ef82(m);

    // Prepare the accumulator for the tail-jump routine and return
    m->a = 0x66;
    b0_sub_9468(m);
    return;
}

/* sub_9468 (bank 0 $9468-$946F) */
void b0_play_sfx_ch3_preserve_x(M6 *m)
{
    uint8_t a = m->a, x, y = m->y, c = m->c, z = 0, v = m->v;
    x = 0x15;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_84c0(m);
    a = m->a; y = m->y; c = m->c;
    x = RAM(cur_ent_slot);
    z = (x == 0);
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z;
}

/* load_player_action_data_and_decrement_timer (bank 0 $9470-$9490) */
void b0_load_player_action_data_and_decrement_timer(M6 *m)
{
    uint8_t a = m->a, x = m->x;
    RAM(tmp_3f) = a;
    if (x < 0x01) {
        far_call(m, 3, 0x0C);
    } else {
        far_call(m, 3, 0x0F);
    }
    m->x = RAM(player_1_input);
    m->z = (m->x == 0);
    m->n = (m->x >> 7) & 1;
}

/* spawn_type50_entities_on_timer (bank 0 $9638-$96EF) */
void b0_spawn_type50_entities_on_timer(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(camera_x_hi);
    tmp = 0x59;
    c = (a >= tmp);
    if (!c) {
        a = RAM(ent_x + x);
        if (a == 0)
            goto L_9673;
        a = RAM(level_load_step);
        tmp = 0x06;
        c = (a >= tmp);
        z = (a == tmp);
        if (z) {
            if (RAM(ent_sprite_frame + x) == 0) {
                RAM(ent_sprite_frame + x) = 0x0B;
                m->c = c; m->v = v;
                b0_sub_8624(m);
                v = m->v;
                RAM(ent_timer_584 + x) = 0x60;
            }
            a = RAM(game_timer);
            a &= 0x07;
            if (a != 0) {
                m->a = a; m->x = x; m->y = y;
                return;
            }
            a = 0x50;
            z = (a == 0);
            m->a = a; m->x = x; m->y = y; m->z = z; m->v = v;
            b0_check_entity_data_block_for_zero(m);
            a = m->a; x = m->x; y = m->y; z = m->z; v = m->v;
            if (z) {
                m->a = a; m->x = x; m->y = y;
                return;
            }
        }
        tmp = (uint8_t)(RAM(ent_timer_584 + x) - 1);
        RAM(ent_timer_584 + x) = tmp;
        z = (tmp == 0);
        if (z)
            goto L_967B;
        m->a = a; m->x = x; m->y = y;
        return;
    }
    m->a = a; m->y = y; m->c = c; m->v = v;
    b0_increment_stage_timer_and_wrap(m);
    a = m->a; y = m->y; c = m->c; v = m->v;
    x = RAM(player_1_input);
L_9673:
    tmp = (uint8_t)(RAM(ent_hp + x) - 1);
    RAM(ent_hp + x) = tmp;
    z = (tmp == 0);
    if (!z) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_increment_entity_collision_buffer(m);
    return;
L_967B:
    c = 0;
    a = 0x6E;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_9472(m);
    x = m->x;
    RAM(ent_timer_584 + x) = 0x38;
    a = RAM(ent_counter_4df + x);
    RAM(tmp_1d) = a;
    tmp = 0x01;
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    a &= 0x07;
    RAM(ent_counter_4df + x) = a;
    m->x = x; m->c = c;
    b0_scan_entity_flags(m);
    x = m->x; c = m->c;
    y = RAM(player_1_input);
    a = y;
    RAM(ent_field_593 + x) = a;
    a = 0x80;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_efaa(m);
    a = 0x50;
    RAM(ent_field_3c2 + x) = a;
    m->a = a; m->c = c;
    b0_sub_8624(m);
    a = m->a;
    a &= 0x1F;
    RAM(zp_temp_1b) = a;
    a = (uint8_t)(a << 1);
    a = (uint8_t)(a << 1);
    y = RAM(level_load_step);
    tmp = 0x06;
    c = (y >= tmp);
    z = (y == tmp);
    if (!z) {
        RAM(ent_speed + x) = a;
        a = RAM(zp_temp_1b);
        tmp = 0xA4;
        sum = (unsigned)a + tmp + c;
        a = (uint8_t)sum;
        RAM(ent_y + x) = a;
        RAM(ent_z + x) = 0x48;
        RAM(ent_height + x) = 0x08;
        a = 0xFF;
        m->a = a; m->x = x;
        b0_set_ent_x_from_camera_plus_a(m);
        a = m->a;
        x = RAM(player_1_input);
        RAM(ent_x + x)--;
        m->a = a; m->x = x; m->y = y;
        return;
    }
    tmp = 0x60;
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    RAM(ent_speed + x) = a;
    RAM(ent_vel_y + x) = 0x03;
    y = RAM(tmp_1d);
    if (((0xF0 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x9600 | ((0xF0 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x96F0 + y));
    RAM(ent_timer_584 + x) = a;
    x = RAM(player_1_input);
    tmp = (uint8_t)(RAM(ent_hp + x) - 1);
    RAM(ent_hp + x) = tmp;
    z = (tmp == 0);
    if (!z) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    m->a = a; m->x = x; m->y = y;
    b0_clear_entity_collision_buffer(m);
}

/* update_stage3_shaft_z_threshold (bank 0 $96F8-$9717) */
void b0_update_stage3_shaft_z_threshold(M6 *m) {
    b0_sub_a5b0(m);
    
    m->a = RAM(camera_x_hi);
    m->z = (m->a == 0x0D);
    m->n = ((m->a - 0x0D) & 0x80) ? 1 : 0;
    if (m->z) goto L9706;
    
    m->a = RAM(ent_state_575 + m->x);
    m->n = (m->a & 0x80) ? 1 : 0;
    if (m->n) goto L970A;
    
L9706:
    m->a = 0x1E;
    m->n = (m->a & 0x80) ? 1 : 0;
    m->z = (m->a == 0);
    RAM(scroll_gate) = m->a;
    
L970A:
    m->a = RAM(ent_z_hi + m->x);
    m->n = (m->a & 0x80) ? 1 : 0;
    m->z = (m->a == 0);
    
    m->z = (m->a == 0x3B);
    m->n = ((m->a - 0x3B) & 0x80) ? 1 : 0;
    if (m->z) goto L9715;
    
    m->z = (m->a == 0x36);
    m->n = ((m->a - 0x36) & 0x80) ? 1 : 0;
    if (!m->z) { b0_sub_9726(m); return; }
    
L9715:
    b0_sub_a410(m);
}

/* sub_9718 (bank 0 $9718-$9725) */
void b0_arm_entity_5a2_and_flag_4b2_bit5(M6 *m) {
    // Set the facing direction for the current entity to 0x10
    RAM(ent_facing_dir + m->x) = 0x10;

    // Set the 0x20 bit in the entity's temporary state byte
    uint8_t state = RAM(tmp_b2 + m->x);
    state |= 0x20;
    RAM(tmp_b2 + m->x) = state;
}

/* process_entity_movement (bank 0 $9726-$97A2) */
void b0_process_entity_movement(M6 *m) {
    b0_sub_9718(m);

    m->a = RAM(tmp_84 + m->x);
    m->z = (m->a == 0);
    m->n = (m->a >> 7) & 1;
    if (m->z) goto L9737;

    RAM(ent_speed + m->x) = m->a;
    b0_sub_ccfc(m);
    goto L9796;

L9737:
    m->a = RAM(ent_player_action + m->x);
    m->z = (m->a == 0);
    m->n = (m->a >> 7) & 1;
    if (m->z) goto L9742;

    b0_sub_bf3b(m);
    b0_loc_bdb3(m); return;

L9742:
    m->a = RAM(ent_field_548 + m->x);
    m->z = (m->a == 0);
    m->n = (m->a >> 7) & 1;
    if (m->z) goto L9764;

    // cmp #$20
    m->c = (m->a >= 0x20);
    m->z = (m->a == 0x20);
    m->n = (m->a - 0x20) & 0x80;
    if (m->c) goto L974E;

    b0_e_9d54(m);

L974E:
    m->a = 0xFC;
    m->z = 0;
    m->n = 1;

    m->y = RAM(ent_state_575 + m->x);
    m->z = (m->y == 0);
    m->n = (m->y >> 7) & 1;
    if (m->n) goto L9757;

    m->a = 0xFB;
    m->z = 0;
    m->n = 1;

L9757:
    b0_e_a431(m);

    m->y = RAM(tmp_00);
    m->z = (m->y == 0);
    m->n = (m->y >> 7) & 1;

    m->a = bus_read(m, 0x97F0 + m->y);
    m->z = (m->a == 0);
    m->n = (m->a >> 7) & 1;

    m->y = RAM(ent_field_548 + m->x);
    m->z = (m->y == 0);
    m->n = (m->y >> 7) & 1;
    if (!m->z) goto L97A0;

L9764:
    m->a = RAM(ent_state_575 + m->x);
    m->z = (m->a == 0);
    m->n = (m->a >> 7) & 1;
    if (!m->n) goto L9771;

    m->a = 0xF1;
    m->z = 0;
    m->n = 1;

    b0_sub_a702(m);
    b0_loc_a3f8(m); return;

L9771:
    m->a = RAM(unknown_04fd + m->x);
    m->z = (m->a == 0);
    m->n = (m->a >> 7) & 1;
    if (m->z) goto L977C;

    b0_sub_a473(m);
    b0_sub_f0f7(m); return;

L977C:
    b0_sub_a492(m);

    m->a = RAM(unknown_00cd);
    m->z = (m->a == 0);
    m->n = (m->a >> 7) & 1;

    // cmp #$03
    m->c = (m->a >= 0x03);
    m->z = (m->a == 0x03);
    m->n = (m->a - 0x03) & 0x80;
    if (!m->c) goto L978E;

    // cmp #$06
    m->c = (m->a >= 0x06);
    m->z = (m->a == 0x06);
    m->n = (m->a - 0x06) & 0x80;
    if (m->c) goto L978E;

    m->a = 0xF6;
    m->z = 0;
    m->n = 1;

    b0_sub_d266(m); return;

L978E:
    m->a = RAM(ent_field_5a2 + m->x);
    m->z = (m->a == 0);
    m->n = (m->a >> 7) & 1;
    if (m->n) goto L9796;

    b0_sub_97a3(m);

L9796:
    m->a = RAM(ent_speed + m->x);
    m->z = (m->a == 0);
    m->n = (m->a >> 7) & 1;

    // lsr a
    m->c = m->a & 1;
    m->a >>= 1;
    m->z = (m->a == 0);
    m->n = 0;

    b0_sub_ec40(m);

    m->a = bus_read(m, 0x97F5 + m->y);
    m->z = (m->a == 0);
    m->n = (m->a >> 7) & 1;

L97A0:
    b0_sub_a702(m); return;
}

/* sub_97a3 (bank 0 $97A3-$97EF) */
void b0_check_boss_melee_range_and_trigger_atk(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, z = m->z, n = 0, v = 0, tmp;
    unsigned sum;
    m->a = a; m->y = y; m->z = z;
    b0_get_entity_flag_from_game_timer_bit(m);
    a = m->a; y = m->y; z = m->z;
    if (z) {
        m->a = a; m->y = y;
        return;
    }
    a = RAM(ent_flags_4b2 + y);
    a &= 0x40;
    a |= RAM(ent_state_575 + y);
    if (a != 0) {
        m->a = a; m->y = y;
        return;
    }
    a = RAM(tmp_c7);
    if (a != 0) {
        a = RAM(ent_flags_4a3 + y);
        a &= 0x10;
        if (a != 0) {
            tmp = 0x06;
            sum = (unsigned)a + tmp + c;
            c = (sum > 0xFF);
            a = (uint8_t)sum;
        }
        tmp = 0x04;
        sum = (unsigned)a + tmp + c;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
    }
    tmp = 0x1C;
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    z = (a == 0);
    m->a = a; m->y = y; m->z = z; m->v = v;
    b0_calc_entity_xy_diff_and_check_lives(m);
    a = m->a; z = m->z; v = m->v;
    if (!z) {
        m->a = a; m->y = y;
        return;
    }
    a = RAM(ent_flags_4a3 + x);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    a ^= RAM(unknown_0095);
    if ((a & 0x80) == 0) {
        m->a = a; m->y = y;
        return;
    }
    if (RAM(tmp_c7) == 0) {
        a = 0xF4;
        m->a = a; m->y = y;
        b0_clear_entity_flag_bit5_and_reset_fields(m);
        return;
        m->a = a; m->y = y;
        return;
    }
    a = RAM(ent_flags_4a3 + y);
    if ((uint8_t)(a & 0x10) != 0) {
        a = 0x55;
        if (a != 0) {
            m->a = a; m->y = y;
            b0_clear_entity_flag_bit5_and_reset_fields(m);
            return;
        }
    }
    RAM(zp_temp_1b) = 0x53;
    a = 0xC6;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(tmp_1c) = a;
    m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_cf13(m);
}

/* sub_97f9 (bank 0 $97F9-$989C) */
void b0_update_stage_door_or_warp_trigger_ent(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(ent_speed + x);
    if (a == 0) {
        a = 0x02;
        z = (a == 0);
        RAM(ent_state_575 + x) = a;
        m->y = y; m->z = z;
        b0_get_entity_flag_from_game_timer_bit(m);
        y = m->y; z = m->z;
        if (!z) {
            a = RAM(ent_x_hi + y);
            a ^= RAM(ent_x_hi + x);
            if ((uint8_t)(a | RAM(ent_is_boss + y)) != 0)
                goto L_9829;
            if (RAM(ent_height + y) != 0)
                goto L_9829;
            a = RAM(ent_x + y);
            if (a >= 0x40)
                goto L_9829;
            a = 0x2A;
            if (a >= RAM(ent_x + y))
                goto L_9829;
            RAM(ent_x + y) = a;
        }
L_9829:
        a = RAM(scroll_gate);
        tmp = 0x1C;
        c = (a >= tmp);
        if (!c)
            goto L_9878;
        a = RAM(ent_timer_584 + x);
        z = (a == 0);
        RAM(ent_move_dir + x) = a;
        if (z) {
            y = RAM(unknown_00e5 + 3);
            if (y == 0)
                goto L_9878;
            if (RAM(ent_player_dir + y) == 0)
                goto L_9878;
            a = RAM(unknown_00e5);
            z = (a == 0);
            if (!z)
                goto L_9878;
            if (z)
                goto L_984F;
        }
        y = RAM(unknown_00e5 + 3);
        if (y == 0)
            goto L_9878;
        if (RAM(ent_field_50c + y) == 0)
            goto L_9878;
L_984F:
        RAM(ent_field_5a2 + y) = 0x01;
        a = 0xD6;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_9468(m);
        x = m->x; y = m->y;
        a = 0x01;
    }
    tmp = 0x08;
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    if (!c) {
        RAM(ent_speed + x) = a;
        RAM(ent_state_575 + x) = 0x00;
    }
    a = RAM(ent_sprite_frame + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        a = RAM(ent_flags_4a3 + x);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!n)
            goto L_IN_9868_DFDE;
        m->a = a; m->x = x; m->y = y;
        b0_clear_entity_collision_buffer(m);
        return;
    }
L_IN_9868_DFDE:
    a = RAM(ent_move_dir + x);
    tmp = 0xC0;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_8f6a(m);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8eab(m);
    return;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_8f6a(m);
    return;
L_9878:
    a = 0x01;
    tmp = RAM(ent_timer_584 + x);
    c = (a >= tmp);
    a = 0xED;
    tmp = 0x00;
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    m->a = a; m->x = x;
    b0_sub_a702(m);
    a = RAM(game_timer);
    a &= 0x07;
    if (a != 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    y = RAM(ent_timer_584 + x);
    if (y != 0) {
        a = RAM(ent_z + x);
        a ^= 0x04;
        RAM(ent_z + x) = a;
        m->a = a; m->x = x; m->y = y;
        return;
    }
    y = 0x04;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    jump_to(m, 0xDC6C);
}

/* update_stage4_space_entity_flag_from_table (bank 0 $9A07-$9A2C) */
void b0_update_stage4_space_entity_flag_from_table(M6 *m)
{
    uint8_t a, x, y;
    x = RAM(player_1_input);
    a = RAM(ent_move_dir + x);
    a = (uint8_t)(a + 0x08);
    a >>= 1;
    a >>= 1;
    a >>= 1;
    a >>= 1;
    y = a;
    a = RAM(ent_flags_4a3 + x);
    a &= 0xBF;
    RAM(ent_flags_4a3 + x) = a;
    a = bus_read(m, (uint16_t)(0x8A9C + y));
    a &= 0x40;
    a |= RAM(ent_flags_4a3 + x);
    RAM(ent_flags_4a3 + x) = a;
    a = bus_read(m, (uint16_t)(0x8A9C + y));
    a &= 0xBF;
    m->a = a; m->x = x; m->y = y;
}

/* update_stage4_space_entity_movement_and_state (bank 0 $9A2D-$9A5D) */
void b0_update_stage4_space_entity_movement_and_state(M6 *m) {
    m->a = 0x10;
    m->a = 0x0E;
    RAM(unknown_00d3) = m->a;
    m->y = 0x7E;
    do {
        RAM(tmp_1c) = m->y;
        m->a >>= 1;
        b0_e_94a3(m);
        m->a = m->y;
        m->a += 0x09;
        m->y = m->a;
        m->x = RAM(player_1_input);
        m->a = RAM(ent_move_dir + m->x);
        m->a += 0x12;
        RAM(ent_move_dir + m->x) = m->a;
        RAM(unknown_00d3)--;
    } while (RAM(unknown_00d3) != 0);

    m->a = 0xE8;
    RAM(ent_state_575 + m->x) = m->a;
    m->a = 0x2B;
    b0_sub_9470(m);
    m->a = 0x28;
    b0_sub_9468(m);
    return;
}

/* sub_9c4d (bank 0 $9C4D-$9C6F) */
void b0_clamp_entity_screen_x_18_to_e7(M6 *m)
{
}

/* check_stage3_shaft_entity_x_range (bank 0 $9C70-$9C7F) */
void b0_check_stage3_shaft_entity_x_range(M6 *m) {
    // Load the entity's X position
    uint8_t pos_x = RAM(ent_pos_x + m->x);

    // Check lower bound
    m->y = 0x48;
    m->c = (pos_x >= 0x48);
    if (!m->c) {
        b0_e_9c6a(m);
        return;
    }

    // Check upper bound
    m->y = 0x97;
    m->c = (pos_x >= 0x98);
    b0_e_9c68(m);
}

/* update_entity_speed_from_x_diff_and_level_load (bank 0 $9C89-$9CD5) */
void b0_update_entity_speed_from_x_diff_and_level_load(M6 *m)
{
    uint8_t a, x = m->x, y, c = 0, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    a = RAM(ent_x + x);
    tmp = RAM(camera_x_lo);
    sum = (unsigned)a - tmp;
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    y = a;
    if (y < 0x1A) {
        x = RAM(level_load_step);
        tmp = 0x05;
        c = (x >= tmp);
        z = (x == tmp);
        if (z) {
            x = RAM(player_1_input);
            a = RAM(ent_stage_2_timer);
            if ((uint8_t)(a | RAM(unknown_00cb)) == 0)
                goto L_9CAB;
            a = 0x1A;
            z = (a == 0);
            n = (a >> 7) & 1;
            if (!z)
                goto L_9CB9;
        }
        if (((0x7F + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x9C00 | ((0x7F + x) & 0xFF)));
        a = bus_read(m, (uint16_t)(0x9C7F + x));
        RAM(scroll_gate) = a;
L_9CAB:
        x = RAM(player_1_input);
    }
    a = 0x16;
    tmp = 0x16;
    c = (y >= tmp);
    z = (y == tmp);
    n = (((uint8_t)(y - tmp)) >> 7) & 1;
    if (c) {
        tmp = 0xEF;
        c = (y >= tmp);
        if (!c) {
            m->a = a; m->x = x; m->y = y; m->c = c;
            return;
        }
        a = 0xED;
        z = (a == 0);
        n = (a >> 7) & 1;
    }
L_9CB9:
    /* Inline $EC30: adc $8D; sta $03FE,X; lda $8E; adc #0; sta $03EF,X; rts */
    {
        uint8_t cam_lo = RAM(camera_x_lo);
        sum = (unsigned)a + cam_lo + c;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        RAM(ent_x + x) = a;
        a = RAM(camera_x_hi);
        sum = (unsigned)a + c;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        RAM(ent_x_hi + x) = a;
        z = (a == 0);
        n = (a >> 7) & 1;
    }
    m->x = x;
    b0_clear_entity_flag_and_set_speed(m);
    a = 0x01;
    tmp = 0x02;
    c = (x >= tmp);
    if (!c) {
        a = RAM(level_load_step);
        tmp = 0x02;
        c = (a >= tmp);
        z = (a == tmp);
        if (z) {
            m->a = a; m->x = x; m->y = y; m->c = c;
            return;
        }
        a = RAM(ent_move_dir + x);
        a &= 0x78;
        if (a != 0) {
            m->a = a; m->x = x; m->y = y; m->c = c;
            return;
        }
    }
    RAM(ent_speed + x) = a;
    m->a = a; m->x = x; m->y = y; m->c = c;
}

/* clamp_stage4_entity_position (bank 0 $9CD6-$9D05) */
void b0_clamp_stage4_entity_position(M6 *m) {
    uint8_t x = m->x;
    m->y = 0;

    if (RAM(ent_x + x) > 0xF4) {
        RAM(ent_x + x) = 0xF4;
        m->y = 1;
    }

    if (RAM(ent_x + x) <= 0x14) {
        RAM(ent_x + x) = 0x14;
        m->y = 2;
    }

    if (RAM(ent_y + x) <= 0x14) {
        RAM(ent_y + x) = 0x14;
        m->y = 3;
    }

    uint8_t ey_orig = RAM(ent_y + x);
    if (RAM(ent_y + x) > 0xD8) {
        RAM(ent_y + x) = 0xD8;
        m->y = 4;
    }

    m->a = 0xD8;
    m->c = (0xD8 >= ey_orig) ? 1 : 0;
    m->x = x;
}

/* process_entity_state_and_handle_death (bank 0 $9D11-$9D69) */
void b0_process_entity_state_and_handle_death(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, v = m->v, tmp;
    a = RAM(ent_field_548 + x);
    if (a == 0) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
    tmp = 0x31;
    c = (a >= tmp);
    if (c) {
        a = RAM(unknown_0539 + x);
        if ((a & 0x80) == 0)
            goto L_9D2C;
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_update_entity_move_dir_from_state_and_joystick(m);
        x = m->x; y = m->y; c = m->c;
        RAM(ent_vel_y + y) = 0x03;
        a = 0x80;
        RAM(ent_speed + y) = a;
    }
L_9D2C:
    tmp = (uint8_t)(RAM(ent_field_548 + x) - 1);
    RAM(ent_field_548 + x) = tmp;
    z = (tmp == 0);
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
    if (x >= 0x02) {
        m->x = x; m->y = y;
        b0_check_entity_x_alignment_and_set_flag(m);
        y = m->y;
    } else {
    }
    tmp = 0x02;
    c = (x >= tmp);
    if (!c) {
        if (RAM(ent_is_boss + x) != 0)
            goto L_9D4F;
    }
    a = RAM(ent_flags_4a3 + x);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    a &= 0x80;
    RAM(ent_move_dir + x) = a;
L_9D4F:
    if (RAM(ent_state_575 + x) == 0) {
        RAM(ent_field_548 + x) = 0x00;
        a = RAM(ent_hp + x);
        a |= 0x07;
        RAM(ent_hp + x) = a;
    }
    a = 0xBF;
    a &= RAM(ent_flags_4b2 + x);
    RAM(ent_flags_4b2 + x) = a;
    m->a = a; m->x = x; m->y = y; m->c = c;
}

/* sub_9d6a (bank 0 $9D6A-$9D6E) */
void b0_queue_dual_sfx_a1(M6 *m) {
    m->a = 0xA1;
    b0_sub_ecb6(m);
    return;
}

/* clear_entity_flag_and_set_speed (bank 0 $9D6F-$9D81) */
void b0_clear_entity_flag_and_set_speed(M6 *m) {
    uint8_t x = m->x;
    uint8_t flags = RAM(ent_flags_4a3 + x);
    flags &= 0xEF;
    RAM(ent_flags_4a3 + x) = flags;
    
    m->a = 0x80;
    uint8_t speed = RAM(ent_speed + x);
    m->c = (m->a >= speed) ? 1 : 0;
    if (m->c) return;
    RAM(ent_speed + x) = m->a;
}

/* loc_9d96 (bank 0 $9D96-$9DE3) */
void b0_update_stage3_tunnel_or_palette_flash(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    a = RAM(level_load_step);
    a ^= 0x02;
    if (a == 0) {
        y = a;
        a = RAM(camera_x_hi);
        do {
            if (((0x82 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x9D00 | ((0x82 + y) & 0xFF)));
            tmp = bus_read(m, (uint16_t)(0x9D82 + y));
            c = (a >= tmp);
            z = (a == tmp);
            if (!c)
                goto L_9DA9;
            if (z)
                goto L_9DB0;
            y++;
        } while (y != 0);
L_9DA9:
        if (((0x8C + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x9D00 | ((0x8C + y) & 0xFF)));
        a ^= bus_read(m, (uint16_t)(0x9D8C + y));
        RAM(ent_x_hi + x) = a;
        m->a = a; m->y = y;
        return;
L_9DB0:
        y = RAM(unknown_00e6);
        if (y != 0) {
            m->a = a; m->y = y;
            return;
        }
        RAM(unknown_00e6) = a;
        m->a = a; m->y = y;
        return;
    }
    a = RAM(ent_counter_4df + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0x9DEF);
        return;
    }
    a = RAM(ent_field_94 + 7);
    a ^= 0x80;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        (void)m;
        return;
    }
    RAM(unknown_00c1) = a;
    RAM(ent_field_94 + 7) = 0x84;
    RAM(ent_counter_4df + x) = 0x07;
    RAM(ent_player_dir + x)++;
    a = RAM(ent_player_dir + x);
    a &= 0x07;
    y = a;
    if (((0xF3 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x9D00 | ((0xF3 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x9DF3 + y));
    RAM(ent_field_005b + 11) = a;
    a = RAM(rng_state);
    RAM(zp_temp_1b) = a;
    m->a = a; m->y = y; m->c = c;
    b0_sub_9de4(m);
    a = m->a; y = m->y; c = m->c;
    RAM(ent_field_005b + 14) = a;
    m->a = a; m->y = y; m->c = c;
    b0_sub_9de4(m);
}

/* sub_9de4 (bank 0 $9DE4-$9DF2) */
void b0_randomize_flash_palette_color(M6 *m) {
    b0_sub_8624(m);
    m->a &= 0x07;
    m->y = m->a;
    m->a = bus_read(m, 0x9DFB + m->y);
    RAM(0x6A) = m->a;
    RAM(ent_state + m->x) -= 1;
}

/* load_stage4_entity_xy_from_table (bank 0 $9E0B-$9E17) */
void b0_load_stage4_entity_xy_from_table(M6 *m) {
    // Load X coordinate from ROM table (indexed by Y) into entity X array (indexed by X)
    uint8_t rom_x = bus_read(m, 0x9E18 + m->y);
    RAM(ent_x + m->x) = rom_x;

    // Load Y coordinate from ROM table (indexed by Y) into entity Y array (indexed by X)
    uint8_t rom_y = bus_read(m, 0x9E19 + m->y);
    RAM(ent_y + m->x) = rom_y;

    // Accumulator receives the Y coordinate value
    m->a = rom_y;
}

/* sub_9e3b (bank 0 $9E3B-$9E43) */
void b0_reset_entity_frame_and_run_9e0b(M6 *m) {
    // Set accumulator to 0
    m->a = 0;
    // Store the zero value into the unknown_03d1 array at index X
    RAM(unknown_03d1 + m->x) = m->a;
    // Copy accumulator to Y register
    m->y = m->a;
    // Tail jump to sub_9e0b
    b0_sub_9e0b(m);
    return;
}

/* sub_9e52 (bank 0 $9E52-$9E56) */
void b0_queue_sfx_49(M6 *m) {
    // Set accumulator to 0x49 before transferring control
    m->a = 0x49;
    b0_e_9476(m);
    return;
}

/* loc_9e57 (bank 0 $9E57-$9E5B) */
void b0_check_ent_counter_4df_nonzero(M6 *m) {
    uint8_t val = RAM(ent_state + m->x);
    m->a = val;
    m->z = (val == 0);
    m->n = (val >> 7) & 1;

    if (m->z) {
        b0_sub_9e76(m);
    } else {
        b0_code_9e5c(m);
    }
}

/* loc_9e5c (bank 0 $9E5C-$9E75) */
void b0_spawn_stage4_missile_burst_entity(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = m->v, tmp;
    tmp = (uint8_t)(RAM(ent_counter_4df + x) - 1);
    RAM(ent_counter_4df + x) = tmp;
    z = (tmp == 0);
    m->a = a; m->x = x; m->z = z;
    b0_scan_entity_flags_and_set_x_threshold_result(m);
    a = m->a; x = m->x; z = m->z;
    if (z) {
        y = RAM(player_1_input);
        m->x = x; m->y = y;
        b0_sub_efa7(m);
        a = RAM(ent_counter_4df + y);
        c = (a >> 7) & 1;
        a = (uint8_t)(a << 1);
        y = a;
        z = (y == 0);
        n = (y >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_update_stage4_entity_position_from_table(m);
        a = m->a; c = m->c; z = m->z; n = m->n; v = m->v;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_c7f1(m);
        a = m->a; y = m->y;
    }
    x = RAM(player_1_input);
    m->a = a; m->x = x; m->y = y;
    b0_sub_9e76(m);
}

/* sub_9e76 (bank 0 $9E76-$9E76) */
void b0_stage4_burst_noop_rts(M6 *m) {
    return;
}

/* update_stage4_entity_position_from_table (bank 0 $9E77-$9E89) */
void b0_update_stage4_entity_position_from_table(M6 *m) {
    uint8_t idx = m->x;
    uint8_t y = m->y;
    uint8_t carry = m->c;

    // Add ROM offset at $9E44+Y to the entity's X coordinate.
    uint8_t offset_x = bus_read(m, 0x9E44 + y);
    uint16_t sum_x = (uint16_t)offset_x + RAM(ent_x + idx) + carry;
    RAM(ent_x + idx) = (uint8_t)sum_x;
    carry = (sum_x > 0xFF);

    // Add ROM offset at $9E45+Y to the entity's Y coordinate.
    uint8_t offset_y = bus_read(m, 0x9E45 + y);
    uint16_t sum_y = (uint16_t)offset_y + RAM(ent_y + idx) + carry;
    RAM(ent_y + idx) = (uint8_t)sum_y;
}

/* update_stage4_space_entity_hp_and_position (bank 0 $9E8A-$9EF0) */
void b0_update_stage4_space_entity_hp_and_position(M6 *m)
{
    uint8_t a, x = m->x, y, c = 0, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(ent_hp + x);
    a &= 0x0F;
    if (a >= 0x09) {
        a = RAM(ent_hp + x);
        a &= 0xF0;
        a |= 0x08;
        RAM(ent_hp + x) = a;
    }
    RAM(ent_player_dir + x)++;
    y = RAM(ent_timer_584 + x);
    a = 0x00;
    tmp = 0x06;
    c = (y >= tmp);
    z = (y == tmp);
    if (z) {
        a = RAM(ent_player_dir + x);
        a ^= 0x80;
        a &= 0x80;
        if (a == 0)
            goto L_9EC9;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_9e52(m);
        a = m->a; c = m->c;
        x = RAM(player_1_input);
        m->a = a; m->c = c;
        b0_sub_8624(m);
        a = m->a; c = m->c;
        a &= 0x03;
        RAM(ent_flags_4a3 + x) = a;
        m->c = c;
        b0_sub_8624(m);
        a = RAM(ent_field_000c);
        a &= 0x02;
        c = a & 1;
        a >>= 1;
        tmp = 0xB7;
        sum = (unsigned)a + tmp + c;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
    }
L_9EC9:
    if (RAM(ent_field_548 + x) != 0) {
        RAM(ent_field_548 + x)--;
        a = 0x76;
    }
    RAM(ent_sprite_frame + x) = a;
    m->x = x; m->c = c; m->v = v;
    b0_loc_9e57(m);
    x = m->x; c = m->c;
    y = RAM(ent_timer_584 + x);
    if (((0x1A + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x9E00 | ((0x1A + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x9E1A + y));
    tmp = RAM(unknown_0400);
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        (void)m;
        return;
    }
    RAM(ent_x + x) = a;
    if (((0x1B + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x9E00 | ((0x1B + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x9E1B + y));
    if ((a & 0x80) == 0) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        b0_loc_9ef4(m);
        return;
    }
    tmp = RAM(player1_y);
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0x9EF9);
        return;
    }
    m->a = a; m->x = x; m->y = y;
    b0_sub_9ef1(m);
}

/* sub_9ef1 (bank 0 $9EF1-$9EF3) */
void b0_jump_spawn_stage4_laser_9fa5(M6 *m) {
    b0_sub_9fa5(m);
    return;
}

/* loc_9ef4 (bank 0 $9EF4-$9F14) */
void b0_update_stage4_boss_y_and_hp_phase(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    tmp = RAM(player1_y);
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    if (c) {
        m->a = a; m->x = x; m->y = y;
        b0_sub_9ef1(m);
        return;
    }
    RAM(ent_y + x) = a;
    RAM(tmp_97) = RAM(ent_hp + x);
    if (RAM(tmp_c7) == 0) {
        if (((0x1C + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x9E00 | ((0x1C + y) & 0xFF)));
        a = bus_read(m, (uint16_t)(0x9E1C + y));
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_c691(m);
        c = m->c; v = m->v;
    }
    x = RAM(player_1_input);
    a = RAM(ent_hp + x);
    y = RAM(ent_state_575 + x);
    if (y == 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_update_stage4_space_entity_hp_and_call_handlers(m);
        return;
    }
    m->a = a; m->x = x; m->y = y;
    b0_loc_9f15(m);
}

/* loc_9f15 (bank 0 $9F15-$9F27) */
void b0_dec_stage4_boss_state_and_hp(M6 *m)
{
    uint8_t a = m->a, x = m->x, y, c = 0, v = 0, tmp;
    unsigned sum;
    y = RAM(ent_counter_4df + x);
    if (y != 0) {
        m->a = a; m->y = y;
        b0_sub_9ef1(m);
        return;
    }
    RAM(ent_state_575 + x)--;
    tmp = 0x10;
    sum = (unsigned)a - tmp;
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ent_hp + x) = a;
    y = RAM(ent_player_action + x);
    RAM(ent_stage_2_timer + 8) = y;
    m->a = a; m->y = y; m->c = c; m->v = v;
    b0_update_stage4_space_entity_hp_and_call_handlers(m);
}

/* update_stage4_space_entity_hp_and_call_handlers (bank 0 $9F28-$9F69) */
void b0_update_stage4_space_entity_hp_and_call_handlers(M6 *m) {
    // Check if upper nibble of (a ^ tmp_97) is zero
    m->a ^= RAM(tmp_97);
    m->a &= 0xF0;
    if (m->a == 0) {
        b0_loc_9f72(m);
        return;
    }

    // Determine state value for unknown_00d3 based on HP
    m->y = 7;
    m->a = RAM(ent_hp + m->x);
    if ((m->a & 0x80) != 0) {
        m->y = 8;
        uint8_t dd = RAM(unknown_00dd);
        if (m->y < dd) {
            b0_sub_f1d8(m);
            m->y = 9;
        }
    }
    RAM(unknown_00d3) = m->y;

    // Unconditional routine calls
    b0_sub_f1d8(m);
    b0_sub_f593(m);

    // Adjust value: subtract 2, then subtract 1 if result < 7
    m->a = RAM(unknown_00d3);
    m->a -= 2;
    if (m->a < 7) {
        m->a -= 1;
    }

    // Call sub_9160 with Y from $00D2
    m->y = RAM(0xD2);
    b0_sub_9160(m);

    // Call sub_9f6a with X = 0x1E
    m->x = 0x1E;
    b0_sub_9f6a(m);

    // Check HP again; if positive (MSB clear), jump to loc_9f72 and exit
    m->a = RAM(ent_hp + m->x);
    if ((m->a & 0x80) == 0) {
        b0_loc_9f72(m);
        return;
    }

    // Increment unknown_00dd and call final routines
    RAM(unknown_00dd)++;
    b0_e_a3f1(m);
    b0_e_d5cd(m);
}

/* sub_9f6a (bank 0 $9F6A-$9F71) */
void b0_far_call_b5_and_restore_cur_slot_x(M6 *m) {
    // Set bank index for the far call
    m->y = 0x05;
    
    // Call slot m->x in bank 5 via the trampoline
    far_call(m, 0x05, m->x);
    
    // Load player 1's input state into X
    m->x = RAM(player_1_input);
}

/* loc_9f72 (bank 0 $9F72-$9FA4) */
void b0_update_stage4_boss_attack_pattern(M6 *m) {
    // Load stage index and fetch table value
    m->y = RAM(unknown_00dd);
    m->a = bus_read(m, 0xA04C + m->y);
    
    // Combine with player direction and tmp_c7
    m->a &= RAM(ent_player_dir + m->x);
    m->a |= RAM(tmp_c7);
    
    // If result is non-zero, jump to tail
    if (m->a != 0) {
        b0_sub_9fa5(m);
        return;
    }

    // Check stage index
    if (m->y == 2) {
        b0_e_9fdb(m);
        return;
    }
    
    if (m->y == 0) {
        // Special calculation for stage 0
        m->a = RAM(tmp_84 + m->x);
        m->a <<= 2;
        m->a ^= RAM(game_timer);
        m->a &= 0x08;
        if (m->a != 0) {
            b0_sub_9fa5(m);
            return;
        }
    }

    // Default move direction
    m->a = 0xE8;
    RAM(ent_move_dir + m->x) = m->a;

    // Check for stage >= 4
    if (m->y >= 4) {
        b0_loc_a016(m);
        return;
    }

    // Prepare argument for subroutine
    m->a = 0x2E;
    if (m->y == 3) {
        m->a = 0x78;
    }

    // Call subroutine and fall through to tail
    b0_e_c642(m);
    b0_sub_9fa5(m);
    return;
}

/* sub_9fa5 (bank 0 $9FA5-$A015) */
void b0_spawn_stage4_homing_or_spread_shot(M6 *m)
{
}

/* loc_a016 (bank 0 $A016-$A028) */
void b0_prepare_stage4_spread_shot_spawn(M6 *m) {
    // $A016: cpy #$06
    uint8_t cmp_res = m->y - 0x06;
    m->c = (m->y >= 0x06);
    m->z = (cmp_res == 0);
    m->n = (cmp_res & 0x80) != 0;

    // $A018: bcs $9FDB
    if (m->c) {
        b0_e_9fdb(m);
        return;
    }

    // $A01A: lda #$04
    m->a = 0x04;
    m->z = (m->a == 0);
    m->n = (m->a & 0x80) != 0;

    // $A01C: sta $0548,x
    RAM(ent_field_548 + m->x) = m->a;

    // $A01F: lda #$4D
    m->a = 0x4D;
    m->z = (m->a == 0);
    m->n = (m->a & 0x80) != 0;

    // $A021: jsr $9E54
    b0_e_9e54(m);

    // $A024: jsr $FDB8
    b0_sub_fdb8(m);

    // $A027: bne $A04B
    if (!m->z) {
        b0_sub_a04b(m);
        return;
    }
    b0_code_a029(m);
}

/* loc_a029 (bank 0 $A029-$A04A) */
void b0_init_stage4_projectile_type24(M6 *m)
{
    uint8_t a, x = m->x, y, c = m->c, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    a = 0x24;
    RAM(ent_field_3c2 + x) = a;
    y = RAM(player_1_input);
    m->a = a; m->c = c;
    b0_sub_8624(m);
    a = m->a; c = m->c;
    a &= 0x1F;
    tmp = 0x10;
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    c = (sum < 0x100);
    a = (uint8_t)sum;
    tmp = 0xEC;
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_efaa(m);
    x = m->x; y = m->y;
    RAM(ent_timer_584 + x) = 0x0C;
    RAM(ent_speed + x) = 0xC0;
    a = 0x02;
    RAM(ent_hp + x) = a;
    m->a = a; m->x = x; m->y = y;
    b0_sub_a04b(m);
}

/* sub_a04b (bank 0 $A04B-$A04B) */
void b0_stage4_projectile_noop_rts(M6 *m) {
    return;
}

/* sub_a056 (bank 0 $A056-$A1AC) */
void b0_update_stage4_or_stage5_boss_ai(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(level_load_step);
    tmp = 0x08;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_init_stage5_entity_state_and_move(m);
        return;
        m->a = a; m->x = x; m->y = y; m->v = v;
        b0_loc_a377(m);
        return;
    }
    RAM(ent_field_94) = RAM(ent_y + x);
    RAM(tmp_93) = RAM(ent_x + x);
    if (RAM(ent_timer_584 + x) != 0) {
        RAM(ent_timer_584 + x)--;
        if (RAM(ent_move_dir + x) == 0) {
            RAM(ent_move_dir + x) = 0xE8;
            RAM(ent_speed + x) = 0x60;
        }
        a = RAM(ent_move_dir + x);
        tmp = (uint8_t)((a << 1) | c);
        c = (a >> 7) & 1;
        a = tmp;
        a = 0xFE;
        if (!c)
            a = 0x01;
        tmp = RAM(ent_speed + x);
        sum = (unsigned)a + tmp + c;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        a = (uint8_t)sum;
        RAM(ent_speed + x) = a;
        tmp = 0x08;
        c = (a >= tmp);
        if (c)
            goto L_A0C1;
        a = 0x39;
        m->a = a; m->x = x; m->c = c; m->v = v;
        b0_sub_9468(m);
        x = m->x; v = m->v;
        a = 0xF8;
        y = 0x01;
        do {
            RAM(ent_move_dir + y) = a;
            if (RAM(ent_field_3c2 + y) != 0) {
                RAM(ent_facing_dir_5 + y) = 0xC0;
                RAM(unknown_05b3 + y) = 0x80;
                RAM(ent_speed + y) = 0x90;
            }
            a = 0xF4;
            y--;
        } while ((y & 0x80) == 0);
        RAM(ent_move_dir + x) = 0x68;
    }
L_A0C1:
    a = RAM(ent_facing_dir_2 + x);
    if ((a & 0x80) != 0) {
        tmp = 0x81;
        c = (a >= tmp);
        if (c) {
            m->a = a; m->x = x; m->y = y; m->v = v;
            b0_loc_a377(m);
            return;
        }
        a = 0xC9;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_9468(m);
        x = m->x; y = m->y; v = m->v;
        a = 0x10;
        tmp = RAM(ent_x + x);
        c = (a >= tmp);
        if (!c)
            goto L_A0EF;
        tmp = (uint8_t)(RAM(ent_facing_dir_2 + x) + 1);
        RAM(ent_facing_dir_2 + x) = tmp;
        z = (tmp == 0);
        n = (tmp >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_a3f1(m);
        a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_sub_fda3(m);
        x = m->x; y = m->y; v = m->v;
        RAM(ent_field_3c2 + x) = 0x29;
        RAM(ent_player_action + x) = RAM(player_1_input);
        a = x;
        x = RAM(player_1_input);
        RAM(ent_player_action + x) = a;
    }
L_A0EF:
    a = RAM(ent_counter_4df + x);
    RAM(ent_stage_2_timer + 8) = a;
    tmp = 0x3E;
    c = (a >= tmp);
    if (c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_loc_a1b3(m);
        return;
    }
    if (RAM(ent_timer_584 + x) == 0) {
        if ((RAM(ent_move_dir + x) & 0x80) == 0) {
            a = 0xFE;
            m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
            b0_update_entity_speed(m);
            x = m->x; y = m->y; c = m->c; v = m->v;
            if (RAM(ent_speed + x) != 0)
                goto L_A125;
            RAM(ent_move_dir + x) = 0xF8;
        }
        RAM(ent_counter_4df + x)++;
        a = 0x06;
        tmp = RAM(ent_speed + x);
        sum = (unsigned)a + tmp;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        if (!c)
            RAM(ent_speed + x) = a;
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_8f6a(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
    }
L_A125:
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_8f6a(m);
    x = m->x; y = m->y;
    a = RAM(tmp_93);
    a = (uint8_t)(a - RAM(ent_x + x));
    RAM(ent_player_dir + x) = a;
    a = RAM(ent_facing_dir_2 + x);
    if (a != 0) {
        if (a >= 0x81)
            goto L_A14F;
        a = RAM(game_timer);
        c = a & 1;
        a >>= 1;
        if (c)
            goto L_A14F;
        c = a & 1;
        a >>= 1;
        if (c)
            goto L_A14F;
        a &= 0x07;
        y = a;
        a = bus_read(m, (uint16_t)(0x9E03 + y));
        a = (uint8_t)(a + RAM(ent_y + x));
        RAM(ent_y + x) = a;
    }
L_A14F:
    a = RAM(ent_field_94);
    tmp = RAM(ent_y + x);
    sum = (unsigned)a - tmp;
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    RAM(ent_field_5a2 + x) = a;
    a = RAM(ent_facing_dir_2 + x);
    if (a >= 0x81) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    c = a & 1;
    a >>= 1;
    z = (a == 0);
    if (!z) {
        if (!c) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
    }
    a = RAM(ent_stage_2_timer + 8);
    if (a < 0x19) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    tmp = 0x3C;
    c = (a >= tmp);
    if (c) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a &= 0x07;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_sub_fda3(m);
    x = m->x;
    y = RAM(player_1_input);
    m->x = x; m->y = y;
    b0_swap_entity_fields_between_players(m);
    RAM(ent_field_3c2 + x) = 0x24;
    RAM(ent_timer_584 + x) = 0x08;
    RAM(zp_temp_1b) = RAM(ent_facing_dir_2 + y);
    a = RAM(ent_stage_2_timer + 8);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    tmp = 0x28;
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    RAM(ent_move_dir + x) = a;
    c = a & 1;
    a >>= 1;
    y = RAM(zp_temp_1b);
    if (y != 0) {
        tmp = 0x07;
        c = (y >= tmp);
        z = (y == tmp);
        if (z)
            goto L_A1A2;
        tmp = 0x20;
        sum = (unsigned)a + tmp + c;
        a = (uint8_t)sum;
        tmp = 0x02;
        c = (y >= tmp);
        if (!c)
            goto L_A1A2;
        tmp = 0x20;
        sum = (unsigned)a + tmp + c;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
    }
L_A1A2:
    tmp = 0xF0;
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    RAM(ent_speed + x) = a;
    a = 0x27;
    m->a = a; m->x = x; m->y = y; m->v = v;
    b0_load_player_action_data_and_decrement_timer(m);
    a = m->a; x = m->x; y = m->y;
    m->a = a; m->x = x; m->y = y;
}

/* sub_a1ad (bank 0 $A1AD-$A1AF) */
void b0_jump_stage4_boss_retreat_a32d(M6 *m) {
    b0_e_a32d(m);
}

/* loc_a1b0 (bank 0 $A1B0-$A1B2) */
void b0_jump_stage4_boss_chase_a345(M6 *m) {
    b0_e_a345(m);
}

/* loc_a1b3 (bank 0 $A1B3-$A2DB) */
void b0_update_stage4_boss_core_attack_ai(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(ent_x + x);
    a ^= 0xE0;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_loc_a1b0(m);
        return;
    }
    a = RAM(ent_facing_dir_2 + x);
    tmp = 0x05;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (!c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_sub_a1ad(m);
        return;
    }
    a = RAM(scroll_gate);
    if (a != 0) {
        tmp = (uint8_t)(RAM(scroll_gate) - 1);
        RAM(scroll_gate) = tmp;
        z = (tmp == 0);
        n = (tmp >> 7) & 1;
        if (!z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_a307(m);
            return;
        }
    }
    a = RAM(ent_field_593 + x);
    if (a != 0) {
        tmp = (uint8_t)(RAM(ent_field_593 + x) - 1);
        RAM(ent_field_593 + x) = tmp;
        z = (tmp == 0);
        n = (tmp >> 7) & 1;
        if (z)
            goto L_A1D6;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_a307(m);
        return;
    }
L_A1D6:
    y = RAM(unknown_0539 + x);
    tmp = 0x43;
    c = (y >= tmp);
    z = (y == tmp);
    if (z) {
        a = 0xC9;
        m->a = a; m->x = x; m->c = c; m->v = v;
        b0_sub_9468(m);
        x = m->x; c = m->c; v = m->v;
        y = 0x43;
        if ((RAM(ent_facing_dir_2 + x) & 0x80) == 0) {
            a = RAM(ent_y + x);
            tmp = 0x78;
            sum = (unsigned)a - tmp - (unsigned)(1 - c);
            v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
            a = (uint8_t)sum;
            tmp = 0x08;
            c = (a >= tmp);
            if (c)
                goto L_A20A;
            a = 0x17;
            m->a = a; m->y = y; m->c = c; m->v = v;
            b0_sub_e375(m);
            a = m->a; y = m->y; c = m->c; v = m->v;
            m->a = a; m->y = y; m->c = c; m->v = v;
            b0_increment_stage_timer_and_wrap(m);
            y = m->y; c = m->c; v = m->v;
            x = RAM(player_1_input);
            RAM(ent_facing_dir_2 + x) = 0x80;
            RAM(ent_title_screen_stage) = 0x06;
        }
        a = 0x20;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_a35e(m);
        return;
    }
L_A20A:
    a = RAM(ent_y_frac + x);
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    a = RAM(ent_y + x);
    if (c) {
        tmp = 0x00;
        sum = (unsigned)a + tmp + c;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        a = (uint8_t)sum;
        tmp = 0xD0;
        c = (a >= tmp);
        if (!c)
            goto L_A224;
        if (c)
            goto L_A221;
    }
    tmp = 0x00;
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    if (a >= 0x24)
        goto L_A224;
L_A221:
    RAM(ent_y_frac + x)++;
L_A224:
    RAM(ent_y + x) = a;
    tmp = 0x43;
    c = (y >= tmp);
    z = (y == tmp);
    n = (((uint8_t)(y - tmp)) >> 7) & 1;
    if (c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_a307(m);
        return;
    }
    RAM(ent_player_action + x)++;
    y = RAM(unknown_0539 + x);
    tmp = 0x20;
    c = (y >= tmp);
    if (c)
        RAM(ent_title_screen_stage) = 0x04;
    a = RAM(ent_player_action + x);
    a &= 0x3F;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_a307(m);
        return;
    }
    RAM(unknown_0539 + x)++;
    a = RAM(unknown_0539 + x);
    tmp = 0x0A;
    c = (a >= tmp);
    z = (a == tmp);
    if (!z) {
        tmp = 0x19;
        c = (a >= tmp);
        z = (a == tmp);
        if (z)
            goto L_A255;
        tmp = 0x2F;
        c = (a >= tmp);
        z = (a == tmp);
        if (!z)
            goto L_A274;
        RAM(unknown_0539 + x)++;
    }
L_A255:
    a = 0xC0;
    RAM(ent_field_593 + x) = a;
    m->a = a; m->c = c;
    b0_sub_8624(m);
    a = m->a; c = m->c;
    a &= 0x07;
    RAM(unknown_00f6) = a;
    RAM(unknown_00f6)++;
    m->a = a; m->c = c;
    b0_sub_8624(m);
    a = m->a; c = m->c;
    a &= 0x07;
    a |= 0x08;
    RAM(unknown_00f7) = a;
    a = RAM(unknown_0539 + x);
    a |= 0x0F;
    RAM(unknown_0539 + x) = a;
L_A274:
    a &= 0x0F;
    if (a == 0)
        RAM(unknown_00eb) = a;
    m->x = x; m->c = c;
    b0_scan_entity_flags(m);
    x = m->x; c = m->c;
    y = RAM(player_1_input);
    m->x = x; m->y = y;
    b0_swap_entity_fields_between_players(m);
    a = RAM(ent_x + x);
    tmp = 0x06;
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    RAM(ent_x + x) = a;
    RAM(ent_field_3c2 + x) = 0x27;
    RAM(ent_move_dir + x) = 0x80;
    RAM(unknown_00ec) = x;
    a = RAM(unknown_0539 + y);
    a &= 0xF0;
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    tmp = 0x30;
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ent_speed + x) = a;
    RAM(ent_hp + x) = 0x06;
    a = RAM(rng_state);
    a &= 0x1F;
    tmp = 0xD0;
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    RAM(ent_field_548 + x) = a;
    a = RAM(unknown_0539 + y);
    tmp = 0x40;
    c = (a >= tmp);
    if (!c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_update_stage4_space_entity_state_and_scroll_gate(m);
        return;
    }
    y = a;
    a = bus_read(m, (uint16_t)(0xA29C + y));
    RAM(ent_facing_dir_2 + x) = a;
    a = bus_read(m, (uint16_t)(0xA2A0 + y));
    RAM(ent_flags_4a3 + x) = a;
    a = bus_read(m, (uint16_t)(0xA2A4 + y));
    RAM(ent_hp + x) = a;
    RAM(ent_field_548 + x) = 0x00;
    RAM(ent_field_3c2 + x)++;
    a = 0xC2;
    m->a = a; m->y = y; m->c = c; m->v = v;
    b0_sub_ecb6(m);
    y = m->y; c = m->c; v = m->v;
    x = RAM(unknown_00ec);
    a = 0x04;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_a2fb(m);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_code_a2dc(m);
}

/* update_stage4_space_entity_state_and_scroll_gate (bank 0 $A2E8-$A368) */
void b0_update_stage4_space_entity_state_and_scroll_gate(M6 *m)
{
    uint8_t a = m->a, x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    uint8_t stk[16];
    int sp = 0;
    a &= 0xF0;
    if (a != 0) {
        tmp = 0x10;
        c = (a >= tmp);
        z = (a == tmp);
        if (!z)
            goto L_A30A;
        a = 0x01;
    }
    stk[sp++] = a;
    a = 0xC6;
    m->a = a; m->y = y; m->c = c; m->v = v;
    b0_sub_ecb6(m);
    y = m->y;
    x = RAM(unknown_00ec);
    a = stk[--sp];
    RAM(ent_title_screen_stage) = a;
    RAM(ent_title_screen_stage)++;
    tmp = 0x5A;
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
L_A302:
    RAM(ent_sprite_frame + x) = a;
    x = RAM(player_1_input);
    goto L_A35C;
L_A30A:
    a = 0xC4;
    m->a = a; m->y = y; m->c = c; m->v = v;
    b0_sub_ecb6(m);
    y = m->y; c = m->c; v = m->v;
    x = RAM(unknown_00ec);
    RAM(ent_speed + x) = 0xA0;
    RAM(ent_field_548 + x) = 0xD6;
    RAM(ent_title_screen_stage) = 0x03;
    a = 0xFE;
    tmp = (uint8_t)(RAM(unknown_00f6) - 1);
    RAM(unknown_00f6) = tmp;
    z = (tmp == 0);
    if (z)
        goto L_A302;
    tmp = (uint8_t)(RAM(unknown_00f7) - 1);
    RAM(unknown_00f7) = tmp;
    z = (tmp == 0);
    if (z)
        goto L_A302;
    a = 0x5C;
    if (a != 0)
        goto L_A302;
    a = RAM(ent_stage_2_timer + 8);
    tmp = 0x50;
    sum = (unsigned)a - tmp;
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ent_stage_2_timer + 8) = a;
    RAM(ent_counter_4df + x)++;
    if ((uint8_t)(a ^ 0x40) == 0) {
        RAM(ent_facing_dir_2 + x)++;
        a = 0x20;
        z = (a == 0);
        RAM(ent_counter_4df + x) = a;
        if (!z)
            goto L_A35C;
        a = 0x20;
        y = RAM(scroll_gate);
        if (y == 0)
            goto L_A35E;
        tmp = (uint8_t)(RAM(scroll_gate) - 1);
        RAM(scroll_gate) = tmp;
        z = (tmp == 0);
        if (z) {
            a = 0xC9;
            m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
            b0_sub_9468(m);
            x = m->x; y = m->y; c = m->c; v = m->v;
            RAM(ent_facing_dir_2 + x)++;
        }
        RAM(ent_counter_4df + x) = 0x3E;
    }
L_A35C:
    a = 0x00;
L_A35E:
    RAM(ent_speed + x) = a;
    a = 0x78;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ent_move_dir + x) = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    jump_to(m, 0xA125);
}

/* shake_entity_x_stage4 (bank 0 $A369-$A376) */
void b0_shake_entity_x_stage4(M6 *m) {
    // Extract bit 1 from the game timer and shift it to bit 2
    uint8_t timer_bit = (RAM(game_timer) & 0x02) << 1;

    // Toggle bit 2 in the entity's X position
    uint8_t new_x = timer_bit ^ RAM(ent_x + m->x);
    RAM(ent_x + m->x) = new_x;

    // Leave the modified X position in A
    m->a = new_x;

    // Jump to the next routine
    b0_e_a128(m);
}

/* loc_a377 (bank 0 $A377-$A3BB) */
void b0_update_stage4_boss_random_strafe(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = m->v, tmp;
    RAM(ent_stage_2_timer + 8) = x;
    a = RAM(tmp_c7);
    if (a != 0) {
        m->a = a; m->x = x; m->y = y; m->v = v;
        b0_shake_entity_x_stage4(m);
        return;
    }
    RAM(tmp_1c) = a;
    y = RAM(ent_player_action + x);
    RAM(ent_speed + x) = 0x20;
    a = RAM(unknown_00dd);
    tmp = 0x08;
    c = (a >= tmp);
    if (c) {
        tmp = RAM(ent_speed + x);
        c = (tmp >> 7) & 1;
        tmp = (uint8_t)(tmp << 1);
        RAM(ent_speed + x) = tmp;
        m->a = a; m->c = c; m->v = v;
        b0_sub_8624(m);
        a = m->a; v = m->v;
        c = (a >> 7) & 1;
        a = (uint8_t)(a << 1);
        z = (a == 0);
        if (z) {
            m->x = x; m->c = c;
            b0_toggle_entity_move_dir_and_set_flags(m);
            c = m->c;
        }
        a = 0x08;
        if (a != 0)
            goto L_A39D;
    }
L_A39D:
    RAM(zp_temp_1b) = a;
    m->a = a; m->c = c; m->v = v;
    b0_sub_8624(m);
    a = m->a; c = m->c; v = m->v;
    a &= 0x01;
    a |= 0x02;
    RAM(tmp_97) = a;
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_update_entity_move_dir_and_increment_direction(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_8f6a(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = RAM(ent_x_hi + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (n) {
        m->a = a; m->x = x; m->y = y; m->v = v;
        b0_loc_a3c2(m);
        return;
    }
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_sub_a3bf(m);
        return;
    }
    a = 0xE8;
    tmp = RAM(ent_x + x);
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_sub_a3bf(m);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_store_clamped_stage4_boss_x(m);
}

/* sub_a3bf (bank 0 $A3BF-$A3C1) */
void b0_jump_stage4_boss_update_a128(M6 *m) {
    b0_e_a128(m);
}

/* loc_a3c2 (bank 0 $A3C2-$A3C8) */
void b0_check_stage4_boss_min_x_b0(M6 *m)
{
    uint8_t a, x = m->x, c = 0, z = 0, n = 0, tmp;
    a = 0xB0;
    tmp = RAM(ent_x + x);
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (!c) {
        m->a = a; m->c = c; m->z = z; m->n = n;
        b0_sub_a3bf(m);
        return;
    }
    m->a = a; m->c = c; m->z = z; m->n = n;
    b0_code_a3c9(m);
}

/* update_entity_move_dir_and_increment_direction (bank 0 $A3CB-$A3E7) */
void b0_update_entity_move_dir_and_increment_direction(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    RAM(tmp_1d) = 0x0C;
    a = RAM(zp_temp_1b);
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_a7df(m);
    x = m->x; y = m->y; c = m->c;
    if (((0x6E + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xA800 | ((0x6E + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xA86E + y));
    tmp = RAM(ent_move_dir + x);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    c = (sum < 0x100);
    a = (uint8_t)sum;
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    a = RAM(tmp_97);
    if (c)
        a ^= 0xFF;
    tmp = RAM(ent_move_dir + x);
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    RAM(ent_move_dir + x) = a;
    m->a = a; m->x = x; m->y = y;
}

/* increment_stage_timer_and_wrap (bank 0 $A3E8-$A3F7) */
void b0_increment_stage_timer_and_wrap(M6 *m) {
    // Prepare state via subroutine
    b0_sub_fd9c(m);

    // Fetch the control byte into A
    m->a = RAM(zp_temp_1b);

    // Advance the pointer index when the control byte matches 0xFE
    if (m->a == 0xFE) {
        uint8_t next_ptr_lo = RAM(ptr_lo) + 1;
        RAM(ptr_lo) = next_ptr_lo;

        // Propagate carry to the high byte when the low byte wraps to zero
        if (next_ptr_lo == 0) {
            RAM(unknown_00af) = RAM(unknown_00af) + 1;
        }
    }
}

/* loc_a3f8 (bank 0 $A3F8-$A40F) */
void b0_update_enemy_death_or_stun_timer(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, z = m->z, n = m->n, v = m->v, tmp;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_sub_8f6a(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8eab(m);
    a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_89ad(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    RAM(ent_speed + x) = 0x00;
    a = RAM(ent_flags_4a3 + x);
    if ((a & 0x80) != 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_increment_entity_collision_buffer(m);
        return;
    }
    tmp = (uint8_t)(RAM(ent_state_575 + x) - 1);
    RAM(ent_state_575 + x) = tmp;
    z = (tmp == 0);
    n = (tmp >> 7) & 1;
    if (n) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        (void)m;
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_increment_entity_collision_buffer(m);
}

/* increment_entity_collision_buffer (bank 0 $A410-$A421) */
void b0_increment_entity_collision_buffer(M6 *m) {
    b0_sub_fd9c(m);
    
    // Check a temporary value; if it matches 0xFE, increment the pointer low byte.
    m->a = RAM(zp_temp_1b);
    if (m->a == 0xFE) {
        uint8_t ptr_lo_val = RAM(ptr_lo);
        ptr_lo_val++;
        RAM(ptr_lo) = ptr_lo_val;
        // Carry over to the high byte if the low byte wrapped around.
        if (ptr_lo_val == 0) {
            RAM(unknown_00af)++;
        }
    }
    
    b0_sub_ee43(m);
    return;
}

/* sub_a423 (bank 0 $A423-$A42E) */
void b0_check_enemy_hit_sound_trigger(M6 *m) {
    b0_sub_ef4a(m);
    if (!m->z) return;
    b0_sub_ef72(m);
    b0_sub_ef87(m);
}

/* update_entity_speed_and_call_hit_death (bank 0 $A42F-$A470) */
void b0_update_entity_speed_and_call_hit_death(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = 0xFC;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_update_entity_speed(m);
    a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_8f6a(m);
    a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_ad7c(m);
    a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_89ad(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = 0x00;
    z = (a == 0);
    RAM(tmp_00) = a;
    m->x = x; m->y = y; m->c = c; m->z = z; m->v = v;
    b0_sub_a423(m);
    x = m->x; y = m->y; v = m->v;
    a = RAM(ent_flags_4b2 + x);
    a = (uint8_t)(a << 1);
    n = (a >> 7) & 1;
    if (!n) {
        RAM(tmp_00)++;
        a = RAM(ent_field_548 + x);
        tmp = 0x3A;
        c = (a >= tmp);
        if (c) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
            b0_process_entity_state_and_handle_death(m);
            return;
        }
        tmp = (uint8_t)(RAM(tmp_00) + 1);
        RAM(tmp_00) = tmp;
        z = (tmp == 0);
        if (!z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
            b0_process_entity_state_and_handle_death(m);
            return;
        }
    }
    a = RAM(ent_height + x);
    tmp = 0x20;
    c = (a >= tmp);
    if (!c) {
        if ((RAM(ent_speed + x) & 0x80) != 0)
            goto L_A46A;
        a = RAM(ent_vel_y + x);
        tmp = 0x02;
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum < 0x100);
        a = (uint8_t)sum;
        n = (a >> 7) & 1;
        if (n) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
            b0_process_entity_state_and_handle_death(m);
            return;
        }
    }
L_A46A:
    a = 0x03;
    RAM(tmp_00) = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_process_entity_state_and_handle_death(m);
}

/* load_entity_speed_from_table_and_call_handler (bank 0 $A473-$A482) */
void b0_load_entity_speed_from_table_and_call_handler(M6 *m) {
    m->a = 3;
    b0_sub_d282(m);

    uint8_t val = RAM(unknown_04fd + m->x);
    if (val == 0) {
        b0_sub_89ad(m);
        return;
    }

    b0_sub_a4eb(m);
    b0_sub_89ad(m);
}

/* rotate_entity_attack_flag_and_increment_timer (bank 0 $A483-$A491) */
void b0_rotate_entity_attack_flag_and_increment_timer(M6 *m) {
    // Read the entity field byte at index X, keeping only bits 7 and 0
    uint8_t field_byte = RAM(ent_field_593 + m->x) & 0x81;
    
    // Bit 7 serves as the incoming carry for the rotation
    uint8_t incoming_carry = (field_byte >> 7) & 1;
    
    // Perform a 9-bit rotate left: shift left by 1, add incoming carry
    uint8_t rotated = (field_byte << 1) + incoming_carry;
    
    // Set carry flag if the 8-bit addition overflowed
    m->c = (rotated > 0xFF);
    
    // Store the rotated result in the accumulator
    m->a = rotated;
    
    // Increment the action flag at the index specified by the new A value
    RAM(ent_action_flag + m->a)++;
    
    // Update X register with player 1's current input
    m->x = RAM(player_1_input);
}

/* sub_a492 (bank 0 $A492-$A4E1) */
void b0_update_enemy_ai_approach_or_attack(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    m->x = x; m->c = c; m->v = v;
    b0_rotate_entity_attack_flag_and_increment_timer(m);
    x = m->x; c = m->c; v = m->v;
    a = RAM(ent_flags_4b2 + x);
    a &= 0x08;
    z = (a == 0);
    RAM(tmp_00) = a;
    if (!z) {
        RAM(ent_speed + x) = a;
        a = RAM(ent_field_5a2 + x);
        tmp = 0x30;
        c = (a >= tmp);
        if (c) {
            a = RAM(ent_x + x);
            tmp = (uint8_t)((a >> 1) | (c << 7));
            c = a & 1;
            a = tmp;
            tmp = (uint8_t)((a >> 1) | (c << 7));
            c = a & 1;
            a = tmp;
            tmp = (uint8_t)((a >> 1) | (c << 7));
            c = a & 1;
            a = tmp;
            a = 0x09;
            tmp = 0x00;
            sum = (unsigned)a + tmp + c;
            v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
            c = (sum > 0xFF);
            a = (uint8_t)sum;
            RAM(tmp_00) = a;
        }
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_update_stage1_ship_entity_z_and_vel_y(m);
        x = m->x; y = m->y; v = m->v;
        a = RAM(tmp_00);
        tmp = 0x08;
        c = (a >= tmp);
        z = (a == tmp);
        if (!z)
            goto L_A4CA;
        a = RAM(level_load_step);
        tmp = 0x03;
        c = (a >= tmp);
        z = (a == tmp);
        if (!z)
            goto L_A4D9;
        a = 0x60;
        z = (a == 0);
        RAM(ent_timer_584 + x) = a;
        if (!z)
            goto L_A4D9;
    }
L_A4CA:
    a = RAM(unknown_04fd + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xA471);
        return;
    }
    a = RAM(ent_flags_4b2 + x);
    a &= 0x02;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_update_entity_move_dir_and_speed(m);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_a761(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
L_A4D9:
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_clear_entity_flag_and_calc_x_distance(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = RAM(tmp_00);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_a4e5(m);
        return;
    }
    a = 0xC8;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_sub_a4e2(m);
}

/* sub_a4e2 (bank 0 $A4E2-$A4EA) */
void b0_apply_gravity_speed_and_floor_check(M6 *m) {
    b0_e_8ec7(m);
    b0_e_a4f0(m);
    b0_sub_89ad(m);
    return;
}

/* set_entity_speed_to_max (bank 0 $A4EB-$A4F7) */
void b0_set_entity_speed_to_max(M6 *m) {
    m->a = 0xC8;
    b0_e_8ec7(m);
    b0_sub_8f6a(m);
    m->a = 0xFD;
    b0_sub_ee2d(m);
    return;
}

/* update_entity_move_dir_and_speed (bank 0 $A4F8-$A55D) */
void b0_update_entity_move_dir_and_speed(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    if ((RAM(tmp_87) & 0x80) != 0)
        goto L_A524;
    a = RAM(ent_pos_x + x);
    tmp = 0x10;
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    tmp = 0x20;
    c = (a >= tmp);
    if (c)
        goto L_A524;
    a = RAM(ent_move_dir + x);
    if (((uint8_t)(a ^ RAM(ent_pos_x + x)) & 0x80) == 0)
        goto L_A524;
    a = RAM(ent_flags_4a3 + x);
    if ((uint8_t)(a & 0x10) != 0)
        goto L_A550;
L_A514:
    a = 0x38;
    m->a = a; m->c = c;
    b0_clear_entity_flag_bit5_and_reset_fields(m);
    c = m->c;
    a = RAM(ent_flags_4a3 + x);
    a |= 0x10;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ent_flags_4a3 + x) = a;
    m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_a4d6(m);
    return;
L_A524:
    y = 0xF0;
    a = RAM(ent_flags_4a3 + x);
    if ((uint8_t)(a & 0x10) != 0) {
        a = RAM(ent_field_000c);
        c = a & 1;
        a >>= 1;
        a &= 0x01;
        a |= 0x10;
        z = (a == 0);
        RAM(tmp_00) = a;
        if (!z)
            goto L_A540;
    }
    if ((RAM(tmp_87) & 0x80) != 0)
        goto L_A514;
    y = 0x80;
    a = 0xFF;
L_A540:
    a ^= RAM(ent_flags_4a3 + x);
    a &= 0x40;
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    RAM(ent_move_dir + x) = a;
    a = y;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ent_speed + x) = a;
    m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_a4dc(m);
    return;
L_A550:
    m->c = c;
    b0_clear_entity_flag_and_set_speed(m);
    c = m->c;
    a = RAM(ent_flags_4b2 + x);
    a &= 0xFD;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ent_flags_4b2 + x) = a;
    m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_a4d6(m);
}

/* update_stage1_ship_entity_z_and_flags (bank 0 $A55E-$A5A4) */
void b0_update_stage1_ship_entity_z_and_flags(M6 *m) {
    uint8_t v;

    b0_sub_efad(m);

    m->a = RAM(ent_z + m->y);
    m->a -= 0x20;
    m->z = (m->a == 0);
    m->n = (m->a >> 7) & 1;
    RAM(ent_z + m->x) = m->a;

    v = RAM(ent_flags_4a3 + m->y);
    v &= 0x20;
    v |= 0x40;
    RAM(zp_temp_1b) = v;

    v = RAM(ent_flags_4a3 + m->x);
    v &= 0x03;
    v |= RAM(zp_temp_1b);
    RAM(ent_flags_4a3 + m->x) = v;

    m->a = 0x18;
    m->y = 0;
    b0_e_c110(m);

    v = RAM(tmp_84 + m->x);
    v--;
    RAM(tmp_84 + m->x) = v;
    m->z = (v == 0);
    m->n = (v >> 7) & 1;

    if (!m->z) {
        m->a = 0x16;
        b0_sub_a702(m);
        return;
    }

    v = RAM(ent_flags_4a3 + m->x);
    v &= 0xDF;
    RAM(ent_flags_4a3 + m->x) = v;

    m->a = 0;
    RAM(unknown_0539 + m->x) = m->a;

    m->a = 0x11;
    b0_e_9476(m);

    m->a = 0x50;
    b0_sub_d266(m);

    m->a = 0x16;
    b0_sub_a702(m);
}

/* loc_a5a5 (bank 0 $A5A5-$A5AC) */
void b0_update_enemy_knockback_frame(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, v = m->v;
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_937e(m);
    x = m->x; y = m->y; c = m->c;
    a = 0x15;
    m->a = a; m->x = x; m->y = y; m->c = c;
    b0_sub_a702(m);
}

/* sub_a5b0 (bank 0 $A5B0-$A5ED) */
void b0_check_enemy_target_player_switch(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, tmp;
    if (RAM(ent_sprite_frame + x) != 0) {
        a = RAM(ent_field_593 + x);
        a &= 0x01;
        y = a;
        if ((RAM(player_lives + y) & 0x80) == 0) {
            a = RAM(rng_state);
            a ^= RAM(ent_x + x);
            if ((uint8_t)(a & 0x3F) != 0)
                goto L_A5EB;
            a = RAM(ent_flags_4b2 + y);
            c = (a >> 7) & 1;
            a = (uint8_t)(a << 1);
            if (((uint8_t)(a | RAM(ent_state_575 + y)) & 0x80) == 0)
                goto L_A5EB;
            a = y;
            a ^= 0x01;
            y = a;
            a = RAM(ent_flags_4b2 + y);
            c = (a >> 7) & 1;
            a = (uint8_t)(a << 1);
            if (((uint8_t)(a | RAM(ent_state_575 + y)) & 0x80) != 0)
                goto L_A5EB;
        }
        a = RAM(player_lives);
        if (((uint8_t)(a | RAM(player_lives + 1)) & 0x80) != 0)
            goto L_A5EB;
    }
    m->y = y; m->c = c;
    b0_check_entity_x_alignment_and_set_flag(m);
    y = m->y; c = m->c;
    a = 0x01;
    m->a = a; m->y = y; m->c = c; m->z = 0; m->n = 0;
    return;
L_A5EB:
    a = 0x00;
    m->a = a; m->y = y; m->c = c; m->z = 1; m->n = 0;
}

/* update_entity_move_dir_and_call_facing (bank 0 $A6D2-$A701) */
void b0_update_entity_move_dir_and_call_facing(M6 *m) {
    uint8_t tmp_b2_y = RAM(tmp_b2 + m->y);
    if ((tmp_b2_y & 0x40) == 0) {
        /* Set move direction based on bit 6 of entity flags */
        RAM(ent_move_dir + m->x) = (RAM(ent_flags_4a3 + m->x) & 0x40) << 1;

        /* Check lower nibble of entity HP */
        uint8_t hp_low = RAM(ent_hp + m->y) & 0x0F;
        if (hp_low >= 4) {
            m->a = 0x28;
        } else {
            m->y = 0x2A;
            RAM(ent_facing_dir + m->x) = 0;
            m->a = 0x2A;
        }
        b0_sub_d266(m);
    }

    /* Shift entity speed right to prepare flags for sub_ec40 */
    m->a = RAM(ent_speed + m->x);
    m->c = m->a & 1;
    m->a >>= 1;
    m->z = (m->a == 0);
    b0_sub_ec40(m);

    /* Load ROM lookup table value */
    m->a = bus_read(m, 0xA71A + m->y);
    b0_sub_a702(m);
    return;
}

/* sub_a702 (bank 0 $A702-$A705) */
void b0_set_entity_sprite_frame(M6 *m)
{
    uint8_t a = m->a, x = m->x;
    RAM(ent_sprite_frame + x) = a;
}

/* unknown_a706 (bank 0 $A706-$A719) */
void b0_check_enemy_target_in_attack_range(M6 *m) {
    b0_sub_a8a0(m);
    
    uint8_t val = RAM(tmp_b2 + m->y);
    val &= 0x08;
    m->a = val;
    m->z = (val == 0);
    m->n = (val & 0x80);
    
    if (m->z) return;
    
    m->a = RAM(ent_facing_dir + m->y);
    m->c = (m->a >= 0x30);
    m->z = (m->a == 0x30);
    m->n = (m->a & 0x80);
    
    if (!m->c) return;
    
    m->a = 0x30;
    m->z = 0;
    m->n = 0;
}

/* init_stage5_entity_and_call_handlers (bank 0 $A737-$A753) */
void b0_init_stage5_entity_and_call_handlers(M6 *m) {
    // Initialize unknown_0080 to 0x20
    RAM(unknown_0080) = 0x20;

    // Check bit 7 of the value at tmp_b2 + X
    uint8_t b2_val = RAM(tmp_b2 + m->x);
    if ((b2_val & 0x80) == 0) {
        // Set tmp_92 to 0x14
        RAM(tmp_92) = 0x14;

        // Call sub_ed40 with A=1
        m->a = 0x01;
        b0_sub_ed40(m);

        // If sub_ed40 returns with bit 7 clear, call sub_d4a9
        if ((m->a & 0x80) == 0) {
            b0_sub_d4a9(m);
        }
    }

    // Load Y from tmp_00 and fetch byte from ROM table at A71B
    m->y = RAM(tmp_00);
    m->a = bus_read(m, 0xA71B + m->y);
}

/* handle_entity_state_switch (bank 0 $A7C7-$A7D8) */
void b0_handle_entity_state_switch(M6 *m) {
    // If the negative flag is set, force A to 0x38 and dispatch.
    if (m->n) {
        m->a = 0x38;
        b0_sub_a7d9(m);
        return;
    }

    // Dispatch based on the current value of A.
    if (m->a == 0x22) {
        b0_sub_a7d9(m);
        return;
    }
    if (m->a == 0x25) {
        b0_e_a7bc(m);
        return;
    }

    // For any other value, set A to 0x18 if non-zero, else 0x38.
    m->a = m->a ? 0x18 : 0x38;
    b0_sub_a7d9(m);
}

/* sub_a7d9 (bank 0 $A7D9-$A86D) */
void b0_calc_entity_target_dx_dy_and_heading(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    tmp = RAM(tmp_1e);
    sum = ((unsigned)tmp << 1) | c;
    c = (tmp >> 7) & 1;
    tmp = (uint8_t)sum;
    RAM(tmp_1e) = tmp;
    if (!c)
        a ^= 0xFF;
    tmp = RAM(ent_x + y);
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(zp_temp_1b) = a;
    a = RAM(tmp_1c);
    tmp = RAM(ent_x_hi + y);
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(tmp_1c) = a;
    a = RAM(zp_temp_1b);
    tmp = RAM(ent_x + x);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(zp_temp_1b) = a;
    RAM(ent_stage_2_timer + 8) = a;
    a = RAM(tmp_1c);
    tmp = RAM(ent_x_hi + x);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(unknown_00d3) = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_handle_entity_hit_response(m);
    a = m->a; x = m->x; y = m->y; c = m->c;
    tmp = RAM(tmp_1d);
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(tmp_1d) = a;
    a = RAM(ent_flags_4b2 + x);
    a ^= 0xFF;
    a &= 0x08;
    if (a != 0) {
        a = RAM(ent_y + y);
        tmp = RAM(ent_y + x);
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        c = (sum < 0x100);
        a = (uint8_t)sum;
        RAM(zp_temp_1b) = a;
        RAM(ent_stage_2_timer + 10) = a;
        a = RAM(ent_y_hi + y);
        tmp = RAM(ent_y_hi + x);
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum < 0x100);
        a = (uint8_t)sum;
        z = (a == 0);
        n = (a >> 7) & 1;
        RAM(unknown_00d5) = a;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_handle_entity_hit_response(m);
        a = m->a; x = m->x;
        RAM(zp_temp_1b) = a;
        a = (uint8_t)(a << 1);
        a = (uint8_t)(a << 1);
        a = (uint8_t)(a + RAM(zp_temp_1b));
    }
    a = (uint8_t)(a + RAM(tmp_1d));
    y = a;
    RAM(tmp_87) = y;
    a = RAM(level_load_step);
    if (a == 0x04) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(ent_field_3c2 + x);
    if (a == 0x35) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    if (((0x87 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xA800 | ((0x87 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xA887 + y));
    z = (a == 0);
    RAM(ent_speed + x) = a;
    if (z) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    y = RAM(ent_field_3c2 + x);
    if (((0xE0 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x9B00 | ((0xE0 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x9BE0 + y));
    y = RAM(tmp_87);
    if ((uint8_t)(a & 0x08) != 0) {
        a = RAM(ent_player_dir + x);
        x = RAM(player_1_input);
        if ((x & 0x80) == 0)
            goto L_A864;
    }
    y = RAM(tmp_87);
    a = RAM(ent_field_3c2 + x);
    if (a != 0x4F) {
        if (a != 0x43)
            goto L_A867;
    }
    a = 0x30;
L_A864:
    RAM(ent_speed + x) = a;
L_A867:
    if (((0x6E + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xA800 | ((0x6E + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xA86E + y));
    RAM(ent_move_dir + x) = a;
    m->a = a; m->x = x; m->y = y;
}

/* clear_entity_flag_and_calc_x_distance (bank 0 $A8A0-$A8BC) */
void b0_clear_entity_flag_and_calc_x_distance(M6 *m)
{
    uint8_t a, x = m->x, y, c = m->c, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    a = RAM(ent_flags_4a3 + x);
    a &= 0xBF;
    RAM(ent_flags_4a3 + x) = a;
    a = RAM(ent_field_593 + x);
    a &= 0x01;
    y = a;
    a = RAM(ent_x + y);
    tmp = RAM(ent_x + x);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    c = (sum < 0x100);
    a = (uint8_t)sum;
    a = RAM(ent_x_hi + y);
    tmp = RAM(ent_x_hi + x);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8a3b(m);
}

/* handle_entity_hit_response (bank 0 $A8C9-$A9AA) */
void b0_handle_entity_hit_response(M6 *m) {
    RAM(tmp_1c) = m->a;
    RAM(tmp_1e) = m->a;

    if (m->n) {
        m->a ^= 0xFF;
        m->z = (m->a == 0);
        m->n = (m->a & 0x80);
        if (!m->z) goto LA8F6;
        m->a = RAM(zp_temp_1b);
        m->a ^= 0xFF;
        m->z = (m->a == 0);
        m->n = (m->a & 0x80);
        goto LA8DE;
    } else {
        if (!m->z) goto LA8F6;
        m->a = RAM(zp_temp_1b);
    }

LA8DE:
    {
        uint8_t cmp_a = m->a;
        m->c = (cmp_a >= 0x04) ? 1 : 0;
        m->z = (cmp_a == 0x04) ? 1 : 0;
        m->n = ((cmp_a - 0x04) & 0x80) ? 1 : 0;
    }
    if (!m->c) goto LA8F3;

    {
        uint8_t cmp_a = m->a;
        m->c = (cmp_a >= 0x38) ? 1 : 0;
        m->z = (cmp_a == 0x38) ? 1 : 0;
        m->n = ((cmp_a - 0x38) & 0x80) ? 1 : 0;
    }
    m->a = 0x02;
    m->z = 0; m->n = 0;
    if (m->c) goto LA8EA;

    m->a = 0x01;
    m->z = 0; m->n = 0;
    goto LA8EA;

LA8EA:
    {
        uint8_t val_1e = RAM(tmp_1e);
        uint8_t new_c = (val_1e >> 7) & 1;
        uint8_t new_val_1e = (val_1e << 1) | m->c;
        RAM(tmp_1e) = new_val_1e;
        m->c = new_c;
        m->z = (new_val_1e == 0) ? 1 : 0;
        m->n = (new_val_1e & 0x80);
    }
    if (!m->c) goto LA8F2;

    m->a ^= 0xFF;
    m->z = (m->a == 0);
    m->n = (m->a & 0x80);
    {
        uint8_t old_a = m->a;
        uint8_t old_c = m->c;
        uint16_t sum = (uint16_t)old_a + old_c;
        m->a = (uint8_t)sum;
        m->c = (sum > 0xFF) ? 1 : 0;
        m->v = ((old_a ^ (uint8_t)sum) & ((uint8_t)old_c ^ (uint8_t)sum) & 0x80) ? 1 : 0;
        m->z = (m->a == 0) ? 1 : 0;
        m->n = (m->a & 0x80);
    }
    goto LA8F2;

LA8F2:
    return;

LA8F3:
    m->a = 0x00;
    m->z = 1; m->n = 0;
    goto LA8F5;

LA8F5:
    return;

LA8F6:
    m->a = 0x02;
    m->z = 0; m->n = 0;
    goto LA8EA;

    // Note: The remaining instructions in the listing ($A8FA-$A9AA) are unreachable from the entry point $A8C9.
}

/* check_camera_x_hi_and_call_handlers (bank 0 $A9B4-$A9CA) */
void b0_check_camera_x_hi_and_call_handlers(M6 *m) {
    m->y = RAM(unknown_008e);
    m->z = (m->y == 0);
    m->n = (m->y & 0x80);

    if (m->y != 0) {
        b0_e_cad7(m);
        return;
    }

    // cmp #$08
    m->c = (m->a >= 0x08);
    m->z = (m->a == 0x08);
    m->n = (m->a & 0x80);

    if (m->c) {
        b0_e_cad7(m);
        return;
    }

    // txa
    m->a = m->x;
    m->z = (m->a == 0);
    m->n = (m->a & 0x80);

    // adc #$03
    uint8_t old_a = m->a;
    uint16_t sum = (uint16_t)m->a + 0x03 + m->c;
    m->a = (uint8_t)sum;
    m->v = ((old_a ^ m->a) & (old_a ^ 0x03) & 0x80) != 0;
    m->c = (sum > 0xFF);
    m->z = (m->a == 0);
    m->n = (m->a & 0x80);

    // tay
    m->y = m->a;
    m->z = (m->y == 0);
    m->n = (m->y & 0x80);

    // lda #$B0
    m->a = 0xB0;
    m->z = 0;
    m->n = (0xB0 & 0x80) != 0;

    b0_e_efb6(m);
    b0_e_b968(m);
}

/* calc_entity_z_height_and_apply_offset (bank 0 $AA0E-$AA2A) */
void b0_calc_entity_z_height_and_apply_offset(M6 *m)
{
    uint8_t a, x = m->x, c = 0, z = 0, n = 0, tmp;
    unsigned sum;
    a = RAM(ent_y + x);
    tmp = RAM(ent_z + x);
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(zp_temp_1b) = a;
    a = RAM(ent_y_hi + x);
    tmp = RAM(ent_z_hi + x);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    a = (uint8_t)sum;
    RAM(tmp_1c) = a;
    a = RAM(zp_temp_1b);
    tmp = RAM(camera_y_lo);
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(zp_temp_1b) = a;
    a = RAM(tmp_1c);
    tmp = RAM(camera_y_hi);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    c = (sum < 0x100);
    a = (uint8_t)sum;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->c = c; m->z = z; m->n = n;
}

/* update_ship_entity_state_and_input (bank 0 $AB1A-$ABB1) */
void b0_update_ship_entity_state_and_input(M6 *m) {
    /* $AB1A */
    m->a = RAM(level_load_step);
    if (m->a != 0x02) {
        b0_sub_9280(m);
    }
    /* $AB23 */
    b0_sub_9c89(m);

    /* $AB26 */
    m->a = RAM(ent_facing_dir + m->x);
    if (m->a < 0x30) {
        goto LAB97;
    }

    /* $AB2D */
    m->a = RAM(unknown_04fd + m->x);
    if (m->a != 0) {
        goto LAB73;
    }

    /* $AB32 */
    m->a = RAM(joy_pressed + m->x);
    m->a &= 0x40;
    m->a <<= 1;
    if (m->a != 0) {
        goto LAB4B;
    }

    /* $AB39 */
    m->a = RAM(joy_held + m->x);
    m->a &= 0x08;
    if (m->a == 0) {
        goto LAB54;
    }

    /* $AB3F */
    m->a = RAM(level_load_step);
    if (m->a == 0x03 || m->a == 0x05) {
        goto LAB62;
    }
    m->a = 0x02;

LAB4B:
    /* $AB4B */
    m->a |= RAM(ent_player_state + m->x);
    m->a <<= 1;
    m->c = 0;
    m->a += 0x5A;
    m->c = (m->a < 0x5A);
    if (m->a != 0) {
        goto LAB6B;
    }

LAB54:
    /* $AB54 */
    m->a = RAM(level_load_step);
    if (m->a == 0x02 || m->a == 0x08) {
        goto LAB97;
    }
    m->a = RAM(joy_held + m->x);
    if ((m->a & 0x80) == 0) {
        goto LAB97;
    }

LAB62:
    /* $AB62 */
    m->a = 0x26;
    m->y = RAM(ent_player_state + m->x);
    if (m->y != 0) {
        m->a = 0x32;
    }

LAB6B:
    /* $AB6B */
    b0_sub_d266(m);
    m->a = 0;
    RAM(ent_speed + m->x) = 0;

LAB73:
    /* $AB73 */
    m->a = RAM(joy_held + m->x);
    m->a &= 0x08;
    if (m->a == 0) {
        goto LAB84;
    }
    m->a = RAM(unknown_03d1 + m->x);
    if (m->a == 0x47 || m->a == 0x49) {
        goto LABAF;
    }

LAB84:
    /* $AB84 */
    m->a = 0x03;
    b0_sub_d282(m);
    m->a = 0xFC;
    b0_sub_ee2d(m);
    goto LABAC;

LAB97:
    /* $AB97 */
    m->a = RAM(joy_held + m->x);
    m->a &= 0x03;
    if (m->a == 0) {
        goto LABA9;
    }
    m->y = m->a;
    m->a = bus_read(m, 0xCAB0 + m->y);
    RAM(ent_move_dir + m->x) = m->a;
    b0_sub_8a22(m);
    m->a = 0x40;

LABA9:
    /* $ABA9 */
    RAM(ent_speed + m->x) = m->a;

LABAC:
    /* $ABAC */
    b0_sub_8f6a(m);

LABAF:
    /* $ABAF */
    b0_e_b842(m);
    return;
}

/* sub_abb2 (bank 0 $ABB2-$ABB9) */
void b0_clear_player_flag_bit4_and_step_abfa(M6 *m) {
    m->a = 0xEF;
    b0_e_9d63(m);
    b0_e_abfa(m);
}

/* sub_ac92 (bank 0 $AC92-$AD6E) */
void b0_update_player_accel_decel_and_turn(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(ent_move_dir + x);
    if (((uint8_t)(a ^ RAM(ent_facing_dir_2 + y)) & 0x80) != 0)
        goto L_ACFF;
    if (RAM(ent_state_5bd + x) == 0) {
        a = RAM((uint8_t)(joy_held + x));
        a &= 0x03;
        if (a == 0)
            goto L_ACB4;
        tmp = (uint8_t)((a >> 1) | (c << 7));
        c = a & 1;
        a = tmp;
        tmp = (uint8_t)((a >> 1) | (c << 7));
        a = tmp;
        if (((uint8_t)(a ^ RAM(ent_move_dir + x)) & 0x80) == 0) {
            a = 0x02;
            if (a != 0)
                goto L_ACB6;
        }
        a = 0x0A;
        if (a != 0)
            goto L_ACB6;
    }
L_ACB4:
    a = 0x06;
L_ACB6:
    tmp = RAM(ent_speed + x);
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    if (!c) {
        tmp = RAM(unknown_00d3);
        c = (a >= tmp);
        if (!c)
            goto L_ACC2;
    }
    a = RAM(unknown_00d3);
L_ACC2:
    RAM(ent_speed + x) = a;
L_ACC5:
    a = RAM(ent_field_548 + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z) {
        a = RAM(unknown_04fd + x);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            jump_to(m, 0xAD74);
            return;
        }
        y = RAM(unknown_00e5 + 3);
        a = RAM(ent_z + y);
        a &= 0x01;
        c = (a >> 7) & 1;
        a = (uint8_t)(a << 1);
        z = (a == 0);
        if (z) {
            a = RAM((uint8_t)(joy_held + x));
            a &= 0x03;
            z = (a == 0);
            n = (a >> 7) & 1;
            if (z) {
                m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
                jump_to(m, 0xAD74);
                return;
            }
        }
        y = a;
        a = RAM(ent_facing_dir_5 + x);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            jump_to(m, 0xAD74);
            return;
        }
        a = RAM(ent_flags_4a3 + x);
        a &= 0xBF;
        RAM(ent_flags_4a3 + x) = a;
        if (((0xB0 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xCA00 | ((0xB0 + y) & 0xFF)));
        a = bus_read(m, (uint16_t)(0xCAB0 + y));
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_8a3b(m);
        a = m->a; c = m->c; z = m->z; n = m->n; v = m->v;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xAD74);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_sub_8f6a(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_update_entity_vel_y_from_joystick_and_y_diff(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    jump_to(m, 0xAD74);
    return;
L_ACFF:
    if (RAM(ent_state_5bd + x) == 0) {
        a = RAM(ent_field_50c + y);
        tmp = 0x78;
        c = (a >= tmp);
        if (c) {
            if (a == 0x90) {
                tmp = RAM(ent_speed + x);
                tmp >>= 1;
                RAM(ent_speed + x) = tmp;
            }
            a = RAM(ent_speed + x);
            tmp = 0x20;
            c = (a >= tmp);
            if (!c)
                goto L_AD64;
            a = 0xEE;
            if (c)
                goto L_AD3F;
        }
        a = RAM((uint8_t)(joy_held + x));
        a &= 0x03;
        if (a == 0)
            goto L_AD3D;
        tmp = (uint8_t)((a >> 1) | (c << 7));
        c = a & 1;
        a = tmp;
        tmp = (uint8_t)((a >> 1) | (c << 7));
        c = a & 1;
        a = tmp;
        if (((uint8_t)(a ^ RAM(ent_move_dir + x)) & 0x80) == 0)
            goto L_AD39;
        y = RAM(unknown_00e5);
        if (RAM(ent_x + y) != 0)
            goto L_AD35;
    }
    a = 0xFE;
    if (a != 0)
        goto L_AD3F;
L_AD35:
    a = 0xFB;
    if (a != 0)
        goto L_AD3F;
L_AD39:
    a = 0xF3;
    if (a != 0)
        goto L_AD3F;
L_AD3D:
    a = 0xF7;
L_AD3F:
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_update_entity_speed(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    if (RAM(ent_speed + x) != 0)
        goto L_AD6C;
    if (RAM(ent_field_548 + x) == 0) {
        a = RAM(tmp_93);
        tmp = 0x02;
        c = (a >= tmp);
        if (c)
            goto L_AD64;
        a = RAM((uint8_t)(joy_held + x));
        a &= 0x03;
        if (a == 0)
            goto L_AD6C;
        y = a;
        RAM(ent_speed + x) = 0x80;
        if (((0xB0 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xCA00 | ((0xB0 + y) & 0xFF)));
        a = bus_read(m, (uint16_t)(0xCAB0 + y));
        goto L_AD69;
    }
L_AD64:
    a = RAM(ent_move_dir + x);
    a ^= 0x80;
L_AD69:
    RAM(ent_move_dir + x) = a;
L_AD6C:
    goto L_ACC5;
}

/* sub_ad7c (bank 0 $AD7C-$AD8F) */
void b0_apply_player_jump_vel_from_flag_4b2(M6 *m) {
    uint8_t y = 0xB0;
    uint8_t a = RAM(tmp_b2 + m->x);
    a &= 0x04;
    a ^= 0x04;
    if (a) {
        m->a = a;
    } else {
        m->a = 0x06;
        y = 0xA0;
    }
    m->y = y;
    RAM(zp_temp_1b) = y;
    b0_e_8ed1(m);
}

/* sub_ad90 (bank 0 $AD90-$AD92) */
void b0_jmp_player_air_or_hurt_handler(M6 *m) {
    b0_e_ae3a(m);
}

/* loc_ad93 (bank 0 $AD93-$ADAC) */
void b0_update_player_hurt_or_knockback(M6 *m) {
    m->a = 0;
    m->z = 1;
    m->n = 0;
    RAM(unknown_05b5 + m->x) = m->a;

    m->a = RAM(ent_is_boss + m->x);
    m->z = (m->a == 0);
    m->n = (m->a >> 7);
    if (m->z) {
        goto LADA0;
    }
    b0_sub_bf3b(m);

LADA0:
    m->a = RAM(ent_field_548 + m->x);
    m->z = (m->a == 0);
    m->n = (m->a >> 7);

    m->y = RAM(ent_state_5bd + m->x);
    m->z = (m->y == 0);
    m->n = (m->y >> 7);
    if (!m->z) {
        b0_loc_adba(m);
        return;
    }

    m->y = RAM(ent_is_boss + m->x);
    m->z = (m->y == 0);
    m->n = (m->y >> 7);
    if (m->z) {
        b0_sub_ad90(m);
        return;
    }

    b0_code_adad(m);
}

/* loc_adad (bank 0 $ADAD-$ADB9) */
void b0_select_player_boss_hurt_anim_speed(M6 *m)
{
    uint8_t a = m->a, x = m->x, y, c = m->c, z = 0, n = 0, tmp;
    y = RAM(ent_state_575 + x);
    z = (y == 0);
    n = (y >> 7) & 1;
    if (n) {
        m->a = a; m->y = y; m->c = c; m->z = z; m->n = n;
        b0_sub_ad90(m);
        return;
    }
    tmp = 0x20;
    c = (a >= tmp);
    a = 0x03;
    if (c) {
        m->a = a; m->y = y; m->c = c;
        b0_loc_adba(m);
        return;
    }
    a = 0x0F;
    m->a = a; m->y = y; m->c = c;
    b0_loc_adba(m);
}

/* loc_adba (bank 0 $ADBA-$AE14) */
void b0_update_player_boss_platform_hurt_state(M6 *m)
{
    uint8_t a = m->a, x = m->x, y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    y = RAM(ent_state_5bd + x);
    z = (y == 0);
    n = (y >> 7) & 1;
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_loc_ae29(m);
        return;
    }
    a = y;
    if (RAM(ent_is_boss + x) != 0) {
        RAM(ent_field_548 + x) = a;
        y = RAM(ent_state_575 + x);
        z = (y == 0);
        n = (y >> 7) & 1;
        if (n) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_8eab(m);
            x = m->x; y = m->y; c = m->c; v = m->v;
        }
        a = RAM(game_timer);
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_code_dc6c(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = RAM(ent_state_5bd + x);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            jump_to(m, 0xAE2C);
            return;
        }
    }
    m->a = a; m->x = x; m->c = c; m->v = v;
    b0_sub_89ad(m);
    x = m->x; v = m->v;
    a = 0x18;
    tmp = RAM(ent_state_575 + x);
    c = (a >= tmp);
    if (c)
        RAM(ent_state_575 + x) = a;
    m->x = x; m->c = c; m->v = v;
    b0_update_entity_speed_from_x_diff_and_level_load(m);
    x = m->x; c = m->c; v = m->v;
    RAM(ent_state_5bd + x)--;
    y = RAM(ent_is_boss + x);
    if (y == 0) {
        if ((RAM(ent_state_575 + x) & 0x80) == 0) {
            a = RAM(ent_flags_4b2 + x);
            if ((uint8_t)(a & 0x08) != 0)
                goto L_AE12;
        }
        RAM(ent_speed + x) = 0xA0;
        a = RAM(game_timer);
        a &= 0x02;
        z = (a == 0);
        n = (a >> 7) & 1;
        if (z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_ba3f(m);
            return;
        }
        y = RAM(ent_player_state + x);
        if (((0x90 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xAC00 | ((0x90 + y) & 0xFF)));
        a = bus_read(m, (uint16_t)(0xAC90 + y));
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_ba3f(m);
        return;
    }
L_AE12:
    a = RAM(ent_state_5bd + x);
    m->a = a; m->x = x; m->y = y; m->v = v;
    b0_loc_ae15(m);
}

/* loc_ae15 (bank 0 $AE15-$AE23) */
void b0_select_player_boss_hurt_blink_frame(M6 *m)
{
    uint8_t a = m->a, x = m->x, c = 0, z = 0, n = 0, tmp;
    tmp = 0x20;
    c = (a >= tmp);
    if (!c) {
        m->a = a; m->c = c;
        b0_loc_ae32(m);
        return;
    }
    a &= 0x02;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        a = 0x42;
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!z) {
            m->a = a; m->c = c; m->z = z; m->n = n;
            b0_sub_ae24(m);
            return;
        }
    }
    RAM(ent_sprite_frame + x) = a;
    m->a = a; m->c = c; m->z = z; m->n = n;
    b0_sub_ae24(m);
}

/* sub_ae24 (bank 0 $AE24-$AE26) */
void b0_jump_player_combat_finish_b003(M6 *m) {
    // Unconditional jump to $B003 (e_b003)
    b0_e_b003(m);
    return;
}

/* loc_ae29 (bank 0 $AE29-$AE31) */
void b0_apply_player_floor_and_speed_after_hurt(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, z = m->z, n = m->n, v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_ecc7(m);
    a = m->a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_89ad(m);
    a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_update_entity_speed_from_x_diff_and_level_load(m);
    a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_loc_ae32(m);
}

/* loc_ae32 (bank 0 $AE32-$AEED) */
void b0_update_player_airborne_physics_and_fall(M6 *m)
{
    uint8_t a, x = m->x, y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    y = RAM(ent_player_state + x);
    a = bus_read(m, (uint16_t)(0xAE27 + y));
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_sub_ae24(m);
        return;
    }
    if (RAM(unknown_05bf + x) == 0) {
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_8f6a(m);
        x = m->x; y = m->y; v = m->v;
        a = RAM(unknown_0539 + x);
        c = (a >> 7) & 1;
        a = (uint8_t)(a << 1);
        n = (a >> 7) & 1;
        if (!n)
            goto L_AEA3;
        a = RAM(ent_field_548 + x);
        tmp = 0x40;
        c = (a >= tmp);
        if (c) {
            RAM(ent_state_575 + x) = 0x81;
            a = RAM(ent_x + x);
            tmp = RAM(camera_x_lo);
            sum = (unsigned)a - tmp - (unsigned)(1 - c);
            c = (sum < 0x100);
            a = (uint8_t)sum;
            a = RAM(ent_x_hi + x);
            tmp = RAM(camera_x_hi);
            sum = (unsigned)a - tmp - (unsigned)(1 - c);
            v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
            c = (sum < 0x100);
            a = (uint8_t)sum;
            if (c) {
                a = RAM(ent_move_dir + x);
                z = (a == 0);
                n = (a >> 7) & 1;
                m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
                b0_e_8f6d(m);
                x = m->x; y = m->y; c = m->c; v = m->v;
                a = RAM(ent_height + x);
                if (a != 0)
                    goto L_AE90;
                a = RAM(ent_hp + x);
                tmp = 0x10;
                sum = (unsigned)a - tmp;
                v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
                c = (sum < 0x100);
                a = (uint8_t)sum;
                if (!c)
                    a = x;
                RAM(ent_hp + x) = a;
                RAM(player_hit_cnt)++;
                RAM(ent_vel_y + x) = 0x03;
                RAM(ent_field_548 + x) = 0xC8;
                a = 0x81;
                RAM(ent_move_dir + x) = a;
                RAM(ent_state_575 + x) = a;
                a = 0xFC;
                RAM(ent_speed + x) = a;
            }
L_AE90:
            goto L_AEBC;
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_update_entity_state_and_movement(m);
            return;
        }
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_update_entity_speed_from_x_diff_and_level_load(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_check_stage2_ship_entity_flag_and_call_handler(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        m->x = x; m->c = c; m->v = v;
        b0_calc_entity_z_offset_and_clear_if_low(m);
        c = m->c; v = m->v;
        a = 0x0A;
        if (a != 0)
            goto L_AECB;
    }
L_AEA3:
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_update_entity_speed_from_x_diff_and_level_load(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = RAM(unknown_05bf + x);
    if (a != 0) {
        a = RAM(level_load_step);
        tmp = 0x06;
        c = (a >= tmp);
        z = (a == tmp);
        n = (((uint8_t)(a - tmp)) >> 7) & 1;
        if (!z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_update_entity_state_and_movement(m);
            return;
        }
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_8f6a(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = 0xC0;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_8ec7(m);
        a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_update_entity_state_and_movement(m);
        return;
    }
L_AEBC:
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_ad7c(m);
    a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_89ad(m);
    x = m->x; y = m->y; v = m->v;
    a = RAM(ent_field_548 + x);
    tmp = 0x40;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_update_entity_state_and_movement(m);
        return;
    }
    a = 0x00;
L_AECB:
    if (RAM(ent_player_state + x) != 0) {
        tmp = 0x05;
        sum = (unsigned)a + tmp;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        a = (uint8_t)sum;
    }
    y = a;
    a = RAM(ent_field_548 + x);
    tmp = bus_read(m, (uint16_t)(0xAEF2 + y));
    if (a >= tmp)
        y++;
    a = RAM(ent_flags_4a3 + x);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    if (((uint8_t)(a ^ RAM(ent_move_dir + x)) & 0x80) != 0) {
        y++;
        y++;
    }
    a = bus_read(m, (uint16_t)(0xAEEE + y));
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_b003(m);
}

/* update_entity_state_and_movement (bank 0 $AF02-$B008) */
void b0_update_entity_state_and_movement(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, z = m->z, n = m->n, v = m->v, tmp;
    uint8_t stk[16];
    int sp = 0;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_ecd4(m);
    x = m->x; y = m->y; v = m->v;
    a = RAM(ent_field_548 + x);
    tmp = 0x78;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        RAM(ent_field_548 + x) = 0x01;
        if ((RAM(ent_state_575 + x) & 0x80) != 0)
            goto L_AF23;
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_process_entity_state_and_handle_death(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = 0x08;
        RAM(ent_state_575 + x) = a;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_89ad(m);
        return;
    }
L_AF23:
    if (RAM(ent_facing_dir_5 + 10 + x) != 0) {
        a = RAM(ent_field_548 + x);
        tmp = 0xE0;
        c = (a >= tmp);
        z = (a == tmp);
        if (z) {
            a = 0xBE;
            m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
            b0_sub_ecb6(m);
            x = m->x; v = m->v;
        }
        y = RAM(ent_player_state + x);
        a = bus_read(m, (uint16_t)(0xAF21 + y));
        RAM(ent_state_575 + x) = a;
        tmp = 0x01;
        c = (y >= tmp);
        y = 0x7A;
        if (!c) {
            y = 0x00;
            a = RAM(ent_field_548 + x);
            if (a < 0xC0) {
                stk[sp++] = a;
                a = 0xBD;
                m->a = a; m->x = x; m->y = y; m->v = v;
                b0_load_player_action_data_and_decrement_timer(m);
                x = m->x; v = m->v;
                a = stk[--sp];
                a >>= 1;
                a >>= 1;
                a &= 0x03;
                y = a;
                RAM(ent_speed + x) = 0x40;
            }
            a = bus_read(m, (uint16_t)(0x8A86 + y));
            RAM(ent_flags_4a3 + x) = a;
            a = bus_read(m, (uint16_t)(0x8A8A + y));
            y = a;
        }
    } else {
        if (RAM(unknown_05bf + x) != 0) {
            a = RAM(level_load_step);
            tmp = 0x06;
            c = (a >= tmp);
            z = (a == tmp);
            if (z) {
                RAM(ent_speed + x)++;
                RAM(ent_speed + x)++;
                RAM(ent_z + x)++;
                a = RAM(game_timer);
                tmp = (uint8_t)((a >> 1) | (c << 7));
                c = a & 1;
                a = tmp;
                if (!c)
                    goto L_AF90;
                a = RAM(ent_vel_y + x);
                if ((a & 0x80) == 0)
                    goto L_AF8D;
                a = 0xFF;
                RAM(ent_vel_y + x) = a;
            }
L_AF8D:
            RAM(unknown_05bf + x)--;
L_AF90:
            m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
            b0_sub_89ad(m);
            x = m->x; y = m->y; c = m->c; v = m->v;
            a = 0xBB;
            m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
            b0_load_player_action_data_and_decrement_timer(m);
            x = m->x; c = m->c; v = m->v;
            a = 0xC1;
            m->a = a; m->x = x; m->c = c; m->v = v;
            b0_sub_9468(m);
            x = m->x; v = m->v;
            y = 0x54;
            goto L_B002;
        }
        a = RAM(ent_field_548 + x);
        tmp = 0xC8;
        c = (a >= tmp);
        if (!c) {
            if (a == 0xA2) {
                a = RAM(ent_flags_4a3 + x);
                if ((uint8_t)(a & 0x20) == 0)
                    goto L_AFC2;
                a = RAM(level_load_step);
                a ^= 0x09;
                if (a != 0)
                    goto L_AFC2;
                RAM(ent_flags_4a3 + x) = a;
                RAM(ent_hp + x) = 0x37;
            }
L_AFC2:
            a = RAM(unknown_03b6 + x);
            tmp = 0x15;
            c = (a >= tmp);
            z = (a == tmp);
            if (z)
                goto L_AFD6;
            tmp = 0x30;
            c = (a >= tmp);
            z = (a == tmp);
            if (z)
                goto L_AFD6;
            tmp = 0x7A;
            c = (a >= tmp);
            z = (a == tmp);
            if (z)
                goto L_AFD6;
        }
        a = RAM(ent_height + x);
        z = (a == 0);
        if (!z)
            goto L_AFF3;
L_AFD6:
        m->x = x; m->c = c; m->z = z;
        b0_bounce_ent_vel_y_half(m);
        c = m->c; z = m->z;
        if (z) {
            m->x = x; m->y = y; m->c = c; m->v = v;
            b0_sub_ef72(m);
            x = m->x; y = m->y; c = m->c; v = m->v;
            m->x = x; m->y = y; m->c = c; m->v = v;
            b0_sub_ef87(m);
            x = m->x; v = m->v;
        }
        y = 0x7A;
        if (RAM(ent_player_state + x) != 0)
            goto L_B002;
        y = 0x15;
        if (RAM(ent_state_575 + x) != 0)
            goto L_B002;
        y = 0x30;
        if (y != 0)
            goto L_B002;
L_AFF3:
        y = 0x13;
        if (RAM(ent_player_state + x) != 0)
            y = 0x7D;
        if ((RAM(ent_vel_y + x) & 0x80) == 0)
            goto L_B002;
        y++;
    }
L_B002:
    a = y;
    RAM(unknown_03b6 + x) = a;
    m->a = a; m->x = x; m->y = y; m->v = v;
    b0_process_entity_state_and_handle_death(m);
}

/* sub_b009 (bank 0 $B009-$B00B) */
void b0_jmp_player_attack_and_jump_input(M6 *m) {
    b0_loc_b291(m);
}

/* init_ship_entity_state (bank 0 $B00C-$B036) */
void b0_init_ship_entity_state(M6 *m) {
    uint8_t a = m->a;
    uint8_t x = m->x;
    uint8_t y = m->y;

    // Store entity state and clear its unknown_04fd entry
    RAM(ent_state + y) = a;
    RAM(unknown_04fd + y) = 0;

    // Set player action and unknown_0539 based on x and y (8-bit wrap)
    RAM(ent_player_action + y) = (uint8_t)(x + 0x21);
    RAM(unknown_0539 + x) = (uint8_t)(y + 0x21);

    // Adjust x: becomes 0 if it was 1, otherwise becomes 1
    x = (x == 1) ? 0 : 1;

    // Compute masked XOR value using the previous y+0x21 result
    a = (uint8_t)((uint8_t)(y + 0x21) ^ RAM(unknown_0539 + x));
    a &= 0x1F;

    // If result is zero, clear both entries at the new x index
    if (a == 0) {
        RAM(unknown_04fd + x) = 0;
        RAM(unknown_0539 + x) = 0;
    }

    // Return player 1 input in x
    x = RAM(player_1_input);
    m->x = x;
    m->y = y;
}

/* check_entity_state_and_call_hit_response (bank 0 $B037-$B07B) */
void b0_check_entity_state_and_call_hit_response(M6 *m) {
    uint8_t x = m->x;

    // If entity state bit 7 is clear, handle and return
    if ((RAM(ent_state_575 + x) & 0x80) == 0) {
        b0_sub_b009(m);
        return;
    }

    // If unknown_00da is non-zero, handle and return
    if (RAM(unknown_00da) != 0) {
        b0_e_b08d(m);
        return;
    }

    // Shift unknown_0539[x] left; if bit 7 is clear, handle and return
    m->a = RAM(unknown_0539 + x);
    m->a = (m->a << 1) & 0xFF;
    if ((m->a & 0x80) == 0) {
        b0_e_b083(m);
        return;
    }

    // If ent_z_hi bit 7 is set, handle and return
    if ((RAM(ent_z_hi + x) & 0x80) != 0) {
        b0_e_b090(m);
        return;
    }

    // Decrement timer at $00D7
    m->a = RAM(0xD7);
    if (m->a == 0) {
        b0_sub_b080(m);
        return;
    }
    m->a = (m->a - 1) & 0xFF;
    RAM(0xD7) = m->a;

    // If decremented timer has bit 7 set, toggle bit 1 of camera_x_lo
    if ((m->a & 0x80) != 0) {
        RAM(camera_x_lo) ^= 2;
    }

    // Call auxiliary routines
    b0_e_8eab(m);
    b0_sub_bf3b(m);

    // Prepare arguments for e_c110
    m->y = 0;
    m->a = 8;
    b0_e_c110(m);

    // Fetch entity state and position
    m->y = RAM(ent_player_state + x);
    m->a = RAM(ent_pos_x + x);

    // Select ROM table based on position relative to 0xE4
    if (m->a < 0xE4) {
        m->a = bus_read(m, 0xB07E + m->y);
    } else {
        m->a = bus_read(m, 0xB07C + m->y);
    }

    // Store result and call final routine
    RAM(unknown_03b6 + x) = m->a;
    b0_sub_9c89(m);
}

/* handle_player_hit_response (bank 0 $B080-$B165) */
void b0_handle_player_hit_response(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    RAM(ent_z_hi + x)--;
    a = RAM(ent_state_575 + x);
    RAM(ent_state_575 + x)--;
    tmp = 0x80;
    c = (a >= tmp);
    z = (a == tmp);
    if (!z) {
        m->a = a; m->x = x; m->y = y;
        b0_update_entity_speed_from_x_diff_and_level_load(m);
        return;
    }
    a = 0x00;
    RAM(ent_field_548 + x) = a;
    RAM(ent_hit_state + x) = a;
    RAM(ent_facing_dir_5 + 10 + x) = a;
    RAM(unknown_04fd + x) = a;
    RAM(ent_stage_2_timer + 13) = a;
    tmp = (uint8_t)(RAM((uint8_t)(player_lives + x)) - 1);
    RAM((uint8_t)(player_lives + x)) = tmp;
    z = (tmp == 0);
    n = (tmp >> 7) & 1;
    if (n) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_clear_entity_collision_buffer(m);
        a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xD21B);
        return;
    }
    a = RAM(level_load_step);
    tmp = 0x02;
    c = (a >= tmp);
    z = (a == tmp);
    if (!z)
        goto L_B12E;
    y = RAM(unknown_00e5);
    if (y != 0) {
        a = RAM(ent_speed + y);
        if ((uint8_t)(a | RAM(ent_move_dir + y)) == 0)
            goto L_B0D9;
        if (RAM(ent_is_boss + x) == 0)
            goto L_B0D9;
        a = 0x00;
        tmp = RAM(camera_y_lo);
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        c = (sum < 0x100);
        a = (uint8_t)sum;
        RAM(ent_z + x) = a;
        a = 0x40;
        tmp = RAM(camera_y_hi);
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum < 0x100);
        a = (uint8_t)sum;
        RAM(ent_z_hi + x) = a;
        a = 0x24;
        z = (a == 0);
        RAM(ent_timer_584 + x) = a;
        RAM(ent_speed + x) = a;
        if (!z)
            goto L_B151;
    }
L_B0D9:
    a = RAM(camera_y_hi);
    a ^= 0x3F;
    RAM(ent_z_hi + x) = a;
    a = RAM(ent_flags_4b2 + x);
    if ((uint8_t)(a & 0x08) == 0)
        goto L_B0EB;
L_B0E7:
    a = 0xA1;
    z = (a == 0);
    if (!z)
        goto L_B119;
L_B0EB:
    a = RAM(camera_y_hi);
    tmp = 0x15;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (z) {
        a = 0x40;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_9cb9(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = 0x60;
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!z)
            goto L_B119;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_9cbc(m);
    x = m->x; c = m->c; v = m->v;
    RAM(ent_z + x) = 0x3E;
    a = 0x28;
L_B104:
    RAM(stage_counter) = a;
    m->a = a; m->x = x; m->c = c; m->v = v;
    b0_set_ent_x_from_camera_plus_a(m);
    a = m->a; c = m->c; v = m->v;
    m->a = a; m->x = x; m->c = c; m->v = v;
    b0_sub_89ad(m);
    x = m->x; v = m->v;
    y = RAM(unknown_00cd);
    tmp = 0x01;
    c = (y >= tmp);
    z = (y == tmp);
    if (!z)
        goto L_B11E;
    if (RAM(ent_is_boss + x) != 0)
        goto L_B151;
L_B117:
    a = 0x7E;
    z = (a == 0);
L_B119:
    RAM(ent_z + x) = a;
    if (!z)
        goto L_B151;
L_B11E:
    a = RAM(stage_counter);
    tmp = 0x10;
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    tmp = 0xF8;
    c = (a >= tmp);
    if (!c)
        goto L_B104;
    a = 0x80;
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->c = c; m->n = n; m->v = v;
    b0_set_ent_x_from_camera_plus_a(m);
    c = m->c; n = m->n; v = m->v;
    if (!n)
        goto L_B0E7;
L_B12E:
    a = RAM(ent_z_hi + x);
    if ((a & 0x80) == 0) {
        tmp = 0x3F;
        c = (a >= tmp);
        z = (a == tmp);
        if (z)
            goto L_B151;
        y = RAM(level_load_step);
        tmp = 0x08;
        c = (y >= tmp);
        z = (y == tmp);
        if (!z)
            goto L_B151;
        y = RAM(unknown_00e5 + 5);
        z = (y == 0);
        n = (y >> 7) & 1;
        if (!n) {
            if (!z)
                goto L_B151;
        }
        a = 0x3F;
        z = (a == 0);
        RAM(ent_z_hi + x) = a;
        if (!z)
            goto L_B117;
    }
    x = 0x15;
    y = 0x05;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
    far_call(m, y, x);
    x = m->x; y = m->y; c = m->c; v = m->v;
L_B151:
    a = 0x2F;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_9d5e(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = 0x00;
    RAM(ent_vel_y + x) = a;
    RAM(ent_field_4d0 + x) = a;
    RAM(player_hit_cnt)++;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_89ad(m);
    a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_loc_b291(m);
}

/* sub_b166 (bank 0 $B166-$B170) */
void b0_store_ent_3e0_and_get_grapple_target(M6 *m) {
    RAM(ent_facing_dir_2 + m->x) = m->a;
    m->a = RAM(unknown_0539 + m->x);
    m->a &= 0x1F;
    m->y = m->a;
    m->y--;
}

/* loc_b171 (bank 0 $B171-$B1A0) */
void b0_lift_grappled_enemy_and_start_throw(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    a = 0xD0;
    tmp = RAM(ent_pos_depth + y);
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    if (!c)
        a = x;
    if (a >= 0x20)
        a = 0x20;
    RAM(zp_temp_1b) = a;
    a = RAM(ent_z + y);
    tmp = RAM(zp_temp_1b);
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ent_z + x) = a;
    a = RAM(ent_z_hi + y);
    tmp = 0x00;
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ent_z_hi + x) = a;
    RAM(ent_facing_dir_2 + x) = 0x1F;
    RAM(tmp_1d) = 0x00;
    a = 0x35;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_b27a(m);
}

/* sub_b1a1 (bank 0 $B1A1-$B1B3) */
void b0_start_player_grapple_type1d_enemy(M6 *m) {
    m->a = 0x0F;
    RAM(ent_hp + m->y) = m->a;
    m->a = 0x1B;
    RAM(ent_facing_dir_2 + m->x) = m->a;
    m->a = 0x00;
    RAM(tmp_1d) = m->a;
    m->a = 0x2D;
    b0_e_b27a(m);
}

/* sub_b1b4 (bank 0 $B1B4-$B1C1) */
void b0_start_player_grapple_type57_enemy(M6 *m) {
    m->a = 0x13;
    RAM(ent_facing_dir_2 + m->x) = m->a;
    m->a = 0x00;
    RAM(tmp_1d) = m->a;
    m->a = 0x27;
    b0_e_b27a(m);
}

/* loc_b1c2 (bank 0 $B1C2-$B1D9) */
void b0_select_grapple_knee_or_throw_action(M6 *m) {
    b0_e_b169(m);
    
    m->a = RAM(ent_hp + m->y);
    m->c = (m->a >= 0x08);
    m->z = (m->a == 0x08);
    m->n = (m->a & 0x80);
    
    if (m->c) {
        m->c = (m->a >= 0x13);
        m->z = (m->a == 0x13);
        m->n = (m->a & 0x80);
        
        m->a = 0x22;
        m->z = (m->a == 0);
        m->n = (m->a & 0x80);
        
        if (m->c) {
            b0_sub_b1f9(m);
            return;
        }
        
        m->a = 0x41;
        m->z = (m->a == 0);
        m->n = (m->a & 0x80);
        
        if (!m->z) {
            b0_sub_b1f9(m);
            return;
        }
    }
    
    m->a = 0x65;
    m->z = (m->a == 0);
    m->n = (m->a & 0x80);
    
    if (!m->z) {
        b0_sub_b1f9(m);
        return;
    }
    
    b0_code_b1da(m);
}

/* loc_b1da (bank 0 $B1DA-$B1F8) */
void b0_apply_grapple_damage_and_pick_anim(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, tmp;
    RAM(zp_temp_1b) = 0x21;
    RAM(ent_facing_dir_2 + x) = 0x10;
    a = RAM(ent_hp + y);
    tmp = 0x10;
    c = (a >= tmp);
    RAM(ent_hp + y) = 0x4F;
    if (!c) {
        RAM(zp_temp_1b)++;
        RAM(zp_temp_1b)++;
    }
    a = 0x00;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z) {
        m->a = a; m->c = c; m->z = z; m->n = n;
        b0_e_b203(m);
        return;
    }
    a = 0x29;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->c = c; m->z = z; m->n = n;
    b0_sub_b1f9(m);
}

/* sub_b1f9 (bank 0 $B1F9-$B209) */
void b0_start_player_grapple_move(M6 *m) {
    uint8_t saved_a = m->a;
    b0_e_b169(m);
    
    uint8_t val = RAM(unknown_04fd + m->x);
    RAM(zp_temp_1b) = val;
    
    m->a = saved_a;
    RAM(tmp_1d) = m->a;
    
    m->a = RAM(zp_temp_1b);
    b0_e_b27a(m);
    return;
}

/* loc_b20a (bank 0 $B20A-$B236) */
void b0_execute_grapple_strike_or_finisher(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    RAM(ent_facing_dir_2 + x) = 0x0F;
    a = 0x00;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_b169(m);
        x = m->x; y = m->y; v = m->v;
        a = RAM(ent_hp + y);
        tmp = 0x10;
        c = (a >= tmp);
        a = 0x0E;
        if (c)
            goto L_B226;
        RAM(ent_hp + y) = 0x04;
        a = 0x3A;
    }
L_B226:
    RAM(tmp_1d) = a;
    a = 0x03;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_b27a(m);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_b169(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    RAM(tmp_1d) = 0x13;
    a = 0x01;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_b27a(m);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_loc_b237(m);
}

/* loc_b237 (bank 0 $B237-$B23E) */
void b0_select_grapple_action_18_or_16(M6 *m)
{
    uint8_t a, z = 0, n = 0;
    a = 0x18;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->z = z; m->n = n;
        b0_sub_b1f9(m);
        return;
    }
    a = 0x16;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->z = z; m->n = n;
        b0_sub_b1f9(m);
        return;
    }
    m->a = a; m->z = z; m->n = n;
    b0_sub_b23f(m);
}

/* sub_b23f (bank 0 $B23F-$B241) */
void b0_jump_select_grapple_knee_or_throw(M6 *m) {
    b0_loc_b1c2(m);
}

/* loc_b242 (bank 0 $B242-$B271) */
void b0_dispatch_player_grapple_action(M6 *m) {
    uint8_t val = RAM(unknown_04fd + m->x);
    m->a = val;
    m->z = (val == 0);
    m->n = val & 0x80;

    m->c = (m->a >= 0x01); m->z = (m->a == 0x01); m->n = (m->a - 0x01) & 0x80;
    if (m->z) { b0_code_b22c(m); return; }

    m->c = (m->a >= 0x03); m->z = (m->a == 0x03); m->n = (m->a - 0x03) & 0x80;
    if (m->z) { b0_code_b213(m); return; }

    m->c = (m->a >= 0xE6); m->z = (m->a == 0xE6); m->n = (m->a - 0xE6) & 0x80;
    if (m->z) { b0_sub_b28c(m); return; }

    m->c = (m->a >= 0x21); m->z = (m->a == 0x21); m->n = (m->a - 0x21) & 0x80;
    if (m->z) { b0_code_b1f7(m); return; }

    m->c = (m->a >= 0x27); m->z = (m->a == 0x27); m->n = (m->a - 0x27) & 0x80;
    if (m->z) { b0_sub_b23f(m); return; }

    m->c = (m->a >= 0x2D); m->z = (m->a == 0x2D); m->n = (m->a - 0x2D) & 0x80;
    if (m->z) { b0_code_b237(m); return; }

    m->c = (m->a >= 0x35); m->z = (m->a == 0x35); m->n = (m->a - 0x35) & 0x80;
    if (m->z) { b0_code_b23b(m); return; }

    m->a = 0x0C;
    m->z = 0; m->n = 0;

    m->y = RAM(ent_player_state + m->x);
    m->z = (m->y == 0); m->n = m->y & 0x80;

    if (m->y != 0) {
        // bne $B26D: skip JSR $EB44 and LDA #$00
    } else {
        b0_sub_eb44(m);
        m->a = 0x00;
        m->z = 1; m->n = 0;
    }

    b0_sub_b166(m);

    m->a = 0x0E;
    m->z = 0; m->n = 0;

    b0_sub_b272(m);
}

/* init_stage1_ship_entity (bank 0 $B272-$B28B) */
void b0_init_stage1_ship_entity(M6 *m) {
    // Save the original accumulator value for later restoration
    uint8_t original_a = m->a;
    RAM(tmp_1d) = original_a;

    // Load the entity's player state and compute a modified value
    m->a = RAM(ent_player_state + m->x);
    uint8_t asl_carry = (m->a >> 7) & 1;
    m->a <<= 1;
    m->a = (uint8_t)(m->a + 0xDC + asl_carry);

    // Preserve the computed value across the subroutine call
    uint8_t computed_a = m->a;

    // Call state initialization routine with A = 0x80
    m->a = 0x80;
    b0_sub_b00c(m);

    // Restore the computed value and process entity flags/state
    m->a = computed_a;
    b0_sub_d266(m);

    // Restore the original accumulator and write it to the entity's field
    m->a = original_a;
    RAM(ent_field_50c + m->x) = m->a;

    // Finalize the operation
    b0_e_b605(m);
}

/* sub_b28c (bank 0 $B28C-$B290) */
void b0_start_player_throw_e8_anim(M6 *m) {
    // Set the accumulator to the value required by the called routine
    m->a = 0xE8;
    // Transfer control to the routine at $B602
    b0_e_b602(m);
}

/* sub_b305 (bank 0 $B305-$B307) */
void b0_jmp_player_check_grapple_or_attack(M6 *m) {
    b0_e_b3ce(m);
}

#undef ent_x
/* init_stage3_shaft_entity_state_and_flags (bank 0 $B308-$B331) */
void b0_init_stage3_shaft_entity_state_and_flags(M6 *m) {
    // Check if entity X position >= 0xC0
    uint8_t ent_x = RAM(ent_pos_x + m->x);
    if (ent_x >= 0xC0) {
        b0_sub_b305(m);
        return;
    }

    // Load Y from $00E8, check if facing direction is zero
    m->y = RAM(0xE8);
    if (RAM(ent_facing_dir + m->y) != 0) {
        b0_sub_b305(m);
        return;
    }

    // Find an entity with field 3C2 != 0, up to 15 iterations
    b0_sub_fdc3(m);

    // Set entity field 3C2 to 0x16
    RAM(ent_field_3c2 + m->x) = 0x16;

    // Set entity player action to player 1 input
    RAM(ent_player_action + m->x) = RAM(player_1_input);

    // Set entity state to 0x1D
    RAM(ent_state + m->x) = 0x1D;

    // Use player 1 input as index
    m->x = RAM(player_1_input);

    // Load entity player state, rotate left, then add 0x52 with carry
    uint8_t player_state = RAM(ent_player_state + m->x);
    uint8_t rol_carry = (player_state & 0x80) != 0;
    player_state <<= 1;

    uint16_t adc_sum = (uint16_t)player_state + 0x52 + rol_carry;
    m->a = (uint8_t)adc_sum;

    // Branch based on result being zero
    if (m->a == 0) {
        b0_sub_b332(m);
        return;
    } else {
        b0_e_b395(m);
    }
}
#define ent_x 0x03FEu

/* sub_b332 (bank 0 $B332-$B334) */
void b0_jump_dispatch_player_grapple_action(M6 *m) {
    // Tail jump to the state handler at $B242
    b0_loc_b242(m);
    return;
}

/* loc_b338 (bank 0 $B338-$B371) */
void b0_check_player_grapple_or_pickup_target(M6 *m) {
    m->a = RAM(unknown_0539 + m->x);
    m->a &= 0x20;
    if (m->a != 0) { b0_sub_b332(m); return; }

    m->a = RAM(0xEA);
    if (!(m->a & 0x80)) {
        m->a = RAM(ent_flags_4a3 + m->x);
        m->a &= 0x10;
        if (m->a != 0) { b0_e_b3b2(m); return; }
    }

    m->a = RAM(unknown_00e5);
    m->a |= RAM(unknown_00e7);
    if (m->a == 0) { b0_e_b3ce(m); return; }

    m->a = RAM(unknown_0539 + m->x);
    if (m->a & 0x80) { b0_code_b335(m); return; }

    m->y = RAM(ent_is_boss + m->x);
    if (m->y == 0) { b0_loc_b308(m); return; }

    m->a = RAM(ent_facing_dir_5 + m->x);
    if (m->a != 0) { b0_loc_b398(m); return; }

    m->a = 0x03;
    b0_sub_8b5f(m);
    if (m->a & 0x80) { b0_e_b379(m); return; }

    m->a = RAM(ent_field_3c2 + m->y);
    if (m->a != 0x1F) { b0_e_b379(m); return; }

    m->a = RAM(ent_player_state + m->x);
    if (m->a == 0) { b0_sub_b375(m); return; }

    b0_code_b372(m);
}

/* sub_b375 (bank 0 $B375-$B397) */
void b0_select_player_weapon_or_melee_frame(M6 *m) {
    // Load immediate value $22 into A. This clears the Zero flag.
    m->a = 0x22;
    
    // bne branches if A is non-zero. Since 0x22 != 0, the branch is always taken,
    // skipping all intermediate logic and jumping directly to the exit handler.
    b0_e_b602(m);
    return;
}

/* update_stage3_shaft_entity_move_dir_and_state (bank 0 $B398-$B3E6) */
void b0_update_stage3_shaft_entity_move_dir_and_state(M6 *m) {
    // Check the entity's facing direction flag
    uint8_t dir_flag = RAM(unknown_05b3 + m->x);
    if (dir_flag >= 0x20) {
        // Flip the movement direction bit
        uint8_t move_dir = RAM(ent_move_dir + m->x);
        move_dir ^= 0x80;
        RAM(ent_move_dir + m->x) = move_dir;

        m->a = 0x24;
        m->y = RAM(ent_player_state + m->x);
        if (m->y == 0) {
            b0_e_b395(m);
            return;
        }

        m->a = 0x0B;
        if (m->a != 0) {
            b0_e_b395(m);
            return;
        }

        b0_loc_b5e0(m);
        return;
    }

    // Call the state handler
    m->a = 0x03;
    b0_sub_8b5f(m);

    // If the handler returned a positive value, check the field state
    if (!(m->a & 0x80)) {
        m->a = RAM(ent_field_3c2 + m->y);
        if (m->a == 0x1F) {
            b0_e_b36d(m);
            return;
        }
    }

    m->a = 0x1E;
    m->y = RAM(ent_player_state + m->x);
    if (m->y == 0) {
        b0_e_b395(m);
        return;
    }

    m->a = 0x56;
    if (m->a != 0) {
        b0_e_b395(m);
        return;
    }

    m->a = RAM(tmp_b2 + m->x);
    if ((m->a & 0x20) == 0) {
        b0_loc_b4a2(m);
        return;
    }

    m->a = RAM(unknown_05b9 + m->x);
    if (m->a != 0x35) {
        b0_loc_b3e9(m);
        return;
    }

    // Perform ASL A followed by ADC #$86
    uint8_t state = RAM(ent_player_state + m->x);
    uint8_t carry = (state & 0x80) != 0;
    m->a = (state << 1) & 0xFF;
    m->a = (m->a + 0x86 + carry) & 0xFF;

    if (m->a != 0) {
        b0_e_b395(m);
        return;
    }

    b0_loc_b4a2(m);
}

/* loc_b3e9 (bank 0 $B3E9-$B447) */
void b0_scan_nearby_enemy_for_player_grapple(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = m->v, tmp;
    a = 0x43;
    z = (a == 0);
    m->a = a; m->x = x; m->y = y; m->z = z; m->v = v;
    b0_update_attack_id_and_timer_bits(m);
    a = m->a; x = m->x; y = m->y; z = m->z; v = m->v;
    c = 0;
    if (z) {
        a = RAM(ent_field_3c2 + y);
        if (a == 0x31) {
            a = RAM(ent_flags_4b2 + y);
            a &= 0x40;
            a |= RAM(ent_height + y);
            if ((uint8_t)(a & 0xF8) != 0)
                goto L_B438;
            a = RAM(ent_hp + y);
            if (a >= 0x10) {
                a &= 0x0F;
                tmp = 0x04;
                c = (a >= tmp);
                if (c) {
                    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
                    b0_sub_b465(m);
                    return;
                }
            }
            a = RAM(ent_player_state + x);
            if (a != 0) {
                m->a = a; m->x = x; m->y = y; m->v = v;
                b0_loc_b1da(m);
                return;
            }
            RAM(ent_facing_dir_2 + x) = 0x03;
            a = 0x80;
            m->a = a; m->x = x; m->y = y; m->v = v;
            b0_init_ship_entity_state(m);
            x = m->x; v = m->v;
            a = RAM(ent_hp + y);
            tmp = 0x10;
            c = (a >= tmp);
            if (c) {
                tmp = 0x40;
                c = (a >= tmp);
                a = 0xE4;
                z = (a == 0);
                n = (a >> 7) & 1;
                if (c) {
                    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
                    b0_e_b480(m);
                    return;
                }
                a = 0xE6;
                z = (a == 0);
                n = (a >> 7) & 1;
                if (!z) {
                    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
                    b0_e_b480(m);
                    return;
                }
            }
            a = 0x84;
            z = (a == 0);
            n = (a >> 7) & 1;
            if (!z) {
                m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
                b0_e_b480(m);
                return;
            }
            m->a = a; m->x = x; m->y = y; m->v = v;
            b0_loc_b1da(m);
            return;
        }
L_B438:
        a = RAM(ent_height + x);
        z = (a == 0);
        c = 0;
        if (!z)
            goto L_B445;
        a = RAM(ent_flags_4b2 + y);
        a &= 0x48;
        tmp = 0x01;
        c = (a >= tmp);
    }
L_B445:
    y = RAM(ent_player_state + x);
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_loc_b448(m);
}

/* loc_b448 (bank 0 $B448-$B45E) */
void b0_check_grapple_x_alignment_and_table(M6 *m)
{
    uint8_t a, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    if (((0x5F + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xB400 | ((0x5F + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xB45F + y));
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!c) {
        m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_b480(m);
        return;
    }
    RAM(zp_temp_1b) = a;
    a = RAM(ptr_21);
    tmp = 0x20;
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    tmp = 0x40;
    c = (a >= tmp);
    a = RAM(zp_temp_1b);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (c) {
        m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_b480(m);
        return;
    }
    if (((0x63 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xB400 | ((0x63 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xB463 + y));
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_b480(m);
        return;
    }
    m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_b45f(m);
}

/* sub_b465 (bank 0 $B465-$B482) */
void b0_select_player_type50_or_ground_attack(M6 *m) {
    uint8_t y = RAM(ent_player_state + m->x);
    m->y = y; m->z = (y == 0); m->n = (y & 0x80) != 0;
    
    uint8_t a = bus_read(m, (uint16_t)(0xB461 + y));
    m->a = a; m->z = (a == 0); m->n = (a & 0x80) != 0;
    if (a != 0) {
        b0_e_b602(m);
        return;
    }
    
    a = RAM(unknown_0476 + m->x);
    m->a = a; m->z = (a == 0); m->n = (a & 0x80) != 0;
    if (a != 0) {
        b0_e_b529(m);
        return;
    }
    
    a = 0x09;
    m->a = a; m->z = 0; m->n = 0;
    
    y = RAM(ent_player_state + m->x);
    m->y = y; m->z = (y == 0); m->n = (y & 0x80) != 0;
    if (y != 0) {
        b0_e_b602(m);
        return;
    }
    
    a = 0xE0;
    m->a = a; m->z = 0; m->n = 1;
    
    b0_e_b602(m);
}

/* sub_b483 (bank 0 $B483-$B485) */
void b0_jmp_start_player_grapple_type57(M6 *m) {
    // Tail jump to sub_b1b4
    b0_sub_b1b4(m);
    return;
}

/* loc_b486 (bank 0 $B486-$B48A) */
void b0_select_player_type57_grapple_or_knee(M6 *m) {
    uint8_t val = RAM(ent_player_state + m->x);
    m->a = val;
    m->z = (val == 0);
    m->n = (val & 0x80) ? 1 : 0;
    if (m->z) {
        b0_sub_b483(m);
    } else {
        b0_code_b48b(m);
    }
}

/* loc_b48b (bank 0 $B48B-$B494) */
void b0_start_player_grapple_knee_hit(M6 *m)
{
    uint8_t a, x = m->x, z = 0, n = 0;
    RAM(ent_facing_dir_2 + x) = 0x08;
    a = 0x00;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->z = z; m->n = n;
    b0_e_b231(m);
}

/* sub_b495 (bank 0 $B495-$B49E) */
void b0_start_player_grapple_type0f_enemy(M6 *m) {
    // Set the entity's facing direction to 2
    m->a = 0x02;
    RAM(ent_facing_dir_2 + m->x) = m->a;

    // Clear accumulator before tail-jumping
    m->a = 0x00;

    // Tail jump to sub_b272
    b0_sub_b272(m);
    return;
}

/* sub_b49f (bank 0 $B49F-$B4A1) */
void b0_jmp_player_held_weapon_attack(M6 *m) {
    b0_e_b38c(m);
}

/* loc_b4a2 (bank 0 $B4A2-$B4BA) */
void b0_check_player_combo_chain_frame(M6 *m)
{
    uint8_t a, x = m->x, c = m->c, z = 0, n = 0, tmp;
    a = RAM(unknown_0539 + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (n) {
        m->a = a; m->c = c; m->z = z; m->n = n;
        b0_sub_b49f(m);
        return;
    }
    a = RAM(ent_sprite_frame + x);
    tmp = 0x4E;
    c = (a >= tmp);
    z = (a == tmp);
    if (!z) {
        tmp = 0xA3;
        c = (a >= tmp);
        z = (a == tmp);
        if (!z) {
            m->a = a; m->c = c;
            b0_check_entity_state_and_hp(m);
            return;
        }
    }
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    a = 0x10;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!c) {
        m->a = a; m->c = c; m->z = z; m->n = n;
        b0_e_b480(m);
        return;
    }
    a = 0x4D;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->c = c; m->z = z; m->n = n;
        b0_e_b480(m);
        return;
    }
    m->a = a; m->c = c; m->z = z; m->n = n;
    b0_code_b4bb(m);
}

/* loc_b4be (bank 0 $B4BE-$B4CF) */
void b0_start_player_random_combo_hit(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    RAM(ent_speed + y) = 0x00;
    y = RAM(ent_player_state + x);
    a = RAM(rng_state);
    a &= 0x06;
    if (((0xD0 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xB400 | ((0xD0 + y) & 0xFF)));
    tmp = bus_read(m, (uint16_t)(0xB4D0 + y));
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_b480(m);
        return;
    }
    m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_b4d0(m);
}

/* sub_b4d2 (bank 0 $B4D2-$B4D4) */
void b0_jmp_player_default_melee_attack(M6 *m) {
    // Jump to the routine at $B5AB
    b0_e_b5ab(m);
    return;
}

/* check_entity_state_and_hp (bank 0 $B4D5-$B52B) */
void b0_check_entity_state_and_hp(M6 *m) {
    m->a = 0x3F;
    b0_sub_8b5f(m);
    if (m->n) { b0_sub_b4d2(m); return; }
    if (!m->z) { b0_e_b480(m); return; }

    uint8_t field_val = RAM(ent_field_3c2 + m->y);
    m->a = field_val;

    if (m->a == 0x0B) { b0_e_b475(m); return; }
    if (m->a == 0x50) { b0_e_b46d(m); return; }
    if (m->a == 0x33 || m->a == 0x3C || m->a == 0x43 || m->a == 0x4A) { b0_loc_b4be(m); return; }
    if (m->a == 0x0F) { b0_sub_b495(m); return; }

    if (m->a == 0x1D) {
        uint8_t hp = RAM(ent_hp + m->y);
        if (hp < 0x10) { b0_sub_b1a1(m); return; }
    } else if (m->a == 0x57) {
        uint8_t hp = RAM(ent_hp + m->y);
        if (hp < 0x14) { b0_loc_b486(m); return; }
    } else if (m->a == 0x3F) {
        uint8_t field548 = RAM(ent_field_548 + m->y);
        if (field548 != 0) {
            m->y = RAM(ent_player_state + m->x);
            m->y++;
            m->y++;
            if (m->y != 0) { b0_e_b56f(m); return; }
        }
    }

    m->a = RAM(ent_hp + m->y);
    b0_loc_b52c(m); return;
}

/* check_entity_state_and_handle_player_1_input (bank 0 $B52C-$B553) */
void b0_check_entity_state_and_handle_player_1_input(M6 *m) {
    uint8_t v;

    /* $B52C */
    v = 0x04;
    m->c = (m->a >= v);
    m->z = (m->a == v);
    m->n = (m->a >> 7) & 1;

    /* $B52E */
    if (m->c) { b0_e_b574(m); return; }

    /* $B530 */
    m->a = RAM(ent_field_3c2 + m->y);
    m->z = (m->a == 0);
    m->n = (m->a >> 7) & 1;

    /* $B533 */
    v = 0x42;
    m->c = (m->a >= v);
    m->z = (m->a == v);
    m->n = (m->a >> 7) & 1;

    /* $B535 */
    if (!m->z) { b0_loc_b566(m); return; }

    /* $B537 */
    RAM(ptr_1f) = m->y;

    /* $B539 */
    m->x = 0x21;
    m->z = (m->x == 0);
    m->n = (m->x >> 7) & 1;

    /* $B53B */
    m->y = 0x02;
    m->z = (m->y == 0);
    m->n = (m->y >> 7) & 1;

    /* $B53D */
    far_call(m, 0x02, 0x21);

    /* $B540 */
    m->a = RAM(ptr_21);
    m->z = (m->a == 0);
    m->n = (m->a >> 7) & 1;

    /* $B542 */
    if (m->z) { b0_loc_b566(m); return; }

    /* $B544 */
    uint8_t saved_a = m->a;

    /* $B545 */
    m->x = RAM(ptr_1f);
    m->z = (m->x == 0);
    m->n = (m->x >> 7) & 1;

    /* $B547 */
    m->a = 0xA8;
    m->z = (m->a == 0);
    m->n = (m->a >> 7) & 1;

    /* $B549 */
    b0_sub_d266(m);

    /* $B54C */
    m->y = RAM(ptr_1f_hi);
    m->z = (m->y == 0);
    m->n = (m->y >> 7) & 1;

    /* $B54E */
    b0_sub_f1d8(m);

    /* $B551 */
    m->x = RAM(player_1_input);
    m->z = (m->x == 0);
    m->n = (m->x >> 7) & 1;

    /* $B553 */
    m->a = saved_a;
    m->z = (m->a == 0);
    m->n = (m->a >> 7) & 1;

    /* $B554 */
    b0_sub_b554(m); return;
}

/* sub_b554 (bank 0 $B554-$B565) */
void b0_start_player_pickup_or_throw_anim(M6 *m) {
    b0_e_b602(m);
}

/* loc_b566 (bank 0 $B566-$B5D4) */
void b0_select_player_pickup_or_melee_attack(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(ent_flags_4b2 + y);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (n) {
        m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_b563(m);
        return;
    }
    y = RAM(ent_player_state + x);
    if (((0x8E + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8A00 | ((0x8E + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x8A8E + y));
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_sub_b554(m);
        return;
    }
    a &= 0x0F;
    if (a < 0x04) {
        a = RAM(ent_field_3c2 + y);
        tmp = 0x31;
        c = (a >= tmp);
        z = (a == tmp);
        n = (((uint8_t)(a - tmp)) >> 7) & 1;
        if (z) {
            m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_b557(m);
            return;
        }
        a = 0x06;
        y = RAM(ent_player_state + x);
        z = (y == 0);
        n = (y >> 7) & 1;
        if (z) {
            m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_b602(m);
            return;
        }
        a = 0xD0;
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!z) {
            m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_b602(m);
            return;
        }
    }
    a = RAM(ent_flags_4b2 + y);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    n = (a >> 7) & 1;
    if (n) {
        a = RAM(ent_field_3c2 + y);
        tmp = 0x31;
        c = (a >= tmp);
        z = (a == tmp);
        if (!z)
            goto L_B5AB;
        a = RAM(ent_player_state + x);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!z) {
            m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_b557(m);
            return;
        }
        a = RAM(ent_hp + y);
        tmp = 0x10;
        c = (a >= tmp);
        a = 0x40;
        z = (a == 0);
        n = (a >> 7) & 1;
        if (c) {
            m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_b602(m);
            return;
        }
        a = 0xE0;
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!z) {
            m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_b602(m);
            return;
        }
    }
L_B5AB:
    if (RAM(ent_player_state + x) != 0) {
        a = RAM(unknown_05b5 + x);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!z) {
            m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_b60d(m);
            return;
        }
        if (RAM(ent_height + x) != 0) {
            a = 0xD4;
            z = (a == 0);
            n = (a >> 7) & 1;
            if (!z) {
                m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
                b0_e_b602(m);
                return;
            }
        }
        a = RAM(unknown_05b3 + x);
        a ^= 0x02;
        RAM(unknown_05b3 + x) = a;
        a &= 0x02;
        a |= 0xCC;
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!z) {
            m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_b602(m);
            return;
        }
    }
    a = RAM((uint8_t)(rng_state + x));
    a &= 0x02;
    tmp = 0x02;
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_b602(m);
        return;
    }
    m->a = a; m->y = y; m->c = c; m->v = v;
    b0_loc_b5d5(m);
}

/* loc_b5d5 (bank 0 $B5D5-$B5DF) */
void b0_check_player_grounded_for_jump_or_run(M6 *m)
{
    uint8_t a, x = m->x, z = 0, n = 0;
    a = RAM(unknown_00e5 + 5);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (n) {
        m->a = a; m->z = z; m->n = n;
        b0_e_b58c(m);
        return;
    }
    a = RAM(ent_flags_4a3 + x);
    a &= 0x10;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z) {
        m->a = a; m->z = z; m->n = n;
        b0_e_b58c(m);
        return;
    }
    m->a = a;
    b0_loc_b5e0(m);
}

/* loc_b5e0 (bank 0 $B5E0-$B7B8) */
void b0_update_player_movement_and_jump(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = 0x01;
    z = (a == 0);
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->v = v;
    b0_update_attack_id_and_timer_bits(m);
    x = m->x; y = m->y; c = m->c; z = m->z; v = m->v;
    if (z) {
        a = RAM(ent_flags_4b2 + y);
        if ((uint8_t)(a & 0x40) == 0)
            goto L_B5F9;
        a = 0x14;
        y = RAM(ent_player_state + x);
        if (y == 0)
            goto L_B602;
        a = 0xD6;
        if (a != 0)
            goto L_B602;
    }
L_B5F9:
    a = 0x16;
    y = RAM(ent_player_state + x);
    if (y != 0)
        a = 0xD2;
L_B602:
    m->a = a; m->x = x; m->c = c;
    b0_clear_entity_flag_bit5_and_reset_fields(m);
    c = m->c;
    if (RAM(ent_is_boss + x) == 0) {
        m->x = x; m->c = c;
        b0_update_entity_move_dir_and_flags_from_joystick(m);
        c = m->c;
    }
    if (RAM(unknown_04fd + x) == 0)
        goto L_B621;
    a = 0x01;
    m->a = a; m->x = x; m->y = y; m->v = v;
    b0_step_entity_anim_script(m);
    x = m->x; y = m->y; v = m->v;
    a = RAM(unknown_04fd + x);
    tmp = 0x94;
    c = (a >= tmp);
    z = (a == tmp);
    if (z)
        goto L_B621;
L_B61E:
    goto L_B753;
L_B621:
    if (RAM(ent_is_boss + x) != 0)
        goto L_B61E;
    a = RAM(ent_flags_4a3 + x);
    if ((uint8_t)(a & 0x10) != 0) {
        a = RAM((uint8_t)(joy_pressed + x));
        if ((uint8_t)(a & 0x8F) == 0) {
            a = RAM((uint8_t)(joy_held + x));
            a &= 0x0F;
            if (a >= 0x04)
                goto L_B63F;
            if ((uint8_t)(a & 0x03) != 0)
                goto L_B642;
        }
L_B63F:
        m->x = x;
        b0_clear_entity_flag_and_set_speed(m);
    }
L_B642:
    a = RAM(unknown_03b2 + x);
    tmp = 0x04;
    sum = (unsigned)a - tmp;
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    if (c) {
        RAM(unknown_03b2 + x) = a;
        a = RAM((uint8_t)(joy_pressed + x));
        a &= 0x03;
        if (a == 0)
            goto L_B684;
        a ^= RAM(unknown_03b2 + x);
        if ((uint8_t)(a & 0x03) != 0)
            goto L_B684;
        if (RAM(unknown_05b5 + x) == 0) {
            a = RAM(unknown_0539 + x);
            tmp = 0x80;
            c = (a >= tmp);
            if (!c) {
                if ((uint8_t)(a & 0x40) != 0)
                    goto L_B671;
                a = 0x00;
            }
            if ((uint8_t)(a | RAM(ent_height + x)) != 0)
                goto L_B684;
        }
L_B671:
        a = RAM(ent_flags_4a3 + x);
        a |= 0x10;
        RAM(ent_flags_4a3 + x) = a;
    }
    a = RAM((uint8_t)(joy_pressed + x));
    a &= 0x03;
    if (a != 0) {
        a |= 0x38;
        RAM(unknown_03b2 + x) = a;
    }
L_B684:
    a = 0x0F;
    y = RAM(unknown_00e5 + 5);
    z = (y == 0);
    n = (y >> 7) & 1;
    if (!n) {
        if (!z)
            goto L_B697;
    }
    y = RAM(level_load_step);
    a = RAM(tmp_c7);
    tmp = 0x03;
    c = (a >= tmp);
    z = (a == tmp);
    if (!z)
        a = bus_read(m, (uint16_t)(0xCAC0 + y));
L_B697:
    a &= RAM((uint8_t)(joy_held + x));
    if (a == 0) {
    } else {
        y = a;
        a = bus_read(m, (uint16_t)(0xCAB0 + y));
        tmp = RAM(ent_move_dir + x);
        sum = (unsigned)a - tmp;
        v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        a = (uint8_t)sum;
        z = (a == 0);
        if (!z) {
            tmp = 0x41;
            c = (a >= tmp);
            if (c) {
                tmp = 0xC0;
                c = (a >= tmp);
                if (c)
                    goto L_B6BF;
                a = 0xF8;
                m->a = a; m->x = x; m->y = y; m->v = v;
                b0_update_entity_speed(m);
                x = m->x; y = m->y; v = m->v;
                a = RAM(ent_speed + x);
                tmp = 0x20;
                c = (a >= tmp);
                if (!c)
                    goto L_B6C6;
                goto L_B753;
            }
L_B6BF:
            RAM(zp_temp_1b) = a;
            if (RAM(ent_speed + x) != 0)
                goto L_B6CC;
L_B6C6:
            a = bus_read(m, (uint16_t)(0xCAB0 + y));
            goto L_B6D7;
L_B6CC:
            tmp = RAM(zp_temp_1b);
            sum = ((unsigned)tmp << 1) | c;
            c = (tmp >> 7) & 1;
            tmp = (uint8_t)sum;
            RAM(zp_temp_1b) = tmp;
            a = 0x08;
            if (c) {
                tmp = 0x10;
                sum = (unsigned)a - tmp - (unsigned)(1 - c);
                c = (sum < 0x100);
                a = (uint8_t)sum;
            }
            tmp = RAM(ent_move_dir + x);
            sum = (unsigned)a + tmp + c;
            v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
            a = (uint8_t)sum;
L_B6D7:
            RAM(ent_move_dir + x) = a;
        }
        y = RAM(unknown_05f0 + x);
        a = bus_read(m, (uint16_t)(0xCACF + y));
        y = RAM(level_load_step);
        tmp = 0x04;
        c = (y >= tmp);
        z = (y == tmp);
        if (!z) {
            a = RAM(ent_flags_4a3 + x);
            if ((uint8_t)(a & 0x10) != 0) {
                c = 0;
                a = RAM(ent_facing_dir_2 + x);
                tmp = 0x04;
                sum = (unsigned)a + tmp + c;
                v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
                c = (sum > 0xFF);
                a = (uint8_t)sum;
                RAM(ent_facing_dir_2 + x) = a;
                a = 0xC0;
                goto L_B750;
                m->a = a; m->x = x; m->y = y;
                return;
            }
            a = RAM(ent_flags_4b2 + x);
            a &= 0x10;
            if (a != 0) {
                a = (uint8_t)(a << 1);
                y = 0x40;
                if (y != 0)
                    goto L_B72E;
            }
            y = 0x40;
            a = RAM(ent_move_dir + x);
            a &= 0x7F;
            a = (uint8_t)(a - 0x21);
            if (a >= 0x3D) {
                y = RAM(unknown_05f0 + x);
                a = bus_read(m, (uint16_t)(0xCACA + y));
                y = RAM(camera_y_hi);
                if (y == 0x15)
                    a = 0x80;
                y = a;
            }
            if ((RAM(unknown_0539 + x) & 0x80) != 0)
                y = 0x60;
            a = 0x0A;
L_B72E:
            tmp = RAM(ent_speed + x);
            sum = (unsigned)a + tmp;
            v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
            a = (uint8_t)sum;
            RAM(ent_speed + x) = a;
            a = y;
            tmp = RAM(ent_speed + x);
            c = (a >= tmp);
            if (c)
                goto L_B753;
            tmp = 0x60;
            c = (a >= tmp);
            z = (a == tmp);
            if (!z)
                goto L_B750;
            a = RAM(game_timer);
            a &= 0x01;
            if (a == 0)
                RAM(ent_x_frac + x) = a;
            a = 0x60;
            RAM(ent_facing_dir_2 + x)++;
            RAM(ent_facing_dir_2 + x)++;
        }
L_B750:
        RAM(ent_speed + x) = a;
    }
L_B753:
    if (RAM(unknown_05b5 + x) == 0) {
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_8f6a(m);
        x = m->x; y = m->y; v = m->v;
    }
    a = RAM(level_load_step);
    tmp = 0x04;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_update_entity_speed_from_x_diff_and_level_load(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = RAM((uint8_t)(joy_pressed + x));
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!n) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_b7e2(m);
        return;
    }
    if (RAM(ent_is_boss + x) != 0) {
        y = RAM(unknown_00e5);
        a = RAM(ent_speed + y);
        a |= RAM(ent_move_dir + y);
        if (a != 0)
            goto L_B789;
        RAM(ent_is_boss + x) = a;
        RAM(unknown_05b3 + x) = a;
        a = 0xEA;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_load_player_action_data_and_decrement_timer(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = 0x03;
        z = (a == 0);
        n = (a >> 7) & 1;
        RAM(ent_vel_y + x) = a;
        if (z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_b7d5(m);
            return;
        }
    }
L_B789:
    a = RAM(unknown_0539 + x);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    n = (a >> 7) & 1;
    if (n) {
        y = 0x03;
        a = RAM(ent_height + x);
        tmp = 0x12;
        c = (a >= tmp);
        z = (a == tmp);
        n = (((uint8_t)(a - tmp)) >> 7) & 1;
        if (c) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_b7e2(m);
            return;
        }
        a = RAM(tmp_c7);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_b7e2(m);
            return;
        }
        RAM(unknown_03bc + x) = a;
        RAM(ent_vel_y + x) = 0x02;
        a = 0xF0;
        z = (a == 0);
        n = (a >> 7) & 1;
        RAM(ent_field_4d0 + x) = a;
        if (!z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_b7da(m);
            return;
        }
    }
    a = RAM(ent_height + x);
    a |= RAM(unknown_04fd + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_b7e2(m);
        return;
    }
    m->a = a; m->x = x; m->y = y;
    b0_sub_b7b9(m);
    a = m->a; y = m->y;
    m->a = a; m->x = x; m->y = y; m->v = v;
    b0_loc_b7cf(m);
}

/* sub_b7b9 (bank 0 $B7B9-$B7CE) */
void b0_init_player_jump_velocity(M6 *m) {
    // Determine initial Y based on the sign bit of unknown_0539[x]
    uint8_t val = RAM(unknown_0539 + m->x);
    m->y = (val & 0x80) ? 3 : 4;
    
    // Store the computed Y into ent_vel_y[x]
    RAM(ent_vel_y + m->x) = m->y;
    
    // Load Y from unknown_05f0[x] for the ROM lookup
    m->y = RAM(unknown_05f0 + m->x);
    
    // Fetch value from ROM lookup table at $8A92 using Y as index
    m->a = bus_read(m, 0x8A92 + m->y);
    
    // Store the fetched value into ent_field_4d0[x]
    RAM(ent_field_4d0 + m->x) = m->a;
}

/* loc_b7cf (bank 0 $B7CF-$B8F6) */
void b0_update_player_airborne_and_landing(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    if (((0x97 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8A00 | ((0x97 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x8A97 + y));
    RAM(unknown_05b5 + x) = a;
    RAM(unknown_03bc + x) = 0x80;
    RAM(unknown_03be + x) = 0x30;
    RAM(ent_height + x)++;
    a = RAM(unknown_0539 + x);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    n = (a >> 7) & 1;
    if (n) {
        a = RAM(ent_height + x);
        if (a != 0) {
            a = RAM(tmp_87);
            a &= 0x08;
            a |= RAM(unknown_03be + x);
            if (a != 0)
                goto L_B833;
        }
        RAM(unknown_03be + x) = a;
        RAM(unknown_03bc + x) = a;
        a = RAM(tmp_c7);
        if (a != 0)
            goto L_B83F;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_check_stage2_ship_entity_flag_and_call_handler(m);
        a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
        goto L_B842;
    }
    a = RAM(unknown_05b5 + x);
    if (a != 0) {
        tmp = (uint8_t)(RAM(unknown_05b5 + x) - 1);
        RAM(unknown_05b5 + x) = tmp;
        z = (tmp == 0);
        if (!z)
            goto L_B842;
        a = 0x8D;
        m->a = a; m->x = x; m->y = y; m->v = v;
        b0_load_player_action_data_and_decrement_timer(m);
        x = m->x; y = m->y; v = m->v;
        m->x = x; m->y = y;
        b0_sub_b7b9(m);
        y = m->y;
    }
    a = RAM(ent_flags_4b2 + x);
    if ((uint8_t)(a & 0x10) != 0) {
        a = RAM(ent_stage_2_timer + 8);
        a = (uint8_t)(a - RAM(ent_y + x));
        tmp = RAM(ent_z + x);
        sum = (unsigned)a + tmp;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        RAM(ent_z + x) = a;
        a = RAM(ent_stage_2_timer + 8);
        z = (a == 0);
        RAM(ent_y + x) = a;
        if (!z)
            goto L_B842;
    }
L_B833:
    a = RAM(unknown_03bc + x);
    tmp = 0xC0;
    c = (a >= tmp);
    z = (a == tmp);
    if (!z) {
        a &= RAM((uint8_t)(joy_held + x));
        RAM(unknown_03bc + x) = a;
    }
L_B83F:
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_update_entity_vel_y_from_joystick_and_y_diff(m);
    a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
L_B842:
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_89ad(m);
    x = m->x; y = m->y; v = m->v;
    a = RAM(ent_flags_4b2 + x);
    a &= 0x08;
    a |= RAM(ent_is_boss + x);
    if ((uint8_t)(a | RAM(unknown_04fd + x)) == 0) {
        m->x = x; m->v = v;
        b0_sub_8a22(m);
        v = m->v;
    }
    a = RAM(unknown_04fd + x);
    if (a != 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(ent_is_boss + x);
    if (a == 0) {
        m->a = a; m->x = x; m->y = y; m->v = v;
        b0_loc_b8f8(m);
        return;
    }
    a = RAM(unknown_05b3 + x);
    tmp = 0x04;
    sum = (unsigned)a - tmp;
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    if (!c)
        a = 0x00;
    RAM(unknown_05b3 + x) = a;
    a = RAM(unknown_00cd);
    a >>= 1;
    tmp = 0x02;
    c = (a >= tmp);
    z = (a == tmp);
    if (!z) {
        if (RAM(ent_player_state + x) != 0)
            goto L_B882;
        a = RAM(ent_facing_dir_2 + x);
        tmp = (uint8_t)((a << 1) | c);
        c = (a >> 7) & 1;
        a = tmp;
        a = 0x24;
L_B87E:
        tmp = 0x00;
        sum = (unsigned)a + tmp + c;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!z)
            goto L_B8F5;
L_B882:
        a = RAM(ent_z + x);
        tmp = (uint8_t)((a >> 1) | (c << 7));
        c = a & 1;
        a = tmp;
        tmp = (uint8_t)((a >> 1) | (c << 7));
        c = a & 1;
        a = tmp;
        tmp = (uint8_t)((a >> 1) | (c << 7));
        c = a & 1;
        a = tmp;
        tmp = (uint8_t)((a >> 1) | (c << 7));
        c = a & 1;
        a = tmp;
        a = 0x3F;
        if (a != 0)
            goto L_B87E;
        m->a = a; m->x = x; m->y = y;
        return;
        m->a = a; m->x = x; m->y = y; m->v = v;
        b0_loc_b8f8(m);
        return;
    }
    a = RAM(unknown_00cd);
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    tmp = (uint8_t)((a >> 1) | (c << 7));
    a = tmp;
    a ^= RAM(ent_flags_4a3 + x);
    a &= 0x40;
    if (a != 0) {
        y = RAM(unknown_00e5 + 3);
        a = RAM(ent_z + y);
        a &= 0x01;
        a = (uint8_t)(a << 1);
        z = (a == 0);
        if (z)
            a = 0x03;
        a &= RAM((uint8_t)(joy_held + x));
        if (a != 0) {
            y = a;
            if (((0xB0 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xCA00 | ((0xB0 + y) & 0xFF)));
            a = bus_read(m, (uint16_t)(0xCAB0 + y));
            a ^= RAM(ent_move_dir + x);
            a ^= 0x80;
            if (a == 0)
                goto L_B8DF;
            RAM(ent_speed + x) = a;
            a = RAM(unknown_05b3 + x);
            tmp = 0x06;
            sum = (unsigned)a + tmp;
            v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
            c = (sum > 0xFF);
            a = (uint8_t)sum;
            n = (a >> 7) & 1;
            if (n) {
                tmp = 0x3F;
                sum = (unsigned)a - tmp - (unsigned)(1 - c);
                v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
                a = (uint8_t)sum;
            }
            RAM(unknown_05b3 + x) = a;
            tmp = 0x20;
            c = (a >= tmp);
            if (c) {
                if ((uint8_t)(a & 0x20) == 0)
                    goto L_B8D9;
                a = 0x73;
                m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
                b0_load_player_action_data_and_decrement_timer(m);
                x = m->x; c = m->c; v = m->v;
                a = 0x0A;
                if (a != 0)
                    goto L_B8E9;
            }
L_B8D9:
            a = 0x08;
            if (a != 0)
                goto L_B8E9;
        }
        a = 0x60;
    }
L_B8DF:
    RAM(ent_speed + x) = a;
    a = RAM(ent_z + x);
    a &= 0x18;
    a >>= 1;
    c = a & 1;
    a >>= 1;
L_B8E9:
    a |= RAM(ent_player_state + x);
    y = a;
    RAM(ent_facing_dir_5 + x) = 0x03;
    if (((0x45 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8A00 | ((0x45 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x8A45 + y));
    z = (a == 0);
    n = (a >> 7) & 1;
L_B8F5:
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_b973(m);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    (void)m;
}

/* loc_b8f8 (bank 0 $B8F8-$B961) */
void b0_select_player_action_sprite_frame(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(unknown_0539 + x);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    n = (a >> 7) & 1;
    if (n) {
        a = RAM(ent_flags_4a3 + x);
        a &= 0xBF;
        RAM(ent_flags_4a3 + x) = a;
        if (RAM(tmp_c7) == 0) {
            a = RAM(unknown_03be + x);
            tmp = 0x01;
            c = (a >= tmp);
            a = 0x39;
            z = (a == 0);
            n = (a >> 7) & 1;
            if (!c) {
                m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
                b0_e_b973(m);
                return;
            }
            a = 0x3B;
            y = RAM(ent_vel_y + x);
            y--;
            z = (y == 0);
            n = (y >> 7) & 1;
            if (!n) {
                m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
                b0_e_b973(m);
                return;
            }
        }
        a = 0x3A;
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_b973(m);
            return;
        }
    }
    a = RAM(ent_height + x);
    a |= RAM(unknown_05b5 + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_b9a5(m);
        return;
    }
    a = RAM(ent_flags_4b2 + x);
    a &= 0x18;
    if (a == 0) {
        m->a = a; m->x = x; m->y = y; m->v = v;
        b0_loc_b976(m);
        return;
    }
    if ((uint8_t)(a & 0x10) == 0) {
        a = RAM(ent_field_5a2 + x);
        tmp = 0x30;
        c = (a >= tmp);
        z = (a == tmp);
        if (z) {
            m->a = a; m->x = x; m->y = y;
            b0_sub_b962(m);
            return;
        }
        a = 0x74;
        y = RAM(ent_player_state + x);
        z = (y == 0);
        n = (y >> 7) & 1;
        if (!z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_b973(m);
            return;
        }
        a = 0x13;
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_b973(m);
            return;
        }
    }
    a = RAM((uint8_t)(joy_held + x));
    a &= 0x0F;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        a = 0xE4;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_9468(m);
        x = m->x; y = m->y; v = m->v;
        a = 0x0A;
        z = (a == 0);
        n = (a >> 7) & 1;
    }
    c = 0;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_ec44(m);
    y = m->y;
    a = RAM(ent_player_state + x);
    if (a != 0)
        a = 0x44;
    if (((0x82 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8A00 | ((0x82 + y) & 0xFF)));
    tmp = bus_read(m, (uint16_t)(0x8A82 + y));
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_b973(m);
        return;
    }
    m->a = a; m->x = x; m->y = y;
    b0_sub_b962(m);
}

/* sub_b962 (bank 0 $B962-$B975) */
void b0_select_player_walk_frame_from_x(M6 *m) {
    uint8_t x, vx, carry, a, v, z, n, y, old_a;
    uint16_t sum, sbc_sum;

    x = m->x;

    /* LDA ent_x,X ; LSR A x3 */
    vx = RAM(ent_x + x);
    carry = (vx >> 2) & 1u; /* carry out of the third LSR */

    /* LDA #$81 ; ADC #$00 */
    a = 0x81u;
    sum = (uint16_t)a + carry;
    a = (uint8_t)sum;
    carry = (sum & 0x100u) ? 1u : 0u;
    v = 0u;
    z = 0u;
    n = 1u;

    /* LDY $05F2,X */
    y = RAM(ent_player_state + x);
    z = (y == 0u) ? 1u : 0u;
    n = (y & 0x80u) ? 1u : 0u;

    /* BEQ skip ; SBC #$01 */
    if (z == 0u) {
        old_a = a;
        sbc_sum = (uint16_t)old_a + 0xFEu + carry;
        a = (uint8_t)sbc_sum;
        carry = (sbc_sum & 0x100u) ? 1u : 0u;
        v = (((old_a ^ 0x01u) & (old_a ^ a)) & 0x80u) ? 1u : 0u;
        z = (a == 0u) ? 1u : 0u;
        n = (a & 0x80u) ? 1u : 0u;
    }

    m->a = a;
    m->y = y;
    m->x = x;
    m->c = carry;
    m->z = z;
    m->n = n;
    m->v = v;

    b0_e_ba3f(m);
}

/* loc_b976 (bank 0 $B976-$B9CB) */
void b0_select_player_jump_or_crouch_frame(M6 *m) {
    uint8_t v;
    uint16_t ea;

    /* $B976 */
    m->a = RAM(unknown_05f0 + m->x);
    /* $B979 */
    v = m->a - 0x03;
    m->c = (m->a >= 0x03);
    m->z = (v == 0);
    m->n = (v & 0x80);
    /* $B97B */
    m->y = RAM(unknown_0539 + m->x);
    /* $B97E */
    if (m->y & 0x80) goto LB99D;
    /* $B980 */
    if (!m->c) goto LB98D;
    /* $B982 */
    m->a = 0x7C;
    /* $B984 */
    m->y = RAM(ent_vel_y + m->x);
    /* $B987 */
    if (!(m->y & 0x80)) { b0_e_b973(m); return; }
    /* $B989 */
    m->a = 0x74;
    /* $B98B */
    if (m->a) { b0_e_b973(m); return; }

LB98D:
    /* $B98D */
    m->a = RAM(ent_vel_y + m->x);
    /* $B990 */
    m->c = 0;
    /* $B991 */
    v = m->a;
    m->a += 0x02;
    m->v = (uint8_t)((~(v ^ 0x02) & (v ^ m->a)) & 0x80);
    m->c = (m->a < v);
    m->z = (m->a == 0);
    m->n = (m->a & 0x80);
    /* $B993 */
    v = m->a - 0x05;
    m->c = (m->a >= 0x05);
    m->z = (v == 0);
    m->n = (v & 0x80);
    /* $B995 */
    m->a = 0x2D;
    /* $B997 */
    if (!m->c) { b0_e_b973(m); return; }
    /* $B999 */
    m->a = 0x05;
    /* $B99B */
    if (m->a) { b0_e_b973(m); return; }

LB99D:
    /* $B99D */
    m->a = 0x2E;
    /* $B99F */
    if (!m->c) { b0_e_b973(m); return; }
    /* $B9A1 */
    m->a = 0x85;
    /* $B9A3 */
    if (m->a) { b0_e_b973(m); return; }

    /* $B9A5 */
    m->y = RAM(lives_or_score);
    /* $B9A7 */
    m->a = RAM(tmp_c7);
    /* $B9A9 */
    v = m->a - 0x03;
    m->c = (m->a >= 0x03);
    m->z = (v == 0);
    m->n = (v & 0x80);
    /* $B9AB */
    if (m->z) goto LB9B6;

    /* $B9AD */
    ea = 0xCAC0 + m->y;
    m->a = bus_read(m, ea);
    /* $B9B0 */
    m->a &= 0x04;
    /* $B9B2 */
    m->a |= RAM(0xEA);
    /* $B9B4 */
    if (m->a) { b0_loc_b9d4(m); return; }

LB9B6:
    /* $B9B6 */
    m->a = RAM(unknown_0539 + m->x);
    /* $B9B9 */
    if (m->a & 0x80) { b0_loc_b9d4(m); return; }
    /* $B9BB */
    m->a = RAM(joy_held + m->x);
    /* $B9BD */
    m->a &= 0x04;
    /* $B9BF */
    if (!m->a) { b0_loc_b9d4(m); return; }
    /* $B9C1 */
    RAM(ent_speed + m->x) = m->a;
    /* $B9C4 */
    m->y = RAM(player_char_type + m->x);
    /* $B9C7 */
    ea = 0xB9CC + m->y;
    m->a = bus_read(m, ea);
    /* $B9CA */
    if (m->a) { b0_e_ba3f(m); return; }
    b0_code_b9cc(m);
}

/* sub_b9ce (bank 0 $B9CE-$B9D0) */
void b0_jump_player_idle_anim_eeda(M6 *m) {
    b0_e_eeda(m);
}

/* sub_b9d1 (bank 0 $B9D1-$B9D3) */
void b0_jump_player_walk_anim_eec6(M6 *m) {
    b0_e_eec6(m);
}

/* loc_b9d4 (bank 0 $B9D4-$BA42) */
void b0_select_player_walk_cycle_frame(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(ent_speed + x);
    tmp = 0x20;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (!c) {
        m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_sub_b9ce(m);
        return;
    }
    a >>= 1;
    a >>= 1;
    a >>= 1;
    a >>= 1;
    tmp = RAM(ent_facing_dir_2 + x);
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ent_facing_dir_2 + x) = a;
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    a &= 0x07;
    y = a;
    a = RAM(unknown_0539 + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (n) {
        m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_sub_b9d1(m);
        return;
    }
    a = RAM(ent_move_dir + x);
    a &= 0x7F;
    tmp = 0x40;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        a = RAM(ent_field_000c);
        tmp = RAM(game_timer);
        sum = (unsigned)a + tmp + c;
        a = (uint8_t)sum;
        a >>= 1;
        a >>= 1;
        a >>= 1;
        a &= 0x03;
        y = a;
        a = RAM(unknown_05f0 + x);
        tmp = 0x03;
        c = (a >= tmp);
        a = bus_read(m, (uint16_t)(0x8A7E + y));
        if (c)
            goto L_BA3F;
        a = bus_read(m, (uint16_t)(0x8A7A + y));
        if (a != 0)
            goto L_BA3F;
    }
    a = RAM(unknown_05f0 + x);
    tmp = 0x03;
    c = (a >= tmp);
    a = bus_read(m, (uint16_t)(0x8A55 + y));
    if (c) {
        a = RAM(ent_flags_4a3 + x);
        a &= 0x10;
        tmp = 0x10;
        c = (a >= tmp);
        a = bus_read(m, (uint16_t)(0x8A65 + y));
        if (!c)
            goto L_BA3F;
        a = RAM(game_timer);
        a &= 0x03;
        if (a != 0)
            goto L_BA37;
        c = 1;
        tmp = RAM(unknown_05b3 + x);
        sum = (unsigned)a + tmp + c;
        a = (uint8_t)sum;
L_BA34:
        RAM(unknown_05b3 + x) = a;
L_BA37:
        y = RAM(unknown_05b3 + x);
        a = bus_read(m, (uint16_t)(0x8A6D + y));
        if (a == 0)
            goto L_BA34;
    }
L_BA3F:
    RAM(unknown_03b6 + x) = a;
    m->a = a; m->y = y;
}

/* sub_ba43 (bank 0 $BA43-$BA4F) */
void b0_play_footstep_sfx_e6_if_moving(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, v = m->v;
    uint8_t stk[16];
    int sp = 0;
    stk[sp++] = a;
    if (RAM(ent_speed + x) != 0) {
        a = 0xE6;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_9468(m);
        x = m->x; y = m->y; c = m->c;
    }
    a = stk[--sp];
    m->a = a; m->x = x; m->y = y; m->c = c;
}

/* sub_ba50 (bank 0 $BA50-$BA52) */
void b0_despawn_entity_ba50(M6 *m) {
    // Tail jump to sub_ee43
    b0_sub_ee43(m);
    return;
}

/* loc_ba53 (bank 0 $BA53-$BA6F) */
void b0_update_falling_hazard_and_anim_30(M6 *m) {
    b0_loc_ba9d(m);

    // Decrement entity HP; if it reaches zero, jump to sub_ba50 and return.
    uint8_t hp = RAM(ent_hp + m->x);
    if (--hp == 0) {
        RAM(ent_hp + m->x) = 0;
        b0_sub_ba50(m);
        return;
    }
    RAM(ent_hp + m->x) = hp;

    // Call e_8f17 with A = tmp_84[x] and carry cleared.
    m->a = RAM(tmp_84 + m->x);
    m->c = 0;
    b0_e_8f17(m);

    // Extract bit 1 from ent_field_000c and add it to 0x30.
    m->a = 0x30 + ((RAM(ent_field_000c) >> 1) & 1);

    // Store result to unknown_03d1[x]
    RAM(unknown_03d1 + m->x) = m->a;

    // Tail jump to e_cc7b
    b0_e_cc7b(m);
    return;
}

/* sub_ba70 (bank 0 $BA70-$BA77) */
void b0_toggle_hazard_flag_and_set_frame_39(M6 *m) {
    b0_sub_ecc5(m);
    m->a = 0x39;
    b0_sub_a702(m); return;
}

/* loc_ba78 (bank 0 $BA78-$BA81) */
void b0_check_hazard_speed_ff_trigger(M6 *m) {
    b0_sub_ba70(m);
    
    uint8_t speed = RAM(ent_speed + m->x);
    m->a = speed;
    
    // cmp #$FF
    uint8_t diff = m->a - 0xFF;
    m->c = (m->a >= 0xFF) ? 1 : 0;
    m->z = (diff == 0) ? 1 : 0;
    m->n = (diff & 0x80) ? 1 : 0;
    
    if (m->z == 0) {
        b0_loc_baa7(m);
    } else {
        b0_code_ba82(m);
    }
}

/* loc_ba82 (bank 0 $BA82-$BA9B) */
void b0_attach_hazard_to_target_entity(M6 *m)
{
    uint8_t a, x = m->x, y, c = 0, z = 0, n = 0, v = m->v, tmp;
    a = 0x0B;
    y = RAM(ent_field_593 + x);
    RAM(ent_facing_dir_2 + y) = a;
    a = RAM(ent_speed + y);
    tmp = 0xFF;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        a = RAM(unknown_00c8);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (z)
            goto L_BA99;
    }
    a = y;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ent_speed + x) = a;
L_BA99:
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_bc2a(m);
    a = m->a; x = m->x; y = m->y;
    m->a = a; m->x = x; m->y = y;
    b0_sub_ba9c(m);
}

/* sub_ba9c (bank 0 $BA9C-$BA9C) */
void b0_hazard_attach_noop_rts(M6 *m) {
    return;
}

/* check_stage3_shaft_entity_flag_and_call_handler (bank 0 $BA9D-$BAA6) */
void b0_check_stage3_shaft_entity_flag_and_call_handler(M6 *m) {
    // Fetch the action code from the per-entity table using the current X index.
    uint8_t action = RAM(unknown_03d1 + m->x);
    m->a = action;

    // If the action code is non-zero, dispatch to the primary handler and exit.
    if (action != 0) {
        b0_sub_ba9c(m);
        return;
    }

    // Otherwise, load the fallback action value and dispatch to the secondary handler.
    m->a = 0xF9;
    b0_sub_ecb6(m);
    return;
}

/* update_stage3_shaft_camera_check (bank 0 $BAA7-$BACA) */
void b0_update_stage3_shaft_camera_check(M6 *m) {
    // Compare camera X high byte with 0x1E
    m->a = RAM(camera_x_hi);
    if (m->a != 0x1E) {
        b0_e_9c4e(m);
    } else {
        b0_loc_9c70(m);
        b0_e_9c51(m);
    }

    // Perform standard entity processing
    b0_sub_8f6a(m);
    b0_sub_aa0e(m);

    // Branch based on zero/negative flags set by sub_aa0e
    if (m->z || m->n) {
        b0_sub_bbe9(m);
    } else {
        b0_sub_ba50(m);
        return;
    }

    // Fallback path
    m->a = 0xE2;
    b0_e_8ec7(m);
}

/* loc_bacb (bank 0 $BACB-$BAF4) */
void b0_update_hanging_hazard_timer_and_frame(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(ent_field_548 + x);
    if (a != 0) {
        m->a = a; m->y = y; m->v = v;
        b0_loc_ba78(m);
        return;
    }
    a = RAM(ent_speed + x);
    if (a != 0) {
        m->a = a; m->y = y; m->c = c; m->v = v;
        b0_update_stage3_shaft_entity_speed_and_state(m);
        return;
    }
    tmp = (uint8_t)(RAM(ent_timer_584 + x) - 1);
    RAM(ent_timer_584 + x) = tmp;
    z = (tmp == 0);
    if (z) {
        RAM(ent_counter_4df + x) = a;
        m->a = a; m->y = y; m->c = c; m->v = v;
        b0_check_entity_x_alignment_and_set_flag(m);
        a = m->a; y = m->y; c = m->c; v = m->v;
        m->a = a; m->y = y; m->c = c; m->v = v;
        b0_update_stage3_shaft_entity_speed_and_state(m);
        return;
    }
    a = RAM(ent_pos_depth + x);
    a = (uint8_t)(a - 0x90);
    tmp = 0x0C;
    c = (a >= tmp);
    if (c) {
        tmp = 0x18;
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        a = (uint8_t)sum;
        tmp = 0x18;
        c = (a >= tmp);
    }
    a = 0x37;
    tmp = 0x00;
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    m->a = a; m->y = y; m->c = c;
    b0_set_entity_left_hit_flag_and_call_handler(m);
}

/* set_entity_left_hit_flag_and_call_handler (bank 0 $BAF5-$BB04) */
void b0_set_entity_left_hit_flag_and_call_handler(M6 *m)
{
    uint8_t a = m->a, x = m->x, c = m->c, tmp;
    RAM(ent_sprite_frame + x) = a;
    a = RAM(ent_x + x);
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    a &= 0x80;
    RAM(ent_move_dir + x) = a;
    m->a = a; m->c = c;
    b0_sub_8a22(m);
}

/* update_stage3_shaft_entity_speed_and_state (bank 0 $BB05-$BB28) */
void b0_update_stage3_shaft_entity_speed_and_state(M6 *m) {
    // Advance the global tick counter
    uint8_t tick = RAM(unknown_00e9) + 1;
    RAM(unknown_00e9) = tick;

    // Determine the current entity's state
    b0_e_9c4e(m);
    uint8_t state = RAM(ent_state + m->x);
    if (state != 0) {
        b0_e_bb81(m);
        return;
    }

    // Initialize speed accumulator
    m->a = 0xFA;
    b0_sub_ee2d(m);

    // Increment base movement speed
    uint8_t speed = RAM(ent_speed + m->x) + 1;
    RAM(ent_speed + m->x) = speed;

    // Apply movement modifiers and flags
    b0_sub_8f6a(m);
    b0_sub_aa0e(m);

    // Handle zero or negative movement result
    if (m->a == 0) {
        b0_loc_bb45(m);
        return;
    }
    if (m->a & 0x80) {
        b0_e_bb4b(m);
        return;
    }

    // Calculate relative position to target
    b0_sub_a8a0(m);

    // Set target speed and apply directional logic
    m->a = 0x10;
    b0_e_8ec7(m);

    // Scale and finalize speed
    b0_sub_bb29(m);
}

/* update_stage3_shaft_entity_y_velocity_and_speed (bank 0 $BB29-$BB40) */
void b0_update_stage3_shaft_entity_y_velocity_and_speed(M6 *m) {
    // Set a default value for A and load Y from the entity's vertical velocity
    m->a = 0x33;
    m->y = RAM(ent_vel_y + m->x) + 1;

    // If the velocity was negative (bit 7 set), store the default A and return early
    if (m->y & 0x80) {
        RAM(unknown_03d1 + m->x) = m->a;
        return;
    }

    // Compute a modified speed value using 8-bit wraparound arithmetic
    m->a = RAM(ent_speed + m->x);
    m->a = (uint8_t)((m->a >> 1) + 0x60 + (m->a & 1));

    // Call the subroutine
    b0_e_ec42(m);

    // Fetch a value from the ROM table using the updated Y index and store it
    m->a = bus_read(m, 0xBB41 + m->y);
    RAM(unknown_03d1 + m->x) = m->a;
}

/* loc_bb45 (bank 0 $BB45-$BB85) */
void b0_trigger_boss_lunge_after_charge_50(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = m->v, tmp;
    a = RAM(zp_temp_1b);
    tmp = 0x50;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xBB21);
        return;
    }
    RAM(ent_player_dir + x)++;
    a = RAM(ent_player_dir + x);
    tmp = 0x50;
    c = (a >= tmp);
    if (!c) {
        m->a = a; m->x = x; m->y = y;
        b0_update_stage3_shaft_entity_y_velocity_and_speed(m);
        return;
    }
    a = RAM(ent_vel_y + x);
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    a = 0xD0;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xBB26);
        return;
    }
    RAM(ent_counter_4df + x) = 0x90;
    m->x = x; m->y = y; m->v = v;
    b0_check_entity_x_alignment_and_set_flag(m);
    y = m->y; v = m->v;
    tmp = RAM(ent_field_593 + x);
    tmp = (uint8_t)(tmp << 1);
    RAM(ent_field_593 + x) = tmp;
    tmp = RAM(ent_field_593 + x);
    c = tmp & 1;
    tmp >>= 1;
    RAM(ent_field_593 + x) = tmp;
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_clear_entity_flag_and_calc_x_distance(m);
    x = m->x; y = m->y; v = m->v;
    a = RAM(ent_flags_4a3 + x);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    a &= 0x80;
    RAM(ent_move_dir + x) = a;
    RAM(ent_speed + x) = 0x40;
    RAM(ent_player_dir + x) = 0x00;
    a = RAM(unknown_04fd + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_update_stage3_shaft_entity_z_and_speed(m);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_loc_bb86(m);
}

/* loc_bb86 (bank 0 $BB86-$BB8D) */
void b0_set_boss_lunge_anim_script_03(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, z = m->z, n = m->n, v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_a4f0(m);
    x = m->x; y = m->y; v = m->v;
    a = 0x03;
    m->a = a; m->x = x; m->y = y; m->v = v;
    b0_step_entity_anim_script(m);
}

/* update_stage3_shaft_entity_z_and_speed (bank 0 $BB8E-$BBE8) */
void b0_update_stage3_shaft_entity_z_and_speed(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_clear_entity_flag_and_calc_x_distance(m);
    x = m->x; y = m->y; v = m->v;
    a = RAM(ent_flags_4a3 + x);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    if (((uint8_t)(a ^ RAM(ent_move_dir + x)) & 0x80) != 0) {
        a = 0xF6;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_update_entity_speed(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        if (RAM(ent_speed + x) != 0)
            goto L_BBD5;
        a = RAM(ent_move_dir + x);
        a ^= 0x80;
        RAM(ent_move_dir + x) = a;
    }
    y = RAM(ent_field_593 + x);
    a = 0x28;
    m->a = a; m->x = x; m->y = y; m->c = c;
    b0_calc_entity_xy_diff_and_check_lives(m);
    a = m->a; c = m->c;
    if ((uint8_t)(a | RAM(ent_field_548 + y)) == 0) {
        a = RAM(ent_z + x);
        tmp = RAM(ent_z + y);
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        a = (uint8_t)sum;
        if (a >= 0x20)
            goto L_BBC8;
        a = 0x62;
        m->a = a; m->x = x;
        b0_clear_entity_flag_bit5_and_reset_fields(m);
    }
L_BBC8:
    a = RAM(ent_speed + x);
    tmp = 0x0A;
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    tmp = 0xF0;
    c = (a >= tmp);
    if (!c)
        RAM(ent_speed + x) = a;
L_BBD5:
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_8f6a(m);
    x = m->x; c = m->c; v = m->v;
    y = RAM(ent_field_593 + x);
    a = 0x00;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_c01d(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8f0a(m);
    a = m->a; x = m->x; y = m->y;
    RAM(ent_counter_4df + x)--;
    m->a = a; m->x = x; m->y = y;
    b0_update_stage3_shaft_entity_y_velocity_and_speed(m);
}

/* check_stage3_shaft_z_flag_and_call_handler (bank 0 $BBE9-$BBEC) */
void b0_check_stage3_shaft_z_flag_and_call_handler(M6 *m) {
    // Read the control byte from $00E6
    uint8_t flag = RAM(unknown_00e6);
    m->a = flag;

    // If bit 7 is set, decrement the entity timer and return
    if (flag & 0x80) {
        b0_sub_bbed(m);
        return;
    }

    // Otherwise, execute the alternate routine
    b0_e_bbfa(m);
}

/* decrement_entity_z_and_fall_threshold (bank 0 $BBED-$BBFA) */
void b0_decrement_entity_z_and_fall_threshold(M6 *m) {
    uint8_t idx = m->x;
    
    // Decrement the entity's timer and store result in A
    uint8_t timer = RAM(ent_z + idx);
    timer = (timer - 1) & 0xFF;
    RAM(ent_z + idx) = timer;
    m->a = timer;

    // If the timer wrapped around to 0xFF, decrement the associated high-byte field
    if (timer == 0xFF) {
        uint8_t field = RAM(ent_z_hi + idx);
        field = (field - 1) & 0xFF;
        RAM(ent_z_hi + idx) = field;
    }
}

/* sub_bbfb (bank 0 $BBFB-$BC13) */
void b0_oscillate_entity_vel_y_wave(M6 *m) {
    m->y = 0x10;
    RAM(zp_temp_1b) = m->a;
    
    // Add enemy state byte to accumulator (carry cleared beforehand)
    m->a = (m->a + RAM(ent_state + m->x)) & 0xFF;
    
    // Shift the saved accumulator value left
    RAM(zp_temp_1b) = (RAM(zp_temp_1b) << 1) & 0xFF;
    
    // Bitwise AND accumulator with the shifted value
    m->a &= RAM(zp_temp_1b);
    
    // If the result is non-zero, invert Y's bits (tya / eor #$FF / tay)
    if (m->a != 0) {
        m->y = m->y ^ 0xFF;
    }
    
    // Copy Y back to A
    m->a = m->y;
    
    // Increment enemy state byte
    RAM(ent_state + m->x)++;
    
    b0_e_8ec7(m);
    return;
}

/* check_stage2_ship_entity_flag_and_call_handler (bank 0 $BC14-$BC18) */
void b0_check_stage2_ship_entity_flag_and_call_handler(M6 *m) {
    m->a = RAM(unknown_0476 + m->x);
    // CMP #8 sets carry if A >= 8
    m->c = (m->a >= 0x08);
    
    b0_sub_bc19(m);
    return;
}

/* unknown_bc19 (bank 0 $BC19-$BC25) */
void b0_apply_vertical_vel_dc_or_24_by_carry(M6 *m) {
    m->a = 0x01;
    m->y = 0xDC;

    // If carry is clear, override Y with the alternate value
    if (!m->c) {
        m->y = 0x24;
    }

    // Store the final Y value into the zero-page temporary variable
    RAM(zp_temp_1b) = m->y;

    // Jump to the target routine
    b0_e_8ed1(m);
    return;
}

/* update_stage1_ship_entity_flags_and_handlers (bank 0 $BC26-$BC8C) */
void b0_update_stage1_ship_entity_flags_and_handlers(M6 *m)
{
    uint8_t a = m->a, x = m->x, y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    uint8_t stk[16];
    int sp = 0;
    a &= 0x1F;
    y = a;
    y--;
    RAM(zp_temp_1b) = y;
    a = RAM(ent_facing_dir_2 + y);
    y = a;
    RAM(tmp_1c) = a;
    a = bus_read(m, (uint16_t)(0xBC8D + y));
    RAM(tmp_1e) = a;
    y = RAM(zp_temp_1b);
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_efb9(m);
        x = m->x; y = m->y;
    }
    a = RAM(ent_flags_4a3 + y);
    a &= 0x40;
    RAM(tmp_1d) = a;
    a = RAM(ent_flags_4a3 + x);
    a &= 0xBF;
    a |= RAM(tmp_1d);
    RAM(ent_flags_4a3 + x) = a;
    y = RAM(tmp_1c);
    a = RAM(ent_field_000c);
    a >>= 1;
    a &= bus_read(m, (uint16_t)(0xBCCD + y));
    a ^= RAM(tmp_1e);
    if ((a & 0x80) == 0) {
        y = RAM(tmp_1d);
        m->a = a; m->x = x; m->y = y;
        b0_move_ent_x_by_a_dir_y(m);
        a = RAM(tmp_1d);
        a ^= 0x40;
        y = a;
        a = 0x20;
        m->a = a; m->x = x; m->y = y;
        b0_move_ent_x_by_a_dir_y(m);
        y = RAM(tmp_1c);
        a = bus_read(m, (uint16_t)(0xBCAD + y));
        y = RAM(zp_temp_1b);
        if (a == 0x99)
            goto L_BC7E;
        if (a == 0x98)
            goto L_BC81;
        c = 0;
        m->a = a; m->x = x; m->y = y; m->c = c;
        b0_set_ent_z_from_slot_y_plus_a(m);
        a = m->a;
    }
L_BC7E:
    y = RAM(tmp_1c);
    m->a = a; m->x = x; m->y = y;
    return;
L_BC81:
    a = RAM(zp_temp_1b);
    stk[sp++] = a;
    m->x = x;
    b0_sub_8ea3(m);
    x = m->x;
    a = stk[--sp];
    RAM(zp_temp_1b) = a;
    goto L_BC7E;
}

/* loc_bcf5 (bank 0 $BCF5-$BD39) */
void b0_update_arena_boss_walk_and_script(M6 *m) {
    m->a = 0x1E;
    RAM(scroll_gate) = m->a;

    uint8_t tmp_84_val = RAM(tmp_84 + m->x);
    if (tmp_84_val != 0) {
        uint8_t action = RAM(ent_player_action + m->x);
        uint8_t unk_04fd = RAM(unknown_04fd + m->x);
        if ((action | unk_04fd) == 0) {
            b0_sub_c35f(m);
            m->a = 0x1B;
            b0_sub_a702(m);
            b0_sub_bfbf(m);
            b0_sub_8a22(m);
            m->a = 0x40;
            b0_e_8f6d(m);
            b0_sub_89ad(m);
            RAM(tmp_84 + m->x) = tmp_84_val - 1;
            return;
        }
    }
    // LBD20: clear tmp_84 and fall through
    RAM(tmp_84 + m->x) = 0;

    // LBD25: check unk_04fd
    uint8_t unk_04fd = RAM(unknown_04fd + m->x);
    if (unk_04fd == 0) {
        b0_sub_bda0(m);
        return;
    }

    // Process entity flags
    uint8_t flags = RAM(ent_flags_4a3 + m->x);
    flags = (flags & 0x03) >> 1;
    m->a = (flags != 0) ? flags : 0x03;

    b0_sub_d282(m);
    b0_e_a4e5(m);
}

/* handle_player_action_state (bank 0 $BDA0-$BDB2) */
void b0_handle_player_action_state(M6 *m) {
    // Set initial action value and apply it to the entity's state buffer
    m->a = 0x1A;
    b0_sub_a702(m);

    // Load the entity's current action state from the player action array
    uint8_t action = RAM(ent_player_action + m->x);
    m->a = action;

    // Dispatch based on whether the action is active
    if (action == 0) {
        b0_e_9d54(m);
        b0_loc_beae(m);
    } else {
        b0_loc_bdb3(m);
    }
}

/* loc_bdb3 (bank 0 $BDB3-$BDC8) */
void b0_flip_entity_flags_from_table_bd5a(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, v = m->v, tmp;
    a = RAM(ent_player_action + x);
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_update_stage1_ship_entity_flags_and_handlers(m);
    x = m->x; y = m->y; v = m->v;
    a = bus_read(m, (uint16_t)(0xBD5A + y));
    a ^= RAM(ent_flags_4a3 + x);
    RAM(ent_flags_4a3 + x) = a;
    a = bus_read(m, (uint16_t)(0xBD3A + y));
    tmp = 0x11;
    c = (y >= tmp);
    z = (y == tmp);
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_update_stage1_ship_entity_state_and_flags(m);
        return;
    }
    m->a = a; m->x = x; m->y = y;
    b0_loc_bdc9(m);
}

/* loc_bdc9 (bank 0 $BDC9-$BDF5) */
void b0_shake_and_elevate_carried_target_z(M6 *m)
{
    uint8_t a, x = m->x, y, c = 0, v = 0, tmp;
    unsigned sum;
    a = RAM(ent_hp + x);
    a &= 0xF0;
    c = a & 1;
    a >>= 1;
    tmp = 0x40;
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    RAM(tmp_1c) = a;
    y = RAM(zp_temp_1b);
    tmp = RAM(ent_z + y);
    c = (a >= tmp);
    if (c) {
        RAM(ent_z + y) = a;
        tmp = 0x40;
        sum = (unsigned)a - tmp;
        v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        a = (uint8_t)sum;
        RAM(ent_height + y) = a;
        a = RAM(ent_field_000c);
        c = a & 1;
        a >>= 1;
        a &= 0x01;
        a ^= RAM(ent_x + y);
        RAM(ent_x + y) = a;
        a = 0xFF;
        RAM(ent_vel_y + y) = a;
    }
    m->a = a; m->c = c; m->v = v;
    b0_calc_hp_level_from_entity_hp(m);
    a = m->a; c = m->c; v = m->v;
    m->a = a; m->y = y; m->c = c; m->v = v;
    b0_update_stage1_ship_entity_state_and_flags(m);
}

/* update_stage1_ship_entity_state_and_flags (bank 0 $BDF6-$BE70) */
void b0_update_stage1_ship_entity_state_and_flags(M6 *m)
{
    uint8_t a = m->a, x = m->x, y, c = m->c, z = 0, v = m->v, tmp;
    unsigned sum;
    m->a = a; m->x = x;
    b0_sub_a702(m);
    y = RAM(zp_temp_1b);
    RAM(tmp_93) = RAM(unknown_04fd + y);
    a = RAM(ent_field_548 + y);
    if (a == 0) {
        y = RAM(ent_state_575 + x);
        if ((y & 0x80) == 0) {
            tmp = (uint8_t)(RAM(ent_counter_4df + x) + 1);
            RAM(ent_counter_4df + x) = tmp;
            z = (tmp == 0);
            if (z)
                goto L_BE6F;
            m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
            b0_sub_89ad(m);
            return;
        }
        RAM(unknown_00cf) = 0x0C;
        y = RAM(zp_temp_1b);
        a = 0x00;
        RAM(ent_player_action + x) = a;
        RAM(unknown_0539 + y) = a;
        a = RAM(tmp_93);
        if ((a & 0x80) == 0) {
            a >>= 1;
            x = a;
            a = bus_read(m, (uint16_t)(0xBE80 + x));
            x = RAM(player_1_input);
            if ((x & 0x80) == 0)
                goto L_BE2F;
        }
        a = 0x29;
L_BE2F:
        RAM(ent_field_50c + y) = a;
        if (a != 0x43) {
            tmp = 0x5B;
            c = (a >= tmp);
            z = (a == tmp);
            if (z)
                goto L_BE5F;
            if ((RAM(ent_state_575 + x) & 0x80) != 0) {
                y = 0x13;
                tmp = 0x92;
                c = (a >= tmp);
                z = (a == tmp);
                if (z)
                    goto L_BE52;
            }
            a = RAM(ent_state_575 + x);
            tmp = (uint8_t)((a << 1) | c);
            c = (a >> 7) & 1;
            a = tmp;
            a = 0x00;
            if (c)
                a = 0x08;
            tmp = RAM(level_load_step);
            sum = (unsigned)a + tmp + c;
            a = (uint8_t)sum;
            y = a;
L_BE52:
            a = bus_read(m, (uint16_t)(0xBD8C + y));
            RAM(ent_vel_y + x) = a;
            a = bus_read(m, (uint16_t)(0xBD79 + y));
            RAM(ent_speed + x) = a;
            m->a = a; m->x = x; m->y = y;
            return;
        }
L_BE5F:
        RAM(ent_vel_y + y) = 0x03;
        RAM(ent_speed + y) = 0x80;
        a = 0x10;
        RAM(ent_field_548 + x) = a;
        m->a = a; m->x = x; m->y = y;
        return;
    }
L_BE6F:
    a = 0x60;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_loc_be71(m);
}

/* set_entity_facing_dir_and_call_handler (bank 0 $BE9B-$BEAD) */
void b0_set_entity_facing_dir_and_call_handler(M6 *m) {
    m->a = 0x02;
    RAM(ent_facing_dir + m->x) = m->a;
    m->a = 0xF0;
    m->y = 0x02;
    b0_sub_bfc8(m);
    m->a = 0x0B;
    m->x = 0x15;
    b0_sub_84c0(m); return;
}

/* handle_player_action_state_and_entity_logic (bank 0 $BEAE-$BF3A) */
void b0_handle_player_action_state_and_entity_logic(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(ent_state_575 + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_set_entity_speed_to_max(m);
        a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_sub_89ad(m);
        a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_9c4e(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = 0x21;
        m->a = a; m->x = x;
        b0_sub_a702(m);
        a = RAM(ent_flags_4a3 + x);
        if ((a & 0x80) != 0) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
            b0_set_entity_facing_dir_and_call_handler(m);
            return;
        }
        a = RAM(ent_height + x);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_bf40(m);
            return;
        }
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_set_entity_facing_dir_and_call_handler(m);
        return;
    }
    a = RAM(ent_counter_4df + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (n) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_bf50(m);
        return;
    }
    if (!z) {
        RAM(ent_counter_4df + x)--;
        y = RAM(camera_x_hi);
        a = RAM(ent_z + x);
        tmp = bus_read(m, (uint16_t)(0xBCED + y));
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum < 0x100);
        a = (uint8_t)sum;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_unknown_bc19(m);
        a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_bfb4(m);
        return;
    }
    a = 0x01;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ent_vel_y + x) = a;
    c = 0;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8f17(m);
    x = m->x; c = m->c; v = m->v;
    a = RAM(ent_flags_4a3 + x);
    if ((a & 0x80) == 0) {
        a = RAM(ent_pos_x + x);
        tmp = 0x19;
        c = (a >= tmp);
        if (c) {
            tmp = 0xE7;
            c = (a >= tmp);
            if (!c)
                goto L_BF0D;
        }
        a ^= RAM(ent_pos_x + x);
    }
    a ^= RAM(ent_pos_x + x);
    a &= 0x80;
    y = a;
    a = 0x01;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_move_ent_x_by_a_dir_y(m);
    a = m->a; c = m->c; v = m->v;
L_BF0D:
    m->a = a; m->x = x; m->c = c; m->v = v;
    b0_sub_89ad(m);
    x = m->x; v = m->v;
    if (RAM(ent_z_hi + x) == 0) {
        y = RAM(camera_x_hi);
        a = RAM(ent_z + x);
        tmp = bus_read(m, (uint16_t)(0xBCED + y));
        c = (a >= tmp);
        z = (a == tmp);
        n = (((uint8_t)(a - tmp)) >> 7) & 1;
        if (!c) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_bf40(m);
            return;
        }
    }
    m->x = x; m->v = v;
    b0_check_entity_x_alignment_and_set_flag(m);
    v = m->v;
    a = RAM(ent_field_593 + x);
    a = (uint8_t)(a << 1);
    a >>= 1;
    y = a;
    a = RAM(unknown_0539 + y);
    a = (uint8_t)(a << 1);
    a |= RAM(ent_flags_4b2 + y);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    a |= RAM(ent_state_575 + y);
    if ((a & 0x80) == 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_bf41(m);
        return;
    }
    a = 0x60;
    RAM(ent_counter_4df + x) = a;
    m->a = a; m->x = x; m->y = y;
}

/* sub_bf3b (bank 0 $BF3B-$BF40) */
void b0_clear_entity_height(M6 *m)
{
    uint8_t a, x = m->x, z = 0;
    a = 0x00;
    z = (a == 0);
    RAM(ent_height + x) = a;
    m->a = a; m->z = z;
}

/* sub_bf41 (bank 0 $BF41-$BF6C) */
void b0_update_boss_dash_and_transition_anim(M6 *m)
{
    uint8_t a, x = m->x, y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    RAM(ent_counter_4df + x) = 0xE0;
    a = 0x58;
    y = 0x0C;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_bfdf(m);
    a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_bfbf(m);
    a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
    tmp = (uint8_t)(RAM(ent_counter_4df + x) + 1);
    RAM(ent_counter_4df + x) = tmp;
    z = (tmp == 0);
    n = (tmp >> 7) & 1;
    if (z) {
        RAM(ent_speed + x) = 0x00;
        a = 0x3D;
        y = RAM(level_load_step);
        tmp = 0x06;
        c = (y >= tmp);
        z = (y == tmp);
        n = (((uint8_t)(y - tmp)) >> 7) & 1;
        if (!z) {
            a = 0x4C;
            z = (a == 0);
            n = (a >> 7) & 1;
        }
        m->a = a; m->x = x; m->c = c; m->z = z; m->n = n;
        b0_clear_entity_flag_bit5_and_reset_fields(m);
        a = m->a; c = m->c; z = m->z; n = m->n;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_clear_entity_flag_and_calc_x_distance(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_9c5b(m);
    a = m->a; x = m->x; y = m->y;
    m->a = a; m->x = x; m->y = y;
    b0_update_entity_xy_and_call_handler(m);
}

/* update_entity_xy_and_call_handler (bank 0 $BF6D-$BFBE) */
void b0_update_entity_xy_and_call_handler(M6 *m)
{
    uint8_t a, x = m->x, y, c = 0, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    y = 0x00;
    a = RAM(ent_facing_dir_2 + x);
    tmp = RAM(ent_x_frac + x);
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ent_x_frac + x) = a;
    a = RAM(ent_field_50c + x);
    if ((a & 0x80) != 0)
        y--;
    tmp = RAM(ent_x + x);
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ent_x + x) = a;
    a = y;
    tmp = RAM(ent_x_hi + x);
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    RAM(ent_x_hi + x) = a;
    y = 0x00;
    a = RAM(ent_player_dir + x);
    tmp = RAM(ent_y_frac + x);
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ent_y_frac + x) = a;
    a = RAM(ent_field_5a2 + x);
    if ((a & 0x80) != 0)
        y--;
    tmp = RAM(ent_y + x);
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ent_y + x) = a;
    a = y;
    tmp = RAM(ent_y_hi + x);
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    RAM(ent_y_hi + x) = a;
    a = RAM(level_load_step);
    tmp = 0x08;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (z) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8f0a(m);
    x = m->x; y = m->y; v = m->v;
    a = RAM(ent_field_3c2 + x);
    tmp = 0x0B;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_89ad(m);
    a = m->a; x = m->x; y = m->y;
    m->a = a; m->x = x; m->y = y;
}

/* sub_bfbf (bank 0 $BFBF-$BFC5) */
void b0_play_sfx_57_slot12(M6 *m) {
    m->a = 0x57;
    m->x = 0x12;
    b0_e_946a(m);
}

/* set_entity_state_and_facing (bank 0 $BFC8-$BFDA) */
void b0_set_entity_state_and_facing(M6 *m) {
    uint8_t idx = m->x;

    // Store the entity's facing direction
    RAM(ent_facing_dir_2 + idx) = m->a;

    // Initialize two entity fields to 4
    RAM(ent_field_3c2 + idx) = 4;
    RAM(ent_field_593 + idx) = 4;

    // Set the entity's state and player direction from Y
    RAM(ent_state + idx) = m->y;
    RAM(ent_player_dir + idx) = m->y;
}

/* calc_entity_z_diff_and_set_vel_y (bank 0 $BFDB-$C040) */
void b0_calc_entity_z_diff_and_set_vel_y(M6 *m)
{
    uint8_t a, x = m->x, y, c = m->c, n = 0, tmp;
    unsigned sum;
    a = 0x0E;
    y = 0x14;
    RAM(zp_temp_1b) = a;
    RAM(ptr_23_hi) = y;
    y = 0x00;
    a = RAM(ent_field_593 + x);
    n = (a >> 7) & 1;
    RAM(tmp_1e) = a;
    if (!n)
        y--;
    RAM(tmp_1c) = y;
    a &= 0x7F;
    RAM(tmp_93) = a;
    y = a;
    a = RAM(zp_temp_1b);
    m->a = a; m->x = x; m->y = y; m->c = c;
    b0_sub_a7d9(m);
    x = m->x; c = m->c;
    y = RAM(unknown_00d3);
    a = RAM(ent_stage_2_timer + 8);
    m->a = a; m->y = y; m->c = c;
    b0_mul8_ya_hi_to_1b(m);
    a = m->a; c = m->c;
    RAM(ent_facing_dir_2 + x) = a;
    RAM(ent_field_50c + x) = RAM(zp_temp_1b);
    y = RAM(unknown_00d5);
    a = RAM(ent_stage_2_timer + 10);
    m->a = a; m->y = y; m->c = c;
    b0_mul8_ya_hi_to_1b(m);
    a = m->a; c = m->c;
    RAM(ent_player_dir + x) = a;
    RAM(ent_field_5a2 + x) = RAM(zp_temp_1b);
    y = RAM(tmp_93);
    RAM(zp_temp_1b) = RAM(ptr_23_hi);
    a = RAM(ent_z + y);
    tmp = RAM(ent_z + x);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ent_stage_2_timer + 8) = a;
    a = RAM(ent_z_hi + y);
    tmp = RAM(ent_z_hi + x);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    c = (sum < 0x100);
    a = (uint8_t)sum;
    y = a;
    a = RAM(ent_stage_2_timer + 8);
    tmp = RAM(zp_temp_1b);
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    if (c)
        y++;
    m->a = a; m->y = y; m->c = c;
    b0_mul8_ya_hi_to_1b(m);
    a = m->a; c = m->c;
    RAM(ent_field_4d0 + x) = a;
    a = RAM(zp_temp_1b);
    RAM(ent_vel_y + x) = a;
    m->a = a; m->x = x; m->y = y; m->c = c;
}

/* mul8_ya_hi_to_1b (bank 0 $C041-$C04C) */
void b0_mul8_ya_hi_to_1b(M6 *m)
{
    uint8_t a = m->a, y = m->y, c = 0, tmp;
    unsigned sum;
    RAM(zp_temp_1b) = y;
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    tmp = RAM(zp_temp_1b);
    sum = ((unsigned)tmp << 1) | c;
    tmp = (uint8_t)sum;
    RAM(zp_temp_1b) = tmp;
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    tmp = RAM(zp_temp_1b);
    sum = ((unsigned)tmp << 1) | c;
    tmp = (uint8_t)sum;
    RAM(zp_temp_1b) = tmp;
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    tmp = RAM(zp_temp_1b);
    sum = ((unsigned)tmp << 1) | c;
    c = (tmp >> 7) & 1;
    tmp = (uint8_t)sum;
    RAM(zp_temp_1b) = tmp;
    m->a = a; m->c = c;
}

/* init_player_1_facing_and_state (bank 0 $C04D-$C077) */
void b0_init_player_1_facing_and_state(M6 *m) {
    b0_sub_c7e7(m);
    m->x = RAM(player_1_input);
    m->a = 0x0D;
    RAM(ent_field_3c2 + m->x) = m->a;
    m->a = 0x90;
    RAM(ent_facing_dir_2 + m->x) = m->a;
    m->a = 0xE0;
    RAM(unknown_00eb) = m->a;
    m->a = 0x00;
    RAM(unknown_03d1 + m->x) = m->a;
    RAM(unknown_0476 + m->x) = m->a;
    
    RAM(ent_facing_dir_2 + m->x) -= 1;
    if (RAM(ent_facing_dir_2 + m->x) == 0) {
        b0_sub_c0cd(m);
        return;
    }
    
    m->a = RAM(ent_facing_dir_2 + m->x);
    m->a &= 0x87;
    if (m->a != 0) {
        return;
    }
    
    b0_sub_c078(m);
}

/* init_player_1_state_and_fields (bank 0 $C078-$C0CC) */
void b0_init_player_1_state_and_fields(M6 *m)
{
    uint8_t a, x = m->x, y, c = 0, z = 0, v = 0, tmp;
    unsigned sum;
    y = RAM(ent_player_action + x);
    m->x = x;
    b0_scan_entity_flags(m);
    x = m->x;
    m->x = x; m->y = y;
    b0_swap_entity_fields_between_players(m);
    a = RAM(level_load_step);
    tmp = 0x06;
    c = (a >= tmp);
    z = (a == tmp);
    if (!z) {
        a = 0x14;
        tmp = RAM(ent_z + x);
        sum = (unsigned)a + tmp + c;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        RAM(ent_z + x) = a;
    }
    RAM(ent_field_3c2 + x) = 0x0E;
    a = RAM(rng_state);
    a &= 0x0F;
    tmp = 0x78;
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ent_move_dir + x) = a;
    RAM(ent_counter_4df + x) = 0xDC;
    RAM(ent_timer_584 + x) = RAM(ent_timer_584 + y);
    a = RAM(rng_state);
    a &= 0x3F;
    a |= 0xC0;
    RAM(ent_speed + x) = a;
    a &= 0x01;
    tmp = 0x05;
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    RAM(ent_vel_y + x) = a;
    RAM(ent_facing_dir_2 + x) = 0x38;
    RAM(ent_flags_4b2 + x) = 0x01;
    a = x;
    a &= 0x03;
    RAM(ent_flags_4a3 + x) = a;
    a = 0x27;
    m->a = a; m->x = x; m->y = y; m->v = v;
    b0_load_player_action_data_and_decrement_timer(m);
}

/* update_entity_state_575_and_call_handler (bank 0 $C0CD-$C0E5) */
void b0_update_entity_state_575_and_call_handler(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, v = m->v, tmp;
    a = RAM(level_load_step);
    tmp = 0x06;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        a = 0xA8;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_ecb6(m);
        a = m->a; x = m->x; c = m->c; v = m->v;
        m->a = a; m->x = x; m->c = c; m->v = v;
        b0_increment_stage_timer_and_wrap(m);
        x = m->x;
    }
    y = RAM(ent_player_action + x);
    a = 0x01;
    RAM(ent_state_575 + y) = a;
    m->a = a; m->x = x; m->y = y;
    b0_clear_entity_collision_buffer(m);
}

/* decrement_stage_timer_and_call_handlers (bank 0 $C0E6-$C0FC) */
void b0_decrement_stage_timer_and_call_handlers(M6 *m) {
    // Initialize A register and call the facing direction handler.
    m->a = 0xDB;
    b0_e_bfc1(m);

    // Decrement the facing direction for the current entity (8-bit wrap).
    uint8_t facing = RAM(ent_facing_dir_2 + m->x);
    facing--;
    RAM(ent_facing_dir_2 + m->x) = facing;

    // If the facing direction wraps to zero, handle the state change and exit.
    if (facing == 0) {
        b0_e_c0e3(m);
        return;
    }

    // Otherwise, record the entity index and proceed with movement/physics updates.
    m->a = m->x;
    RAM(unknown_03d1 + m->x) = m->a;

    b0_e_8eab(m);
    b0_sub_8f6a(m);
    b0_sub_fd1e(m);
}

/* check_entity_movement_direction_and_speed_sign (bank 0 $C0FD-$C105) */
void b0_check_entity_movement_direction_and_speed_sign(M6 *m) {
    // Extract the high bit of the entity's move direction as a state flag
    m->a = RAM(ent_move_dir + m->x) & 0x80;
    // Pass this flag to Y for the next routine
    m->y = m->a;
    // Load the entity's current speed into A
    m->a = RAM(ent_speed + m->x);
    // Jump to the next routine (tail call)
    b0_sub_c106(m);
    return;
}

/* move_ent_x_by_a_dir_y (bank 0 $C106-$C11E) */
void b0_move_ent_x_by_a_dir_y(M6 *m) {
    uint8_t a = m->a;
    uint8_t y = m->y;
    uint8_t x = m->x;
    uint8_t carry = (y >= 1) ? 1 : 0;

    if (y >= 1) {
        a ^= 0xFF;
        y = 0xFF;
    }

    // Add low byte of entity X position
    uint16_t sum = (uint16_t)a + RAM(ent_x + x) + carry;
    RAM(ent_x + x) = (uint8_t)sum;

    // Add high byte of entity X position (A is loaded with Y before this addition)
    sum = (uint16_t)y + RAM(ent_x_hi + x) + (sum > 0xFF);
    RAM(ent_x_hi + x) = (uint8_t)sum;

    m->a = (uint8_t)sum;
    m->y = y;
}

/* update_stage1_ship_entity_position_and_collision (bank 0 $C11F-$C1A1) */
void b0_update_stage1_ship_entity_position_and_collision(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    a = RAM(ent_sprite_frame + x);
    if (a == 0) {
        a = 0x75;
        m->a = a; m->x = x; m->c = c; m->v = v;
        b0_sub_9468(m);
        x = m->x; c = m->c; v = m->v;
        a = RAM(ent_timer_584 + x);
        a &= 0x03;
        RAM(ent_counter_4df + x) = a;
        y = a;
        if (((0xA8 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xC100 | ((0xA8 + y) & 0xFF)));
        a = bus_read(m, (uint16_t)(0xC1A8 + y));
        RAM(ent_vel_y + x) = a;
        RAM(ent_flags_4b2 + x) = 0x01;
        RAM(ent_field_5a2 + x) = RAM(ent_z_hi + x);
        RAM(ent_z_hi + x) = 0x00;
        a = RAM(ent_x + x);
        a &= 0x03;
        if (a == 0)
            goto L_C172;
        m->x = x; m->c = c;
        b0_scan_entity_flags(m);
        x = m->x; c = m->c;
        a = RAM(player_1_input);
        RAM(unknown_0539 + x) = a;
        y = a;
        RAM(ent_timer_584 + x) = 0x38;
        RAM(ent_field_3c2 + x) = 0x09;
        RAM(ent_hp + x) = RAM(ent_hp + y);
        a = RAM(ent_flags_4a3 + y);
        a ^= 0x01;
        RAM(ent_flags_4a3 + x) = a;
        x = RAM(player_1_input);
    }
L_C172:
    tmp = (uint8_t)(RAM(ent_timer_584 + x) - 1);
    RAM(ent_timer_584 + x) = tmp;
    z = (tmp == 0);
    if (z) {
        m->a = a; m->x = x; m->y = y;
        b0_clear_entity_collision_buffer(m);
        return;
    }
    RAM(ent_sprite_frame + x) = 0x22;
    y = RAM(ent_counter_4df + x);
    if (((0xA2 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xC100 | ((0xA2 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xC1A2 + y));
    RAM(ent_move_dir + x) = a;
    if (((0xA5 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xC100 | ((0xA5 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xC1A5 + y));
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8f6d(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = 0x20;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8ec7(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = RAM(ent_field_5a2 + x);
    if (a == 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_89ad(m);
        a = m->a; x = m->x; y = m->y;
        m->a = a; m->x = x; m->y = y;
        return;
    }
    RAM(ent_field_5a2 + x)--;
    m->a = a; m->x = x; m->y = y;
    b0_check_level_load_step_and_set_entity_flag(m);
    return;
    m->a = a; m->x = x; m->y = y;
    b0_clear_entity_collision_buffer(m);
}

/* decrement_entity_x_and_call_state_handler (bank 0 $C1AB-$C1C2) */
void b0_decrement_entity_x_and_call_state_handler(M6 *m) {
    // Return cached value if it's already set.
    uint8_t a = RAM(unknown_00e3);
    if (a != 0) {
        m->a = a;
        return;
    }

    // Fetch the current stage value, cache it, and increment by 8.
    a = RAM(tmp_84 + m->x);
    RAM(unknown_00e3) = a;
    a += 8;
    RAM(tmp_84 + m->x) = a;
    m->a = a;

    // Decrement the entity's X coordinate.
    uint8_t x_pos = RAM(ent_x + m->x);
    x_pos--;
    RAM(ent_x + m->x) = x_pos;

    // If the entity hasn't reached the left edge yet, exit.
    if (x_pos != 0) {
        return;
    }

    // Otherwise, proceed to the next routine.
    b0_sub_ee43(m);
}

/* handle_stage3_shaft_entity_state (bank 0 $C1C3-$C1D3) */
void b0_handle_stage3_shaft_entity_state(M6 *m) {
    // Set up slot and bank index for the far call trampoline
    m->x = 0x15;
    m->y = 0x02;
    far_call(m, 0x02, 0x15);

    // Load the entity state for the current slot
    m->a = RAM(ent_state_575 + m->x);

    // Dispatch to the appropriate handler based on the state
    if (m->a == 0) {
        b0_e_c1c2(m);
    } else {
        b0_e_c1bf(m);
    }
}

/* update_stage3_shaft_entity_z_x_diff_and_move_dir (bank 0 $C1D4-$C25D) */
void b0_update_stage3_shaft_entity_z_x_diff_and_move_dir(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(ent_player_action + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xC1D1);
        return;
    }
    a = RAM(ent_field_3c2 + x);
    tmp = 0x14;
    sum = (unsigned)a - tmp;
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    y = a;
    if ((RAM(ent_state_575 + y) & 0x80) == 0) {
        if (RAM(ent_is_boss + y) != 0)
            goto L_C214;
        a = RAM(ent_move_dir + x);
        if (a >= 0x02)
            goto L_C1F7;
        a = 0x00;
        RAM(ent_player_action + x) = a;
        m->a = a; m->x = x; m->y = y;
        return;
    }
L_C1F7:
    a = 0x02;
    z = (a == 0);
    n = (a >> 7) & 1;
    c = 0;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8f17(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = RAM(ent_facing_dir_2 + x);
    a &= 0x80;
    RAM(ent_move_dir + x) = a;
    a = RAM(ent_field_50c + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8f6d(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = RAM(ent_field_50c + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8f6d(m);
    x = m->x;
    goto L_C22A;
L_C214:
    a = x;
    RAM(ent_is_boss + y) = a;
    a = RAM(ent_sprite_frame + x);
    tmp = 0x20;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (!c) {
        tmp = (uint8_t)(RAM(ent_sprite_frame + x) + 1);
        RAM(ent_sprite_frame + x) = tmp;
        z = (tmp == 0);
        n = (tmp >> 7) & 1;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_efb9(m);
    a = 0x24;
    m->a = a; m->x = x; m->y = y; m->c = c;
    b0_set_ent_z_from_slot_y_plus_a(m);
L_C22A:
    y = RAM(ent_player_action + x);
    a = RAM(ent_z + y);
    tmp = RAM(ent_z + x);
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ent_counter_4df + x) = a;
    a = RAM(ent_z_hi + y);
    tmp = RAM(ent_z_hi + x);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    a = (uint8_t)sum;
    RAM(ent_player_dir + x) = a;
    a = RAM(ent_x + y);
    tmp = RAM(ent_x + x);
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ent_field_5a2 + x) = a;
    a = RAM(ent_x_hi + y);
    tmp = RAM(ent_x_hi + x);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ent_facing_dir_2 + x) = a;
    if (c) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = 0xFF;
    a ^= RAM(ent_field_5a2 + x);
    RAM(ent_field_5a2 + x) = a;
    m->a = a; m->x = x; m->y = y;
}

/* loc_c25e (bank 0 $C25E-$C265) */
void b0_play_sfx_9b_and_despawn_entity(M6 *m) {
    // Load the initial value into the accumulator
    m->a = 0x9B;
    
    // Execute the first subroutine
    b0_sub_9468(m);
    
    // Tail-call the second subroutine and return
    b0_sub_ee43(m);
    return;
}

/* update_stage3_shaft_entity_state_and_timer (bank 0 $C266-$C2C2) */
void b0_update_stage3_shaft_entity_state_and_timer(M6 *m)
{
    uint8_t a, x = m->x, y, c = m->c, z = 0, v = m->v, tmp;
    uint8_t stk[16];
    int sp = 0;
    a = 0x99;
    m->a = a; m->x = x; m->c = c; m->v = v;
    b0_sub_9468(m);
    x = m->x; v = m->v;
    y = RAM(ent_player_action + x);
    a = RAM(unknown_04fd + y);
    tmp = 0x52;
    c = (a >= tmp);
    z = (a == tmp);
    if (!z) {
        tmp = 0x54;
        c = (a >= tmp);
        z = (a == tmp);
        if (!z)
            goto L_C2A3;
    }
    if (RAM(unknown_00ed) == 0) {
        x = RAM(unknown_00e5 + 3);
        a = 0x68;
        m->a = a; m->x = x; m->y = y; m->v = v;
        b0_calc_entity_xy_diff_and_check_lives(m);
        a = m->a; v = m->v;
        stk[sp++] = a;
        a = RAM(unknown_0095);
        a &= 0x80;
        RAM(ent_move_dir + y) = a;
        c = a & 1;
        a >>= 1;
        a |= 0x08;
        RAM(ent_flags_4a3 + y) = a;
        x = RAM(player_1_input);
        a = stk[--sp];
        z = (a == 0);
        if (z)
            goto L_C2A3;
    }
    RAM(ent_field_50c + y) = 0x01;
    a = 0x40;
    z = (a == 0);
    RAM(ent_speed + y) = a;
    if (!z)
        goto L_C2A8;
L_C2A3:
    tmp = (uint8_t)(RAM(ent_counter_4df + x) - 1);
    RAM(ent_counter_4df + x) = tmp;
    z = (tmp == 0);
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_loc_c25e(m);
        return;
    }
L_C2A8:
    y = RAM(ent_player_action + x);
    m->x = x; m->y = y;
    b0_swap_entity_fields_between_players(m);
    if (RAM(ent_player_state + y) != 0) {
        a = 0x06;
        m->a = a; m->x = x; m->y = y; m->c = c;
        b0_set_ent_z_from_slot_y_plus_a(m);
    }
    a = RAM(ent_field_000c);
    a >>= 1;
    a &= 0x01;
    a |= 0x24;
    RAM(ent_sprite_frame + x) = a;
    m->a = a; m->x = x; m->y = y;
}

/* increment_stage3_shaft_entity_x_threshold (bank 0 $C2C3-$C2D4) */
void b0_increment_stage3_shaft_entity_x_threshold(M6 *m) {
    m->a = 0x45;
    b0_sub_fdd1(m);

    // If sub_fdd1 didn't find a match, handle it and exit.
    if (!m->z) {
        b0_e_c2c2(m);
        return;
    }

    uint8_t entity_x = RAM(ent_x + m->x);
    m->a = entity_x;

    // If the entity's X position is 0x21, handle it and exit.
    if (entity_x == 0x21) {
        b0_e_c2c2(m);
        return;
    }

    // Otherwise, increment the entity's X position.
    RAM(ent_x + m->x)++;
}

/* update_stage3_shaft_entity_x_and_flags (bank 0 $C2D5-$C312) */
void b0_update_stage3_shaft_entity_x_and_flags(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    RAM(scroll_gate) = 0x1E;
    a = 0x40;
    RAM(tmp_c7) = a;
    RAM(ent_flags_4a3 + x) = a;
    a = RAM(ent_field_5a2 + x);
    if (a != 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_increment_stage3_shaft_entity_x_threshold(m);
        return;
    }
    y = 0x08;
    a = 0x10;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_bbfd(m);
    x = m->x; y = m->y; v = m->v;
    m->x = x; m->y = y; m->v = v;
    b0_reset_players_links_and_anim(m);
    x = m->x; y = m->y; v = m->v;
    a = RAM(ent_timer_584 + x);
    RAM(ent_timer_584 + x)++;
    tmp = 0x82;
    c = (a >= tmp);
    if (c) {
        tmp = 0xD0;
        c = (a >= tmp);
        if (!c)
            goto L_C308;
        tmp = (uint8_t)(RAM(ent_x + x) - 1);
        RAM(ent_x + x) = tmp;
        z = (tmp == 0);
        if (z)
            goto L_C30D;
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = 0x10;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8f6d(m);
    x = m->x; y = m->y;
L_C308:
    a = 0xF8;
    m->a = a; m->x = x; m->y = y;
    b0_sub_a702(m);
    return;
L_C30D:
    RAM(ent_field_5a2 + x)++;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_increment_stage_timer_and_wrap(m);
}

/* loc_c313 (bank 0 $C313-$C317) */
void b0_check_hazard_hit_on_player_c313(M6 *m) {
    b0_loc_cc86(m);
    if (m->c) {
        b0_sub_c329(m);
        return;
    }
    b0_code_c318(m);
    return;
}

/* loc_c318 (bank 0 $C318-$C328) */
void b0_apply_hazard_hit_damage_20(M6 *m)
{
    uint8_t a, x, y = m->y, c = m->c, v = m->v;
    x = 0xE6;
    a = 0x20;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_clear_entity_status_and_call_handler(m);
    x = m->x; y = m->y;
    a = RAM(ent_state_575 + y);
    if ((a & 0x80) != 0) {
        m->a = a; m->x = x; m->y = y;
        b0_sub_c329(m);
        return;
    }
    a = 0x18;
    RAM(ent_state_575 + y) = a;
    m->a = a; m->x = x; m->y = y;
    b0_sub_c329(m);
}

/* sub_c329 (bank 0 $C329-$C329) */
void b0_hazard_hit_noop_rts(M6 *m) {
    return;
}

/* loc_c32a (bank 0 $C32A-$C35B) */
void b0_update_stage3_or_stage4_projectile(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v;
    uint8_t stk[16];
    int sp = 0;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_c35f(m);
    a = m->a; y = m->y; c = m->c; v = m->v;
    if (c) {
        m->a = a; m->x = x; m->y = y;
        b0_sub_c35c(m);
        return;
    }
    a = RAM(ent_move_dir + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    stk[sp++] = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_cc7b(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = stk[--sp];
    RAM(ent_move_dir + x) = a;
    if ((RAM(ent_hp + x) & 0x80) != 0) {
        a = 0x10;
        y = 0x40;
        z = (y == 0);
        n = (y >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_bbfd(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
    }
    a = RAM(ent_timer_584 + x);
    z = (a == 0);
    RAM(ent_speed + x) = a;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_9e52(m);
        a = m->a; x = m->x; y = m->y; v = m->v;
        m->a = a; m->x = x; m->y = y; m->v = v;
        b0_load_entity_speed_and_flags_from_table(m);
        return;
    }
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_8ea3(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = 0x40;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_cc42(m);
}

/* sub_c35c (bank 0 $C35C-$C35E) */
void b0_despawn_projectile_c35c(M6 *m) {
    b0_sub_ee43(m);
    return;
}

/* sub_c35f (bank 0 $C35F-$C36D) */
void b0_check_entity_offscreen_or_frame_zero(M6 *m) {
    // Load entity flags into the accumulator
    m->a = RAM(ent_flags_4a3 + m->x);

    // If the condition value is zero, call the subroutine and clear the accumulator
    if (RAM(unknown_03d1 + m->x) == 0) {
        b0_sub_baf5(m);
        m->a = 0;
    }

    // Rotate accumulator left through carry
    uint8_t carry_out = (m->a >> 7) & 1;
    m->a = (m->a << 1) | m->c;
    m->c = carry_out;
}

/* loc_c36e (bank 0 $C36E-$C381) */
void b0_check_spawner_counter_48_68_b0(M6 *m) {
    uint8_t val = RAM(ent_state + m->x);
    val++;
    RAM(ent_state + m->x) = val;
    m->a = val;
    m->z = (val == 0);
    m->n = (val & 0x80);

    if (m->z) { b0_loc_c385(m); return; }

    m->c = (m->a >= 0x48);
    m->z = (m->a == 0x48);
    m->n = (m->a & 0x80);
    if (m->z) { b0_loc_c385(m); return; }

    m->c = (m->a >= 0x68);
    m->z = (m->a == 0x68);
    m->n = (m->a & 0x80);
    if (m->z) { b0_loc_c385(m); return; }

    m->a ^= 0xB0;
    m->z = (m->a == 0);
    m->n = (m->a & 0x80);

    if (m->z) { b0_code_c382(m); return; }
    b0_e_c36d(m); return;
}

/* loc_c385 (bank 0 $C385-$C3A0) */
void b0_spawn_falling_bomb_type21(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c;
    a = RAM(ent_flags_4a3 + x);
    if ((a & 0x80) != 0) {
        m->a = a; m->x = x; m->y = y;
        b0_sub_c35c(m);
        return;
    }
    m->x = x; m->c = c;
    b0_scan_entity_flags(m);
    x = m->x; c = m->c;
    y = RAM(player_1_input);
    m->x = x; m->y = y;
    b0_swap_entity_fields_between_players(m);
    RAM(ent_field_3c2 + x) = 0x21;
    RAM(ent_vel_y + x) = 0x0A;
    a = 0xEB;
    m->a = a; m->x = x; m->y = y; m->c = c;
    b0_sub_ecb6(m);
}

/* loc_c3a1 (bank 0 $C3A1-$C3C3) */
void b0_update_homing_hazard_or_spark_c3a1(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_c35f(m);
    a = m->a; y = m->y; c = m->c; v = m->v;
    if (c) {
        m->a = a; m->x = x; m->y = y;
        b0_sub_c35c(m);
        return;
    }
    a = RAM(ent_field_548 + x);
    if (a == 0) {
        a = 0xF6;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_9468(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = 0x70;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_bb37(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        m->x = x; m->c = c; m->v = v;
        b0_sub_8a22(m);
        c = m->c; v = m->v;
        a = RAM(ent_timer_584 + x);
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_8f6d(m);
        a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_loc_c313(m);
        return;
    }
    m->a = a; m->x = x;
    b0_sub_ba70(m);
    a = m->a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_loc_c3c4(m);
}

/* loc_c3c4 (bank 0 $C3C4-$C3CE) */
void b0_apply_upward_bounce_fc_and_move(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v;
    a = 0xFC;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_update_entity_speed(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8f6d(m);
    a = m->a; x = m->x; y = m->y;
    m->a = a; m->x = x; m->y = y;
    b0_sub_8ea3(m);
}

/* sub_c3d4 (bank 0 $C3D4-$C3ED) */
void b0_reflect_entity_move_dir_on_wall(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = 0, n = 0, tmp;
    unsigned sum;
    m->a = a; m->y = y;
    b0_clamp_stage4_entity_position(m);
    a = m->a; y = m->y;
    if (y == 0x00) {
        m->a = a; m->y = y;
        return;
    }
    a = RAM(ent_move_dir + x);
    if (((0xCF + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xC300 | ((0xCF + y) & 0xFF)));
    a = (uint8_t)(a - bus_read(m, (uint16_t)(0xC3CF + y)));
    n = (a >> 7) & 1;
    if (!n) {
        m->a = a; m->y = y;
        return;
    }
    a ^= 0xFF;
    c = 1;
    if (((0xCF + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xC300 | ((0xCF + y) & 0xFF)));
    tmp = bus_read(m, (uint16_t)(0xC3CF + y));
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    RAM(ent_move_dir + x) = a;
    m->a = a; m->y = y;
}

/* loc_c3ee (bank 0 $C3EE-$C407) */
void b0_update_exploding_mine_frame_5c(M6 *m) {
    uint8_t val = RAM(unknown_03d1 + m->x);
    m->a = val;
    
    uint8_t diff = m->a - 0x5C;
    m->c = (m->a >= 0x5C);
    m->z = (diff == 0);
    m->n = (diff & 0x80);
    
    if (m->z) {
        b0_code_c426(m);
        return;
    }
    
    m->a = 0x00;
    m->z = 1; m->n = 0;
    RAM(unknown_00eb) = m->a;
    
    m->a = 0x80;
    m->z = 0; m->n = 1;
    RAM(ent_speed + m->x) = m->a;
    
    b0_e_8f6d(m);
    
    val = RAM(unknown_03d1 + m->x);
    m->a = val;
    m->a &= 0x01;
    m->z = (m->a == 0);
    m->n = (m->a & 0x80);
    
    if (m->z) {
        b0_sub_c40a(m);
        return;
    }
    
    b0_code_c408(m);
    return;
}

/* sub_c40a (bank 0 $C40A-$C425) */
void b0_spawn_4way_mine_shrapnel_and_despawn(M6 *m)
{
    uint8_t a = m->a, x = m->x, y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    do {
        RAM(ent_move_dir + x) = a;
        y = 0x00;
        a = 0x0E;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_9495(m);
        y = m->y;
        x = RAM(player_1_input);
        a = RAM(ent_move_dir + x);
        tmp = 0x40;
        sum = (unsigned)a + tmp;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
    } while (!c);
    a = 0x47;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_ecb6(m);
    a = m->a; x = m->x; y = m->y;
    m->a = a; m->x = x; m->y = y;
    b0_clear_entity_collision_buffer(m);
}

/* sub_c429 (bank 0 $C429-$C434) */
void b0_init_explosion_state_30(M6 *m) {
    m->a = 0x05;
    RAM(ent_facing_dir + m->x) = m->a;
    m->y = 0x01;
    m->a = 0x30;
    b0_sub_bfc8(m);
    return;
}

/* sub_c435 (bank 0 $C435-$C43A) */
void b0_reflect_dir_and_continue_c4cf(M6 *m) {
    b0_sub_c3d4(m);
    b0_e_c4cf(m);
}

/* loc_c43b (bank 0 $C43B-$C45E) */
void b0_tick_stage4_mine_countdown_timer(M6 *m) {
    uint8_t val;

    m->y = RAM(unknown_03d1 + m->x);
    m->a = 5;
    m->c = (m->y >= 0x5C);
    m->z = (m->y == 0x5C);
    m->n = 0;
    if (!m->c) m->a = 8;
    RAM(tmp_84 + m->x) = m->a;

    m->a = RAM(game_timer);
    m->a &= 3;
    m->z = (m->a == 0);
    m->n = (m->a & 0x80) ? 1 : 0;
    if (!m->z) { b0_e_c473(m); return; }

    val = RAM(ent_field_548 + m->x);
    val++;
    RAM(ent_field_548 + m->x) = val;
    m->z = (val == 0);
    m->n = (val & 0x80) ? 1 : 0;
    if (m->z) { b0_code_c426(m); return; }

    m->a = RAM(ent_field_548 + m->x);
    m->c = (m->a >= 0xF0);
    m->z = (m->a == 0xF0);
    m->n = (m->a & 0x80) ? 1 : 0;
    if (!m->c) { b0_e_c473(m); return; }

    m->c = (m->y >= 0xFE);
    m->z = (m->y == 0xFE);
    m->n = 0;
    if (m->c) { b0_sub_c464(m); return; }

    b0_code_c45f(m);
}

/* loc_c45f (bank 0 $C45F-$C463) */
void b0_store_mine_palette_flash_flags(M6 *m)
{
    uint8_t a = m->a, x = m->x;
    a &= 0x03;
    RAM(ent_flags_4a3 + x) = a;
    m->a = a;
    b0_sub_c464(m);
}

/* sub_c464 (bank 0 $C464-$C478) */
void b0_check_mine_detonate_or_move(M6 *m) {
    m->a = RAM(ent_field_548 + m->x);
    if (m->a == 0xFF) {
        b0_e_bea7(m);
        m->x = RAM(player_1_input);
        b0_loc_c3ee(m);
        return;
    } else {
        b0_e_c47d(m);
        b0_e_c495(m);
        return;
    }
}

/* sub_c479 (bank 0 $C479-$C487) */
void b0_lock_scroll_32_and_move_entity(M6 *m) {
    m->a = 0x32;
    RAM(scroll_gate) = m->a;
    m->a = 0x20;
    m->a |= RAM(ent_flags_4a3 + m->x);
    RAM(ent_flags_4a3 + m->x) = m->a;
    b0_sub_8f6a(m);
    return;
}

/* loc_c488 (bank 0 $C488-$C4B2) */
void b0_update_stage4_spinner_frame_and_dir(M6 *m) {
    m->a = RAM(ent_move_dir + m->x);
    m->a &= 0x3C;
    if (m->a != 0) goto LC492;

    RAM(ent_move_dir + m->x)++;

LC492:
    b0_sub_c479(m);

    m->y = RAM(ent_field_3c2 + m->x);
    if (m->y == 0x27) {
        b0_sub_c435(m);
        return;
    }

    m->a = RAM(ent_speed + m->x);
    m->c = m->a & 1;
    m->a >>= 1;

    b0_e_ec42(m);

    m->a = m->y;
    m->c = 0;
    m->a = (m->a + RAM(tmp_84 + m->x) + m->c) & 0xFF;

    m->y = m->a;
    m->a = bus_read(m, 0xC677 + m->y);
    RAM(unknown_03d1 + m->x) = m->a;

    if (m->y < 0x0C) {
        b0_sub_c4c7(m);
        return;
    }

    b0_code_c4b3(m);
}

/* loc_c4b3 (bank 0 $C4B3-$C4C6) */
void b0_check_stage4_entity_in_bounds_or_despawn(M6 *m)
{
    uint8_t a, x = m->x, z = 0, n = 0;
    a = RAM(ent_x_hi + x);
    a |= RAM(ent_y_hi + x);
    if (a != 0) {
        m->a = a;
        b0_clear_entity_collision_buffer(m);
        return;
    }
    RAM(ent_flags_4a3 + x) = 0x02;
    a = 0x07;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->z = z; m->n = n;
        b0_e_c4da(m);
        return;
    }
    m->a = a;
    b0_clear_entity_collision_buffer(m);
}

/* sub_c4c7 (bank 0 $C4C7-$C592) */
void b0_update_stage4_space_enemy_and_laser_hit(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    uint8_t stk[16];
    int sp = 0;
    a = 0x00;
    RAM(ent_x_hi + x) = a;
    RAM(ent_y_hi + x) = a;
    a = RAM(ent_timer_584 + x);
    tmp = 0x04;
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    tmp = 0x10;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (z) {
        c = a & 1;
        a >>= 1;
        z = (a == 0);
        n = (a >> 7) & 1;
    }
    stk[sp++] = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_c691(m);
    y = m->y;
    a = stk[--sp];
    RAM(tmp_1c) = a;
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    RAM(tmp_1d) = a;
    x = RAM(player_1_input);
    z = (x == 0);
    m->a = a; m->y = y; m->z = z;
    b0_get_entity_flag_from_game_timer_bit(m);
    a = m->a; y = m->y; z = m->z;
    if (z) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(ent_state_575 + y);
    a |= RAM(ent_field_548 + y);
    if (a != 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(ent_x + y);
    tmp = RAM(ent_x + x);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    c = (sum < 0x100);
    a = (uint8_t)sum;
    tmp = RAM(tmp_1c);
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    tmp = RAM(tmp_1d);
    c = (a >= tmp);
    if (c) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(ent_y + y);
    tmp = RAM(ent_y + x);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    c = (sum < 0x100);
    a = (uint8_t)sum;
    tmp = RAM(tmp_1c);
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    if (a >= RAM(tmp_1d)) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(ent_sprite_frame + x);
    tmp = 0xFE;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        RAM(tmp_97) = y;
        m->y = y; m->c = c; m->v = v;
        b0_clear_entity_collision_buffer(m);
        y = m->y; c = m->c; v = m->v;
        x = RAM(player_1_input);
        a = 0x09;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0x9162);
        return;
    }
    tmp = 0x5C;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        RAM(ent_field_548 + x) = 0xFF;
        a = y;
        x = a;
        a = 0xFF;
        if (a != 0)
            goto L_C583;
    }
    RAM(zp_temp_1b) = y;
    x = 0x0F;
    y = 0x05;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
    far_call(m, y, x);
    x = m->x; y = m->y; c = m->c; v = m->v;
    m->x = x; m->y = y;
    b0_sub_c593(m);
    y = m->y;
    a = RAM(ent_title_screen_stage);
    a ^= 0x06;
    if (a == 0) {
        RAM(tmp_87) = x;
        m->a = a; m->c = c;
        b0_sub_8624(m);
        a = m->a; c = m->c;
        a &= 0x80;
        tmp = 0x40;
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        c = (sum < 0x100);
        a = (uint8_t)sum;
        tmp = RAM(ent_move_dir + y);
        sum = (unsigned)a + tmp + c;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        RAM(ent_move_dir + y) = a;
        y = 0x18;
        z = (y == 0);
        n = (y >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_c578(m);
        y = m->y; v = m->v;
        x = RAM(tmp_87);
        a = RAM(ent_state_575 + x);
        if ((a & 0x80) != 0) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
        RAM(ent_facing_dir_5 + x) = 0x80;
        a = 0x3B;
        m->a = a; m->x = x; m->y = y; m->v = v;
        b0_load_player_action_data_and_decrement_timer(m);
        return;
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM((uint8_t)(zp_temp_1b + x));
    tmp = RAM(ent_speed + y);
    c = (a >= tmp);
    a = RAM((uint8_t)(tmp_1d + x));
    if (!c) {
        a = RAM(ent_move_dir + y);
        a ^= 0x80;
    }
    RAM(ent_move_dir + y) = a;
    y = 0x08;
    RAM(ent_speed + x) = 0x00;
    RAM(ent_state_575 + x) = 0x18;
    a = y;
L_C583:
    y = 0x01;
    z = (y == 0);
    n = (y >> 7) & 1;
    RAM(zp_temp_1b) = y;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_edaa(m);
    a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
    tmp = RAM(tmp_1e);
    sum = ((unsigned)tmp << 1) | c;
    c = (tmp >> 7) & 1;
    tmp = (uint8_t)sum;
    RAM(tmp_1e) = tmp;
    if (c) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = 0x3D;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_9468(m);
}

/* sub_c593 (bank 0 $C593-$C5A0) */
void b0_init_stage4_boss_tail_segment(M6 *m) {
    uint8_t y = RAM(player_1_input);
    m->y = y;
    RAM(ent_facing_dir_5 + m->x) = 0x60;
    m->a = RAM(ent_move_dir + y);
    RAM(unknown_05b3 + m->x) = m->a;
}

/* sub_c5a1 (bank 0 $C5A1-$C63F) */
void b0_update_stage4_asteroid_or_drone_ai(M6 *m) {
    m->a = 0x65;
    RAM(unknown_03d1 + m->x) = m->a;
    b0_sub_c3d4(m);
    RAM(tmp_b2 + m->x) >>= 1;
    RAM(tmp_b2 + m->x) <<= 1;
    m->a = 0x08;
    RAM(tmp_84 + m->x) = m->a;
    b0_e_c4da(m); return;
}

/* sub_c640 (bank 0 $C640-$C645) */
void b0_prep_stage4_shot_speed_f0(M6 *m) {
    m->a = 0x2E;
    RAM(tmp_87) = m->a;
    m->a = 0xF0;
    b0_sub_c646(m);
}

/* set_stage4_space_entity_speed_and_call_handler (bank 0 $C646-$C676) */
void b0_set_stage4_space_entity_speed_and_call_handler(M6 *m) {
    // Store the initial accumulator value as the entity's speed.
    RAM(ent_speed + m->x) = m->a;

    // Initialize Y register.
    m->y = 0;

    // Load a constant and call the first helper routine.
    m->a = 0x0E;
    b0_e_9495(m);

    // Check a zero-page temporary value; exit early if it is zero.
    m->a = RAM(zp_temp_1b);
    if (m->a == 0) return;

    // Load another temporary value and store it at offset 7 from entity field 0x0681.
    m->a = RAM(tmp_87);
    RAM(ent_field_0681 + 7 + m->y) = m->a;

    // Choose a constant based on the loaded value.
    if (m->a == 0x78) {
        m->a = 0x4A;
    } else {
        m->a = 0x3F;
    }

    // Call the final helper routine.
    b0_sub_9470(m);
}

/* sub_c687 (bank 0 $C687-$C7AA) */
void b0_check_stage4_space_laser_hits(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
L_C687:
    do {
        do {
            do {
                do {
                    a = y;
                    a = (uint8_t)(a + 0x09);
                    y = a;
                    tmp = (uint8_t)(RAM(zp_temp_1b) - 1);
                    RAM(zp_temp_1b) = tmp;
                    z = (tmp == 0);
                    if (z) {
                        m->a = a; m->x = x; m->y = y;
                        return;
                    }
                } while (RAM(ent_field_0681 + y) == 0);
                a = RAM(unknown_0684 + y);
                a &= 0x03;
                tmp = 0x03;
                c = (a >= tmp);
                z = (a == tmp);
            } while (z);
            a = RAM(ent_field_0681 + y);
            tmp = RAM(ent_x + x);
            sum = (unsigned)a - tmp - (unsigned)(1 - c);
            c = (sum < 0x100);
            a = (uint8_t)sum;
            tmp = RAM(tmp_1c);
            sum = (unsigned)a + tmp + c;
            a = (uint8_t)sum;
            tmp = RAM(tmp_1d);
            c = (a >= tmp);
        } while (c);
        a = RAM(unknown_0683 + y);
        tmp = RAM(ent_y + x);
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        c = (sum < 0x100);
        a = (uint8_t)sum;
        tmp = RAM(tmp_1c);
        sum = (unsigned)a + tmp + c;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        a = (uint8_t)sum;
    } while (a >= RAM(tmp_1d));
    RAM(ent_field_0681 + y) = 0x00;
    a = RAM(unknown_0684 + y);
    a &= 0x03;
    a ^= 0x01;
    RAM(ent_stage_2_timer + 8) = a;
    a = RAM(ent_field_3c2 + x);
    if (a != 0x27) {
        tmp = 0x2A;
        c = (a >= tmp);
        z = (a == tmp);
        if (z)
            goto L_C713;
        if (a != 0x28)
            goto L_C736;
        a = RAM(ent_hp + x);
        a >>= 1;
        z = (a == 0);
        if (z) {
            a = RAM(ent_flags_4a3 + x);
            a &= 0x03;
            a |= 0x04;
            y = RAM(ent_stage_2_timer + 8);
            m->a = a; m->x = x; m->y = y;
            b0_award_points_and_spawn_popup(m);
            x = m->x; y = m->y;
        }
        RAM(ent_field_548 + x) = 0x18;
    }
    a = RAM(ent_hp + x);
    tmp = 0x02;
    sum = (unsigned)a - tmp;
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!c)
        goto L_C720;
    RAM(ent_hp + x) = a;
L_C701:
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_ee12(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
L_C704:
    a = 0x25;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_load_player_action_data_and_decrement_timer(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_sub_c7e7(m);
    y = RAM(tmp_93);
    x = RAM(player_1_input);
    goto L_C687;
L_C713:
    RAM(tmp_93) = y;
    RAM(ent_field_548 + x) = 0x05;
    RAM(ent_hp + x)--;
    goto L_C704;
L_C720:
    a = 0x41;
    m->a = a; m->x = x; m->y = y; m->v = v;
    b0_load_player_action_data_and_decrement_timer(m);
    y = m->y; v = m->v;
    x = RAM(player_1_input);
    if (x != 0)
        goto L_C77C;
    a = RAM(ent_sprite_frame + x);
    tmp = 0x5C;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (z)
        goto L_C701;
    a = 0xFF;
    RAM(ent_field_548 + x) = a;
    m->a = a; m->x = x; m->y = y;
    return;
L_C736:
    a = RAM(tmp_1c);
    tmp = 0x08;
    c = (a >= tmp);
    z = (a == tmp);
    if (z)
        goto L_C798;
    tmp = 0x07;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (z)
        goto L_C701;
    tmp = RAM(ent_timer_584 + x);
    c = tmp & 1;
    tmp >>= 1;
    RAM(ent_timer_584 + x) = tmp;
    a = RAM(ent_speed + x);
    tmp = 0x20;
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ent_speed + x) = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_sub_fda3(m);
    x = m->x; c = m->c;
    y = RAM(player_1_input);
    m->x = x; m->y = y;
    b0_swap_entity_fields_between_players(m);
    RAM(ent_sprite_frame + x) = 0x00;
    RAM(ent_field_3c2 + x) = 0x24;
    RAM(ent_timer_584 + x) = RAM(ent_timer_584 + y);
    RAM(ent_speed + x) = RAM(ent_speed + y);
    a = RAM(ent_move_dir + y);
    tmp = 0x18;
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ent_move_dir + y) = a;
    tmp = 0x30;
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ent_move_dir + x) = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_sub_fda3(m);
    x = m->x; y = m->y; v = m->v;
    m->x = x; m->y = y;
    b0_swap_entity_fields_between_players(m);
L_C77C:
    a = RAM(ent_field_3c2 + x);
    tmp = 0x27;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        a = RAM(unknown_00eb);
        RAM(unknown_00eb)++;
        y = RAM(ent_stage_2_timer + 8);
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_award_points_and_spawn_popup(m);
        x = m->x; c = m->c; v = m->v;
    }
    y = 0x01;
    RAM(ent_field_5a2 + x) = 0x03;
    a = 0x60;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_bea4(m);
    return;
L_C798:
    y = RAM(ent_stage_2_timer + 8);
    a = 0x01;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_award_points_and_spawn_popup(m);
    x = m->x; c = m->c; v = m->v;
    RAM(ent_field_5a2 + x) = 0x04;
    y = 0x01;
    a = 0x30;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_bea4(m);
}

/* loc_c7ab (bank 0 $C7AB-$C7E6) */
void b0_release_or_fire_stage4_tethered_pod(M6 *m) {
    // Increment the entity's state counter
    RAM(ent_state_575 + m->x)++;

    // Prepare A and call subroutine at $947A
    m->a = 0x32;
    b0_e_947a(m);

    // Load Y from tmp_93 and check the entity's field flag
    m->y = RAM(tmp_93);
    m->a = RAM(ent_field_593 + m->x);

    if (m->a != 0) {
        // Flag is set: handle movement and update entity state
        b0_sub_efa7(m);

        m->a = 0x60;
        if (m->y < 2) {
            RAM(ent_facing_dir + m->y) = m->a;
        }

        m->a >>= 1;
        RAM(ent_speed + m->x) = m->a;

        m->a = 0x26;
        RAM(ent_field_3c2 + m->x) = m->a;

        m->a = 0xFF;
        RAM(ent_state + m->x) = m->a;

        m->a = 0x39;
        b0_sub_9468(m);
        b0_loc_c919(m);
        return;
    }

    // Flag is zero: decrement state and check if it reached zero
    RAM(ent_state + m->x)--;
    if (RAM(ent_state + m->x) == 0) {
        b0_sub_c7f7(m);
        return;
    }

    // State not zero yet: load it into A and call subroutine at $C8DE
    m->a = RAM(ent_state + m->x);
    b0_e_c8de(m);
}

/* sub_c7e7 (bank 0 $C7E7-$C7F6) */
void b0_spawn_explosion_and_kill_entity(M6 *m) {
    b0_sub_fda3(m);
    if (m->z) {
        m->y = RAM(player_1_input);
        b0_sub_efa7(m);
        b0_sub_c429(m);
    }
    b0_e_bea7(m);
}

/* sub_c7f7 (bank 0 $C7F7-$C7F9) */
void b0_despawn_entity_c7f7(M6 *m) {
    b0_sub_ee43(m);
}

/* loc_c7fa (bank 0 $C7FA-$C82E) */
void b0_steer_stage4_tethered_pod_by_joy(M6 *m)
{
    uint8_t a, x = m->x, y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    y = RAM(ent_player_action + x);
    a = RAM(ent_state_575 + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_c7b5(m);
        return;
    }
    a = RAM(ent_state_575 + y);
    if ((a & 0x80) != 0) {
        m->a = a; m->y = y; m->c = c; m->v = v;
        b0_loc_c7ab(m);
        return;
    }
    a = RAM(joy_held + y);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    n = (a >> 7) & 1;
    if (!n) {
        m->a = a; m->y = y; m->c = c; m->v = v;
        b0_loc_c7ab(m);
        return;
    }
    c = a & 1;
    a >>= 1;
    RAM(zp_temp_1b) = a;
    a = RAM(ent_x + x);
    tmp = RAM(zp_temp_1b);
    sum = (tmp >> 1) | ((unsigned)c << 7);
    c = tmp & 1;
    tmp = (uint8_t)sum;
    RAM(zp_temp_1b) = tmp;
    if (c) {
        tmp = 0x01;
        sum = (unsigned)a + tmp + c;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
    }
    tmp = RAM(zp_temp_1b);
    sum = (tmp >> 1) | ((unsigned)c << 7);
    c = tmp & 1;
    tmp = (uint8_t)sum;
    RAM(zp_temp_1b) = tmp;
    if (c) {
        tmp = 0x02;
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum < 0x100);
        a = (uint8_t)sum;
    }
    RAM(ent_x + x) = a;
    a = RAM(ent_y + x);
    tmp = RAM(zp_temp_1b);
    sum = (tmp >> 1) | ((unsigned)c << 7);
    c = tmp & 1;
    tmp = (uint8_t)sum;
    RAM(zp_temp_1b) = tmp;
    if (c) {
        tmp = 0x01;
        sum = (unsigned)a + tmp + c;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
    }
    tmp = RAM(zp_temp_1b);
    sum = (tmp >> 1) | ((unsigned)c << 7);
    c = tmp & 1;
    tmp = (uint8_t)sum;
    RAM(zp_temp_1b) = tmp;
    z = (tmp == 0);
    n = (tmp >> 7) & 1;
    if (!c) {
        m->a = a; m->y = y; m->c = c; m->v = v;
        b0_update_stage4_space_entity_collision_buffer(m);
        return;
    }
    m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_code_c82f(m);
}

/* update_stage4_space_entity_collision_buffer (bank 0 $C831-$C8E5) */
void b0_update_stage4_space_entity_collision_buffer(M6 *m)
{
    uint8_t a = m->a, x = m->x, y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    RAM(ent_y + x) = a;
    m->x = x; m->c = c;
    b0_clamp_stage4_entity_position(m);
    c = m->c;
    y = RAM(ent_field_593 + x);
    if (y != 0) {
        y--;
        a = RAM(ent_field_3c2 + y);
        tmp = RAM(unknown_0539 + x);
        c = (a >= tmp);
        z = (a == tmp);
        if (!z)
            goto L_C86D;
        m->x = x; m->y = y;
        b0_swap_entity_fields_between_players(m);
        a = 0x30;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_947a(m);
        x = m->x; y = m->y;
        a = RAM(ent_field_000c);
        a >>= 1;
        c = a & 1;
        a >>= 1;
        a = 0x47;
        tmp = 0x00;
        sum = (unsigned)a + tmp + c;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        tmp = (uint8_t)(RAM(ent_player_dir + x) + 1);
        RAM(ent_player_dir + x) = tmp;
        z = (tmp == 0);
        if (z)
            goto L_C85D;
        goto L_C8E3;
    }
L_C85D:
    y = RAM(ent_facing_dir_2 + x);
    if (y != 0) {
        y--;
        z = (y == 0);
        m->x = x; m->y = y; m->c = c; m->z = z; m->v = v;
        b0_update_stage4_space_entity_z_and_call_handler(m);
        x = m->x; y = m->y; c = m->c; z = m->z; v = m->v;
        if (z)
            goto L_C884;
        a = 0x32;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_947a(m);
        x = m->x;
    }
L_C86D:
    y = 0x0E;
    a = 0x00;
    RAM(ent_facing_dir_2 + x) = a;
    RAM(ent_field_593 + x) = a;
L_C877:
    tmp = 0x02;
    c = (y >= tmp);
    z = (y == tmp);
    if (z) {
        tmp = RAM(game_mode);
        c = (y >= tmp);
        z = (y == tmp);
        if (z)
            goto L_C8CC;
    }
    m->x = x; m->y = y; m->c = c; m->z = z;
    b0_update_stage4_space_entity_z_and_call_handler(m);
    x = m->x; y = m->y; c = m->c; z = m->z;
    if (!z)
        goto L_C8C9;
L_C884:
    RAM(unknown_0539 + x) = RAM(ent_field_3c2 + y);
    y++;
    a = y;
    RAM(ent_facing_dir_2 + x) = a;
    a = RAM(ptr_21);
    z = (a == 0);
    m->a = a; m->c = c; m->z = z;
    b0_sub_c8e6(m);
    a = m->a;
    tmp = RAM(ent_y + x);
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ent_y + x) = a;
    a = RAM(ent_stage_2_timer + 8);
    z = (a == 0);
    m->a = a; m->c = c; m->z = z;
    b0_sub_c8e6(m);
    a = m->a;
    tmp = RAM(ent_x + x);
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ent_x + x) = a;
    RAM(ent_player_dir + x)++;
    a = RAM(ent_player_dir + x);
    if ((uint8_t)(a & 0x07) == 0)
        RAM(ent_counter_4df + x) = 0x09;
    a = 0x2E;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_947a(m);
    x = m->x;
    y = RAM(tmp_93);
    a = RAM(ent_player_dir + x);
    tmp = 0x50;
    c = (a >= tmp);
    a = 0x00;
    if (!c)
        goto L_C8D1;
    a = y;
    z = (a == 0);
    if (!z)
        goto L_C8D1;
L_C8C9:
    y--;
    if ((y & 0x80) == 0)
        goto L_C877;
L_C8CC:
    a = 0x00;
    RAM(ent_player_dir + x) = a;
L_C8D1:
    RAM(ent_field_593 + x) = a;
    a = RAM(ent_counter_4df + x);
    if (a < 0x0C)
        RAM(ent_counter_4df + x)++;
    a >>= 1;
    a >>= 1;
    a = (uint8_t)(a + 0x49);
L_C8E3:
    m->a = a; m->x = x; m->y = y;
    b0_sub_a702(m);
}

/* sub_c8e6 (bank 0 $C8E6-$C8EF) */
void b0_sign_of_a_to_plus_or_minus_1(M6 *m) {
    // Exit immediately if the zero flag is set.
    if (m->z) return;

    // ROL A sets the carry flag to the old MSB of the accumulator.
    // The accumulator value is immediately overwritten by the next instruction,
    // so we only need to capture the carry flag state.
    uint8_t carry_from_msb = (m->a >> 7) & 1;
    
    // Load accumulator with $01.
    m->a = 1;
    
    // If the carry flag is set, skip the final load and return.
    if (carry_from_msb) return;
    
    // Otherwise, load accumulator with $FF.
    m->a = 0xFF;
}

/* update_stage4_space_entity_z_and_call_handler (bank 0 $C8F0-$C918) */
void b0_update_stage4_space_entity_z_and_call_handler(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, tmp;
    RAM(zp_temp_91) = 0x10;
    a = RAM(ent_field_3c2 + y);
    if (a != 0) {
        x = a;
        a = bus_read(m, (uint16_t)(0x9BE0 + x));
        tmp = (uint8_t)((a >> 1) | (c << 7));
        c = a & 1;
        a = tmp;
        x = RAM(player_1_input);
        if (!c)
            goto L_C916;
        tmp = RAM(player_1_input);
        c = (y >= tmp);
        z = (y == tmp);
        if (z)
            goto L_C916;
        a = RAM(zp_temp_91);
        z = (a == 0);
        m->a = a; m->x = x; m->c = c; m->z = z;
        b0_calc_entity_xy_diff_and_check_lives(m);
        c = m->c; z = m->z;
        if (!z)
            goto L_C916;
        RAM(ent_stage_2_timer + 8) = RAM(ptr_21);
        a = RAM(zp_temp_91);
        z = (a == 0);
        m->a = a; m->x = x; m->c = c; m->z = z;
        b0_calc_entity_vertical_distance_and_call_handler(m);
        return;
    }
L_C916:
    a = 0x01;
    z = (a == 0);
    m->a = a; m->x = x; m->c = c; m->z = z;
}

/* loc_c919 (bank 0 $C919-$C924) */
void b0_count_active_stage4_pod_and_branch(M6 *m)
{
    uint8_t a, x = m->x;
    if ((RAM(ent_flags_4a3 + x) & 0x80) == 0)
        RAM(unknown_00e9)++;
    a = RAM(ent_player_action + x);
    if ((a & 0x80) == 0) {
        m->a = a;
        b0_sub_c941(m);
        return;
    }
    m->a = a;
    b0_loc_c925(m);
}

/* loc_c925 (bank 0 $C925-$C940) */
void b0_cap_stage4_pod_speed_and_drift_y(M6 *m)
{
    uint8_t a = m->a, x = m->x, c = 0, z = 0, n = 0, tmp;
    if (a < RAM(ent_speed + x))
        RAM(ent_speed + x) = a;
    a = RAM(ent_counter_4df + x);
    tmp = 0x60;
    c = (a >= tmp);
    z = (a == tmp);
    if (!c) {
        m->a = a; m->c = c;
        b0_sub_c941(m);
        return;
    }
    if (z) {
        a = 0x02;
        RAM(ent_flags_4a3 + x) = a;
    }
    tmp = (uint8_t)(RAM(ent_y + x) + 1);
    RAM(ent_y + x) = tmp;
    z = (tmp == 0);
    n = (tmp >> 7) & 1;
    m->a = a; m->c = c; m->z = z; m->n = n;
    b0_e_c9cf(m);
}

/* sub_c941 (bank 0 $C941-$CAAC) */
void b0_update_stage4_boss_pod_and_laser_ai(M6 *m)
{
    uint8_t a, x = m->x, y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    if ((RAM(ent_flags_4a3 + x) & 0x80) == 0) {
        m->x = x; m->c = c; m->v = v;
        b0_loc_9491(m);
        v = m->v;
        x = RAM(player_1_input);
    }
    y = RAM(ent_field_593 + x);
    y--;
    a = RAM(ent_field_3c2 + y);
    tmp = RAM(unknown_0539 + x);
    c = (a >= tmp);
    z = (a == tmp);
    if (!z) {
        RAM(ent_speed + x) = 0xF0;
        a = 0x08;
        if (a != 0)
            goto L_C9C9;
    }
    a = RAM(ent_flags_4b2 + y);
    a |= 0x01;
    RAM(ent_flags_4b2 + y) = a;
    a = 0x0C;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(tmp_1d) = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_a7bc(m);
    x = m->x; y = m->y;
    a = bus_read(m, (uint16_t)(0xA86E + y));
    RAM(tmp_1e) = a;
    y = RAM(ent_field_593 + x);
    y--;
    a = RAM(ent_field_3c2 + y);
    if (a == 0x28)
        RAM(ent_player_action + y) = RAM(tmp_1e);
    a = RAM(tmp_1e);
    tmp = RAM(ent_move_dir + x);
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(zp_temp_1b) = a;
    tmp = 0x04;
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    if (a >= 0x08)
        goto L_C9AB;
    a = RAM(tmp_1e);
    RAM(ent_move_dir + x) = a;
    goto L_C9CF;
L_C99A:
    a = 0x45;
    z = (a == 0);
    n = (a >> 7) & 1;
    c = 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_9472(m);
    x = m->x; y = m->y; v = m->v;
    a = 0x45;
    z = (a == 0);
    n = (a >> 7) & 1;
    c = 0;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_9472(m);
    a = m->a; y = m->y;
L_C9A6:
    x = RAM(player_1_input);
    m->a = a; m->x = x; m->y = y;
    b0_sub_c429(m);
    return;
L_C9AB:
    a = RAM(ent_counter_4df + x);
    tmp = 0x10;
    c = (a >= tmp);
    if (!c) {
        a &= 0x03;
        RAM(ent_flags_4a3 + x) = a;
        a = 0x05;
        if (a != 0)
            goto L_C9C3;
    }
    a = RAM(ent_speed + x);
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    a &= 0x03;
L_C9C3:
    tmp = RAM(zp_temp_1b);
    sum = ((unsigned)tmp << 1) | c;
    c = (tmp >> 7) & 1;
    tmp = (uint8_t)sum;
    RAM(zp_temp_1b) = tmp;
    if (c)
        a ^= 0xFF;
L_C9C9:
    tmp = RAM(ent_move_dir + x);
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    RAM(ent_move_dir + x) = a;
L_C9CF:
    m->a = a; m->x = x; m->y = y;
    b0_update_stage4_space_entity_flag_from_table(m);
    a = m->a; x = m->x; y = m->y;
    tmp = 0x3B;
    sum = (unsigned)a - tmp;
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ent_sprite_frame + x) = a;
    a = RAM(game_timer);
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    if (c) {
        a = RAM(tmp_c7);
        if (a == 0xFF)
            goto L_C99A;
        tmp = (uint8_t)(RAM(ent_counter_4df + x) - 1);
        RAM(ent_counter_4df + x) = tmp;
        z = (tmp == 0);
        if (z)
            goto L_C99A;
    }
    a = 0x01;
    tmp = RAM(ent_speed + x);
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    tmp = 0xE0;
    c = (a >= tmp);
    if (!c)
        RAM(ent_speed + x) = a;
    y = RAM(ent_field_593 + x);
    y--;
    a = RAM(ent_state_575 + y);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_code_caad(m);
        return;
    }
    a = 0x08;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_c8f2(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_code_caad(m);
        return;
    }
    RAM(tmp_93) = y;
    a = RAM(ent_field_3c2 + x);
    tmp = 0x44;
    c = (a >= tmp);
    z = (a == tmp);
    if (!z) {
        a = RAM(ent_field_3c2 + y);
        tmp = 0x2A;
        c = (a >= tmp);
        z = (a == tmp);
        if (!z) {
            tmp = 0x28;
            c = (a >= tmp);
            z = (a == tmp);
            if (z) {
                a = RAM(ent_flags_4a3 + y);
                a &= 0x03;
                tmp = 0x04;
                sum = (unsigned)a + tmp + c;
                v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
                c = (sum > 0xFF);
                a = (uint8_t)sum;
                z = (a == 0);
                n = (a >> 7) & 1;
                if (!z)
                    goto L_CA27;
                m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
                b0_code_caad(m);
                return;
            }
            a = 0x04;
L_CA27:
            y = RAM(ent_player_action + x);
            tmp = 0x02;
            c = (y >= tmp);
            z = (y == tmp);
            if (c)
                goto L_CA39;
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->v = v;
            b0_award_points_and_spawn_popup(m);
            x = m->x; y = m->y; c = m->c; z = m->z; v = m->v;
            if (!z)
                goto L_CA39;
        }
        RAM(ent_player_action + y) = RAM(ent_player_action + x);
L_CA39:
        a = 0x37;
        m->a = a; m->x = x; m->c = c; m->v = v;
        b0_sub_9468(m);
        x = m->x; v = m->v;
        y = RAM(tmp_93);
        tmp = 0x02;
        c = (y >= tmp);
        if (c)
            goto L_CA83;
        RAM(zp_temp_1b) = 0x01;
        a = RAM(ent_speed + x);
        c = a & 1;
        a >>= 1;
        RAM(ent_speed + y) = a;
        RAM(unknown_05b3 + y) = RAM(ent_move_dir + x);
        RAM(ent_field_548 + y) = 0x20;
        a = y;
        x = a;
        z = (x == 0);
        n = (x >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_edf4(m);
        a = m->a; y = m->y;
        goto L_C9A6;
    }
    RAM(ent_field_3c2 + x) = 0x46;
    a = y;
    RAM(ent_field_593 + x) = a;
    RAM(ent_field_548 + y) = 0x02;
    RAM(ent_counter_4df + x) = 0x30;
    a = y;
    x = a;
    y = 0x10;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_c578(m);
    y = m->y; c = m->c; v = m->v;
    x = RAM(tmp_93);
    a = 0x50;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_c595(m);
    return;
L_CA83:
    a = y;
    x = a;
    y = RAM(ent_field_3c2 + x);
    a = bus_read(m, (uint16_t)(0x9BE0 + y));
    if ((a & 0x80) != 0) {
        RAM(ent_state_575 + x) = 0x01;
        RAM(ent_field_548 + x) = 0x10;
        a = 0x05;
        z = (a == 0);
        n = (a >> 7) & 1;
        RAM(ent_counter_4df + x) = a;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_bea7(m);
        x = m->x; y = m->y; v = m->v;
    } else {
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_set_entity_facing_dir_and_call_handler(m);
        x = m->x; y = m->y; v = m->v;
    }
    a = 0x41;
    m->a = a; m->x = x; m->y = y; m->v = v;
    b0_load_player_action_data_and_decrement_timer(m);
    a = m->a; y = m->y;
    goto L_C9A6;
}

/* sub_cad4 (bank 0 $CAD4-$CBA8) */
void b0_update_stage_warp_or_door_entity_cad4(M6 *m)
{
    uint8_t a, x = m->x, y, c = m->c, z = 0, n = 0, v = m->v;
    y = 0x00;
    a = y;
    RAM(ent_move_dir + x) = a;
    a = y;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ent_speed + x) = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_sub_8f6a(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_b842(m);
}

/* loc_cbac (bank 0 $CBAC-$CBD5) */
void b0_check_scroll_lock_and_player_trigger(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(ent_state_575 + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xC79F);
        return;
    }
    RAM(ent_player_dir + x)++;
    a = RAM(camera_x_lo);
    tmp = 0x20;
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    if (c) {
        m->a = a; m->y = y; m->c = c; m->v = v;
        b0_update_stage3_shaft_entity_direction_and_state(m);
        return;
    }
    a = 0x1E;
    z = (a == 0);
    RAM(scroll_gate) = a;
    m->a = a; m->y = y; m->z = z;
    b0_get_entity_flag_from_game_timer_bit(m);
    a = m->a; y = m->y; z = m->z;
    if (z) {
        m->a = a; m->y = y; m->c = c; m->v = v;
        b0_update_stage3_shaft_entity_direction_and_state(m);
        return;
    }
    a = RAM(ent_flags_4b2 + y);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    a |= RAM(ent_state_575 + y);
    if ((a & 0x80) != 0) {
        m->a = a; m->y = y; m->c = c; m->v = v;
        b0_update_stage3_shaft_entity_direction_and_state(m);
        return;
    }
    a = RAM(ent_pos_x + y);
    tmp = 0xE1;
    c = (a >= tmp);
    if (!c) {
        m->a = a; m->y = y; m->c = c; m->v = v;
        b0_update_stage3_shaft_entity_direction_and_state(m);
        return;
    }
    m->a = a; m->y = y; m->v = v;
    b0_loc_cbd6(m);
}

/* loc_cbd6 (bank 0 $CBD6-$CBE5) */
void b0_set_hazard_flag_40_and_prep_hit(M6 *m)
{
    uint8_t a, x = m->x, c = 0, z = 0, tmp;
    a = RAM(ent_field_3c2 + x);
    tmp = 0x1B;
    c = (a >= tmp);
    z = (a == tmp);
    if (!z)
        RAM(ent_flags_4a3 + x) = 0x40;
    x = 0xA5;
    a = 0xE0;
    m->a = a; m->x = x; m->c = c;
    b0_clear_entity_status_and_call_handler(m);
}

/* clear_entity_status_and_call_handler (bank 0 $CBE6-$CBF7) */
void b0_clear_entity_status_and_call_handler(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, z = 0, n = 0;
    RAM(unknown_0080) = a;
    RAM(zp_temp_1b) = x;
    x = RAM(player_1_input);
    a = 0x00;
    RAM(unknown_04fd + y) = a;
    RAM(zp_temp_91) = a;
    a = RAM(zp_temp_1b);
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->z = z; m->n = n;
    b0_e_d4f2(m);
}

/* update_stage3_shaft_entity_direction_and_state (bank 0 $CBF8-$CC3D) */
void b0_update_stage3_shaft_entity_direction_and_state(M6 *m) {
    uint8_t dir = RAM(ent_player_dir + m->x) ^ 0x28;
    if (dir == 0) {
        RAM(ent_player_dir + m->x) = 0;

        b0_sub_9e52(m);
        b0_sub_fdc3(m);
        uint8_t x = m->x;

        RAM(ent_flags_4a3 + x) = m->a;
        RAM(ent_field_3c2 + x) = 0x19;

        uint8_t y = RAM(player_1_input);
        b0_sub_8624(m);
        x = m->x;
        uint8_t a = m->a;
        uint8_t c = m->c;

        a &= 0x3F;
        a = (a + 0x0C + c) & 0xFF;

        uint8_t cam_x = RAM(camera_x_lo);
        if (a < cam_x) {
            a = (a + 0x20) & 0xFF;
        }

        RAM(ent_state + x) = a;
        RAM(ent_speed + x) = 0x80;

        m->a = 0x80;
        m->y = y;
        b0_e_efaa(m);
        return;
    }

    uint8_t rng_val = RAM(rng_state) & 0x03;
    if (rng_val == 0) {
        b0_e_eccb(m);
    }

    uint8_t field_val = RAM(ent_field_000c);
    uint8_t carry = field_val & 1;
    field_val = (field_val >> 1) | (carry << 7);
    carry = field_val & 1;
    field_val = (field_val >> 1) | (carry << 7);

    m->a = 0x2A + carry;
    b0_sub_a702(m);
    return;
}

/* load_entity_speed_and_flags_from_table (bank 0 $CC3E-$CC53) */
void b0_load_entity_speed_and_flags_from_table(M6 *m) {
    uint8_t speed = RAM(ent_speed + m->x);
    
    // Extract the least significant bit into the carry flag
    m->c = speed & 1;
    // Shift the speed value right by one bit into the accumulator
    m->a = speed >> 1;

    b0_e_ec42(m);

    // Read entity data from ROM and store in the unknown buffer
    m->a = bus_read(m, 0xCC54 + m->y);
    RAM(unknown_03d1 + m->x) = m->a;

    // Read entity flags from ROM and store in the flags array
    m->a = bus_read(m, 0xCC58 + m->y);
    RAM(ent_flags_4a3 + m->x) = m->a;

    b0_sub_8f6a(m); return;
}

/* loc_cc5c (bank 0 $CC5C-$CC7F) */
void b0_update_bouncing_hazard_vel_and_hit(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    a = 0x40;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_cc42(m);
    a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
    tmp = (uint8_t)(RAM(ent_counter_4df + x) - 1);
    RAM(ent_counter_4df + x) = tmp;
    z = (tmp == 0);
    n = (tmp >> 7) & 1;
    if (n) {
        tmp = RAM(tmp_87);
        c = (tmp >> 7) & 1;
        tmp = (uint8_t)(tmp << 1);
        RAM(tmp_87) = tmp;
        if (c) {
            m->a = a; m->x = x; m->y = y;
            b0_sub_cc83(m);
            return;
        }
        tmp = RAM(ent_speed + x);
        c = tmp & 1;
        tmp >>= 1;
        RAM(ent_speed + x) = tmp;
        y = RAM(area_id);
        a = bus_read(m, (uint16_t)(0xCCCF + y));
        RAM(ent_vel_y + x) = a;
        a = bus_read(m, (uint16_t)(0xCCD2 + y));
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_8f0d(m);
        a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_loc_cc86(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    if (c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_cccf(m);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_code_cc80(m);
}

/* sub_cc83 (bank 0 $CC83-$CC85) */
void b0_despawn_entity_cc83(M6 *m) {
    // Tail jump to sub_ee43
    b0_sub_ee43(m);
    return;
}

/* loc_cc86 (bank 0 $CC86-$CCA0) */
void b0_check_hazard_xy_overlap_with_player(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, z = m->z, n = m->n, v = m->v, tmp;
    m->a = a; m->y = y; m->z = z; m->n = n;
    b0_get_entity_flag_from_game_timer_bit(m);
    a = m->a; y = m->y; z = m->z; n = m->n;
    RAM(zp_temp_1b) = x;
    if (z) {
        m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_ccce(m);
        return;
    }
    a = RAM(ent_flags_4b2 + y);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    a |= RAM(ent_flags_4a3 + x);
    a |= RAM(ent_flags_4a3 + y);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (n) {
        m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_ccce(m);
        return;
    }
    a = 0x0E;
    m->a = a; m->y = y; m->c = c;
    b0_calc_entity_xy_diff_and_check_lives(m);
    a = m->a; c = m->c;
    a |= RAM(ent_state_575 + y);
    z = (a == 0);
    m->a = a; m->y = y; m->c = c; m->z = z;
    b0_sub_cca1(m);
}

/* sub_cca1 (bank 0 $CCA1-$CCCF) */
void b0_check_hazard_z_overlap_with_player(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = 0, z = m->z, tmp;
    unsigned sum;
    if (z) {
        a = RAM(ent_sprite_frame + y);
        if (a != 0x4E) {
            if (a == 0xA3)
                goto L_CCBA;
            tmp = 0x47;
            c = (a >= tmp);
            z = (a == tmp);
            if (!z) {
                tmp = 0x49;
                c = (a >= tmp);
                z = (a == tmp);
                if (!z)
                    goto L_CCC1;
            }
            a = 0x00;
            if (a == 0)
                goto L_CCC3;
        }
L_CCBA:
        a = RAM(ent_z + y);
        tmp = 0x48;
        c = (a >= tmp);
        if (!c)
            goto L_CCCE;
L_CCC1:
        a = 0x0B;
L_CCC3:
        RAM(zp_temp_1b) = a;
        tmp = RAM(ent_z + x);
        sum = (unsigned)a + tmp + c;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        tmp = RAM(ent_z + y);
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        a = (uint8_t)sum;
        tmp = 0x28;
        c = (a >= tmp);
        m->a = a; m->c = c;
        return;
    }
L_CCCE:
    c = 1;
    m->a = a; m->c = c;
}

/* update_stage3_shaft_entity_timer_and_state (bank 0 $CCD6-$CCF2) */
void b0_update_stage3_shaft_entity_timer_and_state(M6 *m) {
    // Set initial value and store it at X-offset via helper
    m->a = 0x2E;
    b0_sub_a702(m);

    // Load entity field data; bail if zero
    m->a = RAM(ent_field_548 + m->x);
    if (m->a == 0) {
        b0_e_cccf(m);
        return;
    }

    // Increment entity-specific counter
    uint8_t tmp = RAM(unknown_03d1 + m->x);
    tmp++;
    RAM(unknown_03d1 + m->x) = tmp;

    // Check entity flags; bail if high bit is set
    m->a = RAM(ent_flags_4a3 + m->x);
    if (m->a & 0x80) {
        b0_sub_cc83(m);
        return;
    }

    // Prepare A for table lookup
    m->a = 0x18;
    b0_sub_fdd1(m);

    // sub_fdd1 sets Z=1 if A was found in the lookup table
    if (!m->z) {
        b0_e_cccf(m);
        return;
    }

    // Store the result into the entity state table
    RAM(ent_state_575 + m->y) = m->a;
}

/* decrement_entity_timer_and_handle_attack (bank 0 $CCFC-$CD29) */
void b0_decrement_entity_timer_and_handle_attack(M6 *m)
{
    uint8_t a = m->a, x = m->x, y, c = 0, z = 0, n = 0, v = m->v, tmp;
    y = 0x02;
    tmp = (uint8_t)(RAM(ent_timer_584 + x) - 1);
    RAM(ent_timer_584 + x) = tmp;
    z = (tmp == 0);
    if (z)
        y = 0x00;
    tmp = 0x34;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_cd34(m);
        return;
    }
    tmp = 0x10;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (z) {
        m->a = a; m->x = x; m->c = c; m->v = v;
        b0_check_entity_x_alignment_and_set_flag(m);
        a = m->a; c = m->c; v = m->v;
        m->a = a; m->x = x; m->c = c; m->v = v;
        b0_rotate_entity_attack_flag_and_increment_timer(m);
        a = m->a; x = m->x; c = m->c; v = m->v;
        m->a = a; m->x = x; m->c = c; m->v = v;
        b0_clear_entity_flag_and_calc_x_distance(m);
        a = m->a; x = m->x; c = m->c; v = m->v;
        y = 0x02;
        z = (y == 0);
        n = (y >> 7) & 1;
        if (!z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_cd7b(m);
            return;
        }
    }
    if (c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_cd7b(m);
        return;
    }
    RAM(unknown_00a4) = y;
    y = RAM(level_load_step);
    a &= bus_read(m, (uint16_t)(0xCCF1 + y));
    if (a == 0)
        RAM(ent_y + x)++;
    y = RAM(unknown_00a4);
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_update_entity_state_and_z_from_hit_response(m);
}

/* update_entity_state_and_z_from_hit_response (bank 0 $CD2A-$CD8C) */
void b0_update_entity_state_and_z_from_hit_response(M6 *m) {
    uint8_t a = m->a;
    uint8_t x = m->x;
    uint8_t y = m->y;
    uint8_t c = m->c;
    uint8_t z = m->z;
    uint8_t n = m->n;
    uint8_t v = m->v;
    uint8_t tmp;

    a = RAM(ent_flags_4a3 + x);
    a &= 0xD7;
    z = (a == 0); n = (a & 0x80) != 0;

    tmp = RAM(ent_state + x);
    tmp++;
    RAM(ent_state + x) = tmp;
    z = (tmp == 0); n = (tmp & 0x80) != 0;

    if (!z) goto LCD80;

    RAM(tmp_93) = y;
    a = 0x5D; z = 0; n = 0;
    b0_e_9476(m);
    y = RAM(tmp_93); z = (y == 0); n = (y & 0x80) != 0;
    a = RAM(level_load_step); z = (a == 0); n = (a & 0x80) != 0;
    
    c = (a >= 0x02); z = (a == 0x02); n = ((a - 0x02) & 0x80) != 0;
    if (z) goto LCD54;
    
    c = (a >= 0x08); z = (a == 0x08); n = ((a - 0x08) & 0x80) != 0;
    if (!z) goto LCD67;

    a = RAM(ent_y + x); z = (a == 0); n = (a & 0x80) != 0;
    c = (a >= 0x48); z = (a == 0x48); n = ((a - 0x48) & 0x80) != 0;
    if (c) goto LCD54;
    
    uint8_t ror_c = c;
    uint8_t old_bit0 = a & 1;
    a = (a >> 1) | (ror_c << 7);
    c = old_bit0;
    z = (a == 0); n = (a & 0x80) != 0;
    if (!c) goto LCD54;
    
    tmp = RAM(ent_y + x);
    tmp++;
    RAM(ent_y + x) = tmp;
    z = (tmp == 0); n = (tmp & 0x80) != 0;

LCD54:
    a = 0x40; z = 0; n = 0;
    RAM(ent_speed + x) = a;
    b0_sub_e62e(m);
    a = m->a;
    
    c = (a & 1);
    a = a >> 1;
    z = (a == 0); n = 0;
    RAM(ent_flags_4a3 + x) = a;
    b0_sub_8f6a(m);
    
    y = 0x02; z = 0; n = 0;
    goto LCD7B;

LCD67:
    a = RAM(ent_y + x); z = (a == 0); n = (a & 0x80) != 0;
    ror_c = c;
    old_bit0 = a & 1;
    a = (a >> 1) | (ror_c << 7);
    c = old_bit0;
    z = (a == 0); n = (a & 0x80) != 0;
    if (!c) goto LCD73;
    b0_sub_bbed(m);
    goto LCD7B;

LCD73:
    tmp = RAM(ent_z + x);
    tmp++;
    RAM(ent_z + x) = tmp;
    z = (tmp == 0); n = (tmp & 0x80) != 0;
    if (!z) goto LCD7B;
    
    tmp = RAM(ent_z_hi + x);
    tmp++;
    RAM(ent_z_hi + x) = tmp;
    z = (tmp == 0); n = (tmp & 0x80) != 0;

LCD7B:
    a = RAM(ent_flags_4a3 + x); z = (a == 0); n = (a & 0x80) != 0;
    a |= 0x28; z = (a == 0); n = (a & 0x80) != 0;

LCD80:
    RAM(ent_flags_4a3 + x) = a;
    a = y; z = (a == 0); n = (a & 0x80) != 0;
    RAM(ent_state_575 + x) = a;
    a = 0x00; z = 1; n = 0;
    RAM(unknown_0476 + x) = a;

    m->a = a;
    m->y = y;
}

/* sub_cd8d (bank 0 $CD8D-$CEBC) */
void b0_update_abobo_or_big_blag_boss_ai(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    RAM(scroll_gate) = 0x1E;
    RAM(ent_height + x) = RAM(ent_player_action + x);
    if (RAM(unknown_0539 + x) != 0) {
        a = RAM(unknown_0089);
        a ^= 0x02;
        RAM(unknown_0089) = a;
        RAM(unknown_0539 + x)--;
        RAM(ent_counter_4df + x)--;
        a = RAM(ent_x + x);
        tmp = (uint8_t)((a >> 1) | (c << 7));
        c = a & 1;
        a = tmp;
        if (c)
            goto L_CDFB;
    }
    if (RAM(ent_timer_584 + x) == 0)
        goto L_CDFE;
    a = RAM(ent_x + x);
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    if (c) {
        y = RAM(ent_timer_584 + x);
        tmp = 0x20;
        c = (y >= tmp);
        z = (y == tmp);
        if (!z) {
            tmp = 0x0F;
            c = (y >= tmp);
            z = (y == tmp);
            if (!z)
                goto L_CDF2;
            RAM(zp_temp_91) = y;
            a = RAM(ent_x + x);
            tmp = 0x05;
            sum = (unsigned)a - tmp - (unsigned)(1 - c);
            v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
            c = (sum < 0x100);
            a = (uint8_t)sum;
            RAM(ent_x + x) = a;
            a = 0x1E;
            z = (a == 0);
            n = (a >> 7) & 1;
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_d573(m);
            x = m->x;
            a = RAM(ent_x + x);
            tmp = 0x06;
            sum = (unsigned)a + tmp;
            v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
            c = (sum > 0xFF);
            a = (uint8_t)sum;
            RAM(ent_x + x) = a;
            y = 0x0B;
            a = 0x20;
            if (a != 0)
                goto L_CDE6;
        }
        y = 0x1D;
        a = 0x0C;
L_CDE6:
        RAM(unknown_0539 + x) = a;
        a = y;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_9468(m);
        x = m->x; y = m->y; v = m->v;
        RAM(ent_counter_4df + x) = 0x08;
    }
L_CDF2:
    a = RAM(ent_timer_584 + x);
    m->a = a; m->x = x; m->y = y; m->v = v;
    b0_decrement_entity_timer_and_handle_attack(m);
    x = m->x; y = m->y;
    m->x = x;
    b0_sub_8a22(m);
L_CDFB:
    goto L_CEBA;
L_CDFE:
    if (RAM(ent_field_548 + x) != 0) {
        if (RAM(unknown_04fd + x) == 0) {
            a = RAM(ent_state_575 + x);
            if (a == 0)
                goto L_CE23;
            RAM(unknown_04fd + x) = a;
            m->x = x; m->y = y; m->c = c;
            b0_sub_ed19(m);
            x = m->x; y = m->y; c = m->c;
            a = 0x26;
            z = (a == 0);
            n = (a >> 7) & 1;
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_8f17(m);
            x = m->x; y = m->y; c = m->c; v = m->v;
            m->x = x; m->y = y; m->c = c; m->v = v;
            b0_update_entity_status_and_decrement_speed(m);
            x = m->x; y = m->y; c = m->c; v = m->v;
            a = RAM(ent_move_dir + y);
            a ^= 0x80;
            RAM(ent_move_dir + y) = a;
        }
L_CE23:
        a = 0xFB;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_a431(m);
        x = m->x; y = m->y;
        RAM(ent_player_action + x) = RAM(ent_height + x);
        a = RAM(ent_flags_4b2 + x);
        a &= 0x40;
        if (a == 0) {
            m->a = a; m->x = x; m->y = y;
            b0_sub_dc7a(m);
            return;
        }
        RAM(ent_counter_4df + x) = a;
        a = RAM(ent_speed + x);
        a >>= 1;
        a >>= 1;
        a >>= 1;
        tmp = 0x10;
        c = (a >= tmp);
        if (c)
            a = 0x10;
        y = RAM(ent_move_dir + x);
        if ((y & 0x80) != 0)
            a ^= 0xFF;
        m->a = a; m->x = x; m->c = c;
        b0_calc_entity_x_diff_and_set_dir(m);
        a = m->a; c = m->c;
        tmp = 0x02;
        sum = (unsigned)a + tmp + c;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        RAM(ent_player_dir + x) = a;
        a = RAM(ent_state_575 + x);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (z) {
            m->a = a; m->x = x; m->y = y; m->v = v;
            b0_process_entity_state_and_handle_death(m);
            return;
        }
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_a406(m);
        return;
        m->a = a; m->x = x; m->y = y;
        b0_sub_dc7a(m);
        return;
        m->a = a; m->x = x; m->y = y; m->v = v;
        b0_process_entity_state_and_handle_death(m);
        return;
    }
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_a5b0(m);
    y = m->y; c = m->c; v = m->v;
    if (RAM(ent_timer_584 + x) != 0) {
        tmp = (uint8_t)(RAM(ent_timer_584 + x) - 1);
        RAM(ent_timer_584 + x) = tmp;
        z = (tmp == 0);
        if (!z)
            goto L_CEBA;
    }
    if (RAM(unknown_04fd + x) != 0) {
        a = 0x00;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_step_entity_anim_script(m);
        a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_a4e0(m);
        x = m->x;
        RAM(zp_temp_1b) = 0x00;
        a = RAM(ent_sprite_frame + x);
        tmp = 0x18;
        sum = (unsigned)a - tmp;
        v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum < 0x100);
        a = (uint8_t)sum;
        if ((RAM(ent_move_dir + x) & 0x80) != 0)
            a ^= 0xFF;
        y = a;
        a = RAM(unknown_04fd + x);
        if (a == 0)
            goto L_CEA0;
        tmp = 0x70;
        c = (a >= tmp);
        z = (a == tmp);
        if (!z) {
            a = y;
            tmp = 0x80;
            c = (a >= tmp);
            tmp = (uint8_t)((a >> 1) | (c << 7));
            c = a & 1;
            a = tmp;
            RAM(zp_temp_1b) = a;
        }
        a = y;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_ced3(m);
        return;
    }
L_CEA0:
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_d1a4(m);
    x = m->x; v = m->v;
    a = RAM(ent_field_593 + x);
    a = (uint8_t)(a << 1);
    c = a & 1;
    a >>= 1;
    y = a;
    a = RAM(ent_flags_4b2 + y);
    if ((uint8_t)(a & 0x18) == 0) {
        y = 0x6E;
        a = 0x70;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_cee9(m);
        x = m->x; y = m->y;
    }
    RAM(ent_counter_4df + x)++;
L_CEBA:
    a = RAM(ent_counter_4df + x);
    m->a = a; m->x = x; m->y = y;
    b0_update_entity_x_diff_and_set_dir(m);
}

/* update_entity_x_diff_and_set_dir (bank 0 $CEBD-$CED0) */
void b0_update_entity_x_diff_and_set_dir(M6 *m) {
    // Save the original accumulator value to temporary storage
    RAM(tmp_1c) = m->a;

    // Mask accumulator to 5 bits
    m->a &= 0x1F;

    // If the value is less than 0x11, leave it unchanged.
    // Otherwise, compute its 5-bit two's complement negation.
    if (m->a >= 0x11) {
        m->a = (~m->a & 0x1F) + 1;
    }

    // Shift the temporary value left by 2 (multiply by 4)
    RAM(tmp_1c) <<= 2;

    // If the result is positive (bit 7 is 0), call the helper and return early
    if (RAM(tmp_1c) < 0x80) {
        b0_sub_ced1(m);
        return;
    }

    // Otherwise, invert all bits of the accumulator before calling the helper
    m->a = ~m->a;

    b0_sub_ced1(m);
}

/* calc_entity_x_diff_and_set_dir (bank 0 $CED1-$CEE8) */
void b0_calc_entity_x_diff_and_set_dir(M6 *m) {
    uint8_t initial_accumulator = m->a;
    RAM(zp_temp_1b) = initial_accumulator;

    // Compute new player direction: accumulator + current X position
    uint8_t entity_x = RAM(ent_x + m->x);
    uint16_t direction_sum = m->a + entity_x;
    m->a = direction_sum & 0xFF;
    m->c = direction_sum > 0xFF;
    RAM(ent_player_dir + m->x) = m->a;

    // Store constant 0x5D into the unknown array
    m->a = 0x5D;
    RAM(unknown_03d1 + m->x) = m->a;

    // Reload X position and compute facing direction: X position - initial accumulator
    m->a = RAM(ent_x + m->x);
    m->c = m->a >= initial_accumulator;
    m->a = (m->a - initial_accumulator) & 0xFF;
    RAM(ent_facing_dir_2 + m->x) = m->a;
}

/* sub_cee9 (bank 0 $CEE9-$CEEF) */
void b0_check_boss_speed_zero_for_turn(M6 *m) {
    // Save the accumulator to the zero-page temporary variable.
    RAM(zp_temp_1b) = m->a;

    // Fetch the entity's speed using the X register as an index.
    uint8_t speed = RAM(ent_speed + m->x);

    // If the speed is non-zero, branch to the alternate handler.
    if (speed != 0) {
        b0_e_cf2b(m);
        return;
    }

    // Otherwise, fall through to the default handler.
    b0_sub_cef0(m);
    return;
}

/* update_entity_move_dir_and_state_from_facing (bank 0 $CEF0-$CF46) */
void b0_update_entity_move_dir_and_state_from_facing(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, tmp;
    unsigned sum;
    RAM(tmp_1c) = y;
    a = RAM(ent_field_5a2 + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z)
        goto L_CF2C;
    if (n)
        goto L_CF28;
    a = RAM(ent_field_593 + x);
    a = (uint8_t)(a << 1);
    a >>= 1;
    y = a;
    a = RAM(ent_field_3c2 + x);
    tmp = 0x31;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        a = RAM(ent_z + y);
        tmp = RAM(ent_z + x);
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        c = (sum < 0x100);
        a = (uint8_t)sum;
        tmp = 0x20;
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        c = (sum < 0x100);
        a = (uint8_t)sum;
        tmp = (uint8_t)((a << 1) | c);
        c = (a >> 7) & 1;
        a = tmp;
        a = 0x78;
        if (!c)
            goto L_CF20;
    }
    a = RAM(ent_hp + y);
    a &= 0x0F;
    tmp = 0x04;
    c = (a >= tmp);
    a = RAM(tmp_1c);
    if (c)
        a = RAM(zp_temp_1b);
L_CF20:
    m->a = a;
    b0_clear_entity_flag_bit5_and_reset_fields(m);
    a = 0x01;
    RAM(ent_counter_4df + x) = a;
L_CF28:
    RAM(ent_counter_4df + x)--;
    m->a = a; m->y = y;
    return;
L_CF2C:
    a = RAM(ent_field_593 + x);
    a ^= 0x80;
    RAM(ent_field_593 + x) = a;
    a &= 0x80;
    a ^= 0x80;
    RAM(ent_move_dir + x) = a;
    b0_sub_8a22(m);
    a = 0x7C;
    if (a != 0)
        goto L_CF20;
    y = RAM(player_1_input);
    m->a = a; m->y = y;
    b0_init_player_2_state_and_flags(m);
}

/* check_entity_state_and_call_handler (bank 0 $CF47-$CF5C) */
void b0_check_entity_state_and_call_handler(M6 *m) {
    uint8_t state = RAM(ent_state_575 + m->x);
    
    // State 0xC0 triggers a special handler for this entity type.
    if (state == 0xC0) {
        b0_e_cf42(m);
        return;
    }

    uint8_t speed = RAM(ent_speed + m->x);
    
    // Any non-zero speed means the entity is moving, so use the movement handler.
    if (speed != 0) {
        b0_e_cf60(m);
        return;
    }

    uint8_t flags = RAM(ent_flags_4a3 + m->x);
    m->a = flags | state;

    // High bit set routes to the special routine; otherwise, use the standard handler.
    if (m->a & 0x80) {
        b0_sub_cf5d(m);
        return;
    } else {
        b0_e_cf68(m);
    }
}

/* sub_cf5d (bank 0 $CF5D-$D016) */
void b0_update_stage2_or_stage5_moving_platform(M6 *m)
{
    b0_clear_entity_collision_buffer(m);
}

/* sub_d037 (bank 0 $D037-$D086) */
void b0_check_player_standing_on_platform_d037(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    RAM(ent_field_0098) = y;
    RAM(ent_y + y) = 0x28;
    RAM(tmp_97) = 0x01;
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_update_entity_move_dir_and_increment_direction(m);
    x = m->x; v = m->v;
    y = RAM(ent_field_0098);
    RAM(ent_y + y) = 0x17;
    a = RAM(ent_y + x);
    if (a >= 0xB0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = 0x08;
    z = (a == 0);
    m->a = a; m->x = x; m->y = y; m->z = z; m->v = v;
    b0_calc_entity_xy_diff_and_check_lives(m);
    a = m->a; z = m->z; v = m->v;
    if (!z) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(ent_z + x);
    if (a < 0x60) {
        a = RAM(ent_y + x);
        tmp = 0xA8;
        c = (a >= tmp);
        if (c) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
        a = 0x30;
        RAM(ent_counter_4df + x) = a;
        RAM(ent_field_50c + x) = a;
        a = 0x85;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_9476(m);
        x = m->x; v = m->v;
        y = RAM(unknown_00e5 + 3);
        if ((RAM(ent_state_575 + y) & 0x80) != 0)
            goto L_D081;
        RAM(ent_field_548 + y) = 0x01;
    }
L_D081:
    a = 0xEC;
    m->a = a; m->x = x; m->y = y; m->v = v;
    b0_update_entity_speed(m);
    a = m->a; x = m->x; y = m->y;
    m->a = a; m->x = x; m->y = y;
}

/* decrement_entity_state_timer_and_handle_zero (bank 0 $D087-$D08E) */
void b0_decrement_entity_state_timer_and_handle_zero(M6 *m) {
    // Decrement the entity's state counter.
    uint8_t state = RAM(ent_state + m->x);
    state--;
    RAM(ent_state + m->x) = state;

    // If the state is still non-zero, handle the active state transition.
    if (state != 0) {
        b0_e_d016(m);
        return;
    }

    // If the state reached zero, handle the death/termination sequence.
    b0_sub_ee43(m);
    return;
}

/* loc_d08f (bank 0 $D08F-$D09D) */
void b0_dispatch_boss_phase_52a_action(M6 *m) {
    // Mask A to bit 5; if the result is non-zero, branch to loc_bdb3
    m->a &= 0x20;
    if (m->a != 0) {
        b0_loc_bdb3(m);
        return;
    }

    b0_sub_937e(m);
    m->a = 0x6D;
    b0_sub_a702(m);
    return;
}

/* loc_d09e (bank 0 $D09E-$D0F2) */
void b0_update_boss_arena_lock_and_hp_phase(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(ent_y_hi + x);
    if (a != 0) {
        RAM(ent_player_dir + x) = a;
        RAM(ent_y_hi + x) = 0x00;
    }
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_a5b0(m);
    y = m->y; c = m->c; v = m->v;
    RAM(scroll_gate) = 0x1E;
    a = RAM(ent_timer_584 + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_decrement_entity_timer_and_handle_attack(m);
        a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xD192);
        return;
    }
    a = RAM(ent_player_action + x);
    if (a != 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_loc_d08f(m);
        return;
    }
    a = RAM(ent_field_548 + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xD139);
        return;
    }
    a = RAM(ent_flags_4b2 + x);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!n) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xD127);
        return;
    }
    a = 0x7A;
    m->a = a; m->x = x;
    b0_clear_entity_flag_bit5_and_reset_fields(m);
    a = RAM(ent_vel_y + x);
    tmp = 0x06;
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!n) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xD127);
        return;
    }
    a = RAM(ent_field_548 + x);
    tmp = 0x20;
    c = (a >= tmp);
    if (!c) {
        m->a = a; m->x = x; m->y = y;
        b0_sub_dc7a(m);
        a = m->a; y = m->y;
    }
    tmp = (uint8_t)(RAM(ent_field_548 + x) - 1);
    RAM(ent_field_548 + x) = tmp;
    z = (tmp == 0);
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_update_stage3_shaft_entity_state_and_z(m);
        return;
    }
    RAM(ent_hp + x)++;
    a = RAM(ent_hp + x);
    tmp = 0x40;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xD148);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_inc_boss_phase_counter_548(m);
}

/* update_stage3_shaft_entity_state_and_z (bank 0 $D0F6-$D19A) */
void b0_update_stage3_shaft_entity_state_and_z(M6 *m) {
    uint8_t entity_state = RAM(ent_state_575 + m->x);

    if (entity_state & 0x80) {
        /* High bit set: clamp Z coordinate if it's too large and Z_HI isn't negative */
        uint8_t z_coord = RAM(ent_z + m->x);
        if (z_coord >= 0x30) {
            uint8_t z_coord_hi = RAM(ent_z_hi + m->x);
            if (!(z_coord_hi & 0x80)) {
                RAM(ent_z + m->x) = 0x24;
            }
        }

        /* Prepare for state transition to 3 */
        m->a = 0xFE;
        m->c = 0;
        b0_e_8f17(m);
        b0_e_9277(m);
        b0_sub_bf3b(m);

        m->y = 3;
        m->a = bus_read(m, 0xD1C8 + m->y);
        b0_sub_a702(m);
        return;
    }

    /* Standard update path */
    b0_sub_8ea3(m);
    b0_sub_89ad(m);
    b0_sub_d1cd(m);

    /* If HP is non-zero, handle it and return */
    if (m->a != 0) {
        b0_sub_a702(m);
        return;
    }

    b0_sub_a42f(m);
    m->a = RAM(unknown_03d1 + m->x);

    if (m->a == 6) {
        uint8_t check_val = RAM(unknown_0476 + m->x);
        if (check_val != 0) {
            b0_sub_a702(m);
            return;
        }

        m->a = 5;
        uint8_t current_state = RAM(ent_state_575 + m->x);
        if (current_state != 0) {
            b0_sub_d266(m);
            b0_e_9d54(m);
            return;
        }

        m->a = 0x64;
        b0_sub_d266(m);
        b0_e_9d54(m);
        return;
    }

    /* Fallback: use tmp_00 as index into ROM table */
    m->y = RAM(tmp_00);
    m->a = bus_read(m, 0xD1C8 + m->y);
    b0_sub_a702(m);
}

/* sub_d1a4 (bank 0 $D1A4-$D1C7) */
void b0_sync_entity_5a2_with_target_climb_flag(M6 *m) {
    uint8_t x = m->x;

    /* If this bit of tmp_b2 is set, skip the facing update entirely. */
    if (RAM(tmp_b2 + x) & 0x08) {
        m->a = 0x08;
        m->z = 0;
        m->n = 0;
        b0_sub_a492(m);
        return;
    }

    uint8_t facing = RAM(ent_facing_dir + x);

    /* If facing is negative, increment it; if it does not wrap to 0, exit. */
    if (facing & 0x80) {
        uint8_t nf = (uint8_t)(facing + 1);
        RAM(ent_facing_dir + x) = nf;

        if (nf != 0) {
            m->a = facing;
            m->z = 0;
            m->n = (nf & 0x80) ? 1 : 0;
            b0_sub_a492(m);
            return;
        }
    }

    /* Otherwise set facing from the corresponding tmp_b2 row flag. */
    uint8_t field = RAM(ent_field_593 + x);
    uint8_t y = (uint8_t)(field & 0x7F);
    uint8_t a = (uint8_t)((RAM(tmp_b2 + y) & 0x10) ^ 0x10);

    RAM(ent_facing_dir + x) = a;

    m->a = a;
    m->y = y;
    m->z = (a == 0) ? 1 : 0;
    m->n = 0;
    m->c = (field & 0x40) ? 1 : 0; /* carry left by ASL then LSR */

    b0_sub_a492(m);
}

/* calc_hp_level_from_entity_hp (bank 0 $D1CD-$D1D7) */
void b0_calc_hp_level_from_entity_hp(M6 *m) {
    // Fetch the entity's HP, divide by 16, and add 2.
    uint8_t hp = RAM(ent_hp + m->x);
    hp >>= 4;
    hp += 2;

    m->a = hp;
    m->z = (hp == 0);
    // m->x and m->y are preserved.
}

/* sub_d20f (bank 0 $D20F-$D216) */
void b0_write_ppumask_and_tick_sound(M6 *m) {
    // Set video display options via PPUMASK ($2001)
    bus_write(m, 0x2001, m->a);
    
    // Clear accumulator before calling the next routine
    m->a = 0;
    
    // Tail jump to sub_ff84
    b0_sub_ff84(m);
    return;
}

/* clear_entity_flag_bit5_and_reset_fields (bank 0 $D266-$D281) */
void b0_clear_entity_flag_bit5_and_reset_fields(M6 *m)
{
    uint8_t a = m->a, x = m->x, c = 0, tmp;
    RAM(unknown_04fd + x) = a;
    RAM(ent_field_50c + x) = 0x00;
    tmp = RAM(ent_flags_4b2 + x);
    tmp = (uint8_t)(tmp << 1);
    RAM(ent_flags_4b2 + x) = tmp;
    tmp = RAM(ent_flags_4b2 + x);
    c = tmp & 1;
    tmp >>= 1;
    RAM(ent_flags_4b2 + x) = tmp;
    a = RAM(unknown_04fd + x);
    if (a == 0) {
        m->a = a; m->c = c;
        return;
    }
    a = RAM(ent_flags_4a3 + x);
    a &= 0xEB;
    RAM(ent_flags_4a3 + x) = a;
    m->a = a; m->c = c;
}

/* update_entity_speed_and_flags (bank 0 $D304-$D325) */
void b0_update_entity_speed_and_flags(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, tmp;
    if (x < 0x02) {
        if (RAM(ent_is_boss + x) != 0)
            goto L_D314;
    }
    a = RAM(ent_height + x);
    if (a >= 0x08)
        goto L_D319;
L_D314:
    RAM(ent_speed + x) = RAM(unknown_007f);
L_D319:
    y++;
    a = RAM(ent_flags_4a3 + x);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    a &= 0x80;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ent_move_dir + x) = a;
    m->a = a; m->y = y; m->c = c; m->z = z; m->n = n;
    b0_e_d290(m);
}

/* decrement_entity_timer_and_toggle_move_dir (bank 0 $D326-$D332) */
void b0_decrement_entity_timer_and_toggle_move_dir(M6 *m) {
    // Load the value at $007F into A
    m->a = RAM(unknown_007f);
    
    // Increment Y, wrapping at 256
    m->y = (m->y + 1) & 0xFF;

    // If Y didn't wrap to zero, skip the array access and just call the helper
    if (m->y != 0) {
        b0_e_d320(m);
        return;
    }

    // Otherwise, load the entity's move direction, toggle bit 7, and call the helper
    m->a = RAM(ent_move_dir + m->x) ^ 0x80;
    b0_e_d320(m);
}

/* sub_d333 (bank 0 $D333-$D33A) */
void b0_set_anim_dir_from_ent_x_bit7(M6 *m)
{
    uint8_t a, x = m->x, z = 0, n = 0;
    a = RAM(ent_x + x);
    a &= 0x80;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->z = z; m->n = n;
    jump_to(m, 0xD320);
}

/* update_entity_z_threshold (bank 0 $D33B-$D351) */
void b0_update_entity_z_threshold(M6 *m)
{
    uint8_t a, x = m->x, y, c = m->c, v = 0, tmp;
    unsigned sum;
    uint8_t stk[16];
    int sp = 0;
    y = RAM(player_1_input);
    a = RAM(ent_z + x);
    stk[sp++] = a;
    tmp = 0x18;
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ent_z + x) = a;
    a = RAM(unknown_007f);
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_award_points_and_spawn_popup(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = stk[--sp];
    RAM(ent_z + x) = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_d46c(m);
}

/* loc_d352 (bank 0 $D352-$D35B) */
void b0_reset_anim_script_if_539_positive(M6 *m)
{
    uint8_t a, x = m->x, z = 0, n = 0;
    a = RAM(unknown_0539 + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (n) {
        m->a = a; m->z = z; m->n = n;
        b0_e_d36e(m);
        return;
    }
    a = 0x00;
    m->a = a;
    b0_clear_entity_flag_bit5_and_reset_fields(m);
}

/* sub_d35c (bank 0 $D35C-$D370) */
void b0_anim_op_loop_if_scroll_gate_clear(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, tmp;
    a = RAM(ent_field_3c2 + x);
    tmp = 0x52;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        a = RAM(ent_state_575 + x);
        if ((a & 0x80) != 0)
            goto L_D36C;
        a = RAM(scroll_gate);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!z) {
            m->a = a; m->y = y; m->c = c; m->z = z; m->n = n;
            b0_e_d290(m);
            return;
        }
    }
L_D36C:
    y--;
    y--;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->y = y; m->c = c; m->z = z; m->n = n;
    b0_e_d290(m);
}

/* sub_d371 (bank 0 $D371-$D375) */
void b0_anim_op_set_field_3e0_from_arg(M6 *m) {
    // Fetch the global state byte.
    uint8_t state = RAM(unknown_007f);
    m->a = state;
    // Store it as the facing direction for the entity indexed by X.
    RAM(ent_facing_dir_2 + m->x) = state;
    // Proceed to the next routine.
    b0_sub_d376(m);
    return;
}

/* sub_d376 (bank 0 $D376-$D379) */
void b0_anim_op_skip_1_byte_and_continue(M6 *m) {
    // Increment Y register (8-bit wraparound)
    m->y++;
    // Jump to the routine at $D290
    b0_e_d290(m);
}

/* sub_d37a (bank 0 $D37A-$D387) */
void b0_anim_op_set_flags_4a3_bits56(M6 *m) {
    // Increment Y register (8-bit wraparound)
    m->y = (m->y + 1) & 0xFF;

    // Read entity flags, clear bits 5-7, then set bits from $007F
    uint8_t flags = RAM(ent_flags_4a3 + m->x);
    flags &= 0x9F;
    flags |= RAM(unknown_007f);
    RAM(ent_flags_4a3 + m->x) = flags;

    // Update A register with the modified flags
    m->a = flags;

    // Jump to $D290
    b0_e_d290(m);
    return;
}

/* sub_d388 (bank 0 $D388-$D393) */
void b0_anim_op_add_speed_clamped_f0(M6 *m)
{
    uint8_t a, x = m->x, c = 0, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    a = RAM(unknown_007f);
    tmp = RAM(ent_speed + x);
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!c) {
        m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_d316(m);
        return;
    }
    a = 0xF0;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_d316(m);
        return;
    }
    m->a = a; m->c = c; m->v = v;
    b0_sub_d394(m);
}

/* sub_d394 (bank 0 $D394-$D39B) */
void b0_anim_op_set_speed_from_arg(M6 *m) {
    // Load the byte at $007F into the accumulator
    m->a = RAM(unknown_007f);
    // Store it into the entity speed array at index X
    RAM(ent_speed + m->x) = m->a;
    // Tail-jump to sub_d376
    b0_sub_d376(m);
    return;
}

/* sub_d39c (bank 0 $D39C-$D3A1) */
void b0_anim_op_flip_facing_and_continue(M6 *m)
{
    uint8_t a = m->a, c = m->c, z = m->z, n = m->n, v = m->v;
    m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8a2e(m);
    a = m->a; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_d290(m);
}

/* update_entity_y_velocity_and_field (bank 0 $D3A2-$D3BF) */
void b0_update_entity_y_velocity_and_field(M6 *m) {
    if (m->x < 2 && RAM(ent_is_boss + m->x) != 0) {
        // X < 2 and entity is a boss -> branch to @LD3B2
    } else {
        uint8_t v = RAM(unknown_0476 + m->x);
        if (v >= 8) {
            // value >= 8 -> branch to @LD3BC, skip the writes
            m->y++;
            b0_e_d290(m);
            return;
        }
        // value < 8 -> fall through to @LD3B2
    }
    // @LD3B2
    m->a = RAM(unknown_007f);
    RAM(ent_vel_y + m->x) = m->a;
    m->a = 0;
    RAM(ent_field_4d0 + m->x) = m->a;
    // @LD3BC
    m->y++;
    b0_e_d290(m);
}

/* loc_d3c0 (bank 0 $D3C0-$D40E) */
void b0_anim_op_check_stage_facing_and_bounds(M6 *m)
{
    uint8_t a, x = m->x, y, c = 0, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(tmp_c7);
    y = RAM(level_load_step);
    tmp = 0x02;
    c = (y >= tmp);
    z = (y == tmp);
    if (!z) {
        tmp = 0x08;
        c = (y >= tmp);
        z = (y == tmp);
        if (!z) {
            tmp = 0x05;
            c = (y >= tmp);
            z = (y == tmp);
            if (!z)
                goto L_D3DB;
            a = RAM(camera_x_hi);
            c = a & 1;
            a >>= 1;
            if (!c)
                goto L_D3DB;
            tmp = 0x01;
            c = (a >= tmp);
            z = (a == tmp);
            if (!z)
                goto L_D3DB;
        }
        a = 0x40;
    }
L_D3DB:
    y = RAM(tmp_29);
    a &= 0x40;
    z = (a == 0);
    RAM(ent_flags_4a3 + x) = a;
    if (!z) {
        a = RAM(ent_pos_x + x);
        tmp = 0xC0;
        c = (a >= tmp);
        if (c)
            goto L_D3F2;
        tmp = 0xB8;
        c = (a >= tmp);
        z = (a == tmp);
        n = (((uint8_t)(a - tmp)) >> 7) & 1;
        if (c) {
            m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_d31a(m);
            return;
        }
        a = x;
        n = (a >> 7) & 1;
        if (!n)
            goto L_D3FF;
    }
L_D3F2:
    tmp = RAM(ent_pos_x + x);
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    tmp = 0x40;
    c = (a >= tmp);
    if (c) {
        tmp = 0x48;
        c = (a >= tmp);
        z = (a == tmp);
        n = (((uint8_t)(a - tmp)) >> 7) & 1;
        if (!c) {
            m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_d31a(m);
            return;
        }
        a = 0x80;
    }
L_D3FF:
    a &= 0x80;
    RAM(ent_move_dir + x) = a;
    a = 0x40;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ent_speed + x) = a;
    m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_d290(m);
    return;
    m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_d31a(m);
}

/* loc_d40f (bank 0 $D40F-$D446) */
void b0_anim_op_land_entity_and_clear_vel_y(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v;
    RAM(ent_y + x)--;
    a = 0x00;
    RAM(ent_vel_y + x) = a;
    RAM(ent_field_5a2 + x) = a;
    a = RAM(ent_flags_4a3 + x);
    if ((uint8_t)(a & 0x20) != 0) {
        a = RAM(ent_flags_4a3 + x);
        a &= 0xDF;
        RAM(ent_flags_4a3 + x) = a;
        RAM(ent_y + x)++;
        RAM(ent_y + x)++;
    }
    a = RAM(ent_flags_4b2 + x);
    a &= 0xF7;
    RAM(ent_flags_4b2 + x) = a;
    a = RAM(ent_player_dir + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ent_z + x) = a;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xD409);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_update_stage3_shaft_boss_and_hazard_flags(m);
    a = m->a; x = m->x; c = m->c; v = m->v;
    y = RAM(tmp_29);
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_d290(m);
}

/* loc_d447 (bank 0 $D447-$D46B) */
void b0_anim_op_decode_hitbox_and_attack(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, v = m->v, tmp;
    unsigned sum;
    RAM(tmp_29)++;
    a = RAM(ent_flags_4b2 + x);
    if ((a & 0x80) != 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_d46c(m);
        return;
    }
    a = RAM(unknown_007f);
    a &= 0x20;
    tmp = 0x20;
    c = (a >= tmp);
    a = RAM(unknown_007f);
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    tmp = (uint8_t)((a << 1) | c);
    a = tmp;
    a &= 0x07;
    RAM(unknown_00d1) = a;
    a = RAM(unknown_007f);
    a &= 0x1F;
    RAM(tmp_92) = a;
    a = (uint8_t)(a << 1);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    tmp = RAM(tmp_92);
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(tmp_92) = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_check_entity_action_and_call_attack_handler(m);
    a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_d46c(m);
}

/* sub_d46c (bank 0 $D46C-$D471) */
void b0_anim_op_skip_hitbox_and_continue(M6 *m)
{
    uint8_t y, z = 0, n = 0;
    y = RAM(tmp_29);
    y++;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->y = y; m->z = z; m->n = n;
    b0_e_d290(m);
}

/* check_entity_action_and_call_attack_handler (bank 0 $D472-$D49F) */
void b0_check_entity_action_and_call_attack_handler(M6 *m) {
    uint8_t a = RAM(ent_player_action + m->x);
    m->a = a;
    if (m->a & 0x80) {
        b0_e_b16c(m);
        RAM(zp_cur_atk_id) = m->y;
        b0_sub_d4a9(m);
        return;
    }

    m->a = RAM(unknown_0539 + m->x);
    m->a &= 0x20;
    if ((m->a & 0x20) == 0) {
        m->a = RAM(tmp_b2 + m->x);
        m->a &= 0x18;
        if (m->a == 0) {
            m->a = RAM(tmp_b2 + m->x);
            m->a &= 0x20;
            m->a <<= 1;
        }
        m->a &= 0x40;
        m->a |= 0x03;
        b0_sub_8b5f(m);
        if (m->n == 0) {
            b0_sub_d4a9(m);
            return;
        }
        return;
    } else {
        m->a = RAM(unknown_0539 + m->x);
        b0_e_b16c(m);
        RAM(zp_cur_atk_id) = m->y;
        b0_sub_d4a9(m);
        return;
    }
}

/* sub_d4a0 (bank 0 $D4A0-$D4A8) */
void b0_set_entity_hit_connected_bit7(M6 *m) {
    // Load the byte at tmp_b2 + X, set its high bit, and store it back.
    uint8_t val = RAM(tmp_b2 + m->x);
    val |= 0x80;
    m->a = val;
    RAM(tmp_b2 + m->x) = val;
}

/* sub_d4a9 (bank 0 $D4A9-$D55D) */
void b0_resolve_entity_attack_hit_and_score(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, tmp;
    unsigned sum;
    if (x < 0x02) {
        if (RAM(ent_is_boss + x) != 0)
            goto L_D4B5;
    }
    m->x = x;
    b0_sub_d4a0(m);
L_D4B5:
    a = 0x00;
    RAM(unknown_04fd + y) = a;
    RAM(ent_field_50c + y) = a;
    a = RAM(ent_type + y);
    if (a == 0x50) {
        RAM(unknown_0080) = 0x40;
        if (x >= 0x02)
            goto L_D4D0;
        a = x;
        RAM(ent_field_593 + y) = a;
    }
L_D4D0:
    a = RAM(ent_hp + y);
    if (a < 0x10) {
        a = RAM(unknown_04fd + x);
        if (a != 0x16)
            goto L_D4E8;
        RAM(tmp_92) = 0x0F;
        a = 0x36;
        RAM(unknown_0080) = a;
        RAM(tmp_29) = a;
    }
L_D4E8:
    a = RAM(tmp_92);
    y = RAM(zp_cur_atk_id);
    tmp = 0x02;
    c = (y >= tmp);
    if (!c) {
        tmp = 0x69;
        sum = (unsigned)a + tmp + c;
        a = (uint8_t)sum;
    }
    m->a = a; m->x = x; m->y = y;
    b0_handle_entity_hit(m);
    a = m->a; x = m->x; y = m->y;
    if (a >= 0x40) {
        if (a == 0xAF)
            goto L_D51A;
        a = 0x40;
        a |= RAM(ent_flags_4b2 + y);
        RAM(ent_flags_4b2 + y) = a;
        a = RAM(ent_player_action + y);
        if ((a & 0x80) == 0)
            goto L_D51A;
        a &= 0x1F;
        x = a;
        x--;
        m->a = a; m->x = x; m->y = y;
        b0_sub_d73d(m);
        a = m->a;
        if (x < 0x02)
            RAM(unknown_04fd + x) = a;
        x = RAM(cur_ent_slot);
    }
L_D51A:
    if (RAM(zp_temp_91) != 0) {
        m->x = x;
        b0_update_entity_x_and_call_scan_flags(m);
        x = m->x;
    }
    a = RAM(tmp_92);
    tmp = 0x37;
    a = RAM(unknown_0080);
    a &= 0xF0;
    a >>= 1;
    a >>= 1;
    RAM(unknown_00cf) = a;
    y = RAM(zp_cur_atk_id);
    a = RAM(ent_type + y);
    tmp = 0x1C;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        tmp = 0x02;
        c = (x >= tmp);
        if (c)
            goto L_D54D;
        a = RAM(ent_field_5a2 + y);
        tmp = 0x01;
        sum = (unsigned)a + tmp + c;
        a = (uint8_t)sum;
        RAM(unknown_0080) = a;
        RAM(ent_field_5a2 + y) = a;
        tmp = 0x0A;
        c = (a >= tmp);
        if (!c)
            goto L_D54D;
        RAM(ent_state_575 + y) = 0xC0;
    }
L_D54D:
    a = RAM(unknown_0080);
    a &= 0x0F;
    if (a == 0) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
    y = RAM(cur_ent_slot);
    x = RAM(zp_cur_atk_id);
    tmp = 0x01;
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    m->a = a; m->x = x; m->y = y; m->c = c;
    b0_award_points_and_spawn_popup(m);
    a = m->a; x = m->x; y = m->y; c = m->c;
    m->a = a; m->x = x; m->y = y; m->c = c;
}

/* sub_d55e (bank 0 $D55E-$D562) */
void b0_restore_cur_slot_x_return_ff(M6 *m)
{
    uint8_t a, x;
    x = RAM(cur_ent_slot);
    a = 0xFF;
    m->a = a; m->x = x;
}

/* update_entity_x_and_call_scan_flags (bank 0 $D563-$D5BD) */
void b0_update_entity_x_and_call_scan_flags(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    tmp = 0x02;
    c = (x >= tmp);
    if (!c) {
        a = RAM(unknown_03b6 + x);
        a ^= 0xA6;
        z = (a == 0);
        if (z)
            goto L_D573;
    }
    a = RAM(zp_temp_91);
    a &= 0x07;
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    z = (a == 0);
L_D573:
    RAM(ptr_23_hi) = a;
    m->a = a; m->x = x; m->c = c; m->z = z;
    b0_scan_entity_flags(m);
    a = m->a; x = m->x; c = m->c; z = m->z;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        b0_sub_d55e(m);
        return;
    }
    y = RAM(cur_ent_slot);
    m->x = x; m->y = y;
    b0_sub_efa7(m);
    RAM(ptr_23) = x;
    a = RAM(ent_flags_4a3 + y);
    a &= 0x40;
    y = RAM(ptr_23_hi);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    z = (a == 0);
    RAM(ent_move_dir + x) = a;
    if (!z) {
        a = RAM(ent_x + x);
        if (((0xDF + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xD500 | ((0xDF + y) & 0xFF)));
        tmp = bus_read(m, (uint16_t)(0xD5DF + y));
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        c = (sum < 0x100);
        a = (uint8_t)sum;
        RAM(ent_x + x) = a;
        a = 0xFF;
        if (a != 0)
            goto L_D5A6;
    }
    a = RAM(ent_x + x);
    if (((0xDF + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xD500 | ((0xDF + y) & 0xFF)));
    tmp = bus_read(m, (uint16_t)(0xD5DF + y));
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ent_x + x) = a;
    a = 0x00;
L_D5A6:
    tmp = RAM(ent_x_hi + x);
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    RAM(ent_x_hi + x) = a;
    if (((0xE0 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xD500 | ((0xE0 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xD5E0 + y));
    z = (a == 0);
    n = (a >> 7) & 1;
    c = 0;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8f17(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = 0x08;
    RAM(ent_flags_4a3 + x) = a;
    a &= RAM(zp_temp_91);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xD5CD);
        return;
    }
    a = 0x02;
    m->a = a; m->x = x; m->y = y; m->c = c;
    b0_init_player_state_and_direction(m);
}

/* init_player_state_and_direction (bank 0 $D5BE-$D5DE) */
void b0_init_player_state_and_direction(M6 *m)
{
    uint8_t a = m->a, x = m->x, z = 0;
    RAM(ent_player_dir + x) = a;
    RAM(ent_type + x) = 0x04;
    a = 0x50;
    z = (a == 0);
    RAM(ent_facing_dir_2 + x) = a;
    if (z) {
        RAM(ent_counter_4df + x) = 0x08;
        RAM(ent_type + x) = 0x2F;
        a = 0x76;
        RAM(ent_sprite_frame + x) = a;
    }
    x = RAM(cur_ent_slot);
    m->a = a; m->x = x;
}

/* init_entity_vel_y_and_move_dir (bank 0 $D61A-$D671) */
void b0_init_entity_vel_y_and_move_dir(M6 *m) {
    RAM(unknown_00d1) = 1;

    m->a = 0x24;
    b0_sub_8b5f(m);

    if (m->a & 0x80) {
        m->y = RAM(tmp_29);
        b0_e_d290(m);
        return;
    }

    if ((RAM(ptr_26_hi) & 0x20) == 0) {
        /* Initialize fields and compute speeds */
        RAM(ent_field_4d0 + m->y) = 0;
        RAM(ent_vel_y + m->y) = 5;

        uint8_t y = m->y;
        uint8_t x = m->x;

        uint16_t res = y + 0x81;
        m->a = res & 0xFF;
        uint8_t carry = (res > 0xFF) ? 1 : 0;
        RAM(unknown_0539 + x) = m->a;

        res = x + 0x81 + carry;
        m->a = res & 0xFF;
        RAM(ent_player_action + y) = m->a;

        uint8_t ptr21 = RAM(ptr_21);
        m->a = ptr21 & 0x80;
        RAM(ent_move_dir + y) = m->a;

        if (m->a == 0) {
            m->a = 0xFF;
        }
        m->a ^= ptr21;
        carry = (m->a >> 5) & 1;
        m->a = (m->a << 2) & 0xFF;
        res = m->a + 0x18 + carry;
        m->a = res & 0xFF;
        RAM(ent_speed + y) = m->a;
    } else {
        /* Update tmp_b2 and state */
        RAM(tmp_b2 + m->x) |= (RAM(ptr_26_hi) & 0x20);
        if (m->x < 2) {
            RAM(unknown_05b9 + m->x) = RAM(ent_field_3c2 + m->y);
        }
        RAM(ent_state_575 + m->y) = 0xFF;
        m->a = 0xFF;
    }

    m->y = RAM(tmp_29);
    b0_e_d290(m);
}

/* update_entity_z_and_call_attack_handler (bank 0 $D672-$D69A) */
void b0_update_entity_z_and_call_attack_handler(M6 *m) {
    m->a = 2;
    RAM(unknown_00d1) = m->a;
    b0_sub_8b5f(m);
    if (m->n) {
        b0_e_d66d(m);
        return;
    }
    m->a = 0;
    RAM(unknown_04fd + m->y) = m->a;

    m->a = RAM(ent_z + m->y);
    m->c = 0;
    {
        uint8_t old = m->a;
        m->a += 8;
        m->c = (m->a < old) ? 1 : 0;
        m->z = (m->a == 0);
        m->n = (m->a & 0x80);
    }
    RAM(ent_z + m->y) = m->a;

    m->a = RAM(ent_z_hi + m->y);
    {
        uint8_t old = m->a;
        m->a += m->c;
        m->c = (m->a < old) ? 1 : 0;
        m->z = (m->a == 0);
        m->n = (m->a & 0x80);
    }
    RAM(ent_z_hi + m->y) = m->a;

    m->a = 0x20;
    RAM(ent_field_4d0 + m->y) = m->a;

    m->a = 4;
    b0_e_d649(m);
}

/* loc_d69b (bank 0 $D69B-$D6A7) */
void b0_confirm_attack_hit_and_clear_sfx_cf(M6 *m) {
    // Process entity data for the current player
    b0_sub_d4a0(m);
    
    // Update entity state and movement logic
    b0_sub_d6ab(m);
    
    // Clear accumulator and reset the stage 2 timer
    m->a = 0;
    RAM(unknown_00cf) = 0;
    
    // Jump to the next routine
    b0_e_d66d(m);
    return;
}

/* sub_d6a8 (bank 0 $D6A8-$D6AA) */
void b0_jump_anim_script_continue_d746(M6 *m) {
    b0_sub_d746(m);
}

/* update_entity_move_dir_from_state_and_joystick (bank 0 $D6AB-$D6E6) */
void b0_update_entity_move_dir_from_state_and_joystick(M6 *m)
{
    uint8_t a, x = m->x, y, c = 0, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(unknown_0539 + x);
    a &= 0x1F;
    y = a;
    y--;
    a = RAM(ent_type + y);
    tmp = 0x05;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        m->a = a; m->y = y; m->c = c; m->v = v;
        b0_sub_d6a8(m);
        return;
    }
    tmp = 0x64;
    c = (a >= tmp);
    z = (a == tmp);
    if (!z) {
        m->a = a; m->y = y; m->c = c; m->v = v;
        b0_handle_entity_hit_and_toggle_move_dir(m);
        return;
    }
    a = RAM(ent_pos_depth + x);
    a ^= 0xFF;
    c = a & 1;
    a >>= 1;
    RAM(ent_timer_584 + y) = a;
    RAM(ent_move_dir + y) = 0xC0;
    a = RAM((uint8_t)(joy_held + x));
    a &= 0x03;
    if (a != 0) {
        tmp = (uint8_t)((a >> 1) | (c << 7));
        c = a & 1;
        a = tmp;
        a = 0xD8;
        if (!c)
            a = 0xA8;
        RAM(ent_move_dir + y) = a;
    }
    a = RAM(rng_state);
    a &= 0x1F;
    tmp = 0x10;
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    c = (sum < 0x100);
    a = (uint8_t)sum;
    tmp = RAM(ent_move_dir + y);
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_d74c(m);
}

/* handle_entity_hit_and_toggle_move_dir (bank 0 $D6E7-$D73C) */
void b0_handle_entity_hit_and_toggle_move_dir(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = 0, z = 0, v = m->v, tmp;
    tmp = 0x1B;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_set_entity_move_dir_speed_vel_y(m);
        return;
    }
    tmp = 0x03;
    c = (a >= tmp);
    a = 0x5F;
    if (!c)
        a = 0xC8;
    m->a = a; m->x = x; m->y = y; m->c = c;
    b0_handle_entity_hit(m);
    x = m->x; c = m->c;
    a = 0x44;
    y = RAM(zp_cur_atk_id);
    a |= RAM(ent_flags_4b2 + y);
    RAM(ent_flags_4b2 + y) = a;
    a = RAM(ent_player_action + y);
    a &= 0x20;
    if (a == 0) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        b0_sub_d73d(m);
        return;
    }
    RAM(ent_sprite_frame + y) = 0x06;
    a = RAM(ent_flags_4a3 + y);
    a ^= 0x40;
    RAM(ent_flags_4a3 + y) = a;
    a = RAM(unknown_04fd + x);
    tmp = 0x84;
    c = (a >= tmp);
    z = (a == tmp);
    if (!z) {
        tmp = 0xE8;
        c = (a >= tmp);
        z = (a == tmp);
        if (!z)
            goto L_D72B;
    }
    RAM(ent_speed + y) = 0x60;
    a = 0x06;
    z = (a == 0);
    RAM(ent_vel_y + y) = a;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        b0_sub_d73d(m);
        return;
    }
L_D72B:
    a = 0x80;
    a ^= RAM(ent_move_dir + y);
    RAM(ent_move_dir + y) = a;
    RAM(ent_vel_y + y) = 0x09;
    a = 0xFE;
    RAM(ent_speed + y) = a;
    m->a = a; m->x = x; m->y = y; m->c = c;
    b0_sub_d73d(m);
}

/* sub_d73d (bank 0 $D73D-$D745) */
void b0_clear_grapple_pair_flags(M6 *m)
{
    uint8_t a, x = m->x, y = m->y;
    a = 0x00;
    RAM(unknown_0539 + x) = a;
    RAM(ent_player_action + y) = a;
    m->a = a;
}

/* set_entity_move_dir_speed_vel_y (bank 0 $D746-$D75E) */
void b0_set_entity_move_dir_speed_vel_y(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, tmp;
    a = RAM(ent_flags_4a3 + x);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    a &= 0x80;
    RAM(ent_move_dir + y) = a;
    RAM(ent_speed + y) = 0xF0;
    a = 0x05;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ent_vel_y + y) = a;
    m->a = a; m->z = z; m->n = n;
    b0_sub_d73d(m);
    a = m->a; z = m->z; n = m->n;
    m->a = a; m->c = c; m->z = z; m->n = n;
    b0_e_d66d(m);
}

/* sub_d75f (bank 0 $D75F-$D769) */
void b0_anim_op_set_flags_4a3_bit2(M6 *m)
{
    uint8_t a, x = m->x, z = 0, n = 0;
    a = RAM(ent_flags_4a3 + x);
    a |= 0x04;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ent_flags_4a3 + x) = a;
    m->a = a; m->z = z; m->n = n;
    b0_e_d290(m);
}

/* sub_d76a (bank 0 $D76A-$D788) */
void b0_anim_op_trigger_knockback_if_hit_bit7(M6 *m)
{
    uint8_t a, x = m->x, y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    a = RAM(ent_flags_4b2 + x);
    if ((a & 0x80) != 0) {
        a = RAM(unknown_007f);
        a >>= 1;
        a >>= 1;
        a >>= 1;
        c = a & 1;
        a >>= 1;
        a &= 0x08;
        RAM(zp_temp_91) = a;
        a = RAM(unknown_007f);
        a &= 0x7F;
        y = a;
        if (((0x15 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xD600 | ((0x15 + y) & 0xFF)));
        a = bus_read(m, (uint16_t)(0xD615 + y));
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_d573(m);
        a = m->a; x = m->x; c = m->c; v = m->v;
    }
    y = RAM(tmp_29);
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_increment_player_1_input_timer_and_call_handler(m);
}

/* init_entity_from_player_1_input (bank 0 $D789-$D7AA) */
void b0_init_entity_from_player_1_input(M6 *m) {
    // Find next entity slot or similar initialization
    b0_sub_fdc3(m);

    // Store unknown_007f into the entity's data array at index X
    uint8_t val = RAM(unknown_007f);
    RAM(unknown_03d1 + m->x) = val;

    // Load player 1's input into Y
    m->y = RAM(player_1_input);
    // Copy entity state/data from Y to X
    b0_sub_efad(m);

    // Copy entity flags from Y to X
    RAM(ent_flags_4a3 + m->x) = RAM(ent_flags_4a3 + m->y);

    // Set entity state to 4
    m->a = 4;
    RAM(ent_state + m->x) = m->a;

    // Load temporary value into Y, set entity field to 0x2F
    m->y = RAM(tmp_29);
    m->a = 0x2F;
    RAM(ent_field_3c2 + m->x) = m->a;

    // Tail jump to sub_d7e4
    b0_sub_d7e4(m);
    return;
}

/* update_player_1_input_timer (bank 0 $D7AB-$D7B2) */
void b0_update_player_1_input_timer(M6 *m) {
    // Fetch the current state from unknown_007f into the accumulator.
    m->a = RAM(unknown_007f);
    
    // Write that value back out to unknown_00cf.
    RAM(unknown_00cf) = m->a;
    
    // Advance the Y register with 8-bit wraparound.
    m->y = (m->y + 1) & 0xFF;
    
    // Invoke the subroutine at $D290.
    b0_e_d290(m);
}

/* unknown_d7b3 (bank 0 $D7B3-$D7CE) */
void b0_anim_op_play_sfx_or_dual_sfx(M6 *m) {
    m->x = RAM(unknown_007f);
    m->y = (m->y + 1) & 0xFF;
    m->a = RAM(unknown_0080);

    if (m->x == 0xFF) {
        b0_sub_9470(m);
    } else {
        b0_sub_84c0(m);
    }

    m->y = RAM(tmp_29);
    m->y = (m->y + 1) & 0xFF;
    m->y = (m->y + 1) & 0xFF;
    m->x = RAM(player_1_input);

    b0_e_d290(m);
    return;
}

/* set_entity_vel_y_or_speed_from_attack_id (bank 0 $D7CF-$D7E3) */
void b0_set_entity_vel_y_or_speed_from_attack_id(M6 *m) {
    // Check the state flag for the current entity index.
    uint8_t state = RAM(tmp_b2 + m->x);
    
    // If the high bit is clear (N=0), branch to the entry point handler.
    if (state < 0x80) {
        b0_e_d7e6(m);
        return;
    }
    
    // Otherwise, load the attack ID into X and the value to store into A.
    m->x = RAM(zp_cur_atk_id);
    m->a = RAM(unknown_007f);
    
    // Compare the value with 0x10. If less, store to velocity; otherwise to speed.
    if (m->a < 0x10) {
        RAM(ent_vel_y + m->x) = m->a;
    } else {
        RAM(ent_speed + m->x) = m->a;
    }
    
    // Fall through to the continuation routine.
    b0_sub_d7e4(m);
}

/* increment_player_1_input_timer_and_call_handler (bank 0 $D7E4-$D7E9) */
void b0_increment_player_1_input_timer_and_call_handler(M6 *m) {
    // Fetch player 1's input byte and store it in the X register.
    uint8_t p1_input = RAM(player_1_input);
    m->x = p1_input;

    // Increment the Y register (8-bit wraparound).
    m->y++;

    // Execute the helper routine.
    b0_e_d290(m);
}

/* sub_d7ea (bank 0 $D7EA-$D906) */
void b0_anim_op_spawn_projectile_or_weapon(M6 *m)
{
}

/* sub_d907 (bank 0 $D907-$D90F) */
void b0_clear_hit_bit7_and_spawn_d824(M6 *m) {
    uint8_t val = RAM(tmp_b2 + m->x);

    /* Arithmetic shift left: shifts bits left, LSB becomes 0 */
    val = (val << 1) & 0xFF;
    RAM(tmp_b2 + m->x) = val;

    /* Logical shift right: shifts bits right, MSB becomes 0 */
    val >>= 1;
    RAM(tmp_b2 + m->x) = val;

    /* Jump to $D824 */
    b0_e_d824(m);
    return;
}

/* set_entity_y_velocity_if_no_input (bank 0 $D910-$D922) */
void b0_set_entity_y_velocity_if_no_input(M6 *m) {
    uint8_t entity_state = RAM(unknown_0476 + m->x);
    
    if (entity_state != 0) {
        // Entity is already active: pass its current state to the handler.
        m->a = entity_state;
    } else {
        uint8_t player_input = RAM(joy_held + m->x);
        
        if ((player_input & 0x80) == 0) {
            // Player isn't holding a button: pass raw input to the handler.
            m->a = player_input;
        } else {
            // Entity inactive and player holding a button: initialize vertical velocity.
            m->a = 4;
            RAM(ent_vel_y + m->x) = 4;
        }
    }
    
    b0_e_d90d(m);
}

/* check_stage3_shaft_entity_state (bank 0 $D923-$D937) */
void b0_check_stage3_shaft_entity_state(M6 *m) {
    // Load entity state for the current player/entity index
    uint8_t state = RAM(ent_state_575 + m->x);
    m->a = state;

    // If state has the high bit set, handle negative state and exit
    if (state & 0x80) {
        b0_e_d920(m);
        return;
    }

    // Toggle the high bit of byte at $009B
    m->a = RAM(0x9B);
    m->a ^= 0x80;

    // If the result is non-zero, handle the alternate case and exit
    if (m->a != 0) {
        b0_e_d906(m);
        return;
    }

    // Otherwise, proceed with the main routine
    b0_e_84b9(m);

    // Prepare arguments for the bank-switching call
    m->x = 0x1B;
    m->y = 0x06;

    b0_sub_ffcb(m);
}

/* update_stage5_entity_speed_and_flags (bank 0 $D938-$D974) */
void b0_update_stage5_entity_speed_and_flags(M6 *m) {
    uint8_t val;

    // Check if entity is inactive
    if (RAM(unknown_03d1 + m->x) == 0) {
        b0_sub_c0fd(m);
        m->a = 0x80;
        b0_sub_a702(m);
        return;
    }

    // Check secondary condition
    if (RAM(0x03BF + m->x) == 0) {
        b0_sub_a410(m);
        return;
    }

    // Update entity speed from ent_z
    RAM(ent_speed + m->x) = RAM(ent_z + m->x) & 0x07;

    // Handle timer/counter
    if (RAM(tmp_84 + m->x) == 0) {
        // Double the speed
        val = RAM(ent_speed + m->x);
        RAM(ent_speed + m->x) = (val << 1) & 0xFF;

        // Check flag bit 7
        if (RAM(ent_flags_4a3 + m->x) & 0x80) {
            b0_sub_a410(m);
            return;
        }
    } else {
        // Decrement timer
        RAM(tmp_84 + m->x) = RAM(tmp_84 + m->x) - 1;

        // Setup scroll gate and call routine
        bus_write(m, scroll_gate, 0x1E);
        m->a = 0x75;
        b0_sub_9468(m);
        RAM(unknown_0581 + m->x) = 0x04;
    }

    // Final sequence
    b0_sub_c0fd(m);
    m->a = 0x80;
    b0_sub_a702(m);
    return;
}

/* loc_d975 (bank 0 $D975-$D97D) */
void b0_set_boss_palette_shift_from_timer(M6 *m) {
    // Load byte from tmp_84 using X as index
    uint8_t val = RAM(tmp_84 + m->x);
    
    // LSR A shifts right by 1 bit.
    // SEC sets the carry flag to 1.
    // ROR A shifts right by 1 bit, inserting the carry into bit 7.
    // Together they shift right by 2 bits and force the new MSB to 1.
    val = (val >> 2) | 0x80;
    
    // Store the result to unknown_003a
    RAM(unknown_003a) = val;
}

/* loc_d97e (bank 0 $D97E-$DA73) */
void b0_update_roper_or_shadow_boss_ai_d97e(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(ent_sprite_frame + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z) {
        bus_write(m, 0x2001, a);
        bus_write(m, 0x2000, a);
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_d9e4(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = 0x06;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_f860(m);
        return;
    }
    m->x = x; m->c = c;
    b0_loc_d975(m);
    c = m->c;
    RAM(tmp_c7) = 0x03;
    if ((RAM(ent_state_575 + x) & 0x80) != 0) {
        a = 0x8F;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_9468(m);
        x = m->x; y = m->y; v = m->v;
        a = RAM(ent_timer_584 + x);
        tmp = 0xF0;
        c = (a >= tmp);
        if (c) {
            m->x = x; m->y = y; m->c = c; m->v = v;
            b0_sub_f593(m);
            x = m->x; y = m->y; v = m->v;
            tmp = RAM(ent_speed + x);
            c = tmp & 1;
            tmp >>= 1;
            RAM(ent_speed + x) = tmp;
            a = RAM(game_timer);
            a &= 0x03;
            z = (a == 0);
            n = (a >> 7) & 1;
            if (!z)
                goto L_D9DC;
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_e846(m);
            x = m->x; y = m->y; c = m->c; v = m->v;
            a = 0x00;
            tmp = (uint8_t)(RAM(ent_z + x) - 1);
            RAM(ent_z + x) = tmp;
            z = (tmp == 0);
            if (!z)
                goto L_D9DC;
            m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
            b0_increment_entity_collision_buffer(m);
            return;
        }
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_init_entity_state_and_call_input_handler(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        RAM(ent_speed + x) = 0xA0;
        if (RAM(ent_facing_dir_2 + x) != 0)
            goto L_D9D4;
        RAM(ent_facing_dir_2 + x) = 0x2C;
    }
L_D9D4:
    a = RAM(ent_facing_dir_2 + x);
    if (a == 0)
        goto L_D9E9;
    RAM(ent_facing_dir_2 + x)--;
L_D9DC:
    y = 0x02;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->z = z; m->n = n;
    b0_sub_dc6e(m);
    a = m->a; z = m->z; n = m->n;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_a4e5(m);
    x = m->x; y = m->y;
    a = 0x55;
    m->a = a; m->x = x; m->y = y;
    b0_sub_a702(m);
    return;
L_D9E9:
    a = RAM(unknown_04fd + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_a4e5(m);
        x = m->x; y = m->y; v = m->v;
        a = 0x03;
        m->a = a; m->x = x; m->y = y; m->v = v;
        b0_step_entity_anim_script(m);
        return;
    }
    a = RAM(ent_z + x);
    tmp = 0x56;
    c = (a >= tmp);
    if (!c) {
        a = 0x1C;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_e094(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
    }
    a = RAM(ent_player_dir + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z) {
        y = RAM(ent_counter_4df + x);
        if (y == 0) {
            a = 0x07;
            m->a = a; m->y = y; m->c = c; m->v = v;
            b0_play_music_track(m);
            y = m->y; v = m->v;
            x = RAM(player_1_input);
            a = 0x01;
            m->a = a; m->x = x; m->y = y; m->v = v;
            b0_update_stage7_entity_x_alignment_and_flag(m);
            return;
        }
        m->a = a; m->c = c;
        b0_sub_8624(m);
        a = m->a;
        c = a & 1;
        a >>= 1;
        RAM(zp_temp_1b) = a;
        tmp = 0x40;
        sum = (unsigned)a + tmp + c;
        a = (uint8_t)sum;
        c = a & 1;
        a >>= 1;
        tmp = RAM(zp_temp_1b);
        sum = (unsigned)a + tmp + c;
        a = (uint8_t)sum;
        RAM(ent_field_593 + x) = a;
        a = RAM(ent_timer_584 + x);
        a ^= 0xFF;
        a >>= 1;
        a >>= 1;
        a >>= 1;
        a >>= 1;
        c = a & 1;
        a >>= 1;
        tmp = 0xF7;
        sum = (unsigned)a + tmp + c;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        n = (a >> 7) & 1;
        RAM(ent_player_dir + x) = a;
    }
    if (n) {
        m->a = a; m->x = x; m->y = y; m->v = v;
        b0_loc_da79(m);
        return;
    }
    m->x = x; m->c = c; m->v = v;
    b0_clear_entity_flag_and_calc_x_distance(m);
    x = m->x; v = m->v;
    RAM(ent_sprite_frame + x) = 0x52;
    y = RAM(ent_counter_4df + x);
    if (y < 0xC0) {
        m->x = x; m->y = y; m->v = v;
        b0_reset_players_links_and_anim(m);
        x = m->x; y = m->y; v = m->v;
        tmp = (uint8_t)(RAM(ent_counter_4df + x) + 1);
        RAM(ent_counter_4df + x) = tmp;
        n = (tmp >> 7) & 1;
        if (!n)
            goto L_DA51;
        RAM(ent_sprite_frame + x)++;
    }
L_DA51:
    a = RAM(ent_field_5a2 + x);
    tmp = RAM(ent_z + x);
    c = (a >= tmp);
    if (c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_update_stage7_entity_timer(m);
        return;
    }
    RAM(ent_z + x) = a;
    a = RAM(ent_counter_4df + x);
    tmp = 0xC0;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (!c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_da7e(m);
        return;
    }
    a = 0x00;
    RAM(ent_state_575 + x) = a;
    RAM(ent_player_dir + x) = a;
    y = RAM(ent_z + x);
    a = 0x37;
    tmp = 0x50;
    c = (y >= tmp);
    z = (y == tmp);
    n = (((uint8_t)(y - tmp)) >> 7) & 1;
    if (c) {
        m->a = a; m->x = x; m->y = y;
        b0_sub_da76(m);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_code_da74(m);
}

/* sub_da76 (bank 0 $DA76-$DA78) */
void b0_jump_start_entity_anim_script_d266(M6 *m) {
    b0_sub_d266(m);
    return;
}

/* loc_da79 (bank 0 $DA79-$DA84) */
void b0_set_boss_jump_frame_52_and_check_z(M6 *m) {
    m->a = 0x52;
    RAM(unknown_03d1 + m->x) = m->a;
    m->a = 0x14;
    uint8_t val = RAM(ent_z + m->x);
    m->c = (m->a >= val) ? 1 : 0;
    m->z = (m->a == val) ? 1 : 0;
    m->n = ((m->a - val) >> 7) & 1;
    if (m->c == 0) {
        b0_sub_dabe(m);
    } else {
        b0_code_da85(m);
    }
}

/* loc_da85 (bank 0 $DA85-$DAB4) */
void b0_update_stage7_boss_dive_and_laser(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    RAM(ent_z + x) = a;
    a = RAM(ent_field_593 + x);
    tmp = 0x0C;
    c = (a >= tmp);
    if (c) {
        a = RAM(ent_timer_584 + x);
        c = a & 1;
        a >>= 1;
        tmp = 0x40;
        sum = (unsigned)a + tmp + c;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        RAM(ent_speed + x) = a;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_8f6a(m);
        a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_89ad(m);
    a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
    m->a = a; m->c = c; m->v = v;
    b0_sub_8624(m);
    a = m->a; c = m->c; v = m->v;
    a &= 0x3F;
    if (a == 0) {
        m->a = a; m->x = x; m->c = c;
        b0_toggle_entity_move_dir_and_set_flags(m);
        a = m->a; c = m->c;
    }
    tmp = (uint8_t)(RAM(ent_field_593 + x) - 1);
    RAM(ent_field_593 + x) = tmp;
    z = (tmp == 0);
    n = (tmp >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_dace(m);
        return;
    }
    a = RAM(ent_player_dir + x);
    tmp = 0x01;
    sum = (unsigned)a - tmp;
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    a ^= 0xFF;
    m->a = a; m->x = x; m->y = y; m->v = v;
    b0_update_stage7_entity_x_alignment_and_flag(m);
}

/* update_stage7_entity_x_alignment_and_flag (bank 0 $DAB5-$DABD) */
void b0_update_stage7_entity_x_alignment_and_flag(M6 *m) {
    RAM(ent_player_dir + m->x) = m->a;
    b0_loc_dacf(m);
    b0_sub_ec51(m);
    return;
}

/* update_stage7_entity_timer (bank 0 $DABE-$DACE) */
void b0_update_stage7_entity_timer(M6 *m) {
    // Load immediate value $F5 into accumulator
    m->a = 0xF5;

    // Call sub_9468 to update X based on player input
    b0_sub_9468(m);

    // Load player direction into accumulator using updated X index
    m->a = RAM(ent_player_dir + m->x);

    // Clear carry flag (original CLC instruction)
    m->c = 0;

    // Increment the counter at unknown_00da
    uint8_t counter = RAM(unknown_00da);
    counter++;
    RAM(unknown_00da) = counter;

    // Call e_8f17
    b0_e_8f17(m);

    // Decrement the counter back to its original value
    counter = RAM(unknown_00da);
    counter--;
    RAM(unknown_00da) = counter;
}

/* loc_dacf (bank 0 $DACF-$DAD5) */
void b0_check_boss_timer_ge_20_for_special(M6 *m) {
    m->a = RAM(tmp_84 + m->x);
    m->c = (m->a >= 0x20);
    m->z = (m->a == 0x20);
    m->n = (m->a & 0x80);
    if (!m->c) {
        b0_sub_daf6(m);
        return;
    }
    b0_code_dad6(m);
    return;
}

/* loc_dad6 (bank 0 $DAD6-$DAF5) */
void b0_pick_random_boss_special_attack_4c_3a(M6 *m)
{
    uint8_t a = m->a, y, c = 0, z = 0, n = 0, v = m->v, tmp;
    a >>= 1;
    a >>= 1;
    a >>= 1;
    a >>= 1;
    c = a & 1;
    a >>= 1;
    y = a;
    m->a = a; m->c = c; m->v = v;
    b0_sub_8624(m);
    a = m->a; v = m->v;
    a &= bus_read(m, (uint16_t)(0xDAFC + y));
    if (a != 0) {
        m->a = a; m->y = y;
        b0_sub_daf6(m);
        return;
    }
    a = 0x4C;
    tmp = 0x04;
    c = (y >= tmp);
    z = (y == tmp);
    n = (((uint8_t)(y - tmp)) >> 7) & 1;
    if (!c) {
        m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_daf8(m);
        return;
    }
    y = a;
    m->a = a; m->c = c; m->v = v;
    b0_sub_8624(m);
    a = m->a; c = m->c; v = m->v;
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    a = y;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (c) {
        m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_daf8(m);
        return;
    }
    a = 0x3A;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_daf8(m);
        return;
    }
    m->a = a; m->y = y;
    b0_sub_daf6(m);
}

/* sub_daf6 (bank 0 $DAF6-$DAFB) */
void b0_set_boss_cooldown_5a2_60(M6 *m) {
    // Set the entity's facing direction to 0x60
    m->a = 0x60;
    RAM(ent_facing_dir + m->x) = m->a;
}

/* set_entity_speed_and_clear_action (bank 0 $DB09-$DB1E) */
void b0_set_entity_speed_and_clear_action(M6 *m) {
    // Load facing direction for player X into Y
    uint8_t facing = RAM(ent_facing_dir + m->x);
    m->y = facing;
    
    // Decrement Y (8-bit wrap)
    m->y = (m->y - 1);
    
    // Compare Y with 2; set carry if Y >= 2
    m->c = (m->y >= 2);
    
    // Exit early if Y >= 2
    if (m->c) return;
    
    // Set speed for player Y
    RAM(ent_speed + m->y) = 0xA0;
    
    // Reset player action and facing direction
    RAM(ent_player_action + m->y) = 0;
    RAM(ent_facing_dir + m->x) = 0;
}

/* loc_db1f (bank 0 $DB1F-$DB42) */
void b0_update_boss_low_hp_enrage_state(M6 *m) {
    m->a = 0x1E;
    m->n = 0; m->z = 0;
    RAM(scroll_gate) = m->a;

    m->a = RAM(ent_state_575 + m->x);
    m->n = (m->a & 0x80); m->z = (m->a == 0);
    if (!m->n) {
        m->a = 0x02;
        m->n = 0; m->z = 0;
        RAM(ent_state_575 + m->x) = m->a;
    }

    m->a = RAM(ent_hp + m->x);
    m->n = (m->a & 0x80); m->z = (m->a == 0);
    m->c = (m->a >= 0x10);
    m->z = (m->a == 0x10);
    m->n = ((m->a - 0x10) & 0x80);
    if (m->c) {
        b0_e_db6f(m);
        return;
    }

    b0_sub_db09(m);

    m->a = 0xC0;
    m->n = 0; m->z = 0;
    RAM(ent_state_575 + m->x) = m->a;

    m->a = RAM(ent_player_action + m->x);
    m->n = (m->a & 0x80); m->z = (m->a == 0);
    m->a &= 0x20;
    m->n = (m->a & 0x80); m->z = (m->a == 0);
    if (m->z) {
        b0_sub_db49(m);
        return;
    }

    b0_code_db43(m);
    return;
}

/* loc_db43 (bank 0 $DB43-$DB48) */
void b0_store_counter_4df_and_flip_flags(M6 *m)
{
    uint8_t a = m->a, x = m->x;
    RAM(ent_counter_4df + x) = a;
    b0_loc_bdb3(m);
}

/* update_stage3_shaft_entity_state (bank 0 $DB49-$DC10) */
void b0_update_stage3_shaft_entity_state(M6 *m) {
    b0_e_a4e0(m);

    if (RAM(unknown_03d1 + m->x) == 0) {
        m->a = 0x95;
        b0_sub_a702(m);
        return;
    }

    b0_e_9c4e(m);

    if (RAM(ent_state_575 + m->x) & 0x80) {
        m->a = RAM(ent_field_000c);
        m->a = (m->a >> 1) & 1 | 0x40;
        b0_e_bebe(m);
        return;
    }

    uint8_t val = RAM(unknown_0476 + m->x);
    if (val != 0) {
        m->a = 0x95;
    } else {
        RAM(ent_state_575 + m->x) = val;
        m->a = 0x95;
    }
    b0_sub_a702(m);
    return;
}

/* update_stage6_red_hall_entity_state_and_flags (bank 0 $DC11-$DC65) */
void b0_update_stage6_red_hall_entity_state_and_flags(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, z = m->z, n = 0;
    m->a = a; m->y = y; m->z = z;
    b0_get_entity_flag_from_game_timer_bit(m);
    a = m->a; y = m->y; z = m->z;
    if (z) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(ent_vel_y + y);
    a = (uint8_t)(a + 0x01);
    n = (a >> 7) & 1;
    if (n) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(joy_held + y);
    a &= 0x04;
    a |= RAM(ent_player_action + y);
    a |= RAM(unknown_0539 + y);
    if (a != 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = 0x10;
    m->a = a; m->x = x; m->y = y;
    b0_calc_entity_xy_diff_and_check_lives(m);
    a = m->a;
    a |= RAM(ent_field_548 + y);
    if (a != 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = 0x18;
    z = (a == 0);
    m->a = a; m->x = x; m->y = y; m->z = z;
    b0_calc_entity_z_diff_and_set_sign(m);
    a = m->a; z = m->z;
    if (!z) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(tmp_93);
    if (a != 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    RAM(unknown_04fd + y) = a;
    a = x;
    a = (uint8_t)(a + 0x81);
    RAM(zp_temp_1b) = a;
    a = y;
    a ^= 0x01;
    x = a;
    a = RAM(zp_temp_1b);
    if (a != RAM(ent_player_action + x)) {
        RAM(ent_player_action + y) = a;
        RAM(ent_field_5a2 + y) = 0x00;
        y++;
        x = RAM(player_1_input);
        a = y;
        RAM(ent_field_5a2 + x) = a;
    }
    x = RAM(player_1_input);
    m->a = a; m->x = x; m->y = y;
}

/* sub_dc6e (bank 0 $DC6E-$DC79) */
void b0_shake_entity_x_by_y_every_4_frames(M6 *m) {
    // Mask A to 2 bits; if non-zero, skip the rest
    m->a &= 0x03;
    if (m->a != 0) return;

    // XOR Y with the entity's X coordinate and store it back
    uint8_t val = m->y ^ RAM(ent_x + m->x);
    RAM(ent_x + m->x) = val;
    m->a = val;
}

/* sub_dc7a (bank 0 $DC7A-$DC80) */
void b0_shake_entity_x_by_1_on_game_timer(M6 *m) {
    // Set Y register to 1
    m->y = 1;
    // Load the current game timer value into the accumulator
    m->a = RAM(game_timer);
    // Tail-jump to the shared routine at $DC6E
    b0_sub_dc6e(m);
    return;
}

/* update_stage3_shaft_entity_z_and_move_dir (bank 0 $DC84-$DD24) */
void b0_update_stage3_shaft_entity_z_and_move_dir(M6 *m)
{
    uint8_t a, x = m->x, y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    RAM(ent_move_dir + x) = 0x80;
    a = RAM(ent_sprite_frame + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        a = RAM(ent_flags_4a3 + x);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!n)
            goto L_IN_DC89_DFDE;
        m->a = a; m->x = x; m->y = y;
        b0_clear_entity_collision_buffer(m);
        return;
    }
L_IN_DC89_DFDE:
    y = RAM(ent_sprite_frame + x);
    if (y != 0) {
        if (RAM(unknown_00e6) != 0)
            goto L_DCA3;
        a = RAM(camera_x_lo);
        tmp = RAM(ent_counter_4df + x);
        sum = (unsigned)a - tmp;
        v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        a = (uint8_t)sum;
        a = (uint8_t)(a << 1);
        a = (uint8_t)(a << 1);
        a = (uint8_t)(a << 1);
        a = (uint8_t)(a << 1);
        c = (a >> 7) & 1;
        a = (uint8_t)(a << 1);
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_8f6d(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
    }
L_DCA3:
    a = RAM(ent_player_dir + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        if (!n)
            goto L_DCF5;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_8ec7(m);
        a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_89ad(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        if (RAM(ent_height + x) != 0)
            goto L_DCE6;
        RAM(unknown_00df) = 0xFB;
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_ef7d(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        RAM(ent_field_5a2 + x) = 0x20;
        a = 0x01;
        z = (a == 0);
        RAM(ent_vel_y + x) = a;
        RAM(ent_player_dir + x) = a;
        if (!z)
            goto L_DCE6;
    }
    m->y = y; m->z = z;
    b0_get_entity_flag_from_game_timer_bit(m);
    y = m->y; z = m->z;
    if (!z) {
        a = 0x1A;
        z = (a == 0);
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->v = v;
        b0_calc_entity_xy_diff_and_check_lives(m);
        c = m->c; z = m->z; v = m->v;
        if (!z)
            goto L_DCE6;
        RAM(ent_vel_y + x) = 0xFF;
        RAM(ent_player_dir + x) = 0xC8;
        a = 0x9D;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_9476(m);
        x = m->x; c = m->c; v = m->v;
    }
L_DCE6:
    RAM(ent_counter_4df + x) = RAM(camera_x_lo);
    y = 0x18;
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_check_stage3_entity_flag_and_call_handler(m);
    x = m->x; y = m->y;
    a = 0x96;
    m->a = a; m->x = x; m->y = y;
    b0_sub_a702(m);
    return;
L_DCF5:
    if (RAM(ent_field_5a2 + x) != 0) {
        tmp = (uint8_t)(RAM(ent_field_5a2 + x) - 1);
        RAM(ent_field_5a2 + x) = tmp;
        z = (tmp == 0);
        if (!z)
            goto L_DCE6;
    }
    a = 0x9F;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_9476(m);
    a = m->a; x = m->x; v = m->v;
    RAM(ent_z + x)++;
    y = RAM(ent_z + x);
    tmp = 0xB2;
    c = (y >= tmp);
    if (!c)
        goto L_DCE6;
    RAM(ent_player_dir + x) = a;
    if (c)
        goto L_DCE6;
    a = RAM(unknown_00e6);
    if ((a & 0x80) == 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(game_timer);
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    if (!c) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    tmp = (uint8_t)(RAM(ent_z + x) + 1);
    RAM(ent_z + x) = tmp;
    z = (tmp == 0);
    if (!z) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    RAM(ent_z_hi + x)++;
    m->a = a; m->x = x; m->y = y;
}

/* handle_entity_landing (bank 0 $DD25-$DE2C) */
void b0_handle_entity_landing(M6 *m)
{
    b0_clear_entity_collision_buffer(m);
}

/* init_stage5_entity_action_from_state (bank 0 $DE2D-$DE3C) */
void b0_init_stage5_entity_action_from_state(M6 *m) {
    uint8_t val = RAM(ent_z_hi + m->x);
    if (val == 0x3F) {
        m->z = 1;
        return;
    }
    RAM(ent_state + m->x) = val;
    RAM(ent_z_hi + m->x) = 0x3F;
    m->a = 0x3F;
    m->z = 0;
}

/* loc_de3d (bank 0 $DE3D-$DEDE) */
void b0_update_stage5_or_stage6_boss_ai_de3d(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    uint8_t stk[16];
    int sp = 0;
    RAM(scroll_gate) = 0x1E;
    a = RAM(ent_state_575 + x);
    z = (a == 0);
    if (!z) {
        a = 0x9E;
        y = RAM(ent_flags_4a3 + x);
        if ((y & 0x80) == 0)
            goto L_DE5D;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_increment_entity_collision_buffer(m);
        return;
    }
    m->x = x; m->c = c; m->z = z;
    b0_init_stage5_entity_action_from_state(m);
    c = m->c; z = m->z;
    if (!z) {
        a = 0x86;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_9476(m);
        x = m->x; c = m->c; v = m->v;
    }
    a = RAM(ent_timer_584 + x);
L_DE5D:
    y = RAM(unknown_04fd + x);
    if (y == 0) {
        m->a = a; m->x = x;
        b0_clear_entity_flag_bit5_and_reset_fields(m);
        a = RAM(ent_counter_4df + x);
        tmp = 0x0A;
        sum = (unsigned)a - tmp;
        v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum < 0x100);
        a = (uint8_t)sum;
        RAM(ent_z + x) = a;
    }
    a = 0x03;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_step_entity_anim_script(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_8f6a(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = RAM(ent_state_575 + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_8eab(m);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8f0a(m);
    x = m->x; c = m->c; v = m->v;
    y = 0x02;
    do {
        do {
            do {
                do {
                    do {
                        a = 0x35;
                        z = (a == 0);
                        n = (a >> 7) & 1;
                        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
                        b0_e_fdd8(m);
                        a = m->a; x = m->x; y = m->y; z = m->z; v = m->v;
                        if (!z) {
                            m->a = a; m->x = x; m->y = y;
                            return;
                        }
                        a = RAM(ent_field_593 + y);
                        tmp = 0x02;
                        c = (a >= tmp);
                    } while (c);
                } while ((RAM(ent_vel_y + y) & 0x80) == 0);
                a = 0x0A;
                z = (a == 0);
                m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->v = v;
                b0_calc_entity_xy_diff_and_check_lives(m);
                c = m->c; z = m->z; v = m->v;
            } while (!z);
            a = RAM(ent_counter_4df + x);
            tmp = RAM(ent_z + y);
            sum = (unsigned)a - tmp;
            v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
            c = (sum < 0x100);
            a = (uint8_t)sum;
            if (c) {
                a = RAM(ent_flags_4a3 + y);
                if ((uint8_t)(a & 0x20) == 0)
                    goto L_DED7;
                RAM(ent_z + y) = RAM(ent_counter_4df + x);
                a = 0xF0;
            }
            tmp = 0x08;
            sum = (unsigned)a + tmp + c;
            v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
            c = (sum > 0xFF);
            a = (uint8_t)sum;
            if (c)
                goto L_DED7;
            tmp = 0x10;
            sum = (unsigned)a + tmp + c;
            v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
            c = (sum > 0xFF);
            a = (uint8_t)sum;
        } while (!c);
        a = RAM(ent_flags_4a3 + y);
        if ((uint8_t)(a & 0x20) == 0) {
            RAM(ent_flags_4a3 + y) = 0x20;
            a = y;
            stk[sp++] = a;
            y = 0x01;
            z = (y == 0);
            n = (y >> 7) & 1;
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_handle_player_1_input_for_state(m);
            x = m->x; y = m->y; c = m->c; v = m->v;
            a = 0x85;
            z = (a == 0);
            n = (a >> 7) & 1;
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_9476(m);
            x = m->x; c = m->c; v = m->v;
            a = stk[--sp];
            y = a;
        }
L_DED7:
        a = 0x04;
        z = (a == 0);
        RAM(ent_speed + y) = a;
    } while (!z);
    m->a = a; m->x = x; m->y = y;
}

/* loc_dedf (bank 0 $DEDF-$DF32) */
void b0_handle_boss_hurt_timer_and_reset_dedf(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    uint8_t stk[16];
    int sp = 0;
    RAM(scroll_gate) = 0x1E;
    a = RAM(ent_timer_584 + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        stk[sp++] = a;
        if (!n) {
            tmp = 0x47;
            c = (a >= tmp);
            if (!c)
                goto L_DEF4;
            y = 0x06;
            z = (y == 0);
            n = (y >> 7) & 1;
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_handle_player_1_input_for_state(m);
            x = m->x; y = m->y; c = m->c; v = m->v;
        }
L_DEF4:
        a = RAM(ent_flags_4a3 + x);
        a |= 0x20;
        RAM(ent_flags_4a3 + x) = a;
        a = 0x02;
        RAM(ent_state_575 + x) = a;
        m->a = a; m->x = x; m->c = c; m->v = v;
        b0_set_entity_left_hit_flag_and_call_handler(m);
        c = m->c; v = m->v;
        a = 0x00;
        RAM(ent_timer_584 + x) = a;
        RAM(ent_speed + x) = a;
        RAM(ent_vel_y + x) = a;
        RAM(ent_flags_4b2 + x) = a;
        RAM(ent_field_548 + x) = a;
        a = stk[--sp];
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            jump_to(m, 0xDF51);
            return;
        }
    }
    a = RAM(ent_flags_4b2 + x);
    a &= 0x40;
    if (a != 0) {
        y = RAM(ent_state_575 + x);
        z = (y == 0);
        n = (y >> 7) & 1;
        if (!n)
            goto L_DF2E;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_9d54(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        m->x = x; m->c = c; m->v = v;
        b0_sub_8a22(m);
        c = m->c; v = m->v;
        a = 0x9A;
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            jump_to(m, 0xDF51);
            return;
        }
    }
L_DF2E:
    a = RAM(ent_field_548 + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_update_stage5_entity_state_and_flags(m);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_loc_df33(m);
}

/* loc_df33 (bank 0 $DF33-$DF40) */
void b0_shake_boss_x_and_clear_height_df33(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, z = m->z, n = m->n, v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_9d2c(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_a4f0(m);
    a = m->a; x = m->x;
    y = 0x02;
    m->a = a; m->x = x; m->y = y;
    b0_sub_dc6e(m);
    a = m->a;
    m->a = a; m->x = x; m->y = y;
    b0_sub_bf3b(m);
}

/* update_stage5_entity_state_and_flags (bank 0 $DF41-$DFCE) */
void b0_update_stage5_entity_state_and_flags(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, z = m->z, n = m->n, v = m->v, tmp;
    unsigned sum;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_9c4e(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = RAM(unknown_04fd + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_check_entity_x_alignment_and_set_flag(m);
        a = m->a; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_df61(m);
        x = m->x; y = m->y; v = m->v;
        a = 0x94;
        m->a = a; m->x = x;
        b0_clear_entity_flag_bit5_and_reset_fields(m);
    }
    a = RAM(unknown_04fd + x);
    tmp = 0x98;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_clear_entity_flag_and_calc_x_distance(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
    } else {
        a = RAM(ent_speed + x);
        tmp = 0x03;
        sum = (unsigned)a + tmp;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        if (c)
            goto L_DF79;
        RAM(ent_speed + x) = a;
    }
L_DF79:
    if ((RAM(ent_state_575 + x) & 0x80) != 0) {
        a = 0x03;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_step_entity_anim_script(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        m->x = x; m->c = c; m->v = v;
        b0_sub_8a22(m);
        c = m->c; v = m->v;
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_set_entity_speed_to_max(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        RAM(ent_height + x) = 0x00;
        a = RAM(ent_flags_4a3 + x);
        if ((a & 0x80) == 0)
            goto L_DFAB;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_increment_entity_collision_buffer(m);
        return;
    }
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_load_entity_speed_from_table_and_call_handler(m);
    x = m->x; y = m->y; v = m->v;
    m->x = x; m->v = v;
    b0_sub_8a22(m);
    v = m->v;
    if (RAM(ent_state_575 + x) != 0) {
        a = RAM(ent_flags_4a3 + x);
        a &= 0x20;
        if (a != 0)
            goto L_DFAB;
        RAM(ent_state_575 + x) = a;
    }
L_DFAB:
    a = RAM(ent_sprite_frame + x);
    if ((a & 0x80) == 0) {
        a |= 0x80;
        RAM(ent_sprite_frame + x) = a;
        a = RAM(ent_flags_4a3 + x);
        a ^= 0x40;
        RAM(ent_flags_4a3 + x) = a;
    }
    a = RAM(ent_sprite_frame + x);
    if (a != 0xA5) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(ent_flags_4a3 + x);
    a &= 0x20;
    if (a != 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    m->a = a; m->x = x; m->y = y; m->v = v;
    b0_init_stage5_entity_and_call_handlers(m);
    a = m->a; x = m->x; y = m->y;
    m->a = a; m->x = x; m->y = y;
}

/* loc_dfdf (bank 0 $DFDF-$E00E) */
void b0_update_stage3_mine_or_spark_dfdf(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = m->v, tmp;
    a = RAM(ent_sprite_frame + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        a = RAM(ent_flags_4a3 + x);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!n)
            goto L_IN_DFDF_DFDE;
        m->a = a; m->x = x; m->y = y;
        b0_clear_entity_collision_buffer(m);
        return;
    }
L_IN_DFDF_DFDE:
    a = RAM(level_load_step);
    tmp = 0x02;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xE03B);
        return;
    }
    a = RAM(tmp_c7);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xE03B);
        return;
    }
    RAM(ent_player_dir + x)++;
    a = RAM(ent_player_dir + x);
    tmp = 0x07;
    c = (a >= tmp);
    a = 0x76;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xE075);
        return;
    }
    y = RAM(ent_speed + x);
    if (((0x0F + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xE000 | ((0x0F + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xE00F + y));
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8f6d(m);
    x = m->x; v = m->v;
    y = RAM(ent_speed + x);
    if (((0x13 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xE000 | ((0x13 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xE013 + y));
    z = (a == 0);
    n = (a >> 7) & 1;
    c = 0;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8f17(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = 0x32;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xE075);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    jump_to(m, 0xE00F);
}

/* update_stage5_entity_speed_and_z (bank 0 $E017-$E077) */
void b0_update_stage5_entity_speed_and_z(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    do {
        m->x = x; m->c = c; m->v = v;
        b0_sub_8a22(m);
        c = m->c; v = m->v;
        if (RAM(tmp_c7) == 0) {
            a = 0xEE;
            z = (a == 0);
            n = (a >> 7) & 1;
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_sub_9468(m);
            a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_8793(m);
            a = m->a; x = m->x; y = m->y; c = m->c;
            tmp = 0x1F;
            sum = (unsigned)a + tmp + c;
            v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
            c = (sum > 0xFF);
            a = (uint8_t)sum;
            z = (a == 0);
            if (!z)
                goto L_E075;
        }
        RAM(ent_field_5a2 + x)++;
        a = RAM(ent_field_5a2 + x);
        tmp = 0x04;
        sum = (unsigned)a + tmp + c;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        a = (uint8_t)sum;
        a >>= 1;
        c = a & 1;
        a >>= 1;
        RAM(ent_speed + x) = a;
        a = 0xFC;
        if (a != 0)
            goto L_E075;
        m->x = x; m->v = v;
        b0_check_entity_movement_direction_and_speed_sign(m);
        v = m->v;
        a = 0x32;
        y = RAM(level_load_step);
        tmp = 0x08;
        c = (y >= tmp);
        z = (y == tmp);
    } while (z);
    tmp = 0x06;
    c = (y >= tmp);
    z = (y == tmp);
    if (!z) {
        tmp = 0x03;
        c = (y >= tmp);
        z = (y == tmp);
        if (!z)
            goto L_E057;
    }
    m->a = a; m->x = x; m->c = c; m->v = v;
    b0_sub_89ad(m);
    x = m->x; v = m->v;
    m->x = x; m->v = v;
    b0_sub_8a22(m);
    v = m->v;
    a = 0x26;
    y = a;
L_E057:
    tmp = 0x02;
    c = (y >= tmp);
    z = (y == tmp);
    if (z) {
        m->x = x; m->v = v;
        b0_sub_8a22(m);
        v = m->v;
        a = 0xC3;
        y = RAM(ent_speed + x);
        tmp = 0x04;
        c = (y >= tmp);
        z = (y == tmp);
        if (!z)
            goto L_E075;
        a = RAM(ent_z + x);
        a = (uint8_t)(a + 0x03);
        RAM(ent_z + x) = a;
        a = 0xCE;
        m->a = a; m->x = x; m->y = y;
        b0_sub_a702(m);
        return;
    }
L_E075:
    m->a = a; m->x = x;
    b0_sub_a702(m);
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_rotate_game_timer_and_call_subroutine(m);
}

/* rotate_game_timer_and_call_subroutine (bank 0 $E078-$E07E) */
void b0_rotate_game_timer_and_call_subroutine(M6 *m) {
    // XOR X register with the game timer
    uint8_t a = m->x ^ RAM(game_timer);
    
    // Rotate right through carry; the bit shifted out becomes the new carry flag
    uint8_t carry_out = a & 1;
    a = (a >> 1) | (m->c << 7);
    
    m->a = a;
    
    // If the shifted-out bit was 0, tail-call sub_e092
    if (carry_out == 0) {
        b0_sub_e092(m);
        return;
    }
}

/* check_stage3_entity_flag_and_call_handler (bank 0 $E085-$E091) */
void b0_check_stage3_entity_flag_and_call_handler(M6 *m) {
    // Save the entity's current flags before calling the subroutine.
    uint8_t saved_flags = RAM(ent_flags_4a3 + m->x);
    
    // Pass the current Y register as the argument to the subroutine.
    m->a = m->y;
    b0_e_e094(m);
    
    // Restore the saved flags into the accumulator and write them back.
    m->a = saved_flags;
    RAM(ent_flags_4a3 + m->x) = m->a;
}

/* update_stage5_entity_attack_id_and_state (bank 0 $E092-$E0F7) */
void b0_update_stage5_entity_attack_id_and_state(M6 *m)
{
    uint8_t a, x = m->x, y, c = 0, z = 0, v = m->v, tmp;
    RAM(tmp_97) = 0x08;
    y = 0x01;
    RAM(ent_field_0098) = y;
L_E09A:
    a = RAM(ent_field_3c2 + y);
    if (a != 0) {
        a = RAM(ent_state_575 + y);
        if (a != 0)
            goto L_E0E3;
        RAM(zp_cur_atk_id) = y;
        a = RAM(tmp_97);
        a >>= 1;
        y = a;
        a = bus_read(m, (uint16_t)(0xE139 + y));
        y = RAM(zp_cur_atk_id);
        z = (y == 0);
        m->a = a; m->x = x; m->y = y; m->z = z; m->v = v;
        b0_calc_entity_xy_diff_and_check_lives(m);
        a = m->a; z = m->z; v = m->v;
        if (!z)
            goto L_E0E3;
        a = RAM(level_load_step);
        if (a != 0x06) {
            if (a == 0x05)
                goto L_E0C2;
            if (a != 0x03)
                goto L_E0C9;
        }
L_E0C2:
        a = 0x10;
        z = (a == 0);
        m->a = a; m->x = x; m->y = y; m->z = z; m->v = v;
        b0_calc_entity_vertical_distance_and_call_handler(m);
        a = m->a; x = m->x; y = m->y; z = m->z; v = m->v;
        if (!z)
            goto L_E0E3;
L_E0C9:
        a = RAM(tmp_97);
        RAM(unknown_00d1) = a;
        if (a == 0x1C)
            goto L_E0E7;
        a = RAM(ent_sprite_frame + y);
        tmp = 0xA3;
        c = (a >= tmp);
        z = (a == tmp);
        if (!z) {
            tmp = 0x4E;
            c = (a >= tmp);
            z = (a == tmp);
            if (!z)
                goto L_E0DE;
        }
        RAM(unknown_00d1)++;
L_E0DE:
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_8aac(m);
        a = m->a; y = m->y; c = m->c; v = m->v;
        if (c)
            goto L_E0F6;
    }
L_E0E3:
    y--;
    if ((y & 0x80) == 0)
        goto L_E09A;
    m->a = a; m->x = x; m->y = y;
    return;
L_E0E7:
    a = RAM(ent_z + y);
    tmp = 0x44;
    c = (a >= tmp);
    if (c)
        goto L_E0E3;
    a = 0x1A;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_set_entity_state_and_toggle_level_load_step(m);
    return;
L_E0F6:
    a = 0x80;
    m->a = a; m->x = x; m->y = y; m->v = v;
    b0_loc_e0f8(m);
}

/* loc_e0f8 (bank 0 $E0F8-$E104) */
void b0_check_hazard_type_08_and_52a_bit7(M6 *m) {
    RAM(ent_field_0098) = m->a;
    m->a = RAM(tmp_97);
    
    uint8_t cmp_diff = m->a - 0x08;
    m->c = (m->a >= 0x08);
    m->z = (cmp_diff == 0);
    m->n = (cmp_diff & 0x80);
    
    if (!m->z) {
        b0_loc_e15e(m);
        return;
    }
    
    m->a = RAM(ent_player_action + m->y);
    m->z = (m->a == 0);
    m->n = (m->a & 0x80);
    
    if (!m->n) {
        b0_sub_e10d(m);
        return;
    }
    
    b0_code_e105(m);
    return;
}

/* loc_e105 (bank 0 $E105-$E10C) */
void b0_check_hazard_slot_matches_593(M6 *m)
{
    uint8_t a = m->a, x = m->x, c = 0, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    tmp = 0x81;
    sum = (unsigned)a - tmp;
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    tmp = RAM(ent_field_593 + x);
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (z) {
        m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_e0e3(m);
        return;
    }
    m->a = a; m->v = v;
    b0_set_entity_speed_and_call_handler(m);
}

/* set_entity_speed_and_call_handler (bank 0 $E10D-$E138) */
void b0_set_entity_speed_and_call_handler(M6 *m) {
    // Update entity flags based on movement direction
    RAM(ent_flags_4a3 + m->x) = RAM(ent_move_dir + m->x) >> 1;

    // Determine target value for X register based on entity type and load step
    if (RAM(ent_is_boss + m->y) != 0) {
        m->a = 0xA0;
        RAM(ent_speed + m->x) = m->a;
        m->x = 0xE6;
    } else if (RAM(level_load_step) == 0x08) {
        m->x = 0xF0;
    } else {
        m->x = 0xD7;
    }

    // Call helper routine
    m->a = 0x20;
    b0_sub_cbe6(m);

    // Set final state and call boss routine
    m->a = 0xB0;
    RAM(ent_field_4d0 + m->y) = m->a;
    b0_e_d5cd(m);
}

/* sub_e148 (bank 0 $E148-$E14A) */
void b0_jump_next_hazard_collision_e0e3(M6 *m) {
    // Direct jump to the routine at $E0E3
    b0_e_e0e3(m);
    return;
}

/* loc_e14b (bank 0 $E14B-$E15B) */
void b0_check_hazard_vel_y_and_z_overlap(M6 *m) {
    // lda ent_vel_y,x
    m->a = RAM(ent_vel_y + m->x);
    
    // adc #$02
    uint8_t add1 = 2 + m->c;
    m->a += add1;
    m->c = (m->a < add1);
    m->n = m->a & 0x80;
    m->z = (m->a == 0);
    
    // bpl $E17F
    if (!(m->a & 0x80)) {
        b0_sub_e17f(m);
        return;
    }
    
    // lda ent_z,y
    m->a = RAM(ent_z + m->y);
    
    // adc #$10
    uint8_t add2 = 16 + m->c;
    m->a += add2;
    m->c = (m->a < add2);
    m->n = m->a & 0x80;
    m->z = (m->a == 0);
    
    // cmp ent_z,x
    uint8_t cmp_val = RAM(ent_z + m->x);
    m->c = (m->a >= cmp_val);
    m->n = (m->a - cmp_val) & 0x80;
    m->z = (m->a == cmp_val);
    
    // bcc $E1AC
    if (m->a < cmp_val) {
        b0_e_e1ac(m);
        return;
    }
    
    // falls through to $E15C
    b0_code_e15c(m);
}

/* loc_e15e (bank 0 $E15E-$E175) */
void b0_dispatch_hazard_collision_by_type(M6 *m)
{
    uint8_t a = m->a, c = 0, z = 0, n = 0, tmp;
    tmp = 0x0C;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (z) {
        m->c = c; m->z = z; m->n = n;
        b0_e_e1d9(m);
        return;
    }
    tmp = 0x1A;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        m->c = c;
        b0_set_entity_state_and_toggle_level_load_step(m);
        return;
    }
    tmp = 0x10;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        m->c = c;
        b0_loc_e197(m);
        return;
    }
    tmp = 0x16;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        m->c = c;
        b0_sub_e17f(m);
        return;
    }
    tmp = 0x18;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        m->c = c;
        b0_loc_e14b(m);
        return;
    }
    tmp = 0x0E;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (!z) {
        m->c = c; m->z = z; m->n = n;
        b0_e_e1a2(m);
        return;
    }
    b0_loc_e176(m);
}

/* loc_e176 (bank 0 $E176-$E17E) */
void b0_check_hazard_vel_y_fc_skip_hit(M6 *m)
{
    uint8_t a, x = m->x, c = 0, z = 0, n = 0, tmp;
    a = RAM(ent_vel_y + x);
    tmp = 0xFC;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (z) {
        m->a = a; m->c = c; m->z = z; m->n = n;
        b0_e_e1a2(m);
        return;
    }
    if (!z) {
        m->a = a; m->c = c; m->z = z; m->n = n;
        b0_e_e189(m);
        return;
    }
    m->a = a; m->c = c;
    b0_sub_e17f(m);
}

/* sub_e17f (bank 0 $E17F-$E196) */
void b0_apply_hazard_hit_e1_to_player(M6 *m) {
    // Load entity state for the current X index
    m->a = RAM(ent_state_575 + m->x);

    // If the high bit is clear, initialize vertical velocity to 2
    if (!(m->a & 0x80)) {
        RAM(ent_vel_y + m->x) = 0x02;
    }

    // Store routine identifier in zero-page and call helper
    RAM(unknown_0080) = 0xE1;
    b0_sub_e1ef(m);

    // Restore routine identifier to X register and set accumulator
    m->x = RAM(unknown_0080);
    m->a = 0x20;

    // Tail jump to the next routine
    b0_sub_cbe6(m);
    return;
}

/* loc_e197 (bank 0 $E197-$E1B2) */
void b0_check_stomp_or_knockdown_hit_e197(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(unknown_0095);
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_eb47(m);
    c = m->c;
    x = 0xA5;
    a = 0xE0;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xE194);
        return;
    }
    a = RAM(ent_z + x);
    tmp = RAM(ent_z + y);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    c = (sum < 0x100);
    a = (uint8_t)sum;
    tmp = 0x04;
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (n) {
        m->a = a; m->x = x; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_sub_e148(m);
        return;
    }
    a = RAM(ent_hp + y);
    tmp = 0x10;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (c) {
        m->a = a; m->x = x; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xE189);
        return;
    }
    m->a = a; m->x = x;
    b0_loc_e1b3(m);
}

/* loc_e1b3 (bank 0 $E1B3-$E1DA) */
void b0_bounce_player_off_hazard_and_score_hit(M6 *m)
{
    uint8_t a, x = m->x, y = m->y;
    RAM(ent_facing_dir_5 + 10 + y) = 0x56;
    a = 0xFC;
    RAM(ent_vel_y + y) = a;
    RAM(ent_vel_y + x) = a;
    a = 0x00;
    RAM(ent_field_4d0 + y) = a;
    RAM(ent_field_4d0 + x) = a;
    RAM(unknown_04fd + y) = a;
    RAM(ent_speed + y) = a;
    RAM(ent_hp + y) = a;
    RAM(player_hit_cnt)++;
    a = 0xE0;
    RAM(ent_field_548 + y) = a;
    m->a = a;
}

/* set_entity_state_and_toggle_level_load_step (bank 0 $E1DB-$E1EE) */
void b0_set_entity_state_and_toggle_level_load_step(M6 *m) {
    // Store accumulator into entity state table at offset $05BF (ent_state_5bd + 2)
    RAM(ent_state_5bd + 2 + m->y) = m->a;
    
    // Initialize X register
    m->x = 0xDC;

    // Read level_load_step and toggle bit 3
    m->a = RAM(level_load_step);
    m->a ^= 0x08;
    
    // If the result is non-zero, call sub_e1ef and update X/A registers
    if (m->a != 0) {
        b0_sub_e1ef(m);
        m->x = 0xEB;
        m->a = 0x20;
    }
    
    // Call e_e194 (handles RAM/hardware effects, may modify a/x)
    b0_e_e194(m);
}

/* sub_e1ef (bank 0 $E1EF-$E1FB) */
void b0_set_player_knockback_dir_and_state_18(M6 *m) {
    // Pass the high bit of unknown_0095 to the helper routine
    m->a = RAM(unknown_0095) & 0x80;
    b0_e_eb47(m);

    // Set the state of the entity indexed by Y to 0x18
    RAM(ent_state_575 + m->y) = 0x18;
}

/* update_scroll_gate_and_entity_collision (bank 0 $E1FC-$E22A) */
void b0_update_scroll_gate_and_entity_collision(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    RAM(scroll_gate) = 0x1E;
    a = 0x00;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ent_height + x) = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_set_entity_speed_to_max(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_9c4e(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = RAM(game_timer);
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_update_entity_x_and_call_handlers(m);
    a = m->a; x = m->x; y = m->y; v = m->v;
    tmp = (uint8_t)(RAM(ent_field_5a2 + x) - 1);
    RAM(ent_field_5a2 + x) = tmp;
    z = (tmp == 0);
    if (!z) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(level_load_step);
    tmp = 0x02;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_increment_entity_collision_buffer(m);
        return;
    }
    m->a = a; m->x = x; m->c = c; m->v = v;
    b0_clear_entity_collision_buffer(m);
    a = m->a; x = m->x; c = m->c; v = m->v;
    y = RAM(unknown_00e5 + 5);
    if (y != 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_loc_9a5e(m);
        return;
    }
    RAM(unknown_00da)--;
    m->a = a; m->x = x; m->y = y;
    return;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_increment_entity_collision_buffer(m);
    return;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_loc_9a5e(m);
}

/* clear_entity_speed_bit_and_init_state (bank 0 $E22B-$E238) */
void b0_clear_entity_speed_bit_and_init_state(M6 *m) {
    // Set scroll gate to 0x1E and update A register for the callee
    m->a = 0x1E;
    RAM(scroll_gate) = m->a;

    // Call the helper routine
    b0_sub_e30e(m);

    // Shift the entity's speed right then left (clears the least significant bit)
    uint8_t *speed = &RAM(ent_speed + m->x);
    *speed >>= 1;
    *speed <<= 1;
}

/* sub_e239 (bank 0 $E239-$E23B) */
void b0_jump_stage7_boss_handler_d97e(M6 *m) {
    b0_loc_d97e(m);
    return;
}

/* loc_e23c (bank 0 $E23C-$E2FE) */
void b0_update_robo_manus_boss_ai_e23c(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(level_load_step);
    RAM(tmp_c7) = a;
    tmp = 0x06;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_e239(m);
        return;
    }
    a = RAM(ent_sprite_frame + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z) {
        bus_write(m, 0x2001, a);
        bus_write(m, 0x2000, a);
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_e26a(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = 0xAE;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_ecb6(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = 0x04;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xF860);
        return;
    }
    a = RAM(ent_counter_4df + x);
    tmp = 0xC0;
    c = (a >= tmp);
    if (!c) {
        if (a >= 0x10) {
            m->x = x; m->y = y;
            b0_reset_players_links_and_anim(m);
            x = m->x; y = m->y;
        }
        RAM(ent_state_575 + x) = 0x02;
        RAM(ent_flags_4a3 + x) = 0x20;
        a = 0x4E;
        m->a = a; m->x = x; m->y = y;
        b0_sub_a702(m);
        return;
    }
    a = RAM(ent_state_575 + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        a = 0xB1;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_sub_9468(m);
        a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_e22f(m);
        a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_a4e0(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_9c4e(m);
    x = m->x; y = m->y; v = m->v;
    if (RAM(unknown_04fd + x) != 0) {
        a = 0x03;
        m->a = a; m->x = x; m->y = y; m->v = v;
        b0_step_entity_anim_script(m);
        return;
    }
    a = RAM(ent_vel_y + x);
    tmp = 0x02;
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    n = (a >> 7) & 1;
    if (n) {
        a = RAM(ent_z + x);
        tmp = RAM(unknown_00a4);
        c = (a >= tmp);
        z = (a == tmp);
        if (z)
            goto L_E2AA;
        a = 0x0A;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_e094(m);
        x = m->x; c = m->c; v = m->v;
    }
L_E2AA:
    m->x = x; m->c = c; m->v = v;
    b0_clear_entity_flag_and_calc_x_distance(m);
    x = m->x; c = m->c; v = m->v;
    a = 0x4E;
    y = RAM(ent_height + x);
    if (y == 0) {
        if (RAM(ptr_a5 + 1) != 0) {
            a = y;
            RAM(ent_speed + x) = a;
            a = 0xFA;
            z = (a == 0);
            n = (a >> 7) & 1;
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_9461(m);
            x = m->x; y = m->y; v = m->v;
            a = RAM(ent_timer_584 + x);
            tmp = 0xB0;
            c = (a >= tmp);
            a = 0x90;
            if (c)
                a = 0x92;
            m->a = a; m->x = x; m->c = c;
            b0_clear_entity_flag_bit5_and_reset_fields(m);
            c = m->c;
        }
        m->x = x; m->c = c; m->v = v;
        b0_update_stage5_entity_facing_dir_and_x(m);
        c = m->c; v = m->v;
        if (!c) {
            a = 0x00;
            RAM(ent_field_5a2 + x) = a;
            m->a = a; m->c = c; m->v = v;
            b0_sub_8624(m);
            a = m->a; c = m->c; v = m->v;
            a &= 0x02;
            a |= 0x05;
            RAM(ent_vel_y + x) = a;
            a = 0xAD;
            m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
            b0_sub_9468(m);
            a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
            m->a = a; m->c = c; m->v = v;
            b0_sub_8624(m);
            a = m->a; c = m->c; v = m->v;
            a &= 0x80;
            RAM(ent_move_dir + x) = a;
            a = RAM(ent_timer_584 + x);
            z = (a == 0);
            n = (a >> 7) & 1;
            RAM(ent_speed + x) = a;
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_ec6e(m);
            y = m->y;
        }
        a = 0x4D;
    }
    RAM(ent_sprite_frame + x) = a;
    m->a = a; m->x = x; m->y = y;
}

/* update_stage5_entity_facing_dir_and_x (bank 0 $E2FF-$E30D) */
void b0_update_stage5_entity_facing_dir_and_x(M6 *m) {
    // Increment the facing direction for the current entity
    RAM(ent_facing_dir + m->x)++;

    // Load value from tmp_84 offset by x, XOR with 0xF0
    uint8_t val = RAM(tmp_84 + m->x) ^ 0xF0;

    // Logical shift right: bit 0 goes to carry, value shifts right
    m->c = val & 1;
    val >>= 1;

    // Add 0x10 plus the carry from the shift
    uint8_t sum = val + 0x10 + m->c;
    m->c = sum > 0xFF;
    val = sum;

    // Compare the result with the updated facing direction
    uint8_t facing = RAM(ent_facing_dir + m->x);
    m->c = val >= facing;
}

/* init_entity_state_and_call_input_handler (bank 0 $E30E-$E34B) */
void b0_init_entity_state_and_call_input_handler(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    uint8_t stk[16];
    int sp = 0;
    a = RAM(ent_state_575 + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0x9D54);
        return;
    }
    a = RAM(ent_timer_584 + x);
    tmp = 0xF0;
    c = (a >= tmp);
    if (c) {
        RAM(ent_speed + x) = 0x80;
        RAM(ent_vel_y + x) = 0x08;
        RAM(ent_field_5a2 + x) = 0xB0;
        a = 0x3D;
        RAM(ent_field_3c2 + x) = a;
        y = 0x02;
        z = (y == 0);
        n = (y >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_handle_player_1_input_for_state(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = stk[--sp];
        a = stk[--sp];
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_f593(m);
        return;
    }
    RAM(ent_state_575 + x) = 0x00;
    y = RAM(level_load_step);
    if (((0x4A + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xE300 | ((0x4A + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xE34A + y));
    tmp = RAM(ent_timer_584 + x);
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ent_timer_584 + x) = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    jump_to(m, 0x9D54);
}

/* init_stage5_entity_state_and_move (bank 0 $E354-$E372) */
void b0_init_stage5_entity_state_and_move(M6 *m) {
    // Set the title screen stage to 6
    m->a = 0x06;
    RAM(ent_title_screen_stage) = m->a;

    // Check the entity's current state
    m->a = RAM(ent_state + m->x);
    if (m->a == 0) {
        // Entity is inactive: compute initial move direction
        b0_sub_8624(m);
        RAM(ent_move_dir + m->x) = m->a;

        // Activate entity with state $80 and speed $10
        m->a = 0x80;
        RAM(ent_state + m->x) = m->a;
        m->a = 0x10;
        RAM(ent_speed + m->x) = m->a;
    }

    // Decrement the entity's state counter (unsigned wrap matches 6502 DEC)
    uint8_t state = RAM(ent_state + m->x);
    state--;
    RAM(ent_state + m->x) = state;

    // Continue to the next routine
    b0_sub_8f6a(m);
    return;
}

/* sub_e375 (bank 0 $E375-$E37A) */
void b0_play_music_track_and_restore_slot_x(M6 *m) {
    // Execute the subroutine at $8378
    b0_sub_8378(m);

    // Load the X register with player 1's input byte
    m->x = RAM(player_1_input);
}

/* loc_e37b (bank 0 $E37B-$E485) */
void b0_update_stage2_or_stage5_boss_ai_e37b(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    m->c = c;
    b0_unknown_f580(m);
    c = m->c;
    a = RAM(ent_stage_2_timer);
    a |= RAM(unknown_00cb);
    if (a != 0) {
        a = 0xE0;
        m->a = a; m->x = x; m->c = c; m->v = v;
        b0_set_ent_x_from_camera_plus_a(m);
        c = m->c; v = m->v;
        RAM(ent_move_dir + x) = 0x80;
        m->x = x; m->c = c; m->v = v;
        b0_sub_8a22(m);
        c = m->c; v = m->v;
        if (RAM(ent_sprite_frame + x) == 0) {
            a = 0x12;
            RAM(unknown_0039) = a;
            y = 0x03;
            x = 0x03;
            z = (x == 0);
            n = (x >> 7) & 1;
            m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
            far_call(m, y, x);
            y = m->y; c = m->c; v = m->v;
            x = RAM(player_1_input);
            RAM(ent_player_dir + x) = 0x30;
            a = 0x02;
            z = (a == 0);
            n = (a >> 7) & 1;
            RAM(ent_vel_y) = a;
            RAM(ent_state_04ba + 8) = a;
            if (!z)
                goto L_E3DB;
        }
        a = RAM(unknown_00cb);
        tmp = 0x05;
        c = (a >= tmp);
        if (!c) {
            RAM(tmp_c7)++;
            m->y = y;
            b0_get_entity_flag_from_game_timer_bit(m);
            y = m->y;
            a = RAM(ent_height + y);
            tmp = 0x08;
            c = (a >= tmp);
            if (!c) {
                a = 0x68;
                z = (a == 0);
                n = (a >> 7) & 1;
                m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
                b0_e_9472(m);
                x = m->x; y = m->y; c = m->c; v = m->v;
            }
            m->x = x; m->y = y; m->c = c; m->v = v;
            b0_reset_players_links_and_anim(m);
            x = m->x; y = m->y; c = m->c; v = m->v;
        }
        a = RAM(ent_height + x);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (z) {
            RAM(ent_vel_y + x) = 0x05;
            a = 0xFD;
            z = (a == 0);
            n = (a >> 7) & 1;
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_9461(m);
            a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
        }
L_E3DB:
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_8eab(m);
        a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_89ad(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = RAM(ent_vel_y + x);
        a ^= 0xFF;
        tmp = (uint8_t)((a << 1) | c);
        c = (a >> 7) & 1;
        a = tmp;
        if (c)
            goto L_E446;
        if (!c) {
            m->a = a; m->x = x; m->y = y; m->c = c;
            b0_sub_e4c5(m);
            return;
        }
    }
    tmp = (uint8_t)(RAM(tmp_c7) + 1);
    RAM(tmp_c7) = tmp;
    z = (tmp == 0);
    n = (tmp >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_9c5b(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    RAM(scroll_gate) = 0x1E;
    if (RAM(ent_player_action + x) == 0)
        goto L_E402;
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_937e(m);
    x = m->x; y = m->y; c = m->c;
L_E3FC:
    a = RAM(ent_field_000c);
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    m->a = a; m->x = x; m->y = y; m->c = c;
    b0_sub_e4c5(m);
    return;
L_E402:
    a = RAM(ent_state_575 + x);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (c) {
        m->a = a; m->x = x; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_sub_e4c5(m);
        a = m->a; c = m->c; z = m->z; n = m->n; v = m->v;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_e324(m);
        return;
    }
    if (RAM(ent_field_548 + x) != 0) {
        RAM(ent_player_dir + x) = 0x10;
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_process_entity_state_and_handle_death(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_update_entity_speed_and_call_hit_death(m);
        x = m->x; y = m->y; v = m->v;
        a = RAM(ent_flags_4b2 + x);
        a = (uint8_t)(a << 1);
        c = (a >> 7) & 1;
        a = (uint8_t)(a << 1);
        if (!c)
            goto L_E3FC;
        a = RAM(ent_height + x);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!z) {
            m->a = a; m->x = x; m->y = y; m->c = c;
            b0_sub_e4c5(m);
            return;
        }
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_e4be(m);
        return;
    }
    a = RAM(unknown_04fd + x);
    if (a != 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_load_entity_speed_from_table_and_call_handler(m);
        return;
    }
    if (RAM(ent_height + x) != 0)
        goto L_E484;
    tmp = (uint8_t)(RAM(ent_player_dir + x) - 1);
    RAM(ent_player_dir + x) = tmp;
    z = (tmp == 0);
    if (z)
        goto L_E44A;
    a = 0x01;
    tmp = RAM(ent_player_dir + x);
    c = (a >= tmp);
    if (!c) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        b0_sub_e4c5(m);
        return;
    }
L_E446:
    a = 0xA1;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_e4c9(m);
        return;
    }
L_E44A:
    m->x = x; m->v = v;
    b0_check_entity_x_alignment_and_set_flag(m);
    v = m->v;
    y = RAM(ptr_23_hi);
    a = RAM(ent_flags_4b2 + y);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    n = (a >> 7) & 1;
    if (!n) {
        a = RAM(ent_hp + x);
        tmp = 0x40;
        c = (a >= tmp);
        a = 0x03;
        if (!c)
            goto L_E460;
    }
    a = 0x01;
L_E460:
    a &= RAM(rng_state);
    y = a;
    a = bus_read(m, (uint16_t)(0xE4CC + y));
    RAM(ent_vel_y + x) = a;
    a = bus_read(m, (uint16_t)(0xE4D0 + y));
    RAM(ent_player_dir + x) = a;
    a = bus_read(m, (uint16_t)(0xE4D4 + y));
    RAM(ent_field_5a2 + x) = a;
    a = 0xE8;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_9476(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = 0x30;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_a739(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_a761(m);
    y = m->y; v = m->v;
    x = RAM(player_1_input);
L_E484:
    a = 0x01;
    m->a = a; m->x = x; m->y = y; m->v = v;
    b0_check_stage2_ship_entity_speed_and_call_handler(m);
}

/* check_stage2_ship_entity_speed_and_call_handler (bank 0 $E486-$E4A8) */
void b0_check_stage2_ship_entity_speed_and_call_handler(M6 *m) {
    // Save the incoming A register value into the entity's temporary storage
    RAM(tmp_b2 + m->x) = m->a;

    // Compare facing direction with 0x25
    m->a = RAM(ent_facing_dir + m->x);
    m->c = (m->a >= 0x25);
    if (m->a == 0x25) {
        m->a = 0x60;
        b0_sub_f0e7(m);

        // Compare unknown state with 0x1C
        m->a = RAM(unknown_0476 + m->x);
        m->c = (m->a >= 0x1C);
        if (m->a < 0x1C) {
            // Check if vertical velocity is negative
            m->a = RAM(ent_vel_y + m->x);
            if (m->a & 0x80) {
                m->a = 0x0A;
                b0_e_e094(m);
            }
        }
    }

    // Carry flag is set from the last CMP executed
    b0_sub_8f6a(m);
    b0_loc_e4a9(m);
    return;
}

/* update_stage2_ship_entity_logic (bank 0 $E4A9-$E4C4) */
void b0_update_stage2_ship_entity_logic(M6 *m) {
    // Run initial setup routines
    b0_sub_a8a0(m);
    b0_sub_8ea3(m);
    b0_sub_89ad(m);

    // Load A=$A1 and check the entity index table
    m->a = 0xA1;
    m->y = RAM(unknown_0476 + m->x);
    if (m->y != 0) {
        b0_e_e4c9(m);
        return;
    }

    // Proceed with stage title initialization
    m->a = 0x30;
    b0_e_a739(m);
    b0_e_9d54(m);
    b0_sub_945f(m);

    // Clear carry and tail-jump to the next handler
    m->c = 0;
    b0_sub_e4c5(m);
    return;
}

/* sub_e4c5 (bank 0 $E4C5-$E4CB) */
void b0_set_entity_frame_9f_plus_carry(M6 *m) {
    // Prepare value $9F (or $A0 if carry is set) for the next stage
    m->a = 0x9F + m->c;
    
    // Tail jump to the handler at $A702
    b0_sub_a702(m);
    return;
}

/* update_stage2_ship_entity_state_and_flags (bank 0 $E4E1-$E521) */
void b0_update_stage2_ship_entity_state_and_flags(M6 *m) {
    uint8_t orig_y = m->y;
    RAM(zp_temp_1b) = orig_y;
    b0_sub_efad(m);
    
    // Fetch index from table and value from ROM
    uint8_t idx = RAM(unknown_05f0 + orig_y);
    uint8_t val_a = bus_read(m, 0xE4D8 + idx);
    
    // Apply fetched value to player 1's flags
    uint8_t p1 = RAM(player_1_input);
    RAM(ent_flags_4a3 + p1) = val_a;
    
    // Restore Y, read from table, and update Y
    m->y = RAM(unknown_03b6 + orig_y);
    val_a = bus_read(m, 0xE4EB + m->y);
    if (m->y >= 0x5B) {
        val_a = 0x9C;
    }
    RAM(unknown_03d1 + p1) = val_a;
    uint8_t saved_a = val_a;
    
    // Check player state to decide control flow
    m->x = orig_y;
    uint8_t player_state = RAM(ent_player_state + m->x);
    if (player_state == 0) {
        m->a = saved_a;
        return;
    }
    
    // Determine value for unknown_03b6 update
    val_a = 0x98;
    if (m->y != 0x5B) {
        val_a = bus_read(m, 0xE4F5 + m->y);
    }
    RAM(unknown_03b6 + m->x) = val_a;
    
    // Update X and conditionally clear unknown_03d1
    m->x = p1;
    val_a ^= 0x97;
    if (val_a == 0) {
        RAM(unknown_03d1 + m->x) = 0;
    }
    
    m->a = saved_a;
}

/* update_stage2_ship_entity_offsets (bank 0 $E538-$E568) */
void b0_update_stage2_ship_entity_offsets(M6 *m) {
    // Save the original accumulator value and set Y index to 1
    RAM(unknown_00d1) = m->a;
    m->y = 1;

    // Prepare accumulator and flags for the first subroutine
    m->a = 3;
    m->c = 0;
    m->z = 0;
    m->n = 0;
    b0_e_8b63(m);
    if (m->n) return;

    // Check if any of the entity's state fields are already active
    uint8_t active_state = RAM(unknown_04fd + m->y)
                         | RAM(ent_field_548 + m->y)
                         | RAM(unknown_0539 + m->y)
                         | RAM(ent_player_action + m->y)
                         | RAM(unknown_0476 + m->x)
                         | RAM(ent_state_575 + m->x);
    if (active_state != 0) return;

    // Calculate first offset value with 8-bit wraparound
    uint16_t sum1 = m->x + 0x41;
    RAM(unknown_0539 + m->y) = (uint8_t)sum1;

    // Calculate second offset value, including carry from the first addition
    uint16_t sum2 = m->y + 0x41 + (sum1 > 0xFF);
    m->c = (sum2 > 0xFF);
    RAM(ent_player_action + m->x) = (uint8_t)sum2;

    // Pass the updated state to the final subroutine
    b0_e_9d54(m);
}

/* sub_e569 (bank 0 $E569-$E575) */
void b0_launch_detached_boss_part_left(M6 *m) {
    m->a = 0x80;
    RAM(ent_move_dir + m->x) = m->a;
    m->a = 0xD0;
    b0_e_8f6d(m);
    b0_e_e5e7(m);
}

/* loc_e576 (bank 0 $E576-$E5B7) */
void b0_sync_attached_boss_part_with_parent(M6 *m)
{
    uint8_t a = m->a, x = m->x, y, c = m->c, z = 0, n = 0, v = m->v;
    a &= 0x1F;
    y = a;
    y--;
    RAM(ent_move_dir + x) = RAM(ent_move_dir + y);
    a = RAM(ent_state_575 + y);
    if ((a & 0x80) != 0) {
        a = RAM(ent_stage_2_timer + 13);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
            b0_sub_e569(m);
            return;
        }
        if (!n) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_8eab(m);
            x = m->x; y = m->y;
        }
        m->x = x;
        b0_calc_entity_z_offset_and_clear_if_low(m);
        a = 0x9E;
        m->a = a; m->x = x; m->y = y;
        b0_sub_a702(m);
        return;
    }
    m->a = a; m->x = x; m->y = y;
    b0_update_stage2_ship_entity_state_and_flags(m);
    a = m->a; x = m->x;
    if (a == 0x9C) {
        a = 0x02;
        a &= RAM(ent_field_000c);
        if (RAM(ent_title_screen_stage) == 0)
            a >>= 1;
        y = RAM(zp_temp_1b);
        a = (uint8_t)(a + RAM(ent_height + y));
        RAM(ent_height + y) = a;
    }
    y = RAM(zp_temp_1b);
    a = RAM(ent_state_575 + y);
    RAM(ent_state_575 + x) = a;
    m->a = a; m->x = x; m->y = y;
}

/* loc_e5b8 (bank 0 $E5B8-$E5BA) */
void b0_jump_sync_attached_boss_part_e576(M6 *m) {
    // Tail jump to the entity movement/state update routine
    b0_loc_e576(m);
    return;
}

/* update_stage2_ship_entity_state_and_call_handler (bank 0 $E5BB-$E5FC) */
void b0_update_stage2_ship_entity_state_and_call_handler(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = m->v, tmp;
    a = RAM(ent_state_575 + x);
    tmp = 0xA1;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (z)
        goto L_E5DF;
    a = RAM(ent_player_action + x);
    tmp = 0x40;
    c = (a >= tmp);
    if (c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_loc_e5b8(m);
        return;
    }
    a = RAM(tmp_c7);
    if (a == 0x02)
        goto L_E5D9;
    a = 0x03;
    m->a = a; m->x = x; m->y = y; m->v = v;
    b0_update_stage2_ship_entity_offsets(m);
    x = m->x; y = m->y;
L_E5D4:
    a = 0x9A;
    m->a = a; m->x = x; m->y = y;
    b0_sub_a702(m);
    return;
L_E5D9:
    a = 0x80;
    RAM(ent_move_dir + x) = a;
    c = a & 1;
    a >>= 1;
    z = (a == 0);
    n = (a >> 7) & 1;
L_E5DF:
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8f6d(m);
    x = m->x; y = m->y; v = m->v;
    a = RAM(ent_flags_4a3 + x);
    if ((a & 0x80) != 0) {
        m->a = a; m->x = x; m->y = y;
        b0_clear_entity_collision_buffer(m);
        return;
    }
    m->x = x; m->y = y; m->v = v;
    b0_update_stage2_timer_and_x_frac(m);
    x = m->x; y = m->y; v = m->v;
    m->x = x; m->y = y; m->v = v;
    b0_check_stage2_ship_entity_flag_and_call_handler(m);
    x = m->x; y = m->y;
    m->x = x;
    b0_calc_entity_z_offset_and_clear_if_low(m);
    a = RAM(game_timer);
    if ((uint8_t)(a & 0x04) == 0)
        goto L_E5D4;
    a = 0x9D;
    if (a != 0) {
        m->a = a; m->x = x; m->y = y;
        b0_sub_a702(m);
        return;
    }
    m->a = a; m->x = x; m->y = y;
    b0_clear_entity_collision_buffer(m);
}

/* sub_e617 (bank 0 $E617-$E62D) */
void b0_animate_rising_explosion_smoke_e617(M6 *m)
{
    uint8_t x = m->x;

    /* Advance the entity's state and z-counter. */
    uint8_t state = (uint8_t)(RAM(ent_state + x) + 1);
    RAM(ent_state + x) = state;
    RAM(ent_z + x) = (uint8_t)(RAM(ent_z + x) + 1);

    /* LSR A: index is state >> 1, carry would be the old low bit. */
    uint8_t idx = (uint8_t)(state >> 1);
    m->y = idx;

    /* LDA $E5FD,Y, including the 6502 page-crossing read if Y crosses. */
    uint16_t addr = (uint16_t)0xE5FD + idx;
    if ((addr ^ 0xE5FD) & 0x100) {
        (void)bus_read(m, (uint16_t)(addr ^ 0x100));
    }

    uint8_t value = bus_read(m, addr);
    m->a = value;
    RAM(unknown_03d1 + x) = value;

    /* BNE: non-zero table entry ends here. Zero tails into sub_ee43. */
    if (value == 0) {
        /*
         * sub_ee43 clears 0x21 entries starting at player_1_input,
         * stepping by 0x0F.  It leaves Y at the 33rd offset:
         * player_1_input + 32 * 0x0F = player_1_input + 0xE0.
         */
        uint8_t input = RAM(player_1_input);
        b0_sub_ee43(m);
        m->y = (uint8_t)(input + 0xE0);
    }
}

/* update_ent_z_threshold (bank 0 $E62E-$E638) */
void b0_update_ent_z_threshold(M6 *m) {
    uint8_t a = RAM(ent_z + m->x);
    uint8_t c = m->c;
    uint8_t c1 = a & 1;
    a = (a >> 1) | (c << 7);
    a = (a >> 1) | (c1 << 7);
    a &= 0x80;
    m->a = a;
    RAM(ent_field_557 + m->x) = a;
}

/* sub_e639 (bank 0 $E639-$E691) */
void b0_update_1up_or_bonus_pickup_float_e639(M6 *m)
{
    b0_increment_entity_collision_buffer(m);
}

/* update_stage3_shaft_entity_state_and_flags (bank 0 $E692-$E721) */
void b0_update_stage3_shaft_entity_state_and_flags(M6 *m) {
    if (RAM(ent_state_575 + m->x) & 0x80) {
        b0_e_e62a(m);
        return;
    }

    if (RAM(level_load_step) == 0x08) {
        goto LE6C5;
    }

    RAM(ent_flags_4a3 + m->x) = 0x00;
    if (RAM(ent_field_50c + m->x) == 0) {
        goto LE6C5;
    }
    RAM(ent_flags_4a3 + m->x) = 0x28;

    if (RAM(ent_y + m->x) >= 0x9E) {
        RAM(ent_y + m->x)--;
    }
    RAM(ent_x + m->x)--;

    b0_e_8eab(m);
    b0_sub_f4ad(m);
    b0_e_d007(m);
    goto LE6C8;

LE6C5:
    b0_e_cfc7(m);

LE6C8:
    RAM(tmp_b2 + m->x) = 0x01;
    b0_e_9c4e(m);
    RAM(ent_state + m->x)--;
    if (RAM(ent_state + m->x) == 0) {
        goto LE6F3;
    }

    if (RAM(ent_pos_depth + m->x) >= 0xE0) {
        goto LE6F3;
    }

    m->a = 0x10;
    b0_e_cf86(m);
    m->a = RAM(ent_state + m->x);
    if (m->a >= 0x40) {
        return;
    }

    m->a = RAM(game_timer) & 0x03;
    m->a |= RAM(ent_flags_4a3 + m->x);
    RAM(ent_flags_4a3 + m->x) = m->a;
    return;

LE6F3:
    m->a = 0x81;
    b0_sub_9468(m);

    m->a = 0x0A;
    m->y = 0x0E;
    b0_sub_e724(m);

    RAM(ent_field_3c2 + m->x) = 0x37;

    m->a = RAM(ent_flags_4a3 + m->x) & 0x20;
    RAM(ent_flags_4a3 + m->x) = m->a;
    if (m->a == 0) {
        goto LE710;
    }
    m->a = 0x16;

LE710:
    RAM(ent_state + m->x) = m->a;
    b0_sub_fdc3(m);

    m->y = RAM(player_1_input);
    b0_sub_efad(m);

    m->y = m->x;
    m->a = 0x40;
    b0_e_8d3e(m);
    return;
}

/* sub_e724 (bank 0 $E724-$E7B9) */
void b0_check_thrown_weapon_entity_hits(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = m->v, tmp;
    RAM(ent_stage_2_timer + 8) = a;
    do {
        a = RAM(ent_field_3c2 + y);
        if (a != 0) {
            a = RAM(ent_state_575 + y);
            if (a != 0)
                goto L_E778;
            tmp = RAM(player_1_input);
            c = (y >= tmp);
            z = (y == tmp);
            if (z)
                goto L_E778;
            a = RAM(ent_flags_4a3 + x);
            if ((uint8_t)(a & 0x20) != 0) {
                RAM(zp_cur_atk_id) = x;
                a = RAM(level_load_step);
                if (a == 0x05)
                    goto L_E7AE;
                a = RAM(ent_field_3c2 + y);
                tmp = 0x40;
                c = (a >= tmp);
                z = (a == tmp);
                if (!z)
                    goto L_E778;
                if (z)
                    goto L_E757;
            }
            x = RAM(ent_field_3c2 + y);
            a = bus_read(m, (uint16_t)(0x9BE0 + x));
            tmp = (uint8_t)((a >> 1) | (c << 7));
            c = a & 1;
            a = tmp;
            x = RAM(player_1_input);
            if (!c)
                goto L_E778;
L_E757:
            a = 0x10;
            z = (a == 0);
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->v = v;
            b0_calc_entity_vertical_distance_and_call_handler(m);
            a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; v = m->v;
            if (!z)
                goto L_E778;
            a = 0x18;
            z = (a == 0);
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->v = v;
            b0_calc_entity_z_diff_and_set_sign(m);
            a = m->a; c = m->c; z = m->z; v = m->v;
            if (!z)
                goto L_E778;
            a = 0x20;
            z = (a == 0);
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->v = v;
            b0_calc_entity_xy_diff_and_check_lives(m);
            a = m->a; c = m->c; z = m->z; v = m->v;
            if (!z)
                goto L_E778;
            a = RAM(unknown_0095);
            a ^= 0x80;
            a &= 0x80;
            z = (a == 0);
            n = (a >> 7) & 1;
            RAM(ent_move_dir + y) = a;
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_e783(m);
            a = m->a; x = m->x; y = m->y; v = m->v;
        }
L_E778:
        y--;
    } while ((y & 0x80) == 0);
    m->a = a; m->x = x; m->y = y;
    return;
L_E77C:
    a = y;
    x = a;
    a = 0x89;
    m->a = a; m->x = x; m->y = y; m->v = v;
    b0_load_player_action_data_and_decrement_timer(m);
    return;
L_E7AE:
    y = RAM(ent_field_593 + x);
    tmp = 0x02;
    c = (y >= tmp);
    if (c)
        goto L_E77C;
    a = 0x06;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_d555(m);
}

/* loc_e7ba (bank 0 $E7BA-$E7D5) */
void b0_check_stage6_red_hall_hazard_spawn(M6 *m) {
    m->a = RAM(ent_pos_x + m->x);
    m->c = (m->a >= 0xE0);
    m->z = (m->a == 0xE0);
    m->n = m->a & 0x80;
    if (m->c) {
        m->a = RAM(ent_flags_4a3 + m->x);
        uint8_t old_a = m->a;
        m->a = (m->a << 1) | m->c;
        m->c = (old_a >> 7) & 1;
        m->z = (m->a == 0);
        m->n = m->a & 0x80;
        m->v = 0;
        if (m->c) {
            b0_code_e82b(m);
            return;
        }
    }

    m->a = RAM(ent_state_575 + m->x);
    m->n = m->a & 0x80;
    m->z = (m->a == 0);
    if (!m->n) {
        b0_e_e809(m);
        return;
    }

    m->a = 0x01;
    m->z = 0;
    m->n = 0;
    RAM(ent_state_575 + m->x) = m->a;
    b0_sub_fdc3(m);
    if (m->z) {
        b0_sub_e7e1(m);
        return;
    }

    b0_code_e7d6(m);
}

/* loc_e7d6 (bank 0 $E7D6-$E7E0) */
void b0_reset_stage6_hazard_state_and_hp_08(M6 *m)
{
    uint8_t a, x, tmp;
    x = RAM(player_1_input);
    tmp = RAM(ent_state_575 + x);
    tmp >>= 1;
    RAM(ent_state_575 + x) = tmp;
    a = 0x08;
    RAM(ent_hp + x) = a;
    m->a = a; m->x = x;
}

/* init_stage6_red_hall_entity_state_and_flags (bank 0 $E7E1-$E82A) */
void b0_init_stage6_red_hall_entity_state_and_flags(M6 *m) {
    m->y = RAM(player_1_input);
    b0_sub_efad(m);
    
    uint8_t tmp = RAM(ent_x + m->x);
    m->c = tmp & 1;
    tmp >>= 1;
    RAM(ent_x + m->x) = tmp;
    m->n = tmp & 0x80;
    m->z = (tmp == 0);
    
    m->c = tmp & 0x80;
    tmp <<= 1;
    RAM(ent_x + m->x) = tmp;
    m->n = tmp & 0x80;
    m->z = (tmp == 0);
    
    m->a = 0x02;
    RAM(ent_vel_y + m->x) = m->a;
    
    m->a = 0xA8;
    RAM(ent_z + m->x) = m->a;
    
    m->a = 0x50;
    RAM(ent_field_3c2 + m->x) = m->a;
    
    m->a = RAM(tmp_84 + m->y);
    RAM(tmp_84 + m->x) = m->a;
    
    m->a = 0x9C;
    b0_e_9476(m);
    
    b0_sub_db09(m);
    
    m->a = RAM(ent_state + m->x);
    m->a = (m->a + 0x02 + m->c) & 0xFF;
    RAM(ent_state + m->x) = m->a;
    RAM(ent_move_dir + m->x) = m->a;
    
    m->a = 0x10;
    b0_e_8f6d(m);
    
    m->a = 0xE8;
    RAM(ent_y + m->x) = m->a;
    
    m->a = RAM(ent_state_575 + m->x);
    if (m->a != 0) {
        b0_sub_a702(m);
        return;
    }
    
    b0_sub_dc11(m);
    m->a = 0x7E;
    
    b0_sub_a702(m);
    return;
}

/* update_entity_x_and_call_handlers (bank 0 $E842-$E866) */
void b0_update_entity_x_and_call_handlers(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    a &= 0x03;
    z = (a == 0);
    if (!z) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    m->a = a; m->x = x; m->c = c; m->z = z;
    b0_scan_entity_flags_and_set_x_threshold_result(m);
    a = m->a; x = m->x; c = m->c; z = m->z;
    if (!z) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    y = RAM(player_1_input);
    m->x = x; m->y = y;
    b0_swap_entity_fields_between_players(m);
    a = RAM(rng_state);
    a &= 0x1F;
    tmp = 0x10;
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    c = (sum < 0x100);
    a = (uint8_t)sum;
    tmp = RAM(ent_x + y);
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ent_x + x) = a;
    m->a = a; m->c = c; m->v = v;
    b0_sub_8624(m);
    a = m->a; c = m->c; v = m->v;
    RAM(zp_temp_91) = a;
    a &= 0x1F;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_d5af(m);
    a = m->a; x = m->x; y = m->y;
    m->a = a; m->x = x; m->y = y;
}

/* sub_e877 (bank 0 $E877-$E879) */
void b0_jump_dark_queen_action_check_e920(M6 *m) {
    // Tail jump to loc_e920
    b0_loc_e920(m);
    return;
}

/* update_stage6_red_hall_entity_y_and_timer (bank 0 $E87A-$E8FF) */
void b0_update_stage6_red_hall_entity_y_and_timer(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    m->x = x; m->y = y; m->v = v;
    b0_sub_a5b0(m);
    y = m->y; v = m->v;
    m->x = x;
    b0_loc_d975(m);
    a = RAM(camera_x_hi);
    tmp = 0x02;
    c = (a >= tmp);
    z = (a == tmp);
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_e877(m);
        return;
    }
    a = 0x14;
    tmp = RAM(camera_x_lo);
    c = (a >= tmp);
    if (c) {
        RAM(tmp_c7) = 0x40;
        m->y = y;
        b0_get_entity_flag_from_game_timer_bit(m);
        y = m->y;
        a = y;
        x = a;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_f4c0(m);
        a = m->a; y = m->y; c = m->c; v = m->v;
        x = RAM(player_1_input);
        if (x != 0) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
            b0_sub_e877(m);
            return;
        }
    }
    RAM(scroll_gate) = 0x1E;
    a = RAM(ent_field_548 + x);
    if (a == 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_e877(m);
        return;
    }
    tmp = (uint8_t)(RAM(ent_field_548 + x) + 1);
    RAM(ent_field_548 + x) = tmp;
    z = (tmp == 0);
    n = (tmp >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_9d1a(m);
    x = m->x; v = m->v;
    y = RAM(ent_timer_584 + x);
    tmp = 0xF0;
    c = (y >= tmp);
    if (c) {
        a = RAM(ent_field_548 + x);
        if (a == 0x93) {
            m->a = a; m->x = x; m->y = y;
            b0_clear_entity_collision_buffer(m);
            return;
        }
        a = RAM(ent_state_575 + x);
        tmp = 0x05;
        c = (a >= tmp);
        z = (a == tmp);
        if (!z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
            b0_update_entity_x_and_call_handlers(m);
            a = m->a; y = m->y; c = m->c; v = m->v;
        }
        m->a = a; m->y = y; m->c = c; m->v = v;
        b0_sub_f593(m);
        a = m->a; c = m->c; v = m->v;
        x = 0x0F;
        y = 0x01;
        z = (y == 0);
        n = (y >> 7) & 1;
        m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
        far_call(m, y, x);
        return;
        m->a = a; m->x = x; m->y = y;
        b0_clear_entity_collision_buffer(m);
        return;
    }
    a = 0x89;
    m->a = a; m->x = x;
    b0_sub_a702(m);
    a = 0xE0;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_9d79(m);
    c = m->c;
    a = 0x98;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_sub_a4e2(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_9c4e(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = RAM(ent_height + x);
    if (a != 0) {
        m->a = a; m->x = x; m->y = y;
        b0_sub_e91f(m);
        return;
    }
    a = RAM(ent_state_575 + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        a = RAM(ent_timer_584 + x);
        z = (a == 0);
        n = (a >> 7) & 1;
        tmp = 0xF0;
        c = (a >= tmp); z = (a == tmp); n = (((uint8_t)(a - tmp)) >> 7) & 1;
        if (c) {
            a = 0x80;
            z = (a == 0);
            n = (a >> 7) & 1;
            RAM(ent_speed + x) = a;
            a = 0x08;
            z = (a == 0);
            n = (a >> 7) & 1;
            RAM(ent_vel_y + x) = a;
            a = 0xB0;
            z = (a == 0);
            n = (a >> 7) & 1;
            RAM(ent_field_5a2 + x) = a;
            a = 0x3D;
            z = (a == 0);
            n = (a >> 7) & 1;
            RAM(ent_field_3c2 + x) = a;
            y = 0x02;
            z = (y == 0);
            n = (y >> 7) & 1;
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_handle_player_1_input_for_state(m);
            a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
            m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
            b0_sub_f593(m);
            return;
        }
        a = 0x00;
        z = (a == 0);
        n = (a >> 7) & 1;
        RAM(ent_state_575 + x) = a;
        y = RAM(level_load_step);
        z = (y == 0);
        n = (y >> 7) & 1;
        if (((0x4A + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xE300 | ((0x4A + y) & 0xFF)));
        a = bus_read(m, (uint16_t)(0xE34A + y));
        z = (a == 0);
        n = (a >> 7) & 1;
        c = 0;
        tmp = RAM(ent_timer_584 + x); sum = (unsigned)a + tmp + c;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0; c = (sum > 0xFF); a = (uint8_t)sum;
        z = (a == 0);
        n = (a >> 7) & 1;
        RAM(ent_timer_584 + x) = a;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_9d54(m);
    x = m->x; y = m->y; v = m->v;
    a = RAM(ent_timer_584 + x);
    if (a != 0x50) {
        if (a == 0xA0)
            goto L_E8F9;
        tmp = 0xE8;
        c = (a >= tmp);
        z = (a == tmp);
        if (!z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
            b0_loc_e906(m);
            return;
        }
    }
L_E8F9:
    RAM(ent_y + x) = 0xE8;
    a = 0x51;
    m->a = a; m->x = x; m->y = y;
    b0_decrement_entity_state_bit_and_call_handler(m);
}

/* decrement_entity_state_bit_and_call_handler (bank 0 $E900-$E905) */
void b0_decrement_entity_state_bit_and_call_handler(M6 *m) {
    // Shift the entity's state byte right by one bit (LSR).
    uint8_t idx = m->x;
    uint8_t state = RAM(ent_state_575 + idx);
    RAM(ent_state_575 + idx) = state >> 1;

    // Tail call to sub_d266
    b0_sub_d266(m);
    return;
}

/* loc_e906 (bank 0 $E906-$E90C) */
void b0_check_dark_queen_random_teleport(M6 *m) {
    b0_sub_8624(m);
    m->a &= 0x24;
    m->z = (m->a == 0);
    m->n = (m->a & 0x80);
    m->v = 0;
    if (!m->z) {
        b0_sub_e91f(m);
        return;
    }
    b0_code_e90d(m);
    return;
}

/* loc_e90d (bank 0 $E90D-$E91E) */
void b0_start_dark_queen_teleport_charge(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v;
    a = 0x02;
    RAM(ent_state_575 + x) = a;
    RAM(ent_vel_y + x) = a;
    RAM(ent_field_50c + x) = 0x78;
    a = 0xD0;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_f595(m);
    a = m->a; x = m->x; y = m->y;
    m->a = a; m->x = x; m->y = y;
    b0_sub_e91f(m);
}

/* sub_e91f (bank 0 $E91F-$E91F) */
void b0_dark_queen_teleport_noop_rts(M6 *m) {
    return;
}

/* loc_e920 (bank 0 $E920-$E928) */
void b0_check_dark_queen_script_51_active(M6 *m) {
    uint8_t val = RAM(unknown_04fd + m->x);
    m->a = val;
    m->z = (val == 0);
    m->n = (val & 0x80) ? 1 : 0;
    
    if (m->z) {
        b0_e_e987(m);
        return;
    }
    
    m->a ^= 0x51;
    m->z = (m->a == 0);
    m->n = (m->a & 0x80) ? 1 : 0;
    
    if (!m->z) {
        b0_sub_e97b(m);
        return;
    }
    
    b0_code_e929(m);
}

/* loc_e929 (bank 0 $E929-$E97A) */
void b0_update_dark_queen_whirlwind_attack(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = m->v, tmp;
    tmp = (uint8_t)(RAM(ent_field_50c + x) + 1);
    RAM(ent_field_50c + x) = tmp;
    z = (tmp == 0);
    if (z) {
        m->a = a; m->x = x; m->y = y;
        b0_decrement_entity_state_bit_and_call_handler(m);
        return;
    }
    a = 0x01;
    RAM(ent_state_575 + x) = a;
    a = (uint8_t)(a << 1);
    RAM(ent_vel_y + x) = a;
    a = 0x7D;
    m->a = a; m->x = x;
    b0_sub_a702(m);
    a = RAM(ent_field_50c + x);
    tmp = 0x60;
    c = (a >= tmp);
    if (!c) {
        tmp = 0x20;
        c = (a >= tmp);
        if (!c) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
            b0_update_entity_x_and_call_handlers(m);
            x = m->x; y = m->y; c = m->c; v = m->v;
        }
        a = 0xF2;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_ecb6(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = RAM(game_timer);
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_code_dc6c(m);
        return;
    }
    a = 0x08;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ent_speed + x) = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_9c5b(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    if (c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_sub_c7e7(m);
        a = m->a; c = m->c; v = m->v;
        x = RAM(player_1_input);
        y = 0x06;
        z = (y == 0);
        n = (y >> 7) & 1;
        RAM(unknown_00c8) = y;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_9c53(m);
        x = m->x; y = m->y; c = m->c; z = m->z; v = m->v;
        if (!z)
            y = 0xFA;
        RAM(stage_3_counter) = y;
    }
    m->x = x; m->c = c; m->v = v;
    b0_sub_8a22(m);
    c = m->c; v = m->v;
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_check_entity_movement_direction_and_speed_sign(m);
    y = m->y; c = m->c; v = m->v;
    a = 0x16;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_e094(m);
}

/* sub_e97b (bank 0 $E97B-$E980) */
void b0_clamp_dark_queen_x_and_run_a473(M6 *m) {
    b0_e_9c4e(m);
    b0_sub_a473(m);
}

/* sub_e981 (bank 0 $E981-$EA16) */
void b0_update_dark_queen_teleport_and_reappear(M6 *m)
{
    b0_sub_ea2c(m);
}

/* loc_ea17 (bank 0 $EA17-$EA25) */
void b0_tick_dark_queen_reappear_timer_50c(M6 *m)
{
    uint8_t a = m->a, x = m->x, c = 0, z = 0, tmp;
    tmp = (uint8_t)(RAM(ent_field_50c + x) + 1);
    RAM(ent_field_50c + x) = tmp;
    z = (tmp == 0);
    if (!z) {
        m->a = a;
        b0_sub_ea26(m);
        return;
    }
    tmp = RAM(ent_state_575 + x);
    c = tmp & 1;
    tmp >>= 1;
    RAM(ent_state_575 + x) = tmp;
    a = 0x40;
    z = (a == 0);
    RAM(ent_z + x) = a;
    if (!z) {
        m->a = a; m->c = c;
        b0_sub_ea2c(m);
        return;
    }
    m->a = a;
    b0_sub_ea26(m);
}

/* sub_ea26 (bank 0 $EA26-$EA2B) */
void b0_update_dark_queen_z_and_gravity(M6 *m) {
    b0_sub_8ea3(m);
    b0_sub_f4ad(m);
    return;
}

/* sub_ea2c (bank 0 $EA2C-$EB36) */
void b0_update_dark_queen_main_ai_ea2c(M6 *m)
{
    uint8_t a, x = m->x, y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    uint8_t stk[16];
    int sp = 0;
    y = RAM(ent_player_dir + x);
    if (y == 0)
        goto L_EA4F;
    RAM(ent_player_dir + x)--;
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_clear_entity_speed_bit_and_init_state(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = bus_read(m, (uint16_t)(0xE82E + y));
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ent_field_005b + 14) = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_84b7(m);
    return;
L_EA3F:
    a &= 0x1F;
    RAM(ent_player_dir + x) = a;
    a = bus_read(m, (uint16_t)(0xE850 + y));
    RAM(ent_x + x) = a;
L_EA4A:
    a = 0x79;
    m->a = a; m->x = x; m->y = y;
    b0_sub_a702(m);
    return;
L_EA4F:
    if (RAM(camera_x_hi) == 0) {
        a = RAM(ent_counter_4df + x);
        if (a >= 0xF0)
            goto L_EA6B;
        y = 0x1E;
        RAM(scroll_gate) = y;
        RAM(ent_counter_4df + x)++;
        do {
            y++;
            tmp = bus_read(m, (uint16_t)(0xE84B + y));
            c = (a >= tmp);
            z = (a == tmp);
            if (z)
                goto L_EA3F;
        } while (c);
        if (!c)
            goto L_EA4A;
    }
L_EA6B:
    a = RAM(ent_y + x);
    tmp = 0xB0;
    c = (a >= tmp);
    if (c) {
        tmp = 0xD0;
        c = (a >= tmp);
        if (c) {
            a = RAM(unknown_00eb);
            z = (a == 0);
            n = (a >> 7) & 1;
            if (!z) {
                a = 0x20;
                z = (a == 0);
                n = (a >> 7) & 1;
                m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
                b0_e_8f6d(m);
                a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
                m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
                b0_reset_players_links_and_anim(m);
                a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
                tmp = (uint8_t)(RAM(unknown_00eb) - 1);
                RAM(unknown_00eb) = tmp;
                z = (tmp == 0);
                n = (tmp >> 7) & 1;
                if (!z)
                    goto L_EAB3;
            }
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_9c4e(m);
            x = m->x; y = m->y; c = m->c; v = m->v;
            RAM(ent_field_5a2 + x) = 0x22;
            m->x = x; m->y = y; m->c = c; m->v = v;
            b0_sub_fac7(m);
            x = m->x; v = m->v;
            a = RAM(ent_field_593 + x);
            a = (uint8_t)(a << 1);
            a >>= 1;
            y = a;
            a = RAM(ent_z + y);
            if (a < 0x78) {
                a = RAM(ent_hp + y);
                y = 0x7E;
                tmp = 0x18;
                c = (a >= tmp);
                if (!c) {
                    y++;
                    y++;
                }
                a = 0x82;
                m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
                b0_sub_cee9(m);
                x = m->x; y = m->y; v = m->v;
                a = 0x4F;
                m->a = a; m->x = x; m->y = y;
                b0_check_entity_y_threshold_call_handler(m);
                y = m->y;
            }
L_EAB3:
            a = RAM(ent_timer_584 + x);
            a >>= 1;
            c = a & 1;
            a >>= 1;
            z = (a == 0);
            n = (a >> 7) & 1;
            stk[sp++] = a;
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_8f6d(m);
            x = m->x; y = m->y;
            a = stk[--sp];
            a >>= 1;
            c = a & 1;
            a >>= 1;
            tmp = 0x14;
            sum = (unsigned)a + tmp + c;
            v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
            c = (sum > 0xFF);
            a = (uint8_t)sum;
            z = (a == 0);
            n = (a >> 7) & 1;
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_ec42(m);
            x = m->x; y = m->y; c = m->c; v = m->v;
            a = bus_read(m, (uint16_t)(0xEB40 + y));
            if (a != 0) {
                m->a = a; m->x = x; m->y = y;
                b0_sub_a702(m);
                return;
            }
        }
        y = 0x05;
        tmp = (uint8_t)(RAM(ent_field_5a2 + x) - 1);
        RAM(ent_field_5a2 + x) = tmp;
        z = (tmp == 0);
        if (!z)
            goto L_EB21;
        y = 0x09;
        tmp = RAM(tmp_87);
        sum = ((unsigned)tmp << 1) | c;
        c = (tmp >> 7) & 1;
        tmp = (uint8_t)sum;
        RAM(tmp_87) = tmp;
        if (RAM(unknown_00eb) != 0) {
            m->x = x; m->c = c;
            b0_toggle_entity_move_dir_and_set_flags(m);
            c = m->c;
        }
        a = 0xE8;
        if (a != 0)
            goto L_EB18;
    }
    if (RAM(ent_field_50c + x) != 0)
        goto L_EB1F;
    y = 0x01;
    tmp = RAM(tmp_87);
    sum = ((unsigned)tmp << 1) | c;
    c = (tmp >> 7) & 1;
    tmp = (uint8_t)sum;
    RAM(tmp_87) = tmp;
    if (c)
        goto L_EB1F;
    a = RAM(ent_pos_x + x);
    if (y >= RAM(camera_x_hi))
        goto L_EB1B;
    tmp = 0xE0;
    c = (a >= tmp);
    if (!c)
        goto L_EB1F;
    m->x = x; m->c = c;
    b0_toggle_entity_move_dir_and_set_flags(m);
    c = m->c;
    RAM(unknown_00eb) = 0x80;
    RAM(ent_field_5a2 + x) = 0xA0;
    a = 0xC8;
    RAM(ent_y + x) = a;
    y = 0x0A;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_handle_player_1_input_for_state(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = 0x00;
    bus_write(m, 0x2000, a);
    bus_write(m, 0x2001, a);
    a = 0x4E;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_f860(m);
    return;
L_EB18:
    RAM(ent_y + x) = a;
L_EB1B:
    tmp = 0x50;
    c = (a >= tmp);
    if (c)
        goto L_EB31;
L_EB1F:
    y = 0x01;
L_EB21:
    RAM(tmp_93) = y;
    a = 0x60;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8f6d(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = 0x20;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_ec42(m);
    a = m->a; x = m->x;
    a = (uint8_t)(a + RAM(tmp_93));
    y = a;
L_EB31:
    a = bus_read(m, (uint16_t)(0xEB37 + y));
    m->a = a; m->x = x; m->y = y;
    b0_sub_a702(m);
}

/* toggle_entity_move_dir_and_set_flags (bank 0 $EB44-$EB52) */
void b0_toggle_entity_move_dir_and_set_flags(M6 *m)
{
    uint8_t a, x = m->x, c = 0, tmp;
    a = RAM(ent_move_dir + x);
    a ^= 0x80;
    RAM(ent_move_dir + x) = a;
    a &= 0x80;
    c = a & 1;
    a >>= 1;
    RAM(ent_flags_4a3 + x) = a;
    m->a = a; m->c = c;
}

/* sub_eb56 (bank 0 $EB56-$EB84) */
void b0_update_dark_queen_fireball_eb56(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(ent_sprite_frame + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        a = RAM(ent_flags_4a3 + x);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!n)
            goto L_IN_EB56_DFDE;
        m->a = a; m->x = x; m->y = y;
        b0_clear_entity_collision_buffer(m);
        return;
    }
L_IN_EB56_DFDE:
    a = RAM(ent_counter_4df + x);
    if (a == 0) {
        x = 0x09;
        y = 0x01;
        z = (y == 0);
        n = (y >> 7) & 1;
        m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
        far_call(m, y, x);
        x = m->x; y = m->y; c = m->c; v = m->v;
        if (RAM(tmp_c7) != 0)
            goto L_EB6E;
        a = 0xB9;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_9468(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
    }
L_EB6E:
    RAM(ent_counter_4df + x)--;
    a = RAM(ent_x + x);
    if (a == 0) {
        m->a = a; m->x = x; m->y = y;
        b0_sub_a702(m);
        return;
    }
    a = 0x1A;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_e094(m);
    x = m->x; y = m->y;
    a = RAM(ent_field_000c);
    c = a & 1;
    a >>= 1;
    a = 0xFA;
    tmp = 0x00;
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    m->a = a; m->x = x; m->y = y;
    b0_sub_a702(m);
}

/* sub_eb85 (bank 0 $EB85-$EC08) */
void b0_update_stage5_laser_beam_hazard_eb85(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    if ((RAM(ent_flags_4a3 + x) & 0x80) == 0) {
        a = RAM(ent_pos_x + x);
        if (a == 0)
            goto L_EB96;
        tmp = 0x30;
        c = (a >= tmp);
        if (c)
            goto L_EB96;
        RAM(ent_field_5a2 + x) = a;
    }
L_EB96:
    a = RAM(rng_state);
    a &= 0x03;
    tmp = RAM(ent_timer_584 + x);
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ent_z + x) = a;
    RAM(ent_flags_4a3 + x) = 0x20;
    a = RAM(ent_field_000c);
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    a = 0x77;
    tmp = 0x00;
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    RAM(ent_sprite_frame + x) = a;
    a = RAM(ent_counter_4df + x);
    a &= 0x7F;
    tmp = 0x08;
    c = (a >= tmp);
    if (c) {
        tmp = 0x50;
        c = (a >= tmp);
        if (c)
            goto L_EBCC;
        RAM(ent_flags_4a3 + x) = 0x40;
        a = 0x0C;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_e094(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        RAM(ent_flags_4a3 + x) = 0x00;
    }
L_EBCC:
    a = RAM(ent_counter_4df + x);
    RAM(ent_counter_4df + x)++;
    a &= 0x7F;
    if (a == 0) {
        if (RAM(tmp_c7) == 0) {
            a = 0xB7;
            m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
            b0_sub_9468(m);
            x = m->x; y = m->y; v = m->v;
        }
        a = 0x00;
    }
    tmp = 0x08;
    c = (a >= tmp);
    if (!c) {
        a = 0xFC;
        y = 0xFF;
        z = (y == 0);
        n = (y >> 7) & 1;
        if (!z)
            goto L_EBF7;
    }
    if (a >= 0x58)
        goto L_EBFB;
    tmp = 0x50;
    c = (a >= tmp);
    if (!c) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    y = 0x00;
    a = 0x04;
    z = (a == 0);
    n = (a >> 7) & 1;
L_EBF7:
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_c110(m);
    a = m->a; x = m->x; y = m->y;
    m->a = a; m->x = x; m->y = y;
    return;
L_EBFB:
    a = RAM(ent_field_5a2 + x);
    if (a != 0) {
        m->a = a; m->x = x; m->y = y;
        b0_clear_entity_collision_buffer(m);
        return;
    }
    a = 0x00;
    RAM(ent_sprite_frame + x) = a;
    m->a = a; m->x = x; m->y = y;
    return;
    m->a = a; m->x = x; m->y = y;
    b0_clear_entity_collision_buffer(m);
}

/* load_stage25_entity_action_data (bank 0 $EC09-$EC16) */
void b0_load_stage25_entity_action_data(M6 *m) {
    // Fetch the player's action byte from the action table using X as index
    uint8_t action = RAM(ent_player_action + m->x);
    m->y = action;

    // Use the action byte as an offset to read two ROM table entries
    uint8_t rom_val_1 = bus_read(m, 0xEC16 + action);
    uint8_t rom_val_2 = bus_read(m, 0xEC1C + action);

    // Store the fetched values to their respective RAM locations
    RAM(unknown_00dd) = rom_val_1;
    RAM(0xEA) = rom_val_2;

    // Leave A with the last fetched value (matches original behavior)
    m->a = rom_val_2;
}

/* loc_ec23 (bank 0 $EC23-$EC2E) */
void b0_far_call_b4_slot18_if_entity_alive(M6 *m) {
    // Load the state byte for the current entity/player index.
    m->a = RAM(ent_state_575 + m->x);

    // If the high bit is set, branch to the alternative handler.
    if (m->a & 0x80) {
        b0_e_ec06(m);
        return;
    }

    // Prepare X and Y registers for the bank-switching dispatcher.
    m->x = 0x18;
    m->y = 0x04;

    // Call the bank switch / routine dispatcher.
    b0_sub_ffcb(m);
}

/* set_ent_x_from_camera_plus_a (bank 0 $EC2F-$EC3C) */
void b0_set_ent_x_from_camera_plus_a(M6 *m) {
    // Add camera low byte to accumulator (carry is cleared)
    uint16_t low_sum = (uint16_t)m->a + RAM(camera_x_lo);
    uint8_t low_byte = (uint8_t)low_sum;
    uint8_t carry = (low_sum > 0xFF);

    // Store low byte to the entity's X coordinate
    RAM(ent_x + m->x) = low_byte;

    // Add carry to camera high byte
    uint16_t high_sum = (uint16_t)RAM(camera_x_hi) + carry;
    uint8_t high_byte = (uint8_t)high_sum;

    // Store high byte to the entity's X high coordinate
    RAM(ent_x_hi + m->x) = high_byte;

    // Update accumulator and flags with the final high byte result
    m->a = high_byte;
    m->c = (high_sum > 0xFF);
    m->z = (high_byte == 0);
    m->n = (high_byte & 0x80) ? 1 : 0;
}

/* update_entity_facing_direction (bank 0 $EC40-$EC50) */
void b0_update_entity_facing_direction(M6 *m)
{
    uint8_t a = m->a, x = m->x, y, c = m->c, z = m->z, tmp;
    unsigned sum;
    if (!z) {
        a >>= 1;
        c = a & 1;
        a >>= 1;
    }
    tmp = RAM(ent_facing_dir_2 + x);
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ent_facing_dir_2 + x) = a;
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    a &= 0x03;
    y = a;
    m->a = a; m->y = y; m->c = c;
}

/* check_entity_x_alignment_and_set_flag (bank 0 $EC51-$ECA6) */
void b0_check_entity_x_alignment_and_set_flag(M6 *m)
{
    uint8_t a, x = m->x, y, c = 0, z = 0, tmp;
    unsigned sum;
    y = 0x00;
    if ((RAM(player_lives + 1) & 0x80) == 0) {
        y++;
        if ((RAM(player_lives) & 0x80) != 0)
            goto L_EC7F;
        a = RAM(unknown_05c9);
        a = (uint8_t)(a + RAM(unknown_05ca));
        tmp = RAM(unknown_05c8);
        sum = (unsigned)a - tmp;
        c = (sum < 0x100);
        a = (uint8_t)sum;
        if (!c)
            goto L_EC7F;
        tmp = RAM(unknown_05c7);
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        c = (sum < 0x100);
        a = (uint8_t)sum;
        if (!c)
            goto L_EC7F;
        a = RAM(rng_state);
        a &= 0x01;
        y = a;
        a = RAM(ent_state_575 + y);
        if (((uint8_t)(a | RAM(player_lives + y)) & 0x80) == 0)
            goto L_EC7F;
        a = y;
        a ^= 0x01;
        y = a;
    }
L_EC7F:
    RAM(ptr_23_hi) = y;
    a = y;
    a = (uint8_t)(a << 1);
    RAM(unknown_0025) = a;
    y = a;
    a = RAM(unknown_05c7 + y);
    tmp = RAM(unknown_05c8 + y);
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        y = RAM(ptr_23_hi);
        a = RAM(ent_x + x);
        tmp = RAM(ent_x + y);
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        c = (sum < 0x100);
        a = (uint8_t)sum;
        a = RAM(ent_x_hi + x);
        tmp = RAM(ent_x_hi + y);
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        c = (sum < 0x100);
        a = (uint8_t)sum;
        a ^= 0x80;
        tmp = (uint8_t)((a << 1) | c);
        c = (a >> 7) & 1;
        a = tmp;
        y = RAM(unknown_0025);
    }
    a = y;
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    RAM(ent_field_593 + x) = a;
    m->a = a; m->y = y; m->c = c;
}

/* sub_ecb6 (bank 0 $ECB6-$ECC1) */
void b0_queue_dual_channel_sfx(M6 *m) {
    uint8_t saved_a = m->a;
    RAM(tmp_3f) = saved_a;
    far_call(m, 3, 0x0C);
    RAM(tmp_3f) = saved_a;
    far_call(m, 3, 0x0F);
    m->x = RAM(player_1_input);
    m->z = (m->x == 0);
    m->n = (m->x >> 7) & 1;
}

/* check_game_timer_bit_and_toggle_entity_flag (bank 0 $ECC5-$ECD2) */
void b0_check_game_timer_bit_and_toggle_entity_flag(M6 *m) {
    // If the game timer's lower two bits are non-zero, skip flag toggling.
    if (RAM(game_timer) & 3) {
        b0_sub_ecd3(m);
        return;
    }

    // Toggle bit 6 of the entity's flags.
    uint8_t flags = RAM(ent_flags_4a3 + m->x);
    flags ^= 0x40;
    RAM(ent_flags_4a3 + m->x) = flags;

    b0_sub_ecd3(m);
}

/* sub_ecd3 (bank 0 $ECD3-$ED00) */
void b0_drop_held_weapon_entity_on_hit(M6 *m)
{
}

/* update_entity_status_and_decrement_speed (bank 0 $ED01-$ED18) */
void b0_update_entity_status_and_decrement_speed(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = m->v, tmp;
    m->x = x; m->y = y;
    b0_sub_ed19(m);
    x = m->x; y = m->y;
    RAM(ent_field_3c2 + x)++;
    RAM(ent_timer_584 + x) = 0x00;
    tmp = RAM(ent_speed + x);
    c = tmp & 1;
    tmp >>= 1;
    RAM(ent_speed + x) = tmp;
    a = 0x10;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8f17(m);
    x = m->x;
    a = x;
    y = a;
    x = RAM(player_1_input);
    m->a = a; m->x = x; m->y = y;
}

/* sub_ed19 (bank 0 $ED19-$ED3D) */
void b0_spawn_bouncing_debris_type2d(M6 *m) {
    b0_sub_fdc3(m);
    m->a = 0x2D;
    RAM(ent_field_3c2 + m->x) = m->a;
    RAM(ent_field_548 + m->x) = m->a;
    m->y = RAM(player_1_input);
    m->a = RAM(ent_flags_4a3 + m->y);
    RAM(ent_flags_4a3 + m->x) = m->a;
    m->a = 0x80;
    RAM(ent_speed + m->x) = m->a;
    m->a = 0x01;
    RAM(tmp_b2 + m->x) = m->a;
    m->a = 0x04;
    RAM(ent_vel_y + m->x) = m->a;
    b0_sub_efa7(m);
}

/* init_stage5_entity_and_call_handler (bank 0 $ED40-$ED49) */
void b0_init_stage5_entity_and_call_handler(M6 *m) {
    RAM(unknown_00d1) = m->a;
    m->y = 1;
    m->z = (m->y == 0);
    m->n = (m->y >> 7);
    m->a = 3;
    m->z = (m->a == 0);
    m->n = (m->a >> 7);
    m->c = 0;
    b0_e_8b63(m);
}

/* update_entity_speed (bank 0 $EE2D-$EE42) */
void b0_update_entity_speed(M6 *m) {
    RAM(zp_temp_1b) = m->a;
    m->a = RAM(ent_speed + m->x);
    
    // cmp #$FF
    m->c = (m->a >= 0xFF);
    m->z = (m->a == 0xFF);
    m->n = (m->a & 0x80);
    
    if (m->z) {
        b0_sub_8f6a(m);
        return;
    }
    
    // adc zp_temp_1b
    uint8_t val = RAM(zp_temp_1b);
    uint16_t s = (uint16_t)m->a + val + m->c;
    m->v = ((int8_t)m->a + (int8_t)val + m->c < -128 || (int8_t)m->a + (int8_t)val + m->c > 127);
    m->a = s & 0xFF;
    m->c = (s > 0xFF);
    m->z = (m->a == 0);
    m->n = (m->a & 0x80);
    
    if (!m->c) {
        m->a = 0;
        m->z = 1;
        m->n = 0;
    }
    
    RAM(ent_speed + m->x) = m->a;
}

/* clear_entity_collision_buffer (bank 0 $EE43-$EE61) */
void b0_clear_entity_collision_buffer(M6 *m)
{
    uint8_t a, x, y, c = m->c, z = 0, tmp;
    uint16_t ea;
    unsigned sum;
    int carries = 0;
    RAM(ptr_1f) = 0xC2;
    RAM(ptr_1f_hi) = 0x03;
    a = RAM(player_1_input);
    x = 0x21;
    do {
        do {
            y = a;
            a = 0x00;
            ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
            (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_1f_hi) << 8) | (ea & 0xFF)));
            bus_write(m, ea, a);
            x--;
            if (x == 0) {
                m->a = a; m->x = x; m->y = y; m->c = c;
#ifdef BTDD_M15_API_H
                m15_delay_cycles(m, 771 + carries * 7);
#endif
                return;
            }
            a = y;
            tmp = 0x0F;
            sum = (unsigned)a + tmp;
            c = (sum > 0xFF);
            a = (uint8_t)sum;
        } while (!c);
        carries++;
        tmp = (uint8_t)(RAM(ptr_1f_hi) + 1);
        RAM(ptr_1f_hi) = tmp;
        z = (tmp == 0);
    } while (!z);
    m->a = a; m->x = x; m->y = y; m->c = c;
#ifdef BTDD_M15_API_H
    m15_delay_cycles(m, 771 + carries * 7);
#endif
}

/* update_entity_z_and_decrement_state_timer (bank 0 $EE62-$EEC2) */
void b0_update_entity_z_and_decrement_state_timer(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    RAM(unknown_00ed) = x;
    if ((RAM(ent_x_hi + x) & 0x80) != 0) {
        RAM(ent_x_hi + x)++;
        RAM(area_id) = RAM(ent_x + x);
    }
    a = RAM(ent_z + x);
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    if (c) {
        RAM(ent_z + x)++;
        a = 0x76;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_ecb6(m);
        x = m->x; v = m->v;
    }
    a = 0x80;
    RAM(ent_x + x) = a;
    y = RAM(level_load_step);
    if (y != 0x04) {
        m->a = a; m->x = x; m->v = v;
        b0_set_ent_x_from_camera_plus_a(m);
        v = m->v;
    }
    y = RAM(ent_timer_584 + x);
    a = 0xC0;
    tmp = 0x94;
    c = (y >= tmp);
    if (!c) {
        tmp = 0x10;
        c = (y >= tmp);
        if (c)
            goto L_EEA4;
        a = 0x40;
    }
    RAM(ent_move_dir + x) = a;
    a = 0xF0;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8f6d(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
L_EEA4:
    tmp = (uint8_t)(RAM(ent_timer_584 + x) - 1);
    RAM(ent_timer_584 + x) = tmp;
    z = (tmp == 0);
    if (!z) {
        a = 0x64;
        m->a = a; m->x = x; m->y = y;
        b0_sub_a702(m);
        return;
    }
    RAM(ent_field_3c2 + x) = 0x11;
    RAM(ent_timer_584 + x) = 0x29;
    RAM(ent_x + x) = 0x01;
    a = 0x00;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(unknown_00ed) = a;
    if (z) {
        m->a = a; m->x = x; m->y = y;
        b0_sub_a702(m);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_sub_eec3(m);
}

/* sub_eec3 (bank 0 $EEC3-$EF10) */
void b0_select_player_walk_or_idle_sprite_eec3(M6 *m) {
    b0_e_ba3f(m);
}

/* update_entity_move_dir_and_flags_from_joystick (bank 0 $EF11-$EF2D) */
void b0_update_entity_move_dir_and_flags_from_joystick(M6 *m) {
    // Read controller state for the current entity (indexed by m->x)
    uint8_t joy_val = RAM((joy_held + m->x) & 0xFF);

    // If neither A nor B buttons are pressed, exit early
    uint8_t masked = joy_val & 0x03;
    if (masked == 0) {
        m->a = 0;
        m->z = 1;
        m->n = 0;
        return;
    }

    // B button pressed -> set high bit; otherwise clear it
    uint8_t dir_bit = (masked & 0x02) ? 0x80 : 0;

    // Store direction indicator in entity move direction
    RAM(ent_move_dir + m->x) = dir_bit;

    // Shift right to prepare the flag for entity status (becomes 0x40 or 0)
    m->c = dir_bit & 1;
    dir_bit >>= 1;

    // Save shifted value to zero-page temporary
    RAM(zp_temp_1b) = dir_bit;

    // Update entity flags: clear bit 6, then set it to the shifted direction bit
    uint8_t flags = RAM(ent_flags_4a3 + m->x);
    flags = (flags & 0xBF) | dir_bit;
    RAM(ent_flags_4a3 + m->x) = flags;
    m->a = flags;
    m->z = (flags == 0);
    m->n = (flags >> 7) & 1;
}

/* update_stage3_shaft_boss_and_hazard_flags (bank 0 $EF2E-$EF49) */
void b0_update_stage3_shaft_boss_and_hazard_flags(M6 *m) {
    uint8_t val = RAM(0xE8);
    RAM(ent_is_boss + m->x) = val;
    
    m->a = (uint8_t)(m->x + 0x14);
    b0_sub_fdd1(m);
    
    RAM(unknown_05cd + m->x) = 0xFF;
    
    m->a = RAM(0xE8);
    RAM(ent_player_action + m->y) = m->a;
    
    RAM(unknown_03d1 + m->y) = 0x00;
}

/* bounce_ent_vel_y_half (bank 0 $EF4A-$EF71) */
void b0_bounce_ent_vel_y_half(M6 *m) {
    uint8_t x = m->x;
    uint8_t check_flag = RAM(unknown_0476 + x);
    if (check_flag != 0) {
        m->a = 1; m->z = 0; return;
    }

    uint8_t global_flag = RAM(ptr_a5_hi);
    if (global_flag == 0) {
        m->a = 1; m->z = 0; return;
    }

    uint8_t vel_y = RAM(ent_vel_y + x);
    if ((vel_y & 0x80) == 0) {
        m->a = 1; m->z = 0; return;
    }

    // Transform ent_vel_y: cmp #$80, ror a, eor #$FF
    uint8_t cmp_carry = (vel_y >= 0x80);
    uint8_t transformed_vel = (vel_y >> 1) | (cmp_carry << 7);
    transformed_vel ^= 0xFF;
    RAM(ent_vel_y + x) = transformed_vel;

    // Transform ent_field_4d0: ror a (carry from previous ror is vel_y & 1), eor #$FF
    uint8_t field = RAM(ent_field_4d0 + x);
    uint8_t transformed_field = (field >> 1) | ((vel_y & 1) << 7);
    transformed_field ^= 0xFF;
    RAM(ent_field_4d0 + x) = transformed_field;

    // Final state after lda #$00
    m->a = 0;
    m->z = 1;
    m->c = field & 1;
}

/* sub_ef72 (bank 0 $EF72-$EF7C) */
void b0_play_hit_sfx_06_or_08_by_zp87(M6 *m) {
    m->a = 6;
    m->y = RAM(tmp_87);
    if ((m->y & 0x80) != 0) {
        m->a = 8;
    }
    b0_sub_9468(m);
}

/* sub_ef7d (bank 0 $EF7D-$EF86) */
void b0_play_sfx_1c_and_queue_1e(M6 *m) {
    m->a = 0x1C;
    b0_e_ef7a(m);
    m->a = 0x1E;
    b0_e_ecbd(m);
}

/* sub_ef87 (bank 0 $EF87-$EFA6) */
void b0_apply_grapple_slam_hit_if_flag_bit2(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, v = m->v, tmp;
    a = RAM(ent_flags_4b2 + x);
    a &= 0x04;
    if (a == 0) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_ef7d(m);
    x = m->x;
    a = RAM(ent_flags_4b2 + x);
    a &= 0xFB;
    RAM(ent_flags_4b2 + x) = a;
    y = RAM(player_1_input);
    tmp = 0x02;
    c = (x >= tmp);
    a = 0x64;
    if (!c)
        a = 0xCD;
    m->a = a; m->x = x; m->y = y; m->c = c;
    b0_handle_entity_hit(m);
    a = m->a; x = m->x; y = m->y; c = m->c;
    m->a = a; m->x = x; m->y = y; m->c = c;
}

/* sub_efa7 (bank 0 $EFA7-$EFAC) */
void b0_copy_entity_dir_and_coords_y_to_x(M6 *m)
{
    uint8_t a, x = m->x, y = m->y;
    a = RAM(ent_move_dir + y);
    RAM(ent_move_dir + x) = a;
    m->a = a;
    b0_swap_entity_fields_between_players(m);
}

/* swap_entity_fields_between_players (bank 0 $EFAD-$EFD1) */
void b0_swap_entity_fields_between_players(M6 *m)
{
    uint8_t a, x = m->x, y = m->y;
    RAM(ent_z_hi + x) = RAM(ent_z_hi + y);
    RAM(ent_z + x) = RAM(ent_z + y);
    RAM(ent_x_hi + x) = RAM(ent_x_hi + y);
    RAM(ent_x + x) = RAM(ent_x + y);
    RAM(ent_y_hi + x) = RAM(ent_y_hi + y);
    a = RAM(ent_y + y);
    RAM(ent_y + x) = a;
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1;
}

/* sub_efd2 (bank 0 $EFD2-$EFD4) */
void b0_jump_kill_entity_a410_efd2(M6 *m) {
    b0_sub_a410(m);
    return;
}

/* loc_efd5 (bank 0 $EFD5-$EFD7) */
void b0_jump_stage3_bike_hazard_f07d(M6 *m) {
    b0_sub_f07d(m);
    return;
}

/* loc_efd8 (bank 0 $EFD8-$F077) */
void b0_update_stage3_hoverbike_enemy_ai(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_a5b0(m);
    y = m->y; c = m->c; v = m->v;
    if (RAM(ent_sprite_frame + x) == 0) {
        a = 0x71;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_9468(m);
        x = m->x; y = m->y; v = m->v;
        a = RAM(camera_x_hi);
        tmp = 0x5B;
        c = (a >= tmp);
        if (c) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
            b0_sub_efd2(m);
            return;
        }
        RAM(ent_counter_4df + x) = RAM(ent_x_hi + x);
        a = RAM(ent_x + x);
        a &= 0x01;
        if (a != 0)
            a = 0xFF;
        m->a = a; m->x = x; m->v = v;
        b0_set_ent_x_from_camera_plus_a(m);
        v = m->v;
    }
    tmp = RAM(ent_field_593 + x);
    tmp = (uint8_t)(tmp << 1);
    RAM(ent_field_593 + x) = tmp;
    tmp = RAM(ent_field_593 + x);
    c = tmp & 1;
    tmp >>= 1;
    RAM(ent_field_593 + x) = tmp;
    a = RAM(ent_field_548 + x);
    if (a == 0) {
        m->a = a; m->x = x; m->y = y; m->v = v;
        b0_loc_efd5(m);
        return;
    }
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_update_stage2_timer_and_x_frac(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    if (RAM(ent_state_575 + x) != 0) {
        RAM(ent_field_548 + x)++;
        a = RAM(ent_pos_x + x);
        tmp = 0xF0;
        c = (a >= tmp);
        if (c)
            RAM(ent_move_dir + x) = 0x80;
        a = RAM(ent_flags_4a3 + x);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (n) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_f094(m);
            return;
        }
        if (RAM(ent_height + x) == 0)
            RAM(ent_vel_y + x) = 0x03;
        RAM(ent_speed + x) = 0xF0;
        a = RAM(ent_sprite_frame + x);
        tmp = 0xE3;
        c = (a >= tmp);
        z = (a == tmp);
        if (z)
            goto L_F058;
        m->x = x; m->c = c;
        b0_scan_entity_flags(m);
        x = m->x; c = m->c;
        y = RAM(player_1_input);
        m->x = x; m->y = y;
        b0_sub_efa7(m);
        RAM(ent_flags_4a3 + x) = 0x00;
        RAM(ent_field_3c2 + x) = 0x3A;
        RAM(ent_state_575 + x) = 0xA1;
        x = RAM(player_1_input);
        RAM(ent_vel_y + x) = 0x06;
    }
L_F058:
    if ((RAM(ent_state_575 + x) & 0x80) == 0) {
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_check_stage2_ship_entity_flag_and_call_handler(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
    } else {
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_ad7c(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
    }
    a = 0xFC;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_update_entity_speed(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_sub_8f6a(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_a43a(m);
    x = m->x; c = m->c; v = m->v;
    y = RAM(tmp_00);
    a = bus_read(m, (uint16_t)(0xF078 + y));
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_f0d7(m);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_code_f078(m);
}

/* update_stage2_ship_entity_z_and_timer (bank 0 $F07D-$F0D9) */
void b0_update_stage2_ship_entity_z_and_timer(M6 *m) {
    uint8_t v;

    m->a = RAM(unknown_008e);
    m->z = (m->a == 0); m->n = (m->a & 0x80);

    v = m->a;
    m->c = (v >= 0x5B);
    m->z = (v == 0x5B);
    m->n = ((v - 0x5B) & 0x80);
    if (!m->c) goto LF09F;

    b0_sub_a3e8(m);

    m->x = RAM(player_1_input);
    m->z = (m->x == 0); m->n = (m->x & 0x80);

    m->y = 0;
    m->z = (m->y == 0); m->n = (m->y & 0x80);

    m->a = 2;
    m->z = (m->a == 0); m->n = (m->a & 0x80);

    b0_e_c110(m);

    m->a = RAM(ent_flags_4a3 + m->x);
    m->z = (m->a == 0); m->n = (m->a & 0x80);
    if (!(m->a & 0x80)) goto LF0D2;

    b0_sub_a410(m); return;

    b0_sub_f0da(m);

    v = RAM(ent_z + m->x);
    v++;
    RAM(ent_z + m->x) = v;
    m->z = (v == 0); m->n = (v & 0x80);
    if (m->z == 0) goto LF0D2;

LF09F:
    b0_sub_bc14(m);
    b0_sub_f0da(m);

    m->a = RAM(unknown_04fd + m->x);
    m->z = (m->a == 0); m->n = (m->a & 0x80);
    if (m->z) goto LF0BD;

    m->a = 0xFC;
    m->z = (m->a == 0); m->n = (m->a & 0x80);
    b0_sub_ee2d(m);

    m->a = 3;
    m->z = (m->a == 0); m->n = (m->a & 0x80);
    b0_sub_d282(m);

    b0_sub_8f6a(m);
    b0_sub_f0f7(m);
    b0_sub_f4ad(m); return;

LF0BD:
    b0_sub_a483(m);

    m->a = 0x22;
    m->z = (m->a == 0); m->n = (m->a & 0x80);
    RAM(ent_field_5a2 + m->x) = m->a;

    m->a = RAM(tmp_84 + m->x);
    m->z = (m->a == 0); m->n = (m->a & 0x80);
    b0_sub_f0e7(m);

    m->a = 0xF8;
    m->z = (m->a == 0); m->n = (m->a & 0x80);
    m->y = 0xFA;
    m->z = (m->y == 0); m->n = (m->y & 0x80);
    b0_sub_cee9(m);

LF0D2:
    b0_sub_f4ad(m);

    m->a = 0xDC;
    m->z = (m->a == 0); m->n = (m->a & 0x80);
    b0_sub_a702(m); return;
}

/* update_stage2_timer_and_x_frac (bank 0 $F0DA-$F0E6) */
void b0_update_stage2_timer_and_x_frac(M6 *m) {
    // Add the X-th fractional offset to the stage 2 timer.
    uint8_t timer = RAM(ent_stage_2_timer);
    uint8_t frac = RAM(ent_x_frac + m->x);
    uint8_t sum = timer + frac; // 8-bit wraparound matches 6502 ADC

    // Accumulator receives the sum (value is immediately overwritten)
    m->a = sum;

    // Load unknown_00cb into the accumulator
    m->a = RAM(unknown_00cb);

    // Clear the Y register
    m->y = 0;

    // Call the subroutine
    b0_e_c110(m);
}

/* check_entity_speed_and_call_handler (bank 0 $F0E7-$F0F6) */
void b0_check_entity_speed_and_call_handler(M6 *m) {
    // Preserve the accumulator across the first subroutine call.
    RAM(tmp_97) = m->a;
    
    b0_e_a761(m);
    
    // Skip the second subroutine if the entity has no movement speed.
    if (RAM(ent_speed + m->x) == 0) {
        return;
    }
    
    // Restore the accumulator and invoke the second subroutine.
    m->a = RAM(tmp_97);
    b0_e_8f6d(m);
}

/* rotate_entity_z_threshold_bits (bank 0 $F0F7-$F0FE) */
void b0_rotate_entity_z_threshold_bits(M6 *m) {
    uint8_t *const ptr = &RAM(unknown_03d1 + m->x);
    uint8_t val = *ptr;

    // Left shift the byte and store it back
    *ptr = val << 1;

    // Reload, right shift with carry-in 1, and store back
    val = *ptr;
    *ptr = (val >> 1) | 0x80;
}

/* loc_f0ff (bank 0 $F0FF-$F1D7) */
void b0_update_stage5_turret_or_hazard_f0ff(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    if (RAM(ent_timer_584 + x) != 0) {
        a = RAM(game_timer);
        y = RAM(ent_stage_2_timer + 13);
        if (y == 0) {
            tmp = (uint8_t)(RAM(ent_timer_584 + x) - 1);
            RAM(ent_timer_584 + x) = tmp;
            z = (tmp == 0);
            if (!z)
                goto L_F116;
            a = 0x6D;
            z = (a == 0);
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->v = v;
            b0_sub_9468(m);
            a = m->a; x = m->x; y = m->y; z = m->z; v = m->v;
            if (!z)
                goto L_F11E;
        }
L_F116:
        a &= 0x08;
        if (a == 0) {
            RAM(ent_x_hi + x) = a;
            m->a = a; m->x = x; m->y = y;
            return;
        }
L_F11E:
        a = 0xD8;
        y = RAM(ent_y + x);
        tmp = 0xB0;
        c = (y >= tmp);
        z = (y == tmp);
        if (!z) {
            a = 0xEC;
            z = (a == 0);
        }
        m->a = a; m->x = x; m->c = c; m->z = z; m->v = v;
        b0_set_ent_x_from_camera_plus_a(m);
        c = m->c; z = m->z; v = m->v;
        if (!z)
            goto L_F18F;
    }
    a = RAM(ent_sprite_frame + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        a = RAM(ent_flags_4a3 + x);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!n)
            goto L_IN_F12E_DFDE;
        m->a = a; m->x = x; m->y = y;
        b0_clear_entity_collision_buffer(m);
        return;
    }
L_IN_F12E_DFDE:
    if (RAM(ent_state_575 + x) != 0)
        goto L_F194;
    a = RAM(ent_stage_2_timer + 13);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        (void)m;
        return;
    }
    m->y = y; m->z = z;
    b0_get_entity_flag_from_game_timer_bit(m);
    y = m->y; z = m->z;
    if (!z) {
        if ((RAM(ent_state_575 + y) & 0x80) != 0)
            goto L_F182;
        a = 0x18;
        z = (a == 0);
        m->a = a; m->x = x; m->y = y; m->z = z; m->v = v;
        b0_calc_entity_xy_diff_and_check_lives(m);
        z = m->z; v = m->v;
        if (!z)
            goto L_F182;
        a = RAM(ent_y + x);
        a >>= 1;
        if (a != 0x58) {
            a = 0x0A;
            z = (a == 0);
            m->a = a; m->x = x; m->y = y; m->z = z; m->v = v;
            b0_calc_entity_vertical_distance_and_call_handler(m);
            x = m->x; y = m->y; z = m->z; v = m->v;
            if (!z)
                goto L_F182;
            a = 0x64;
        }
        tmp = RAM(ent_z + y);
        c = (a >= tmp);
        if (!c)
            goto L_F182;
        a = 0x00;
        RAM(ent_stage_2_timer) = a;
        RAM(unknown_00cb) = a;
        RAM(ent_vel_y + y) = 0x02;
        a = 0xA0;
        RAM(ent_stage_2_timer + 13) = a;
        RAM(ent_state_575 + y) = a;
        RAM(ent_state_575 + x) = a;
        RAM(zp_temp_91) = 0x08;
        a = 0x20;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_d573(m);
        a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_bea7(m);
        return;
    }
L_F182:
    a = RAM(ent_y + x);
    tmp = 0xBD;
    c = (a >= tmp);
    if (c) {
        a = 0xFF;
        y = a;
        z = (y == 0);
        n = (y >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_c110(m);
        y = m->y;
    }
L_F18F:
    a = 0xDA;
    m->a = a; m->x = x; m->y = y;
    b0_sub_a702(m);
    return;
L_F194:
    a = 0xDF;
    if (a != 0) {
        m->a = a; m->x = x; m->y = y;
        b0_sub_a702(m);
        return;
    }
    if (RAM(ent_z + x) == 0) {
        a = RAM(ent_field_94 + 7);
        tmp = 0x80;
        c = (a >= tmp);
        z = (a == tmp);
        if (!z)
            goto L_F1D3;
        a = RAM(ent_timer_584 + x);
        if (a != 0) {
            a &= 0x01;
            if (a == 0) {
                a = RAM(unknown_006b);
                a ^= RAM(ent_y + x);
                RAM(unknown_006b) = a;
                a = 0x10;
                z = (a == 0);
                n = (a >> 7) & 1;
                m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
                b0_e_84b9(m);
                a = m->a;
            }
            RAM(ent_timer_584 + x)--;
            m->a = a; m->x = x; m->y = y;
            return;
        }
        a = RAM(ent_hp + x);
        tmp = 0x10;
        c = (a >= tmp);
        if (c) {
            m->a = a; m->x = x; m->y = y;
            b0_clear_entity_collision_buffer(m);
            return;
        }
        x = 0x1B;
        y = 0x04;
        z = (y == 0);
        n = (y >> 7) & 1;
        m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
        far_call(m, y, x);
        a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xD5BC);
        return;
        m->a = a; m->x = x; m->y = y;
        b0_clear_entity_collision_buffer(m);
        return;
    }
    RAM(ent_z + x)--;
L_F1D3:
    a = 0x0B;
    m->a = a; m->x = x; m->y = y;
    b0_sub_a702(m);
}

/* init_stage2_ship_entity_state (bank 0 $F1F0-$F203) */
void b0_init_stage2_ship_entity_state(M6 *m) {
    // Reset speed and vertical velocity to zero
    RAM(ent_speed + m->x) = 0;
    RAM(ent_vel_y + m->x) = 0;

    // Set Z coordinate to 0x40
    RAM(ent_z + m->x) = 0x40;

    // Copy temporary X value to the entity's actual X position
    RAM(ent_x + m->x) = RAM(tmp_84 + m->x);
}

/* sub_f204 (bank 0 $F204-$F2AF) */
void b0_update_big_blag_boss_entry_and_ai_f204(M6 *m)
{
    uint8_t a, x = m->x, y, c = 0, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    RAM(unknown_00e5 + 3) = x;
    RAM(tmp_c7) = 0xF8;
    a = 0x6A;
    y = RAM(ent_state_575 + x);
    if ((y & 0x80) == 0)
        a = 0x90;
    RAM(unknown_003a) = a;
    a = RAM(ent_counter_4df + x);
    tmp = 0x40;
    c = (a >= tmp);
    if (!c) {
        RAM(ent_counter_4df + x)++;
        tmp = 0x00;
        c = (a >= tmp);
        z = (a == tmp);
        if (z) {
            a = 0x86;
            z = (a == 0);
            n = (a >> 7) & 1;
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_9476(m);
            x = m->x; c = m->c; v = m->v;
        }
        m->x = x; m->c = c; m->v = v;
        b0_reset_players_links_and_anim(m);
        x = m->x; c = m->c; v = m->v;
    }
    a = RAM(ent_field_548 + x);
    if (a != 0) {
        RAM(ent_field_548 + x)--;
        m->a = a; m->x = x;
        b0_init_stage2_ship_entity_state(m);
        a = m->a;
        y = 0x00;
        z = (y == 0);
        n = (y >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_handle_player_1_input_for_state(m);
        x = m->x; y = m->y;
        a = RAM(ent_hp + x);
        tmp = 0x10;
        sum = (unsigned)a - tmp;
        v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum < 0x100);
        a = (uint8_t)sum;
        RAM(ent_hp + x) = a;
        a = 0xEC;
        if (c)
            goto L_F25B;
        RAM(ent_state_575 + x) = 0xC0;
        a = 0xEE;
        if (a != 0)
            goto L_F25B;
    }
    y = RAM(unknown_04fd + x);
    if (y != 0)
        goto L_F25E;
    m->x = x;
    b0_init_stage2_ship_entity_state(m);
    a = 0xEA;
L_F25B:
    m->a = a; m->x = x;
    b0_clear_entity_flag_bit5_and_reset_fields(m);
L_F25E:
    a = 0x03;
    m->a = a; m->x = x; m->y = y; m->v = v;
    b0_step_entity_anim_script(m);
    x = m->x; y = m->y; v = m->v;
    a = RAM(camera_x_lo);
    tmp = 0x10;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        a = 0x1E;
        z = (a == 0);
        RAM(scroll_gate) = a;
        if (!z)
            goto L_F27A;
    }
    a = RAM(ent_timer_584 + x);
    c = a & 1;
    a >>= 1;
    a &= 0x40;
    a |= 0x20;
    RAM(ent_flags_4a3 + x) = a;
L_F27A:
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_8f6a(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    if ((RAM(ent_state_575 + x) & 0x80) == 0) {
        a = 0x01;
        z = (a == 0);
        n = (a >> 7) & 1;
        RAM(ent_state_575 + x) = a;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0x8F0A);
        return;
    }
    a = RAM(ent_sprite_frame + x);
    tmp = 0xDD;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0x8F0A);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8eab(m);
    x = m->x; y = m->y; c = m->c;
    a = RAM(ent_flags_4a3 + x);
    a &= 0x20;
    if (a != 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(ent_z + x);
    tmp = 0x40;
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    a = (uint8_t)sum;
    RAM(ent_height + x) = a;
    a = RAM(ent_flags_4a3 + x);
    if ((a & 0x80) == 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = 0x00;
    RAM(tmp_c7) = a;
    m->a = a; m->x = x; m->y = y;
    b0_clear_entity_collision_buffer(m);
    return;
    m->a = a; m->x = x; m->y = y;
}

/* loc_f2b0 (bank 0 $F2B0-$F2B2) */
void b0_despawn_entity_f2b0(M6 *m)
{
    b0_clear_entity_collision_buffer(m);
}

/* update_stage2_ship_entity_timer_and_state (bank 0 $F2B3-$F2CE) */
void b0_update_stage2_ship_entity_timer_and_state(M6 *m)
{
    uint8_t a, x = m->x, c = m->c, z = 0, n = 0, tmp;
    a = 0x09;
    RAM(ent_sprite_frame + x) = a;
    tmp = (uint8_t)(RAM(ent_timer_584 + x) - 1);
    RAM(ent_timer_584 + x) = tmp;
    z = (tmp == 0);
    if (z) {
        m->a = a;
        b0_loc_f2b0(m);
        return;
    }
    a = RAM(ent_flags_4a3 + x);
    a &= 0x03;
    if (a == 0) {
        m->a = a;
        b0_update_entity_z_and_decrement_state(m);
        return;
    }
    m->c = c;
    b0_decrement_entity_z_and_fall_threshold(m);
    c = m->c;
    a = 0x65;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->c = c; m->z = z; m->n = n;
    b0_e_9476(m);
}

/* loc_f2cf (bank 0 $F2CF-$F311) */
void b0_check_stage2_pickup_or_hazard_hit_f2cf(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    uint8_t stk[16];
    int sp = 0;
    a = RAM(unknown_00cb);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_f346(m);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_sub_8f6a(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->y = y; m->z = z; m->n = n;
    b0_get_entity_flag_from_game_timer_bit(m);
    a = m->a; y = m->y; z = m->z; n = m->n;
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_f334(m);
        return;
    }
    a = 0x10;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_calc_entity_xy_diff_and_check_lives(m);
    a = m->a; c = m->c; z = m->z; n = m->n; v = m->v;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_f334(m);
        return;
    }
    a = 0x08;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_calc_entity_vertical_distance_and_call_handler(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_f334(m);
        return;
    }
    a = RAM(ent_z + y);
    tmp = 0x5C;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_f334(m);
        return;
    }
    a = 0x01;
    RAM(ent_vel_y + y) = a;
    RAM(ent_field_4d0 + y) = a;
    RAM(unknown_03be + y) = 0x30;
    RAM(tmp_97) = y;
    a = 0xB5;
    m->a = a; m->x = x; m->c = c; m->v = v;
    b0_sub_9468(m);
    x = m->x;
    y = RAM(ent_field_593 + x);
    a = RAM(ent_x_hi + y);
    stk[sp++] = a;
    tmp = 0x01;
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    tmp = 0x0A;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (!c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_f314(m);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_code_f312(m);
}

/* update_stage6_entity_state_and_call_handlers (bank 0 $F31D-$F32C) */
void b0_update_stage6_entity_state_and_call_handlers(M6 *m) {
    // Evaluate entity status and velocity
    b0_e_8eab(m);
    b0_sub_f4ad(m);
    
    // Determine if the entity requires special processing
    b0_sub_ef4a(m);
    
    if (m->z) {
        // Pass command code and handle entity
        m->a = 0x25;
        b0_sub_9470(m);
        return;
    }
    
    // Handle standard entity update
    b0_e_f2af(m);
}

/* loc_f32d (bank 0 $F32D-$F3CA) */
void b0_update_stage6_walker_or_boss_ai_f32d(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, z = m->z, n = m->n, v = m->v, tmp;
    unsigned sum;
    do {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_update_stage6_entity_state_and_call_handlers(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = 0x7F;
        if (a != 0)
            goto L_F36D;
        if (RAM(ent_sprite_frame + x) != 0) {
            if ((RAM(ent_flags_4a3 + x) & 0x80) == 0)
                goto L_F346;
            y = RAM(ent_field_593 + x);
            RAM(ent_x_hi + y) = 0x00;
        }
L_F346:
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_dfcf(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        RAM(ent_flags_4b2 + x) = 0x40;
        RAM(ent_hp + x) = 0x0F;
        a = RAM(ent_counter_4df + x);
        if (a != 0) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
            b0_loc_f3e3(m);
            return;
        }
        a = RAM(level_load_step);
        tmp = 0x09;
        c = (a >= tmp);
        z = (a == tmp);
        n = (((uint8_t)(a - tmp)) >> 7) & 1;
    } while (z);
    a = RAM(game_timer);
    a &= 0x03;
    RAM(ent_flags_4a3 + x) = a;
    RAM(ent_field_50c + x) = RAM(ent_x + x);
    a = 0x27;
L_F36D:
    m->a = a; m->x = x;
    b0_sub_a702(m);
    a = RAM(ent_field_548 + x);
    tmp = 0x40;
    c = (a >= tmp);
    if (!c) {
        a = RAM(level_load_step);
        a ^= 0x06;
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_f3dc(m);
            return;
        }
        tmp = RAM(ent_x + x);
        tmp >>= 1;
        RAM(ent_x + x) = tmp;
        tmp = RAM(ent_x + x);
        c = (tmp >> 7) & 1;
        tmp = (uint8_t)(tmp << 1);
        RAM(ent_x + x) = tmp;
        z = (tmp == 0);
        n = (tmp >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_a4f0(m);
        a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_update_stage6_entity_state_and_call_handlers(m);
        return;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_loc_f3e3(m);
        return;
    }
    RAM(ent_counter_4df + x) = a;
    RAM(ent_flags_4a3 + x) = 0x00;
    a = 0x18;
    z = (a == 0);
    RAM(ent_field_548 + x) = a;
    m->x = x; m->c = c; m->z = z;
    b0_scan_entity_flags(m);
    x = m->x; c = m->c; z = m->z;
    if (z) {
        RAM(tmp_1e) = x;
        y = RAM(player_1_input);
        m->x = x; m->y = y;
        b0_swap_entity_fields_between_players(m);
        a = 0x01;
        m->a = a; m->x = x;
        b0_init_player_state_and_direction(m);
        x = m->x;
    }
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_f4a3(m);
    x = m->x; c = m->c; v = m->v;
    a = RAM(ent_timer_584 + x);
    m->a = a; m->x = x;
    b0_sub_a702(m);
    y = RAM(ent_field_593 + x);
    a = RAM(ent_is_boss + y);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_code_f3e0(m);
        return;
    }
    a = RAM(ent_vel_y + x);
    tmp = 0x03;
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    a &= 0x80;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_f3ce(m);
        return;
    }
    a = RAM(ent_speed + x);
    tmp = 0xFF;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (!c) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        b0_update_entity_speed_and_decrement_cooldown(m);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_code_f3cb(m);
}

/* update_entity_speed_and_decrement_cooldown (bank 0 $F3CD-$F3DC) */
void b0_update_entity_speed_and_decrement_cooldown(M6 *m) {
    // Rotate accumulator right through carry into entity speed
    uint8_t rotated = (m->a >> 1) | (m->c << 7);
    RAM(ent_speed + m->x) = rotated;

    // Set velocity Y and state to 5
    m->a = 5;
    RAM(ent_vel_y + m->x) = m->a;
    RAM(ent_state_575 + m->x) = m->a;

    // Decrement entity field counter (8-bit wraparound)
    RAM(ent_field_548 + m->x) = RAM(ent_field_548 + m->x) - 1;
}

/* sub_f3dd (bank 0 $F3DD-$F3DF) */
void b0_jump_walker_fall_check_f48c(M6 *m)
{
    b0_loc_f48c(m);
}

/* loc_f3e3 (bank 0 $F3E3-$F48B) */
void b0_update_walker_or_abobo_charge_f3e3(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    a = RAM(ent_player_dir + x);
    if (a != 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_f3dd(m);
        return;
    }
    a = RAM(ent_field_50c + x);
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    a = 0xB0;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!c)
        goto L_F404;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_a4f3(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = 0xD0;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_a4ed(m);
    x = m->x; y = m->y; v = m->v;
    a = RAM(level_load_step);
    tmp = 0x05;
    c = (a >= tmp);
    z = (a == tmp);
    if (!z)
        goto L_F420;
L_F3FE:
    m->x = x; m->c = c; m->v = v;
    b0_calc_entity_z_offset_and_clear_if_low(m);
    c = m->c; v = m->v;
    goto L_F413;
L_F404:
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8ec7(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_a4f0(m);
    x = m->x; y = m->y; v = m->v;
    a = RAM(level_load_step);
    tmp = 0x05;
    c = (a >= tmp);
    z = (a == tmp);
    if (z)
        goto L_F3FE;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_89ad(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
L_F413:
    a = RAM(ent_height + x);
    if (a == 0) {
        RAM(ent_field_4d0 + x) = a;
        RAM(ent_vel_y + x) = 0x03;
    }
L_F420:
    a = RAM(ent_field_548 + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_f3d9(m);
        return;
    }
    m->a = a; m->y = y; m->z = z; m->n = n;
    b0_get_entity_flag_from_game_timer_bit(m);
    a = m->a; y = m->y; z = m->z; n = m->n;
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_f3dc(m);
        return;
    }
    a = 0x0E;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_calc_entity_xy_diff_and_check_lives(m);
    a = m->a; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_sub_cca1(m);
    a = m->a; c = m->c; z = m->z; n = m->n; v = m->v;
    if (c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_f3dc(m);
        return;
    }
    a = 0x06;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_calc_entity_vertical_distance_and_call_handler(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_f3dc(m);
        return;
    }
    a = RAM(ent_pos_x + x);
    a &= 0x80;
    RAM(ent_move_dir + x) = a;
    a = y;
    RAM(ent_field_593 + x) = a;
    RAM(ent_field_0098) = y;
    a = RAM(ent_sprite_frame + x);
    tmp = 0x2C;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        RAM(ent_action_flag + 14 + y) = 0x05;
        a = 0xD0;
        if (a != 0)
            goto L_F47C;
    }
    tmp = 0x2D;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        RAM(ent_hp + y) = 0x2F;
        RAM(player_hit_cnt)++;
        a = 0xCC;
        if (a != 0)
            goto L_F47C;
    }
    tmp = 0xFE;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        a = 0x13;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_91ca(m);
        y = m->y; c = m->c; v = m->v;
        x = RAM(player_1_input);
        if (x != 0)
            goto L_F481;
    }
    a = 0x10;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_91ca(m);
    y = m->y; c = m->c; v = m->v;
    a = 0xCE;
L_F47C:
    x = RAM(ent_field_0098);
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_load_player_action_data_and_decrement_timer(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
L_F481:
    a = 0x40;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ent_player_dir + x) = a;
    RAM(ent_speed + x) = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_f3d1(m);
}

/* loc_f48c (bank 0 $F48C-$F49C) */
void b0_update_walker_air_velocity_f48c(M6 *m) {
    b0_sub_a4eb(m);
    b0_sub_bf3b(m);

    // Load the entity's Y velocity and add 3
    uint8_t vel = RAM(ent_vel_y + m->x);
    vel += 3;
    m->a = vel;

    // Branch based on the sign of the new velocity (BPL checks bit 7)
    if ((m->a & 0x80) == 0) {
        b0_e_f4bf(m);
    } else {
        b0_e_d5cd(m);
    }
}

/* sub_f4a3 (bank 0 $F4A3-$F4AC) */
void b0_play_sfx_5b_and_04(M6 *m) {
    m->a = 0x5B;
    b0_e_9476(m);
    m->a = 0x04;
    b0_sub_9468(m);
    return;
}

/* calc_entity_z_offset_and_clear_if_low (bank 0 $F4AD-$F4BF) */
void b0_calc_entity_z_offset_and_clear_if_low(M6 *m) {
    uint8_t val = RAM(ent_z + m->x);
    if (val >= 0x40) {
        m->a = val - 0x40;
        m->c = 1;
        RAM(unknown_0476 + m->x) = m->a;
    } else {
        RAM(ent_z + m->x) = 0x40;
        m->a = 0x00;
        m->c = 0;
        RAM(unknown_0476 + m->x) = 0x00;
    }
}

/* sub_f4c0 (bank 0 $F4C0-$F4CF) */
void b0_drop_held_weapon_preserve_slot(M6 *m) {
    m->y = RAM(player_1_input);
    RAM(tmp_87) = m->y;
    RAM(player_1_input) = m->x;
    b0_e_ecd4(m);
    m->x = RAM(player_1_input);
    m->y = RAM(tmp_87);
    RAM(player_1_input) = m->y;
}

/* update_stage1_ship_entity_timer_and_flags (bank 0 $F514-$F560) */
void b0_update_stage1_ship_entity_timer_and_flags(M6 *m)
{
    uint8_t a, x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(camera_x_lo);
    a ^= 0x02;
    RAM(camera_x_lo) = a;
    x = 0x21;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_9f6a(m);
    x = m->x; y = m->y; c = m->c;
    m->x = x; m->c = c;
    b0_scan_entity_flags(m);
    x = m->x; c = m->c;
    a = RAM(zp_temp_1b);
    tmp = 0x04;
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    m->a = a; m->x = x; m->c = c;
    b0_set_ent_x_from_camera_plus_a(m);
    c = m->c;
    a = RAM(tmp_1c);
    tmp = 0x1E;
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ent_y + x) = a;
    m->c = c; m->v = v;
    b0_sub_8624(m);
    c = m->c; v = m->v;
    a = RAM(game_timer);
    if ((uint8_t)(a & 0x07) == 0) {
        RAM(tmp_1d) = x;
        m->c = c; m->v = v;
        b0_sub_8624(m);
        c = m->c; v = m->v;
        a = 0x02;
        m->a = a; m->x = x;
        b0_init_player_state_and_direction(m);
        x = RAM(tmp_1d);
        m->c = c; m->v = v;
        b0_sub_8624(m);
        c = m->c; v = m->v;
        RAM(ent_facing_dir_2 + x) = 0x20;
        a = 0x55;
        z = (a == 0);
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->v = v;
        b0_sub_9468(m);
        x = m->x; y = m->y; c = m->c; z = m->z; v = m->v;
        if (!z)
            goto L_F559;
    }
    a = 0x04;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_d5cf(m);
    x = m->x;
L_F559:
    a = 0x01;
    m->a = a; m->x = x; m->y = y; m->v = v;
    b0_step_entity_anim_script(m);
    x = m->x; y = m->y;
    a = 0x01;
    m->a = a; m->x = x; m->y = y;
}

/* loc_f561 (bank 0 $F561-$F57F) */
void b0_update_stage1_boss_fade_and_script_f561(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    if (RAM(unknown_04fd + x) == 0) {
        a = 0x44;
        m->a = a; m->x = x; m->c = c;
        b0_clear_entity_flag_bit5_and_reset_fields(m);
        c = m->c;
    }
    a = RAM(unknown_00bf);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xF559);
        return;
    }
    m->x = x; m->y = y; m->v = v;
    b0_reset_players_links_and_anim(m);
    x = m->x; y = m->y; v = m->v;
    a = RAM(ent_timer_584 + x);
    tmp = 0xE0;
    c = (a >= tmp);
    if (c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_update_stage1_ship_entity_timer_and_flags(m);
        return;
    }
    a = RAM(game_timer);
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xF559);
        return;
    }
    if (!c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_update_stage1_ship_entity_timer_and_flags(m);
        return;
    }
    m->a = a; m->x = x; m->y = y;
    b0_unknown_f580(m);
}

/* unknown_f580 (bank 0 $F580-$F592) */
void b0_set_boss_active_flag_c7_and_sfx_cf(M6 *m) {
    // Always initialize the temporary counter.
    RAM(tmp_c7) = 1;

    // Check the stage 2 timer value.
    uint8_t val = RAM(unknown_00cf);
    if (val == 0x3C || val == 0x04) {
        // Reset it to 8 if it matches either expected value.
        RAM(unknown_00cf) = 8;
    }
}

/* sub_f593 (bank 0 $F593-$F59C) */
void b0_queue_boss_hit_sfx_51_and_53(M6 *m) {
    // Pass 0x51 to the callback routine
    m->a = 0x51;
    b0_sub_ecb6(m);

    // Pass 0x53 to the main routine and tail-jump to it
    m->a = 0x53;
    b0_sub_9468(m);
    return;
}

/* loc_f59d (bank 0 $F59D-$F5CA) */
void b0_init_or_tick_abobo_boss_entry_f59d(M6 *m) {
    b0_sub_f580(m);
    
    m->a = RAM(unknown_03d1 + m->x);
    m->z = (m->a == 0);
    m->n = (m->a >> 7);
    
    if (m->z == 0) {
        m->y = 0x1E;
        m->z = 0;
        m->n = 0;
        RAM(scroll_gate) = m->y;
        
        m->a = RAM(tmp_84 + m->x);
        m->z = (m->a == 0);
        m->n = (m->a >> 7);
        
        if (m->n) {
            b0_loc_f561(m);
            return;
        }
        if (m->z) {
            b0_sub_f5ce(m);
            return;
        }
        b0_code_f5cb(m);
        return;
    }
    
    bus_write(m, 0x2000, m->a);
    bus_write(m, 0x2001, m->a);
    
    b0_sub_f6ef(m);
    b0_sub_ec51(m);
    
    m->a = 0xB0;
    m->z = 0;
    m->n = 1;
    RAM(ent_state + m->x) = m->a;
    
    m->a = 0x48;
    m->z = 0;
    m->n = 0;
    RAM(ent_player_dir + m->x) = m->a;
    
    m->a = 0x00;
    m->z = 1;
    m->n = 0;
    
    b0_e_f860(m);
    return;
}

/* update_stage1_ship_entity_state (bank 0 $F5CE-$F6AB) */
void b0_update_stage1_ship_entity_state(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    RAM(tmp_c7)++;
    a = RAM(ent_sprite_frame + x);
    tmp = 0xD7;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (!c)
        goto L_F61D;
    a = RAM(ent_field_000c);
    a &= 0x02;
    c = a & 1;
    a >>= 1;
    tmp = 0xD7;
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    m->a = a; m->x = x;
    b0_sub_a702(m);
    RAM(ent_move_dir + x) = 0xB0;
    a = 0x60;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8f6d(m);
    x = m->x; y = m->y;
    a = RAM(ent_flags_4a3 + x);
    if ((a & 0x80) == 0) {
        a = 0x20;
        RAM(ent_flags_4a3 + x) = a;
        m->a = a; m->x = x; m->y = y;
        return;
    }
    RAM(unknown_00da)--;
    m->a = a; m->x = x; m->y = y;
    b0_clear_entity_collision_buffer(m);
    return;
L_F5FB:
    a = 0x68;
    m->a = a; m->x = x; m->c = c; m->v = v;
    b0_set_ent_x_from_camera_plus_a(m);
    c = m->c; v = m->v;
    a = 0x00;
    RAM(ent_height + x) = a;
    RAM(ent_y_hi + x) = a;
    RAM(ent_z_hi + x) = a;
    RAM(ent_vel_y + x) = 0xFE;
    a = 0xD7;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ent_field_4d0 + x) = a;
    RAM(ent_z + x) = a;
    RAM(ent_y + x) = a;
    if (!z) {
        m->a = a; m->x = x; m->y = y;
        b0_sub_a702(m);
        return;
    }
L_F61D:
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_sub_a5b0(m);
    a = m->a; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_9c4e(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    if (RAM(ent_field_548 + x) == 0)
        goto L_F689;
    y = RAM(ent_player_dir + x);
    if (y != 0) {
        tmp = 0xC0;
        c = (y >= tmp);
        z = (y == tmp);
        if (z)
            goto L_F667;
        a = 0xF0;
        tmp = RAM(ent_state_575 + x);
        c = (a >= tmp);
        z = (a == tmp);
        if (!z) {
            RAM(ent_state_575 + x) = a;
            m->x = x; m->y = y; m->c = c; m->v = v;
            b0_sub_f593(m);
            x = m->x; y = m->y; c = m->c; v = m->v;
        }
        if ((RAM(ent_flags_4a3 + x) & 0x80) != 0)
            goto L_F5FB;
        a = RAM(ent_vel_y + x);
        tmp = 0x04;
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum < 0x100);
        a = (uint8_t)sum;
        if (!c)
            RAM(ent_vel_y + x) = 0x04;
        a = 0xF0;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_9d79(m);
        c = m->c;
        a = 0xE0;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_a4ed(m);
        x = m->x; y = m->y;
        RAM(ent_height + x) = 0x00;
        a = RAM(game_timer);
        c = (a >> 7) & 1;
        a = (uint8_t)(a << 1);
        m->a = a; m->x = x; m->y = y; m->c = c;
        b0_update_entity_x_and_call_handlers(m);
        x = m->x; y = m->y;
        goto L_F684;
    }
L_F667:
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_process_entity_state_and_handle_death(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_process_entity_state_and_handle_death(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = 0xE0;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_9d79(m);
    c = m->c;
    RAM(ent_player_dir + x) = RAM(ent_state_575 + x);
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_check_stage1_ship_entity_speed(m);
    x = m->x;
    a = 0xD2;
    y = RAM(ent_field_548 + x);
    if (y < 0x36) {
        m->a = a; m->x = x; m->y = y;
        b0_sub_a702(m);
        return;
    }
L_F684:
    a = 0xD5;
    m->a = a; m->x = x; m->y = y;
    b0_sub_a702(m);
    return;
L_F689:
    a = RAM(ent_player_dir + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        if (n)
            RAM(ent_player_dir + x)--;
        tmp = RAM(ent_state_575 + x);
        c = tmp & 1;
        tmp >>= 1;
        RAM(ent_state_575 + x) = tmp;
        RAM(ent_flags_4b2 + x) = 0x40;
        m->x = x; m->y = y;
        b0_sub_dc7a(m);
        y = m->y;
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_check_stage1_ship_entity_speed(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        if ((RAM(ent_player_dir + x) & 0x80) != 0)
            goto L_F684;
        a = 0xD6;
        if (a != 0) {
            m->a = a; m->x = x; m->y = y;
            b0_sub_a702(m);
            return;
        }
    }
    a = 0x10;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_update_entity_hp_and_call_handler(m);
}

/* update_entity_hp_and_call_handler (bank 0 $F6AC-$F6B8) */
void b0_update_entity_hp_and_call_handler(M6 *m) {
    // Store the current accumulator value as the entity's facing direction
    RAM(ent_facing_dir + m->x) = m->a;

    // Load the entity's status byte into the accumulator
    uint8_t status = RAM(unknown_04fd + m->x);
    m->a = status;

    // If the status is zero, handle the zero-state routine and exit
    if (status == 0) {
        b0_loc_f6c2(m);
        return;
    }

    // Otherwise, set accumulator to 1 and proceed to the main routine
    m->a = 1;
    b0_sub_a473(m);
    return;
}

/* sub_f6b9 (bank 0 $F6B9-$F6C1) */
void b0_face_target_and_step_boss_anim_f6b9(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, z = m->z, n = m->n, v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_clear_entity_flag_and_calc_x_distance(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_a4e0(m);
    a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_f6ef(m);
}

/* update_entity_hp_and_call_handlers (bank 0 $F6C2-$F6EE) */
void b0_update_entity_hp_and_call_handlers(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(ent_timer_584 + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_sub_f6b9(m);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_fac7(m);
    a = m->a; x = m->x; v = m->v;
    a = (uint8_t)(a << 1);
    c = a & 1;
    a >>= 1;
    y = a;
    a = 0x28;
    z = (a == 0);
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->v = v;
    b0_calc_entity_xy_diff_and_check_lives(m);
    a = m->a; c = m->c; z = m->z; v = m->v;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_f6ef(m);
        return;
    }
    a = 0x04;
    z = (a == 0);
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->v = v;
    b0_calc_entity_vertical_distance_and_call_handler(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; v = m->v;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_f6ef(m);
        return;
    }
    a = RAM(ent_field_5a2 + x);
    if (a == 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_f6ef(m);
        return;
    }
    a = RAM(ent_hp + y);
    a &= 0x04;
    tmp = 0x46;
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(zp_temp_1b) = a;
    y = 0x48;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_update_entity_move_dir_and_state_from_facing(m);
    a = m->a; y = m->y; c = m->c; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_f6ef(m);
}

/* sub_f6ef (bank 0 $F6EF-$F6F7) */
void b0_offset_boss_frame_plus_21(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, v = m->v, tmp;
    unsigned sum;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_faec(m);
    a = m->a; x = m->x; y = m->y;
    tmp = 0x21;
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    m->a = a; m->x = x; m->y = y; m->c = c;
    b0_sub_a702(m);
}

/* check_stage1_ship_entity_speed (bank 0 $F6F8-$F718) */
void b0_check_stage1_ship_entity_speed(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    a = 0x90;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_sub_a4e2(m);
    x = m->x; y = m->y; v = m->v;
    a = RAM(ent_flags_4b2 + x);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    n = (a >> 7) & 1;
    if (!n) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
    a = RAM(ent_height + x);
    if (a != 0) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
    y = RAM(ent_speed + x);
    if (y == 0) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
    y = RAM(ent_timer_584 + x);
    if (y == 0)
        RAM(ent_speed + x) = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_ef7d(m);
    a = m->a; x = m->x; y = m->y; c = m->c;
    m->a = a; m->x = x; m->y = y; m->c = c;
}

/* loc_f719 (bank 0 $F719-$F784) */
void b0_spawn_stage3_falling_rock_f719(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(camera_y_hi);
    a ^= 0x1A;
    if (a == 0) {
        m->a = a; m->x = x; m->y = y;
        b0_clear_entity_collision_buffer(m);
        return;
    }
    RAM(ent_timer_584 + x)++;
    a = RAM(ent_timer_584 + x);
    a ^= 0x1A;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_f718(m);
        return;
    }
    RAM(ent_timer_584 + x) = a;
    m->a = a; m->x = x; m->c = c;
    b0_scan_entity_flags(m);
    a = m->a; x = m->x; c = m->c;
    y = RAM(player_1_input);
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_efb9(m);
    x = m->x; y = m->y; c = m->c;
    a = 0xEC;
    tmp = RAM(camera_y_lo);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ent_z + x) = a;
    a = 0x3F;
    tmp = RAM(camera_y_hi);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ent_z_hi + x) = a;
    m->a = a; m->c = c;
    b0_sub_8624(m);
    a = m->a;
    c = a & 1;
    a >>= 1;
    tmp = 0x40;
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ent_x + x) = a;
    RAM(ent_pos_x + x) = a;
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    a &= 0x80;
    RAM(ent_move_dir + x) = a;
    m->a = a; m->c = c;
    b0_sub_8624(m);
    a = m->a;
    a &= 0x03;
    RAM(ent_flags_4a3 + x) = a;
    c = 0;
    a &= 0x01;
    tmp = 0xFC;
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ent_vel_y + x) = a;
    m->a = a; m->c = c;
    b0_sub_8624(m);
    a = m->a;
    a >>= 1;
    c = a & 1;
    a >>= 1;
    tmp = 0x18;
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ent_speed + x) = a;
    a &= 0x03;
    RAM(ent_field_5a2 + x) = a;
    RAM(ent_field_3c2 + x) = 0x4E;
    a = RAM(unknown_00e6);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!n) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_f718(m);
        return;
    }
    a = 0xA3;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_9468(m);
    return;
    m->a = a; m->x = x; m->y = y;
    b0_clear_entity_collision_buffer(m);
}

/* update_stage3_shaft_entity_flag_and_call_handler (bank 0 $F789-$F7A9) */
void b0_update_stage3_shaft_entity_flag_and_call_handler(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, z = m->z, n = m->n, v = m->v;
    a = RAM(ent_sprite_frame + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        a = RAM(ent_flags_4a3 + x);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!n)
            goto L_IN_F789_DFDE;
        m->a = a; m->x = x; m->y = y;
        b0_clear_entity_collision_buffer(m);
        return;
    }
L_IN_F789_DFDE:
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_9c4e(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_sub_8f6a(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_sub_8a22(m);
    a = m->a; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8f0a(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_check_stage3_shaft_z_flag_and_call_handler(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_check_stage3_shaft_z_flag_and_call_handler(m);
    x = m->x; c = m->c; v = m->v;
    y = RAM(ent_field_5a2 + x);
    if (((0x85 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xF700 | ((0x85 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xF785 + y));
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x;
    b0_sub_a702(m);
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_loc_c313(m);
}

/* sub_f7aa (bank 0 $F7AA-$F820) */
void b0_update_stage3_barrier_hazard_f7aa(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(ent_sprite_frame + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        a = RAM(ent_flags_4a3 + x);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!n)
            goto L_IN_F7AA_DFDE;
        m->a = a; m->x = x; m->y = y;
        b0_clear_entity_collision_buffer(m);
        return;
    }
L_IN_F7AA_DFDE:
    a = RAM(level_load_step);
    a ^= 0x02;
    if (a != 0)
        a = 0xE8;
    RAM(zp_temp_1b) = a;
    tmp = RAM(ent_y + x);
    c = (a >= tmp);
    z = (a == tmp);
    if (!z) {
        RAM(ent_counter_4df + x) = RAM(ent_y + x);
        RAM(ent_y + x) = RAM(zp_temp_1b);
    }
    if (RAM(ent_player_dir + x) == 0) {
        a = RAM(ent_hp + x);
        a ^= 0x80;
        RAM(ent_hp + x) = a;
        RAM(ent_player_dir + x) = RAM(ent_counter_4df + x);
        a = 0x17;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_load_player_action_data_and_decrement_timer(m);
        y = m->y; c = m->c; v = m->v;
        x = RAM(player_1_input);
    }
    RAM(ent_speed + x) = RAM(ent_timer_584 + x);
    RAM(ent_player_dir + x)--;
    a = RAM(ent_hp + x);
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    n = (a >> 7) & 1;
    RAM(tmp_87) = a;
    if (n)
        goto L_F814;
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_c100(m);
    y = m->y; c = m->c; v = m->v;
L_F7F6:
    a = 0x10;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_e094(m);
    x = m->x; y = m->y; v = m->v;
    a = RAM(game_timer);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_cc01(m);
    a = m->a; x = m->x; c = m->c;
    tmp = 0x9E;
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    tmp = RAM(tmp_87);
    c = (tmp >> 7) & 1;
    tmp = (uint8_t)(tmp << 1);
    RAM(tmp_87) = tmp;
    if (!c) {
        tmp = 0x02;
        sum = (unsigned)a + tmp + c;
        a = (uint8_t)sum;
    }
    y = RAM(level_load_step);
    tmp = 0x09;
    c = (y >= tmp);
    z = (y == tmp);
    if (!z) {
        m->a = a; m->x = x; m->y = y;
        b0_sub_a702(m);
        return;
    }
    tmp = 0x4D;
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    a = (uint8_t)sum;
    m->a = a; m->x = x; m->y = y;
    b0_sub_a702(m);
    return;
L_F814:
    a = RAM(ent_timer_584 + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (c) {
        a ^= 0xFF;
        z = (a == 0);
        n = (a >> 7) & 1;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8f17(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    goto L_F7F6;
}

/* loc_f821 (bank 0 $F821-$F833) */
void b0_animate_spark_palette_flash_f821(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0;
    a = RAM(ent_sprite_frame + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        a = RAM(ent_flags_4a3 + x);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!n)
            goto L_IN_F821_DFDE;
        m->a = a; m->x = x; m->y = y;
        b0_clear_entity_collision_buffer(m);
        return;
    }
L_IN_F821_DFDE:
    m->c = c;
    b0_sub_8624(m);
    a = RAM(game_timer);
    a &= 0x03;
    RAM(ent_flags_4a3 + x) = a;
    a = RAM(ent_timer_584 + x);
    m->a = a; m->x = x; m->y = y;
    b0_sub_a702(m);
}

/* sub_f838 (bank 0 $F838-$F94F) */
void b0_update_shadow_boss_or_rat_ship_ai_f838(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    uint8_t stk[16];
    int sp = 0;
    RAM(camera_x_lo) = 0xF2;
    a = RAM(ent_sprite_frame + x);
    if (a == 0) {
        bus_write(m, 0x2000, a);
        bus_write(m, 0x2001, a);
        a = 0x10;
        RAM(ent_player_action + x) = a;
        RAM(tmp_c7) = a;
        a = 0xC0;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x;
        b0_sub_a702(m);
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_ec6e(m);
        y = m->y; c = m->c; v = m->v;
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_clear_entity_flag_and_calc_x_distance(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = 0x02;
        stk[sp++] = a;
        a = 0x0D;
        if (a == 0) {
            stk[sp++] = a;
            a = 0x07;
        }
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_play_music_track(m);
        x = m->x; y = m->y; v = m->v;
        a = stk[--sp];
        RAM(zp_temp_1b) = a;
        tmp = 0x04;
        c = (a >= tmp);
        if (!c) {
            a = 0x40;
            z = (a == 0);
            n = (a >> 7) & 1;
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_84b5(m);
            v = m->v;
        }
        y = 0x01;
        a = RAM(level_load_step);
        tmp = 0x09;
        c = (a >= tmp);
        z = (a == tmp);
        if (!z)
            y = 0x05;
        x = 0x0C;
        z = (x == 0);
        n = (x >> 7) & 1;
        m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
        far_call(m, y, x);
        a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0x85F1);
        return;
    }
    a = RAM(ent_state_575 + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_9c4e(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = 0xC0;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_fa57(m);
        a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
        if (c) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
            b0_init_entity_state_and_call_input_handler(m);
            return;
        }
        a = RAM(ent_height + x);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!z) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
        RAM(ent_player_dir + x) = a;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_f90f(m);
        a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_init_entity_state_and_call_input_handler(m);
        return;
        m->a = a; m->x = x; m->y = y;
        return;
    }
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_clear_entity_speed_bit_and_init_state(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = RAM(ent_player_action + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z)
        goto L_F8EF;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_reset_players_links_and_anim(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_a4e0(m);
    x = m->x; y = m->y; v = m->v;
    a = 0x72;
    tmp = RAM(ent_z + x);
    c = (a >= tmp);
    if (!c) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    RAM(ent_z + x) = a;
    RAM(ent_vel_y + x) = 0xFF;
    y = 0x01;
    a = RAM(game_timer);
    m->a = a; m->x = x; m->y = y;
    b0_sub_dc6e(m);
    y = RAM(unknown_04fd + x);
    if (y != 0)
        goto L_F8D3;
    RAM(ent_player_action + x)--;
    a = 0xDA;
L_F8D0:
    m->a = a; m->x = x; m->c = c;
    b0_clear_entity_flag_bit5_and_reset_fields(m);
    c = m->c;
L_F8D3:
    a = 0x01;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    jump_to(m, 0xA475);
    return;
L_F8D8:
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_a4e0(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_9c5b(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = RAM(unknown_04fd + x);
    if (a != 0)
        goto L_F8D3;
    tmp = (uint8_t)(RAM(ent_counter_4df + x) - 1);
    RAM(ent_counter_4df + x) = tmp;
    z = (tmp == 0);
    if (!z) {
        a = 0xC4;
        if (a != 0)
            goto L_F8D0;
    }
    RAM(ent_player_dir + x) = a;
L_F8EF:
    a = RAM(ent_player_dir + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (n)
        goto L_F8D8;
    m->x = x;
    b0_sub_9718(m);
    a = 0x03;
    y = RAM(unknown_04fd + x);
    z = (y == 0);
    n = (y >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xA475);
        return;
    }
    a = RAM(ent_timer_584 + x);
    a >>= 1;
    c = a & 1;
    a >>= 1;
    tmp = 0x40;
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ent_speed + x) = a;
    m->a = a; m->c = c; m->v = v;
    b0_sub_8624(m);
    a = m->a; c = m->c; v = m->v;
    a &= 0x3F;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z) {
        m->a = a; m->c = c; m->v = v;
        b0_sub_8624(m);
        a = m->a; v = m->v;
        y = RAM(ent_timer_584 + x);
        tmp = 0x90;
        c = (y >= tmp);
        if (c) {
            c = (a >> 7) & 1;
            a = (uint8_t)(a << 1);
        }
        a &= 0x07;
        z = (a == 0);
        n = (a >> 7) & 1;
        if (z) {
            RAM(ent_player_dir + x)--;
            m->a = a; m->c = c;
            b0_sub_8624(m);
            a = m->a; c = m->c;
            a &= 0x10;
            tmp = 0x04;
            sum = (unsigned)a + tmp + c;
            v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
            c = (sum > 0xFF);
            a = (uint8_t)sum;
            RAM(ent_counter_4df + x) = a;
            a = 0x57;
            z = (a == 0);
            n = (a >> 7) & 1;
            if (!z)
                goto L_F8D0;
        }
        m->a = a; m->x = x; m->c = c; m->z = z; m->n = n;
        b0_toggle_entity_move_dir_and_set_flags(m);
        a = m->a; c = m->c; z = m->z; n = m->n;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_ec6e(m);
        a = m->a; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_a4e0(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_clear_entity_flag_and_calc_x_distance(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_9c4e(m);
    x = m->x; y = m->y; c = m->c; z = m->z;
    m->x = x; m->y = y; m->c = c; m->z = z;
    b0_sub_97a3(m);
    x = m->x; y = m->y;
    a = RAM(ent_speed + x);
    c = a & 1;
    a >>= 1;
    tmp = 0x08;
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_ec42(m);
    y = m->y;
    if (((0x34 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xF800 | ((0x34 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xF834 + y));
    m->a = a; m->x = x; m->y = y;
    b0_sub_a702(m);
}

/* loc_f950 (bank 0 $F950-$FA02) */
void b0_update_stage5_boss_projectile_ai_f950(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    a = RAM(ent_sprite_frame + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        a = RAM(ent_flags_4a3 + x);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!n)
            goto L_IN_F950_DFDE;
        m->a = a; m->x = x; m->y = y;
        b0_clear_entity_collision_buffer(m);
        return;
    }
L_IN_F950_DFDE:
    a = RAM(ent_hp + x);
    tmp = RAM(game_timer);
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    a &= RAM(ent_timer_584 + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_cbff(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_9e52(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = 0x10;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xE094);
        return;
        m->a = a; m->x = x; m->y = y;
        b0_sub_a702(m);
        return;
    }
    a = 0x00;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z) {
        m->a = a; m->x = x; m->y = y;
        b0_sub_a702(m);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_9277(m);
    c = m->c;
    RAM(tmp_c7) = 0xFF;
    if (RAM(ent_timer_584 + x) == 0) {
        a = 0xF0;
        RAM(ent_move_dir + x) = a;
        c = a & 1;
        a >>= 1;
        RAM(ent_speed + x) = a;
        a = RAM(ent_flags_4a3 + x);
        if ((a & 0x80) != 0) {
            m->a = a; m->x = x; m->y = y;
            b0_increment_title_screen_stage_and_clear_collision(m);
            return;
        }
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_loc_9491(m);
        y = m->y; c = m->c;
        x = RAM(player_1_input);
        RAM(ent_player_action + x)++;
        a = RAM(ent_player_action + x);
        tmp = 0x50;
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum < 0x100);
        a = (uint8_t)sum;
        if (c) {
            a >>= 1;
            a >>= 1;
            tmp = RAM(unknown_0539 + x);
            sum = (unsigned)a + tmp;
            v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
            c = (sum > 0xFF);
            a = (uint8_t)sum;
            if (!c)
                RAM(unknown_0539 + x) = a;
            a = RAM(unknown_0539 + x);
            z = (a == 0);
            n = (a >> 7) & 1;
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_8f6d(m);
            x = m->x; y = m->y; c = m->c; v = m->v;
            a = RAM(unknown_0539 + x);
            z = (a == 0);
            n = (a >> 7) & 1;
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_8f6d(m);
            return;
        }
        a = 0xCB;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_9468(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = 0x10;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_8f6d(m);
        return;
    }
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_f593(m);
    x = m->x; c = m->c; v = m->v;
    a = 0xBB;
    m->a = a; m->x = x;
    b0_sub_a702(m);
    y = 0x02;
    m->a = a; m->x = x; m->y = y;
    b0_swap_entity_fields_between_players(m);
    a = m->a;
    y = 0x0C;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_update_stage4_entity_position_from_table(m);
    a = m->a; c = m->c; v = m->v;
    x = 0x2D;
    y = 0x03;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
    far_call(m, y, x);
}

/* loc_fa03 (bank 0 $FA03-$FA2A) */
void b0_update_boss_explosion_overlay_fa03(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    tmp = (uint8_t)(RAM(ent_counter_4df + x) - 1);
    RAM(ent_counter_4df + x) = tmp;
    z = (tmp == 0);
    n = (tmp >> 7) & 1;
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_fa31(m);
        return;
    }
    a = RAM(ent_field_593 + x);
    x = a;
    a = 0x17;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_load_player_action_data_and_decrement_timer(m);
    a = m->a; c = m->c;
    x = RAM(player_1_input);
    y = RAM(ent_field_593 + x);
    m->a = a; m->x = x; m->y = y;
    b0_swap_entity_fields_between_players(m);
    a = m->a;
    m->a = a; m->c = c;
    b0_sub_8624(m);
    a = m->a;
    a &= 0x43;
    RAM(ent_flags_4a3 + x) = a;
    a = RAM(ent_field_000c);
    a &= 0x02;
    c = a & 1;
    a >>= 1;
    tmp = 0xB9;
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    m->a = a; m->x = x; m->y = y;
    b0_sub_a702(m);
}

/* increment_title_screen_stage_and_clear_collision (bank 0 $FA2B-$FA33) */
void b0_increment_title_screen_stage_and_clear_collision(M6 *m) {
    // Set accumulator to 0x90 and store it to the unknown variable
    m->a = 0x90;
    RAM(unknown_00da) = m->a;

    // Increment the title screen stage counter (8-bit wraparound)
    RAM(ent_title_screen_stage) += 1;

    // Tail jump to sub_ee43
    b0_sub_ee43(m);
    return;
}

/* update_stage4_space_entity_state_and_flags (bank 0 $FA34-$FA56) */
void b0_update_stage4_space_entity_state_and_flags(M6 *m) {
    uint8_t a = RAM(ent_x_hi + m->x);
    a |= RAM(ent_y_hi + m->x);
    if (a != 0) {
        b0_e_fa31(m);
        return;
    }

    b0_loc_cc3e(m);
    b0_sub_8624(m);

    a = m->a & 0x03;
    a |= RAM(ent_flags_4a3 + m->x);
    RAM(ent_flags_4a3 + m->x) = a;

    b0_sub_944d(m);

    m->y++;
    m->a = m->y;
    RAM(ent_field_593 + m->x) = m->a;

    m->a = 0x01;
    b0_e_c9ea(m);
}

/* sub_fa57 (bank 0 $FA57-$FA6C) */
void b0_set_boss_frame_and_push_if_timer_lt_f0(M6 *m) {
    b0_sub_a702(m);
    
    uint8_t val = RAM(tmp_84 + m->x);
    m->c = (val >= 0xF0);
    if (m->c) return;
    
    m->a = 0xC0;
    b0_e_9d79(m);
    
    m->a = 0x90;
    b0_sub_a4e2(m);
    
    m->c = 0;
}

/* loc_fa6d (bank 0 $FA6D-$FAA6) */
void b0_update_stage5_boss_phase_and_timer_fa6d(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_a5b0(m);
    y = m->y; c = m->c; v = m->v;
    RAM(unknown_003a) = 0x80;
    a = RAM(ent_sprite_frame + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_9c4e(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
    }
    if (RAM(ent_field_548 + x) != 0) {
        a = 0xB6;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_fa57(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        if (!c) {
            a = RAM(ent_height + x);
            z = (a == 0);
            n = (a >> 7) & 1;
            if (!z) {
                m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
                (void)m;
                return;
            }
            if (z) {
                m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
                b0_init_entity_state_and_call_input_handler(m);
                return;
            }
        }
        a = 0x6A;
        RAM(unknown_003a) = a;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_init_entity_state_and_call_input_handler(m);
        return;
    }
    RAM(ent_field_5a2 + x) = 0x10;
    a = RAM(unknown_04fd + x);
    if (a == 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_update_stage5_entity_behavior(m);
        return;
    }
    a = RAM(ent_sprite_frame + x);
    tmp = 0xB4;
    c = (a >= tmp);
    z = (a == tmp);
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_fac4(m);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_loc_faa7(m);
}

/* loc_faa7 (bank 0 $FAA7-$FAC3) */
void b0_step_boss_charge_speed_f0_and_sfx_e8(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    RAM(ent_speed + x) = 0xF0;
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_load_entity_speed_from_table_and_call_handler(m);
    x = m->x; y = m->y; v = m->v;
    a = RAM(ent_flags_4b2 + x);
    if ((a & 0x80) == 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = 0x1C;
    tmp = RAM(ent_field_50c + x);
    c = (a >= tmp);
    if (!c) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    RAM(ent_field_50c + x) = a;
    a = 0xE8;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_9476(m);
    return;
    m->a = a; m->x = x; m->y = y;
}

/* sub_fac4 (bank 0 $FAC4-$FAC6) */
void b0_jump_boss_anim_step_a473(M6 *m) {
    b0_sub_a473(m);
}

/* sub_fac7 (bank 0 $FAC7-$FAD4) */
void b0_calc_boss_target_angle_and_move(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_a492(m);
    x = m->x; v = m->v;
    a = RAM(ent_field_593 + x);
    a = (uint8_t)(a << 1);
    RAM(unknown_0025) = a;
    c = a & 1;
    a >>= 1;
    y = a;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_ec90(m);
}

/* update_stage5_entity_behavior (bank 0 $FAD5-$FAEB) */
void b0_update_stage5_entity_behavior(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v;
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_fac7(m);
    x = m->x; c = m->c; v = m->v;
    y = RAM(unknown_00e5 + 5);
    a = bus_read(m, (uint16_t)(0xFB0F + y));
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8f6d(m);
    x = m->x; c = m->c; v = m->v;
    a = 0xAC;
    m->a = a; m->x = x; m->c = c;
    b0_check_entity_y_threshold_call_handler(m);
    c = m->c;
    a = 0x3F;
    y = 0xAA;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_cee9(m);
    a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_faec(m);
}

/* sub_faec (bank 0 $FAEC-$FAF9) */
void b0_select_boss_frame_from_subarea_ea(M6 *m) {
    m->y = RAM(0xEA);
    m->a = bus_read(m, 0xFB0C + m->y);
    b0_e_ec42(m);
    m->a = bus_read(m, 0xFB08 + m->y);
    b0_sub_a702(m);
    return;
}

/* check_entity_y_threshold_call_handler (bank 0 $FAFA-$FB07) */
void b0_check_entity_y_threshold_call_handler(M6 *m) {
    uint8_t index = RAM(tmp_87);
    m->y = index;

    // Route to sub_d266 for specific entity indices
    if (index == 0x0A || index == 0x0E) {
        b0_sub_d266(m);
        return;
    }
}

/* sub_fb13 (bank 0 $FB13-$FD12) */
void b0_update_stage2_and_stage6_boss_ai_fb13(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    RAM(unknown_00eb) = 0x08;
    a = 0x0E;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_ecb6(m);
    x = m->x; v = m->v;
    RAM(ent_counter_4df + x)++;
    y = RAM(ent_counter_4df + x);
    a = 0x43;
    tmp = 0x20;
    c = (y >= tmp);
    if (!c)
        a = 0x63;
    RAM(ent_flags_4a3 + x) = a;
    a = y;
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    if (!c) {
        RAM(ent_x + x)--;
        a &= 0x01;
        tmp = RAM(ent_z + x);
        sum = (unsigned)a + tmp + c;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        a = (uint8_t)sum;
        RAM(ent_z + x) = a;
        a = 0x1C;
        RAM(ent_sprite_frame + x) = a;
    }
    if (y != 0x40) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    RAM(ent_field_3c2 + x)--;
    a = 0x00;
    y = RAM(ent_state_575 + x);
    if ((y & 0x80) != 0)
        a = 0xE0;
    RAM(unknown_00eb) = a;
    RAM(ent_flags_4a3 + x) = 0x43;
    m->x = x; m->y = y; m->v = v;
    b0_sub_fd6c(m);
    x = m->x; y = m->y; v = m->v;
    a = 0x1C;
    m->a = a; m->x = x;
    b0_sub_a702(m);
    if ((RAM(ent_state_575 + x) & 0x80) != 0)
        goto L_FBA4;
    RAM(ent_state_575 + x) = 0x00;
    if (RAM(unknown_04fd + x) == 0)
        goto L_FBA1;
    RAM(ent_flags_4b2 + x) = 0x40;
    a = 0x03;
    if (a != RAM(level_load_step))
        a >>= 1;
    m->a = a; m->x = x; m->v = v;
    b0_step_entity_anim_script(m);
    x = m->x; v = m->v;
    m->x = x; m->v = v;
    b0_sub_8ea3(m);
    x = m->x; v = m->v;
L_FB82:
    goto L_FCEE;
L_FB85:
    m->x = x; m->y = y; m->v = v;
    b0_process_entity_state_and_handle_death(m);
    x = m->x; y = m->y; v = m->v;
    if (RAM(ent_height + x) != 0) {
        a = RAM(level_load_step);
        if (a != 0x06)
            goto L_FB9B;
    }
    RAM(ent_vel_y + x) = 0x01;
    m->x = x; m->y = y; m->v = v;
    b0_process_entity_state_and_handle_death(m);
    x = m->x; v = m->v;
L_FB9B:
    goto L_FC77;
L_FB9E:
    goto L_FC84;
L_FBA1:
    RAM(ent_state_575 + x)++;
L_FBA4:
    if (RAM(ent_field_548 + x) != 0) {
        a = RAM(game_timer);
        a &= 0x01;
        if (a != 0) {
            a ^= RAM(ent_x + x);
            RAM(ent_x + x) = a;
        }
        if ((RAM(ent_state_575 + x) & 0x80) == 0) {
            a = RAM(ent_field_548 + x);
            if ((uint8_t)(a & 0x08) == 0)
                goto L_FBC6;
        }
        a = 0x1F;
        m->a = a; m->x = x;
        b0_sub_a702(m);
L_FBC6:
        y = RAM(ent_state_575 + x);
        if ((y & 0x80) == 0)
            goto L_FB85;
        c = 0;
        a = 0x2D;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_9472(m);
        x = m->x; y = m->y; v = m->v;
        a = 0x04;
        z = (a == 0);
        n = (a >> 7) & 1;
        c = 0;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_8f17(m);
        x = m->x; y = m->y; v = m->v;
        a = RAM(ent_height + x);
        tmp = 0x60;
        c = (a >= tmp);
        z = (a == tmp);
        n = (((uint8_t)(a - tmp)) >> 7) & 1;
        if (!c)
            goto L_FB9E;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_9d54(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        RAM(ent_field_593 + x) = RAM(ent_player_action + x);
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_calc_entity_z_diff_and_set_vel_y(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = 0x40;
        z = (a == 0);
        if (!z)
            goto L_FC03;
    }
    a = RAM(ent_speed + x);
    if (a == 0)
        goto L_FB9B;
    RAM(ent_speed + x)++;
    tmp = 0x30;
    c = (a >= tmp);
    z = (a == tmp);
    if (!c)
        goto L_FB82;
    if (!z)
        goto L_FC08;
    RAM(ent_vel_y + x) = 0x06;
    a = 0x31;
    z = (a == 0);
L_FC03:
    RAM(ent_speed + x) = a;
    if (!z)
        goto L_FC36;
L_FC08:
    y = RAM(ent_height + x);
    if (y == 0)
        goto L_FC20;
    tmp = 0x50;
    c = (a >= tmp);
    if (!c)
        goto L_FC36;
    if (RAM(ent_height + x) == 0)
        goto L_FC20;
L_FC16:
    a = 0x00;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ent_speed + x) = a;
    if (z)
        goto L_FC77;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_init_player_1_facing_and_state(m);
    return;
L_FC20:
    a = RAM(ent_state_575 + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (n) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_init_player_1_facing_and_state(m);
        return;
    }
    RAM(unknown_00df) = 0xFD;
    a = RAM(level_load_step);
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    a = 0x3B;
    tmp = 0x00;
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    m->a = a; m->x = x;
    b0_clear_entity_flag_bit5_and_reset_fields(m);
    goto L_FCEE;
L_FC36:
    tmp = 0x40;
    c = (a >= tmp);
    z = (a == tmp);
    if (c) {
        if (z) {
            a = RAM(ent_field_593 + x);
            a &= 0x7F;
            y = a;
            a = 0x00;
            z = (a == 0);
            n = (a >> 7) & 1;
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_c01d(m);
            x = m->x; y = m->y; c = m->c; v = m->v;
        }
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_update_entity_xy_and_call_handler(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_update_entity_xy_and_call_handler(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = 0xD6;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_9468(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = 0x16;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_e094(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        RAM(ent_flags_4a3 + x) = 0x43;
        if ((RAM(ent_state_575 + x) & 0x80) != 0) {
            a = 0x1F;
            m->a = a; m->x = x;
            b0_sub_a702(m);
            goto L_FCEE;
        }
        a = RAM(ent_field_0098);
        n = (a >> 7) & 1;
        if (n)
            goto L_FC16;
        if (!n)
            goto L_FC74;
    }
    a = 0xA0;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8ec7(m);
    x = m->x; v = m->v;
L_FC74:
    goto L_FCEE;
L_FC77:
    a = RAM(level_load_step);
    a >>= 1;
    y = RAM(ent_height + x);
    tmp = 0x40;
    c = (y >= tmp);
    y = 0xD0;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_bc1d(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
L_FC84:
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_9c4e(m);
    x = m->x; c = m->c; v = m->v;
    RAM(tmp_1c) = 0xFF;
    RAM(tmp_1d) = 0x0C;
    y = RAM(ent_player_action + x);
    a = 0x90;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_a7df(m);
    x = m->x; y = m->y; v = m->v;
    a = RAM(level_load_step);
    tmp = 0x06;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_8f6a(m);
        x = m->x; c = m->c; v = m->v;
    }
    a = 0x00;
    if (RAM(ent_speed + x) == 0) {
        if (RAM(ent_field_548 + x) != 0)
            goto L_FCD8;
        y = RAM(ent_height + x);
        tmp = 0x5C;
        c = (y >= tmp);
        if (c)
            goto L_FCD8;
        y = RAM(ent_state_575 + x);
        z = (y == 0);
        n = (y >> 7) & 1;
        if (n)
            goto L_FCD8;
        m->a = a; m->y = y; m->z = z; m->n = n;
        b0_get_entity_flag_from_game_timer_bit(m);
        a = m->a; y = m->y; z = m->z; n = m->n;
        if (!z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_sub_fd44(m);
            a = m->a; x = m->x; c = m->c; z = m->z; n = m->n; v = m->v;
            if (z)
                goto L_FCD0;
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_9457(m);
            a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
            if (z)
                goto L_FCCC;
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_sub_fd44(m);
            a = m->a; x = m->x; c = m->c; z = m->z; n = m->n; v = m->v;
            if (z)
                goto L_FCD0;
        }
L_FCCC:
        a = 0x10;
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!z)
            goto L_FCDD;
L_FCD0:
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_ec7f(m);
        x = m->x; c = m->c; v = m->v;
        m->x = x; m->c = c; m->v = v;
        b0_calc_entity_z_diff_and_set_vel_y(m);
        x = m->x; c = m->c; v = m->v;
        a = 0x2C;
    }
L_FCD8:
    RAM(ent_speed + x) = a;
    a = 0x60;
L_FCDD:
    y = RAM(ent_field_548 + x);
    z = (y == 0);
    n = (y >> 7) & 1;
    if (!z) {
        a = 0x80;
        y = RAM(ent_state_575 + x);
        z = (y == 0);
        n = (y >> 7) & 1;
        if (n)
            goto L_FCEB;
        a = 0x20;
        z = (a == 0);
        n = (a >> 7) & 1;
    }
L_FCEB:
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8f6d(m);
    x = m->x; v = m->v;
L_FCEE:
    m->x = x; m->v = v;
    b0_sub_fd1e(m);
    x = m->x;
    RAM(tmp_93) = RAM(ent_counter_4df + x);
    y = RAM(ent_player_action + x);
    a = RAM(ent_x + y);
    tmp = RAM(ent_x + x);
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ent_counter_4df + x) = a;
    a = RAM(ent_x_hi + y);
    tmp = RAM(ent_x_hi + x);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    if (!c)
        RAM(ent_counter_4df + x) = 0x00;
    a = RAM(ent_counter_4df + x);
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_loc_fd13(m);
}

/* loc_fd13 (bank 0 $FD13-$FD1D) */
void b0_play_sfx_dc_if_boss_aligned_x(M6 *m) {
    m->a ^= RAM(tmp_93);
    m->a &= 0xF8;
    if (m->a == 0) {
        b0_e_fd43(m);
        return;
    }
    m->a = 0xDC;
    b0_e_9476(m);
}

/* sub_fd1e (bank 0 $FD1E-$FD43) */
void b0_clamp_boss_height_from_floor_z_fd1e(M6 *m)
{
    uint8_t a, x = m->x, c = 0, z = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(level_load_step);
    tmp = 0x06;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        m->a = a; m->c = c; m->v = v;
        b0_sub_89ad(m);
        return;
    }
    a = RAM(ent_z + x);
    tmp = RAM(ent_timer_584 + x);
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ent_height + x) = a;
    a = RAM(ent_z_hi + x);
    tmp = 0x00;
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    c = (sum < 0x100);
    a = (uint8_t)sum;
    if (c) {
        m->a = a;
        return;
    }
    RAM(ent_z + x) = RAM(ent_timer_584 + x);
    a = 0x00;
    RAM(ent_height + x) = a;
    m->a = a;
}

/* sub_fd44 (bank 0 $FD44-$FD6B) */
void b0_check_player_in_boss_grab_zone_fd44(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, z = 0, n = 0;
    a = RAM(ent_player_action + x);
    x = a;
    a = 0x20;
    z = (a == 0);
    m->a = a; m->x = x; m->z = z;
    b0_calc_entity_xy_diff_and_check_lives(m);
    a = m->a; z = m->z;
    if (!z) {
        a = RAM(unknown_0095);
        if ((a & 0x80) != 0)
            goto L_FD69;
        x = RAM(player_1_input);
        a = RAM(ent_z + y);
        a ^= RAM(ent_timer_584 + x);
        a |= RAM(ent_state_575 + y);
        if (a != 0)
            goto L_FD69;
        a = RAM(ent_flags_4b2 + y);
        a = (uint8_t)(a << 1);
        n = (a >> 7) & 1;
        if (n)
            goto L_FD69;
        a = 0x00;
        z = (a == 0);
        m->a = a; m->x = x; m->z = z;
        return;
    }
L_FD69:
    x = RAM(player_1_input);
    z = (x == 0);
    m->a = a; m->x = x; m->z = z;
}

/* sub_fd6c (bank 0 $FD6C-$FD84) */
void b0_find_boss_partner_entity_type0a(M6 *m) {
    uint8_t action = RAM(ent_player_action + m->x);
    m->y = action;
    m->z = (action == 0);
    m->n = (action & 0x80) != 0;

    if (action != 0) {
        return;
    }

    m->a = 0x01;
    m->z = 0;
    m->n = 0;
    RAM(tmp_b2 + m->x) = m->a;

    m->a = 0x0A;
    m->z = 0;
    m->n = 0;
    b0_sub_fdd1(m);

    m->a = m->y;
    m->z = (m->a == 0);
    m->n = (m->a & 0x80) != 0;
    RAM(ent_player_action + m->x) = m->a;

    m->a = 0x80;
    m->z = 0;
    m->n = 1;
    RAM(ent_move_dir + m->x) = m->a;
}

/* sub_fd85 (bank 0 $FD85-$FD87) */
void b0_despawn_entity_fd85(M6 *m) {
    b0_sub_ee43(m);
    return;
}

/* init_ship_entity_flags_and_scroll (bank 0 $FD88-$FD9B) */
void b0_init_ship_entity_flags_and_scroll(M6 *m) {
    if (RAM(ent_state_575 + m->x) != 0) {
        b0_sub_fd85(m);
        return;
    }
    m->a = 0x1E;
    RAM(scroll_gate) = m->a;
    m->a = 0x10;
    RAM(tmp_b2 + m->x) = m->a;
    m->a = 0x00;
    RAM(unknown_03d1 + m->x) = m->a;
}

/* scan_entity_flags_and_set_x_threshold_result (bank 0 $FDB8-$FDC2) */
void b0_scan_entity_flags_and_set_x_threshold_result(M6 *m)
{
    uint8_t a, x = m->x, c = 0, z = 0, tmp;
    m->x = x;
    b0_scan_entity_flags(m);
    x = m->x;
    tmp = 0x0E;
    c = (x >= tmp);
    a = 0x00;
    z = (a == 0);
    if (!c) {
        m->a = a; m->x = x; m->c = c; m->z = z;
        return;
    }
    a = x;
    z = (a == 0);
    m->a = a; m->x = x; m->c = c; m->z = z;
}

/* update_stage2_ship_camera_and_attack_offset (bank 0 $FEDA-$FF0D) */
void b0_update_stage2_ship_camera_and_attack_offset(M6 *m)
{
    uint8_t a, y, c = 0, z = 0, tmp;
    unsigned sum;
    do {
        (void)bus_read(m, 0x2002);
        a = RAM(tmp_29);
        tmp = RAM(ptr_26_hi);
        sum = (unsigned)a + tmp;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        RAM(ptr_26_hi) = a;
        a = RAM(zp_cur_atk_id);
        tmp = RAM(ptr_26);
        sum = (unsigned)a + tmp + c;
        a = (uint8_t)sum;
        RAM(ptr_26) = a;
        RAM(tmp_1c) = a;
        a &= 0xF8;
        a |= RAM(zp_temp_1b);
        bus_write(m, 0x2005, a);
        a = RAM(tmp_1c);
        a &= 0x07;
        RAM(zp_temp_1b) = a;
        y = 0x09;
        do {
            y--;
        } while (y != 0);
        a = RAM(tmp_1e);
        a &= 0x07;
        tmp = 0x05;
        c = (a >= tmp);
        if (!c)
            goto L_FF09;
L_FF09:
        tmp = (uint8_t)(RAM(tmp_1e) - 1);
        RAM(tmp_1e) = tmp;
        z = (tmp == 0);
    } while (!z);
    m->a = a; m->y = y; m->c = c;
}

/* fill_chr_tiles_11a0_from_0700 (bank 0 $FF1C-$FF62) */
void b0_fill_chr_tiles_11a0_from_0700(M6 *m) {
    uint8_t y;
    uint8_t v;
    int i;

    // Set PPU address to $11A0.
    bus_write(m, 0x2006, 0x11);
    bus_write(m, 0x2006, 0xA0);

    m->c = 0;

    y = m->y;
    for (;;) {
        // Write the first byte of this 16-byte tile row 8 times.
        v = RAM(unknown_0700 + y);
        m->a = v;
        for (i = 0; i < 8; i++) {
            bus_write(m, 0x2007, v);
        }

        // Write the second byte of this 16-byte tile row 8 times.
        v = RAM(unknown_0700 + 1 + y);
        m->a = v;
        for (i = 0; i < 8; i++) {
            bus_write(m, 0x2007, v);
        }

        y = (uint8_t)(y + 2);
        m->y = y;

        // CPY #$14 / BNE: exit when Y has wrapped to $14.
        if (y == 0x14) {
            break;
        }
    }

    // Final CPY #$14 with Y == $14: C=1, Z=1, N=0, V=0.
    m->c = 1;
    m->z = 1;
    m->n = 0;
    m->v = 0;

    b0_sub_ff63(m);
}

/* clear_ppu_ctrl_and_wait_for_vblank (bank 0 $FF63-$FF6B) */
void b0_clear_ppu_ctrl_and_wait_for_vblank(M6 *m) {
    // Configure hardware register $FFC3
    bus_write(m, 0xFFC3, 0x10);
    
    // Clear the X register
    m->x = 0;
}

/* sub_ffeb (bank 0 $FFEB-$FFF1) */
void b0_delay_xy_busy_wait(M6 *m) {
    do {
        m->x--;
        if (m->x == 0) m->y--;
    } while (m->x != 0 || m->y != 0);
    m->z = 1;
}

/* ---- Native C hardware shell (b0_core_helpers.c) ---- */
/* M15_SHELL: bank 0 GAMEPLAY $8DD2 $FDC3 $FDA3 $FF6E $84C0 $D282 */
/* Private M15 native C implementation of Bank 0 core helpers:
 *   $8DD2 read_controllers (exact 266-cycle JOY1/JOY2 strobe & shift)
 *   $FDC3 scan_entity_flags (entity free-slot search X=2..14)
 *   $FDA3 sub_fda3 (free-slot or type-4 entity search)
 *   $FF6E sub_ff6e (Bank 3 animation-script reader b3:$D73F via direct ROM read)
 *   $84C0 far_call_bank3_sfx (stores A->$3F, Y=3, dispatches far_call(m, 3, X))
 *   $D282 step_entity_anim_script (+ $D290 loop entry)
 * Never commit or ship (lives in gitignored private/m6/shell/). */


void b0_read_controllers(M6 *m)
{
    uint8_t p1 = m->ram[0x1B], p2 = m->ram[0x1C];
    uint8_t c_out = p2 & 1u; /* bit 0 of initial tmp_1c shifts out into C on 8th ROL */
    bus_write(m, 0x4016u, 0x01u);
    bus_write(m, 0x4016u, 0x00u);
    for (int i = 0; i < 8; i++) {
        uint8_t b1 = bus_read(m, 0x4016u);
        p1 = (uint8_t)((p1 << 1) | (b1 & 1u));
        uint8_t b2 = bus_read(m, 0x4017u);
        p2 = (uint8_t)((p2 << 1) | (b2 & 1u));
    }
    m->ram[0x1B] = p1;
    m->ram[0x1C] = p2;

    uint8_t prev1 = m->ram[0x30];
    m->ram[0x30] = p1;
    m->ram[0x32] = (uint8_t)((p1 ^ prev1) & p1);

    uint8_t prev2 = m->ram[0x31];
    m->ram[0x31] = p2;
    uint8_t edge2 = (uint8_t)((p2 ^ prev2) & p2);
    m->ram[0x33] = edge2;

    m->a = edge2;
    m->x = p2;
    m->c = c_out;
    m->z = (edge2 == 0);
    m->n = (edge2 >> 7) & 1u;
    m15_delay_cycles(m, 266);
}

void b0_scan_entity_flags(M6 *m)
{
    uint8_t x = 0x02;
    uint8_t a = 0;
    int iters = 0;
    for (;;) {
        iters++;
        a = m->ram[0x03C2u + x];
        if (a == 0) {
            m->a = 0;
            m->x = x;
            m->z = 1;
            m->n = 0;
            m15_delay_cycles(m, 2 + (iters - 1) * 11 + 13);
            return;
        }
        x++;
        if (x == 0x0F) {
            x--; /* 0x0E */
            m->a = a;
            m->x = x;
            m->c = 1;
            m->z = 0;
            m->n = 0;
            m15_delay_cycles(m, 2 + iters * 11 + 7);
            return;
        }
    }
}

void b0_sub_fda3(M6 *m)
{
    b0_scan_entity_flags_and_set_x_threshold_result(m);
    if (m->z) {
        m15_delay_cycles(m, 15);
        return;
    }
    uint8_t x = 0x03;
    int iters = 0;
    for (;;) {
        iters++;
        uint8_t a = (uint8_t)(m->ram[0x03C2u + x] ^ 0x04u);
        if (a == 0) {
            m->a = 0;
            m->x = x;
            m->c = (iters == 1) ? 1u : 0u;
            m->z = 1;
            m->n = 0;
            m15_delay_cycles(m, 18 + iters * 13);
            return;
        }
        x++;
        if (x == 0x0E) {
            /* Falls through to $FDB6: beq $FDBB -> cpx #$0E; lda #$00; bcc @LFDC2; txa; rts */
            m->a = x;
            m->x = x;
            m->c = 1;
            m->z = 0;
            m->n = 0;
            m15_delay_cycles(m, 28 + iters * 13);
            return;
        }
    }
}

void b0_sub_ff6e(M6 *m)
{
    uint8_t y = m->y;
    int was_ff = (y == 0xFFu);
    uint8_t c;
    if (was_ff) {
        uint8_t idx = m->ram[0x1B];
        uint16_t ptr;
        if (idx & 1u) {
            uint8_t off = (uint8_t)(idx & 0xFEu);
            ptr = (uint16_t)m15_rom_read(m, 3, (uint16_t)(0xD873u + off)) |
                  ((uint16_t)m15_rom_read(m, 3, (uint16_t)(0xD874u + off)) << 8);
            c = 1;
        } else {
            ptr = (uint16_t)m15_rom_read(m, 3, (uint16_t)(0xD773u + idx)) |
                  ((uint16_t)m15_rom_read(m, 3, (uint16_t)(0xD774u + idx)) << 8);
            c = 0;
        }
        m->ram[0x1F] = (uint8_t)(ptr & 0xFFu);
        m->ram[0x20] = (uint8_t)(ptr >> 8);
        y = m->ram[0x050Cu + m->x];
    } else {
        c = 0;
    }
    uint16_t base = (uint16_t)m->ram[0x1F] | ((uint16_t)m->ram[0x20] << 8);
    m->ram[0x7E] = m15_rom_read(m, 3, (uint16_t)(base + y));
    m->ram[0x7F] = m15_rom_read(m, 3, (uint16_t)(base + (uint8_t)(y + 1u)));
    m->ram[0x80] = m15_rom_read(m, 3, (uint16_t)(base + (uint8_t)(y + 2u)));
    m->a = 0x00;
    m->y = y;
    m->c = c;
    m->z = 1;
    m->n = 0;
    m15_delay_cycles(m, was_ff ? 90 : 52);
}

void b0_far_call_bank3_sfx(M6 *m)
{
    m->ram[0x3F] = m->a;
    m->y = 0x03;
    far_call(m, 0x03, m->x);
}

void b0_e_d290(M6 *m)
{
    m->a = 0x03;
    b0_sub_ff6e(m);
    uint8_t a = m->ram[0x7E];
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1u;
    if (a == 0) {
        b0_sub_d266(m);
        return;
    }
    if (a >= 0xE0u) {
        uint8_t op = (uint8_t)(a & 0x1Fu);
        uint8_t saved_x = m->x;
        m->ram[0x1B] = saved_x;
        uint8_t idx = (uint8_t)(op << 1);
        uint8_t lo = m15_rom_read(m, 0, (uint16_t)(0xD2C6u + idx));
        uint8_t hi = m15_rom_read(m, 0, (uint16_t)(0xD2C7u + idx));
        m->ram[0x21] = lo;
        m->ram[0x22] = hi;
        m->x = saved_x;
        m->y = (uint8_t)(m->y + 1u);
        m->ram[0x29] = m->y;
        m->a = hi;
        m->c = 0; /* `and #$1F; asl a` always shifts bit 7 (0) into C */
        m->z = (m->y == 0);
        m->n = (m->y >> 7) & 1u;
        m6_call(m, (uint16_t)((uint16_t)lo | ((uint16_t)hi << 8)));
        return;
    }
    if (m->x < 0x02u)
        m->ram[0x03B6u + m->x] = a;
    else
        m->ram[0x03D1u + m->x] = a;
    m->a = m->y;
    m->ram[0x050Cu + m->x] = m->a;
    m->c = (m->x >= 0x02u);
    m->z = (m->a == 0);
    m->n = (m->a >> 7) & 1u;
}

void b0_step_entity_anim_script(M6 *m)
{
    uint8_t a = (uint8_t)(m->a & m->ram[0x0B]);
    if (a == 0)
        m->ram[0x050Cu + m->x]++;
    uint8_t y = m->ram[0x04FDu + m->x];
    m->ram[0x1B] = y;
    m->y = 0xFFu;
    b0_e_d290(m);
}

/* ---- Native C hardware shell (b0_wave10_entities.c) ---- */
/* M15_SHELL: bank 0 GAMEPLAY $8688 $8774 $8C3B $8CF6 $8D0B $A754 */
/* M15_HOOK: bank 0 GAMEPLAY $B60D=b0_e_b60d:480 $B7E2=b0_e_b7e2:240 $A7DF=b0_e_a7df:120 */
/* Private M15 Wave 10 native C Bank 0 entity loop + player airborne + enemy chase:
 *   - $8688 update_all_entities + $8774 dispatch_entity_type_handler (#3 hot PC: 381K Stage 1 insns = 8.97%!)
 *   - $A754 select_enemy_target_player_and_chase (#17 hot PC: 25K Stage 1 insns!)
 *   - Mid-routine hooks ($B60D, $B7E2, $A7DF -> 138K+ Stage 1 insns!)
 * Never commit or ship (lives in gitignored private/m6/shell/). */


/* =========================================================================
 * Main 15-Slot Entity Loop & Dynamic Handler Dispatch ($8688, $8774)
 * ========================================================================= */

void b0_dispatch_entity_type_handler(M6 *m)
{
    uint16_t target = (uint16_t)RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8);
    jump_to(m, target);
}

void b0_update_all_entities(M6 *m)
{
    uint8_t a, x, y, c;
    unsigned sum;
    int active_slots = 0;

    for (x = 4; x != 0; x--) {
        RAM(unknown_05c6 + x) = RAM(0x05C2u + x);
        RAM(0x05C2u + x) = 0x00u;
    }
    if (RAM(level_load_step) == 0x04u) {
        far_call(m, 0x05u, 0x24u);
        b0_update_stage4_space_entity_hit_response(m);
    }

    x = 0x00u;
    RAM(unknown_00e9) = 0x00u;
    do {
        RAM(cur_ent_slot) = x;
        a = RAM(ent_type + x);
        if (a == 0) {
            RAM(ent_flags_4a3 + x) = 0x80u;
            goto next_slot;
        }
        active_slots++;
        y = (uint8_t)(a << 1);
        c = (a >> 7) & 1u;
        RAM(ptr_1f) = m15_rom_read(m, 0, (uint16_t)(0x9A71u + y));
        RAM(ptr_1f_hi) = m15_rom_read(m, 0, (uint16_t)(0x9A72u + y));
        RAM(ptr_a3_hi) = RAM(ent_z + x);
        RAM(ptr_a5) = RAM(ent_z_hi + x);
        a = RAM(ent_flags_4a3 + x);
        RAM(tmp_87) = a;
        a &= 0xF7u;
        RAM(ent_flags_4a3 + x) = a;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = (a == 0); m->n = (a >> 7) & 1u;
        b0_dispatch_entity_type_handler(m);

        x = RAM(cur_ent_slot);
        if (RAM(ent_type + x) == 0) {
            RAM(ent_flags_4a3 + x) = 0x80u;
            goto next_slot;
        }
        RAM(ent_flags_4a3 + x) = (uint8_t)(RAM(ent_flags_4a3 + x) << 1);

        if (RAM(level_load_step) == 0x04u) {
            if ((RAM(ent_x_hi + x) | RAM(ent_y_hi + x)) != 0) {
                c = 1u;
            } else {
                RAM(ent_pos_x + x) = RAM(ent_x + x);
                RAM(ent_pos_depth + x) = RAM(ent_y + x);
                c = 0u;
            }
        } else {
            sum = (unsigned)RAM(ent_x + x) - RAM(camera_x_lo);
            c = (sum < 0x100u) ? 1u : 0u;
            RAM(ent_pos_x + x) = (uint8_t)sum;
            sum = (unsigned)RAM(ent_x_hi + x) - RAM(camera_x_hi) - (unsigned)(1u - c);
            if ((uint8_t)sum != 0) {
                c = 1u;
            } else {
                sum = (unsigned)RAM(ent_y + x) - RAM(ent_z + x);
                c = (sum < 0x100u) ? 1u : 0u;
                RAM(zp_temp_1b) = (uint8_t)sum;
                sum = (unsigned)RAM(ent_y_hi + x) - RAM(ent_z_hi + x) - (unsigned)(1u - c);
                RAM(tmp_1c) = (uint8_t)sum;
                a = RAM(unknown_00df);
                if (a != 0) {
                    sum = (unsigned)(a ^ 0xFFu) + RAM(zp_temp_1b) + 1u;
                    RAM(zp_temp_1b) = (uint8_t)sum;
                    if (sum > 0xFFu)
                        RAM(tmp_1c)++;
                }
                sum = (unsigned)RAM(zp_temp_1b) + RAM(ent_height + x);
                a = (uint8_t)sum;
                if (sum > 0xFFu)
                    RAM(tmp_1c)++;
                sum = (unsigned)a - RAM(camera_y_lo);
                c = (sum < 0x100u) ? 1u : 0u;
                RAM(ent_pos_depth + x) = (uint8_t)sum;
                sum = (unsigned)RAM(tmp_1c) - RAM(camera_y_hi) - (unsigned)(1u - c);
                a = (uint8_t)sum;
                if (a == 0) {
                    c = 0u;
                } else if (a == 0x01u) {
                    uint8_t d = RAM(ent_pos_depth + x);
                    uint8_t h = RAM(ent_height + x);
                    /* cmp/sbc with c=1 from cmp #$01 (Z=1 -> C=1) */
                    sum = (unsigned)d - h;
                    c = (sum < 0x100u) ? 1u : 0u;
                    if (!c) {
                        RAM(ent_height + x) = (uint8_t)((uint8_t)sum ^ 0xFFu);
                        RAM(ent_pos_depth + x) = 0xFFu;
                        c = 0u;
                    }
                } else {
                    c = 1u;
                }
            }
        }
        /* @L8768: ror ent_flags_4a3,x */
        {
            uint8_t fl = RAM(ent_flags_4a3 + x);
            uint8_t new_c = fl & 1u;
            fl = (uint8_t)((fl >> 1) | (c << 7));
            RAM(ent_flags_4a3 + x) = fl;
            c = new_c;
        }
    next_slot:
        x++;
    } while (x != 0x0Fu);

    m->x = x;
    m->c = 1u;
    m->z = 1;
    m->n = 0;
    m15_delay_cycles(m, 340 + active_slots * 140);
}

/* =========================================================================
 * Enemy Target Selection & Chase ($A754)
 * ========================================================================= */

void b0_select_enemy_target_player_and_chase(M6 *m)
{
    uint8_t x = m->x;
    uint8_t y = m->y;
    if ((RAM(ent_flags_4b2 + x) & 0x08u) != 0) {
        RAM(tmp_1c) = 0x00u;
        RAM(zp_temp_1b) = 0x00u;
        m->a = 0x00u; m->z = 1; m->n = 0;
        b0_e_a7df(m);
        return;
    }
    RAM(ent_field_5a2 + x) = 0xE0u;
    if (((RAM(ent_flags_4b2 + y) ^ RAM(ent_flags_4b2 + x)) & 0x08u) != 0) {
        if ((RAM(ent_flags_4b2 + y) & 0x08u) == 0) {
            RAM(tmp_1c) = 0x00u;
            RAM(zp_temp_1b) = 0x00u;
            m->a = 0x00u; m->z = 1; m->n = 0;
            b0_e_a7df(m);
            return;
        }
        uint8_t a = (RAM(ent_type + x) == 0x09u) ? 0x00u : 0xF8u;
        RAM(ent_field_5a2 + x) = a;
        if (a == 0x00u) {
            RAM(tmp_1c) = 0x00u;
            RAM(zp_temp_1b) = 0x00u;
            m->a = 0x00u; m->z = 1; m->n = 0;
            b0_e_a7df(m);
            return;
        }
    }
    m->a = RAM(ent_field_5a2 + x);
    m->z = (m->a == 0);
    m->n = (m->a >> 7) & 1u;
    b0_handle_entity_state_switch(m);
}

/* =========================================================================
 * Attack Hit-Check Wrapper ($8C3B — fixes missing m->c/z/n/v return flags)
 * ========================================================================= */

void b0_check_entity_state_and_call_attack_handler(M6 *m)
{
    uint8_t y = m->y;
    uint8_t a = RAM(ent_type + y);
    if (a == 0x15u) {
        m->a = a; m->c = 1u; m->z = 1; m->n = 0;
        b0_sub_8c35(m);
        return;
    }
    m->a = 0x08u; m->c = (a >= 0x15u) ? 1u : 0u; m->z = 0; m->n = 0;
    b0_calc_entity_vertical_distance_and_call_handler(m);
    if (!m->z) {
        b0_sub_8c38(m);
        return;
    }
    b0_e_8c49(m);
}

void b0_sub_8cf6(M6 *m)
{
    uint8_t v = RAM(ptr_26_hi);
    uint8_t c_out = v & 1u;
    uint8_t a = (uint8_t)((v >> 1) | ((m->c ? 1u : 0u) << 7));
    m->c = c_out;
    if (c_out) {
        m->a = 0x00u;
        m->z = 1;
        m->n = 0;
        return;
    }
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1u;
    b0_e_8b94(m);
}

void b0_update_entity_speed_and_move_dir(M6 *m)
{
    uint8_t x = m->x, y = m->y;
    m->a = 0x0Cu;
    b0_calc_entity_vertical_distance_and_call_handler(m);
    uint8_t a = (uint8_t)(m->a | RAM(ent_height + x) | RAM(ent_player_action + y));
    if (a != 0) {
        m->a = a; m->z = 0; m->n = (a >> 7) & 1u;
        b0_e_8d08(m);
        return;
    }
    m->a = 0x18u; m->z = 0; m->n = 0;
    b0_calc_entity_z_diff_and_set_sign(m);
    if (!m->z) {
        b0_e_8d08(m);
        return;
    }
    m->a = 0x18u; m->z = 0; m->n = 0;
    b0_calc_entity_xy_diff_and_check_lives(m);
    if (!m->z) {
        b0_e_8d08(m);
        return;
    }
    RAM(ent_speed + x) = m->a;
    RAM(ent_move_dir + x) = (uint8_t)((RAM(ptr_21) & 0x80u) ^ 0x80u);
    a = RAM(ent_player_state + x);
    if (a != 0)
        a = 0x07u;
    a |= 0x08u;
    m->a = a; m->x = x; m->y = y; m->z = 0; m->n = 0;
}

/* ---- Native C hardware shell (b0_wave11_ai.c) ---- */
/* M15_SHELL: bank 0 GAMEPLAY $A5EE $A9CB $AA2B $ABBA $AD6F */
/* M15_HOOK: bank 0 GAMEPLAY $A761=b0_e_a761:90 */
/* Wave 11: Stage 1/general enemy AI ($A5EE + $A492 core) and Player 1/2 main handler
 * ($A9CB -> $AA2B -> $ABBA -> $AD6F) in clean C, plus mid-entry hook $A761. */

static void b0_a4f0_core(M6 *m)
{
    b0_apply_entity_speed_and_direction(m);
    m->a = 0xFDu;
    m->z = 0;
    m->n = 1;
    b0_update_entity_speed(m);
}

/* $A492-$A4E1 (+ $A4F8-$A55D): returns 1 if $A471 (pla;pla;jmp $A473) fired to early-return caller. */
static int b0_a492_core(M6 *m)
{
    uint8_t a, x, y, c;
    b0_rotate_entity_attack_flag_and_increment_timer(m);
    x = m->x;
    c = m->c;
    a = RAM(ent_flags_4b2 + x) & 0x08u;
    RAM(tmp_00) = a;
    if (a != 0) {
        RAM(ent_speed + x) = a;
        a = RAM(ent_field_5a2 + x);
        c = (a >= 0x30u) ? 1u : 0u;
        if (c) {
            uint8_t ex = RAM(ent_x + x);
            uint8_t c1 = ex & 1u;
            ex = (uint8_t)((ex >> 1) | (c << 7));
            uint8_t c2 = ex & 1u;
            ex = (uint8_t)((ex >> 1) | (c1 << 7));
            c = ex & 1u;
            unsigned sum = 0x09u + 0x00u + c;
            c = (sum > 0xFFu) ? 1u : 0u;
            RAM(tmp_00) = (uint8_t)sum;
        }
        m->a = RAM(tmp_00); m->x = x; m->c = c;
        b0_update_stage1_ship_entity_z_and_vel_y(m);
        x = m->x; c = m->c;
        a = RAM(tmp_00);
        c = (a >= 0x08u) ? 1u : 0u;
        if (a == 0x08u) {
            a = RAM(lives_or_score);
            c = (a >= 0x03u) ? 1u : 0u;
            if (a == 0x03u) {
                RAM(ent_timer_584 + x) = 0x60u;
            }
            goto L_a4d9;
        }
    }
    /* @LA4CA */
    a = RAM(unknown_04fd + x);
    if (a != 0) {
        /* $A471: pla; pla; fall into $A473 load_entity_speed_from_table_and_call_handler */
        m->a = a; m->x = x; m->c = c; m->z = 0; m->n = (a >> 7) & 1u;
        b0_load_entity_speed_from_table_and_call_handler(m);
        return 1;
    }
    a = RAM(ent_flags_4b2 + x) & 0x02u;
    if (a != 0) {
        /* $A4F8: update_entity_move_dir_and_speed */
        if ((RAM(tmp_87) & 0x80u) == 0) {
            unsigned sum = (unsigned)RAM(ent_pos_x + x) + 0x10u + c;
            c = (sum > 0xFFu) ? 1u : 0u;
            a = (uint8_t)sum;
            c = (a >= 0x20u) ? 1u : 0u;
            if (!c) {
                a = RAM(ent_move_dir + x) ^ RAM(ent_pos_x + x);
                if ((a & 0x80u) != 0) {
                    if ((RAM(ent_flags_4a3 + x) & 0x10u) != 0) {
                        /* @LA550 */
                        m->x = x; m->c = c;
                        b0_clear_entity_flag_and_set_speed(m);
                        x = m->x; c = m->c;
                        RAM(ent_flags_4b2 + x) &= 0xFDu;
                        goto L_a4d6;
                    }
                    goto L_a514;
                }
            }
        }
        /* @LA524 */
        y = 0xF0u;
        if ((RAM(ent_flags_4a3 + x) & 0x10u) != 0) {
            c = RAM(game_timer_half) & 1u;
            a = ((RAM(game_timer_half) >> 1) & 0x01u) | 0x10u;
            RAM(tmp_00) = a;
            goto L_a540;
        }
        /* @LA538 */
        if ((RAM(tmp_87) & 0x80u) != 0) {
L_a514:
            m->a = 0x38u; m->x = x; m->c = c; m->z = 0; m->n = 0;
            b0_clear_entity_flag_bit5_and_reset_fields(m);
            x = m->x; c = m->c;
            RAM(ent_flags_4a3 + x) |= 0x10u;
            goto L_a4d6;
        }
        y = 0x80u;
        a = 0xFFu;
L_a540:
        a = (a ^ RAM(ent_flags_4a3 + x)) & 0x40u;
        c = (a >> 7) & 1u;
        a = (uint8_t)(a << 1);
        RAM(ent_move_dir + x) = a;
        RAM(ent_speed + x) = y;
        m->a = y; m->x = x; m->y = y; m->c = c;
        goto L_a4dc;
    }
L_a4d6:
    m->x = x; m->c = c;
    b0_e_a761(m);
    x = m->x; c = m->c;
L_a4d9:
    m->x = x; m->c = c;
    b0_clear_entity_flag_and_calc_x_distance(m);
    x = m->x; c = m->c;
L_a4dc:
    a = RAM(tmp_00);
    if (a == 0) {
        m->a = 0xC8u; m->x = x; m->c = c; m->z = 0; m->n = 1;
        b0_e_8ec7(m);
        x = m->x; c = m->c;
    }
    m->x = x; m->c = c;
    b0_a4f0_core(m);
    b0_far_call_bank5_floor_check(m);
    return 0;
}

/* $A5EE-$A6CF: Stage 1 / general beat-em-up enemy AI update */
void b0_loc_a5ee(M6 *m)
{
    uint8_t a, x = m->x, y, c = m->c;
    a = RAM(lives_or_score);
    c = (a >= 0x06u) ? 1u : 0u;
    if (a == 0x06u) {
        RAM(scroll_gate) = 0x1Eu;
    }
    m->x = x; m->c = c;
    b0_sub_a5b0(m);
    x = m->x; c = m->c;
    y = RAM(unknown_0539 + x);
    if (y != 0) {
        m->x = x; m->y = y; m->c = c; m->z = 0; m->n = (y >> 7) & 1u;
        m6_call(m, 0xA55Eu);
        return;
    }
    if (RAM(ent_state_575 + x) == 0) {
        a = RAM(ent_counter_4df + x);
        c = (a >= 0xC0u) ? 1u : 0u;
        if (!c) {
            RAM(ent_counter_4df + x) = (uint8_t)(a + 1u);
            if (RAM(ent_counter_4df + x) != 0)
                goto L_a615;
        }
        RAM(scroll_gate) = 0x1Eu;
    }
L_a615:
    a = RAM(ent_player_action + x);
    if (a != 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = (a >> 7) & 1u;
        b0_loc_a5a5(m);
        return;
    }
    if (RAM(ent_field_548 + x) != 0) {
        if (RAM(ent_state_575 + x) == 0 || (RAM(ent_flags_4a3 + x) & 0x80u) == 0) {
            m->x = x; m->y = y; m->c = c;
            b0_update_entity_speed_and_call_hit_death(m);
            x = m->x; c = m->c;
            y = RAM(tmp_00);
            if ((RAM(ent_flags_4b2 + x) & 0x08u) != 0) {
                RAM(ent_state_575 + x) = 0xC0u;
                y = 0x01u;
            }
            a = bus_read(m, (uint16_t)(0xA71Eu + y));
            RAM(ent_sprite_frame + x) = a;
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = (a == 0); m->n = (a >> 7) & 1u;
            return;
        }
    }
    /* @LA642 */
    a = RAM(ent_state_575 + x);
    if (a != 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = (a >> 7) & 1u;
        b0_loc_a3f8(m);
        return;
    }
    /* @LA64A */
    m->x = x; m->y = y; m->c = c;
    if (b0_a492_core(m))
        return;
    x = m->x; c = m->c;
    y = RAM(tmp_00);
    if (y != 0) {
        if ((RAM(ent_flags_4a3 + x) & 0x10u) != 0) {
            m->a = 0xEDu; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = 1;
            b0_play_sfx_ch3_preserve_x(m);
            m6_call(m, 0xA737u);
            RAM(ent_sprite_frame + m->x) = m->a;
            return;
        }
        a = bus_read(m, (uint16_t)(0xA71Bu + y));
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = (a == 0); m->n = (a >> 7) & 1u;
        b0_sub_ba43(m);
        a = m->a; x = m->x; c = m->c;
        y = RAM(ent_timer_584 + x);
        c = (y >= 0x60u) ? 1u : 0u;
        if (y == 0x60u) {
            y = RAM(ent_speed + x);
            if (y != 0) {
                RAM(ent_sprite_frame + x) = a;
                m->a = a; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = (y >> 7) & 1u;
                return;
            }
        }
        RAM(ent_timer_584 + x) = (uint8_t)(RAM(ent_timer_584 + x) - 1u);
        if (RAM(ent_timer_584 + x) != 0) {
            RAM(ent_sprite_frame + x) = a;
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = (RAM(ent_timer_584 + x) >> 7) & 1u;
            return;
        }
        m->a = 0x34u; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = 0;
        b0_clear_entity_flag_bit5_and_reset_fields(m);
        return;
    }
    /* @LA67F */
    if (RAM(ent_speed + x) != 0)
        goto L_a6f8;
    y = RAM(ent_field_593 + x) & 0x01u;
    if ((RAM(ent_flags_4b2 + y) & 0x08u) != 0)
        goto L_a6c7;
    a = RAM(lives_or_score);
    c = (a >= 0x06u) ? 1u : 0u;
    if (a == 0x06u)
        goto L_a6a4;
    a = RAM(ent_field_5a2 + x);
    if ((a & 0x80u) != 0)
        goto L_a6aa;
    if (a != 0)
        goto L_a6c7;
    a = RAM(rng_state) & 0x07u;
    if (a == 0)
        goto L_a6b0;
L_a6a4:
    y = 0x3Au;
    a &= 0x01u;
    if (a == 0)
        goto L_a6ef;
L_a6aa:
    RAM(ent_field_5a2 + x)++;
    goto L_a6f8;
L_a6b0:
    if ((RAM(tmp_87) & 0x80u) != 0)
        goto L_a6c7;
    {
        unsigned sum = (unsigned)RAM(ent_pos_x + x) + 0x10u + c;
        c = (sum > 0xFFu) ? 1u : 0u;
        a = (uint8_t)sum;
        c = (a >= 0x20u) ? 1u : 0u;
        if (!c)
            goto L_a6c7;
    }
    RAM(ent_flags_4b2 + x) |= 0x02u;
    goto L_a6f8;
L_a6c7:
    /* Inline $A706: jsr $A8A0; test ent_flags_4b2,y & 8; if set & ent_field_5a2,y >= $30 -> a = $30 */
    m->x = x; m->y = y; m->c = c;
    b0_clear_entity_flag_and_calc_x_distance(m);
    x = m->x; y = m->y; c = m->c;
    a = RAM(ent_flags_4b2 + y) & 0x08u;
    if (a != 0) {
        a = RAM(ent_field_5a2 + y);
        c = (a >= 0x30u) ? 1u : 0u;
        if (c)
            a = 0x30u;
    }
    if (a == 0) {
        /* @LA6D2 */
        if ((RAM(ent_flags_4b2 + y) & 0x40u) != 0)
            goto L_a6f8;
        a = RAM(ent_flags_4a3 + x) & 0x40u;
        c = (a >> 7) & 1u;
        a = (uint8_t)(a << 1);
        RAM(ent_move_dir + x) = a;
        a = RAM(ent_hp + y) & 0x0Fu;
        c = (a >= 0x04u) ? 1u : 0u;
        a = 0x28u;
        if (c)
            goto L_a6f5;
        y = 0x2Au;
L_a6ef:
        RAM(ent_field_5a2 + x) = 0x00u;
        a = y;
L_a6f5:
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = (a == 0); m->n = (a >> 7) & 1u;
        b0_clear_entity_flag_bit5_and_reset_fields(m);
        x = m->x; c = m->c;
    } else {
        c = (a >= 0x30u) ? 1u : 0u;
        if (a == 0x30u)
            goto L_a6f5;
    }
L_a6f8:
    a = RAM(ent_speed + x);
    c = a & 1u;
    a >>= 1;
    m->a = a; m->x = x; m->c = c; m->z = (a == 0); m->n = 0;
    b0_update_entity_facing_direction(m);
    a = bus_read(m, (uint16_t)(0xA71Au + m->y));
    RAM(ent_sprite_frame + m->x) = a;
    m->a = a; m->z = (a == 0); m->n = (a >> 7) & 1u;
}

/* $AD6F-$AD7B: Player normal ground/combat dispatcher */
void b0_loc_ad6f(M6 *m)
{
    m->a = 0xFCu;
    m->z = 0;
    m->n = 1;
    b0_update_entity_speed(m);
    m->a = RAM(ent_field_548 + m->x);
    m->z = (m->a == 0);
    m->n = (m->a >> 7) & 1u;
    if (m->a != 0) {
        m6_call(m, 0xAD93u);
    } else {
        m6_call(m, 0xB037u);
    }
}

/* $ABBA-$AC8F: Player action / platform / boss handler router */
void b0_loc_abba(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(ent_flags_4b2 + x);
    if ((a & 0x10u) != 0) {
        a = RAM(ent_state_575 + x);
        if ((a & 0x80u) != 0) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = 1; m->v = v;
            m6_call(m, 0xABB2u);
            return;
        }
        a = RAM(ent_field_548 + x);
        if (a != 0) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = (a >> 7) & 1u; m->v = v;
            m6_call(m, 0xABB2u);
            return;
        }
        m->a = 0xF0u; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = 1; m->v = v;
        b0_update_entity_speed(m);
        x = m->x; c = m->c; v = m->v;
        if (RAM(unknown_04fd + x) == 0) {
            m->x = x;
            b0_update_entity_move_dir_and_flags_from_joystick(m);
            a = RAM((uint8_t)(joy_pressed + x));
            c = (a >> 7) & 1u;
            a = (uint8_t)(a << 1);
            n = (a >> 7) & 1u;
            if (!n)
                goto L_abef;
            a = RAM(ent_player_state + x);
            c = (a >> 7) & 1u;
            a = (uint8_t)(a << 1);
            tmp = 0x5Au;
            sum = (unsigned)a + tmp + c;
            v = ((~(a ^ tmp) & (a ^ sum)) & 0x80u) != 0;
            c = (sum > 0xFFu) ? 1u : 0u;
            a = (uint8_t)sum;
            m->a = a; m->x = x; m->c = c; m->z = (a == 0); m->n = (a >> 7) & 1u; m->v = v;
            b0_clear_entity_flag_bit5_and_reset_fields(m);
            c = m->c;
        }
        m->a = 0x03u; m->x = x; m->c = c; m->z = 0; m->n = 0; m->v = v;
        b0_step_entity_anim_script(m);
        x = m->x; c = m->c; v = m->v;
        a = 0x00u;
        goto L_abf2;
L_abef:
        a = RAM(ent_field_5a2 + x);
L_abf2:
        y = RAM(ent_y + x);
        z = (y == 0);
        n = (y >> 7) & 1u;
        RAM(ent_stage_2_timer + 8u) = y;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        m6_call(m, 0xB697u);
        return;
    }
    a = RAM(ent_player_action + x);
    if (a != 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = (a >> 7) & 1u; m->v = v;
        b0_sub_92de(m);
        return;
    }
    y = RAM(ent_is_boss + x);
    if (y == 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = 1; m->n = 0; m->v = v;
        b0_loc_ad6f(m);
        return;
    }
    if (RAM(ent_facing_dir_5 + x) != 0)
        RAM(ent_facing_dir_5 + x)--;
    a = RAM(ent_state_575 + x);
    if ((a & 0x80u) != 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = 1; m->v = v;
        b0_loc_ad6f(m);
        return;
    }
    RAM(zp_temp_1b) = 0x00u;
    a = RAM(unknown_05cd + x);
    if (a != 0xFFu) {
        a = RAM(ent_field_548 + y);
        tmp = RAM(unknown_05cd + x);
        sum = (unsigned)a - tmp;
        c = (sum < 0x100u) ? 1u : 0u;
        a = (uint8_t)sum;
        if (!c)
            RAM(zp_temp_1b)--;
        tmp = RAM(ent_z + x);
        sum = (unsigned)a + tmp;
        c = (sum > 0xFFu) ? 1u : 0u;
        a = (uint8_t)sum;
        RAM(ent_z + x) = a;
        a = RAM(zp_temp_1b);
        tmp = RAM(ent_z_hi + x);
        sum = (unsigned)a + tmp + c;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80u) != 0;
        c = (sum > 0xFFu) ? 1u : 0u;
        a = (uint8_t)sum;
        RAM(ent_z_hi + x) = a;
    }
    RAM(unknown_05cd + x) = RAM(ent_field_548 + y);
    RAM(tmp_93) = RAM(ent_field_5a2 + y);
    a = RAM(unknown_04fd + x);
    c = (a >= 0x0Bu) ? 1u : 0u;
    z = (a == 0x0Bu);
    n = (((uint8_t)(a - 0x0Bu)) >> 7) & 1u;
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        m6_call(m, 0xAD74u);
        return;
    }
    c = (a >= 0x35u) ? 1u : 0u;
    z = (a == 0x35u);
    n = (((uint8_t)(a - 0x35u)) >> 7) & 1u;
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        m6_call(m, 0xAD74u);
        return;
    }
    RAM(unknown_00d3) = 0xF0u;
    a = RAM(ent_speed + x);
    c = (a >= 0xFFu) ? 1u : 0u;
    z = (a == 0xFFu);
    if (z) {
        m->a = 0xFFu; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = 1; m->v = v;
        m6_call(m, 0xAD3Fu);
        return;
    }
    x = RAM(unknown_00e5 + 3u);
    a = RAM(ent_hp + x);
    RAM(ent_stage_2_timer + 8u) = a;
    c = (a >= 0xC0u) ? 1u : 0u;
    x = RAM(player_1_input);
    if (!c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = (x == 0); m->n = (x >> 7) & 1u; m->v = v;
        m6_call(m, 0xAC92u);
        return;
    }
    RAM(unknown_00d3) = a;
    RAM(tmp_93) = a;
    a = RAM((uint8_t)(joy_held + x)) & 0x03u;
    if (a == 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = 1; m->n = 0; m->v = v;
        m6_call(m, 0xAC92u);
        return;
    }
    tmp = (uint8_t)((a >> 1) | (c << 7)); c = a & 1u; a = tmp;
    tmp = (uint8_t)((a >> 1) | (c << 7)); c = a & 1u; a = tmp;
    a ^= RAM(ent_move_dir + x);
    z = (a == 0);
    n = (a >> 7) & 1u;
    if (n) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        m6_call(m, 0xACB0u);
        return;
    }
    a = RAM(ent_speed + x);
    c = (a >= 0x20u) ? 1u : 0u;
    z = (a == 0x20u);
    n = (((uint8_t)(a - 0x20u)) >> 7) & 1u;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    if (c) {
        m6_call(m, 0xAD39u);
    } else {
        m6_call(m, 0xAD64u);
    }
}

/* Shared $AA56 tail of b0_loc_aa2b (also jumped to from b0_loc_a9cb when stage table byte == 0). */
static void b0_aa56_tail(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = RAM(lives_or_score), c = m->c, z = m->z, n = m->n, v = m->v, tmp;
    a = RAM(ent_timer_584 + x);
    if (a != 0) {
        RAM(ent_timer_584 + x)--;
        c = (y >= 0x08u) ? 1u : 0u;
        if (y == 0x08u) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = 1; m->n = 0; m->v = v;
            m6_call(m, 0xA9B4u);
            return;
        }
        if (y == 0x02u || y == 0x06u) {
            /* @LAA83 */
            a = RAM(camera_x_hi);
            c = (a >= 0x29u) ? 1u : 0u;
            z = (a == 0x29u);
            n = (((uint8_t)(a - 0x29u)) >> 7) & 1u;
            if (z) {
                m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
                b0_e_8eab(m);
                x = m->x; c = m->c; v = m->v;
                y = RAM(unknown_00e5 + 3u);
                a = x ^ RAM(ent_y + y);
                tmp = (uint8_t)((a >> 1) | (c << 7));
                c = a & 1u;
                a = tmp;
                if (c)
                    goto L_aa76;
                a = RAM(ent_timer_584 + y);
                c = (a >= 0x4Cu) ? 1u : 0u;
                if (!c)
                    goto L_aa76;
                c = (a >= 0x78u) ? 1u : 0u;
                if (c) {
                    if (a == 0x78u)
                        RAM(unknown_00cf) = 0x20u;
                    a = 0x27u;
                    RAM(ent_z_hi + x) = a;
                }
                c = (a >= 0x60u) ? 1u : 0u;
                if (a == 0x60u) {
                    m->a = 0x8Du; m->x = x; m->y = y; m->c = c; m->z = 1; m->n = 0; m->v = v;
                    b0_load_player_action_data_and_decrement_timer(m);
                    x = m->x; y = m->y; c = m->c; v = m->v;
                    a = 0x03u;
                    RAM(ent_vel_y + x) = a;
                    m->a = a; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = 0; m->v = v;
                    b0_e_8eab(m);
                    a = m->a; x = m->x; c = m->c; v = m->v;
                }
                m->a = a; m->x = x; m->y = 0x80u; m->c = c; m->z = 0; m->n = 1; m->v = v;
                m6_call(m, 0xCB6Cu);
                return;
L_aa76:
                a = RAM(unknown_04fd + x);
                z = (a == 0);
                n = (a >> 7) & 1u;
                if (!z) {
                    m->a = 0x03u; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = 0; m->v = v;
                    b0_step_entity_anim_script(m);
                    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
                }
                m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
                m6_call(m, 0xCB70u);
                return;
            }
            /* @LAAC1 */
            y = RAM(ent_is_boss + x);
            if (y != 0)
                goto L_aad5;
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = 1; m->n = 0; m->v = v;
            b0_e_8eab(m);
            x = m->x; y = m->y; c = m->c; v = m->v;
            a = RAM(ent_timer_584 + x);
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = (a == 0); m->n = (a >> 7) & 1u; m->v = v;
            m6_call(m, 0xCB0Au);
            return;
        }
        c = (y >= 0x05u) ? 1u : 0u;
        if (y == 0x05u) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = 1; m->n = 0; m->v = v;
            m6_call(m, 0xCB0Au);
            return;
        }
    }
L_aad5:
    a = RAM(ent_state_575 + x);
    if (a != 0 && (a & 0x80u) == 0)
        RAM(ent_state_575 + x)--;
    a = RAM(ent_index + x);
    if (a != 0)
        RAM(ent_index + x)--;
    c = (y >= 0x04u) ? 1u : 0u;
    if (y == 0x04u) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = 1; m->n = 0; m->v = v;
        m6_call(m, 0x98B2u);
        return;
    }
    a = RAM(ent_flags_4b2 + x) & 0x08u;
    if (a == 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = 1; m->n = 0; m->v = v;
        b0_loc_abba(m);
        return;
    }
    a = RAM(ent_state_575 + x);
    if ((a & 0x80u) != 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = 1; m->v = v;
        b0_loc_abba(m);
        return;
    }
    a = RAM(ent_field_548 + x);
    if (a == 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = 1; m->n = 0; m->v = v;
        m6_call(m, 0xAB1Au);
        return;
    }
    y = RAM(lives_or_score);
    c = (y >= 0x02u) ? 1u : 0u;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = (y == 0x02u); m->n = (((uint8_t)(y - 0x02u)) >> 7) & 1u; m->v = v;
    if (y != 0x02u) {
        b0_loc_abba(m);
    } else {
        m6_call(m, 0xAB02u);
    }
}

/* $AA2B-$AB01: Player z-height check + stage router */
void b0_loc_aa2b(M6 *m)
{
    uint8_t x = m->x;
    b0_calc_entity_z_height_and_apply_offset(m);
    if (!m->z && !m->n) {
        if ((RAM(ent_state_575 + x) & 0x80u) == 0) {
            RAM(unknown_04fd + x) = 0x00u;
            RAM(ent_vel_y + x) = 0x04u;
            m->a = 0x04u; m->x = x; m->z = 0; m->n = 0;
            m6_call(m, 0x8F3Cu);
            x = m->x;
            RAM(ent_state_575 + x) = 0xA0u;
            RAM(ent_field_548 + x) = 0xACu;
        }
    }
    b0_aa56_tail(m);
}

/* $A9CB-$AA04: Top-level Player 1/2 entity update handler */
void b0_loc_a9cb(M6 *m)
{
    uint8_t a, x = m->x, y, c = 0;
    a = RAM(lives_or_score);
    c = (a >= 0x03u) ? 1u : 0u;
    if (a == 0x03u && RAM(ent_facing_dir_5 + x) != 0) {
        RAM((uint8_t)(joy_held + x)) &= 0x92u;
        RAM((uint8_t)(joy_pressed + x)) &= 0x92u;
    }
    if (RAM(0x05D1u + x) != 0) {
        a = RAM(ent_state_575 + x);
        c = (a >= 0x10u) ? 1u : 0u;
        if (!c) {
            RAM(0x05D1u + x)--;
            RAM(ent_state_575 + x) = 0x50u;
            m->a = 0xD0u; m->x = x; m->c = c; m->z = 0; m->n = 1;
            b0_load_player_action_data_and_decrement_timer(m);
            x = m->x; c = m->c;
        }
    }
    y = RAM(lives_or_score);
    a = bus_read(m, (uint16_t)(0xAA03u + y));
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = (a == 0); m->n = (a >> 7) & 1u;
    if (a != 0) {
        b0_loc_aa2b(m);
    } else {
        b0_aa56_tail(m);
    }
}

/* ---- Native C hardware shell (b0_wave12_stage4.c) ---- */
/* M15_SHELL: bank 0 GAMEPLAY $9491 */
/* M15_HOOK: bank 0 LIVE $8F6D=b0_e_8f6d:85 */
/* M15_HOOK: bank 0 GAMEPLAY $9495=b0_e_9495:240 */
/* M15_HOOK: bank 0 GAMEPLAY $C691=b0_e_c691:350 */
/* Wave 12: Stage 4 Space engine — $8F6D velocity integrator hook, $C691 space laser-vs-enemy
 * collision scan, and $9491/$9495 space laser/particle spawner. */

/* $C691-$C7AA (mid-entry of b0:$C687): Stage 4 laser-vs-enemy hitbox collision loop */
void b0_e_c691(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = 0, c = m->c;
    RAM(tmp_1c) = a;
    c = (a >> 7) & 1u;
    a = (uint8_t)(a << 1);
    RAM(tmp_1d) = a;
    RAM(zp_temp_1b) = 0x0Eu;

    for (;;) {
        a = RAM(ent_field_0681 + y);
        if (a != 0) {
            uint8_t fl = RAM(unknown_0684 + y) & 0x03u;
            c = (fl >= 0x03u) ? 1u : 0u;
            if (fl != 0x03u) {
                /* X range check: sbc ent_x,x (with current C=0 since fl < 3!) then adc tmp_1c */
                unsigned s1 = (unsigned)RAM(ent_field_0681 + y) - (unsigned)RAM(ent_x + x) - (unsigned)(1u - c);
                c = (s1 < 0x100u) ? 1u : 0u;
                unsigned s2 = (s1 & 0xFFu) + (unsigned)RAM(tmp_1c) + c;
                c = (s2 > 0xFFu) ? 1u : 0u;
                a = (uint8_t)s2;
                c = (a >= RAM(tmp_1d)) ? 1u : 0u;
                if (!c) {
                    /* Y range check */
                    unsigned sy1 = (unsigned)RAM(unknown_0683 + y) - (unsigned)RAM(ent_y + x) - (unsigned)(1u - c);
                    c = (sy1 < 0x100u) ? 1u : 0u;
                    unsigned sy2 = (sy1 & 0xFFu) + (unsigned)RAM(tmp_1c) + c;
                    c = (sy2 > 0xFFu) ? 1u : 0u;
                    a = (uint8_t)sy2;
                    c = (a >= RAM(tmp_1d)) ? 1u : 0u;
                    if (!c) {
                        /* Laser hit! */
                        RAM(ent_field_0681 + y) = 0x00u;
                        RAM(0x00D2u) = (RAM(unknown_0684 + y) & 0x03u) ^ 0x01u;
                        a = RAM(ent_field_3c2 + x);
                        if (a == 0x27u) {
                            goto L_c6f6;
                        } else if (a == 0x2Au) {
                            RAM(tmp_93) = y;
                            RAM(ent_field_548 + x) = 0x05u;
                            RAM(ent_hp + x)--;
                            goto L_c704;
                        } else if (a == 0x28u) {
                            if ((RAM(ent_hp + x) >> 1) == 0) {
                                m->a = (RAM(ent_flags_4a3 + x) & 0x03u) | 0x04u;
                                m->x = x; m->y = RAM(0x00D2u);
                                b0_award_points_and_spawn_popup(m);
                                x = m->x;
                            }
                            RAM(ent_field_548 + x) = 0x18u;
L_c6f6:
                            {
                                unsigned hp = (unsigned)RAM(ent_hp + x) - 2u;
                                c = (hp < 0x100u) ? 1u : 0u;
                                if (!c) {
                                    /* @LC720 */
                                    m->a = 0x41u; m->x = x; m->y = y; m->c = c;
                                    b0_load_player_action_data_and_decrement_timer(m);
                                    x = RAM(player_1_input);
                                    if (x != 0)
                                        goto L_c77c;
                                    if (RAM(ent_sprite_frame + x) == 0x5Cu)
                                        goto L_c701;
                                    RAM(ent_field_548 + x) = 0xFFu;
                                    m->a = 0xFFu; m->x = x; m->c = 1u; m->z = 0; m->n = 1;
                                    m15_delay_cycles(m, 300);
                                    return;
                                }
                                RAM(ent_hp + x) = (uint8_t)hp;
                            }
L_c701:
                            m->x = x; m->y = y; m->c = c;
                            m6_call(m, 0xEE12u);
L_c704:
                            m->a = 0x25u; m->x = x; m->y = y;
                            b0_load_player_action_data_and_decrement_timer(m);
                            b0_sub_c7e7(m);
                            y = RAM(tmp_93);
                            x = RAM(player_1_input);
                            c = m->c;
                        } else {
                            /* @LC736: asteroid split or destroy */
                            a = RAM(tmp_1c);
                            c = (a >= 0x08u) ? 1u : 0u;
                            if (a == 0x08u) {
                                m->y = RAM(0x00D2u); m->a = 0x01u; m->x = x;
                                b0_award_points_and_spawn_popup(m);
                                RAM(ent_field_5a2 + m->x) = 0x04u;
                                m->y = 0x01u; m->a = 0x30u;
                                m6_call(m, 0xBEA4u);
                                m15_delay_cycles(m, 300);
                                return;
                            }
                            c = (a >= 0x07u) ? 1u : 0u;
                            if (a == 0x07u)
                                goto L_c701;
                            c = RAM(ent_timer_584 + x) & 1u;
                            RAM(ent_timer_584 + x) >>= 1;
                            {
                                unsigned sp = (unsigned)RAM(ent_speed + x) + 0x20u + c;
                                c = (sp > 0xFFu) ? 1u : 0u;
                                RAM(ent_speed + x) = (uint8_t)sp;
                            }
                            m->x = x; m->y = y; m->c = c;
                            b0_sub_fda3(m);
                            c = m->c;
                            m->y = RAM(player_1_input);
                            b0_swap_entity_fields_between_players(m);
                            x = m->x; y = m->y;
                            RAM(ent_sprite_frame + x) = 0x00u;
                            RAM(ent_field_3c2 + x) = 0x24u;
                            RAM(ent_timer_584 + x) = RAM(ent_timer_584 + y);
                            RAM(ent_speed + x) = RAM(ent_speed + y);
                            {
                                unsigned d1 = (unsigned)RAM(ent_move_dir + y) - 0x18u - (unsigned)(1u - c);
                                c = (d1 < 0x100u) ? 1u : 0u;
                                RAM(ent_move_dir + y) = (uint8_t)d1;
                                unsigned d2 = (d1 & 0xFFu) + 0x30u + c;
                                c = (d2 > 0xFFu) ? 1u : 0u;
                                RAM(ent_move_dir + x) = (uint8_t)d2;
                            }
                            m->x = x; m->y = y; m->c = c;
                            b0_sub_fda3(m);
                            b0_swap_entity_fields_between_players(m);
                            x = m->x;
L_c77c:
                            if (RAM(ent_field_3c2 + x) == 0x27u) {
                                uint8_t eb = RAM(unknown_00eb);
                                RAM(unknown_00eb) = (uint8_t)(eb + 1u);
                                m->a = eb; m->x = x; m->y = RAM(0x00D2u);
                                b0_award_points_and_spawn_popup(m);
                                x = m->x;
                            }
                            RAM(ent_field_5a2 + x) = 0x03u;
                            m->x = x; m->y = 0x01u; m->a = 0x60u;
                            m6_call(m, 0xBEA4u);
                            m15_delay_cycles(m, 300);
                            return;
                        }
                    }
                }
            }
        }
        /* @LC687 loop tail */
        {
            unsigned ny = (unsigned)y + 9u;
            c = (ny > 0xFFu) ? 1u : 0u;
            y = (uint8_t)ny;
        }
        RAM(zp_temp_1b)--;
        if (RAM(zp_temp_1b) == 0) {
            m->a = y; m->x = x; m->y = y; m->c = c; m->z = 1; m->n = 0;
            m15_delay_cycles(m, 350);
            return;
        }
    }
}

/* $9495-$95D8 (mid-entry of b0:$9491): Stage 4 space laser / thruster-spark slot allocator & init */
void b0_e_9495(M6 *m)
{
    uint8_t a = m->a, y = m->y, x = m->x, c = m->c;
    RAM(zp_temp_1b) = a;
    for (;;) {
        if (RAM(ent_field_0681 + y) == 0)
            break;
        /* $9485 tail */
        {
            unsigned ny = (unsigned)y + 9u;
            c = (ny > 0xFFu) ? 1u : 0u;
            y = (uint8_t)ny;
        }
        RAM(zp_temp_1b)--;
        if (RAM(zp_temp_1b) == 0) {
            /* $946F rts */
            m->a = y; m->x = x; m->y = y; m->c = c; m->z = 1; m->n = 0;
            m15_delay_cycles(m, 140);
            return;
        }
    }
    RAM(tmp_1c) = y;
    {
        /* lda #$7B; clc; sbc tmp_1c -> 0x7A - y */
        unsigned s = 0x7Bu - (unsigned)y - 1u;
        c = (s < 0x100u) ? 1u : 0u;
        RAM(ent_field_94) = (uint8_t)s;
    }
    x = 0x0Eu;
    y = RAM(player_1_input);
    RAM(0x00D2u) = RAM(ent_state_575 + y);
    {
        unsigned md = (unsigned)RAM(ent_move_dir + y) + 4u;
        c = (md > 0xFFu) ? 1u : 0u;
        m->a = (uint8_t)md; m->x = x; m->y = y; m->c = c; m->z = ((uint8_t)md == 0); m->n = (((uint8_t)md) >> 7) & 1u;
        m6_call(m, 0xEFAAu);
        x = m->x; y = m->y; c = m->c;
    }
    if ((RAM(ent_field_94) & 0x80u) != 0) {
        a = (y >= 2u) ? 0x80u : 0x68u;
        c = (y >= 2u) ? 1u : 0u;
        unsigned s = (unsigned)a + (unsigned)RAM(ent_move_dir + y) + c;
        c = (s > 0xFFu) ? 1u : 0u;
        RAM(ent_move_dir + x) = (uint8_t)s;
    }
    m->a = 0xF0u; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = 1;
    b0_e_8f6d(m);
    x = m->x; c = m->c;
    y = RAM(player_1_input);
    if ((RAM(ent_field_94) & 0x80u) != 0) {
        unsigned s = (unsigned)RAM(ent_move_dir + y) - 0x38u - (unsigned)(1u - c);
        c = (s < 0x100u) ? 1u : 0u;
        RAM(ent_move_dir + x) = (uint8_t)s;
        m->x = x; m->y = y; m->c = c;
        b0_advance_rng_state(m);
        a = m->a; x = m->x; y = m->y; c = m->c;
        RAM(tmp_93) = a;
        c = (y >= 2u) ? 1u : 0u;
        if (!c) {
            m->a = a; m->x = x; m->y = y; m->c = c;
            b0_e_8f6d(m);
            x = m->x; c = m->c;
            a = RAM(tmp_93);
            c = a & 1u;
            a >>= 1;
            m->a = a; m->x = x; m->c = c; m->z = (a == 0); m->n = 0;
            b0_e_8f6d(m);
            x = m->x; c = m->c;
        }
    }
    /* @L94EE */
    y = RAM(tmp_1c);
    {
        unsigned sx = (unsigned)RAM(ent_x + x) - 3u - (unsigned)(1u - c);
        c = (sx < 0x100u) ? 1u : 0u;
        RAM(ent_field_0681 + y) = (uint8_t)sx;
        unsigned sy = (unsigned)RAM(ent_y + x) + 2u + c;
        c = (sy > 0xFFu) ? 1u : 0u;
        RAM(unknown_0683 + y) = (uint8_t)sy;
    }
    y = RAM(player_1_input);
    RAM(ent_x + x) = 0;
    RAM(ent_x_frac + x) = 0;
    RAM(ent_y + x) = 0;
    RAM(ent_y_frac + x) = 0;
    if ((RAM(ent_field_94) & 0x80u) == 0) {
        uint8_t st = RAM(ent_state_575 + y);
        c = (st >> 7) & 1u;
        a = 0x80u;
        if (c)
            goto L_956d;
        if (RAM(ent_field_3c2 + y) == 0x2Au && RAM(ent_timer_584 + y) == 0x09u) {
            m->a = 0xC0u; m->x = x; m->y = y; m->c = 1u;
            b0_e_8f6d(m);
            x = m->x; c = m->c;
            y = RAM(player_1_input);
        }
        m->a = RAM(ent_speed + y); m->x = x; m->y = y; m->c = c;
        b0_e_8f6d(m);
        x = m->x; c = m->c;
        y = RAM(player_1_input);
        c = (y >= 2u) ? 1u : 0u;
        if (c)
            goto L_9570;
        a = 0xF0u;
        goto L_956d;
    } else {
        /* @L954B */
        uint8_t r93 = RAM(tmp_93);
        c = (y >= 2u) ? 1u : 0u;
        uint8_t c2 = (r93 >> 1) & 1u;
        unsigned s1 = (unsigned)(r93 >> 2) + 0x60u + c2;
        c = (s1 > 0xFFu) ? 1u : 0u;
        unsigned s2 = (s1 & 0xFFu) + (unsigned)RAM(ent_move_dir + y) + c;
        c = (s2 > 0xFFu) ? 1u : 0u;
        RAM(ent_move_dir + x) = (uint8_t)s2;
        if ((RAM(ent_state_575 + y) & 0x80u) != 0) {
            unsigned sd = (unsigned)RAM(ent_field_548 + y) + 0x80u + c;
            c = (sd > 0xFFu) ? 1u : 0u;
            a = 0x40u;
        } else {
            uint8_t sp = RAM(ent_speed + y);
            c = sp & 1u;
            unsigned t1 = (unsigned)(sp >> 1) + (unsigned)RAM(ent_field_5a2 + y) + c;
            c = (t1 > 0xFFu) ? 1u : 0u;
            unsigned t2 = (t1 & 0xFFu) + 0x20u + c;
            c = (t2 > 0xFFu) ? 1u : 0u;
            a = (uint8_t)t2;
        }
L_956d:
        m->a = a; m->x = x; m->y = y; m->c = c;
        b0_e_8f6d(m);
        x = m->x; c = m->c;
    }
L_9570:
    y = RAM(tmp_1c);
    if ((RAM(ent_field_94) & 0x80u) != 0) {
        a = RAM(ent_x_frac + x) & 0xFCu;
    } else {
        uint8_t p1 = RAM(player_1_input);
        c = (p1 >= 2u) ? 1u : 0u;
        if (c) {
            a = RAM(ent_x_frac + x) | 0x03u;
        } else {
            a = ((RAM(ent_x_frac + x) & 0xFCu) | p1) ^ 0x01u;
        }
    }
    RAM(unknown_0684 + y) = a;
    RAM(unknown_0685 + y) = RAM(ent_x + x);
    RAM(0x0686u + y) = RAM(ent_y_frac + x);
    RAM(unknown_0687 + y) = RAM(ent_y + x);
    x = RAM(player_1_input);
    {
        uint8_t et = RAM(ent_field_3c2 + x);
        c = (et >= 0x27u) ? 1u : 0u;
        if (et == 0x27u) {
            uint8_t md = RAM(ent_move_dir + x);
            c = (md >> 4) & 1u;
            x = md >> 5;
            a = bus_read(m, (uint16_t)(0x95D9u + x));
            if (a != 0)
                goto L_95d5;
        }
    }
    a = 0x40u;
    {
        uint8_t d2 = RAM(0x00D2u);
        uint8_t nc = (d2 >> 7) & 1u;
        RAM(0x00D2u) = (uint8_t)((d2 << 1) | c);
        c = nc;
        if (c) goto L_95d5;
    }
    a = 0x48u;
    {
        uint8_t f94 = RAM(ent_field_94);
        uint8_t nc = (f94 >> 7) & 1u;
        RAM(ent_field_94) = (uint8_t)((f94 << 1) | c);
        c = nc;
        if (!c) goto L_95d5;
    }
    m->a = a; m->x = x; m->y = y; m->c = c;
    b0_advance_rng_state(m);
    x = m->x; y = m->y; c = m->c;
    a = 0x50u;
L_95d5:
    RAM(unknown_0688 + y) = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = (a == 0); m->n = (a >> 7) & 1u;
    m15_delay_cycles(m, 240);
}

void b0_spawn_stage4_space_laser_or_spark(M6 *m)
{
    m->a = 0x0Eu;
    m->y = 0x7Eu;
    b0_e_9495(m);
}

/* ---- Native C hardware shell (b0_wave13_stage4.c) ---- */
/* M15_SHELL: bank 0 GAMEPLAY $98B2 $B291 */
/* Wave 13: Stage 4 player ship ($98B2) and Stage 1/7 player attack/jump check ($B291). */

/* $B291-$B304: player B-button / attack / jump-kick check (Stages 1 & 7) */
void b0_loc_b291(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c;
    a = RAM(joy_held + x) & 0x40u;
    if (a == 0)
        goto L_b2b5;
    a = RAM(joy_pressed + x) & 0x40u;
    if (a != 0)
        goto L_b2b8;
    if (RAM(unknown_04fd + x) == 0)
        goto L_b2b5;
    if ((RAM(unknown_0539 + x) & 0x20u) == 0 && (RAM(ent_flags_4b2 + x) & 0x80u) == 0)
        goto L_b2b5;
    if ((RAM(ent_flags_4a3 + x) & 0x04u) != 0)
        goto L_b2b8;
L_b2b5:
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = (a == 0); m->n = (a >> 7) & 1u;
    m6_call(m, 0xB60Du);
    return;

L_b2b8:
    if (RAM(unknown_04fd + x) != 0 && (RAM(ent_flags_4a3 + x) & 0x04u) == 0) {
        m->a = 0; m->x = x; m->y = y; m->c = c; m->z = 1; m->n = 0;
        m6_call(m, 0xB60Du);
        return;
    }
    RAM(unknown_00d1) = 0x02u;
    a = RAM(unknown_0539 + x);
    c = (a >> 7) & 1u;
    a = (uint8_t)(a << 1);
    if ((a & 0x80u) == 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = (a == 0); m->n = 0;
        m6_call(m, 0xB338u);
        return;
    }
    if (RAM(ent_move_dir + x) == 0 && (RAM(ent_flags_4a3 + x) & 0x10u) != 0) {
        a = 0xFCu;
        goto L_b2fa;
    }
    RAM(ent_flags_4a3 + x) = 0x40u;
    m->a = 0x03u; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = 0;
    m6_call(m, 0x8B5Fu);
    a = m->a; x = m->x; y = m->y; c = m->c;
    if (!m->n) {
        uint8_t hp = RAM(ent_hp + y) & 0x0Fu;
        c = (hp >= 0x04u) ? 1u : 0u;
        a = 0xF2u;
        if (!c)
            goto L_b2fa;
    }
    a = 0xF0u;
L_b2fa:
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = (a == 0); m->n = (a >> 7) & 1u;
    m6_call(m, 0xD266u);
    x = m->x; y = m->y; c = m->c;
    RAM(ent_flags_4a3 + x) = 0x00u;
    m->a = 0x00u; m->x = x; m->y = y; m->c = c; m->z = 1; m->n = 0;
    m6_call(m, 0xB60Du);
}

/* $98B2-$9A06: Stage 4 Space player ship main handler (#1 Stage 4 hotspot!) */
void b0_update_stage4_space_player_ship(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = m->z, n = m->n, v = m->v, tmp;
    unsigned sum;
    uint8_t saved_dir;

    a = (uint8_t)((RAM(ent_flags_4a3 + x) & 0xDCu) | RAM(player_1_input));
    RAM(ent_flags_4a3 + x) = a;
    saved_dir = RAM(ent_move_dir + x);
    RAM(ent_move_dir + x) = RAM(unknown_05b3 + x);
    a = RAM(ent_facing_dir_5 + x);
    tmp = 0x03u;
    sum = (unsigned)a - tmp;
    v = (((a ^ tmp) & (a ^ sum)) & 0x80u) != 0;
    c = (sum < 0x100u) ? 1u : 0u;
    a = (uint8_t)sum;
    if (!c)
        a = 0x00u;
    z = (a == 0);
    n = (a >> 7) & 1u;
    RAM(ent_facing_dir_5 + x) = a;

    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_e_8f6d(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;

    if (RAM(ent_field_548 + x) == 0 && (RAM(ent_state_575 + x) & 0x80u) == 0 &&
        (RAM(ent_title_screen_stage) ^ 0x06u) == 0) {
        m->a = 0; m->c = c; m->z = 0; m->n = 0; m->v = v;
        far_call(m, 0x02u, 0x24u);
        m6_call(m, 0xB68Cu);
        x = m->x; y = m->y;
        a = saved_dir;
        RAM(zp_temp_1b) = a;
        sum = (unsigned)a - 0x68u;
        c = (sum < 0x100u) ? 1u : 0u;
        a = (uint8_t)sum;
        if (a != 0) {
            uint8_t nc = (a >> 7) & 1u;
            c = nc;
            a = c ? 0x04u : 0xFCu;
        }
        tmp = RAM(zp_temp_1b);
        sum = (unsigned)a + tmp;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80u) != 0;
        c = (sum > 0xFFu) ? 1u : 0u;
        a = (uint8_t)(sum & 0xFCu);
        RAM(ent_move_dir + x) = a;
        goto L_9938;
    }

    RAM(ent_move_dir + x) = saved_dir;
    a = RAM(unknown_00da);
    if (a != 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        m6_call(m, 0x8F6Au);
        a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
    }
    m->a = a; m->c = c; m->z = 0; m->n = 0; m->v = v;
    far_call(m, 0x05u, 0x2Au);
    x = m->x; y = m->y; v = m->v;
    a = x;
    x = RAM(player_1_input);
    c = (a >> 7) & 1u;
    a = (uint8_t)(a << 1);
    if (!c) {
        uint8_t d2;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        m6_call(m, 0x8F6Au);
        x = m->x; y = m->y; c = m->c; v = m->v;
        d2 = RAM(ent_move_dir + x);
        RAM(ent_move_dir + x) = d2 ^ 0x80u;
        a = RAM(ent_field_5a2 + x);
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = (a == 0); m->n = (a >> 7) & 1u; m->v = v;
        b0_e_8f6d(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        RAM(ent_move_dir + x) = d2;
    }

L_9938:
    if (RAM(unknown_00da) == 0) {
        m->x = x; m->y = y; m->c = c;
        m6_call(m, 0x9CD6u);
        y = m->y; c = m->c;
        if ((RAM(ent_state_575 + x) & 0x80u) != 0) {
            a = RAM(ent_field_548 + x);
            c = (a >= 0x30u) ? 1u : 0u;
            if (a == 0x30u) {
                m->a = a; m->x = x; m->y = y; m->c = c; m->z = 1; m->n = 0; m->v = v;
                m6_call(m, 0x9A2Du);
                return;
            }
            if (c) {
                a ^= 0x90u;
                if (a != 0)
                    goto L_9997;
                RAM(ent_field_548 + x) = 0;
                RAM(ent_hit_state + x) = 0;
                tmp = (uint8_t)(RAM((uint8_t)(player_lives + x)) - 1u);
                RAM((uint8_t)(player_lives + x)) = tmp;
                z = (tmp == 0);
                n = (tmp >> 7) & 1u;
                if (n) {
                    m->a = 0; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
                    m6_call(m, 0xEE43u);
                    m6_call(m, 0xD21Bu);
                    return;
                }
                RAM(ent_state_575 + x) = 0x60u;
                m->a = 0x2Fu; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = 0; m->v = v;
                m6_call(m, 0x9D5Eu);
                x = m->x; c = m->c;
                a = RAM(ent_move_dir + x);
                tmp = 0x9Fu;
                sum = (unsigned)a + tmp + c;
                v = ((~(a ^ tmp) & (a ^ sum)) & 0x80u) != 0;
                c = (sum > 0xFFu) ? 1u : 0u;
                RAM(ent_move_dir + x) = (uint8_t)sum;
                RAM(player_hit_cnt)++;
            }
        }
    }

    y = RAM(ent_timer_584 + x);
    if (y != 0) {
        RAM(ent_x_hi + x) = y;
        RAM(ent_flags_4a3 + x) = x | 0x20u;
        c = (y >= 0x40u) ? 1u : 0u;
        if (!c) {
            RAM(ent_x_hi + x) = 0x00u;
            c = (y >= 0x2Du) ? 1u : 0u;
            if (!c) {
                m->a = x | 0x20u; m->x = x; m->y = y; m->c = c; m->v = v;
                b0_spawn_stage4_space_laser_or_spark(m);
                x = m->x; y = m->y; c = m->c; v = m->v;
            }
        }
        goto L_9997;
    }

    if ((RAM(ent_flags_4a3 + x) & 0x80u) == 0) {
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_spawn_stage4_space_laser_or_spark(m);
        y = m->y; c = m->c; v = m->v;
    }
    x = RAM(player_1_input);
    if ((RAM(ent_state_575 + x) & 0x80u) == 0) {
        a = RAM((uint8_t)(joy_held + x)) & 0x40u;
        z = (a == 0);
        n = (a >> 7) & 1u;
        if (!z) {
            a = RAM(unknown_05cd + x);
            if ((a & 0x80u) != 0)
                goto L_99E1;
            tmp = 0x03u;
            sum = (unsigned)a + tmp;
            v = ((~(a ^ tmp) & (a ^ sum)) & 0x80u) != 0;
            a = (uint8_t)sum;
            z = (a == 0);
            n = (a >> 7) & 1u;
        }
        RAM(unknown_05cd + x) = a;
        if (n) {
            m->x = x; m->z = z;
            m6_call(m, 0xFDB8u);
            x = m->x; z = m->z;
            if (!z)
                goto L_99E1;
            y = RAM(player_1_input);
            m->x = x; m->y = y;
            m6_call(m, 0xEFADu);
            RAM(ent_x + x) = 0x80u;
            RAM(ent_y + x) = 0x80u;
            RAM(ent_player_action + x) = y;
            RAM(ent_flags_4a3 + x) = y;
            RAM(ent_field_3c2 + x) = 0x25u;
            x = RAM(player_1_input);
            m->a = 0x35u; m->x = x; m->y = y; m->v = v;
            m6_call(m, 0x9470u);
            y = m->y; v = m->v;
        }
L_99E1:
        x = RAM(player_1_input);
        a = RAM((uint8_t)(joy_pressed + x));
        c = (a >> 7) & 1u;
        a = (uint8_t)(a << 1);
        n = (a >> 7) & 1u;
        if (n) {
            m->a = 0x23u; m->x = x; m->y = y; m->c = c; m->v = v;
            m6_call(m, 0x9470u);
            x = m->x; c = m->c; v = m->v;
            m->a = 0x0Eu; m->x = x; m->y = 0x00u; m->c = c; m->z = 0; m->n = 0; m->v = v;
            b0_e_9495(m);
            x = m->x; y = m->y; c = m->c; v = m->v;
        }
    }

L_9997:
    a = (uint8_t)(RAM(ent_timer_584 + x) | RAM(ent_state_575 + x));
    z = (a == 0);
    n = (a >> 7) & 1u;
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        m6_call(m, 0x89B4u);
        a = m->a; y = m->y; c = m->c; v = m->v;
        x = RAM(player_1_input);
        z = (x == 0);
        n = (x >> 7) & 1u;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    m6_call(m, 0x9A07u);
    m6_call(m, 0xBA3Fu);
}

/* ---- Native C hardware shell (b0_wave16_pure.c) ---- */
/* M15_SHELL: bank 0 GAMEPLAY $8E1B $8F68 $9157 $91C6 $92D3 $9C3C $A422 $B335 $B372 $B8F7 $BFC6 $C382 $C426 $CAAD $CBA9 $CC80 $D19B $DA74 $DC66 $DC81 $E07F $E4DD $E82B $E867 $EB53 $EC3D $ECA7 $ECB4 $ECC2 $F3CB $FDB6 */
/* Wave 16 (Bank 0 gameplay-safe): +31 Bank 0 gameplay stubs, fallthroughs & pure helpers. */























void b0_sub_8e1b(M6 *m)
{
    RAM(unknown_00da) = 0x01u;
    m->a = 0x01u; m->z = 0; m->n = 0;
    b0_sub_8e1f(m);
}

void b0_sub_8f68(M6 *m)
{
    uint8_t x = RAM(player_1_input);
    m->x = x; m->z = (x == 0); m->n = (x >> 7) & 1u;
    b0_apply_entity_speed_and_direction(m);
}

void b0_sub_9157(M6 *m)
{
    uint8_t v = (uint8_t)(RAM(ent_counter_4df + m->x) - 1u);
    RAM(ent_counter_4df + m->x) = v;
    m->z = (v == 0); m->n = (v >> 7) & 1u;
    if (v == 0)
        b0_clear_entity_collision_buffer(m);
}

void b0_loc_91c6(M6 *m)
{
    uint8_t y = RAM(player_1_input);
    m->y = y; m->z = (y == 0); m->n = (y >> 7) & 1u;
    b0_sub_91c8(m);
}

void b0_sub_92d3(M6 *m)
{
    m->a = 0xE8u; m->z = 0; m->n = 1;
    b0_e_8ec7(m);
}

void b0_sub_9c3c(M6 *m)
{
    uint8_t a = RAM(ent_pos_x + m->x);
    unsigned diff = (unsigned)a - 0x18u;
    m->a = a;
    m->c = (diff < 0x100u) ? 1u : 0u;
    m->z = ((uint8_t)diff == 0);
    m->n = ((uint8_t)diff >> 7) & 1u;
    if (!m->c) {
        m->a = 0x18u; m->z = 0; m->n = 0;
        b0_set_ent_x_from_camera_plus_a(m);
        RAM(ent_move_dir + m->x) = 0x00u;
        m->a = 0x00u; m->z = 1; m->n = 0;
    }
    b0_sub_9c4d(m);
}

void b0_rts_enemy_death_done(M6 *m)
{
    (void)m;
}

void b0_sub_b335(M6 *m)
{
    b0_e_b38c(m);
}

void b0_loc_b372(M6 *m)
{
    b0_loc_b171(m);
}

void b0_loc_b8f7(M6 *m)
{
    (void)m;
}

void b0_sub_bfc6(M6 *m)
{
    m->a = 0xF0u; m->z = 0; m->n = 1;
    b0_set_entity_state_and_facing(m);
}

void b0_loc_c382(M6 *m)
{
    RAM(ent_counter_4df + m->x) = m->a;
    b0_loc_c385(m);
}

void b0_sub_c426(M6 *m)
{
    b0_e_c7f1(m);
}

void b0_sub_caad(M6 *m)
{
    b0_apply_entity_speed_and_direction(m);
}

void b0_sub_cba9(M6 *m)
{
    b0_clear_entity_collision_buffer(m);
}

void b0_loc_cc80(M6 *m)
{
    b0_loc_cbd6(m);
}

void b0_sub_d19b(M6 *m)
{
    uint8_t y = RAM(ent_field_548 + m->x);
    m->y = y; m->z = (y == 0); m->n = (y >> 7) & 1u;
    if (y == 0)
        b0_clear_entity_flag_bit5_and_reset_fields(m);
}

void b0_loc_da74(M6 *m)
{
    m->a = 0x39u; m->z = 0; m->n = 0;
    b0_sub_da76(m);
}

void b0_sub_dc66(M6 *m)
{
    RAM(ent_field_548 + m->x) = (uint8_t)(RAM(ent_field_548 + m->x) - 2u);
    m->y = 0x04u; m->z = 0; m->n = 0;
    b0_sub_dc6e(m);
}

void b0_sub_dc81(M6 *m)
{
    b0_clear_entity_collision_buffer(m);
}

void b0_sub_e07f(M6 *m)
{
    b0_clear_entity_collision_buffer(m);
}

void b0_sub_e4dd(M6 *m)
{
    uint8_t a = (uint8_t)(m->a & 0x1Fu);
    uint8_t y = (uint8_t)(a - 1u);
    m->a = a; m->y = y; m->z = (y == 0); m->n = (y >> 7) & 1u;
    b0_update_stage2_ship_entity_state_and_flags(m);
}

void b0_sub_e82b(M6 *m)
{
    b0_clear_entity_collision_buffer(m);
}

void b0_sub_e867(M6 *m)
{
    b0_clear_entity_collision_buffer(m);
}

void b0_sub_eb53(M6 *m)
{
    b0_clear_entity_collision_buffer(m);
}

void b0_sub_ec3d(M6 *m)
{
    uint8_t a = RAM(ent_speed + m->x);
    m->a = a; m->z = (a == 0); m->n = (a >> 7) & 1u;
    b0_update_entity_facing_direction(m);
}

void b0_check_entity_y_vs_cam_eca7(M6 *m)
{
    uint8_t y_lo = RAM(ent_y + m->x);
    uint8_t z_lo = RAM(ent_z + m->x);
    uint8_t a1 = (uint8_t)(y_lo - z_lo);
    uint8_t cam = RAM(unknown_008f);
    uint8_t a2 = (uint8_t)(a1 - cam);
    uint8_t v = (((a1 ^ cam) & (a1 ^ a2)) & 0x80u) ? 1u : 0u;
    unsigned cmp = (unsigned)a2 - 0xE8u;
    m->a = a2;
    m->v = v;
    m->c = (cmp < 0x100u) ? 1u : 0u;
    m->z = ((uint8_t)cmp == 0);
    m->n = ((uint8_t)cmp >> 7) & 1u;
}

void b0_sub_ecb4(M6 *m)
{
    m->a = 0x56u; m->z = 0; m->n = 0;
    b0_queue_dual_channel_sfx(m);
}

void b0_sub_ecc2(M6 *m)
{
    b0_far_call_bank5_floor_check(m);
    b0_check_game_timer_bit_and_toggle_entity_flag(m);
}

void b0_loc_f3cb(M6 *m)
{
    m->a = 0x80u; m->z = 0; m->n = 1;
    b0_update_entity_speed_and_decrement_cooldown(m);
}

void b0_loc_fdb6(M6 *m)
{
    if (m->z) {
        /* beq $FDBB: cpx #$0E; lda #$00; bcc rts; txa; rts */
        uint8_t c = (m->x >= 0x0Eu) ? 1u : 0u;
        uint8_t a = c ? m->x : 0x00u;
        m->a = a; m->c = c; m->z = (a == 0); m->n = (a >> 7) & 1u;
        return;
    }
    b0_scan_entity_flags_and_set_x_threshold_result(m);
}

/* ---- Native C hardware shell (b0_wave16_shell.c) ---- */
/* M15_SHELL: bank 0 $A3BC $A3C9 $A5AD $C408 $C82F $D0F3 $E082 $E15C $E373 $E536 $E722 $ED3E $F5CB $FF18 */
/* Wave 16 (Bank 0 shell): +14 Bank 0 fallthroughs & dispatch stubs calling non-live-safe Bank 0 targets. */















void b0_store_clamped_stage4_boss_x(M6 *m)
{
    RAM(ent_x + m->x) = m->a;
    b0_sub_a3bf(m);
}

void b0_loc_a3c9(M6 *m)
{
    if (m->c) {
        b0_store_clamped_stage4_boss_x(m);
        return;
    }
    b0_update_entity_move_dir_and_increment_direction(m);
}

void b0_jmp_update_grabbed_enemy_pos(M6 *m)
{
    b0_update_stage1_ship_entity_z_and_flags(m);
}

void b0_loc_c408(M6 *m)
{
    m->a = 0x20u; m->z = 0; m->n = 0;
    b0_sub_c40a(m);
}

void b0_loc_c82f(M6 *m)
{
    uint8_t old_a = m->a;
    unsigned diff = (unsigned)old_a - 0x02u - (1u - (m->c & 1u));
    uint8_t a = (uint8_t)diff;
    m->a = a;
    m->c = (diff < 0x100u) ? 1u : 0u;
    m->v = (((old_a ^ 0x02u) & (old_a ^ a)) & 0x80u) ? 1u : 0u;
    m->z = (a == 0);
    m->n = (a >> 7) & 1u;
    b0_update_stage4_space_entity_collision_buffer(m);
}

void b0_inc_boss_phase_counter_548(M6 *m)
{
    uint8_t v = (uint8_t)(RAM(ent_field_548 + m->x) + 1u);
    RAM(ent_field_548 + m->x) = v;
    m->z = (v == 0); m->n = (v >> 7) & 1u;
    b0_update_stage3_shaft_entity_state_and_z(m);
}

void b0_sub_e082(M6 *m)
{
    b0_loc_c313(m);
}

void b0_loc_e15c(M6 *m)
{
    if (m->c) {
        b0_sub_e17f(m);
        return;
    }
    b0_loc_e15e(m);
}

void b0_sub_e373(M6 *m)
{
    m->a = 0x12u; m->z = 0; m->n = 0;
    b0_sub_e375(m);
}

void b0_sub_e536(M6 *m)
{
    m->a = 0x02u; m->z = 0; m->n = 0;
    b0_update_stage2_ship_entity_offsets(m);
}

void b0_sub_e722(M6 *m)
{
    m->y = 0x01u; m->z = 0; m->n = 0;
    b0_sub_e724(m);
}

void b0_sub_ed3e(M6 *m)
{
    m->a = 0x02u; m->z = 0; m->n = 0;
    b0_init_stage5_entity_and_call_handler(m);
}

void b0_loc_f5cb(M6 *m)
{
    uint8_t v = (uint8_t)(RAM(ent_timer_584 + m->x) - 1u);
    RAM(ent_timer_584 + m->x) = v;
    m->z = (v == 0); m->n = (v >> 7) & 1u;
    b0_update_stage1_ship_entity_state(m);
}

void b0_init_ff18_entry(M6 *m)
{
    m->y = 0x00u; m->x = 0x05u; m->z = 0; m->n = 0;
    b0_fill_chr_tiles_11a0_from_0700(m);
}

/* ---- Native C hardware shell (b0_wave17_pure.c) ---- */
/* M15_SHELL: bank 0 GAMEPLAY $8E24 $A6D0 $AB02 $F3E0 */
/* Wave 17 (Bank 0 gameplay-safe): +4 pure gameplay Bank 0 helpers & branch stubs. */





void b0_branch_entity_vel_y_done_8ea0(M6 *m)
{
    if (m->z) {
        jump_to(m, 0x8EA0u);
        return;
    }
    b0_apply_vel_y_from_zp3f_slot2(m);
}

void b0_branch_skip_enemy_grapple_damage(M6 *m)
{
    if (!m->z) {
        uint8_t s = RAM(ent_speed + m->x);
        m->c = s & 1u;
        m->a = (uint8_t)(s >> 1);
        m->z = (m->a == 0);
        m->n = 0;
        b0_update_entity_facing_direction(m);
        m->a = m15_rom_read(m, 0, (uint16_t)(0xA71Au + m->y));
        m->z = (m->a == 0);
        m->n = (m->a >> 7) & 1u;
        b0_set_entity_sprite_frame(m);
        return;
    }
    b0_update_entity_move_dir_and_call_facing(m);
}

void b0_clamp_player_z_on_ledge_ab02(M6 *m)
{
    unsigned d = (unsigned)m->a - 0xA0u;
    m->c = (d < 0x100u) ? 1u : 0u;
    m->z = ((uint8_t)d == 0);
    m->n = ((uint8_t)d >> 7) & 1u;
    if (!m->z) {
        d = (unsigned)m->a - 0x04u;
        m->c = (d < 0x100u) ? 1u : 0u;
        m->z = ((uint8_t)d == 0);
        m->n = ((uint8_t)d >> 7) & 1u;
        if (m->c) {
            m->a = 0x97u; m->z = 0; m->n = 1;
            RAM(ent_z + m->x) = 0x97u;
            jump_to(m, 0xADD0u);
            return;
        }
    }
    m->a = 0xA1u; m->z = 0; m->n = 1;
    RAM(ent_z + m->x) = 0xA1u;
    m6_call(m, 0x9D54u);
    b0_update_ship_entity_state_and_input(m);
}

void b0_jump_walker_attack_step_f43b(M6 *m)
{
    jump_to(m, 0xF43Bu);
}

/* ---- Native C hardware shell (b0_wave17_shell.c) ---- */
/* M15_SHELL: bank 0 $8012 $8033 $8071 $822B $8244 $D1FB */
/* Wave 17 (Bank 0 shell): +6 returning Bank 0 PPU/nametable setup helpers. */


void b0_fill_initial_nametable_scroll_strips(M6 *m)
{
    uint8_t saved_34 = RAM(tmp_34);
    uint8_t a = RAM(unknown_008f);
    uint8_t y = RAM(lives_or_score);
    RAM(pointer_pair_a7_hi) = a;
    a = (uint8_t)((a & 0x0Fu) | 0x40u);
    if (y == 0x05u)
        a ^= 0xE0u;
    RAM(unknown_0089) = a;
    RAM(0x009Bu) = 0x80u;
    m->a = 0x80u; m->y = y; m->c = (y >= 0x05u) ? 1u : 0u; m->z = 0; m->n = 1;
    b0_far_call_b5_prep_nametable_scroll_strip(m);
    RAM(unknown_008e) = (uint8_t)(RAM(unknown_008e) - 1u);
    RAM(zp_temp_91) = 0x20u;
    do {
        unsigned s = (unsigned)RAM(tmp_8d) + 0x08u;
        RAM(tmp_8d) = (uint8_t)s;
        m->a = (uint8_t)s;
        m->c = (s > 0xFFu) ? 1u : 0u;
        m->z = (m->a == 0);
        m->n = (m->a >> 7) & 1u;
        if (m->c) {
            uint8_t hi = (uint8_t)(RAM(unknown_008e) + 1u);
            RAM(unknown_008e) = hi;
            m->z = (hi == 0);
            m->n = (hi >> 7) & 1u;
        }
        b0_far_call_b5_prep_nametable_scroll_strip(m);
        m->a = 0x05u; m->y = 0x05u; m->z = 0; m->n = 0;
        m6_call(m, 0xFF78u);
        RAM(zp_temp_91) = (uint8_t)(RAM(zp_temp_91) - 1u);
    } while (RAM(zp_temp_91) != 0);
    RAM(tmp_34) = saved_34;
    m->a = saved_34;
    m->z = (saved_34 == 0);
    m->n = (saved_34 >> 7) & 1u;
}

void b0_dispatch_b0_slot12_fill_initial_nametable(M6 *m)
{
    b0_fill_initial_nametable_scroll_strips(m);
}

void b0_clear_chr_bytes_11xx_from_f6(M6 *m)
{
    uint8_t a;
    m->x = 0x00u;
    m->y = 0x11u;
    (void)bus_read(m, 0x2002u);
    bus_write(m, 0x2006u, 0x11u);
    a = RAM(0x00F9u);
    bus_write(m, 0x2006u, a);
    bus_write(m, 0x2007u, 0x00u);
    bus_write(m, 0x2006u, 0x11u);
    a = RAM(0x00F8u);
    bus_write(m, 0x2006u, a);
    bus_write(m, 0x2007u, 0x00u);
    bus_write(m, 0x2006u, 0x11u);
    a = RAM(unknown_00f7);
    bus_write(m, 0x2006u, a);
    bus_write(m, 0x2007u, 0x00u);
    bus_write(m, 0x2006u, 0x11u);
    a = RAM(unknown_00f6);
    bus_write(m, 0x2006u, a);
    bus_write(m, 0x2007u, 0x00u);
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1u;
    jump_to(m, 0x0600u);
}

void b0_wait_and_set_ppuscroll_822b(M6 *m)
{
    uint8_t a, y;
    m->x = 0x28u;
    m->y = 0x03u;
    m->z = 0; m->n = 0;
    m6_call(m, 0xFFEB);
    (void)bus_read(m, 0x2002u);
    a = RAM(tmp_8d);
    y = RAM(tmp_09);
    m->y = y;
    m->z = (y == 0);
    m->n = (y >> 7) & 1u;
    if (y & 0x80u) {
        y = RAM(game_paused);
        m->y = y;
        m->z = (y == 0);
        m->n = (y >> 7) & 1u;
        if (y == 0) {
            m->c = a & 1u;
            a >>= 1;
            m->z = (a == 0);
            m->n = 0;
        }
    }
    m->a = a;
    bus_write(m, 0x2005u, a);
}

void b0_call_sound_driver_from_bank0(M6 *m)
{
    m->a = 0x00u; m->z = 1; m->n = 0;
    jump_to(m, 0xFF84u);
}

void b0_init_ppu_scroll_and_mask(M6 *m)
{
    (void)bus_read(m, 0x2002u);
    bus_write(m, 0x2000u, 0x10u);
    bus_write(m, 0x2005u, 0x00u);
    RAM(tmp_8d) = 0x00u;
    bus_write(m, 0x2005u, 0x00u);
    m->a = 0x18u; m->z = 0; m->n = 0;
    b0_write_ppumask_and_tick_sound(m);
}

/* ---- Native C hardware shell (b0_wave5_helpers.c) ---- */
/* M15_SHELL: bank 0 GAMEPLAY */
/* Private M15 native C mid-routine helper entry points for Bank 0:
 *   b0_e_8a3b ($8A3B: facing bit from sign into ent_flags_4a3,x — unblocks $A8A0 + 37 routines)
 *   b0_e_8d6c ($8D6C: 16-bit signed distance check tail — unblocks $8D93 + 45 routines)
 *   b0_e_8e24 / b0_e_8eab / b0_e_8ec7 / b0_e_8ed1 (gravity & Z-physics mid-entries — unblocks 60+ routines)
 *   b0_e_ba3f / b0_e_eec6 / b0_e_eeda (player idle/walk sprite frame helpers — unblocks $B9D4 + 30+ routines)
 *   b0_e_ecbd / b0_e_ef7a (dual-channel Bank 3 SFX helpers — unblocks $EF7D + 22 routines)
 * Never commit or ship (lives in gitignored private/m6/shell/). */



void b0_e_8a3b(M6 *m)
{
    uint8_t a = m->a;
    m->c = a & 1u;
    a = (uint8_t)(((a >> 1) & 0x40u) | m->ram[0x04A3u + m->x]);
    m->ram[0x04A3u + m->x] = a;
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1u;
}

void b0_e_8d6c(M6 *m)
{
    uint8_t a = m->a;
    uint8_t c = m->c;
    for (;;) {
        m->ram[0x95u] = a;
        if (a == 0) {
            uint8_t hi = m->ram[0x22u], lo = m->ram[0x21u];
            c = (hi >= lo) ? 1u : 0u;
            a = hi;
            if (c)
                a = 0x00u;
            m->a = a;
            m->c = c;
            m->z = (a == 0);
            m->n = (a >> 7) & 1u;
            return;
        }
        c = (a >= 0xFFu) ? 1u : 0u;
        if (a == 0xFFu) {
            uint16_t s = (uint16_t)m->ram[0x21u] + (uint16_t)m->ram[0x22u] + c;
            c = (s > 0xFFu) ? 1u : 0u;
            a = (uint8_t)s;
            if (c)
                a = 0x00u;
            m->a = a;
            m->c = c;
            m->z = (a == 0);
            m->n = (a >> 7) & 1u;
            return;
        }
        /* @L8D84: stage 2 ($10 == 5) horizontal wrap check */
        a = m->ram[0x10u];
        c = (a >= 0x05u) ? 1u : 0u;
        if (a != 0x05u) {
            uint8_t diff = (uint8_t)(a - 0x05u);
            m->a = a;
            m->c = c;
            m->z = (diff == 0);
            m->n = (diff >> 7) & 1u;
            return;
        }
        a = m->ram[0x95u] & 0x01u;
        if (a == 0)
            continue;
        /* bne @L8D7B (with C == 1 from cmp #$05 == 0) */
        {
            uint16_t s = (uint16_t)m->ram[0x21u] + (uint16_t)m->ram[0x22u] + 1u;
            c = (s > 0xFFu) ? 1u : 0u;
            a = (uint8_t)s;
            if (c)
                a = 0x00u;
            m->a = a;
            m->c = c;
            m->z = (a == 0);
            m->n = (a >> 7) & 1u;
            return;
        }
    }
}

void b0_e_8ed1(M6 *m)
{
    uint8_t x = m->x;
    uint8_t a, c;
    m->ram[0x26u] = m->a; /* $8ED1: sta ptr_26 */
    m->ram[0xA6u] = m->ram[0x0476u + x];
    a = m->ram[0x1Bu];
    c = (a >= 0x80u) ? 1u : 0u;
    if (!c) {
        uint16_t s = (uint16_t)a + (uint16_t)m->ram[0x04D0u + x];
        a = (uint8_t)s;
        c = (s > 0xFFu) ? 1u : 0u;
        m->ram[0x04D0u + x] = a;
        if (c) {
            uint8_t e = m->ram[0x04C1u + x] ^ m->ram[0x26u];
            if (e == 0) {
                m->ram[0x04D0u + x] = 0;
                a = 0;
            } else {
                m->ram[0x04C1u + x] = (uint8_t)(m->ram[0x04C1u + x] + 1u);
                a = m->ram[0x04D0u + x];
            }
        }
    } else {
        uint16_t s = (uint16_t)a + (uint16_t)m->ram[0x04D0u + x] + 1u;
        a = (uint8_t)s;
        c = (s > 0xFFu) ? 1u : 0u;
        m->ram[0x04D0u + x] = a;
        if (!c) {
            uint16_t t = (uint16_t)m->ram[0x26u] + (uint16_t)m->ram[0x04C1u + x];
            a = (uint8_t)t;
            c = (t > 0xFFu) ? 1u : 0u;
            if (a == 0) {
                m->ram[0x04D0u + x] = 0;
            } else {
                m->ram[0x04C1u + x] = (uint8_t)(m->ram[0x04C1u + x] - 1u);
                a = m->ram[0x04D0u + x];
            }
        }
    }
    /* @L8F0D */
    {
        uint16_t s1 = (uint16_t)a + (uint16_t)m->ram[0x0467u + x];
        m->ram[0x0467u + x] = (uint8_t)s1;
        c = (s1 > 0xFFu) ? 1u : 0u;
        uint8_t vy = m->ram[0x04C1u + x];
        m->ram[0x1Bu] = vy;
        uint16_t s2 = (uint16_t)vy + (uint16_t)m->ram[0x043Au + x] + c;
        m->ram[0x043Au + x] = (uint8_t)s2;
        uint8_t c_z = (s2 > 0xFFu) ? 1u : 0u;
        uint8_t sign_ext = (vy >= 0x80u) ? 0xFFu : 0x00u;
        uint16_t s3 = (uint16_t)sign_ext + (uint16_t)m->ram[0x042Bu + x] + c_z;
        a = (uint8_t)s3;
        c = (s3 > 0xFFu) ? 1u : 0u;
        m->ram[0x042Bu + x] = a;
        if (!(a & 0x80u)) {
            m->a = a; m->c = c; m->z = (a == 0); m->n = 0;
            return;
        }
        if (a == 0xFFu) {
            uint8_t z = m->ram[0x043Au + x];
            c = (0xA0u >= z) ? 1u : 0u;
            uint8_t d = (uint8_t)(0xA0u - z);
            if (!c) {
                m->a = 0xA0u; m->c = 0; m->z = (d == 0); m->n = (d >> 7) & 1u;
                return;
            }
        }
        /* @L8F3C: fell into pit */
        a = m->ram[0x0575u + x] & 0x80u;
        c = (x >= 0x02u) ? 1u : 0u;
        if (!c)
            a |= m->ram[0xD7u];
        a |= m->ram[0xDAu];
        if (a == 0) {
            m->ram[0x0575u + x] = 0xD0u;
            m->ram[0x051Bu + x] = 0x00u;
            if (x < 0x02u) {
                m->ram[0xC2u] = (uint8_t)(m->ram[0xC2u] + 1u);
                m->ram[0x98u] = x;
                m->a = 0x00u; m->c = 0; m->z = 1; m->n = 0;
                b0_sub_9d6a(m);
                x = m->ram[0x98u];
                m->x = x;
                c = m->c;
            }
        }
        m->ram[0x0548u + x] = 0x00u;
        m->a = 0x00u;
        m->c = c;
        m->z = 1;
        m->n = 0;
    }
}

void b0_e_8ec7(M6 *m)
{
    m->ram[0x1Bu] = m->a;
    uint8_t y = m->ram[0x03C2u + m->x];
    m->y = y;
    m->a = m15_rom_read(m, 0, (uint16_t)(0x9B85u + y)) & 0x0Fu;
    b0_e_8ed1(m);
}

static void gravity_b5(M6 *m, uint8_t a)
{
    uint8_t y = m->ram[0x0539u + m->x];
    m->y = y;
    if (!(y & 0x80u) && y >= 0x40u) {
        a = 0xE8u;
        y = m->ram[0x03BCu + m->x];
        m->y = y;
        if (y & 0x80u)
            a = 0xF9u;
        m->a = a;
        b0_e_8ec7(m);
        return;
    }
    /* @L8EC9: skip sta $1B */
    y = m->ram[0x03C2u + m->x];
    m->y = y;
    m->a = m15_rom_read(m, 0, (uint16_t)(0x9B85u + y)) & 0x0Fu;
    b0_e_8ed1(m);
}

void b0_e_8eab(M6 *m)
{
    m->ram[0x1Bu] = 0xD8u;
    if (m->x >= 0x02u) {
        m->a = 0xD8u;
        b0_e_8ec7(m);
        return;
    }
    gravity_b5(m, 0xF9u);
}

void b0_e_8e24(M6 *m)
{
    /* $8E24: beq $8EA0 (Z set from caller cpy #$94) -> rol a; bcs $8EAB -> fall into $8EA3 */
    if (m->z) {
        uint8_t old_c = m->c;
        uint8_t new_c = (m->a >> 7) & 1u;
        m->a = (uint8_t)((m->a << 1) | old_c);
        m->c = new_c;
        if (new_c) {
            b0_e_8eab(m);
            return;
        }
    }
    /* $8EA3 */
    m->ram[0x1Bu] = 0xB0u;
    gravity_b5(m, 0xD8u);
}

void b0_e_ba3f(M6 *m)
{
    m->ram[0x03B6u + m->x] = m->a;
}

static void eed0_tail(M6 *m, uint8_t a)
{
    uint8_t y = m->ram[0x05F2u + m->x];
    m->y = y;
    if (y != 0) {
        uint16_t s = (uint16_t)a + 0x74u + 1u;
        a = (uint8_t)s;
        m->c = (s > 0xFFu) ? 1u : 0u;
    }
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1u;
    b0_e_ba3f(m);
}

void b0_e_eec6(M6 *m)
{
    uint8_t idx = (m->ram[0x0Cu] >> 2) & 0x03u;
    uint8_t a = m15_rom_read(m, 0, (uint16_t)(0x8A76u + idx));
    eed0_tail(m, a);
}

void b0_e_eeda(M6 *m)
{
    uint8_t x = m->x;
    uint8_t y = m->ram[0x0539u + x];
    m->y = y;
    if (y & 0x80u) {
        eed0_tail(m, 0x11u);
        return;
    }
    m->ram[0x03E0u + x] = 0xC0u;
    y = m->ram[0x05F2u + x];
    m->y = y;
    uint8_t a = (y == 0) ? 0x01u : 0x6Fu;
    m->ram[0x03B6u + x] = a;
    if (m->ram[0x03B4u + x] == 0) {
        a = m->ram[0x2Cu + x] & 0x3Fu;
        if (a != 0) {
            m->a = a; m->z = 0; m->n = 0;
            return;
        }
        uint16_t s = (uint16_t)(m->ram[0x2Du + x] & 0x0Fu) + 0x04u;
        a = (uint8_t)s;
        m->c = (s > 0xFFu) ? 1u : 0u;
        m->ram[0x03B4u + x] = a;
    }
    m->ram[0x03B4u + x] = (uint8_t)(m->ram[0x03B4u + x] - 1u);
    a = y;
    if (a == 0) {
        m->ram[0x03B6u + x] = (uint8_t)(m->ram[0x03B6u + x] + 1u);
        m->z = (m->ram[0x03B6u + x] == 0);
        m->n = (m->ram[0x03B6u + x] >> 7) & 1u;
    } else {
        m->z = 0;
        m->n = (a >> 7) & 1u;
    }
    m->a = a;
}

void b0_e_ecbd(M6 *m)
{
    m->x = 0x0Fu;
    b0_far_call_bank3_sfx(m);
    m->x = m->ram[0x88u];
    m->z = (m->x == 0);
    m->n = (m->x >> 7) & 1u;
}

void b0_e_ef7a(M6 *m)
{
    b0_sub_9468(m);
}

/* ---- Native C hardware shell (b0_wave6_helpers.c) ---- */
/* M15_SHELL: bank 0 GAMEPLAY */
/* Private M15 Wave 6 native C mid-routine helper entry points for Bank 0:
 *   Group A (Player walk/jump/facing state — unblocks $B976, $B8F8, $B7CF + 25+ callers):
 *     b0_e_b973, b0_e_b9a5, b0_code_b9cc, b0_e_ec44
 *   Group B (Combat hit-detection cluster — unblocks $8B5F + $8BB3..$8D0B + 40+ callers):
 *     b0_e_8bad, b0_e_8cfb, b0_e_8b94, b0_e_8d08, b0_e_8cfe, b0_e_8c4e, b0_e_8c49
 *   Group C (Entity speed/position/movement helpers — unblocks $E576, $F0DA, $D746, $D6AB, $A4E2 + 80+ callers):
 *     b0_e_c110, b0_e_8f6d, b0_e_e5e7, b0_e_d66d, b0_e_d74c, b0_e_a4f0, b0_e_a4dc
 * Never commit or ship (lives in gitignored private/m6/shell/). */


/* =========================================================================
 * Group A: Player Walk / Jump / Facing State Helpers ($B973, $B9A5, $B9CC, $EC44)
 * ========================================================================= */

void b0_e_b973(M6 *m)
{
    b0_e_ba3f(m);
}

void b0_code_b9cc(M6 *m)
{
    /* Unreachable in normal play (data_b9cc is $4E, $A3, both non-zero); kept for safety */
    m6_call(m, 0xB9CCu);
}

void b0_e_b9a5(M6 *m)
{
    uint8_t x = m->x;
    uint8_t y = m->ram[0x10u];
    uint8_t a = m->ram[0xC7u];
    uint8_t diff = (uint8_t)(a - 0x03u);
    m->y = y;
    m->a = a;
    m->c = (a >= 0x03u) ? 1u : 0u;
    m->z = (diff == 0);
    m->n = (diff >> 7) & 1u;
    if (!m->z) {
        a = (uint8_t)((m15_rom_read(m, 0u, (uint16_t)(0xCAC0u + y)) & 0x04u) | m->ram[0xEAu]);
        m->a = a;
        m->z = (a == 0);
        m->n = (a >> 7) & 1u;
        if (a != 0) {
            b0_loc_b9d4(m);
            return;
        }
    }
    a = m->ram[0x0539u + x];
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1u;
    if (a & 0x80u) {
        b0_loc_b9d4(m);
        return;
    }
    a = (uint8_t)(m->ram[0x30u + x] & 0x04u);
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1u;
    if (a == 0) {
        b0_loc_b9d4(m);
        return;
    }
    m->ram[0x0566u + x] = a;
    y = m->ram[0x05F2u + x];
    m->y = y;
    a = m15_rom_read(m, 0u, (uint16_t)(0xB9CCu + y));
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1u;
    if (a != 0) {
        b0_e_ba3f(m);
        return;
    }
    b0_code_b9cc(m);
}

void b0_e_ec44(M6 *m)
{
    uint8_t x = m->x;
    uint8_t a = m->a;
    uint8_t b = m->ram[0x03E0u + x];
    uint16_t s = (uint16_t)a + (uint16_t)b + (uint16_t)(m->c & 1u);
    uint8_t res = (uint8_t)s;
    uint8_t c = (s > 0xFFu) ? 1u : 0u;
    m->v = ((~(a ^ b) & (a ^ res)) & 0x80u) ? 1u : 0u;
    m->ram[0x03E0u + x] = res;
    for (int i = 0; i < 3; i++) {
        uint8_t nc = (res >> 7) & 1u;
        res = (uint8_t)((res << 1) | c);
        c = nc;
    }
    res &= 0x03u;
    m->a = res;
    m->y = res;
    m->c = c;
    m->z = (res == 0);
    m->n = (res >> 7) & 1u;
}

/* =========================================================================
 * Group B: Bank 0 Combat Hit-Detection Helpers ($8B94..$8D08)
 * ========================================================================= */

void b0_e_8bad(M6 *m)
{
    m->a = 0x80u;
    m->z = 0;
    m->n = 1;
}

void b0_e_8cfb(M6 *m)
{
    m->a = 0x00u;
    m->z = 1;
    m->n = 0;
}

void b0_e_8b94(M6 *m)
{
    uint8_t x = m->x;
    uint8_t y = m->ram[0x28u]; /* zp_cur_atk_id */
    uint8_t a = m->a;
    uint8_t c = m->c;
    int iters = 0;

    for (;;) {
        iters++;
        /* @L8B94: advance Y according to $94 direction */
        a = m->ram[0x94u];
        if (a & 0x80u) {
            if (x < 0x02u) {
                if (y == 0x02u) {
                    uint8_t gm = m->ram[0x16u]; /* game_mode */
                    c = (y >= gm) ? 1u : 0u;
                    if (y == gm) {
                        m->a = 0x80u;
                        m->y = y;
                        m->c = c;
                        m->z = 0;
                        m->n = 1;
                        m15_delay_cycles(m, 18 + iters * 28);
                        return;
                    }
                }
            }
            y = (uint8_t)(y - 2u);
        }
        y = (uint8_t)(y + 1u);
        c = (y >= 0x0Fu) ? 1u : 0u;
        if (c) {
            m->a = 0x80u;
            m->y = y;
            m->c = c;
            m->z = 0;
            m->n = 1;
            m15_delay_cycles(m, 18 + iters * 28);
            return;
        }
        /* @L8B6F: inspect candidate entity slot Y */
        m->ram[0x28u] = y;
        if (m->ram[0x03C2u + y] == 0)
            continue;
        if (((m->ram[0x052Au + y] & 0x40u) | m->ram[0x0575u + y]) != 0)
            continue;
        {
            uint8_t p88 = m->ram[0x88u];
            c = (y >= p88) ? 1u : 0u;
            if (y == p88)
                continue;
        }
        {
            uint8_t et = m->ram[0x03C2u + y];
            a = (uint8_t)(m15_rom_read(m, 0u, (uint16_t)(0x9BE0u + et)) & m->ram[0x26u]);
            if (a == 0)
                continue;
        }
        y = m->ram[0x28u];
        m->a = a;
        m->y = y;
        m->c = c;
        m->z = (y == 0);
        m->n = (y >> 7) & 1u;
        m15_delay_cycles(m, 18 + iters * 28);
        b0_loc_8bb3(m);
        return;
    }
}

void b0_e_8d08(M6 *m)
{
    b0_e_8b94(m);
}

void b0_e_8cfe(M6 *m)
{
    uint8_t a = m->ram[0x21u];
    uint16_t s = (uint16_t)a + 0x14u + (uint16_t)(m->c & 1u);
    uint8_t res = (uint8_t)s;
    m->v = ((~(a ^ 0x14u) & (a ^ res)) & 0x80u) ? 1u : 0u;
    uint8_t diff = (uint8_t)(res - 0x28u);
    m->a = res;
    m->c = (res >= 0x28u) ? 1u : 0u;
    m->z = (diff == 0);
    m->n = (diff >> 7) & 1u;
    if (m->c) {
        b0_e_8b94(m);
    } else {
        b0_e_8cfb(m);
    }
}

void b0_e_8c4e(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = m->z, n = m->n, v = m->v, tmp;
    unsigned sum;

    a = m->ram[0x04FDu + x];
    tmp = 0x24u;
    c = (a >= tmp) ? 1u : 0u;
    z = (a == tmp) ? 1u : 0u;
    n = (((uint8_t)(a - tmp)) >> 7) & 1u;
    if (z) {
        a = 0x0Au;
        z = 0;
        n = 0;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_calc_entity_xy_diff_and_check_lives(m);
        if (!m->z) {
            b0_sub_8c38(m);
        }
        return;
    }
    m->ram[0x22u] = y;
    y = m->ram[0x03C2u + x];
    a = m15_rom_read(m, 0u, (uint16_t)(0x9B29u + y));
    m->ram[0x21u] = a;
    y = m->ram[0x22u];
    y = m->ram[0x03C2u + y];
    a = m15_rom_read(m, 0u, (uint16_t)(0x9B29u + y));
    tmp = m->ram[0x21u];
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80u) ? 1u : 0u;
    c = (sum > 0xFFu) ? 1u : 0u;
    a = (uint8_t)sum;
    y = m->ram[0x22u];
    z = (y == 0) ? 1u : 0u;
    n = (y >> 7) & 1u;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b0_calc_entity_xy_diff_and_check_lives(m);
    a = m->a; c = m->c; z = m->z; n = m->n; v = m->v;
    if (!z) {
        b0_sub_8ce1(m);
        return;
    }
    a = m->ram[0xD1u];
    tmp = 0x03u;
    c = (a >= tmp) ? 1u : 0u;
    z = (a == tmp) ? 1u : 0u;
    n = (((uint8_t)(a - tmp)) >> 7) & 1u;
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_8cfe(m);
        return;
    }
    a = m->ram[0x21u];
    tmp = 0x08u;
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80u) ? 1u : 0u;
    a = (uint8_t)sum;
    tmp = 0x10u;
    c = (a >= tmp) ? 1u : 0u;
    if (c) {
        a = m->ram[0x04A3u + x];
        c = (a >> 7) & 1u;
        a = (uint8_t)(a << 1);
        a ^= m->ram[0x21u];
        z = (a == 0) ? 1u : 0u;
        n = (a >> 7) & 1u;
        if (!n) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_sub_8c38(m);
            return;
        }
    }
    a = m->ram[0x21u];
    tmp = 0x0Cu;
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80u) ? 1u : 0u;
    a = (uint8_t)sum;
    tmp = 0x18u;
    c = (a >= tmp) ? 1u : 0u;
    if (c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = (a == tmp); m->n = (((uint8_t)(a - tmp)) >> 7) & 1u; m->v = v;
        b0_loc_8ce4(m);
        return;
    }
    a = (uint8_t)(m->ram[0x27u] & 0x02u);
    if (a == 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = 1; m->n = 0; m->v = v;
        b0_sub_8cf6(m);
        return;
    }
    c = (x >= 0x02u) ? 1u : 0u;
    if (!c) {
        a = (uint8_t)(m->ram[0x04B2u + y] & 0x10u);
        if (a != 0) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = (a >> 7) & 1u; m->v = v;
            b0_sub_8cf6(m);
            return;
        }
        a = (uint8_t)((m->ram[0x0539u + y] & 0x40u) | m->ram[0x052Au + y] | m->ram[0x0476u + x] | m->ram[0x05CBu + y]);
        if (a != 0) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = (a >> 7) & 1u; m->v = v;
            b0_sub_8cf6(m);
            return;
        }
    }
    if (y >= 0x02u) {
        a = m->ram[0x03D1u + y];
        c = (a >= 0x0Cu) ? 1u : 0u;
        if (!c) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = (a == 0x0Cu); m->n = (((uint8_t)(a - 0x0Cu)) >> 7) & 1u; m->v = v;
            b0_sub_8cf6(m);
            return;
        }
    }
    a = (uint8_t)(m->ram[0x04B2u + y] & 0x08u);
    y = m->ram[0x05F2u + x];
    c = (a >= 0x04u) ? 1u : 0u;
    a = m15_rom_read(m, 0u, (uint16_t)(0x8CDDu + y));
    if (c)
        a = m15_rom_read(m, 0u, (uint16_t)(0x8CDFu + y));
    y = m->ram[0x28u];
    c = 1u;
    z = (a == 0) ? 1u : 0u;
    n = (a >> 7) & 1u;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    if (z) {
        b0_e_8d08(m);
    }
}

void b0_e_8c49(M6 *m)
{
    b0_sub_8aac(m);
    if (!m->c) {
        b0_sub_8c38(m);
        return;
    }
    b0_e_8c4e(m);
}

/* =========================================================================
 * Group C: Entity Movement / Speed / Position Helpers ($C110, $8F6D, $E5E7, $D66D, $D74C, $A4F0, $A4DC)
 * ========================================================================= */

void b0_e_c110(M6 *m)
{
    uint8_t x = m->x;
    uint8_t a = m->a;
    uint8_t lo_old = m->ram[0x03FEu + x];
    uint16_t s1 = (uint16_t)a + (uint16_t)lo_old;
    uint8_t lo = (uint8_t)s1;
    uint8_t c1 = (s1 > 0xFFu) ? 1u : 0u;
    m->ram[0x03FEu + x] = lo;

    uint8_t hi_in = m->y;
    uint8_t hi_old = m->ram[0x03EFu + x];
    uint16_t s2 = (uint16_t)hi_in + (uint16_t)hi_old + c1;
    uint8_t hi = (uint8_t)s2;
    m->ram[0x03EFu + x] = hi;
    m->a = hi;
    m->c = (s2 > 0xFFu) ? 1u : 0u;
    m->v = ((~(hi_in ^ hi_old) & (hi_in ^ hi)) & 0x80u) ? 1u : 0u;
    m->z = (hi == 0);
    m->n = (hi >> 7) & 1u;
}

static uint8_t w6_add8(uint8_t a, uint8_t b, uint8_t carry, uint8_t *out_c)
{
    uint16_t s = (uint16_t)a + b + carry;
    *out_c = (uint8_t)(s >> 8);
    return (uint8_t)s;
}

static uint8_t w6_sub8(uint8_t a, uint8_t b, uint8_t carry, uint8_t *out_c)
{
    uint16_t d = (uint16_t)a - b - (uint16_t)(1u - carry);
    *out_c = ((d >> 8) == 0) ? 1u : 0u;
    return (uint8_t)d;
}

void b0_e_8f6d(M6 *m)
{
    uint8_t x = m->x;
    uint8_t speed = (uint8_t)(m->a & 0xF0u);
    if (speed == 0) {
        m->a = 0;
        m->z = 1;
        m->n = 0;
        return;
    }
    m->ram[0x1Bu] = speed;
    uint8_t dir = m->ram[0x0557u + x];
    uint8_t tmp1d = (uint8_t)((dir >> 2) & 0x0Fu);
    m->ram[0x1Du] = tmp1d;

    uint8_t table1;
    if (tmp1d != 0) {
        uint8_t idx = (uint8_t)(tmp1d | speed);
        m->y = idx;
        table1 = m15_rom_read(m, 0u, (uint16_t)(0x9056u + idx));
    } else {
        table1 = 0;
        m->y = 0;
    }
    uint8_t cur_atk = (uint8_t)(table1 & 0x07u);
    m->ram[0x28u] = cur_atk;
    uint8_t tmp29 = (uint8_t)(table1 & 0xF8u);
    m->ram[0x29u] = tmp29;

    uint8_t idx2 = (uint8_t)((tmp1d ^ 0x0Fu) | speed);
    m->y = idx2;
    uint8_t table2 = m15_rom_read(m, 0u, (uint16_t)(0x9057u + idx2));
    m->y = table2;
    uint8_t ptr21 = (uint8_t)(table2 & 0x07u);
    m->ram[0x21u] = ptr21;
    uint8_t ptr21_hi = (uint8_t)(table2 & 0xF8u);
    m->ram[0x22u] = ptr21_hi;

    uint8_t dirmask = (uint8_t)(dir & 0xC0u);
    m->a = dirmask;
    m->z = (dirmask == 0);
    m->n = (dirmask >> 7) & 1u;

    if (dirmask == 0x00u) {
        uint8_t carry = 0, res;
        res = w6_add8(m->ram[0x0449u + x], ptr21_hi, carry, &carry);
        m->ram[0x0449u + x] = res;
        res = w6_add8(m->ram[0x03FEu + x], ptr21, carry, &carry);
        m->ram[0x03FEu + x] = res;
        if (carry)
            m->ram[0x03EFu + x] = (uint8_t)(m->ram[0x03EFu + x] + 1u);
        carry = 1;
        res = w6_sub8(m->ram[0x0458u + x], tmp29, carry, &carry);
        m->ram[0x0458u + x] = res;
        res = w6_sub8(m->ram[0x041Cu + x], cur_atk, carry, &carry);
        m->ram[0x041Cu + x] = res;
        if (!carry)
            m->ram[0x040Du + x] = (uint8_t)(m->ram[0x040Du + x] - 1u);
        m->a = res;
        m->c = carry;
        m->z = (res == 0);
        m->n = (res >> 7) & 1u;
        return;
    }

    if (dirmask == 0xC0u) {
        uint8_t carry = 0, res;
        res = w6_add8(m->ram[0x0449u + x], tmp29, carry, &carry);
        m->ram[0x0449u + x] = res;
        res = w6_add8(m->ram[0x03FEu + x], cur_atk, carry, &carry);
        m->ram[0x03FEu + x] = res;
        if (carry)
            m->ram[0x03EFu + x] = (uint8_t)(m->ram[0x03EFu + x] + 1u);
        carry = 0;
        res = w6_add8(m->ram[0x0458u + x], ptr21_hi, carry, &carry);
        m->ram[0x0458u + x] = res;
        res = w6_add8(m->ram[0x041Cu + x], ptr21, carry, &carry);
        m->ram[0x041Cu + x] = res;
        if (carry)
            m->ram[0x040Du + x] = (uint8_t)(m->ram[0x040Du + x] + 1u);
        m->a = res;
        m->c = carry;
        m->z = (res == 0);
        m->n = (res >> 7) & 1u;
        return;
    }

    if (dirmask == 0x80u) {
        uint8_t carry = 1, res;
        res = w6_sub8(m->ram[0x0449u + x], ptr21_hi, carry, &carry);
        m->ram[0x0449u + x] = res;
        res = w6_sub8(m->ram[0x03FEu + x], ptr21, carry, &carry);
        m->ram[0x03FEu + x] = res;
        if (!carry)
            m->ram[0x03EFu + x] = (uint8_t)(m->ram[0x03EFu + x] - 1u);
        carry = 0;
        res = w6_add8(m->ram[0x0458u + x], tmp29, carry, &carry);
        m->ram[0x0458u + x] = res;
        res = w6_add8(m->ram[0x041Cu + x], cur_atk, carry, &carry);
        m->ram[0x041Cu + x] = res;
        if (carry)
            m->ram[0x040Du + x] = (uint8_t)(m->ram[0x040Du + x] + 1u);
        m->a = res;
        m->c = carry;
        m->z = (res == 0);
        m->n = (res >> 7) & 1u;
        return;
    }

    m->c = 0;
    b0_loc_903a(m);
}

void b0_e_e5e7(M6 *m)
{
    b0_update_stage2_timer_and_x_frac(m);
    b0_check_stage2_ship_entity_flag_and_call_handler(m);
    b0_calc_entity_z_offset_and_clear_if_low(m);
    uint8_t a = (uint8_t)(m->ram[0x0Bu] & 0x04u);
    if (a == 0) {
        m->a = 0x9Au;
    } else {
        m->a = 0x9Du;
    }
    m->z = 0;
    m->n = 1;
    b0_sub_a702(m);
}

void b0_e_d66d(M6 *m)
{
    uint8_t y = m->ram[0x29u];
    m->y = y;
    m->z = (y == 0);
    m->n = (y >> 7) & 1u;
    b0_e_d290(m);
}

void b0_e_d74c(M6 *m)
{
    uint8_t y = m->y;
    m->ram[0x0557u + y] = m->a;
    m->ram[0x0566u + y] = 0xF0u;
    m->ram[0x04C1u + y] = 0x05u;
    m->a = 0x05u;
    m->z = 0;
    m->n = 0;
    b0_sub_d73d(m);
    b0_e_d66d(m);
}

void b0_e_a4f0(M6 *m)
{
    b0_sub_8f6a(m);
    m->a = 0xFDu;
    m->z = 0;
    m->n = 1;
    b0_update_entity_speed(m);
}

void b0_e_a4dc(M6 *m)
{
    uint8_t a = m->ram[0x00u];
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1u;
    if (a == 0) {
        m->a = 0xC8u;
        m->z = 0;
        m->n = 1;
        b0_e_8ec7(m);
    }
    b0_e_a4f0(m);
    b0_sub_89ad(m);
}

void b0_e_a4e5(M6 *m)
{
    b0_e_a4f0(m);
    b0_sub_89ad(m);
}

/* =========================================================================
 * Group D: loc_b7cf Mid-Routine Entries ($B7D5, $B7DA, $B7E2 -> unblocks b0:$B5E0 + 16 callers)
 * ========================================================================= */

void b0_e_b7e2(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = m->z, n = m->n, v = m->v, tmp;
    unsigned sum;

    a = RAM(unknown_0539 + x);
    c = (a >> 7) & 1u;
    a = (uint8_t)(a << 1);
    n = (a >> 7) & 1u;
    if (n) {
        a = RAM(ent_height + x);
        if (a != 0) {
            a = RAM(tmp_87);
            a &= 0x08u;
            a |= RAM(unknown_03be + x);
            if (a != 0)
                goto L_B833;
        }
        RAM(unknown_03be + x) = a;
        RAM(unknown_03bc + x) = a;
        a = RAM(tmp_c7);
        if (a != 0)
            goto L_B83F;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_check_stage2_ship_entity_flag_and_call_handler(m);
        a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
        goto L_B842;
    }
    a = RAM(unknown_05b5 + x);
    if (a != 0) {
        tmp = (uint8_t)(RAM(unknown_05b5 + x) - 1u);
        RAM(unknown_05b5 + x) = tmp;
        z = (tmp == 0);
        if (!z)
            goto L_B842;
        a = 0x8Du;
        m->a = a; m->x = x; m->y = y; m->v = v;
        b0_load_player_action_data_and_decrement_timer(m);
        x = m->x; y = m->y; v = m->v;
        m->x = x; m->y = y;
        b0_sub_b7b9(m);
        y = m->y;
    }
    a = RAM(ent_flags_4b2 + x);
    if ((uint8_t)(a & 0x10u) != 0) {
        a = RAM(ent_stage_2_timer + 8);
        a = (uint8_t)(a - RAM(ent_y + x));
        tmp = RAM(ent_z + x);
        sum = (unsigned)a + tmp;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80u) ? 1u : 0u;
        c = (sum > 0xFFu) ? 1u : 0u;
        a = (uint8_t)sum;
        RAM(ent_z + x) = a;
        a = RAM(ent_stage_2_timer + 8);
        z = (a == 0);
        RAM(ent_y + x) = a;
        if (!z)
            goto L_B842;
    }
L_B833:
    a = RAM(unknown_03bc + x);
    tmp = 0xC0u;
    c = (a >= tmp) ? 1u : 0u;
    z = (a == tmp);
    if (!z) {
        a &= RAM((uint8_t)(joy_held + x));
        RAM(unknown_03bc + x) = a;
    }
L_B83F:
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_update_entity_vel_y_from_joystick_and_y_diff(m);
    a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
L_B842:
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b0_sub_89ad(m);
    x = m->x; y = m->y; v = m->v;
    a = RAM(ent_flags_4b2 + x);
    a &= 0x08u;
    a |= RAM(ent_is_boss + x);
    if ((uint8_t)(a | RAM(unknown_04fd + x)) == 0) {
        m->x = x; m->v = v;
        b0_sub_8a22(m);
        v = m->v;
    }
    a = RAM(unknown_04fd + x);
    if (a != 0) {
        m->a = a; m->x = x; m->y = y; m->z = 0; m->n = (a >> 7) & 1u;
        return;
    }
    a = RAM(ent_is_boss + x);
    if (a == 0) {
        m->a = a; m->x = x; m->y = y; m->v = v; m->z = 1; m->n = 0;
        b0_loc_b8f8(m);
        return;
    }
    a = RAM(unknown_05b3 + x);
    tmp = 0x04u;
    sum = (unsigned)a - tmp;
    v = (((a ^ tmp) & (a ^ sum)) & 0x80u) ? 1u : 0u;
    c = (sum < 0x100u) ? 1u : 0u;
    a = (uint8_t)sum;
    if (!c)
        a = 0x00u;
    RAM(unknown_05b3 + x) = a;
    a = RAM(unknown_00cd);
    a >>= 1;
    tmp = 0x02u;
    c = (a >= tmp) ? 1u : 0u;
    z = (a == tmp);
    if (!z) {
        if (RAM(ent_player_state + x) != 0)
            goto L_B882;
        a = RAM(ent_facing_dir_2 + x);
        tmp = (uint8_t)((a << 1) | c);
        c = (a >> 7) & 1u;
        a = 0x24u;
L_B87E:
        tmp = 0x00u;
        sum = (unsigned)a + tmp + c;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80u) ? 1u : 0u;
        c = (sum > 0xFFu) ? 1u : 0u;
        a = (uint8_t)sum;
        z = (a == 0);
        n = (a >> 7) & 1u;
        if (!z)
            goto L_B8F5;
L_B882:
        a = RAM(ent_z + x);
        for (int r = 0; r < 4; r++) {
            uint8_t nc = a & 1u;
            a = (uint8_t)((a >> 1) | (c << 7));
            c = nc;
        }
        a = 0x3Fu;
        goto L_B87E;
    }
    a = RAM(unknown_00cd);
    for (int r = 0; r < 3; r++) {
        uint8_t nc = a & 1u;
        a = (uint8_t)((a >> 1) | (c << 7));
        c = nc;
    }
    a ^= RAM(ent_flags_4a3 + x);
    a &= 0x40u;
    if (a != 0) {
        y = RAM(unknown_00e5 + 3);
        a = RAM(ent_z + y);
        a &= 0x01u;
        a = (uint8_t)(a << 1);
        z = (a == 0);
        if (z)
            a = 0x03u;
        a &= RAM((uint8_t)(joy_held + x));
        if (a != 0) {
            y = a;
            a = m15_rom_read(m, 0u, (uint16_t)(0xCAB0u + y));
            a ^= RAM(ent_move_dir + x);
            a ^= 0x80u;
            if (a == 0)
                goto L_B8DF;
            RAM(ent_speed + x) = a;
            a = RAM(unknown_05b3 + x);
            tmp = 0x06u;
            sum = (unsigned)a + tmp;
            v = ((~(a ^ tmp) & (a ^ sum)) & 0x80u) ? 1u : 0u;
            c = (sum > 0xFFu) ? 1u : 0u;
            a = (uint8_t)sum;
            n = (a >> 7) & 1u;
            if (n) {
                tmp = 0x3Fu;
                sum = (unsigned)a - tmp - (unsigned)(1u - c);
                v = (((a ^ tmp) & (a ^ sum)) & 0x80u) ? 1u : 0u;
                a = (uint8_t)sum;
            }
            RAM(unknown_05b3 + x) = a;
            tmp = 0x20u;
            c = (a >= tmp) ? 1u : 0u;
            if (c) {
                if ((uint8_t)(a & 0x20u) == 0)
                    goto L_B8D9;
                a = 0x73u;
                m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
                b0_load_player_action_data_and_decrement_timer(m);
                x = m->x; c = m->c; v = m->v;
                a = 0x0Au;
                goto L_B8E9;
            }
L_B8D9:
            a = 0x08u;
            goto L_B8E9;
        }
        a = 0x60u;
    }
L_B8DF:
    RAM(ent_speed + x) = a;
    a = RAM(ent_z + x);
    a &= 0x18u;
    a >>= 1;
    c = a & 1u;
    a >>= 1;
L_B8E9:
    a |= RAM(ent_player_state + x);
    y = a;
    RAM(ent_facing_dir_5 + x) = 0x03u;
    a = m15_rom_read(m, 0u, (uint16_t)(0x8A45u + y));
    z = (a == 0);
    n = (a >> 7) & 1u;
L_B8F5:
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    if (!z) {
        b0_e_b973(m);
    }
}

void b0_e_b7da(M6 *m)
{
    uint8_t x = m->x;
    RAM(unknown_03be + x) = 0x30u;
    RAM(ent_height + x)++;
    b0_e_b7e2(m);
}

void b0_e_b7d5(M6 *m)
{
    RAM(unknown_03bc + m->x) = 0x80u;
    b0_e_b7da(m);
}

/* ---- Native C hardware shell (b0_wave7_helpers.c) ---- */
/* M15_SHELL: bank 0 GAMEPLAY $9160 $91C8 */
/* Private M15 Wave 7 native C Bank 0 overrides + mid-routine helpers:
 *   - Cycle-instrumented overrides: $9160 award_points_and_spawn_popup, $91C8 sub_91c8 (unblocks 37 routines!)
 *   - loc_b5e0 mid-entries: b0_e_b5ee, b0_e_b602, b0_e_b605, b0_e_b60d
 *   - Player pickup/throw helpers: b0_e_b557, b0_e_b563, b0_e_b574, b0_e_b58c
 *   - Player grapple helpers: b0_e_b169, b0_e_b203, b0_e_b27a
 *   - Entity position delta helper: b0_e_ee12 (unblocks b0:$ED4A -> update_all_entities)
 * Never commit or ship (lives in gitignored private/m6/shell/). */


/* =========================================================================
 * Cycle-Instrumented Score / 1UP / Popup Routines ($91C8, $9160)
 * ========================================================================= */

void b0_sub_91c8(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    int iters = 0;
    RAM(ent_field_0098) = y;
    RAM(player_hit_cnt)++;
    do {
        iters++;
        tmp = 0x09u;
        c = (a >= tmp) ? 1u : 0u;
        z = (a == tmp);
        if (z)
            goto L_91D6;
        if (!c)
            goto L_91E7;
        tmp = 0x0Au;
        sum = (unsigned)a - tmp - (unsigned)(1u - c);
        c = (sum < 0x100u) ? 1u : 0u;
        a = (uint8_t)sum;
    } while (c);
L_91D6:
    y = RAM(ent_field_0098);
    a = RAM(player_lives + y);
    tmp = 0x00u;
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80u) ? 1u : 0u;
    c = (sum > 0xFFu) ? 1u : 0u;
    a = (uint8_t)sum;
    n = (a >> 7) & 1u;
    if (n) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = (a == 0); m->n = n; m->v = v;
        m15_delay_cycles(m, 35 + iters * 14);
        return;
    }
    RAM(player_lives + y) = a;
    a = 0x6Bu;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = 0; m->v = v;
    m15_delay_cycles(m, 45 + iters * 14);
    b0_queue_dual_channel_sfx(m);
    return;
L_91E7:
    a = (uint8_t)(a << 1);
    RAM(tmp_97) = a;
    c = (a >> 7) & 1u;
    a = (uint8_t)(a << 1);
    tmp = RAM(tmp_97);
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFFu) ? 1u : 0u;
    a = (uint8_t)sum;
    tmp = 0x05u;
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    x = a;
    RAM(tmp_97) = 0x06u;
    tmp = 0x01u;
    c = (y >= tmp) ? 1u : 0u;
    y = 0x05u;
    if (c) {
        c = 0;
        y = 0x0Bu;
    }
    RAM(unknown_0096) = RAM(ent_title_screen_state + y);
    do {
        a = m15_rom_read(m, 0u, (uint16_t)(0x9236u + x));
        tmp = RAM(ent_cycle_counter + y);
        sum = (unsigned)a + tmp + c;
        a = (uint8_t)sum;
        tmp = 0x0Au;
        c = (a >= tmp) ? 1u : 0u;
        if (c) {
            tmp = 0x0Au;
            sum = (unsigned)a - tmp - (unsigned)(1u - c);
            c = (sum < 0x100u) ? 1u : 0u;
            a = (uint8_t)sum;
        }
        RAM(ent_cycle_counter + y) = a;
        x--;
        y--;
        tmp = (uint8_t)(RAM(tmp_97) - 1u);
        RAM(tmp_97) = tmp;
        z = (tmp == 0);
    } while (!z);
    tmp = RAM(unknown_0096);
    c = (a >= tmp) ? 1u : 0u;
    z = (a == tmp);
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = 1; m->n = 0;
        m15_delay_cycles(m, 230 + iters * 14);
        return;
    }
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1u;
    a = tmp;
    z = (a == 0);
    if (c)
        goto L_91D6;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = (a >> 7) & 1u;
        m15_delay_cycles(m, 240 + iters * 14);
        return;
    }
    y++;
    a = 0x09u;
    RAM(ent_cycle_counter + y) = a;
    RAM(ent_title_screen_state + 6 + y) = a;
    RAM(ent_title_screen_state + 7 + y) = a;
    RAM(ent_title_screen_state + 8 + y) = a;
    RAM(unknown_05f8 + y) = a;
    RAM(ent_title_screen_state + 10 + y) = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = 0;
    m15_delay_cycles(m, 265 + iters * 14);
}

void b0_award_points_and_spawn_popup(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = 0, z = 0, tmp;
    uint8_t saved_a = a;
    int iters = 0;
    RAM(tmp_97) = y;
    RAM(zp_temp_1b) = x;
    tmp = 0x0Au;
    c = (a >= tmp) ? 1u : 0u;
    z = (a == tmp);
    if (!c) {
        m->x = x; m->c = c; m->z = z;
        b0_scan_entity_flags_and_set_x_threshold_result(m);
        x = m->x; c = m->c; z = m->z;
        if (!z) {
            x = 0x02u;
            do {
                iters++;
                a = RAM(ent_type + x);
                if (a == 0x04u || a == 0x30u) {
                    c = 1u; z = 1u;
                    goto L_9182;
                }
                x++;
                c = (x >= 0x0Eu) ? 1u : 0u;
                z = (x == 0x0Eu);
            } while (!z);
            goto L_919E;
        }
L_9182:
        y = RAM(zp_temp_1b);
        m->x = x; m->y = y;
        b0_swap_entity_fields_between_players(m);
        RAM(ent_type + x) = 0x30u;
        RAM(ent_counter_4df + x) = 0x44u;
        RAM(ent_height + x) = 0x00u;
        RAM(ent_flags_4a3 + x) = 0x00u;
        RAM(ent_sprite_frame + x) = saved_a;
    }
L_919E:
    y = RAM(tmp_97);
    a = saved_a;
    m->a = a; m->y = y; m->c = c;
    b0_sub_91c8(m);
    a = m->a; c = m->c;
    y = RAM(zp_temp_1b);
    x = RAM(cur_ent_slot);
    z = (x == 0);
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = (x >> 7) & 1u;
    m15_delay_cycles(m, 60 + iters * 18);
}

/* =========================================================================
 * loc_b5e0 Mid-Routine Entries ($B5EE, $B602, $B605, $B60D)
 * ========================================================================= */

static void b0_b5e0_from(M6 *m, int entry)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, z = m->z, n = m->n, v = m->v, tmp;
    unsigned sum;

    if (entry == 0xB5EE) {
        a = 0x14u;
        y = RAM(ent_player_state + x);
        if (y != 0)
            a = 0xD6u;
        goto L_B602;
    }
    if (entry == 0xB602) goto L_B602;
    if (entry == 0xB605) goto L_B605;
    if (entry == 0xB60D) goto L_B60D;

L_B602:
    m->a = a; m->x = x; m->c = c;
    b0_clear_entity_flag_bit5_and_reset_fields(m);
    c = m->c;
L_B605:
    if (RAM(ent_is_boss + x) == 0) {
        m->x = x; m->c = c;
        b0_update_entity_move_dir_and_flags_from_joystick(m);
        c = m->c;
    }
L_B60D:
    if (RAM(unknown_04fd + x) == 0)
        goto L_B621;
    a = 0x01u;
    m->a = a; m->x = x; m->y = y; m->v = v;
    b0_step_entity_anim_script(m);
    x = m->x; y = m->y; v = m->v;
    a = RAM(unknown_04fd + x);
    tmp = 0x94u;
    c = (a >= tmp) ? 1u : 0u;
    z = (a == tmp);
    if (z)
        goto L_B621;
L_B61E:
    goto L_B753;
L_B621:
    if (RAM(ent_is_boss + x) != 0)
        goto L_B61E;
    a = RAM(ent_flags_4a3 + x);
    if ((uint8_t)(a & 0x10u) != 0) {
        a = RAM((uint8_t)(joy_pressed + x));
        if ((uint8_t)(a & 0x8Fu) == 0) {
            a = RAM((uint8_t)(joy_held + x));
            a &= 0x0Fu;
            if (a >= 0x04u)
                goto L_B63F;
            if ((uint8_t)(a & 0x03u) != 0)
                goto L_B642;
        }
L_B63F:
        m->x = x;
        b0_clear_entity_flag_and_set_speed(m);
    }
L_B642:
    a = RAM(unknown_03b2 + x);
    tmp = 0x04u;
    sum = (unsigned)a - tmp;
    v = (((a ^ tmp) & (a ^ sum)) & 0x80u) ? 1u : 0u;
    c = (sum < 0x100u) ? 1u : 0u;
    a = (uint8_t)sum;
    if (c) {
        RAM(unknown_03b2 + x) = a;
        a = RAM((uint8_t)(joy_pressed + x));
        a &= 0x03u;
        if (a == 0)
            goto L_B684;
        a ^= RAM(unknown_03b2 + x);
        if ((uint8_t)(a & 0x03u) != 0)
            goto L_B684;
        if (RAM(unknown_05b5 + x) == 0) {
            a = RAM(unknown_0539 + x);
            tmp = 0x80u;
            c = (a >= tmp) ? 1u : 0u;
            if (!c) {
                if ((uint8_t)(a & 0x40u) != 0)
                    goto L_B671;
                a = 0x00u;
            }
            if ((uint8_t)(a | RAM(ent_height + x)) != 0)
                goto L_B684;
        }
L_B671:
        a = RAM(ent_flags_4a3 + x);
        a |= 0x10u;
        RAM(ent_flags_4a3 + x) = a;
    }
    a = RAM((uint8_t)(joy_pressed + x));
    a &= 0x03u;
    if (a != 0) {
        a |= 0x38u;
        RAM(unknown_03b2 + x) = a;
    }
L_B684:
    a = 0x0Fu;
    y = RAM(unknown_00e5 + 5);
    z = (y == 0);
    n = (y >> 7) & 1u;
    if (!n && !z)
        goto L_B697;
    y = RAM(level_load_step);
    a = RAM(tmp_c7);
    tmp = 0x03u;
    c = (a >= tmp) ? 1u : 0u;
    z = (a == tmp);
    if (!z)
        a = m15_rom_read(m, 0u, (uint16_t)(0xCAC0u + y));
L_B697:
    a &= RAM((uint8_t)(joy_held + x));
    if (a != 0) {
        y = a;
        a = m15_rom_read(m, 0u, (uint16_t)(0xCAB0u + y));
        tmp = RAM(ent_move_dir + x);
        sum = (unsigned)a - tmp;
        v = (((a ^ tmp) & (a ^ sum)) & 0x80u) ? 1u : 0u;
        a = (uint8_t)sum;
        z = (a == 0);
        if (!z) {
            tmp = 0x41u;
            c = (a >= tmp) ? 1u : 0u;
            if (c) {
                tmp = 0xC0u;
                c = (a >= tmp) ? 1u : 0u;
                if (c)
                    goto L_B6BF;
                a = 0xF8u;
                m->a = a; m->x = x; m->y = y; m->v = v;
                b0_update_entity_speed(m);
                x = m->x; y = m->y; v = m->v;
                a = RAM(ent_speed + x);
                tmp = 0x20u;
                c = (a >= tmp) ? 1u : 0u;
                if (!c)
                    goto L_B6C6;
                goto L_B753;
            }
L_B6BF:
            RAM(zp_temp_1b) = a;
            if (RAM(ent_speed + x) != 0)
                goto L_B6CC;
L_B6C6:
            a = m15_rom_read(m, 0u, (uint16_t)(0xCAB0u + y));
            goto L_B6D7;
L_B6CC:
            tmp = RAM(zp_temp_1b);
            sum = ((unsigned)tmp << 1) | c;
            c = (tmp >> 7) & 1u;
            tmp = (uint8_t)sum;
            RAM(zp_temp_1b) = tmp;
            a = 0x08u;
            if (c) {
                tmp = 0x10u;
                sum = (unsigned)a - tmp - (unsigned)(1u - c);
                c = (sum < 0x100u) ? 1u : 0u;
                a = (uint8_t)sum;
            }
            tmp = RAM(ent_move_dir + x);
            sum = (unsigned)a + tmp + c;
            v = ((~(a ^ tmp) & (a ^ sum)) & 0x80u) ? 1u : 0u;
            a = (uint8_t)sum;
L_B6D7:
            RAM(ent_move_dir + x) = a;
        }
        y = RAM(unknown_05f0 + x);
        a = m15_rom_read(m, 0u, (uint16_t)(0xCACFu + y));
        y = RAM(level_load_step);
        tmp = 0x04u;
        c = (y >= tmp) ? 1u : 0u;
        z = (y == tmp);
        if (!z) {
            a = RAM(ent_flags_4a3 + x);
            if ((uint8_t)(a & 0x10u) != 0) {
                c = 0;
                a = RAM(ent_facing_dir_2 + x);
                tmp = 0x04u;
                sum = (unsigned)a + tmp + c;
                v = ((~(a ^ tmp) & (a ^ sum)) & 0x80u) ? 1u : 0u;
                c = (sum > 0xFFu) ? 1u : 0u;
                a = (uint8_t)sum;
                RAM(ent_facing_dir_2 + x) = a;
                a = 0xC0u;
                goto L_B750;
            }
            a = RAM(ent_flags_4b2 + x);
            a &= 0x10u;
            if (a != 0) {
                a = (uint8_t)(a << 1);
                y = 0x40u;
                goto L_B72E;
            }
            y = 0x40u;
            a = RAM(ent_move_dir + x);
            a &= 0x7Fu;
            a = (uint8_t)(a - 0x21u);
            if (a >= 0x3Du) {
                y = RAM(unknown_05f0 + x);
                a = m15_rom_read(m, 0u, (uint16_t)(0xCACAu + y));
                y = RAM(camera_y_hi);
                if (y == 0x15u)
                    a = 0x80u;
                y = a;
            }
            if ((RAM(unknown_0539 + x) & 0x80u) != 0)
                y = 0x60u;
            a = 0x0Au;
L_B72E:
            tmp = RAM(ent_speed + x);
            sum = (unsigned)a + tmp;
            v = ((~(a ^ tmp) & (a ^ sum)) & 0x80u) ? 1u : 0u;
            a = (uint8_t)sum;
            RAM(ent_speed + x) = a;
            a = y;
            tmp = RAM(ent_speed + x);
            c = (a >= tmp) ? 1u : 0u;
            if (c)
                goto L_B753;
            tmp = 0x60u;
            c = (a >= tmp) ? 1u : 0u;
            z = (a == tmp);
            if (!z)
                goto L_B750;
            a = RAM(game_timer);
            a &= 0x01u;
            if (a == 0)
                RAM(ent_x_frac + x) = a;
            a = 0x60u;
            RAM(ent_facing_dir_2 + x)++;
            RAM(ent_facing_dir_2 + x)++;
        }
L_B750:
        RAM(ent_speed + x) = a;
    }
L_B753:
    if (RAM(unknown_05b5 + x) == 0) {
        m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_8f6a(m);
        x = m->x; y = m->y; v = m->v;
    }
    a = RAM(level_load_step);
    tmp = 0x04u;
    c = (a >= tmp) ? 1u : 0u;
    z = (a == tmp);
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = 1; m->n = 0;
        return;
    }
    m->x = x; m->y = y; m->c = c; m->v = v;
    b0_update_entity_speed_from_x_diff_and_level_load(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = RAM((uint8_t)(joy_pressed + x));
    z = (a == 0);
    n = (a >> 7) & 1u;
    if (!n) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_b7e2(m);
        return;
    }
    if (RAM(ent_is_boss + x) != 0) {
        y = RAM(unknown_00e5);
        a = RAM(ent_speed + y);
        a |= RAM(ent_move_dir + y);
        if (a != 0)
            goto L_B789;
        RAM(ent_is_boss + x) = a;
        RAM(unknown_05b3 + x) = a;
        a = 0xEAu;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_load_player_action_data_and_decrement_timer(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = 0x03u;
        z = 0;
        n = 0;
        RAM(ent_vel_y + x) = a;
    }
L_B789:
    a = RAM(unknown_0539 + x);
    c = (a >> 7) & 1u;
    a = (uint8_t)(a << 1);
    n = (a >> 7) & 1u;
    if (n) {
        y = 0x03u;
        a = RAM(ent_height + x);
        tmp = 0x12u;
        c = (a >= tmp) ? 1u : 0u;
        z = (a == tmp);
        n = (((uint8_t)(a - tmp)) >> 7) & 1u;
        if (c) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_b7e2(m);
            return;
        }
        a = RAM(tmp_c7);
        z = (a == 0);
        n = (a >> 7) & 1u;
        if (!z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b0_e_b7e2(m);
            return;
        }
        RAM(unknown_03bc + x) = a;
        RAM(ent_vel_y + x) = 0x02u;
        a = 0xF0u;
        RAM(ent_field_4d0 + x) = a;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = 1; m->v = v;
        b0_e_b7da(m);
        return;
    }
    a = RAM(ent_height + x);
    a |= RAM(unknown_04fd + x);
    z = (a == 0);
    n = (a >> 7) & 1u;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b0_e_b7e2(m);
        return;
    }
    m->a = a; m->x = x; m->y = y;
    b0_sub_b7b9(m);
    a = m->a; y = m->y;
    m->a = a; m->x = x; m->y = y; m->v = v;
    b0_loc_b7cf(m);
}

void b0_e_b5ee(M6 *m) { b0_b5e0_from(m, 0xB5EE); }
void b0_e_b602(M6 *m) { b0_b5e0_from(m, 0xB602); }
void b0_e_b605(M6 *m) { b0_b5e0_from(m, 0xB605); }
void b0_e_b60d(M6 *m) { b0_b5e0_from(m, 0xB60D); }

/* =========================================================================
 * Player Pickup / Throw / Grapple Helpers ($B557, $B563, $B574, $B58C, $B169, $B203, $B27A)
 * ========================================================================= */

void b0_e_b563(M6 *m)
{
    b0_e_b5ee(m);
}

void b0_e_b557(M6 *m)
{
    uint8_t a = RAM(ent_player_state + m->x);
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1u;
    if (a != 0) {
        b0_loc_b20a(m);
        return;
    }
    m->a = 0x3Eu;
    m->z = 0;
    m->n = 0;
    b0_e_b602(m);
}

void b0_e_b58c(M6 *m)
{
    uint8_t x = m->x, y = m->y;
    uint8_t a = RAM(ent_flags_4b2 + y);
    m->c = (a >> 7) & 1u;
    a = (uint8_t)(a << 1);
    if ((a & 0x80u) != 0 && RAM(ent_type + y) == 0x31u) {
        if (RAM(ent_player_state + x) != 0) {
            b0_e_b557(m);
            return;
        }
        a = RAM(ent_hp + y);
        m->c = (a >= 0x10u) ? 1u : 0u;
        m->a = m->c ? 0x40u : 0xE0u;
        m->z = 0;
        m->n = (m->a >> 7) & 1u;
        b0_e_b602(m);
        return;
    }
    /* @LB5AB */
    if (RAM(ent_player_state + x) != 0) {
        if (RAM(unknown_05b5 + x) != 0) {
            m->a = RAM(unknown_05b5 + x);
            m->z = 0;
            m->n = (m->a >> 7) & 1u;
            b0_e_b60d(m);
            return;
        }
        if (RAM(ent_height + x) != 0) {
            m->a = 0xD4u;
            m->z = 0;
            m->n = 1;
            b0_e_b602(m);
            return;
        }
        a = (uint8_t)(RAM(unknown_05b3 + x) ^ 0x02u);
        RAM(unknown_05b3 + x) = a;
        a = (uint8_t)((a & 0x02u) | 0xCCu);
        m->a = a;
        m->z = 0;
        m->n = 1;
        b0_e_b602(m);
        return;
    }
    /* @LB5CC */
    a = (uint8_t)((RAM(rng_state + x) & 0x02u) + 0x02u);
    m->a = a;
    m->c = 0;
    m->z = 0;
    m->n = 0;
    b0_e_b602(m);
}

void b0_e_b574(M6 *m)
{
    uint8_t x = m->x, y = m->y;
    uint8_t a = (uint8_t)(m->a & 0x0Fu);
    m->a = a;
    m->c = (a >= 0x04u) ? 1u : 0u;
    m->z = (a == 0x04u);
    m->n = (((uint8_t)(a - 0x04u)) >> 7) & 1u;
    if (m->c) {
        b0_e_b58c(m);
        return;
    }
    if (RAM(ent_type + y) == 0x31u) {
        m->a = 0x31u;
        m->c = 1;
        m->z = 1;
        m->n = 0;
        b0_e_b557(m);
        return;
    }
    y = RAM(ent_player_state + x);
    m->y = y;
    m->a = (y == 0) ? 0x06u : 0xD0u;
    m->z = 0;
    m->n = (m->a >> 7) & 1u;
    b0_e_b602(m);
}

void b0_e_b169(M6 *m)
{
    uint8_t a = (uint8_t)(RAM(unknown_0539 + m->x) & 0x1Fu);
    uint8_t y = (uint8_t)(a - 1u);
    m->a = a;
    m->y = y;
    m->z = (y == 0);
    m->n = (y >> 7) & 1u;
}

void b0_e_b27a(M6 *m)
{
    uint8_t saved = m->a;
    m->a = 0x80u;
    m->z = 0;
    m->n = 1;
    b0_init_ship_entity_state(m);
    m->a = saved;
    m->z = (saved == 0);
    m->n = (saved >> 7) & 1u;
    b0_clear_entity_flag_bit5_and_reset_fields(m);
    uint8_t d = RAM(tmp_1d);
    RAM(ent_field_50c + m->x) = d;
    m->a = d;
    m->z = (d == 0);
    m->n = (d >> 7) & 1u;
    b0_e_b605(m);
}

void b0_e_b203(M6 *m)
{
    RAM(tmp_1d) = m->a;
    uint8_t a = RAM(zp_temp_1b);
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1u;
    b0_e_b27a(m);
}

/* =========================================================================
 * Entity Position Delta Helper ($EE12 -> unblocks b0:$ED4A -> update_all_entities)
 * ========================================================================= */

void b0_e_ee12(M6 *m)
{
    uint8_t x = m->x, y = m->y;
    RAM(tmp_93) = y;
    uint8_t v1 = RAM(unknown_0685 + y);
    uint8_t c1 = (v1 >= 0x80u) ? 1u : 0u;
    uint8_t r1 = (uint8_t)((v1 >> 1) | (c1 << 7));
    uint8_t c_ror1 = v1 & 1u;
    uint16_t s1 = (uint16_t)r1 + (uint16_t)RAM(ent_x + x) + c_ror1;
    RAM(ent_x + x) = (uint8_t)s1;

    uint8_t v2 = RAM(unknown_0687 + y);
    uint8_t c2 = (v2 >= 0x80u) ? 1u : 0u;
    uint8_t r2 = (uint8_t)((v2 >> 1) | (c2 << 7));
    uint8_t c_ror2 = v2 & 1u;
    uint8_t y_old = RAM(ent_y + x);
    uint16_t s2 = (uint16_t)r2 + (uint16_t)y_old + c_ror2;
    uint8_t res = (uint8_t)s2;
    RAM(ent_y + x) = res;
    m->a = res;
    m->c = (s2 > 0xFFu) ? 1u : 0u;
    m->v = ((~(r2 ^ y_old) & (r2 ^ res)) & 0x80u) ? 1u : 0u;
    m->z = (res == 0);
    m->n = (res >> 7) & 1u;
}

/* ---- Native C hardware shell (b0_wave8_helpers.c) ---- */
/* M15_SHELL: bank 0 GAMEPLAY $F1D8 $F4D0 */
/* Private M15 Wave 8 native C Bank 0 overrides + mid-routine helpers:
 *   - Overrides:
 *       $F1D8 handle_player_1_input_for_state (uses native far_call(m, 2, 0x1B) -> unblocks 32 routines!)
 *       $F4D0 reset_players_links_and_anim (cycle-instrumented 2-player reset loop -> unblocks 13 routines!)
 *   - Player grapple / combo / throw helpers ($B1F7..$B5AB -> unblocks $B242, $B448, $B465, $B48B, $B49F, $B4BE, $B4D2, $B4D5):
 *       b0_code_b1f7, b0_code_b213, b0_code_b22c, b0_e_b231, b0_code_b237, b0_code_b23b,
 *       b0_e_b38c, b0_e_b45f, b0_e_b46d, b0_e_b475, b0_e_b480, b0_e_b4d0, b0_e_b529, b0_e_b56f, b0_e_b5ab
 *   - Weapon drop & hit-confirm helpers ($9D63, $ECD4, $D4F2 -> unblocks $CBE6, $F4C0, $F4D0, $ABB2):
 *       b0_e_9d63, b0_e_ecd4, b0_e_d4f2
 * Never commit or ship (lives in gitignored private/m6/shell/). */


/* =========================================================================
 * Overrides ($F1D8, $F4D0)
 * ========================================================================= */

void b0_handle_player_1_input_for_state(M6 *m)
{
    RAM(ptr_1f) = m->y;
    b0_sub_fda3(m);
    if (m->z == 0) {
        uint8_t x = RAM(player_1_input);
        m->x = x;
        m->z = (x == 0);
        m->n = (x >> 7) & 1u;
        return;
    }
    m->y = RAM(player_1_input);
    b0_swap_entity_fields_between_players(m);
    RAM(ptr_1f_hi) = m->x;
    far_call(m, 0x02u, 0x1Bu);
    {
        uint8_t x = RAM(player_1_input);
        m->x = x;
        m->z = (x == 0);
        m->n = (x >> 7) & 1u;
    }
}

void b0_reset_players_links_and_anim(M6 *m)
{
    uint8_t a = m->a, x, y = m->y, c = 0, v = 0, tmp;
    unsigned sum;
    x = 0x01u;
    do {
        a = RAM(ent_player_state + x);
        c = (a >> 7) & 1u;
        a = (uint8_t)(a << 1);
        tmp = 0x2Cu;
        sum = (unsigned)a + tmp + c;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80u) ? 1u : 0u;
        c = (sum > 0xFFu) ? 1u : 0u;
        a = (uint8_t)sum;
        RAM(unknown_04fd + x) = a;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b0_sub_f4c0(m);
        x = m->x; y = m->y;
        a = RAM(unknown_0539 + x);
        if (a != 0) {
            a &= 0x1Fu;
            y = (uint8_t)(a - 1u);
            RAM(ent_speed + y) = 0x40u;
            RAM(ent_vel_y + y) = 0x02u;
            a = 0x00u;
            RAM(ent_player_action + y) = a;
            RAM(unknown_0539 + x) = a;
        }
        RAM(ent_player_action + x) = 0x00u;
        a = (uint8_t)(RAM(ent_field_50c + x) & 0x07u);
        RAM(ent_field_50c + x) = a;
        a = (uint8_t)(RAM(ent_flags_4b2 + x) & 0xE7u);
        RAM(ent_flags_4b2 + x) = a;
        x--;
    } while ((x & 0x80u) == 0);
    x = RAM(player_1_input);
    m->a = a; m->x = x; m->y = y; m->z = (x == 0); m->n = (x >> 7) & 1u;
    m15_delay_cycles(m, 140);
}

/* =========================================================================
 * Player Grapple / Combo / Throw Helpers ($B1F7..$B5AB)
 * ========================================================================= */

void b0_code_b1f7(M6 *m)
{
    m->a = 0x29u;
    m->z = 0;
    m->n = 0;
    b0_sub_b1f9(m);
}

void b0_code_b213(M6 *m)
{
    b0_e_b169(m);
    uint8_t hp = RAM(ent_hp + m->y);
    uint8_t c = (hp >= 0x10u) ? 1u : 0u;
    uint8_t a;
    if (c) {
        a = 0x0Eu;
    } else {
        RAM(ent_hp + m->y) = 0x04u;
        a = 0x3Au;
    }
    RAM(tmp_1d) = a;
    m->a = 0x03u;
    m->c = c;
    m->z = 0;
    m->n = 0;
    b0_e_b27a(m);
}

void b0_e_b231(M6 *m)
{
    RAM(tmp_1d) = m->a;
    m->a = 0x01u;
    m->z = 0;
    m->n = 0;
    b0_e_b27a(m);
}

void b0_code_b22c(M6 *m)
{
    b0_e_b169(m);
    m->a = 0x13u;
    m->z = 0;
    m->n = 0;
    b0_e_b231(m);
}

void b0_code_b237(M6 *m)
{
    m->a = 0x18u;
    m->z = 0;
    m->n = 0;
    b0_sub_b1f9(m);
}

void b0_code_b23b(M6 *m)
{
    m->a = 0x16u;
    m->z = 0;
    m->n = 0;
    b0_sub_b1f9(m);
}

void b0_e_b38c(M6 *m)
{
    uint8_t y = RAM(ent_player_state + m->x);
    m->y = y;
    m->a = (y == 0) ? 0x0Cu : 0xD8u;
    m->z = 0;
    m->n = (m->a >> 7) & 1u;
    b0_e_b602(m);
}

void b0_e_b45f(M6 *m)
{
    m6_call(m, 0xB45Fu);
}

void b0_e_b480(M6 *m)
{
    b0_e_b602(m);
}

void b0_e_b475(M6 *m)
{
    uint8_t y = RAM(ent_player_state + m->x);
    m->y = y;
    m->a = (y != 0) ? 0x09u : 0xE0u;
    m->z = 0;
    m->n = (m->a >> 7) & 1u;
    b0_e_b602(m);
}

void b0_e_b529(M6 *m)
{
    uint8_t a = RAM(ent_hp + m->y);
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1u;
    b0_check_entity_state_and_handle_player_1_input(m);
}

void b0_e_b46d(M6 *m)
{
    uint8_t a = RAM(ent_height + m->x);
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1u;
    if (a == 0) {
        b0_e_b475(m);
    } else {
        b0_e_b529(m);
    }
}

void b0_e_b4d0(M6 *m)
{
    m6_call(m, 0xB4D0u);
}

void b0_e_b56f(M6 *m)
{
    uint8_t a = m15_rom_read(m, 0u, (uint16_t)(0x8A8Eu + m->y));
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1u;
    if (a != 0) {
        b0_sub_b554(m);
    } else {
        b0_e_b574(m);
    }
}

void b0_e_b5ab(M6 *m)
{
    uint8_t x = m->x, a;
    if (RAM(ent_player_state + x) != 0) {
        a = RAM(unknown_05b5 + x);
        if (a != 0) {
            m->a = a; m->z = 0; m->n = (a >> 7) & 1u;
            b0_e_b60d(m);
            return;
        }
        if (RAM(ent_height + x) != 0) {
            m->a = 0xD4u; m->z = 0; m->n = 1;
            b0_e_b602(m);
            return;
        }
        a = (uint8_t)(RAM(unknown_05b3 + x) ^ 0x02u);
        RAM(unknown_05b3 + x) = a;
        a = (uint8_t)((a & 0x02u) | 0xCCu);
        m->a = a; m->z = 0; m->n = 1;
        b0_e_b602(m);
        return;
    }
    a = (uint8_t)((RAM(rng_state + x) & 0x02u) + 0x02u);
    m->a = a; m->c = 0; m->z = 0; m->n = 0;
    b0_e_b602(m);
}

/* =========================================================================
 * Weapon Drop & Hit-Confirm Helpers ($9D63, $ECD4, $D4F2)
 * ========================================================================= */

void b0_e_9d63(M6 *m)
{
    uint8_t a = (uint8_t)(m->a & RAM(ent_flags_4b2 + m->x));
    RAM(ent_flags_4b2 + m->x) = a;
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1u;
}

void b0_e_ecd4(M6 *m)
{
    uint8_t x = m->x;
    uint8_t a = (uint8_t)(RAM(ent_flags_4b2 + x) & 0x20u);
    if (a == 0) {
        m->a = 0; m->z = 1; m->n = 0;
        return;
    }
    m->a = 0xDFu; m->z = 0; m->n = 1;
    b0_e_9d63(m);
    b0_update_entity_status_and_decrement_speed(m);
    x = m->x;
    uint8_t y = m->y;
    RAM(ent_type + y) = RAM(unknown_05b9 + x);
    RAM(ent_counter_4df + y) = 0x60u;
    RAM(ent_pos_depth + y) = 0x60u;
    RAM(ent_pos_x + y) = 0x60u;
    RAM(ent_field_593 + y) = 0x60u;
    RAM(unknown_05b9 + x) = 0x00u;
    m->a = 0x60u; m->z = 0; m->n = 0;
    b0_sub_9468(m);
}

void b0_e_d4f2(M6 *m)
{
    b0_handle_entity_hit(m);
    uint8_t a = m->a, y = m->y;
    uint8_t c = (a >= 0x40u) ? 1u : 0u;
    if (c && a != 0xAFu) {
        RAM(ent_flags_4b2 + y) = (uint8_t)(RAM(ent_flags_4b2 + y) | 0x40u);
        uint8_t pa = RAM(ent_player_action + y);
        if (pa & 0x80u) {
            uint8_t tx = (uint8_t)((pa & 0x1Fu) - 1u);
            m->x = tx;
            m->a = (uint8_t)(pa & 0x1Fu);
            b0_sub_d73d(m);
            if (m->x < 0x02u)
                RAM(unknown_04fd + m->x) = m->a;
            m->x = RAM(player_1_input);
        }
    }
    if (RAM(zp_temp_91) != 0) {
        b0_update_entity_x_and_call_scan_flags(m);
    }
    uint8_t r92 = RAM(tmp_92);
    c = (r92 >= 0x37u) ? 1u : 0u;
    uint8_t r80 = RAM(unknown_0080);
    RAM(unknown_00cf) = (uint8_t)((r80 & 0xF0u) >> 2);
    y = RAM(zp_cur_atk_id);
    m->y = y;
    uint8_t x = m->x;
    if (RAM(ent_type + y) == 0x1Cu && x < 0x02u) {
        uint8_t nv = (uint8_t)(RAM(ent_field_5a2 + y) + 1u + c);
        RAM(unknown_0080) = nv;
        RAM(ent_field_5a2 + y) = nv;
        if (nv >= 0x0Au)
            RAM(ent_state_575 + y) = 0xC0u;
    }
    a = (uint8_t)(RAM(unknown_0080) & 0x0Fu);
    if (a != 0) {
        m->y = RAM(player_1_input);
        m->x = RAM(zp_cur_atk_id);
        m->a = (uint8_t)(a - 1u);
        m->c = 1u;
        m->z = (m->a == 0);
        m->n = (m->a >> 7) & 1u;
        b0_award_points_and_spawn_popup(m);
        return;
    }
    m->a = 0; m->z = 1; m->n = 0;
}

/* ---- Native C hardware shell (b0_wave9_helpers.c) ---- */
/* M15_SHELL: bank 0 GAMEPLAY $FD9C $FDD1 $BE71 $B4BB $ED4A */
/* Private M15 Wave 9 native C Bank 0 overrides + mid-routine helpers:
 *   - Overrides:
 *       $FD9C far_call_bank3_spawn_wave (native far_call(m, 3, 0x1E) -> unblocks 27 routines!)
 *       $FDD1 check_entity_data_block_for_zero (cycle-instrumented scan loop -> unblocks 10 routines!)
 *       $BE71 loc_be71 (stage 1 ship entity hit/reset -> unblocks 12 routines!)
 *       $B4BB loc_b4bb / b0_code_b4bb (tail-call to $B5D5 -> unblocks 11 routines!)
 *       $ED4A update_stage4_space_entity_hit_response + b0_e_edaa (Stage 4 projectile hit loop + single-hit)
 *   - Mid-routine helpers:
 *       b0_e_efaa, b0_e_efb6, b0_e_efb9, b0_e_efc5 (entity coord copy entries -> unblocks 40+ callers!)
 *       b0_e_b003 ($B003 -> unblocks $AE24, $AE32 + 21 callers!)
 *       b0_e_b395, b0_e_b3ce ($B395/$B3CE -> unblocks $B305, $B308, $B398 + 30 callers!)
 *       b0_e_bea7, b0_e_be16 ($BEA7/$BE16 -> unblocks $C7E7, $BE71 + 24 callers!)
 *       b0_e_a7df, b0_e_a761, b0_e_a4d6 ($A7DF/$A761/$A4D6 -> unblocks $89B4, $A4F8 + 16 callers!)
 * Never commit or ship (lives in gitignored private/m6/shell/). */


/* =========================================================================
 * Overrides ($FD9C, $FDD1, $B4BB, $BE71, $ED4A)
 * ========================================================================= */

void b0_far_call_bank3_spawn_wave(M6 *m)
{
    far_call(m, 0x03u, 0x1Eu);
}

void b0_check_entity_data_block_for_zero(M6 *m)
{
    uint8_t a = m->a;
    uint8_t y = 0x02u;
    int iters = 0;
    do {
        iters++;
        uint8_t v = RAM(ent_type + y);
        uint8_t diff = (uint8_t)(a - v);
        m->c = (a >= v) ? 1u : 0u;
        m->z = (a == v) ? 1u : 0u;
        m->n = (diff >> 7) & 1u;
        if (m->z) {
            m->y = y;
            m15_delay_cycles(m, 8 + iters * 12);
            return;
        }
        y++;
    } while (y != 0x0Fu);
    y++;
    m->y = y;
    m->c = 1u;
    m->z = (y == 0) ? 1u : 0u;
    m->n = (y >> 7) & 1u;
    m15_delay_cycles(m, 10 + iters * 12);
}

void b0_loc_b4bb(M6 *m)
{
    b0_loc_b5d5(m);
}

void b0_code_b4bb(M6 *m)
{
    b0_loc_b5d5(m);
}

/* =========================================================================
 * Entity Position / Direction Copy Entries ($EFAA, $EFB6, $EFB9, $EFC5)
 * ========================================================================= */

void b0_e_efc5(M6 *m)
{
    uint8_t x = m->x, y = m->y;
    uint8_t a;
    RAM(ent_y_hi + x) = RAM(ent_y_hi + y);
    a = RAM(ent_y + y);
    RAM(ent_y + x) = a;
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1u;
}

void b0_e_efb9(M6 *m)
{
    uint8_t x = m->x, y = m->y;
    RAM(ent_x_hi + x) = RAM(ent_x_hi + y);
    RAM(ent_x + x) = RAM(ent_x + y);
    b0_e_efc5(m);
}

void b0_e_efb6(M6 *m)
{
    RAM(ent_z + m->x) = m->a;
    b0_e_efb9(m);
}

void b0_e_efaa(M6 *m)
{
    uint8_t x = m->x, y = m->y;
    RAM(ent_move_dir + x) = m->a;
    RAM(ent_z_hi + x) = RAM(ent_z_hi + y);
    RAM(ent_z + x) = RAM(ent_z + y);
    b0_e_efb9(m);
}

/* =========================================================================
 * Combat / State Helpers ($B003, $B395, $B3CE, $BEA7, $BE16, $BE71)
 * ========================================================================= */

void b0_e_b003(M6 *m)
{
    RAM(unknown_03b6 + m->x) = m->a;
    b0_process_entity_state_and_handle_death(m);
}

void b0_e_b395(M6 *m)
{
    b0_e_b602(m);
}

void b0_e_b3ce(M6 *m)
{
    uint8_t x = m->x;
    uint8_t a = (uint8_t)(RAM(ent_flags_4b2 + x) & 0x20u);
    if (a == 0) {
        m->a = 0; m->z = 1; m->n = 0;
        b0_loc_b4a2(m);
        return;
    }
    a = RAM(unknown_05b9 + x);
    uint8_t diff = (uint8_t)(a - 0x35u);
    m->c = (a >= 0x35u) ? 1u : 0u;
    m->z = (a == 0x35u) ? 1u : 0u;
    m->n = (diff >> 7) & 1u;
    m->a = a;
    if (!m->z) {
        b0_loc_b3e9(m);
        return;
    }
    uint8_t v = RAM(player_char_type + x);
    uint8_t c_asl = (v >> 7) & 1u;
    v = (uint8_t)(v << 1);
    unsigned sum = (unsigned)v + 0x86u + c_asl;
    m->v = ((~(v ^ 0x86u) & (v ^ sum)) & 0x80u) ? 1u : 0u;
    m->c = (sum > 0xFFu) ? 1u : 0u;
    m->a = (uint8_t)sum;
    m->z = (m->a == 0);
    m->n = (m->a >> 7) & 1u;
    if (!m->z) {
        b0_set_entity_sprite_frame(m);
        return;
    }
    b0_loc_b4a2(m);
}

void b0_e_bea7(M6 *m)
{
    m->a = 0x0Bu;
    m->x = 0x15u;
    m->z = 0;
    m->n = 0;
    b0_far_call_bank3_sfx(m);
}

void b0_e_be16(M6 *m)
{
    uint8_t x = m->x;
    uint8_t y = RAM(zp_temp_1b);
    RAM(ent_player_action + x) = 0x00u;
    RAM(unknown_0539 + y) = 0x00u;
    uint8_t a = RAM(tmp_93);
    if ((a & 0x80u) == 0) {
        uint8_t idx = (uint8_t)(a >> 1);
        a = m15_rom_read(m, 0, (uint16_t)(0xBE80u + idx));
        x = RAM(player_1_input);
    } else {
        a = 0x29u;
    }
    RAM(ent_field_50c + y) = a;
    if (a == 0x43u || a == 0x5Bu) {
        RAM(ent_vel_y + y) = 0x03u;
        RAM(ent_speed + y) = 0x80u;
        RAM(ent_field_548 + x) = 0x10u;
        m->a = 0x10u; m->x = x; m->y = y; m->c = 1u; m->z = 0; m->n = 0;
        return;
    }
    uint8_t st = RAM(ent_state_575 + x);
    uint8_t ty;
    if ((st & 0x80u) != 0 && a == 0x92u) {
        ty = 0x13u;
    } else {
        uint8_t c_rol = (st >> 7) & 1u;
        uint8_t base = c_rol ? 0x08u : 0x00u;
        /* In 6502: rol a (uses old carry from cmp #$5B -> a != #$5B), then adc level_load_step with c = bit7(st) */
        ty = (uint8_t)(base + RAM(level_load_step) + c_rol);
    }
    RAM(ent_vel_y + x) = m15_rom_read(m, 0, (uint16_t)(0xBD8Cu + ty));
    a = m15_rom_read(m, 0, (uint16_t)(0xBD79u + ty));
    RAM(ent_speed + x) = a;
    m->a = a; m->x = x; m->y = ty; m->z = (a == 0); m->n = (a >> 7) & 1u;
}

void b0_loc_be71(M6 *m)
{
    uint8_t x = m->x;
    RAM(ent_field_548 + x) = m->a;
    uint8_t y = RAM(zp_temp_1b);
    RAM(ent_counter_4df + x) = 0x00u;
    RAM(unknown_04fd + y) = 0x00u;
    m->a = 0x00u;
    m->y = y;
    m->z = 1;
    m->n = 0;
    b0_e_be16(m);
}

/* =========================================================================
 * AI Distance / Targeting & Stage 4 Projectile Hit Helpers ($A7DF, $A761, $A4D6, $ED4A, $EDAA)
 * ========================================================================= */

void b0_e_a7df(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, v = m->v;
    unsigned sum;
    sum = (unsigned)a + RAM(ent_x + y) + c;
    c = (sum > 0xFFu) ? 1u : 0u;
    a = (uint8_t)sum;
    RAM(zp_temp_1b) = a;
    sum = (unsigned)RAM(tmp_1c) + RAM(ent_x_hi + y) + c;
    c = (sum > 0xFFu) ? 1u : 0u;
    a = (uint8_t)sum;
    RAM(tmp_1c) = a;

    sum = (unsigned)RAM(zp_temp_1b) - RAM(ent_x + x) - (unsigned)(1u - c);
    c = (sum < 0x100u) ? 1u : 0u;
    a = (uint8_t)sum;
    RAM(zp_temp_1b) = a;
    RAM(0x00D2u) = a;

    sum = (unsigned)RAM(tmp_1c) - RAM(ent_x_hi + x) - (unsigned)(1u - c);
    c = (sum < 0x100u) ? 1u : 0u;
    a = (uint8_t)sum;
    RAM(unknown_00d3) = a;

    m->a = a; m->x = x; m->y = y; m->c = c; m->z = (a == 0); m->n = (a >> 7) & 1u; m->v = v;
    b0_handle_entity_hit_response(m);
    a = m->a; x = m->x; y = m->y; c = m->c;

    sum = (unsigned)a + RAM(tmp_1d) + c;
    c = (sum > 0xFFu) ? 1u : 0u;
    a = (uint8_t)sum;
    RAM(tmp_1d) = a;

    if (((uint8_t)(RAM(ent_flags_4b2 + x) ^ 0xFFu) & 0x08u) != 0) {
        sum = (unsigned)RAM(ent_y + y) - RAM(ent_y + x) - (unsigned)(1u - c);
        c = (sum < 0x100u) ? 1u : 0u;
        a = (uint8_t)sum;
        RAM(zp_temp_1b) = a;
        RAM(0x00D4u) = a;
        sum = (unsigned)RAM(ent_y_hi + y) - RAM(ent_y_hi + x) - (unsigned)(1u - c);
        c = (sum < 0x100u) ? 1u : 0u;
        a = (uint8_t)sum;
        RAM(unknown_00d5) = a;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = (a == 0); m->n = (a >> 7) & 1u;
        b0_handle_entity_hit_response(m);
        a = m->a; x = m->x; y = m->y;
        RAM(zp_temp_1b) = a;
        a = (uint8_t)((a << 2) + RAM(zp_temp_1b));
    } else {
        a = 0x00u;
    }

    sum = (unsigned)a + RAM(tmp_1d);
    c = (sum > 0xFFu) ? 1u : 0u;
    y = (uint8_t)sum;
    RAM(tmp_87) = y;
    m->a = y; m->x = x; m->y = y; m->c = c; m->z = (y == 0); m->n = (y >> 7) & 1u;

    if (RAM(lives_or_score) == 0x04u) {
        m->a = 0x04u; m->c = 1u; m->z = 1; m->n = 0;
        return;
    }
    if (RAM(ent_type + x) == 0x35u) {
        m->a = 0x35u; m->c = 1u; m->z = 1; m->n = 0;
        return;
    }
    a = m15_rom_read(m, 0, (uint16_t)(0xA887u + y));
    RAM(ent_speed + x) = a;
    if (a == 0) {
        m->a = 0; m->z = 1; m->n = 0;
        return;
    }
    {
        uint8_t et = RAM(ent_type + x);
        uint8_t f = m15_rom_read(m, 0, (uint16_t)(0x9BE0u + et));
        y = RAM(tmp_87);
        if ((f & 0x08u) != 0) {
            a = RAM(ent_player_dir + x);
            x = RAM(player_1_input);
            if ((x & 0x80u) == 0) {
                RAM(ent_speed + x) = a;
                goto done_dir;
            }
        }
        y = RAM(tmp_87);
        if (et == 0x4Fu || et == 0x43u) {
            a = 0x30u;
            RAM(ent_speed + x) = a;
        }
    }
done_dir:
    a = m15_rom_read(m, 0, (uint16_t)(0xA86Eu + y));
    RAM(ent_move_dir + x) = a;
    m->a = a; m->x = x; m->y = y; m->z = (a == 0); m->n = (a >> 7) & 1u;
}

void b0_e_a761(M6 *m)
{
    uint8_t x = m->x;
    RAM(tmp_1d) = 0x0Cu;
    uint8_t y = 0x00u;
    uint8_t a = RAM(ent_field_593 + x);
    RAM(tmp_1e) = a;
    if ((a & 0x80u) == 0)
        y = 0xFFu;
    RAM(tmp_1c) = y;
    y = (uint8_t)(a & 0x01u);

    int abort_to_a754 = 0;
    if (RAM(ent_state_575 + y) != 0) abort_to_a754 = 1;
    else if ((RAM(unknown_0539 + y) & 0x20u) != 0) abort_to_a754 = 1;
    else if (RAM(unknown_04fd + y) != 0 && (RAM(ent_flags_4b2 + y) & 0x80u) != 0) abort_to_a754 = 1;
    else if ((RAM(ent_flags_4b2 + y) & 0x40u) != 0) abort_to_a754 = 1;

    if (abort_to_a754) {
        if ((RAM(ent_flags_4b2 + x) & 0x08u) != 0) {
            RAM(tmp_1c) = 0x00u;
            RAM(zp_temp_1b) = 0x00u;
            m->a = 0x00u; m->x = x; m->y = y; m->z = 1; m->n = 0;
            b0_e_a7df(m);
            return;
        }
        RAM(ent_field_5a2 + x) = 0xE0u;
    } else {
        if (((RAM(ent_flags_4b2 + y) | RAM(ent_flags_4b2 + x)) & 0x40u) != 0) {
            RAM(ent_field_5a2 + x) = 0x00u;
        }
    }

    if (((RAM(ent_flags_4b2 + y) ^ RAM(ent_flags_4b2 + x)) & 0x08u) != 0) {
        if ((RAM(ent_flags_4b2 + y) & 0x08u) == 0) {
            RAM(tmp_1c) = 0x00u;
            RAM(zp_temp_1b) = 0x00u;
            m->a = 0x00u; m->x = x; m->y = y; m->z = 1; m->n = 0;
            b0_e_a7df(m);
            return;
        }
        a = (RAM(ent_type + x) == 0x09u) ? 0x00u : 0xF8u;
        RAM(ent_field_5a2 + x) = a;
        if (a == 0x00u) {
            RAM(tmp_1c) = 0x00u;
            RAM(zp_temp_1b) = 0x00u;
            m->a = 0x00u; m->x = x; m->y = y; m->z = 1; m->n = 0;
            b0_e_a7df(m);
            return;
        }
    }

    a = RAM(ent_field_5a2 + x);
    /* Inline $A7C7-$A7DF (handle_entity_state_switch + rol tmp_1e -> b0_e_a7df) */
    {
        uint8_t c = m->c;
        if ((a & 0x80u) != 0) {
            a = 0x38u;
        } else {
            c = (a >= 0x22u) ? 1u : 0u;
            if (a != 0x22u) {
                c = (a >= 0x25u) ? 1u : 0u;
                if (a == 0x25u) {
                    RAM(tmp_1c) = 0x00u;
                    RAM(zp_temp_1b) = 0x00u;
                    m->a = 0x00u; m->x = x; m->y = y; m->c = c; m->z = 1; m->n = 0;
                    b0_e_a7df(m);
                    return;
                }
                c = (a >= 0x01u) ? 1u : 0u;
                a = c ? 0x18u : 0x38u;
            }
        }
        uint8_t t1e = RAM(tmp_1e);
        uint8_t nc = (t1e >> 7) & 1u;
        RAM(tmp_1e) = (uint8_t)((t1e << 1) | c);
        c = nc;
        if (!c)
            a ^= 0xFFu;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = (a == 0); m->n = (a >> 7) & 1u;
        b0_e_a7df(m);
    }
}

void b0_e_a4d6(M6 *m)
{
    b0_e_a761(m);
    b0_clear_entity_flag_and_calc_x_distance(m);
    uint8_t a = RAM(tmp_00);
    if (a == 0) {
        m->a = 0xC8u;
        m->z = 0;
        m->n = 1;
        b0_apply_gravity_speed_and_floor_check(m);
    } else {
        m->a = a;
        m->z = 0;
        m->n = (a >> 7) & 1u;
        b0_e_a4f0(m);
        b0_far_call_bank5_floor_check(m);
    }
}

static void stage4_hit_loop(M6 *m, int enter_edaa)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c;
    unsigned sum;
    int iters = 0;

    if (enter_edaa)
        goto L_EDAA;

    a = RAM(tmp_93);
    if ((a & 0x80u) != 0) {
        m->a = 0x27u;
        b0_load_player_action_data_and_decrement_timer(m);
        a = m->a; x = m->x; c = m->c;
    }
    y = a;
    RAM(zp_temp_1b) = 0x0Eu;

L_ED58:
    iters++;
    a = RAM(ent_field_0681 + y);
    if (a == 0)
        goto L_EDE1;
    a = (uint8_t)(RAM(unknown_0684 + y) & 0x03u);
    RAM(tmp_1e) = a;
    if (a == 0x03u) {
        x = (uint8_t)(RAM(game_timer) & 0x01u);
    } else {
        x = a;
        if ((RAM(game_mode) >> 1) != 0)
            goto L_EDE1;
    }
    if (RAM(ent_type + x) == 0 || RAM(ent_state_575 + x) != 0)
        goto L_EDE1;
    /* Note: on 6502 sbc uses existing carry (usually 0 from cmp/lsr); exact match: */
    c = (RAM(tmp_1e) == 0x03u) ? 1u : (RAM(game_mode) & 1u);
    sum = (unsigned)RAM(ent_field_0681 + y) - RAM(ent_x + x) - (unsigned)(1u - c);
    c = (sum < 0x100u) ? 1u : 0u;
    sum = (unsigned)(uint8_t)sum + 0x0Au + c;
    if ((uint8_t)sum >= 0x10u)
        goto L_EDE1;
    c = 0u;
    sum = (unsigned)RAM(unknown_0683 + y) - RAM(ent_y + x) - (unsigned)(1u - c);
    c = (sum < 0x100u) ? 1u : 0u;
    sum = (unsigned)(uint8_t)sum + 0x06u + c;
    if ((uint8_t)sum >= 0x10u)
        goto L_EDE1;

    RAM(ent_field_0681 + y) = 0x00u;
    m->a = 0; m->x = x; m->y = y; m->c = 0u;
    b0_e_ee12(m);
    x = m->x; y = m->y;
    a = (RAM(tmp_1e) < 0x03u) ? 0x02u : 0x10u;

L_EDAA:
    RAM(tmp_1e) = a;
    {
        uint8_t hp = RAM(ent_hp + x);
        RAM(tmp_1c) = hp;
        sum = (unsigned)hp - a;
        if (sum >= 0x100u) {
            /* @LEDEE */
            RAM(unknown_05b3 + x) = RAM(ent_move_dir + x);
            RAM(ent_state_575 + x) = 0xE0u;
            uint8_t spd = RAM(ent_speed + x);
            if (spd < 0x20u) spd = 0x20u;
            RAM(ent_field_5b1 + x) = spd;
            RAM(ent_field_94) = x;
            m->a = 0x2Du; m->x = x; m->y = y;
            b0_load_player_action_data_and_decrement_timer(m);
            x = RAM(ent_field_94);
            a = 0x00u;
        } else {
            a = (uint8_t)sum;
        }
    }
    /* @LEDB6 */
    RAM(ent_hp + x) = a;
    if ((((a ^ RAM(tmp_1c)) & 0x38u) | RAM(ent_state_575 + x)) != 0)
        RAM(player_hit_cnt)++;
    {
        uint8_t st = RAM(ent_state_575 + x);
        if (st & 0x80u) {
            a = 0x2Du;
        } else {
            uint8_t d = RAM(tmp_1e);
            if (d < 0x03u) a = 0x25u;
            else if (d == 0x08u) a = 0x3Bu;
            else a = 0x43u;
        }
        m->a = a; m->x = x; m->y = RAM(tmp_1e);
        b0_load_player_action_data_and_decrement_timer(m);
        x = m->x;
        y = RAM(tmp_93);
    }

L_EDE1:
    y = (uint8_t)(y + 0x09u);
    RAM(zp_temp_1b)--;
    if (RAM(zp_temp_1b) != 0)
        goto L_ED58;

    m->a = y; m->x = x; m->y = y; m->z = 1; m->n = 0;
    m15_delay_cycles(m, 20 + iters * 45);
}

void b0_update_stage4_space_entity_hit_response(M6 *m)
{
    stage4_hit_loop(m, 0);
}

void b0_e_edaa(M6 *m)
{
    stage4_hit_loop(m, 1);
}
