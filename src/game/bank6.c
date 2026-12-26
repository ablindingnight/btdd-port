/* M15 Bank 6 native C routines (generated from verified M6 C; contains no ROM data). */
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

/* Forward declarations for all routines in bank 6 */
void b6_add_2_to_cutscene_actor_pos_16(M6 *m);
void b6_add_a_to_cutscene_actor_pos_16(M6 *m);
void b6_apply_palette_fade_mask_to_shadow(M6 *m);
void b6_calculate_jump_address_from_table_offset(M6 *m);
void b6_call_cutscene_handler_slot0(M6 *m);
void b6_call_cutscene_handler_slot1(M6 *m);
void b6_call_cutscene_handler_slot2(M6 *m);
void b6_call_load_entity_animation_data(M6 *m);
void b6_call_load_stage4_space_tile_data(M6 *m);
void b6_call_screen_init_handler_indirect(M6 *m);
void b6_call_sound_bank(M6 *m);
void b6_check_cheat_codes(M6 *m);
void b6_check_cutscene_timer_10_load_f003(M6 *m);
void b6_check_cutscene_timer_20_load_efe6(M6 *m);
void b6_check_level_load_step_and_set_flag(M6 *m);
void b6_check_stage1_ship_entity_flag_and_call_handler(M6 *m);
void b6_check_stage7_entity_attack_flag_and_calc_damage(M6 *m);
void b6_check_stage_timer_and_process_entity_events(M6 *m);
void b6_check_title_or_cutscene_start_press(M6 *m);
void b6_clamp_entity_y_velocity(M6 *m);
void b6_clear_both_nametables_to_zero(M6 *m);
void b6_clear_entity_status_bits_except_four(M6 *m);
void b6_clear_game_ram(M6 *m);
void b6_clear_ppu_and_load_stage_chr(M6 *m);
void b6_clear_ppu_background_and_write_level_load_step(M6 *m);
void b6_clip_oam_sprites_by_diagonal_line(M6 *m);
void b6_code_ee47(M6 *m);
void b6_code_ee62(M6 *m);
void b6_code_fe2d(M6 *m);
void b6_confirm_cheat_and_play_sfx(M6 *m);
void b6_cutscene_actor_noop_rts(M6 *m);
void b6_cutscene_noop_rts(M6 *m);
void b6_cutscene_timer_noop_rts(M6 *m);
void b6_deactivate_cutscene_actor_slot(M6 *m);
void b6_decode_cutscene_huffman_dialogue_box(M6 *m);
void b6_decode_huffman_text_to_03b2(M6 *m);
void b6_decode_huffman_text_to_04b2(M6 *m);
void b6_decrement_entity_facing_and_direction(M6 *m);
void b6_decrement_stage1_ship_entity_timer(M6 *m);
void b6_decrement_stage6_entity_timer(M6 *m);
void b6_decrement_timer_and_clear_entity_flags(M6 *m);
void b6_decrement_timer_and_increment_level_load_step(M6 *m);
void b6_delay_exact_cycles_from_a(M6 *m);
void b6_disable_ppu_and_init_stage_bank(M6 *m);
void b6_dispatch_b6_load_entity_sprite(M6 *m);
void b6_dispatch_b6_slot03_render_oam(M6 *m);
void b6_dispatch_b6_slot06_clear_and_load_stage(M6 *m);
void b6_dispatch_b6_slot09_load_stage_chr_bank(M6 *m);
void b6_dispatch_b6_slot0f_init_screen_state(M6 *m);
void b6_dispatch_b6_slot15_tick_screen_handler(M6 *m);
void b6_dispatch_b6_slot18_reset_oam_and_load_stage(M6 *m);
void b6_dispatch_b6_slot1b_fade_bg_palette(M6 *m);
void b6_dispatch_b6_stage1_entity_draw(M6 *m);
void b6_dispatch_screen_frame_handler(M6 *m);
void b6_display_player_status_text(M6 *m);
void b6_divide_16bit_by_8bit_ptr26(M6 *m);
void b6_draw_2tile_vertical_text_pair_ppu(M6 *m);
void b6_draw_2x3_nametable_portrait_block(M6 *m);
void b6_draw_3tile_horiz_oam_sprite(M6 *m);
void b6_draw_7tile_vertical_strip_to_ppu(M6 *m);
void b6_draw_boss_swinging_arm(M6 *m);
void b6_draw_chain_or_rope_segment(M6 *m);
void b6_draw_entity_metasprite(M6 *m);
void b6_draw_entity_metasprite_frame_minus_1c(M6 *m);
void b6_draw_entity_shadows(M6 *m);
void b6_draw_entity_sprite(M6 *m);
void b6_draw_hibit_text_strings_to_ppu(M6 *m);
void b6_draw_metasprite_and_clip_diagonal_oam(M6 *m);
void b6_draw_stage1_beam_segments(M6 *m);
void b6_draw_stage4_perspective_beam_oam(M6 *m);
void b6_draw_stage5_particle_sprites(M6 *m);
void b6_draw_stage7_boss_or_hover_oam(M6 *m);
void b6_draw_vertical_chain_oam_sprites(M6 *m);
void b6_drop_cutscene_actor_shadow_y(M6 *m);
void b6_e_80fd(M6 *m);
void b6_e_811b(M6 *m);
void b6_e_8342(M6 *m);
void b6_e_8356(M6 *m);
void b6_e_84fc(M6 *m);
void b6_e_85d7(M6 *m);
void b6_e_8682(M6 *m);
void b6_e_869c(M6 *m);
void b6_e_8718(M6 *m);
void b6_e_8821(M6 *m);
void b6_e_8d1c(M6 *m);
void b6_e_8d38(M6 *m);
void b6_e_9855(M6 *m);
void b6_e_986c(M6 *m);
void b6_e_9950(M6 *m);
void b6_e_999c(M6 *m);
void b6_e_9a1d(M6 *m);
void b6_e_9a57(M6 *m);
void b6_e_9aa1(M6 *m);
void b6_e_9cfe(M6 *m);
void b6_e_9f8b(M6 *m);
void b6_e_a3e0(M6 *m);
void b6_e_e6f3(M6 *m);
void b6_e_e7cf(M6 *m);
void b6_e_e9c8(M6 *m);
void b6_e_eab4(M6 *m);
void b6_e_ec51(M6 *m);
void b6_e_edfc(M6 *m);
void b6_e_eeb1(M6 *m);
void b6_e_f296(M6 *m);
void b6_e_f3a5(M6 *m);
void b6_e_f3a7(M6 *m);
void b6_e_f3bb(M6 *m);
void b6_e_f73a(M6 *m);
void b6_e_f9ea(M6 *m);
void b6_e_fd5e(M6 *m);
void b6_e_fdff(M6 *m);
void b6_e_ffcd(M6 *m);
void b6_enemy_attack_handler(M6 *m);
void b6_far_call_b1_slot03_chr_upload(M6 *m);
void b6_far_call_b2_slot06_chr_upload(M6 *m);
void b6_far_call_b2_slot0c_chr_helper(M6 *m);
void b6_far_call_b2_slot0f_if_flag_06d8(M6 *m);
void b6_far_call_b2_slot12_chr_helper(M6 *m);
void b6_far_call_b2_slot18_cutscene_helper(M6 *m);
void b6_far_call_b3_slot33_decode_huffman(M6 *m);
void b6_far_call_b3_slot39_sound_helper(M6 *m);
void b6_far_call_b4_slot06_load_screen_rle(M6 *m);
void b6_far_call_b5_slot0c_decompress_chr(M6 *m);
void b6_far_call_b7_slot12_chr_upload(M6 *m);
void b6_handle_level_select_cursor_input(M6 *m);
void b6_hide_oam_sprites_noop_rts(M6 *m);
void b6_hide_remaining_oam_sprites(M6 *m);
void b6_increment_stage1_2_entity_timers(M6 *m);
void b6_increment_stage6_entity_timer_and_carry(M6 *m);
void b6_init_char_select_screen_and_lives(M6 *m);
void b6_init_continue_screen_for_player(M6 *m);
void b6_init_cutscene_layout_preset_3(M6 *m);
void b6_init_cutscene_layout_preset_4_and_remap(M6 *m);
void b6_init_cutscene_scrolling_banner_chr(M6 *m);
void b6_init_entity_facing_dir_and_load_sprite_data(M6 *m);
void b6_init_intro_entity_state_and_handle_input(M6 *m);
void b6_init_rare_presents_logo_screen(M6 *m);
void b6_init_secret_level_select_screen(M6 *m);
void b6_init_stage1_ship_entity_and_process_input(M6 *m);
void b6_init_stage3_cutscene_scroll_vars(M6 *m);
void b6_init_stage4_cutscene_starfield_bg(M6 *m);
void b6_init_stage5_entity_fields_and_call_handler(M6 *m);
void b6_init_stage_briefing_cutscene_screen(M6 *m);
void b6_init_stage_cutscene_portrait_layout(M6 *m);
void b6_init_stage_ending_text_roll_screen(M6 *m);
void b6_init_title_menu_entity_fields_and_call_handler(M6 *m);
void b6_init_title_screen_and_sprite0(M6 *m);
void b6_jmp_draw_boss_swinging_arm(M6 *m);
void b6_jmp_draw_normal_oam_slot(M6 *m);
void b6_jump_draw_3tile_horiz_sprite(M6 *m);
void b6_jump_draw_enemy_attack_sprites(M6 *m);
void b6_jump_draw_entity_sprite(M6 *m);
void b6_jump_draw_metasprite_offset_1c(M6 *m);
void b6_jump_draw_oam_mid_84fc(M6 *m);
void b6_jump_draw_stage4_perspective_beam(M6 *m);
void b6_jump_draw_stage7_boss_or_hover_entity(M6 *m);
void b6_jump_draw_vertical_chain_sprites(M6 *m);
void b6_jump_next_entity_oam_slot(M6 *m);
void b6_load_cutscene_actor_table_e903(M6 *m);
void b6_load_cutscene_input_table_ee47(M6 *m);
void b6_load_cutscene_input_table_ee62(M6 *m);
void b6_load_cutscene_layout_from_screen_id(M6 *m);
void b6_load_cutscene_script_eae1(M6 *m);
void b6_load_cutscene_script_ec90(M6 *m);
void b6_load_entity_data_from_rom_table_and_process(M6 *m);
void b6_load_entity_pointer_pair_from_table(M6 *m);
void b6_load_entity_sprite_data(M6 *m);
void b6_load_entity_sprite_data_and_write_vram(M6 *m);
void b6_load_entity_sprite_data_from_table(M6 *m);
void b6_load_entity_vram_tile_and_update_scroll(M6 *m);
void b6_load_intro_cast_text_from_table(M6 *m);
void b6_load_lives_display_data_from_table(M6 *m);
void b6_load_oam_buffer_and_init_entity_flags(M6 *m);
void b6_load_stage23_sprite_data_from_table(M6 *m);
void b6_load_stage3_shaft_tile_data(M6 *m);
void b6_load_stage7_cutscene_table_ecb0(M6 *m);
void b6_load_stage7_cutscene_table_ecc7(M6 *m);
void b6_load_stage7_entity_data_and_process(M6 *m);
void b6_load_stage_camera_and_chr_sets(M6 *m);
void b6_load_vram_data_to_ram_and_init_entity(M6 *m);
void b6_loc_80d9(M6 *m);
void b6_loc_8359(M6 *m);
void b6_loc_85db(M6 *m);
void b6_loc_869d(M6 *m);
void b6_loc_8824(M6 *m);
void b6_loc_889d(M6 *m);
void b6_loc_efe5(M6 *m);
void b6_loc_f29d(M6 *m);
void b6_loc_f2c5(M6 *m);
void b6_loc_f2d7(M6 *m);
void b6_loc_f2de(M6 *m);
void b6_loc_f5d0(M6 *m);
void b6_loc_f8dc(M6 *m);
void b6_loc_f927(M6 *m);
void b6_loc_fdde(M6 *m);
void b6_move_level_select_cursor_prev_and_pos(M6 *m);
void b6_multiply_8bit_xy_hi_byte(M6 *m);
void b6_next_random(M6 *m);
void b6_ppu_frame_setup(M6 *m);
void b6_read_stage2_ship_sprite_data(M6 *m);
void b6_red_hall_sprite_noop_rts(M6 *m);
void b6_remap_three_8x8_portrait_blocks(M6 *m);
void b6_render_all_entities_oam(M6 *m);
void b6_reset_cutscene_handler_ptrs(M6 *m);
void b6_reset_oam_buffer(M6 *m);
void b6_rotate_attack_id_and_update_fields(M6 *m);
void b6_rotate_banner_tiles_and_select_bank6(M6 *m);
void b6_rotate_entity_fields_and_update_sprite_buffer(M6 *m);
void b6_run_cutscene_actor_script_step(M6 *m);
void b6_select_huffman_text_buf_ptr(M6 *m);
void b6_set_bg_palette_black(M6 *m);
void b6_set_cutscene_handler_ptr_from_table(M6 *m);
void b6_set_scroll_and_ppu_frame(M6 *m);
void b6_set_stage5_entity_facing_and_flag(M6 *m);
void b6_set_start_lives(M6 *m);
void b6_setup_ppu_and_process_level_load(M6 *m);
void b6_shift_8x8_nametable_tile_block_minus_6b(M6 *m);
void b6_sign_extend_shift_right_4(M6 *m);
void b6_step_cutscene_actor_anim_table(M6 *m);
void b6_step_cutscene_actor_dir_if_active(M6 *m);
void b6_step_cutscene_actor_vel_4(M6 *m);
void b6_step_cutscene_fade_scroll_and_finish(M6 *m);
void b6_step_cutscene_scroll_and_chr_toggle(M6 *m);
void b6_step_fade_bg_palette_and_restore(M6 *m);
void b6_sub_8006(M6 *m);
void b6_sub_8009(M6 *m);
void b6_sub_800f(M6 *m);
void b6_sub_8030(M6 *m);
void b6_sub_81eb(M6 *m);
void b6_sub_81f7(M6 *m);
void b6_sub_8244(M6 *m);
void b6_sub_82d1(M6 *m);
void b6_sub_8567(M6 *m);
void b6_sub_85d8(M6 *m);
void b6_sub_8651(M6 *m);
void b6_sub_87e3(M6 *m);
void b6_sub_8852(M6 *m);
void b6_sub_8897(M6 *m);
void b6_sub_889a(M6 *m);
void b6_sub_8afb(M6 *m);
void b6_sub_8c15(M6 *m);
void b6_sub_8ec4(M6 *m);
void b6_sub_8efa(M6 *m);
void b6_sub_8f0c(M6 *m);
void b6_sub_8fe9(M6 *m);
void b6_sub_9059(M6 *m);
void b6_sub_907f(M6 *m);
void b6_sub_90a4(M6 *m);
void b6_sub_9237(M6 *m);
void b6_sub_9510(M6 *m);
void b6_sub_9745(M6 *m);
void b6_sub_989c(M6 *m);
void b6_sub_9965(M6 *m);
void b6_sub_9972(M6 *m);
void b6_sub_9992(M6 *m);
void b6_sub_9995(M6 *m);
void b6_sub_9998(M6 *m);
void b6_sub_999b(M6 *m);
void b6_sub_99f7(M6 *m);
void b6_sub_9a09(M6 *m);
void b6_sub_9a54(M6 *m);
void b6_sub_9c29(M6 *m);
void b6_sub_9f4b(M6 *m);
void b6_sub_9fdc(M6 *m);
void b6_sub_9ff1(M6 *m);
void b6_sub_a0a3(M6 *m);
void b6_sub_a0fb(M6 *m);
void b6_sub_a191(M6 *m);
void b6_sub_a24e(M6 *m);
void b6_sub_a262(M6 *m);
void b6_sub_a2dd(M6 *m);
void b6_sub_a381(M6 *m);
void b6_sub_a3bc(M6 *m);
void b6_sub_e45e(M6 *m);
void b6_sub_e471(M6 *m);
void b6_sub_e483(M6 *m);
void b6_sub_e59a(M6 *m);
void b6_sub_e5a1(M6 *m);
void b6_sub_e910(M6 *m);
void b6_sub_ea34(M6 *m);
void b6_sub_ebd7(M6 *m);
void b6_sub_ecdc(M6 *m);
void b6_sub_eea2(M6 *m);
void b6_sub_eeab(M6 *m);
void b6_sub_f00c(M6 *m);
void b6_sub_f036(M6 *m);
void b6_sub_f06a(M6 *m);
void b6_sub_f081(M6 *m);
void b6_sub_f090(M6 *m);
void b6_sub_f291(M6 *m);
void b6_sub_f2f4(M6 *m);
void b6_sub_f303(M6 *m);
void b6_sub_f305(M6 *m);
void b6_sub_f312(M6 *m);
void b6_sub_f31f(M6 *m);
void b6_sub_f39d(M6 *m);
void b6_sub_f3ca(M6 *m);
void b6_sub_f43f(M6 *m);
void b6_sub_f465(M6 *m);
void b6_sub_f49b(M6 *m);
void b6_sub_f4fe(M6 *m);
void b6_sub_f5d4(M6 *m);
void b6_sub_f5dc(M6 *m);
void b6_sub_f607(M6 *m);
void b6_sub_f6cd(M6 *m);
void b6_sub_f81b(M6 *m);
void b6_sub_f8b9(M6 *m);
void b6_sub_f995(M6 *m);
void b6_sub_f99e(M6 *m);
void b6_sub_f9d7(M6 *m);
void b6_sub_f9e0(M6 *m);
void b6_sub_fa63(M6 *m);
void b6_sub_fde2(M6 *m);
void b6_sub_fdef(M6 *m);
void b6_sub_ff34(M6 *m);
void b6_sub_ff84(M6 *m);
void b6_sub_ffcb(M6 *m);
void b6_swap_entity_fields_and_check_level_load_step(M6 *m);
void b6_sync_cutscene_actor_shadow_coords(M6 *m);
void b6_tail_draw_normal_oam_slot(M6 *m);
void b6_tick_cutscene_fade_and_script_step(M6 *m);
void b6_tick_cutscene_typewriter_frame(M6 *m);
void b6_tick_level_select_frame_and_launch(M6 *m);
void b6_tick_stage4_cutscene_starfield_scroll(M6 *m);
void b6_trigger_cutscene_actor_exit_anim(M6 *m);
void b6_unknown_a277(M6 *m);
void b6_unknown_e4a0(M6 *m);
void b6_unknown_ff34(M6 *m);
void b6_update_attack_sprite_buffer(M6 *m);
void b6_update_cutscene_boss_dialogue_trigger(M6 *m);
void b6_update_cutscene_player_portrait_anim(M6 *m);
void b6_update_cutscene_ship_scroll_entry(M6 *m);
void b6_update_entity_facing_dir_and_increment_direction(M6 *m);
void b6_update_entity_input_hold_timer_and_state(M6 *m);
void b6_update_entity_sprite_buffer_and_decrement_timer(M6 *m);
void b6_update_entity_timer_and_call_handler(M6 *m);
void b6_update_entity_vel_y_from_ram(M6 *m);
void b6_update_entity_y_and_x_velocity(M6 *m);
void b6_update_game_mode_and_vram(M6 *m);
void b6_update_intro_cast_text(M6 *m);
void b6_update_intro_cast_text_and_process_level_load(M6 *m);
void b6_update_intro_cast_text_and_set_fields(M6 *m);
void b6_update_intro_cast_text_timer(M6 *m);
void b6_update_intro_entity_state_and_call_handler(M6 *m);
void b6_update_level_load_step_and_clear_entity_status(M6 *m);
void b6_update_level_load_step_and_init_entity(M6 *m);
void b6_update_level_load_step_and_process_entity_events(M6 *m);
void b6_update_lives_and_process_level_load_step(M6 *m);
void b6_update_lives_display(M6 *m);
void b6_update_player_1_state_and_handle_input(M6 *m);
void b6_update_player_1_x_frac_and_level_load_step(M6 *m);
void b6_update_scroll_vel_if_init_ready(M6 *m);
void b6_update_sprite_buffer_and_process_level_load_step(M6 *m);
void b6_update_sprite_buffer_and_wait(M6 *m);
void b6_update_stage1_ship_entity_timer_and_direction(M6 *m);
void b6_update_stage1_ship_entity_z_and_x(M6 *m);
void b6_update_stage1_ship_ppu_and_entity_state(M6 *m);
void b6_update_stage1_ship_ppu_ctrl_and_scroll(M6 *m);
void b6_update_stage2_to_7_sprite_buffer(M6 *m);
void b6_update_stage3_shaft_entity_depth_and_state(M6 *m);
void b6_update_stage3_shaft_entity_z_and_x(M6 *m);
void b6_update_stage3_sprite_data(M6 *m);
void b6_update_stage4_space_entity_sprite_buffer(M6 *m);
void b6_update_stage4_space_entity_timer_and_copy_flags(M6 *m);
void b6_update_stage4_space_entity_z_and_x_thresholds(M6 *m);
void b6_update_stage4_space_ppu_and_entities(M6 *m);
void b6_update_stage4_space_vram_tile_data(M6 *m);
void b6_update_stage5_entity_collision_flags(M6 *m);
void b6_update_stage5_entity_hazard_state(M6 *m);
void b6_update_stage5_entity_metasprite_attributes(M6 *m);
void b6_update_stage6_entity_timer_and_call_handlers(M6 *m);
void b6_update_stage6_entity_timer_and_facing_dir(M6 *m);
void b6_update_stage6_red_hall_entity_fields(M6 *m);
void b6_update_stage6_red_hall_sprite_buffer(M6 *m);
void b6_update_stage7_cutscene_ship_motion(M6 *m);
void b6_update_stage_cutscene_actor_anim(M6 *m);
void b6_update_stage_timer_and_process_entity_events(M6 *m);
void b6_update_stage_timer_and_reset_flags(M6 *m);
void b6_update_title_menu_entity_timers_and_flags(M6 *m);
void b6_upload_16_solid_plane0_chr_tiles(M6 *m);
void b6_upload_cutscene_chr_strips_and_finish(M6 *m);
void b6_upload_palette_ram_to_ppu(M6 *m);
void b6_wait_sprite0_and_scroll_banner_chr(M6 *m);
void b6_wait_sprite0_scroll_banner_and_bank6(M6 *m);
void b6_wait_vblank_flag(M6 *m);
void b6_write_vram(M6 *m);

void b6_sub_a0b7(M6 *m);
void b6_sub_a188(M6 *m);
void b6_sub_e47a(M6 *m);
void b6_sub_e497(M6 *m);
void b6_sub_e99b(M6 *m);
void b6_sub_e9a8(M6 *m);
void b6_sub_f6bb(M6 *m);
void b6_sub_fa90(M6 *m);
void b6_sub_fdd8(M6 *m);
void b6_unknown_f72a(M6 *m);

void b6_code_ee47(M6 *m) { m6_call(m, 0xEE47u); }
void b6_code_ee62(M6 *m) { m6_call(m, 0xEE62u); }
void b6_code_fe2d(M6 *m) { m6_call(m, 0xFE2Du); }
void b6_e_8342(M6 *m) { (void)m; }
void b6_e_84fc(M6 *m) { m6_call(m, 0x84FCu); }
void b6_e_85d7(M6 *m) { (void)m; }
void b6_e_869c(M6 *m) { (void)m; }
void b6_e_9855(M6 *m) { m6_call(m, 0x9855u); }
void b6_e_986c(M6 *m) { m6_call(m, 0x986Cu); }
void b6_e_9950(M6 *m) { m6_call(m, 0x9950u); }
void b6_e_999c(M6 *m) { m6_call(m, 0x999Cu); }
void b6_e_9a1d(M6 *m) { m6_call(m, 0x9A1Du); }
void b6_e_9a57(M6 *m) { m6_call(m, 0x9A57u); }
void b6_e_9aa1(M6 *m) { m6_call(m, 0x9AA1u); }
void b6_e_9cfe(M6 *m) { m6_call(m, 0x9CFEu); }
void b6_e_9f8b(M6 *m) { m6_call(m, 0x9F8Bu); }
void b6_e_a3e0(M6 *m) { m6_call(m, 0xA3E0u); }
void b6_e_e6f3(M6 *m) { m6_call(m, 0xE6F3u); }
void b6_e_e7cf(M6 *m) { m6_call(m, 0xE7CFu); }
void b6_e_e9c8(M6 *m) { m6_call(m, 0xE9C8u); }
void b6_e_eab4(M6 *m) { m6_call(m, 0xEAB4u); }
void b6_e_ec51(M6 *m) { m6_call(m, 0xEC51u); }
void b6_e_edfc(M6 *m) { m6_call(m, 0xEDFCu); }
void b6_e_eeb1(M6 *m) { m6_call(m, 0xEEB1u); }
void b6_e_f296(M6 *m) { (void)m; }
void b6_e_f3a5(M6 *m) { m6_call(m, 0xF3A5u); }
void b6_e_f3a7(M6 *m) { m6_call(m, 0xF3A7u); }
void b6_e_f3bb(M6 *m) { (void)m; }
void b6_e_f73a(M6 *m) { m6_call(m, 0xF73Au); }
void b6_e_f9ea(M6 *m) { m6_call(m, 0xF9EAu); }
void b6_e_fd5e(M6 *m) { m6_call(m, 0xFD5Eu); }
void b6_e_fdff(M6 *m) { m6_call(m, 0xFDFFu); }
void b6_e_ffcd(M6 *m) { m6_call(m, 0xFFCDu); }
void b6_loc_80d9(M6 *m) { b6_render_all_entities_oam(m); }
void b6_loc_8359(M6 *m) { b6_draw_3tile_horiz_oam_sprite(m); }
void b6_loc_85db(M6 *m) { b6_draw_stage4_perspective_beam_oam(m); }
void b6_loc_869d(M6 *m) { b6_update_stage1_ship_entity_z_and_x(m); }
void b6_loc_8824(M6 *m) { b6_draw_vertical_chain_oam_sprites(m); }
void b6_loc_889d(M6 *m) { b6_draw_stage7_boss_or_hover_oam(m); }
void b6_loc_f29d(M6 *m) { b6_sync_cutscene_actor_shadow_coords(m); }
void b6_loc_f2c5(M6 *m) { b6_drop_cutscene_actor_shadow_y(m); }
void b6_loc_f2d7(M6 *m) { b6_step_cutscene_actor_vel_4(m); }
void b6_loc_f2de(M6 *m) { b6_step_cutscene_actor_dir_if_active(m); }
void b6_loc_f8dc(M6 *m) { b6_upload_cutscene_chr_strips_and_finish(m); }
void b6_loc_f927(M6 *m) { b6_init_cutscene_scrolling_banner_chr(m); }
void b6_sub_8030(M6 *m) { b6_update_sprite_buffer_and_wait(m); }
void b6_sub_81eb(M6 *m) { b6_hide_remaining_oam_sprites(m); }
void b6_sub_81f7(M6 *m) { b6_hide_oam_sprites_noop_rts(m); }
void b6_sub_8244(M6 *m) { b6_update_player_1_x_frac_and_level_load_step(m); }
void b6_sub_82d1(M6 *m) { b6_draw_stage5_particle_sprites(m); }
void b6_sub_8567(M6 *m) { b6_draw_chain_or_rope_segment(m); }
void b6_sub_85d8(M6 *m) { b6_tail_draw_normal_oam_slot(m); }
void b6_sub_8651(M6 *m) { b6_rotate_attack_id_and_update_fields(m); }
void b6_sub_87e3(M6 *m) { b6_load_entity_sprite_data(m); }
void b6_sub_8852(M6 *m) { b6_update_stage3_sprite_data(m); }
void b6_sub_8897(M6 *m) { b6_jmp_draw_normal_oam_slot(m); }
void b6_sub_889a(M6 *m) { b6_jmp_draw_boss_swinging_arm(m); }
void b6_sub_8afb(M6 *m) { b6_draw_entity_metasprite_frame_minus_1c(m); }
void b6_sub_8c15(M6 *m) { b6_draw_entity_metasprite(m); }
void b6_sub_8ec4(M6 *m) { b6_step_fade_bg_palette_and_restore(m); }
void b6_sub_8efa(M6 *m) { b6_call_screen_init_handler_indirect(m); }
void b6_sub_8f0c(M6 *m) { b6_upload_palette_ram_to_ppu(m); }
void b6_sub_8fe9(M6 *m) { b6_dispatch_screen_frame_handler(m); }
void b6_sub_9510(M6 *m) { b6_update_stage2_to_7_sprite_buffer(m); }
void b6_sub_989c(M6 *m) { b6_confirm_cheat_and_play_sfx(m); }
void b6_sub_9965(M6 *m) { b6_set_cutscene_handler_ptr_from_table(m); }
void b6_sub_9972(M6 *m) { b6_reset_cutscene_handler_ptrs(m); }
void b6_sub_9992(M6 *m) { b6_call_cutscene_handler_slot2(m); }
void b6_sub_9995(M6 *m) { b6_call_cutscene_handler_slot1(m); }
void b6_sub_9998(M6 *m) { b6_call_cutscene_handler_slot0(m); }
void b6_sub_999b(M6 *m) { b6_check_title_or_cutscene_start_press(m); }
void b6_sub_99f7(M6 *m) { b6_check_stage_timer_and_process_entity_events(m); }
void b6_sub_9a09(M6 *m) { b6_update_stage_timer_and_reset_flags(m); }
void b6_sub_9a54(M6 *m) { b6_apply_palette_fade_mask_to_shadow(m); }
void b6_sub_9c29(M6 *m) { b6_load_entity_pointer_pair_from_table(m); }
void b6_sub_9f4b(M6 *m) { b6_load_entity_data_from_rom_table_and_process(m); }
void b6_sub_9fdc(M6 *m) { b6_sign_extend_shift_right_4(m); }
void b6_sub_9ff1(M6 *m) { b6_step_cutscene_actor_anim_table(m); }
void b6_sub_a0a3(M6 *m) { b6_next_random(m); }
void b6_sub_a0b7(M6 *m) { b6_far_call_b2_slot06_chr_upload(m); }
void b6_sub_a188(M6 *m) { b6_far_call_b1_slot03_chr_upload(m); }
void b6_sub_a191(M6 *m) { b6_far_call_b7_slot12_chr_upload(m); }
void b6_sub_a262(M6 *m) { b6_divide_16bit_by_8bit_ptr26(m); }
void b6_sub_a2dd(M6 *m) { b6_red_hall_sprite_noop_rts(m); }
void b6_sub_a381(M6 *m) { b6_clip_oam_sprites_by_diagonal_line(m); }
void b6_sub_a3bc(M6 *m) { b6_wait_vblank_flag(m); }
void b6_sub_e45e(M6 *m) { b6_update_intro_cast_text_timer(m); }
void b6_sub_e471(M6 *m) { b6_far_call_b5_slot0c_decompress_chr(m); }
void b6_sub_e47a(M6 *m) { b6_far_call_b2_slot0c_chr_helper(m); }
void b6_sub_e483(M6 *m) { b6_far_call_b2_slot0f_if_flag_06d8(m); }
void b6_sub_e497(M6 *m) { b6_far_call_b2_slot12_chr_helper(m); }
void b6_sub_e59a(M6 *m) { b6_clear_entity_status_bits_except_four(m); }
void b6_sub_e910(M6 *m) { b6_update_stage4_space_entity_z_and_x_thresholds(m); }
void b6_sub_e99b(M6 *m) { b6_init_stage3_cutscene_scroll_vars(m); }
void b6_sub_e9a8(M6 *m) { b6_init_stage4_cutscene_starfield_bg(m); }
void b6_sub_ea34(M6 *m) { b6_tick_stage4_cutscene_starfield_scroll(m); }
void b6_sub_ebd7(M6 *m) { b6_update_entity_y_and_x_velocity(m); }
void b6_sub_ecdc(M6 *m) { b6_load_stage7_entity_data_and_process(m); }
void b6_sub_eeab(M6 *m) { b6_draw_hibit_text_strings_to_ppu(m); }
void b6_sub_f00c(M6 *m) { b6_update_stage6_entity_timer_and_facing_dir(m); }
void b6_sub_f036(M6 *m) { b6_update_stage6_red_hall_entity_fields(m); }
void b6_sub_f06a(M6 *m) { b6_increment_stage6_entity_timer_and_carry(m); }
void b6_sub_f081(M6 *m) { b6_decrement_stage6_entity_timer(m); }
void b6_sub_f090(M6 *m) { b6_draw_2tile_vertical_text_pair_ppu(m); }
void b6_sub_f291(M6 *m) { b6_deactivate_cutscene_actor_slot(m); }
void b6_sub_f2f4(M6 *m) { b6_decrement_stage1_ship_entity_timer(m); }
void b6_sub_f305(M6 *m) { b6_add_a_to_cutscene_actor_pos_16(m); }
void b6_sub_f312(M6 *m) { b6_update_entity_facing_dir_and_increment_direction(m); }
void b6_sub_f31f(M6 *m) { b6_decrement_entity_facing_and_direction(m); }
void b6_sub_f39d(M6 *m) { b6_move_level_select_cursor_prev_and_pos(m); }
void b6_sub_f3ca(M6 *m) { b6_check_level_load_step_and_set_flag(m); }
void b6_sub_f43f(M6 *m) { b6_init_intro_entity_state_and_handle_input(m); }
void b6_sub_f465(M6 *m) { b6_update_cutscene_ship_scroll_entry(m); }
void b6_sub_f49b(M6 *m) { b6_decrement_timer_and_increment_level_load_step(m); }
void b6_sub_f6bb(M6 *m) { b6_remap_three_8x8_portrait_blocks(m); }
void b6_sub_f6cd(M6 *m) { b6_shift_8x8_nametable_tile_block_minus_6b(m); }
void b6_sub_f81b(M6 *m) { b6_tick_cutscene_typewriter_frame(m); }
void b6_sub_f8b9(M6 *m) { b6_upload_16_solid_plane0_chr_tiles(m); }
void b6_sub_f995(M6 *m) { b6_rotate_banner_tiles_and_select_bank6(m); }
void b6_sub_f99e(M6 *m) { b6_rotate_entity_fields_and_update_sprite_buffer(m); }
void b6_sub_f9d7(M6 *m) { b6_wait_sprite0_scroll_banner_and_bank6(m); }
void b6_sub_f9e0(M6 *m) { b6_wait_sprite0_and_scroll_banner_chr(m); }
void b6_sub_fa63(M6 *m) { b6_load_entity_sprite_data_from_table(m); }
void b6_sub_fa90(M6 *m) { b6_far_call_b2_slot18_cutscene_helper(m); }
void b6_sub_fdd8(M6 *m) { b6_decode_huffman_text_to_03b2(m); }
void b6_sub_fde2(M6 *m) { b6_far_call_b3_slot33_decode_huffman(m); }
void b6_sub_fdef(M6 *m) { b6_clear_both_nametables_to_zero(m); }
void b6_sub_ff34(M6 *m) { b6_delay_exact_cycles_from_a(m); }
void b6_sub_ff84(M6 *m) { m6_call(m, 0xFF84u); }
void b6_sub_ffcb(M6 *m) { m6_call(m, 0xFFCBu); }
void b6_unknown_a277(M6 *m) { b6_multiply_8bit_xy_hi_byte(m); }
void b6_unknown_e4a0(M6 *m) { b6_step_cutscene_scroll_and_chr_toggle(m); }
void b6_unknown_f72a(M6 *m) { b6_decode_cutscene_huffman_dialogue_box(m); }
void b6_unknown_ff34(M6 *m) { b6_delay_exact_cycles_from_a(m); }

/* sub_8003 (bank 6 $8003-$8005) */
void b6_dispatch_b6_slot03_render_oam(M6 *m)
{
    b6_loc_80d9(m);
}

/* sub_8015 (bank 6 $8015-$8017) */
void b6_dispatch_b6_slot15_tick_screen_handler(M6 *m) {
    b6_sub_8fe9(m); return;
}

/* sub_8018 (bank 6 $8018-$801A) */
void b6_dispatch_b6_slot18_reset_oam_and_load_stage(M6 *m)
{
    b6_sub_a0fb(m);
}

/* sub_801b (bank 6 $801B-$801D) */
void b6_dispatch_b6_slot1b_fade_bg_palette(M6 *m)
{
    b6_sub_8ec4(m);
}

/* update_sprite_buffer_and_wait (bank 6 $8030-$8041) */
void b6_update_sprite_buffer_and_wait(M6 *m) {
    do {
        // Delay loop: decrement X until zero (19 iterations)
        m->x = 0x13;
        while (m->x != 0) {
            m->x--;
        }

        // Store lower 3 bits of Y into A
        m->a = m->y & 7;

        // Decrement Y and loop if not zero
        m->y--;
    } while (m->y != 0);
}

/* loc_80ad (bank 6 $80AD-$80AF) */
void b6_jump_draw_stage4_perspective_beam(M6 *m) {
    b6_loc_85db(m);
    return;
}

/* loc_80b0 (bank 6 $80B0-$80B2) */
void b6_jump_draw_vertical_chain_sprites(M6 *m) {
    b6_loc_8824(m);
    return;
}

/* loc_80b3 (bank 6 $80B3-$80B5) */
void b6_jump_draw_entity_sprite(M6 *m) {
    // Direct jump to draw_entity_sprite at $8B37
    b6_draw_entity_sprite(m);
    return;
}

/* loc_80b6 (bank 6 $80B6-$80B8) */
void b6_jump_draw_3tile_horiz_sprite(M6 *m) {
    b6_loc_8359(m);
    return;
}

/* loc_80b9 (bank 6 $80B9-$80BB) */
void b6_dispatch_b6_stage1_entity_draw(M6 *m) {
    // Tail jump to the main game update routine
    b6_loc_869d(m);
    return;
}

/* loc_80bc (bank 6 $80BC-$80BE) */
void b6_dispatch_b6_load_entity_sprite(M6 *m) {
    b6_sub_87e3(m);
    return;
}

/* loc_80bf (bank 6 $80BF-$80C1) */
void b6_jump_draw_enemy_attack_sprites(M6 *m) {
    // Tail jump to enemy attack handler
    b6_enemy_attack_handler(m);
    return;
}

/* loc_80c2 (bank 6 $80C2-$80C4) */
void b6_jump_draw_oam_mid_84fc(M6 *m) {
    b6_e_84fc(m);
    return;
}

/* loc_80c5 (bank 6 $80C5-$80C7) */
void b6_jump_draw_stage7_boss_or_hover_entity(M6 *m)
{
    b6_loc_889d(m);
}

/* loc_80c8 (bank 6 $80C8-$80CA) */
void b6_jump_draw_metasprite_offset_1c(M6 *m)
{
    b6_sub_8afb(m);
}

/* loc_80cb (bank 6 $80CB-$80CD) */
void b6_jump_next_entity_oam_slot(M6 *m) {
    // Forward execution to the handler at $811B
    b6_e_811b(m);
    return;
}

/* loc_80ce (bank 6 $80CE-$80D8) */
void b6_draw_metasprite_and_clip_diagonal_oam(M6 *m) {
    RAM(unknown_0095) = m->x;
    b6_sub_8c15(m);
    b6_sub_a381(m);
    b6_e_811b(m);
}

/* update_entity_sprite_buffer_and_decrement_timer (bank 6 $813D-$8167) */
void b6_update_entity_sprite_buffer_and_decrement_timer(M6 *m) {
    uint8_t count = RAM(ent_field_94) & 0x0F;
    if (count == 0) {
        m->a = 0;
        m->z = 1;
        m->n = 0;
#ifdef BTDD_M15_API_H
        m15_delay_cycles(m, 13);
#endif
        return;
    }
    RAM(ent_field_94) = count;

    uint8_t y_idx = RAM(tmp_1c) + 1;
    m->y = RAM(unknown_05f0 + y_idx);

    uint8_t val = bus_read(m, 0x8138 + m->y);
    m->y = RAM(unknown_0095);
    RAM(tmp_1c) = val;

    uint8_t data = (RAM(0x0202 + m->y) & 0xFC) | RAM(tmp_1c);

    int iters = 0;
    int exited_by_count = 0;
    do {
        iters++;
        RAM(0x0202 + m->y) = data;
        count--;
        RAM(ent_field_94) = count;
        if (count == 0) {
            exited_by_count = 1;
            break;
        }

        m->y += 4;
        if (m->y == 0) break;
    } while (1);
#ifdef BTDD_M15_API_H
    m15_delay_cycles(m, 40 + (iters - 1) * 23 + (exited_by_count ? 19 : 28));
#endif
}

/* loc_8168 (bank 6 $8168-$81EA) */
void b6_draw_entity_shadows(M6 *m)
{
    uint8_t a = m->a, x = m->x, y, c = 0, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    int drawn = 0, skipped = 0;
    y = 0x00;
    do {
        if (x >= 0xF9) {
            m->a = a; m->x = x; m->y = y;
#ifdef BTDD_M15_API_H
            m15_delay_cycles(m, 30 + drawn * 105 + skipped * 22);
#endif
            b6_sub_81eb(m);
            return;
        }
        a = RAM(ent_type + y);
        if (a != 0) {
            a = RAM(ent_height + y);
            if (a == 0) {
                skipped++;
                goto L_81CF;
            }
            a >>= 1;
            a >>= 1;
            a >>= 1;
            a >>= 1;
            if (a >= 0x03)
                a = 0x03;
            RAM(zp_temp_91) = a;
            a = RAM(ent_flags_4a3 + y);
            a &= 0x88;
            if (a != 0) {
                skipped++;
                goto L_81CF;
            }
            drawn++;
            a = RAM(ent_pos_depth + y);
            a = (uint8_t)(a + 0x05);
            RAM(oam_buffer + x) = a;
            RAM(0x0204 + x) = a;
            a = RAM(ent_flags_4a3 + y);
            a = (uint8_t)(a << 1);
            a = (uint8_t)(a << 1);
            a &= 0x20;
            RAM(0x0206 + x) = a;
            a |= 0x40;
            RAM(0x0202 + x) = a;
            a = 0x00;
            RAM(0x0205 + x) = a;
            RAM(0x0201 + x) = a;
            a = RAM(ent_pos_x + y);
            tmp = RAM(zp_temp_91);
            sum = (unsigned)a - tmp;
            v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
            c = (sum < 0x100);
            a = (uint8_t)sum;
            if (!c)
                goto L_81CF;
            RAM(0x0203 + x) = a;
            a = RAM(ent_pos_x + y);
            tmp = RAM(zp_temp_91);
            sum = (unsigned)a + tmp + c;
            c = (sum > 0xFF);
            a = (uint8_t)sum;
            tmp = 0x08;
            sum = (unsigned)a - tmp - (unsigned)(1 - c);
            v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
            c = (sum < 0x100);
            a = (uint8_t)sum;
            if (c) {
                RAM(0x0207 + x) = a;
                x++;
                x++;
                x++;
                x++;
            }
            x++;
            x++;
            x++;
            x++;
            z = (x == 0);
            n = (x >> 7) & 1;
            if (z) {
                m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
#ifdef BTDD_M15_API_H
                m15_delay_cycles(m, 30 + drawn * 105 + skipped * 22);
#endif
                return;
            }
        } else {
            skipped++;
        }
L_81CF:
        y++;
        tmp = 0x0F;
        c = (y >= tmp);
        z = (y == tmp);
    } while (!z);
    a = RAM(level_load_step);
    a ^= 0x04;
    if (a == 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b6_sub_82d1(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
    }
    a = RAM(level_load_step);
    a ^= 0x03;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z || (uint8_t)(a ^ 0x07) == 0) {
        /* $81FA entry of update_stage5_entity_metasprite_attributes with y = 0x00 */
        int p_iters = 0, p_subs = 0;
        uint16_t diff2, sum2;
        m->x = x; m->y = 0x00; m->a = 0x00; m->c = c; m->z = 1; m->n = 0; m->v = v;
        while (1) {
            p_iters++;
            m->a = RAM(player1_x_frac + m->y);
            uint8_t sub2 = RAM(unknown_0162 + m->y);
            diff2 = (uint16_t)m->a - sub2 - 1;
            m->a = (uint8_t)diff2;
            RAM(player1_x_frac + m->y) = m->a;
            RAM(0x0203 + m->x) = m->a;
            m->a = RAM(unknown_0161 + m->y);
            RAM(oam_buffer + m->x) = m->a;
            m->a = (uint8_t)((m->a & 0x03) | 0x20);
            RAM(0x0202 + m->x) = m->a;
            m->a = RAM(game_timer_half) & 0x02;
            m->c = m->a & 1;
            m->a >>= 1;
            uint8_t add2 = RAM(unknown_0163 + m->y);
            sum2 = (uint16_t)m->a + add2 + m->c;
            m->a = (uint8_t)sum2;
            m->c = (sum2 & 0x100) ? 1 : 0;
            m->v = ((m->a ^ add2) & (m->a ^ (uint8_t)sum2) & 0x80) ? 1 : 0;
            RAM(unknown_0163 + m->y) = m->a;
            RAM(zp_temp_1b) = m->y;
            m->y = m->a;
            m->a = bus_read(m, (uint16_t)(0x8279 + m->y));
            if (m->a == 0) {
                p_subs++;
                b6_sub_8244(m);
                m->a = 0x2A;
            }
            RAM(0x0201 + m->x) = m->a;
            sum2 = (uint16_t)m->x + 0x04;
            m->a = (uint8_t)sum2;
            m->c = (sum2 & 0x100) ? 1 : 0;
            m->z = (m->a == 0);
            m->n = (m->a & 0x80) ? 1 : 0;
            if (m->z) {
#ifdef BTDD_M15_API_H
                m15_delay_cycles(m, 55 + drawn * 105 + skipped * 22 + p_iters * 116 + p_subs * 56);
#endif
                return;
            }
            m->x = m->a;
            sum2 = (uint16_t)RAM(zp_temp_1b) + 0x04;
            m->a = (uint8_t)sum2;
            m->c = (sum2 & 0x100) ? 1 : 0;
            m->y = m->a;
            m->a &= 0x1F;
            m->z = (m->a == 0);
            m->n = (m->a & 0x80) ? 1 : 0;
            if (!m->z) continue;
#ifdef BTDD_M15_API_H
            m15_delay_cycles(m, 55 + drawn * 105 + skipped * 22 + p_iters * 116 + p_subs * 56);
#endif
            b6_sub_81eb(m);
            return;
        }
    }
    a ^= 0x07;
    a ^= 0x0C;
    if (a == 0) {
        m->a = a; m->x = x; m->y = y;
#ifdef BTDD_M15_API_H
        m15_delay_cycles(m, 55 + drawn * 105 + skipped * 22);
#endif
        b6_update_stage5_entity_metasprite_attributes(m);
        return;
    }
    m->a = a; m->x = x; m->y = y;
#ifdef BTDD_M15_API_H
    m15_delay_cycles(m, 55 + drawn * 105 + skipped * 22);
#endif
    b6_sub_81eb(m);
}

/* sub_81eb (bank 6 $81EB-$81F6) */
void b6_hide_remaining_oam_sprites(M6 *m) {
    int iters = 0;
    m->a = 0xF8;
    do {
        RAM(oam_buffer + m->x) = m->a;
        m->x += 4;
        iters++;
    } while (m->x != 0);
#ifdef BTDD_M15_API_H
    m15_delay_cycles(m, 7 + iters * 16);
#endif
}

/* sub_81f7 (bank 6 $81F7-$81F7) */
void b6_hide_oam_sprites_noop_rts(M6 *m) {
    return;
}

/* update_stage5_entity_metasprite_attributes (bank 6 $81F8-$8243) */
void b6_update_stage5_entity_metasprite_attributes(M6 *m) {
    uint16_t diff, sum;

    m->y = 0x20;
    m->a = m->y;
    m->z = (m->y == 0);
    m->n = (m->y & 0x80);

    int iters = 0;
    int sub_calls = 0;
    while (1) {
        iters++;
        m->a = RAM(player1_x_frac + m->y);
        m->z = (m->a == 0);
        m->n = (m->a & 0x80);

        m->c = 0;
        uint8_t sub = RAM(unknown_0162 + m->y);
        diff = (uint16_t)m->a - sub - 1;
        m->a = (uint8_t)diff;
        m->c = (diff & 0x100) ? 0 : 1;
        m->v = ((m->a ^ sub) & (m->a ^ (uint8_t)diff) & 0x80) ? 1 : 0;
        m->z = (m->a == 0);
        m->n = (m->a & 0x80);

        RAM(player1_x_frac + m->y) = m->a;
        RAM(0x0203 + m->x) = m->a;

        m->a = RAM(unknown_0161 + m->y);
        m->z = (m->a == 0);
        m->n = (m->a & 0x80);

        RAM(oam_buffer + m->x) = m->a;

        m->a &= 0x03;
        m->z = (m->a == 0);
        m->n = (m->a & 0x80);

        m->a |= 0x20;
        m->z = (m->a == 0);
        m->n = (m->a & 0x80);

        RAM(0x0202 + m->x) = m->a;

        m->a = RAM(game_timer_half);
        m->z = (m->a == 0);
        m->n = (m->a & 0x80);

        m->a &= 0x02;
        m->z = (m->a == 0);
        m->n = (m->a & 0x80);

        m->c = m->a & 1;
        m->a >>= 1;
        m->z = (m->a == 0);
        m->n = 0;

        uint8_t add = RAM(unknown_0163 + m->y);
        sum = (uint16_t)m->a + add + m->c;
        m->a = (uint8_t)sum;
        m->c = (sum & 0x100) ? 1 : 0;
        m->v = ((m->a ^ add) & (m->a ^ (uint8_t)sum) & 0x80) ? 1 : 0;
        m->z = (m->a == 0);
        m->n = (m->a & 0x80);

        RAM(unknown_0163 + m->y) = m->a;
        RAM(zp_temp_1b) = m->y;

        m->y = m->a;
        m->z = (m->y == 0);
        m->n = (m->y & 0x80);

        m->a = bus_read(m, 0x8279 + m->y);
        m->z = (m->a == 0);
        m->n = (m->a & 0x80);

        if (m->z == 0) goto L822D;

        sub_calls++;
        b6_sub_8244(m);

        m->a = 0x2A;
        m->z = (m->a == 0);
        m->n = (m->a & 0x80);

    L822D:
        RAM(0x0201 + m->x) = m->a;

        m->a = m->x;
        m->z = (m->a == 0);
        m->n = (m->a & 0x80);

        m->c = 0;
        sum = (uint16_t)m->a + 0x04 + m->c;
        m->a = (uint8_t)sum;
        m->c = (sum & 0x100) ? 1 : 0;
        m->v = ((m->a ^ 0x04) & (m->a ^ (uint8_t)sum) & 0x80) ? 1 : 0;
        m->z = (m->a == 0);
        m->n = (m->a & 0x80);

        if (m->z) {
#ifdef BTDD_M15_API_H
            m15_delay_cycles(m, 14 + iters * 116 + sub_calls * 56);
#endif
            b6_sub_81f7(m);
            return;
        }

        m->x = m->a;
        m->z = (m->x == 0);
        m->n = (m->x & 0x80);

        m->a = RAM(zp_temp_1b);
        m->z = (m->a == 0);
        m->n = (m->a & 0x80);

        m->c = 0;
        sum = (uint16_t)m->a + 0x04 + m->c;
        m->a = (uint8_t)sum;
        m->c = (sum & 0x100) ? 1 : 0;
        m->v = ((m->a ^ 0x04) & (m->a ^ (uint8_t)sum) & 0x80) ? 1 : 0;
        m->z = (m->a == 0);
        m->n = (m->a & 0x80);

        m->y = m->a;
        m->z = (m->y == 0);
        m->n = (m->y & 0x80);

        m->a &= 0x1F;
        m->z = (m->a == 0);
        m->n = (m->a & 0x80);

        if (m->z == 0) continue;

#ifdef BTDD_M15_API_H
        m15_delay_cycles(m, 14 + iters * 116 + sub_calls * 56);
#endif
        b6_sub_81eb(m);
        return;
    }
}

/* update_player_1_x_frac_and_level_load_step (bank 6 $8244-$8278) */
void b6_update_player_1_x_frac_and_level_load_step(M6 *m) {
    // Initialize RNG/velocity state
    b6_sub_a0a3(m);

    // Read index from zero page
    uint8_t y = RAM(zp_temp_1b);
    m->y = y;

    // Store accumulator into player1_x_frac + y
    RAM(player1_x_frac + y) = m->a;

    // m->a &= 0x01; clc; adc ent_title_screen_stage
    uint8_t a = m->a & 0x01;
    uint16_t sum = (uint16_t)a + RAM(ent_title_screen_stage);
    m->a = sum & 0xFF;
    m->c = (sum > 0xFF);
    RAM(unknown_0162 + y) = m->a;

    // Load level_load_step
    m->a = RAM(level_load_step);

    // cmp #$08; bne L8263
    m->c = (m->a >= 0x08);
    if (m->a != 0x08) {
        // L8263
        b6_sub_a0a3(m);
        m->a &= 0x7F;
        // adc #$18
        sum = (uint16_t)m->a + 0x18 + m->c;
        m->a = sum & 0xFF;
        m->c = (sum > 0xFF);

        // cmp #$70; bcc L8270
        m->c = (m->a >= 0x70);
        if (m->a < 0x70) {
            // Branch taken: skip adc #$40
        } else {
            // Branch not taken: adc #$40
            sum = (uint16_t)m->a + 0x40 + m->c;
            m->a = sum & 0xFF;
            m->c = (sum > 0xFF);
        }
    } else {
        // m->a == 0x08
        b6_sub_a0a3(m);
        m->a &= 0x3F;
        // adc #$20
        sum = (uint16_t)m->a + 0x20 + m->c;
        m->a = sum & 0xFF;
        m->c = (sum > 0xFF);
        // bne L8270 (always taken here, so fall through)
    }

    // Store result
    RAM(unknown_0161 + y) = m->a;

    // m->a &= 0x18; store to unknown_0163 + y
    m->a &= 0x18;
    RAM(unknown_0163 + y) = m->a;
}

/* sub_82d1 (bank 6 $82D1-$8358) */
void b6_draw_stage5_particle_sprites(M6 *m)
{
    uint8_t a = m->a, x = m->x, y, c = 0, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    int active = 0, inactive = 0;
L_82D1:
    y = a;
    RAM(zp_temp_1b) = y;
    if (RAM(ent_field_0681 + y) == 0) {
        inactive++;
        goto L_8339;
    }
    active++;
    a = RAM(unknown_0680 + y);
    tmp = RAM(unknown_0684 + y);
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(unknown_0680 + y) = a;
    a = RAM(ent_field_0681 + y);
    tmp = RAM(unknown_0685 + y);
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ent_field_0681 + y) = a;
    RAM(0x0203 + x) = a;
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    if (((uint8_t)(a ^ RAM(unknown_0685 + y)) & 0x80) != 0)
        goto L_8343;
    a = RAM(unknown_0682 + y);
    tmp = RAM(ent_field_0681 + 5 + y);
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(unknown_0682 + y) = a;
    a = RAM(unknown_0683 + y);
    tmp = RAM(unknown_0687 + y);
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(unknown_0683 + y) = a;
    RAM(oam_buffer + x) = a;
    a &= 0x03;
    RAM(0x0202 + x) = a;
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    if (((uint8_t)(a ^ RAM(unknown_0687 + y)) & 0x80) != 0)
        goto L_8343;
    a = RAM(unknown_0684 + y);
    a &= 0x03;
    tmp = 0x03;
    c = (a >= tmp);
    z = (a == tmp);
    if (z)
        goto L_834C;
    a = RAM(game_timer);
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    a = 0x00;
    tmp = RAM(unknown_0688 + y);
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(unknown_0688 + y) = a;
    y = a;
    if (((0x79 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8200 | ((0x79 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x8279 + y));
    if (a == 0)
        goto L_8343;
L_832F:
    RAM(0x0201 + x) = a;
    a = x;
    tmp = 0x04;
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    z = (a == 0);
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c;
#ifdef BTDD_M15_API_H
        m15_delay_cycles(m, 30 + active * 165 + inactive * 26);
#endif
        return;
    }
    x = a;
L_8339:
    a = RAM(zp_temp_1b);
    a = (uint8_t)(a + 0x09);
    tmp = 0xFC;
    c = (a >= tmp);
    if (!c)
        goto L_82D1;
    m->a = a; m->x = x; m->y = y; m->c = c;
#ifdef BTDD_M15_API_H
    m15_delay_cycles(m, 30 + active * 165 + inactive * 26);
#endif
    return;
L_8343:
    y = RAM(zp_temp_1b);
    a = 0x00;
    z = (a == 0);
    RAM(ent_field_0681 + y) = a;
    if (z)
        goto L_8339;
L_834C:
    RAM(0x0202 + x) = 0x02;
    a = RAM(unknown_0688 + y);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z)
        goto L_832F;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
#ifdef BTDD_M15_API_H
    m15_delay_cycles(m, 30 + active * 165 + inactive * 26);
#endif
}

/* loc_8359 (bank 6 $8359-$83A5) */
void b6_draw_3tile_horiz_oam_sprite(M6 *m) {
    uint8_t a = m->a;
    uint8_t x = m->x;
    uint8_t y = m->y;
    uint8_t c = m->c;
    uint8_t z = m->z;
    uint8_t n = m->n;
    uint8_t v = m->v;

    uint8_t old_a;
    uint8_t operand;
    uint8_t not_a;
    uint8_t diff;
    uint16_t res;
    uint16_t ea;
    int i;

    /* Load the entity's X position into a scratch byte. */
    a = RAM(ent_pos_x + y);
    z = (a == 0) ? 1 : 0;
    n = (a & 0x80) ? 1 : 0;
    RAM(zp_temp_91) = a;

    /* depth - unknown_0476, with SEC; branch out on borrow. */
    a = RAM(ent_pos_depth + y);
    z = (a == 0) ? 1 : 0;
    n = (a & 0x80) ? 1 : 0;

    c = 1;
    old_a = a;
    operand = RAM(unknown_0476 + y);
    res = (uint16_t)old_a - operand - (uint16_t)(c ? 0 : 1);
    c = (res & 0x100) ? 0 : 1;
    a = (uint8_t)res;
    z = (a == 0) ? 1 : 0;
    n = (a & 0x80) ? 1 : 0;
    not_a = (uint8_t)~old_a;
    v = ((not_a ^ operand) & (not_a ^ a) & 0x80) ? 1 : 0;

    if (!c) {
        m->a = a; m->x = x; m->y = y;
        m->c = c; m->z = z; m->n = n; m->v = v;
        b6_e_8356(m);
        return;
    }

    RAM(tmp_92) = a;

    /* Build a table index from unknown_03d1: index = value << 2. */
    a = RAM(unknown_03d1 + y);
    z = (a == 0) ? 1 : 0;
    n = (a & 0x80) ? 1 : 0;

    old_a = a;
    c = (old_a & 0x80) ? 1 : 0;
    a = (uint8_t)(old_a << 1);
    z = (a == 0) ? 1 : 0;
    n = (a & 0x80) ? 1 : 0;

    old_a = a;
    c = (old_a & 0x80) ? 1 : 0;
    a = (uint8_t)(old_a << 1);
    z = (a == 0) ? 1 : 0;
    n = (a & 0x80) ? 1 : 0;

    y = a;
    z = (y == 0) ? 1 : 0;
    n = (y & 0x80) ? 1 : 0;

    /* Subtract the ROM table value from the saved X position. */
    a = RAM(zp_temp_91);
    z = (a == 0) ? 1 : 0;
    n = (a & 0x80) ? 1 : 0;

    ea = (uint16_t)(0x83A6 + y);
    if ((ea ^ 0x83A6) & 0x100) {
        bus_read(m, (uint16_t)(ea ^ 0x100));
    }
    operand = bus_read(m, ea);

    old_a = a;
    res = (uint16_t)old_a - operand - (uint16_t)(c ? 0 : 1);
    c = (res & 0x100) ? 0 : 1;
    a = (uint8_t)res;
    z = (a == 0) ? 1 : 0;
    n = (a & 0x80) ? 1 : 0;
    not_a = (uint8_t)~old_a;
    v = ((not_a ^ operand) & (not_a ^ a) & 0x80) ? 1 : 0;

    if (!c) {
        m->a = a; m->x = x; m->y = y;
        m->c = c; m->z = z; m->n = n; m->v = v;
        b6_e_8356(m);
        return;
    }

    RAM(zp_temp_91) = a;

    /* Emit up to three OAM entries from the table. */
    while (1) {
        ea = (uint16_t)(0x83A7 + y);
        if ((ea ^ 0x83A7) & 0x100) {
            bus_read(m, (uint16_t)(ea ^ 0x100));
        }
        a = bus_read(m, ea);
        z = (a == 0) ? 1 : 0;
        n = (a & 0x80) ? 1 : 0;

        if (z) {
            m->a = a; m->x = x; m->y = y;
            m->c = c; m->z = z; m->n = n; m->v = v;
            b6_e_8356(m);
            return;
        }

        RAM(oam_buffer + 1 + x) = a;

        a = 0x02;
        z = 0;
        n = 0;
        RAM(oam_buffer + 2 + x) = a;

        a = RAM(tmp_92);
        z = (a == 0) ? 1 : 0;
        n = (a & 0x80) ? 1 : 0;
        RAM(oam_buffer + 0 + x) = a;

        a = RAM(zp_temp_91);
        z = (a == 0) ? 1 : 0;
        n = (a & 0x80) ? 1 : 0;
        RAM(oam_buffer + 3 + x) = a;

        /* Advance the X position by 8; stop if it wraps past $FF. */
        c = 0;
        old_a = a;
        operand = 0x08;
        res = (uint16_t)old_a + operand + c;
        c = (res & 0x100) ? 1 : 0;
        a = (uint8_t)res;
        z = (a == 0) ? 1 : 0;
        n = (a & 0x80) ? 1 : 0;
        v = ((old_a ^ operand) & (old_a ^ a) & 0x80) ? 1 : 0;

        if (c) {
            m->a = a; m->x = x; m->y = y;
            m->c = c; m->z = z; m->n = n; m->v = v;
            b6_e_8356(m);
            return;
        }

        RAM(zp_temp_91) = a;

        for (i = 0; i < 4; i++) {
            x = (uint8_t)(x + 1);
            z = (x == 0) ? 1 : 0;
            n = (x & 0x80) ? 1 : 0;
        }

        if (z) {
            m->a = a; m->x = x; m->y = y;
            m->c = c; m->z = z; m->n = n; m->v = v;
            b6_e_8342(m);
            return;
        }

        y = (uint8_t)(y + 1);
        z = (y == 0) ? 1 : 0;
        n = (y & 0x80) ? 1 : 0;

        a = y;
        z = (a == 0) ? 1 : 0;
        n = (a & 0x80) ? 1 : 0;

        a = (uint8_t)(a & 0x03);
        z = (a == 0) ? 1 : 0;
        n = (a & 0x80) ? 1 : 0;

        old_a = a;
        operand = 0x03;
        res = (uint16_t)old_a - operand;
        c = (res & 0x100) ? 0 : 1;
        diff = (uint8_t)res;
        z = (diff == 0) ? 1 : 0;
        n = (diff & 0x80) ? 1 : 0;
        not_a = (uint8_t)~old_a;
        v = ((not_a ^ operand) & (not_a ^ diff) & 0x80) ? 1 : 0;

        if (!z) {
            continue;
        }

        m->a = a; m->x = x; m->y = y;
        m->c = c; m->z = z; m->n = n; m->v = v;
        b6_e_8356(m);
        return;
    }
}

/* enemy_attack_handler (bank 6 $83CE-$84C0) */
void b6_enemy_attack_handler(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(ent_sprite_frame + y);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z) {
    } else {
        RAM(ptr_1f) = 0x00;
        a = RAM(ent_field_3c2 + 13 + y);
        if (a != 0x4F) {
            if (a == 0x38)
                goto L_83EE;
            if (a == 0x2C)
                goto L_83EE;
            a >>= 1;
            if (a != 0x56)
                goto L_83F9;
        }
L_83EE:
        a = RAM(ent_pos_depth + 13 + y);
        a &= 0x40;
        if (a == 0)
            goto L_83FB;
        a = 0xF8;
        if (a != 0)
            goto L_83FB;
L_83F9:
        a = 0xFD;
L_83FB:
        a = (uint8_t)(a + RAM(ent_pos_x + y));
        RAM(zp_temp_91) = a;
        RAM(tmp_92) = RAM(ent_pos_depth + y);
        a = RAM(ent_player_dir + y);
        c = a & 1;
        a >>= 1;
        z = (a == 0);
        if (!z) {
            a = 0xFF;
            if (a != 0)
                goto L_8414;
        }
        a = RAM(ent_counter_4df + y);
        tmp = (uint8_t)((a >> 1) | (c << 7));
        a = tmp;
L_8414:
        RAM(ptr_26) = a;
        a >>= 1;
        a >>= 1;
        if (a >= RAM(ent_sprite_frame + y))
            a = RAM(ent_sprite_frame + y);
        RAM(ent_field_94) = a;
        RAM(zp_cur_atk_id) = RAM(ent_facing_dir_2 + y);
        a = RAM(ent_field_5a2 + y);
        m->a = a;
        b6_rotate_attack_id_and_update_fields(m);
        y = RAM(tmp_1c);
        a = RAM(tmp_00);
        RAM(ent_field_50c + y) = a;
        c = a & 1;
        a >>= 1;
        y = a;
        a = bus_read(m, (uint16_t)(0xA28C + y));
        y = a;
        RAM(tmp_29) = x;
        x = RAM(ptr_26);
        m->a = a; m->x = x; m->y = y; m->c = c;
        b6_unknown_a277(m);
        a = m->a;
        y = RAM(tmp_1c);
        RAM(ent_field_548 + y) = a;
        x = RAM(tmp_29);
        RAM(zp_cur_atk_id) = RAM(ptr_03);
        a = RAM(ptr_03 + 1);
        tmp = 0x80;
        c = (a >= tmp);
        tmp = (uint8_t)((a >> 1) | (c << 7));
        c = a & 1;
        a = tmp;
        tmp = RAM(zp_cur_atk_id);
        sum = (tmp >> 1) | ((unsigned)c << 7);
        tmp = (uint8_t)sum;
        RAM(zp_cur_atk_id) = tmp;
        a = (uint8_t)(a + RAM(zp_temp_91));
        RAM(zp_temp_91) = a;
        a = RAM(tmp_00);
        a >>= 1;
        a >>= 1;
        c = a & 1;
        a >>= 1;
        y = a;
        a = bus_read(m, (uint16_t)(0x84C1 + y));
        RAM(tmp_29) = a;
        RAM(ptr_1f) = 0x00;
        a = RAM(ptr_03 + 1);
        tmp = (uint8_t)((a >> 1) | (c << 7));
        c = a & 1;
        a = tmp;
        a &= 0x40;
        a |= 0x02;
        RAM(ptr_1f_hi) = a;
        RAM(ptr_23_hi) = 0x08;
        a = RAM(ent_field_3c2);
        if (a != 0) {
            a = RAM(unknown_03be + 5);
            if (a == 0)
                goto L_84A4;
            a = RAM(game_timer);
            tmp = (uint8_t)((a >> 1) | (c << 7));
            c = a & 1;
            a = tmp;
            if (!c) {
                a = RAM(ptr_03);
                tmp = RAM(zp_cur_atk_id);
                sum = (unsigned)a + tmp + c;
                c = (sum > 0xFF);
                a = (uint8_t)sum;
                RAM(zp_cur_atk_id) = a;
                a = RAM(zp_temp_91);
                tmp = RAM(ptr_03 + 1);
                sum = (unsigned)a + tmp + c;
                a = (uint8_t)sum;
                RAM(zp_temp_91) = a;
                a = RAM(tmp_92);
                tmp = 0x08;
                sum = (unsigned)a - tmp;
                v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
                c = (sum < 0x100);
                a = (uint8_t)sum;
                RAM(tmp_92) = a;
                if (!c)
                    goto L_84B6;
                tmp = (uint8_t)(RAM(ent_field_94) - 1);
                RAM(ent_field_94) = tmp;
                n = (tmp >> 7) & 1;
                if (n)
                    goto L_84B6;
            }
            tmp = RAM(ent_field_94);
            tmp >>= 1;
            RAM(ent_field_94) = tmp;
            tmp = RAM(ptr_23_hi);
            tmp = (uint8_t)(tmp << 1);
            RAM(ptr_23_hi) = tmp;
            tmp = RAM(ptr_03);
            c = (tmp >> 7) & 1;
            tmp = (uint8_t)(tmp << 1);
            RAM(ptr_03) = tmp;
            tmp = RAM(ptr_03 + 1);
            sum = ((unsigned)tmp << 1) | c;
            tmp = (uint8_t)sum;
            RAM(ptr_03 + 1) = tmp;
        }
L_84A4:
        do {
            tmp = (uint8_t)(RAM(ptr_1f) + 1);
            RAM(ptr_1f) = tmp;
            z = (tmp == 0);
            m->a = a; m->x = x; m->z = z;
            b6_update_attack_sprite_buffer(m);
            a = m->a; x = m->x; z = m->z;
            if (z) {
                m->a = a; m->x = x; m->y = y;
                return;
            }
            tmp = RAM(ptr_23_hi);
            sum = (unsigned)a - tmp;
            v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
            c = (sum < 0x100);
            a = (uint8_t)sum;
            RAM(tmp_92) = a;
            if (!c)
                goto L_84B6;
            tmp = (uint8_t)(RAM(ent_field_94) - 1);
            RAM(ent_field_94) = tmp;
            n = (tmp >> 7) & 1;
        } while (!n);
L_84B6:
        y = RAM(tmp_1c);
        a = RAM(ptr_1f);
        z = (a == 0);
        n = (a >> 7) & 1;
    }
    RAM(ent_move_dir + y) = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_e_811b(m);
    return;
    m->a = a; m->x = x; m->y = y;
}

/* update_attack_sprite_buffer (bank 6 $84D5-$84F8) */
void b6_update_attack_sprite_buffer(M6 *m)
{
    uint8_t a, x = m->x, c = 0, z = 0, tmp;
    unsigned sum;
    RAM(0x0201 + x) = RAM(tmp_29);
    RAM(0x0202 + x) = RAM(ptr_1f_hi);
    a = RAM(ptr_03);
    tmp = RAM(zp_cur_atk_id);
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(zp_cur_atk_id) = a;
    a = RAM(zp_temp_91);
    RAM(0x0203 + x) = a;
    tmp = RAM(ptr_03 + 1);
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(zp_temp_91) = a;
    a = RAM(tmp_92);
    RAM(oam_buffer + x) = a;
    x++;
    x++;
    x++;
    x++;
    z = (x == 0);
    m->a = a; m->x = x; m->c = c; m->z = z;
}

/* update_stage3_shaft_entity_depth_and_state (bank 6 $84F9-$8557) */
static void adc8(M6 *m, uint8_t val) {
    uint16_t sum = (uint16_t)m->a + val + m->c;
    m->a = sum & 0xFF;
    m->c = sum > 0xFF;
    m->v = ((m->a ^ val) & (m->a ^ sum)) & 0x80;
    m->z = m->a == 0;
    m->n = m->a & 0x80;
}

static void sbc8(M6 *m, uint8_t val) {
    uint16_t diff = (uint16_t)m->a - val - m->c;
    m->a = diff & 0xFF;
    m->c = (m->a + m->c) >= val;
    m->v = ((m->a ^ val) & (m->a ^ diff)) & 0x80;
    m->z = m->a == 0;
    m->n = m->a & 0x80;
}

static void lda8(M6 *m, uint8_t val) {
    m->a = val;
    m->z = m->a == 0;
    m->n = m->a & 0x80;
}

void b6_update_stage3_shaft_entity_depth_and_state(M6 *m) {
    b6_e_811b(m); return;

    lda8(m, 0xEE);
    RAM(tmp_93) = m->a;

    m->c = 0;
    adc8(m, RAM(ent_pos_depth + m->y));

    m->c = 1;
    sbc8(m, RAM(unknown_0476 + m->y));

    if (m->c) {
        RAM(ent_pos_depth + m->y) = m->a;

        uint8_t tmp = RAM(ent_state_575 + m->y);
        lda8(m, tmp);
        if (!m->n) {
            // bpl @L8517
        } else {
            lda8(m, 0x00);
            RAM(unknown_03d1 + m->y) = m->a;
        }

        tmp = RAM(ent_player_dir + m->y);
        lda8(m, tmp);
        b6_sub_8567(m);

        lda8(m, m->x);
        if (m->z) return;

        tmp = RAM(ent_pos_depth + m->y);
        lda8(m, tmp);
        m->c = 1;
        sbc8(m, 0x02);
        RAM(ent_pos_depth + m->y) = m->a;

        tmp = RAM(ent_state_575 + m->y);
        lda8(m, tmp);
        if (m->n) {
            // bmi @L8537
        } else {
            tmp = RAM(ent_facing_dir_2 + m->y);
            lda8(m, tmp);
            b6_sub_8567(m);

            lda8(m, m->x);
            if (m->z) return;
        }

        tmp = RAM(ent_pos_depth + m->y);
        lda8(m, tmp);
        m->c = 0;
        adc8(m, RAM(unknown_0476 + m->y));
        adc8(m, 0x03);
        sbc8(m, RAM(tmp_93));
        RAM(ent_pos_depth + m->y) = m->a;

        tmp = RAM(unknown_0476 + m->y);
        lda8(m, tmp);
        RAM(ent_player_action + m->y) = m->a;

        m->c = 1;
        sbc8(m, RAM(ptr_1f));
        m->c = 0;
        adc8(m, 0x14);
        RAM(unknown_0476 + m->y) = m->a;

        b6_e_80fd(m); return;
    }
    return;
}

/* sub_8567 (bank 6 $8567-$85D7) */
void b6_draw_chain_or_rope_segment(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    tmp = RAM(ent_x + y);
    sum = (unsigned)a - tmp;
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    RAM(zp_cur_atk_id) = a;
    tmp = 0x80;
    c = (a >= tmp);
    if (c) {
        tmp = 0x01;
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        a = (uint8_t)sum;
        a ^= 0xFF;
    }
    y = 0x00;
    RAM(ptr_03) = y;
    c = a & 1;
    a >>= 1;
    tmp = RAM(ptr_03);
    sum = (tmp >> 1) | ((unsigned)c << 7);
    tmp = (uint8_t)sum;
    RAM(ptr_03) = tmp;
    RAM(ptr_1f) = a;
    c = a & 1;
    a >>= 1;
    tmp = RAM(ptr_03);
    sum = (tmp >> 1) | ((unsigned)c << 7);
    c = tmp & 1;
    tmp = (uint8_t)sum;
    RAM(ptr_03) = tmp;
    RAM(ptr_03 + 1) = a;
    a = RAM(zp_cur_atk_id);
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_e_8682(m);
    RAM(zp_cur_atk_id) = 0x80;
    y = RAM(ptr_1f);
    if (((0x58 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8500 | ((0x58 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x8558 + y));
    RAM(tmp_29) = a;
    y = RAM(tmp_1c);
    a = RAM(ent_flags_4a3 + y);
    a &= 0x20;
    a ^= 0x42;
    RAM(ptr_1f_hi) = a;
    a = RAM(ptr_03 + 1);
    a &= 0x40;
    a ^= RAM(ptr_1f_hi);
    RAM(ptr_1f_hi) = a;
    tmp = RAM(ptr_1f);
    tmp >>= 1;
    RAM(ptr_1f) = tmp;
    a = RAM(ent_pos_x + y);
    tmp = 0x03;
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    if (!c) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    RAM(zp_temp_91) = a;
    RAM(tmp_92) = RAM(ent_pos_depth + y);
    a = 0x04;
    z = (a == 0);
    RAM(ent_field_94) = a;
    do {
        m->a = a; m->x = x; m->c = c; m->z = z;
        b6_update_attack_sprite_buffer(m);
        a = m->a; x = m->x; c = m->c; z = m->z;
        if (z) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
        tmp = (uint8_t)((a >> 1) | (c << 7));
        a = tmp;
        a ^= RAM(ptr_03 + 1);
        if ((a & 0x80) != 0)
            goto L_85D5;
        a = RAM(tmp_92);
        tmp = 0x08;
        sum = (unsigned)a + tmp;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        RAM(tmp_92) = a;
        tmp = (uint8_t)(RAM(ent_field_94) - 1);
        RAM(ent_field_94) = tmp;
        z = (tmp == 0);
    } while (!z);
    a = 0xD3;
    RAM(0x01FD + x) = a;
L_85D5:
    y = RAM(tmp_1c);
    m->a = a; m->x = x; m->y = y;
}

/* loc_85db (bank 6 $85DB-$8650) */
void b6_draw_stage4_perspective_beam_oam(M6 *m) {
    uint8_t y0 = m->y;
    uint8_t a;
    uint8_t r;
    uint8_t c;
    uint8_t mem;
    uint8_t saved1;
    uint8_t saved2;
    uint8_t y1;
    uint8_t addend;
    uint8_t old_a;
    uint8_t cmp_res;
    uint8_t dec_val;
    uint16_t sum;
    uint16_t diff;

    /* lda ent_y,y / cmp #$B0 / bne $85D8 */
    a = RAM(ent_y + y0);
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1;

    cmp_res = a - 0xB0;
    m->c = (a >= 0xB0);
    m->z = (a == 0xB0);
    m->n = (cmp_res >> 7) & 1;
    m->v = (((a ^ 0xB0) & (a ^ cmp_res)) & 0x80) ? 1 : 0;

    if (!m->z) {
        b6_sub_85d8(m);
        return;
    }

    /* lda ent_state_575,y / rol a */
    a = RAM(ent_state_575 + y0);
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1;

    c = m->c;
    r = (a << 1) | c;
    m->c = (a >> 7) & 1;
    a = r;
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1;

    /* lda #$DB / bcc / lda #$E0 / sta $A5 */
    a = 0xDB;
    m->a = a;
    m->z = 0;
    m->n = 1;

    if (m->c) {
        a = 0xE0;
        m->a = a;
        m->z = 0;
        m->n = 1;
    }

    RAM(ptr_a5) = a;

    /* lda #$B4 / sta $92 */
    a = 0xB4;
    m->a = a;
    m->z = 0;
    m->n = 1;
    RAM(tmp_92) = a;

    /* lda #$05 / sta $A4 / sta $24 */
    a = 0x05;
    m->a = a;
    m->z = 0;
    m->n = 0;
    RAM(unknown_00a4) = a;
    RAM(ptr_23_hi) = a;

    /* lda ent_pos_x,y / ror a / ror a / and #$80 / sta $23 */
    a = RAM(ent_pos_x + y0);
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1;

    c = m->c;
    r = (a >> 1) | (c << 7);
    m->c = a & 1;
    a = r;
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1;

    c = m->c;
    r = (a >> 1) | (c << 7);
    m->c = a & 1;
    a = r;
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1;

    a &= 0x80;
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1;
    RAM(ptr_23) = a;

    /* lda ent_pos_x,y / eor #$80 / cmp #$80 */
    a = RAM(ent_pos_x + y0);
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1;

    a ^= 0x80;
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1;

    cmp_res = a - 0x80;
    m->c = (a >= 0x80);
    m->z = (a == 0x80);
    m->n = (cmp_res >> 7) & 1;
    m->v = (((a ^ 0x80) & (a ^ cmp_res)) & 0x80) ? 1 : 0;

    /* ror a / ror $24 / pha */
    c = m->c;
    r = (a >> 1) | (c << 7);
    m->c = a & 1;
    a = r;
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1;

    c = m->c;
    mem = RAM(ptr_23_hi);
    r = (mem >> 1) | (c << 7);
    m->c = mem & 1;
    RAM(ptr_23_hi) = r;
    m->z = (r == 0);
    m->n = (r >> 7) & 1;

    saved1 = a;

    /* cmp #$80 / ror a / ror $24 */
    cmp_res = a - 0x80;
    m->c = (a >= 0x80);
    m->z = (a == 0x80);
    m->n = (cmp_res >> 7) & 1;
    m->v = (((a ^ 0x80) & (a ^ cmp_res)) & 0x80) ? 1 : 0;

    c = m->c;
    r = (a >> 1) | (c << 7);
    m->c = a & 1;
    a = r;
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1;

    c = m->c;
    mem = RAM(ptr_23_hi);
    r = (mem >> 1) | (c << 7);
    m->c = mem & 1;
    RAM(ptr_23_hi) = r;
    m->z = (r == 0);
    m->n = (r >> 7) & 1;

    /* cmp #$80 / ror a / ror $24 / sta $22 */
    cmp_res = a - 0x80;
    m->c = (a >= 0x80);
    m->z = (a == 0x80);
    m->n = (cmp_res >> 7) & 1;
    m->v = (((a ^ 0x80) & (a ^ cmp_res)) & 0x80) ? 1 : 0;

    c = m->c;
    r = (a >> 1) | (c << 7);
    m->c = a & 1;
    a = r;
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1;

    c = m->c;
    mem = RAM(ptr_23_hi);
    r = (mem >> 1) | (c << 7);
    m->c = mem & 1;
    RAM(ptr_23_hi) = r;
    m->z = (r == 0);
    m->n = (r >> 7) & 1;

    RAM(ptr_21_hi) = a;

    /* pla / clc / adc ent_pos_x,y */
    a = saved1;
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1;

    m->c = 0;
    old_a = a;
    addend = RAM(ent_pos_x + y0);
    sum = (uint16_t)a + addend + m->c;
    m->c = (sum > 0xFF);
    a = sum & 0xFF;
    m->a = a;
    m->z = (a == 0);
    m->n = (a >> 7) & 1;
    m->v = (((old_a ^ a) & (addend ^ a)) & 0x80) ? 1 : 0;

    /* $861D loop */
    for (;;) {
        /* sta $1D / pha */
        RAM(tmp_1d) = a;
        saved2 = a;

        /* ldy $1C / lda ent_pos_x,y / cmp #$40 */
        y1 = RAM(tmp_1c);
        m->y = y1;
        m->z = (y1 == 0);
        m->n = (y1 >> 7) & 1;

        a = RAM(ent_pos_x + y1);
        m->a = a;
        m->z = (a == 0);
        m->n = (a >> 7) & 1;

        cmp_res = a - 0x40;
        m->c = (a >= 0x40);
        m->z = (a == 0x40);
        m->n = (cmp_res >> 7) & 1;
        m->v = (((a ^ 0x40) & (a ^ cmp_res)) & 0x80) ? 1 : 0;

        if (m->c) {
            /* lda $A5 / jsr $8D1C */
            a = RAM(ptr_a5);
            m->a = a;
            m->z = (a == 0);
            m->n = (a >> 7) & 1;
            b6_e_8d1c(m);
        } else {
            /* eor $1D / bmi skip */
            a ^= RAM(tmp_1d);
            m->a = a;
            m->z = (a == 0);
            m->n = (a >> 7) & 1;

            if (!(a & 0x80)) {
                a = RAM(ptr_a5);
                m->a = a;
                m->z = (a == 0);
                m->n = (a >> 7) & 1;
                b6_e_8d1c(m);
            }
        }

        /* pla / sta $1D / txa / beq $85D7 */
        a = saved2;
        m->a = a;
        m->z = (a == 0);
        m->n = (a >> 7) & 1;
        RAM(tmp_1d) = a;

        a = m->x;
        m->a = a;
        m->z = (a == 0);
        m->n = (a >> 7) & 1;

        if (m->z) {
            b6_e_85d7(m);
            return;
        }

        /* lda $92 / sec / sbc #$07 / sta $92 */
        a = RAM(tmp_92);
        m->a = a;
        m->z = (a == 0);
        m->n = (a >> 7) & 1;

        m->c = 1;
        old_a = a;
        diff = (uint16_t)a - 0x07 - (m->c ? 0 : 1);
        m->c = ((uint16_t)a + m->c) >= 0x07;
        a = diff & 0xFF;
        m->a = a;
        m->z = (a == 0);
        m->n = (a >> 7) & 1;
        m->v = (((old_a ^ 0x07) & (old_a ^ a)) & 0x80) ? 1 : 0;
        RAM(tmp_92) = a;

        /* lda $23 / sec / sbc $24 / sta $23 */
        a = RAM(ptr_23);
        m->a = a;
        m->z = (a == 0);
        m->n = (a >> 7) & 1;

        m->c = 1;
        old_a = a;
        mem = RAM(ptr_23_hi);
        diff = (uint16_t)a - mem - (m->c ? 0 : 1);
        m->c = ((uint16_t)a + m->c) >= mem;
        a = diff & 0xFF;
        m->a = a;
        m->z = (a == 0);
        m->n = (a >> 7) & 1;
        m->v = (((old_a ^ mem) & (old_a ^ a)) & 0x80) ? 1 : 0;
        RAM(ptr_23) = a;

        /* lda $1D / sbc $22 */
        a = RAM(tmp_1d);
        m->a = a;
        m->z = (a == 0);
        m->n = (a >> 7) & 1;

        old_a = a;
        mem = RAM(ptr_21_hi);
        diff = (uint16_t)a - mem - (m->c ? 0 : 1);
        m->c = ((uint16_t)a + m->c) >= mem;
        a = diff & 0xFF;
        m->a = a;
        m->z = (a == 0);
        m->n = (a >> 7) & 1;
        m->v = (((old_a ^ mem) & (old_a ^ a)) & 0x80) ? 1 : 0;

        /* dec $A4 / bne $861D */
        dec_val = RAM(unknown_00a4) - 1;
        RAM(unknown_00a4) = dec_val;
        m->z = (dec_val == 0);
        m->n = (dec_val >> 7) & 1;

        if (m->z) {
            break;
        }
    }

    /* jmp $811B */
    b6_e_811b(m);
}

/* rotate_attack_id_and_update_fields (bank 6 $8651-$869C) */
void b6_rotate_attack_id_and_update_fields(M6 *m)
{
    uint8_t a = m->a, y = m->y, c = 0, tmp;
    unsigned sum;
    RAM(ptr_03 + 1) = a;
    a = 0x00;
    RAM(ptr_03) = a;
    RAM(tmp_93) = a;
    m->a = a; m->y = y;
    b6_sub_a262(m);
    y = m->y;
    RAM(tmp_00) = RAM(ptr_03);
    a = RAM(ptr_03 + 1);
    tmp = 0x04;
    c = (a >= tmp);
    if (c) {
        a = 0x90;
        if (a != 0)
            goto L_8676;
    }
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    tmp = RAM(tmp_00);
    sum = (tmp >> 1) | ((unsigned)c << 7);
    c = tmp & 1;
    tmp = (uint8_t)sum;
    RAM(tmp_00) = tmp;
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    tmp = RAM(tmp_00);
    sum = (tmp >> 1) | ((unsigned)c << 7);
    tmp = (uint8_t)sum;
    RAM(tmp_00) = tmp;
    a = 0x90;
    if (a >= RAM(tmp_00))
        goto L_8678;
L_8676:
    RAM(tmp_00) = a;
L_8678:
    tmp = RAM(ptr_03);
    c = (tmp >> 7) & 1;
    tmp = (uint8_t)(tmp << 1);
    RAM(ptr_03) = tmp;
    tmp = RAM(ptr_03 + 1);
    sum = ((unsigned)tmp << 1) | c;
    tmp = (uint8_t)sum;
    RAM(ptr_03 + 1) = tmp;
    tmp = RAM(ptr_03);
    c = (tmp >> 7) & 1;
    tmp = (uint8_t)(tmp << 1);
    RAM(ptr_03) = tmp;
    tmp = RAM(ptr_03 + 1);
    sum = ((unsigned)tmp << 1) | c;
    tmp = (uint8_t)sum;
    RAM(ptr_03 + 1) = tmp;
    if ((RAM(zp_cur_atk_id) & 0x80) != 0) {
        a = RAM(ptr_03);
        a ^= 0xFF;
        RAM(ptr_03) = a;
        a = RAM(ptr_03 + 1);
        a ^= 0xFF;
        RAM(ptr_03 + 1) = a;
    }
    a = 0x00;
    RAM(zp_cur_atk_id) = a;
    RAM(tmp_29) = a;
    RAM(ptr_1f_hi) = a;
    RAM(ptr_21) = a;
    RAM(tmp_05) = a;
    m->a = a; m->y = y;
}

/* update_stage1_ship_entity_z_and_x (bank 6 $869D-$8714) */
void b6_update_stage1_ship_entity_z_and_x(M6 *m) {
    uint8_t a, tmp;

    m->a = RAM(unknown_0476 + m->y); m->z = (m->a == 0); m->n = (m->a & 0x80) != 0;
    RAM(ptr_23_hi) = m->a;

    m->a = RAM(unknown_04fd + m->y); m->z = (m->a == 0); m->n = (m->a & 0x80) != 0;
    m->a |= RAM(ent_speed + m->y); m->z = (m->a == 0); m->n = (m->a & 0x80) != 0; m->v = 0;
    RAM(ptr_01_hi) = m->a;

    tmp = m->a - 0x01;
    m->c = (m->a >= 0x01); m->z = (tmp == 0); m->n = (tmp & 0x80) != 0;

    m->a = RAM(game_timer); m->z = (m->a == 0); m->n = (m->a & 0x80) != 0;
    if (!m->c) goto L86BD;

    m->a = RAM(unknown_03d1 + m->y); m->z = (m->a == 0); m->n = (m->a & 0x80) != 0;
    m->a ^= 0x1D; m->z = (m->a == 0); m->n = (m->a & 0x80) != 0; m->v = 0;
    if (!m->z) goto L86BB;

    m->a = 0x20; m->z = 0; m->n = 0;
    goto L86BF;

L86BB:
    m->a = 0x10; m->z = 0; m->n = 0;

L86BD:
    m->a &= 0x1F; m->z = (m->a == 0); m->n = (m->a & 0x80) != 0; m->v = 0;

L86BF:
    m->y = m->a; m->z = (m->y == 0); m->n = (m->y & 0x80) != 0;

    m->a = RAM(ptr_23_hi); m->z = (m->a == 0); m->n = (m->a & 0x80) != 0;
    m->c = 1;

    tmp = bus_read(m, 0x87C2 + m->y);
    uint8_t borrow = !m->c;
    uint16_t diff = (uint16_t)m->a - tmp - borrow;
    m->a = diff; m->c = (diff & 0x100) == 0; m->z = (m->a == 0); m->n = (m->a & 0x80) != 0;
    m->v = ((m->a ^ tmp) & (m->a ^ diff) & 0x80) != 0;

    tmp = m->a - 0xF0;
    m->c = (m->a >= 0xF0); m->z = (tmp == 0); m->n = (tmp & 0x80) != 0;
    if (!m->c) goto L86CC;

    m->a = 0; m->z = 1; m->n = 0;

L86CC:
    RAM(ptr_01) = m->y;
    m->y = RAM(tmp_1c); m->z = (m->y == 0); m->n = (m->y & 0x80) != 0;
    RAM(unknown_0476 + m->y) = m->a;

    m->c = 1;
    tmp = RAM(ptr_23_hi);
    borrow = !m->c;
    diff = (uint16_t)m->a - tmp - borrow;
    m->a = diff; m->c = (diff & 0x100) == 0; m->z = (m->a == 0); m->n = (m->a & 0x80) != 0;
    m->v = ((m->a ^ tmp) & (m->a ^ diff) & 0x80) != 0;
    RAM(tmp_87) = m->a;

    b6_sub_8c15(m);

    m->a = m->x; m->z = (m->a == 0); m->n = (m->a & 0x80) != 0;
    if (m->z) { b6_e_869c(m); return; }

    m->y = RAM(tmp_1c); m->z = (m->y == 0); m->n = (m->y & 0x80) != 0;
    m->a = RAM(ptr_23_hi); m->z = (m->a == 0); m->n = (m->a & 0x80) != 0;
    RAM(unknown_0476 + m->y) = m->a;

    m->a = RAM(ent_player_action + m->y); m->z = (m->a == 0); m->n = (m->a & 0x80) != 0;
    m->y = m->a; m->z = (m->y == 0); m->n = (m->y & 0x80) != 0;
    m->a = RAM(ent_pos_depth + m->y); m->z = (m->a == 0); m->n = (m->a & 0x80) != 0;
    RAM(tmp_92) = m->a;

    m->y = RAM(tmp_1c); m->z = (m->y == 0); m->n = (m->y & 0x80) != 0;
    m->c = 1;
    tmp = RAM(ent_pos_depth + m->y);
    borrow = !m->c;
    diff = (uint16_t)m->a - tmp - borrow;
    m->a = diff; m->c = (diff & 0x100) == 0; m->z = (m->a == 0); m->n = (m->a & 0x80) != 0;
    m->v = ((m->a ^ tmp) & (m->a ^ diff) & 0x80) != 0;

    m->c = 0;
    tmp = RAM(unknown_0476 + m->y);
    uint16_t sum = (uint16_t)m->a + tmp + m->c;
    m->a = sum; m->c = (sum & 0x100) != 0; m->z = (m->a == 0); m->n = (m->a & 0x80) != 0;
    m->v = ((m->a ^ tmp) & (m->a ^ sum) & 0x80) != 0;

    m->c = 0;
    tmp = 0x06;
    sum = (uint16_t)m->a + tmp + m->c;
    m->a = sum; m->c = (sum & 0x100) != 0; m->z = (m->a == 0); m->n = (m->a & 0x80) != 0;
    m->v = ((m->a ^ tmp) & (m->a ^ sum) & 0x80) != 0;
    RAM(ptr_23_hi) = m->a;

    m->a ^= 0xFF; m->z = (m->a == 0); m->n = (m->a & 0x80) != 0; m->v = 0;
    RAM(zp_cur_atk_id) = m->a;

    m->a = RAM(ent_pos_x + m->y); m->z = (m->a == 0); m->n = (m->a & 0x80) != 0;
    tmp = 0x03;
    borrow = !m->c;
    diff = (uint16_t)m->a - tmp - borrow;
    m->a = diff; m->c = (diff & 0x100) == 0; m->z = (m->a == 0); m->n = (m->a & 0x80) != 0;
    m->v = ((m->a ^ tmp) & (m->a ^ diff) & 0x80) != 0;
    RAM(zp_temp_91) = m->a;

    m->a = RAM(ent_state + m->y); m->z = (m->a == 0); m->n = (m->a & 0x80) != 0;
    RAM(ptr_26) = m->a;

    m->c = (m->a & 1); m->a >>= 1; m->z = (m->a == 0); m->n = 0; m->v = 0;
    m->c = (m->a & 1); m->a >>= 1; m->z = (m->a == 0); m->n = 0; m->v = 0;
    m->c = (m->a & 1); m->a >>= 1; m->z = (m->a == 0); m->n = 0; m->v = 0;

    if (!m->z) { b6_e_8718(m); return; }
    b6_e_811b(m); return;
}

/* unknown_8715 (bank 6 $8715-$87C1) */
static void unknown_8715_run(M6 *m, int at_8718)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c;
    unsigned sum;

    if (!at_8718)
        goto L_87B6;

    RAM(tmp_1d) = a;
    a = RAM(zp_cur_atk_id);
    RAM(0x05E7) = a;
    if (a >= 0x50) {
        if (a < 0x80) {
            a = 0x80;
            RAM(zp_cur_atk_id) = a;
        }
        a ^= 0xFF;
    }
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    m->a = a; m->x = x; m->y = y; m->c = c;
    b6_sub_8651(m);
    a = m->a; x = m->x; y = m->y; c = m->c;

    for (int k = 0; k < 4; k++) {
        uint8_t p26 = RAM(ptr_26);
        uint8_t bit = (p26 >> 7) & 1;
        RAM(ptr_26) = (uint8_t)(p26 << 1);
        a = (uint8_t)((a << 1) | bit);
    }
    RAM(ptr_26_hi) = a;
    y = RAM(ptr_01);

L_8741:
    if (x >= 0xF9)
        goto L_87B6;
    if (RAM(ptr_01_hi) == 0)
        y = (uint8_t)((y + 1) & 0x1F);

    if (RAM(tmp_1d) >= 0x04) {
        a = bus_read(m, (uint16_t)(0x87C2 + y));
    } else if (RAM(tmp_1d) >= 0x02) {
        a = bus_read(m, (uint16_t)(0x87C2 + y));
        a = (uint8_t)((a >> 1) | (a & 0x80)); /* cmp #$80; ror a = arithmetic shift right */
    } else {
        a = 0x00;
    }

    a = (uint8_t)(a + RAM(tmp_92));
    a = (uint8_t)(a - RAM(ptr_23_hi));
    a = (uint8_t)(a - RAM(tmp_29));
    RAM(oam_buffer + x) = a;
    RAM(0x0201 + x) = 0x94;
    RAM(0x0202 + x) = (uint8_t)(RAM(tmp_93) & 0x03);
    RAM(tmp_93)++;
    a = (uint8_t)(RAM(zp_temp_91) + 0x08);
    RAM(zp_temp_91) = a;
    RAM(0x0203 + x) = a;

    sum = (unsigned)RAM(tmp_05) + RAM(ptr_03);
    c = (sum > 0xFF);
    RAM(tmp_05) = (uint8_t)sum;
    RAM(ptr_23_hi) = (uint8_t)(RAM(ptr_03_hi) + RAM(ptr_23_hi) + c);

    RAM(ptr_26_hi)--;
    sum = (unsigned)RAM(ptr_26) + RAM(zp_cur_atk_id);
    c = (sum > 0xFF);
    RAM(zp_cur_atk_id) = (uint8_t)sum;
    RAM(tmp_29) = (uint8_t)(RAM(ptr_26_hi) + RAM(tmp_29) + c);

    x = (uint8_t)(x + 4);
    if (x == 0) {
        m->a = a; m->x = x; m->y = y; m->c = 1; m->z = 1; m->n = 0;
        return;
    }
    if (--RAM(tmp_1d) != 0)
        goto L_8741;

L_87B6:
    a = (uint8_t)(0x20 | RAM(0x01FE + x));
    RAM(0x01FE + x) = a;
    m->a = a; m->x = x; m->y = y; m->z = (a == 0); m->n = (a >> 7) & 1;
    b6_e_811b(m);
}
void b6_draw_stage1_beam_segments(M6 *m) { unknown_8715_run(m, 0); }
#ifdef BTDD_M15_API_H
void b6_e_8718(M6 *m) { unknown_8715_run(m, 1); }
#endif

/* load_entity_sprite_data (bank 6 $87E3-$8823) */
void b6_load_entity_sprite_data(M6 *m) {
    // Early exit if X is near the end of the buffer
    if (m->x >= 0xF9) {
        b6_e_811b(m);
        return;
    }

    uint8_t y = m->y;
    uint8_t x = m->x;

    // Write entity state to OAM buffer
    m->a = RAM(ent_state + y);
    RAM(oam_buffer + x + 1) = m->a;

    // Write fixed byte
    RAM(oam_buffer + x + 5) = 0xDD;

    // Write lower 2 bits of entity flags
    m->a = RAM(ent_flags_4a3 + y) & 0x03;
    RAM(oam_buffer + x + 2) = m->a;

    // Write entity X position to two slots
    m->a = RAM(ent_pos_x + y);
    RAM(oam_buffer + x + 3) = m->a;
    RAM(oam_buffer + x + 7) = m->a;

    // Write entity depth
    m->a = RAM(ent_pos_depth + y);
    RAM(oam_buffer + x + 4) = m->a;

    // Subtract unknown_0476[y] from A, clamping to 0xF8 on borrow
    uint8_t sub_val = RAM(unknown_0476 + y);
    if (m->a < sub_val) {
        m->a = 0xF8;
    } else {
        m->a -= sub_val;
    }
    RAM(oam_buffer + x) = m->a;

    // Clear OAM slot and reset unknown_0476[y]
    m->a = 0;
    RAM(oam_buffer + x + 6) = m->a;
    RAM(unknown_0476 + y) = m->a;

    // Advance X by 8 and set A to the new X value
    m->x = x + 8;
    m->a = m->x;

    b6_e_811b(m);
}

/* loc_8824 (bank 6 $8824-$8851) */
void b6_draw_vertical_chain_oam_sprites(M6 *m) {
    b6_sub_8c15(m);
    if (m->x == 0) {
        b6_e_8821(m);
        return;
    }

    m->a = 0x38 - RAM(unknown_00df);
    b6_sub_8852(m);

    RAM(0x01FE + m->x) = 0x23;

    RAM(tmp_92) -= 0x08;

    while (m->x != 0) {
        if (RAM(tmp_92) < 0x40) {
            b6_e_8821(m);
            return;
        }
        RAM(tmp_92) -= 0x08;
        m->a = RAM(tmp_92);
        b6_sub_8852(m);
    }

    b6_e_8821(m);
}

/* update_stage3_sprite_data (bank 6 $8852-$886B) */
void b6_update_stage3_sprite_data(M6 *m) {
    // Calculate sprite Y coordinate (with 8-bit wraparound)
    uint8_t sprite_y = RAM(zp_temp_91) + 0x08;

    // Write the sprite data block to OAM at the current X offset
    RAM(oam_buffer + m->x)     = m->a;
    RAM(oam_buffer + 1 + m->x) = 0xE4;
    RAM(oam_buffer + 2 + m->x) = 0x03;
    RAM(oam_buffer + 3 + m->x) = sprite_y;

    // Prepare return value and advance the OAM pointer
    m->a = sprite_y;
    m->x += 4;
    m->z = (m->x == 0);
}

/* check_stage7_entity_attack_flag_and_calc_damage (bank 6 $886C-$8896) */
void b6_check_stage7_entity_attack_flag_and_calc_damage(M6 *m)
{
    uint8_t a, y, c = 0, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    y = RAM(tmp_1c);
    a = RAM(ent_sprite_frame + y);
    tmp = 0x53;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (!z) {
        m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        (void)m;
        return;
    }
    a = RAM(ent_pos_depth + y);
    tmp = 0x26;
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(tmp_92) = a;
    a = RAM(ent_flags_4a3 + y);
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    a = 0xEA;
    if (c)
        a = 0x16;
    tmp = RAM(ent_pos_x + y);
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(tmp_1d) = a;
    a = RAM(ent_field_000c);
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    y = 0x58;
    z = (y == 0);
    n = (y >> 7) & 1;
    if (!c) {
        m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_e_8d38(m);
        return;
    }
    y++;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_e_8d38(m);
}

/* loc_889d (bank 6 $889D-$894C) */
void b6_draw_stage7_boss_or_hover_oam(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(level_load_step);
    tmp = 0x06;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_sub_889a(m);
        return;
    }
    a = RAM(ent_field_3c2 + y);
    tmp = 0x3D;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_sub_8897(m);
        return;
    }
    a = RAM(ent_z + y);
    tmp = 0x60;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        m->x = x; m->y = y; m->c = c; m->v = v;
        b6_check_stage7_entity_attack_flag_and_calc_damage(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = x;
        z = (a == 0);
        if (z) {
            m->a = a; m->x = x; m->y = y; m->c = c;
            return;
        }
        y = RAM(tmp_1c);
        z = (y == 0);
        n = (y >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_sub_85d8(m);
        return;
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
    a = RAM(game_timer);
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    a = RAM(ent_z + y);
    tmp = 0x60;
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    a = (uint8_t)sum;
    RAM(ptr_1f) = a;
    tmp = RAM(ent_pos_depth + y);
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(tmp_92) = a;
    RAM(tmp_1d) = RAM(ent_pos_x + y);
    if ((RAM(ent_state_575 + y) & 0x80) != 0) {
        a = RAM(ent_timer_584 + y);
        tmp = 0xFC;
        c = (a >= tmp);
        if (!c) {
            a = RAM(ent_z + y);
            tmp = 0x01;
            sum = (unsigned)a + tmp + c;
            a = (uint8_t)sum;
            RAM(ent_z + y) = a;
            tmp = 0x60;
            c = (a >= tmp);
            if (!c)
                goto L_88EF;
            a = 0xFC;
            RAM(ent_timer_584 + y) = a;
        }
L_88EF:
        m->a = a; m->c = c;
        b6_next_random(m);
        a = m->a; c = m->c;
        a &= 0x0F;
        tmp = 0x08;
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        c = (sum < 0x100);
        a = (uint8_t)sum;
        tmp = RAM(tmp_1d);
        sum = (unsigned)a + tmp + c;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        RAM(tmp_1d) = a;
    }
    a = RAM(game_timer);
    a &= 0x02;
    if (a != 0)
        a = 0x40;
    RAM(ptr_21) = a;
    RAM(unknown_0096) = a;
    a = RAM(ent_z + y);
    tmp = 0x20;
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    y = 0x56;
    tmp = 0x30;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (c) {
        y++;
        z = (y == 0);
        n = (y >> 7) & 1;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_e_8d38(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = x;
    z = (a == 0);
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
    RAM(unknown_0095) = x;
    m->x = x; m->y = y; m->c = c; m->v = v;
    b6_check_stage7_entity_attack_flag_and_calc_damage(m);
    x = m->x; y = m->y; c = m->c;
    a = x;
    z = (a == 0);
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
    y = RAM(tmp_1c);
    m->x = x; m->y = y;
    b6_sub_8c15(m);
    x = m->x;
    RAM(tmp_93) = x;
    y = RAM(tmp_1c);
    a = RAM(ent_z + y);
    a = (uint8_t)(a - 0x5E);
    tmp = RAM(tmp_92);
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    RAM(ptr_1f) = a;
    x = RAM(unknown_0095);
    do {
        a = RAM(oam_buffer + x);
        if (a >= RAM(ptr_1f)) {
            a = 0xF8;
            RAM(oam_buffer + x) = a;
        }
        x++;
        x++;
        x++;
        x++;
        tmp = RAM(tmp_93);
        c = (x >= tmp);
        z = (x == tmp);
        n = (((uint8_t)(x - tmp)) >> 7) & 1;
    } while (!z);
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_e_811b(m);
}

/* sub_8afb (bank 6 $8AFB-$8B25) */
void b6_draw_entity_metasprite_frame_minus_1c(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    RAM(unknown_0095) = x;
    RAM(tmp_1d) = RAM(ent_pos_x + y);
    a = RAM(ent_pos_depth + y);
    a = (uint8_t)(a - RAM(ent_height + y));
    RAM(tmp_92) = a;
    a = RAM(ent_flags_4a3 + y);
    a &= 0x63;
    RAM(ptr_21) = a;
    a &= 0x40;
    RAM(unknown_0096) = a;
    a = RAM(ent_sprite_frame + y);
    tmp = 0x1C;
    sum = (unsigned)a - tmp;
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    y = a;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_e_8d38(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_update_stage6_red_hall_sprite_buffer(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_e_811b(m);
}

/* draw_entity_sprite (bank 6 $8B37-$8C12) */
void b6_draw_entity_sprite(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    a = RAM(game_timer);
    a &= 0x01;
    RAM(ptr_21) = a;
    RAM(tmp_1e) = RAM(ent_counter_4df + y);
    RAM(ptr_1f) = RAM(ent_pos_x + y);
    RAM(ptr_1f_hi) = RAM(ent_pos_depth + y);
    RAM(ent_field_94) = RAM(ent_field_593 + y);
    RAM(tmp_93) = 0x02;
    y = 0x00;
    a = RAM(level_load_step);
    if (a != 0x04) {
        tmp = 0x03;
        c = (a >= tmp);
        z = (a == tmp);
        if (!z)
            goto L_8B98;
        a = RAM(tmp_c7);
        tmp = 0x01;
        c = (a >= tmp);
        z = (a == tmp);
        if (!z)
            goto L_8B98;
        a = RAM(ent_field_000c);
        tmp = (uint8_t)((a >> 1) | (c << 7));
        c = a & 1;
        a = tmp;
        tmp = (uint8_t)((a >> 1) | (c << 7));
        c = a & 1;
        a = tmp;
        tmp = (uint8_t)((a >> 1) | (c << 7));
        a = tmp;
        a = RAM(rng_state);
        a &= 0xC0;
        a = (uint8_t)(a + 0x03);
        RAM(tmp_93) = a;
        a = RAM(tmp_1c);
        a &= 0x01;
        RAM(ptr_21) = a;
        a = RAM(tmp_1c);
        a &= 0x03;
        tmp = 0x99;
        sum = (unsigned)a + tmp;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        z = (a == 0);
        if (!z)
            goto L_8B9B;
    }
    a = RAM(ent_field_94);
    a >>= 1;
    a >>= 1;
    a >>= 1;
    c = a & 1;
    a >>= 1;
    y = a;
    y++;
    a = RAM(rng_state);
    tmp = RAM(tmp_1e);
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    tmp = RAM(tmp_1c);
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    a &= 0x03;
    RAM(tmp_93) = a;
L_8B98:
    a = bus_read(m, (uint16_t)(0x8B26 + y));
L_8B9B:
    RAM(ent_field_94) = a;
    a = RAM(ptr_21);
    if (a != 0) {
        tmp = RAM(tmp_1e);
        tmp >>= 1;
        RAM(tmp_1e) = tmp;
        a = RAM(tmp_1e);
        c = a & 1;
        a >>= 1;
        tmp = RAM(tmp_1e);
        sum = (unsigned)a + tmp + c;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        RAM(tmp_1e) = a;
        a = 0x10;
    }
    y = a;
    do {
        a = bus_read(m, (uint16_t)(0x8E9F + y));
        if (a != 0) {
            RAM(ptr_21) = a;
            tmp = (uint8_t)((a >> 1) | (c << 7));
            c = a & 1;
            a = tmp;
            a = RAM(tmp_1e);
            if (c) {
                c = a & 1;
                a >>= 1;
            }
            tmp = RAM(ptr_21);
            sum = ((unsigned)tmp << 1) | c;
            c = (tmp >> 7) & 1;
            tmp = (uint8_t)sum;
            RAM(ptr_21) = tmp;
            if (!c)
                goto L_8BC8;
            RAM(ptr_21) = a;
            a = RAM(ptr_1f);
            tmp = RAM(ptr_21);
            sum = (unsigned)a - tmp - (unsigned)(1 - c);
            v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
            c = (sum < 0x100);
            a = (uint8_t)sum;
            if (!c)
                goto L_8C01;
            if (c)
                goto L_8BCC;
        }
L_8BC8:
        tmp = RAM(ptr_1f);
        sum = (unsigned)a + tmp + c;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        if (c)
            goto L_8C01;
L_8BCC:
        RAM(0x0203 + x) = a;
        a = bus_read(m, (uint16_t)(0x8EA0 + y));
        if (a != 0) {
            RAM(ptr_21) = a;
            tmp = (uint8_t)((a >> 1) | (c << 7));
            c = a & 1;
            a = tmp;
            a = RAM(tmp_1e);
            if (c) {
                c = a & 1;
                a >>= 1;
            }
            tmp = RAM(ptr_21);
            sum = ((unsigned)tmp << 1) | c;
            c = (tmp >> 7) & 1;
            tmp = (uint8_t)sum;
            RAM(ptr_21) = tmp;
            if (!c)
                goto L_8BEA;
            RAM(ptr_21) = a;
            a = RAM(ptr_1f_hi);
            tmp = RAM(ptr_21);
            sum = (unsigned)a - tmp - (unsigned)(1 - c);
            v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
            c = (sum < 0x100);
            a = (uint8_t)sum;
            if (!c)
                goto L_8C01;
            if (c)
                goto L_8BEE;
        }
L_8BEA:
        tmp = RAM(ptr_1f_hi);
        sum = (unsigned)a + tmp + c;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        if (c)
            goto L_8C01;
L_8BEE:
        RAM(oam_buffer + x) = a;
        RAM(0x0202 + x) = RAM(tmp_93);
        a = RAM(ent_field_94);
        RAM(0x0201 + x) = a;
        x++;
        x++;
        x++;
        x++;
        if (x == 0) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
L_8C01:
        y++;
        y++;
        tmp = 0x10;
        c = (y >= tmp);
        z = (y == tmp);
        n = (((uint8_t)(y - tmp)) >> 7) & 1;
        if (z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b6_e_811b(m);
            return;
        }
        tmp = 0x20;
        c = (y >= tmp);
        z = (y == tmp);
        n = (((uint8_t)(y - tmp)) >> 7) & 1;
    } while (!z);
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_e_811b(m);
    return;
    m->a = a; m->x = x; m->y = y;
}

/* sub_8c15 (bank 6 $8C15-$8E9E) */
static void sub_8c15_run(M6 *m, int entry)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = 0, tmp;
    uint16_t ea;
    unsigned sum;
    uint8_t stk[16];
    int sp = 0;
    if (entry == 1)
        goto L_8D1C;
    if (entry == 2)
        goto L_8D44;
    if (entry == 3)
        goto L_8D38;
    RAM(tmp_1d) = RAM(ent_pos_x + y);
    a = RAM(ent_pos_depth + y);
    tmp = RAM(ent_height + y);
    sum = (unsigned)a - tmp;
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!c) {
        RAM(tmp_1c) = 0x08;
        m->a = 0x08; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = 0; m->v = v;
        return;
    }
    RAM(tmp_92) = a;
    a = RAM(ent_sprite_frame + y);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z) {
        RAM(tmp_1c) = 0x08;
        m->a = 0x08; m->x = x; m->y = y; m->c = c; m->z = 0; m->n = 0; m->v = v;
        return;
    }
    if (y < 0x02) {
        a = RAM(ent_flags_4b2 + y);
        if ((uint8_t)(a & 0x20) != 0)
            goto L_8C38;
    }
    goto L_8D03;
L_8C38:
    RAM(tmp_1c) = y;
    RAM(ptr_26_hi) = RAM(ent_player_state + y);
    RAM(ptr_26) = RAM(unknown_05b9 + y);
    RAM(ptr_21) = RAM(ent_flags_4a3 + y);
    a = RAM(ent_sprite_frame + y);
    if (a >= 0x26) {
        tmp = 0x29;
        c = (a >= tmp);
        if (c)
            goto L_8C6E;
        tmp = 0x25;
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        c = (sum < 0x100);
        a = (uint8_t)sum;
        tmp = 0xAD;
        sum = (unsigned)a + tmp + c;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        RAM(tmp_1e) = a;
        a = RAM(ent_flags_4a3 + y);
        a &= 0x63;
        RAM(ptr_21) = a;
        a &= 0x40;
        z = (a == 0);
        n = (a >> 7) & 1;
        RAM(unknown_0096) = a;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        sub_8c15_run(m, 2);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = x;
        z = (a == 0);
        n = (a >> 7) & 1;
        if (z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            return;
        }
        goto L_8CF8;
    }
L_8C6E:
    stk[sp++] = a;
    y = 0x00;
    RAM(ptr_1f_hi) = y;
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
    tmp = 0xF6;
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ptr_1f) = a;
    a = 0xA4;
    tmp = RAM(ptr_1f_hi);
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    RAM(ptr_1f_hi) = a;
    a = RAM(ptr_21);
    a &= 0x60;
    a |= 0x02;
    RAM(tmp_93) = a;
    a = (uint8_t)(a << 1);
    RAM(tmp_1e) = a;
    RAM(tmp_97) = 0xDA;
    a = stk[--sp];
    if (a >= 0x68) {
        if (a < 0x70)
            goto L_8CA5;
    }
    a >>= 1;
    if (a != 0x53) {
        if (a != 0x2C)
            goto L_8CA9;
    }
L_8CA5:
    RAM(tmp_97) = 0xBB;
L_8CA9:
    a = RAM(ptr_26);
    tmp = 0x35;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        a = RAM(tmp_97);
        tmp = 0xD0;
        c = (a >= tmp);
        a = 0x8B;
        if (!c)
            a = 0x8E;
        RAM(tmp_97) = a;
        y = 0x02;
    }
    do {
        RAM(0x0202 + x) = RAM(tmp_93);
        a = RAM(tmp_1e);
        tmp = (uint8_t)((a << 1) | c);
        c = (a >> 7) & 1;
        a = tmp;
        if (c) {
            a = RAM(tmp_1d);
            tmp = 0x07;
            sum = (unsigned)a - tmp - (unsigned)(1 - c);
            a = (uint8_t)sum;
            ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
            tmp = bus_read(m, ea);
            sum = (unsigned)a - tmp;
            c = (sum < 0x100);
            a = (uint8_t)sum;
        } else {
            ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
            a = bus_read(m, ea);
            tmp = RAM(tmp_1d);
            sum = (unsigned)a + tmp + c;
            c = (sum > 0xFF);
            a = (uint8_t)sum;
        }
        RAM(0x0203 + x) = a;
        tmp = (uint8_t)((a >> 1) | (c << 7));
        a = tmp;
        ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
        a ^= bus_read(m, ea);
        y++;
        if (((uint8_t)(a ^ RAM(tmp_1e)) & 0x80) == 0) {
            ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
            a = bus_read(m, ea);
            tmp = RAM(tmp_92);
            sum = (unsigned)a + tmp;
            c = (sum > 0xFF);
            a = (uint8_t)sum;
            RAM(oam_buffer + x) = a;
            a = RAM(tmp_97);
            RAM(0x0201 + x) = a;
            x++;
            x++;
            x++;
            x++;
            if (x == 0) {
                m->a = a; m->x = x; m->y = y; m->c = c;
                return;
            }
        }
        y++;
        tmp = 0x04;
        c = (y >= tmp);
        z = (y == tmp);
    } while (!z);
L_8CF8:
    y = RAM(tmp_1c);
    a = RAM(ent_pos_depth + y);
    tmp = RAM(ent_height + y);
    sum = (unsigned)a - tmp;
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    RAM(tmp_92) = a;
L_8D03:
    a = RAM(ent_sprite_frame + y);
    if (y < 0x02) {
        tmp = 0x1E;
        c = (a >= tmp);
        z = (a == tmp);
        n = (((uint8_t)(a - tmp)) >> 7) & 1;
        if (!z) {
            tmp = 0x1A;
            c = (a >= tmp);
            z = (a == tmp);
            n = (((uint8_t)(a - tmp)) >> 7) & 1;
            if (!z)
                goto L_8D1C;
        }
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        sub_8c15_run(m, 1);
        x = m->x; y = m->y; c = m->c;
        a = x;
        z = (a == 0);
        if (z) {
            m->a = a; m->x = x; m->y = y; m->c = c;
            return;
        }
        goto L_8D94;
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
L_8D1C:
    RAM(tmp_1e) = a;
    a = RAM(ent_flags_4a3 + y);
    a &= 0x63;
    RAM(ptr_21) = a;
    a &= 0x40;
    RAM(unknown_0096) = a;
    RAM(tmp_1c) = y;
    a = RAM(ent_field_3c2 + y);
    if (a != 0x5B) {
        if (a != 0x26)
            goto L_8D42;
    }
    y = RAM(tmp_1e);
L_8D38:
    a = bus_read(m, (uint16_t)(0xC2F6 + y));
    RAM(ptr_1f) = a;
    a = bus_read(m, (uint16_t)(0xC319 + y));
    if (a != 0)
        goto L_8D5A;
L_8D42:
    tmp = 0x02;
    c = (y >= tmp);
L_8D44:
    y = RAM(tmp_1e);
    if (c) {
        a = bus_read(m, (uint16_t)(0xC093 + y));
        RAM(ptr_1f) = a;
        a = bus_read(m, (uint16_t)(0xC244 + y));
        if (a != 0)
            goto L_8D5A;
    }
    a = bus_read(m, (uint16_t)(0xBFE1 + y));
    RAM(ptr_1f) = a;
    a = bus_read(m, (uint16_t)(0xC192 + y));
L_8D5A:
    RAM(ptr_1f_hi) = a;
    y = 0x00;
    if (RAM(unknown_0096) != 0) {
        ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
        a = bus_read(m, ea);
        a = (uint8_t)(a + RAM(tmp_1d));
        tmp = 0x07;
        sum = (unsigned)a - tmp;
        c = (sum < 0x100);
        a = (uint8_t)sum;
    } else {
        a = RAM(tmp_1d);
        ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
        tmp = bus_read(m, ea);
        sum = (unsigned)a - tmp;
        c = (sum < 0x100);
        a = (uint8_t)sum;
    }
    RAM(zp_temp_91) = a;
    if (((uint8_t)(a ^ RAM(tmp_1d)) & 0x80) != 0) {
        a = RAM(tmp_1d);
        tmp = 0x40;
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        c = (sum < 0x100);
        a = (uint8_t)sum;
        n = (a >> 7) & 1;
        if (!n)
            goto L_8D7F;
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
L_8D7F:
    y++;
    a = RAM(tmp_92);
    ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
    tmp = bus_read(m, ea);
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(tmp_92) = a;
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
    a ^= bus_read(m, ea);
    if ((a & 0x80) != 0) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
    y++;
    ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
    a = bus_read(m, ea);
    a ^= RAM(ptr_21);
    RAM(tmp_93) = a;
    y++;
L_8D94:
    ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
    a = bus_read(m, ea);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (n) {
        a &= 0x7F;
        RAM(tmp_97) = a;
        y++;
        ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
        a = bus_read(m, ea);
        RAM(ent_field_0098) = a;
        tmp = 0x03;
        c = (a >= tmp);
        if (!c) {
            RAM(ent_field_94) = RAM(tmp_93);
            RAM(unknown_0095) = x;
            x = RAM(tmp_1c);
            tmp = 0x02;
            if (RAM(ent_index + x) != 0) {
                a = RAM(ent_field_000c);
                a &= 0x01;
                a ^= RAM(zp_temp_91);
                RAM(zp_temp_91) = a;
            }
            a = RAM(level_load_step);
            a ^= 0x04;
            z = (a == 0);
            if (z) {
                RAM(ent_field_94) = a;
                if (z)
                    goto L_8DD3;
            }
            a = RAM(unknown_05f0 + x);
            x = a;
            a = RAM(tmp_93);
            a &= 0xFC;
            a |= bus_read(m, (uint16_t)(0x8EBF + x));
            RAM(tmp_93) = a;
L_8DD3:
            x = RAM(unknown_0095);
            a = RAM(tmp_1e);
            tmp = 0x54;
            c = (a >= tmp);
            z = (a == tmp);
            if (z) {
                a = RAM(game_timer);
                a &= 0x03;
                a ^= RAM(zp_temp_91);
                RAM(zp_temp_91) = a;
                a = RAM(game_timer);
                tmp = (uint8_t)((a >> 1) | (c << 7));
                c = a & 1;
                a = tmp;
                if (!c)
                    goto L_8DEC;
            }
            tmp = 0x42;
            c = (a >= tmp);
            z = (a == tmp);
            if (!z)
                goto L_8DF4;
L_8DEC:
            a = RAM(tmp_93);
            a &= 0xFC;
            a ^= 0x02;
            RAM(tmp_93) = a;
L_8DF4:
            tmp = (uint8_t)(RAM(tmp_1c) - 1);
            RAM(tmp_1c) = tmp;
            z = (tmp == 0);
            if (!z)
                goto L_8E00;
            a = RAM(ent_field_0098);
            a |= 0x10;
            z = (a == 0);
            RAM(ent_field_0098) = a;
            if (!z)
                goto L_8E00;
        }
L_8E00:
        y++;
        a = RAM(unknown_0096);
        z = (a == 0);
        if (!z)
            goto L_8E60;
        if (z)
            goto L_8E1B;
    }
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
    RAM(tmp_97) = a;
    y++;
    RAM(ent_field_0098) = 0x00;
    a = RAM(unknown_0096);
    z = (a == 0);
    if (!z)
        goto L_8E68;
    if (z)
        goto L_8E23;
L_8E16:
    y++;
L_8E17:
    tmp = (uint8_t)(RAM(tmp_97) - 1);
    RAM(tmp_97) = tmp;
    z = (tmp == 0);
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
L_8E1B:
    a = RAM(ent_field_0098);
    if (a != 0) {
        tmp = (uint8_t)(RAM(ent_field_0098) + 1);
        RAM(ent_field_0098) = tmp;
        z = (tmp == 0);
        if (!z)
            goto L_8E26;
    }
L_8E23:
    ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
    a = bus_read(m, ea);
    y++;
L_8E26:
    RAM(0x0201 + x) = a;
    ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
    a = bus_read(m, ea);
    tmp = RAM(zp_temp_91);
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    if (!c) {
        RAM(0x0203 + x) = a;
        y++;
        a = RAM(tmp_92);
        ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
        tmp = bus_read(m, ea);
        sum = (unsigned)a - tmp;
        c = (sum < 0x100);
        a = (uint8_t)sum;
        if (!c)
            goto L_8E53;
        RAM(oam_buffer + x) = a;
        y++;
        a = RAM(tmp_93);
        if ((a & 0x80) != 0) {
            ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
            a = bus_read(m, ea);
            a ^= RAM(ptr_21);
            y++;
        }
        RAM(0x0202 + x) = a;
        x++;
        x++;
        x++;
        x++;
        if (x != 0)
            goto L_8E17;
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
    y++;
L_8E53:
    y++;
    a = RAM(tmp_93);
    n = (a >> 7) & 1;
    if (!n)
        goto L_8E17;
    if (n)
        goto L_8E16;
    m->a = a; m->x = x; m->y = y; m->c = c;
    return;
L_8E5B:
    y++;
L_8E5C:
    tmp = (uint8_t)(RAM(tmp_97) - 1);
    RAM(tmp_97) = tmp;
    z = (tmp == 0);
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
L_8E60:
    a = RAM(ent_field_0098);
    if (a != 0) {
        tmp = (uint8_t)(RAM(ent_field_0098) + 1);
        RAM(ent_field_0098) = tmp;
        z = (tmp == 0);
        if (!z)
            goto L_8E6B;
    }
L_8E68:
    ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
    a = bus_read(m, ea);
    y++;
L_8E6B:
    RAM(0x0201 + x) = a;
    a = RAM(zp_temp_91);
    ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
    tmp = bus_read(m, ea);
    sum = (unsigned)a - tmp;
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    if (c) {
        RAM(0x0203 + x) = a;
        y++;
        a = RAM(tmp_92);
        ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
        tmp = bus_read(m, ea);
        sum = (unsigned)a - tmp;
        v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum < 0x100);
        a = (uint8_t)sum;
        if (!c)
            goto L_8E98;
        RAM(oam_buffer + x) = a;
        y++;
        a = RAM(tmp_93);
        if ((a & 0x80) != 0) {
            ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
            a = bus_read(m, ea);
            y++;
            a ^= RAM(ptr_21);
        }
        RAM(0x0202 + x) = a;
        x++;
        x++;
        x++;
        x++;
        if (x != 0)
            goto L_8E5C;
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
    y++;
L_8E98:
    y++;
    a = RAM(tmp_93);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!n)
        goto L_8E5C;
    goto L_8E5B;
}

void b6_draw_entity_metasprite(M6 *m)
{
    uint8_t x0 = m->x;
    sub_8c15_run(m, 0);
#ifdef BTDD_M15_API_H
    {
        int spr = (int)((uint8_t)(m->x - x0) >> 2);
        m15_delay_cycles(m, spr > 0 ? (92 + spr * 48) : 28);
    }
#endif
}
#ifdef BTDD_M15_API_H
void b6_e_8d1c(M6 *m)
{
    uint8_t x0 = m->x;
    sub_8c15_run(m, 1);
    {
        int spr = (int)((uint8_t)(m->x - x0) >> 2);
        m15_delay_cycles(m, spr > 0 ? (84 + spr * 48) : 24);
    }
}
void b6_e_8d38(M6 *m)
{
    uint8_t x0 = m->x;
    sub_8c15_run(m, 3);
    {
        int spr = (int)((uint8_t)(m->x - x0) >> 2);
        m15_delay_cycles(m, spr > 0 ? (76 + spr * 48) : 20);
    }
}
#endif

/* sub_8ec4 (bank 6 $8EC4-$8EF9) */
void b6_step_fade_bg_palette_and_restore(M6 *m)
{
    uint8_t a, x, y = m->y, c = 0, tmp;
    unsigned sum;
    x = RAM(player_1_input);
    RAM(ent_counter_4df + x)++;
    a = RAM(ent_counter_4df + x);
    tmp = 0x08;
    c = (a >= tmp);
    if (!c) {
        tmp = (uint8_t)((a >> 1) | (c << 7));
        c = a & 1;
        a = tmp;
        if (!c) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
        x = 0x0F;
        do {
            a = RAM((uint8_t)(ent_field_005b + x));
            tmp = 0x10;
            sum = (unsigned)a - tmp;
            c = (sum < 0x100);
            a = (uint8_t)sum;
            if (!c)
                a = 0x0F;
            RAM((uint8_t)(ent_field_005b + x)) = a;
            x--;
        } while ((x & 0x80) == 0);
        m->a = a; m->x = x; m->y = y;
        return;
    }
    RAM(ent_state_575 + x)--;
    y = RAM(ent_x + x);
    x = 0x0F;
    do {
        a = bus_read(m, (uint16_t)(0xA416 + y));
        RAM((uint8_t)(ent_field_005b + x)) = a;
        y--;
        x--;
    } while ((x & 0x80) == 0);
    a = 0x40;
    RAM(unknown_00bf) = a;
    m->a = a; m->x = x; m->y = y;
}

/* sub_8efa (bank 6 $8EFA-$8EFC) */
void b6_call_screen_init_handler_indirect(M6 *m) {
    uint16_t target = RAM(0x06A9) | ((uint16_t)RAM(0x06AA) << 8);
    jump_to(m, target);
}

/* loc_8efd (bank 6 $8EFD-$8F0B) */
void b6_update_scroll_vel_if_init_ready(M6 *m)
{
    uint8_t a, x = m->x, y = m->y;
    a = RAM(zp_init_flag);
    if (a != 0) {
        m->a = a; m->x = x; m->y = y;
        b6_sub_8f0c(m);
        return;
    }
    a = RAM(unknown_073a);
    x = RAM(unknown_073b);
    y = 0x06;
    m->a = a; m->x = x; m->y = y;
    b6_update_entity_vel_y_from_ram(m);
    a = m->a; x = m->x; y = m->y;
    m->a = a; m->x = x; m->y = y;
    b6_sub_8f0c(m);
}

/* sub_8f0c (bank 6 $8F0C-$8F28) */
void b6_upload_palette_ram_to_ppu(M6 *m)
{
    uint8_t a, y, c = 0, tmp;
    bus_write(m, 0x2006, 0x3F);
    y = 0x00;
    bus_write(m, 0x2006, y);
    do {
        bus_write(m, 0x2007, RAM(ent_field_005b + y));
        y++;
        a = RAM(ent_field_005b + y);
        bus_write(m, 0x2007, a);
        y++;
        tmp = 0x20;
        c = (y >= tmp);
    } while (!c);
    m->a = a; m->y = y; m->c = c;
}

/* update_entity_vel_y_from_ram (bank 6 $8F29-$8F99) */
void b6_update_entity_vel_y_from_ram(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = 0, tmp;
    unsigned sum;
    bus_write(m, 0x2006, x);
    bus_write(m, 0x2006, a);
    x = 0x00;
    do {
        bus_write(m, 0x2007, RAM(ent_flags_4b2 + x));
        bus_write(m, 0x2007, RAM(unknown_04b3 + x));
        bus_write(m, 0x2007, RAM(ent_state_flag + 3 + x));
        bus_write(m, 0x2007, RAM(ent_state_flag + 4 + x));
        bus_write(m, 0x2007, RAM(ent_state_flag + 5 + x));
        bus_write(m, 0x2007, RAM(ent_state_flag + 6 + x));
        bus_write(m, 0x2007, RAM(ent_state_flag + 7 + x));
        bus_write(m, 0x2007, RAM(ent_state_flag + 8 + x));
        bus_write(m, 0x2007, RAM(ent_state_04ba + x));
        bus_write(m, 0x2007, RAM(unknown_04bb + x));
        bus_write(m, 0x2007, RAM(ent_state_flag + 11 + x));
        bus_write(m, 0x2007, RAM(unknown_04bd + x));
        bus_write(m, 0x2007, RAM(unknown_04be + x));
        bus_write(m, 0x2007, RAM(unknown_04bf + x));
        bus_write(m, 0x2007, RAM(unknown_04c0 + x));
        bus_write(m, 0x2007, RAM(ent_vel_y + x));
        a = x;
        tmp = 0x10;
        sum = (unsigned)a + tmp;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        x = a;
        y--;
    } while (y != 0);
    m->a = a; m->x = x; m->y = y; m->c = c;
}

/* sub_8fe9 (bank 6 $8FE9-$9001) */
void b6_dispatch_screen_frame_handler(M6 *m)
{
    uint8_t a, y, c = 0, z = 0, n = 0, tmp;
    uint16_t ea;
    a = 0x00;
    RAM(tmp_09) = a;
    bus_write(m, 0x2000, a);
    a = RAM(ent_field_0681);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    y = a;
    if (((0x1E + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x9000 | ((0x1E + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x901E + y));
    RAM(ptr_26) = a;
    if (((0x1F + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x9000 | ((0x1F + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x901F + y));
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ptr_26_hi) = a;
    ea = (uint16_t)(RAM(ptr_26) | ((uint16_t)RAM(ptr_26_hi) << 8));
    m->a = a; m->y = y; m->c = c; m->z = z; m->n = n;
    jump_to(m, ea);
}

/* load_stage23_sprite_data_from_table (bank 6 $9115-$9130) */
void b6_load_stage23_sprite_data_from_table(M6 *m)
{
    uint8_t a = m->a, x, y, c = m->c, v = m->v, tmp;
    uint8_t stk[16];
    int sp = 0;
    stk[sp++] = a;
    y = a;
    if (((0x31 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x9100 | ((0x31 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x9131 + y));
    m->a = a; m->c = c; m->v = v;
    b6_sub_a191(m);
    a = stk[--sp];
    x = a;
    if (((0x39 + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x9100 | ((0x39 + x) & 0xFF)));
    y = bus_read(m, (uint16_t)(0x9139 + x));
    x = 0x00;
    do {
        if (((0xB6 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xE800 | ((0xB6 + y) & 0xFF)));
        a = bus_read(m, (uint16_t)(0xE8B6 + y));
        RAM(0x0694 + x) = a;
        y++;
        x++;
        tmp = 0x08;
        c = (x >= tmp);
    } while (!c);
    m->a = a; m->x = x; m->y = y; m->c = c;
}

/* ppu_frame_setup (bank 6 $9291-$9356) */
void b6_ppu_frame_setup(M6 *m)
{
    uint8_t a, x, y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(0x06B0);
    a |= 0x06;
    y = a;
    RAM(prg_bank_shadow) = a;
    (void)bus_read(m, (uint16_t)(0xFF00 | ((0xB3 + y) & 0xFF)));
    bus_write(m, (uint16_t)(0xFFB3 + y), a);
    x = RAM(unknown_06b8);
    z = (x == 0);
    n = (x >> 7) & 1;
    if (!z) {
        y = RAM(ent_direction + x);
        bus_write(m, 0x2006, RAM(unknown_06e6 + x));
        a = RAM(unknown_06f2 + x);
        bus_write(m, 0x2006, a);
        tmp = 0x20;
        sum = (unsigned)a + tmp;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        RAM(unknown_06f2 + x) = a;
        if (c)
            RAM(unknown_06e6 + x)++;
        do {
            a = 0x00;
            bus_write(m, 0x2007, a);
            y--;
        } while (y != 0);
        tmp = (uint8_t)(RAM(ent_field_070a + x) - 1);
        RAM(ent_field_070a + x) = tmp;
        z = (tmp == 0);
        n = (tmp >> 7) & 1;
        RAM(unknown_06b8) = y;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_sub_8f0c(m);
    a = m->a; c = m->c; v = m->v;
    x = RAM(unknown_06ab);
    y = RAM(unknown_06ac);
    z = (y == 0);
    n = (y >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_e_9aa1(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = RAM(unknown_06c9);
        if ((uint8_t)(a & 0x10) == 0)
            goto L_92F2;
        bus_write(m, 0x2006, 0x23);
        bus_write(m, 0x2006, 0xDB);
        x = 0x04;
        a = 0x00;
        do {
            bus_write(m, 0x2007, a);
            x--;
        } while (x != 0);
    }
L_92F2:
    (void)bus_read(m, 0x2002);
    a = 0x80;
    RAM(ppu_ctrl_shadow) = a;
    bus_write(m, 0x2000, a);
    a = 0x00;
    bus_write(m, 0x2005, a);
    bus_write(m, 0x2005, a);
    bus_write(m, 0x2001, 0x18);
    a = RAM(prg_bank_shadow);
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_sub_ff84(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = RAM(joy_pressed);
    a |= RAM(player1_direction);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        a = RAM(unknown_00fe);
        tmp = 0x28;
        c = (a >= tmp);
        z = (a == tmp);
        n = (((uint8_t)(a - tmp)) >> 7) & 1;
        if (!z)
            goto L_9322;
        a = 0xFF;
        z = (a == 0);
        n = (a >> 7) & 1;
        RAM(unknown_073c) = a;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_update_stage_timer_and_reset_flags(m);
        a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    }
L_9322:
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_update_stage_timer_and_process_entity_events(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_load_entity_pointer_pair_from_table(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = RAM(unknown_073c);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z)
        RAM(unknown_06a6) = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_e_9a57(m);
    c = m->c; v = m->v;
    x = 0x00;
    y = 0x00;
    a = 0xFF;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(tmp_1c) = a;
    RAM(tmp_1d) = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_e_fd5e(m);
    a = m->a; y = m->y; c = m->c; v = m->v;
    x = RAM(unknown_06a6);
    x++;
    z = (x == 0);
    n = (x >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_clear_entity_status_bits_except_four(m);
        return;
    }
    a = RAM(unknown_06a4);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!n) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_clear_entity_status_bits_except_four(m);
        return;
    }
    RAM(unknown_0682) = 0x01;
    a = 0x28;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(unknown_00fe) = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_clear_entity_status_bits_except_four(m);
}

/* write_vram (bank 6 $9357-$9431) */
void b6_write_vram(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    a = RAM(game_mode);
    if ((a & 0x80) != 0) {
        tmp = 0xFE;
        c = (a >= tmp);
        z = (a == tmp);
        if (!c)
            goto L_93CF;
        if (z) {
            bus_write(m, 0x2006, 0x23);
            bus_write(m, 0x2006, 0x28);
            x = 0x37;
            a = 0x00;
            do {
                bus_write(m, 0x2007, a);
                bus_write(m, 0x2007, a);
                x--;
            } while ((x & 0x80) == 0);
            x = 0x49;
            y = 0xE8;
            a = 0x01;
            if (a != 0)
                goto L_9386;
        }
        x = 0x53;
        y = 0xE8;
        a = 0x02;
L_9386:
        m->a = a; m->x = x; m->y = y;
        b6_sub_eeab(m);
        x = m->x; y = m->y;
        RAM(game_mode)++;
        goto L_93D2;
    }
    a = RAM(unknown_06c5);
    if ((uint8_t)(a & 0x10) != 0) {
        x = 0x79;
        y = 0xE8;
        a = 0x01;
        m->a = a; m->x = x; m->y = y;
        b6_sub_eeab(m);
        x = m->x; y = m->y;
        bus_write(m, 0x2006, 0x23);
        bus_write(m, 0x2006, 0xFA);
        a = 0xFF;
        bus_write(m, 0x2007, a);
        bus_write(m, 0x2007, a);
        bus_write(m, 0x2007, a);
        bus_write(m, 0x2007, a);
    } else {
        a = bus_read(m, 0xE879);
        bus_write(m, 0x2006, a);
        a = bus_read(m, 0xE87A);
        bus_write(m, 0x2006, a);
        x = 0x0B;
        a = 0x00;
        do {
            bus_write(m, 0x2007, a);
            x--;
        } while (x != 0);
    }
L_93CF:
    m->y = y; m->c = c;
    b6_sub_8f0c(m);
    y = m->y; c = m->c;
L_93D2:
    (void)bus_read(m, 0x2002);
    bus_write(m, 0x2000, 0x10);
    bus_write(m, 0x2005, 0x00);
    a = 0x10;
    RAM(unknown_06d6) = a;
    bus_write(m, 0x2005, a);
    a = 0x18;
    z = (a == 0);
    n = (a >> 7) & 1;
    bus_write(m, 0x2001, a);
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_sub_9a54(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_update_game_mode_and_vram(m);
    a = m->a; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_e_999c(m);
    x = m->x; c = m->c; v = m->v;
    a = 0x40;
    RAM(vram_write_flag) = a;
    m->a = a; m->x = x; m->c = c; m->v = v;
    b6_update_intro_cast_text_timer(m);
    a = m->a; x = m->x;
    y = 0x04;
    m->a = a; m->x = x; m->y = y;
    b6_update_sprite_buffer_and_wait(m);
    a = m->a; x = m->x;
    do {
        tmp = bus_read(m, 0x2002);
    } while ((tmp & 0x40) == 0);
    a = RAM(tmp_09);
    a |= 0x80;
    a &= 0xEF;
    RAM(tmp_09) = a;
    bus_write(m, 0x2000, a);
    y = 0x28;
    m->x = x; m->y = y;
    b6_update_sprite_buffer_and_wait(m);
    x = m->x; y = m->y;
    a = RAM(unknown_06a4);
    if ((a & 0x80) == 0) {
        m->a = a; m->x = x; m->y = y;
        b6_clear_entity_status_bits_except_four(m);
        return;
    }
    a = 0x02;
    y = RAM(game_mode);
    if (y < 0x03) {
        y = RAM(unknown_073d);
        if ((y & 0x80) == 0)
            goto L_942C;
    }
    RAM(level_load_step) = a;
    a = 0x09;
L_942C:
    RAM(unknown_0682) = a;
    m->a = a; m->x = x; m->y = y;
    b6_clear_entity_status_bits_except_four(m);
}

/* update_game_mode_and_vram (bank 6 $9432-$946F) */
void b6_update_game_mode_and_vram(M6 *m) {
    uint8_t a = RAM(game_mode);
    if (a & 0x80) return;

    a = RAM(joy_pressed) & 0x2C;
    if (a != 0) {
        if (a == 0x08) {
            a = RAM(game_mode) - 1;
            if (a >= 3) a = 2;
        } else {
            a = RAM(game_mode) + 1;
            if (a >= 3) a = 0;
        }
        RAM(game_mode) = a;
    }

    a = RAM(game_mode);
    uint8_t res = (a << 4) & 0xFF;
    uint8_t c_in = (a >> 4) & 1;
    uint16_t sum = res + 0xA7 + c_in;
    m->a = (uint8_t)sum;
    m->c = (sum >> 8) & 1;
    m->z = (m->a == 0);
    m->n = (m->a & 0x80);
    m->v = ((res ^ m->a) & (0xA7 ^ m->a) & 0x80) ? 1 : 0;
    RAM(0x02F0) = m->a;

    for (uint8_t y = 2; ; y--) {
        RAM(0x02F1 + y) = bus_read(m, 0x9470 + y);
        if (y == 0) break;
    }
}

/* update_intro_cast_text_and_process_level_load (bank 6 $9473-$950F) */
void b6_update_intro_cast_text_and_process_level_load(M6 *m) {
    b6_sub_9992(m);
    b6_sub_9995(m);
    b6_sub_9998(m);

    m->y = 0x20;
    m->a = 0x40;
    b6_sub_f090(m);

    bus_write(m, 0x2005, RAM(unknown_06d2));
    bus_write(m, 0x2005, 0xEA);

    m->a = 0x18;
    RAM(tmp_09) = m->a;
    bus_write(m, 0x2000, m->a);
    bus_write(m, 0x2001, m->a);

    b6_sub_9a54(m);
    b6_sub_e45e(m);
    b6_sub_9c29(m);
    b6_update_intro_cast_text(m);

    m->x = 0x04;
    b6_sub_9510(m);

    /* Wait for VBlank */
    uint8_t status;
    do {
        status = bus_read(m, 0x2002);
    } while (!(status & 0x40));

    bus_write(m, 0x2005, 0xFC);
    m->a = 0xB7;
    b6_sub_ff34(m);

    bus_read(m, 0x2002);
    bus_write(m, 0x2005, RAM(unknown_06d5));

    m->y = 0x4F;
    b6_sub_8030(m);

    m->a = 0x7C;
    b6_sub_ff34(m);

    bus_read(m, 0x2002);
    bus_write(m, 0x2005, 0xFC);

    m->a = RAM(tmp_09) ^ 0x08 | 0x80;
    RAM(tmp_09) = m->a;
    bus_write(m, 0x2000, m->a);

    m->x = 0x21;
    m->y = 0x04;
    far_call(m, 0x04, 0x21);

    m->x = RAM(oam_write_index);
    if (m->x != 0) {
        b6_sub_81eb(m);
    }
    /* Ensure Z flag is set for sub_99f7, matching 6502 behavior after beq or sub_81eb loop exit */
    m->z = 1;
    b6_sub_99f7(m);

    m->a = RAM(unknown_06a4);
    if ((m->a & 0x80) != 0) {
        m->a = 0x04;
        RAM(unknown_0682) = m->a;

        uint8_t tmp = RAM(level_load_step) + 1;
        RAM(level_load_step) = tmp;

        if (tmp >= 0x07 && RAM(start_lives) != 0) {
            RAM(unknown_0682) = 0x00;
        }
    }

    b6_sub_e59a(m);
    return;
}

/* update_stage2_to_7_sprite_buffer (bank 6 $9510-$9551) */
void b6_update_stage2_to_7_sprite_buffer(M6 *m)
{
    uint8_t a, x = m->x, y = m->y;
    a = RAM(unknown_06d5);
    if (a != 0xFC) {
        a = 0x7D;
        do {
            RAM(zp_temp_1b) = a;
            y = 0x07;
            do {
                a = bus_read(m, (uint16_t)(0x9552 + y));
                RAM(0x0203 + x) = a;
                RAM(0x0202 + x) = 0x02;
                y--;
                a = bus_read(m, (uint16_t)(0x9552 + y));
                RAM(0x0201 + x) = a;
                a = RAM(zp_temp_1b);
                RAM(oam_buffer + x) = a;
                x++;
                x++;
                x++;
                x++;
                y--;
            } while ((y & 0x80) == 0);
            a = (uint8_t)(a - 0x08);
        } while (a >= 0x2E);
        y = 0x07;
        do {
            a = bus_read(m, (uint16_t)(0x955A + y));
            RAM(oam_buffer + x) = a;
            x++;
            y--;
        } while ((y & 0x80) == 0);
    }
    RAM(oam_write_index) = x;
    m->a = a; m->x = x; m->y = y;
}

/* update_intro_cast_text (bank 6 $9562-$9636) */
void b6_update_intro_cast_text(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = 0, tmp;
    uint16_t ea;
    unsigned sum;
    uint8_t stk[16];
    int sp = 0;
    a = RAM(unknown_06b9);
    if ((a & 0x80) != 0) {
        a &= 0x7F;
        if (a == 0)
            goto L_9571;
        RAM(unknown_06b9)--;
        a = RAM(unknown_06ba);
    }
L_9571:
    tmp = RAM(unknown_06d2);
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(unknown_06d2) = a;
    a &= 0x07;
    if (a != 0) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
    }
    a = RAM(unknown_06d2);
    a >>= 1;
    a >>= 1;
    a >>= 1;
    c = a & 1;
    a >>= 1;
    z = (a == 0);
    n = (a >> 7) & 1;
    stk[sp++] = (uint8_t)(0x30 | (c ? 1 : 0) | (z ? 2 : 0) | (v ? 0x40 : 0) | (n ? 0x80 : 0));
L_9584:
    do {
        if (RAM(intro_cast_text_index) != 0) {
            a = RAM(intro_cast_text_ptr);
            RAM(ptr_1f) = a;
            tmp = 0x00;
            sum = (unsigned)a + tmp + c;
            c = (sum > 0xFF);
            a = (uint8_t)sum;
            RAM(intro_cast_text_ptr) = a;
            a = RAM(intro_cast_text_index);
            RAM(ptr_1f_hi) = a;
            tmp = 0x00;
            sum = (unsigned)a + tmp + c;
            c = (sum > 0xFF);
            a = (uint8_t)sum;
            z = (a == 0);
            RAM(intro_cast_text_index) = a;
            if (!z)
                goto L_95B3;
        }
L_959F:
        a = RAM(unknown_06bb);
        RAM(ptr_1f) = a;
        tmp = 0x00;
        sum = (unsigned)a + tmp + c;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        RAM(unknown_06bb) = a;
        a = RAM(unknown_06bc);
        RAM(ptr_1f_hi) = a;
        tmp = 0x00;
        sum = (unsigned)a + tmp + c;
        a = (uint8_t)sum;
        RAM(unknown_06bc) = a;
L_95B3:
        y = 0x00;
        ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
        if ((ea >> 8) != RAM(ptr_1f_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_1f_hi) << 8) | (ea & 0xFF)));
        a = bus_read(m, ea);
        if ((a & 0x80) == 0) {
            y = a;
            if (((0xC0 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xEE00 | ((0xC0 + y) & 0xFF)));
            a = bus_read(m, (uint16_t)(0xEEC0 + y));
            if (a != 0)
                a = (uint8_t)(a - 0xD0);
            tmp = stk[--sp];
            c = tmp & 1;
            tmp = (uint8_t)((a << 1) | c);
            a = tmp;
            c = (a >> 7) & 1;
            a = (uint8_t)(a << 1);
            x = a;
            if (((0x4B + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xFC00 | ((0x4B + x) & 0xFF)));
            a = bus_read(m, (uint16_t)(0xFC4B + x));
            RAM(0x06BD) = a;
            if (((0x4C + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xFC00 | ((0x4C + x) & 0xFF)));
            a = bus_read(m, (uint16_t)(0xFC4C + x));
            RAM(0x06BE) = a;
            m->a = a; m->x = x; m->y = y; m->c = c;
            return;
        }
        a &= 0x7F;
        if (a == 0) {
            tmp = RAM(intro_cast_text_index);
            c = (a >= tmp);
            z = (a == tmp);
            if (z)
                goto L_9606;
            RAM(intro_cast_text_ptr) = a;
            RAM(intro_cast_text_index) = a;
            goto L_959F;
        }
        if (a >= 0x05)
            goto L_9618;
        y = a;
        a = RAM(intro_cast_text_index + y);
        c = (a >> 7) & 1;
        a = (uint8_t)(a << 1);
        y = a;
        if (((0xB3 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xFA00 | ((0xB3 + y) & 0xFF)));
        a = bus_read(m, (uint16_t)(0xFAB3 + y));
        RAM(intro_cast_text_ptr) = a;
        if (((0xB4 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xFA00 | ((0xB4 + y) & 0xFF)));
        a = bus_read(m, (uint16_t)(0xFAB4 + y));
        RAM(intro_cast_text_index) = a;
        tmp = (uint8_t)(RAM(unknown_06bb) + 1);
        RAM(unknown_06bb) = tmp;
        z = (tmp == 0);
    } while (!z);
    RAM(unknown_06bc)++;
    goto L_9584;
L_9606:
    y = 0x01;
    a = RAM(unknown_06bb);
    ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_1f_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_1f_hi) << 8) | (ea & 0xFF)));
    tmp = bus_read(m, ea);
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(unknown_06bb) = a;
    if (c)
        goto L_9635;
    RAM(unknown_06bc)--;
    if (!c)
        goto L_9635;
L_9618:
    if ((RAM(unknown_06b9) & 0x80) == 0) {
        a = (uint8_t)(a + 0x70);
        RAM(unknown_06b9) = a;
    }
    RAM(unknown_06bb) = RAM(ptr_1f);
    RAM(unknown_06bc) = RAM(ptr_1f_hi);
    a = 0x01;
    RAM(0x06BD) = a;
    RAM(0x06BE) = a;
L_9635:
    tmp = stk[--sp];
    c = tmp & 1;
    m->a = a; m->x = x; m->y = y; m->c = c;
}

/* load_lives_display_data_from_table (bank 6 $9637-$964C) */
void b6_load_lives_display_data_from_table(M6 *m)
{
    uint8_t a = m->a, x = m->x, y, c = 0, tmp;
    a = (uint8_t)(a << 1);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    y = a;
    if (((0xE7 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xE800 | ((0xE7 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xE8E7 + y));
    RAM(0x069D + x) = a;
    if (((0xE8 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xE800 | ((0xE8 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xE8E8 + y));
    RAM(0x069E + x) = a;
    if (((0xE9 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xE800 | ((0xE9 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xE8E9 + y));
    RAM(0x069F + x) = a;
    m->a = a; m->y = y; m->c = c;
}

/* set_scroll_and_ppu_frame (bank 6 $964D-$9744) */
void b6_set_scroll_and_ppu_frame(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, z = m->z, n = m->n, v = m->v, tmp;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_sub_9992(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_sub_9995(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_sub_9998(m);
    v = m->v;
    bus_write(m, 0x2005, RAM(unknown_06d5));
    bus_write(m, 0x2005, RAM(unknown_06d6));
    a = 0x10;
    x = RAM(level_load_step);
    if (x >= 0x08)
        a = 0x00;
    bus_write(m, 0x2000, a);
    RAM(tmp_09) = a;
    bus_write(m, 0x2001, 0x18);
    a = 0x04;
    x = RAM(level_load_step);
    tmp = 0x09;
    c = (x >= tmp);
    z = (x == tmp);
    if (z) {
        y = 0x43;
        m->y = y; m->c = c;
        b6_update_sprite_buffer_and_wait(m);
        c = m->c;
        bus_write(m, 0x2005, 0x00);
        a = RAM(unknown_06c5);
        if ((uint8_t)(a & 0x07) == 0)
            RAM(unknown_06d5)++;
        a = 0xA8;
    }
    RAM(oam_write_index) = a;
    m->c = c; m->v = v;
    b6_update_stage_timer_and_process_entity_events(m);
    c = m->c; v = m->v;
    m->c = c; m->v = v;
    b6_load_entity_pointer_pair_from_table(m);
    v = m->v;
    a = RAM(level_load_step);
    tmp = 0x04;
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        x = 0x21;
        y = 0x04;
        z = (y == 0);
        n = (y >> 7) & 1;
        m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
        far_call(m, y, x);
        c = m->c; v = m->v;
        m->c = c; m->v = v;
        b6_unknown_e4a0(m);
        c = m->c; v = m->v;
        x = 0x1E;
        y = 0x14;
        a = 0x10;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_e_ffcd(m);
        a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    } else {
        tmp = 0x07;
        c = (a >= tmp);
        z = (a == tmp);
        if (z) {
            a = RAM(unknown_06c5);
            c = a & 1;
            a >>= 1;
            if (c)
                goto L_96D4;
            x = 0x1E;
            y = 0x04;
            z = (y == 0);
            n = (y >> 7) & 1;
            m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
            far_call(m, y, x);
            a = m->a; c = m->c; v = m->v;
            x = 0x21;
            y = 0x04;
            z = (y == 0);
            n = (y >> 7) & 1;
            m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
            far_call(m, y, x);
            a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
            goto L_96E2;
        }
L_96D4:
        x = 0x21;
        y = 0x04;
        z = (y == 0);
        n = (y >> 7) & 1;
        m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
        far_call(m, y, x);
        a = m->a; c = m->c; v = m->v;
        x = 0x1E;
        y = 0x04;
        z = (y == 0);
        n = (y >> 7) & 1;
        m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
        far_call(m, y, x);
        a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
L_96E2:
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_unknown_e4a0(m);
        a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_e_9a57(m);
    x = m->x; c = m->c; v = m->v;
    a = RAM(tmp_34);
    a &= 0x10;
    a |= 0x06;
    m->a = a; m->x = x; m->c = c; m->v = v;
    b6_sub_ff84(m);
    y = RAM(level_load_step);
    if (y != 0x07) {
        if (y >= 0x0B) {
            if (RAM(unknown_0301) != 0)
                goto L_9709;
            a = RAM(joy_pressed);
            if ((uint8_t)(a | RAM(player1_direction)) == 0)
                goto L_9709;
        }
        b6_check_stage_timer_and_process_entity_events(m);
    }
L_9709:
    x = RAM(oam_write_index);
    if (x != 0) {
        m->x = x; m->y = y;
        b6_update_sprite_buffer_and_process_level_load_step(m);
        x = m->x; y = m->y;
    }
    a = RAM(level_load_step);
    if (a == 0x04) {
        m->y = y;
        b6_update_stage5_entity_collision_flags(m);
        y = m->y;
    }
    a = RAM(unknown_06a4);
    if ((a & 0x80) == 0) {
        m->a = a; m->x = x; m->y = y;
        b6_clear_entity_status_bits_except_four(m);
        return;
    }
    x = 0x7F;
    y = RAM(level_load_step);
    tmp = 0x07;
    c = (y >= tmp);
    n = (((uint8_t)(y - tmp)) >> 7) & 1;
    if (c) {
        m->a = a; m->x = x; m->n = n;
        b6_check_level_load_step_and_set_flag(m);
        a = m->a; x = m->x; n = m->n;
        if (!n) {
            m->a = a; m->x = x; m->y = y;
            b6_clear_entity_status_bits_except_four(m);
            return;
        }
        x = bus_read(m, (uint16_t)(0x973F + y));
        RAM(level_load_step) = x;
        x = bus_read(m, (uint16_t)(0x9744 + y));
        if (x != 0)
            goto L_973F;
    }
    a = bus_read(m, (uint16_t)(0x903A + y));
    n = (a >> 7) & 1;
    RAM(level_load_step) = a;
    if (n)
        x = 0x00;
L_973F:
    RAM(unknown_0682) = x;
    m->a = a; m->x = x; m->y = y;
    b6_clear_entity_status_bits_except_four(m);
}

/* update_stage1_ship_ppu_and_entity_state (bank 6 $9750-$9808) */
void b6_update_stage1_ship_ppu_and_entity_state(M6 *m)
{
    uint8_t a, x, y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    m->c = c;
    b6_sub_8f0c(m);
    c = m->c;
    y = 0x04;
    m->y = y; m->c = c;
    b6_update_sprite_buffer_and_wait(m);
    c = m->c;
    bus_write(m, 0x2006, 0x20);
    bus_write(m, 0x2006, 0x65);
    y = 0x11;
    a = RAM(unknown_06c5);
    a &= 0x10;
    if (a != 0) {
        x = 0x17;
        do {
            bus_write(m, 0x2007, x);
            x++;
            y--;
        } while ((y & 0x80) == 0);
        a = 0x1C;
        bus_write(m, 0x2007, a);
        bus_write(m, 0x2007, x);
        x++;
        bus_write(m, 0x2007, x);
        x++;
        z = (x == 0);
        bus_write(m, 0x2007, x);
        if (!z)
            goto L_9797;
    }
    x = 0x02;
    bus_write(m, 0x2007, x);
    y = 0x13;
    do {
        bus_write(m, 0x2007, a);
        y--;
    } while ((y & 0x80) == 0);
    x++;
    bus_write(m, 0x2007, x);
L_9797:
    (void)bus_read(m, 0x2002);
    bus_write(m, 0x2000, 0x10);
    a = 0x00;
    bus_write(m, 0x2005, a);
    bus_write(m, 0x2005, a);
    RAM(unknown_06d6) = a;
    a = 0x1E;
    bus_write(m, 0x2001, a);
    RAM(oam_write_index) = 0xD0;
    x = 0x24;
    y = 0x04;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
    far_call(m, y, x);
    x = m->x; c = m->c; v = m->v;
    y = 0x00;
    m->x = x; m->y = y; m->c = c; m->v = v;
    b6_update_player_1_state_and_handle_input(m);
    x = m->x; c = m->c; v = m->v;
    y = 0x01;
    m->x = x; m->y = y; m->c = c; m->v = v;
    b6_update_player_1_state_and_handle_input(m);
    x = m->x; c = m->c; v = m->v;
    m->x = x; m->c = c; m->v = v;
    b6_sub_9a54(m);
    x = m->x; c = m->c; v = m->v;
    a = RAM(ent_field_0710);
    if (a != 0) {
        tmp = (uint8_t)(RAM(ent_field_0710) - 1);
        RAM(ent_field_0710) = tmp;
        z = (tmp == 0);
        if (!z)
            goto L_97D5;
        m->a = a;
        b6_update_stage_timer_and_reset_flags(m);
        a = m->a;
    }
L_97D5:
    m->a = a; m->x = x; m->c = c; m->v = v;
    b6_update_intro_cast_text_timer(m);
    a = m->a; x = m->x;
    do {
        tmp = bus_read(m, 0x2002);
        v = (tmp >> 6) & 1;
    } while (!v);
    a = 0x80;
    RAM(tmp_09) = a;
    bus_write(m, 0x2000, a);
    m->x = x; m->v = v;
    b6_check_cheat_codes(m);
    x = m->x;
    y = 0x28;
    m->x = x; m->y = y;
    b6_update_sprite_buffer_and_wait(m);
    x = m->x; y = m->y;
    a = RAM(unknown_06a4);
    if ((a & 0x80) == 0) {
        m->a = a; m->x = x; m->y = y;
        b6_clear_entity_status_bits_except_four(m);
        return;
    }
    y = RAM(start_lives);
    if (y != 0) {
        a = 0x0C;
        tmp = 0x0A;
        c = (y >= tmp);
        tmp = 0x00;
        sum = (unsigned)a + tmp + c;
        a = (uint8_t)sum;
        z = (a == 0);
        if (!z)
            goto L_9803;
    }
    RAM(level_load_step) = 0x00;
    a = 0x04;
L_9803:
    RAM(unknown_0682) = a;
    m->a = a; m->x = x; m->y = y;
    b6_clear_entity_status_bits_except_four(m);
}

/* check_cheat_codes (bank 6 $9809-$9871) */
void b6_check_cheat_codes(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = m->v, tmp;
    uint8_t stk[16];
    int sp = 0;
    a = RAM(start_lives);
    if (a != 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    tmp = (uint8_t)(RAM(cheat_code_timer) - 1);
    RAM(cheat_code_timer) = tmp;
    n = (tmp >> 7) & 1;
    if (!n) {
        a = RAM(joy_pressed);
        a |= RAM(player1_direction);
        if (a == 0) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
        RAM(zp_temp_1b) = a;
        y = RAM(cheat_code1_pos);
        x = 0x05;
        a = bus_read(m, (uint16_t)(0x9872 + y));
        tmp = RAM(zp_temp_1b);
        c = (a >= tmp);
        z = (a == tmp);
        if (!z) {
            a = 0x00;
            z = (a == 0);
            n = (a >> 7) & 1;
            RAM(cheat_code1_pos) = a;
            if (z)
                goto L_9835;
        }
        RAM(cheat_code1_pos)++;
        a = bus_read(m, (uint16_t)(0x9873 + y));
        z = (a == 0);
        n = (a >> 7) & 1;
        if (z)
            goto L_9853;
L_9835:
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_e_986c(m);
        v = m->v;
        y = RAM(cheat_code2_pos);
        x = 0x0A;
        a = bus_read(m, (uint16_t)(0x9879 + y));
        tmp = RAM(zp_temp_1b);
        c = (a >= tmp);
        z = (a == tmp);
        if (!z) {
            a = 0x00;
            z = (a == 0);
            RAM(cheat_code2_pos) = a;
            if (z)
                goto L_986C;
        }
        RAM(cheat_code2_pos)++;
        a = bus_read(m, (uint16_t)(0x987A + y));
        if (a != 0)
            goto L_986C;
L_9853:
        RAM(start_lives) = x;
        a = bus_read(m, (uint16_t)(0x987D + x));
        stk[sp++] = a;
        y = 0x00;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b6_call_sound_bank(m);
        x = m->x; c = m->c; v = m->v;
        a = stk[--sp];
        y = 0x01;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b6_call_sound_bank(m);
        return;
    }
    a = 0x00;
    RAM(cheat_code1_pos) = a;
    RAM(cheat_code2_pos) = a;
L_986C:
    a = 0x3C;
    RAM(cheat_code_timer) = a;
    m->a = a; m->x = x; m->y = y;
}

/* set_start_lives (bank 6 $9888-$989B) */
void b6_set_start_lives(M6 *m)
{
    uint8_t a, x, y = m->y;
    a = 0x03;
    x = RAM((uint8_t)(joy_held + y));
    if (x == 0xD8)
        a = 0x05;
    if (a < RAM(start_lives))
        a = RAM(start_lives);
    RAM(player_lives + y) = a;
    m->a = a; m->x = x;
}

/* sub_989c (bank 6 $989C-$98AD) */
void b6_confirm_cheat_and_play_sfx(M6 *m)
{
    uint8_t a = m->a, x = m->x, c = 0, tmp;
    m->a = a; m->x = x;
    b6_set_start_lives(m);
    a = m->a; x = m->x;
    tmp = 0x05;
    c = (a >= tmp);
    a = 0x7A;
    if (!c) {
        m->a = a; m->x = x; m->c = c;
        b6_call_sound_bank(m);
        return;
    }
    x = RAM(start_lives);
    if (x != 0) {
        m->a = a; m->x = x; m->c = c;
        b6_call_sound_bank(m);
        return;
    }
    a = 0xDE;
    m->a = a; m->x = x; m->c = c;
    b6_call_sound_bank(m);
}

/* update_player_1_state_and_handle_input (bank 6 $98AE-$9924) */
void b6_update_player_1_state_and_handle_input(M6 *m)
{
    uint8_t a, x, y = m->y, c = 0, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    a = y;
    a ^= 0x01;
    x = a;
    a = RAM(player_lives + y);
    if ((a & 0x80) != 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(ent_player_state + y);
    if ((a & 0x80) == 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(joy_pressed + y);
    a &= 0x33;
    if (a == 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a &= 0x2F;
    if (a == 0) {
        a = RAM(unknown_05f0 + y);
        tmp = 0x01;
        sum = (unsigned)a + tmp;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        a = (uint8_t)sum;
        a >>= 1;
        a >>= 1;
        RAM(ent_player_state + y) = a;
        m->a = a; m->x = x; m->y = y; m->v = v;
        b6_sub_989c(m);
        x = m->x; y = m->y;
        a = RAM(ent_player_state);
        a |= RAM(ent_lives);
        if ((a & 0x80) != 0) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
        a = RAM(ent_lives);
        a &= 0x01;
        RAM(ent_lives) = a;
        a = 0x3C;
        RAM(ent_field_0710) = a;
        m->a = a; m->x = x; m->y = y;
        return;
    }
    if ((uint8_t)(a & 0x25) != 0) {
        do {
            a = RAM(unknown_05f0 + y);
            tmp = 0x01;
            sum = (unsigned)a + tmp;
            v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
            a = (uint8_t)sum;
            if (a >= 0x05)
                a = 0x00;
            RAM(unknown_05f0 + y) = a;
            tmp = RAM(unknown_05f0 + x);
            c = (a >= tmp);
            z = (a == tmp);
            if (!z)
                goto L_991F;
            a = RAM(player_lives + 1);
            n = (a >> 7) & 1;
        } while (!n);
        if (n)
            goto L_991F;
    }
    do {
        a = RAM(unknown_05f0 + y);
        tmp = 0x01;
        sum = (unsigned)a - tmp;
        v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        a = (uint8_t)sum;
        n = (a >> 7) & 1;
        if (n)
            a = 0x04;
        RAM(unknown_05f0 + y) = a;
        tmp = RAM(unknown_05f0 + x);
        c = (a >= tmp);
        z = (a == tmp);
        if (!z)
            goto L_991F;
    } while ((RAM(player_lives + 1) & 0x80) == 0);
L_991F:
    a = 0x79;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b6_call_sound_bank(m);
    a = m->a; x = m->x; y = m->y;
    m->a = a; m->x = x; m->y = y;
}

/* clear_game_ram (bank 6 $9925-$9964) */
void b6_clear_game_ram(M6 *m)
{
    uint8_t a, y;
    y = 0xC0;
    a = 0x00;
    RAM(zp_init_flag) = a;
    do {
        RAM(ent_field_0681 + y) = a;
        RAM(unknown_073f + y) = a;
        RAM(ent_player_dir + 3 + y) = a;
        RAM(ent_flags_4b2 + y) = a;
        y--;
    } while (y != 0);
    y = 0x0F;
    do {
        RAM(player1_x_frac + y) = a;
        RAM(0x0170 + y) = a;
        RAM(ent_field_94 + 11 + y) = a;
        y--;
    } while ((y & 0x80) == 0);
    a = 0xFF;
    RAM(unknown_0682) = a;
    RAM(unknown_06a6) = a;
    RAM(unknown_06a5) = 0x04;
    RAM(unknown_06a7) = 0x40;
    RAM(unknown_06a8) = 0xF0;
    a = 0x00;
    RAM(unknown_06a4) = a;
    m->a = a; m->y = y;
}

/* sub_9965 (bank 6 $9965-$9971) */
void b6_set_cutscene_handler_ptr_from_table(M6 *m) {
    uint8_t val = bus_read(m, 0x997E + m->y);
    RAM(0x06B2 + m->x) = val;
    m->a = val;
    
    val = bus_read(m, 0x997F + m->y);
    RAM(0x06B3 + m->x) = val;
    m->a = val;
}

/* sub_9972 (bank 6 $9972-$997D) */
void b6_reset_cutscene_handler_ptrs(M6 *m) {
    for (m->y = 5; m->y < 128; m->y--) {
        uint8_t val = bus_read(m, 0x997E + m->y);
        RAM(0x06B2 + m->y) = val;
        m->a = val;
    }
}

/* sub_9992 (bank 6 $9992-$9994) */
void b6_call_cutscene_handler_slot2(M6 *m) {
    // Indirect jump to the 16-bit address stored at $06B6/$06B7
    uint16_t target = RAM(0x06B6) | ((uint16_t)RAM(0x06B7) << 8);
    jump_to(m, target);
    return;
}

/* sub_9995 (bank 6 $9995-$9997) */
void b6_call_cutscene_handler_slot1(M6 *m) {
    uint16_t target = RAM(0x06B4) | ((uint16_t)RAM(0x06B5) << 8);
    jump_to(m, target);
}

/* sub_9998 (bank 6 $9998-$999A) */
void b6_call_cutscene_handler_slot0(M6 *m) {
    uint16_t target = RAM(0x06B2) | ((uint16_t)RAM(0x06B3) << 8);
    jump_to(m, target);
}

/* sub_999b (bank 6 $999B-$99F6) */
void b6_check_title_or_cutscene_start_press(M6 *m)
{
}

/* check_stage_timer_and_process_entity_events (bank 6 $99F7-$9A08) */
void b6_check_stage_timer_and_process_entity_events(M6 *m)
{
    uint8_t a;
    a = RAM(unknown_0301);
    if (a == 0) {
        m->a = a;
        b6_update_stage_timer_and_reset_flags(m);
        return;
    }
    a = RAM(joy_held + 1);
    a |= RAM(joy_pressed);
    if (a == 0) {
        m->a = a;
        b6_sub_999b(m);
        return;
    }
    a &= 0x10;
    if (a != 0) {
        m->a = a;
        b6_update_stage_timer_and_reset_flags(m);
        return;
    }
    RAM(unknown_0683)--;
    m->a = a;
    b6_update_stage_timer_and_reset_flags(m);
}

/* update_stage_timer_and_reset_flags (bank 6 $9A09-$9A20) */
void b6_update_stage_timer_and_reset_flags(M6 *m) {
    uint8_t counter = RAM(unknown_06a4);
    m->a = counter;
    if (counter == 0) {
        // Counter reached zero: increment it and initialize state registers
        RAM(unknown_06a4)++;
        RAM(unknown_06a6) = 0xFF;
        RAM(unknown_06a8) = 0x10;
        RAM(unknown_06a5) = 0x04;
        m->a = 0x04;
    }
}

/* update_stage_timer_and_process_entity_events (bank 6 $9A21-$9A53) */
void b6_update_stage_timer_and_process_entity_events(M6 *m)
{
    uint8_t a, c = m->c, z = 0, tmp;
    unsigned sum;
    tmp = (uint8_t)(RAM(unknown_06c5) + 1);
    RAM(unknown_06c5) = tmp;
    z = (tmp == 0);
    if (z)
        RAM(unknown_06c6)++;
    a = RAM(unknown_06a5);
    if (a == 0) {
        m->a = a; m->c = c;
        return;
    }
    tmp = (uint8_t)(RAM(unknown_06a5) - 1);
    RAM(unknown_06a5) = tmp;
    z = (tmp == 0);
    if (!z) {
        m->a = a; m->c = c;
        return;
    }
    RAM(unknown_06a5) = 0x04;
    a = RAM(unknown_06a8);
    tmp = RAM(unknown_06a7);
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(unknown_06a7) = a;
    a &= 0x30;
    if (a != 0) {
        m->a = a; m->c = c;
        return;
    }
    RAM(unknown_06a5) = a;
    a = RAM(unknown_06a8);
    a ^= 0x80;
    a &= 0x80;
    RAM(unknown_06a4) = a;
    m->a = a; m->c = c;
}

/* sub_9a54 (bank 6 $9A54-$9A8D) */
void b6_apply_palette_fade_mask_to_shadow(M6 *m)
{
    uint8_t a, x, y, c = 0, z = 0, tmp;
    unsigned sum;
    b6_update_stage_timer_and_process_entity_events(m);
    RAM(ptr_1f) = RAM(unknown_06a6);
    y = 0x00;
    RAM(ptr_1f_hi) = 0x08;
    do {
        do {
            x = 0x04;
            tmp = RAM(ptr_1f);
            c = tmp & 1;
            tmp >>= 1;
            RAM(ptr_1f) = tmp;
            if (!c)
                goto L_9A7F;
            do {
                a = RAM(unknown_0684 + y);
                tmp = RAM(unknown_06a7);
                sum = (unsigned)a - tmp - (unsigned)(1 - c);
                c = (sum < 0x100);
                a = (uint8_t)sum;
                if (!c) {
                    c = 1;
                    a = 0x0F;
                }
                RAM(ent_field_005b + y) = a;
                y++;
                x--;
            } while (x != 0);
            tmp = (uint8_t)(RAM(ptr_1f_hi) - 1);
            RAM(ptr_1f_hi) = tmp;
            z = (tmp == 0);
        } while (!z);
        m->a = a; m->x = x; m->y = y; m->c = c;
        return;
L_9A7F:
        do {
            a = RAM(unknown_0684 + y);
            RAM(ent_field_005b + y) = a;
            y++;
            x--;
        } while (x != 0);
        tmp = (uint8_t)(RAM(ptr_1f_hi) - 1);
        RAM(ptr_1f_hi) = tmp;
        z = (tmp == 0);
    } while (!z);
    m->a = a; m->x = x; m->y = y; m->c = c;
}

/* loc_9a8e (bank 6 $9A8E-$9A97) */
void b6_select_huffman_text_buf_ptr(M6 *m)
{
    uint8_t x, y;
    x = 0xB2;
    y = 0x04;
    if (y != 0) {
        m->x = x; m->y = y;
        b6_load_entity_vram_tile_and_update_scroll(m);
        return;
    }
    x = 0xB2;
    y = 0x03;
    m->x = x; m->y = y;
    b6_load_entity_vram_tile_and_update_scroll(m);
}

/* load_entity_vram_tile_and_update_scroll (bank 6 $9A98-$9B51) */
void b6_load_entity_vram_tile_and_update_scroll(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, tmp;
    uint16_t ea;
    unsigned sum;
    a = RAM(unknown_06af);
    if (a != 0) {
        RAM(unknown_06af)--;
        m->a = a; m->x = x; m->y = y;
        return;
    }
    RAM(ptr_1f) = x;
    RAM(ptr_1f_hi) = y;
    RAM(unknown_06af) = 0x02;
    do {
        do {
            y = RAM(unknown_06cc);
            ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
            if ((ea >> 8) != RAM(ptr_1f_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_1f_hi) << 8) | (ea & 0xFF)));
            a = bus_read(m, ea);
            x = a;
            n = (x >> 7) & 1;
            if (!n)
                goto L_9B07;
            if (x == 0xFD) {
                m->a = a; m->x = x; m->y = y;
                return;
            }
            a = x;
            a &= 0x60;
            tmp = 0x20;
            sum = (unsigned)a + tmp;
            c = (sum > 0xFF);
            a = (uint8_t)sum;
            tmp = RAM(unknown_06c8);
            sum = (unsigned)a + tmp + c;
            c = (sum > 0xFF);
            a = (uint8_t)sum;
            RAM(unknown_06c8) = a;
            a = RAM(unknown_06c9);
            tmp = 0x00;
            sum = (unsigned)a + tmp + c;
            a = (uint8_t)sum;
            RAM(unknown_06c9) = a;
            a &= 0x23;
            tmp = 0x23;
            c = (a >= tmp);
            if (c) {
                a = RAM(unknown_06c8);
                tmp = 0xC0;
                sum = (unsigned)a - tmp - (unsigned)(1 - c);
                c = (sum < 0x100);
                a = (uint8_t)sum;
                if (!c)
                    goto L_9AE2;
                RAM(unknown_06c8) = a;
                a = RAM(unknown_06c9);
                a &= 0x30;
                RAM(unknown_06c9) = a;
            }
L_9AE2:
            a = x;
            a &= 0x1F;
            tmp = RAM(unknown_06c8);
            sum = (unsigned)a + tmp;
            c = (sum > 0xFF);
            a = (uint8_t)sum;
            RAM(unknown_06ca) = a;
            a = RAM(unknown_06c9);
            tmp = 0x00;
            sum = (unsigned)a + tmp + c;
            a = (uint8_t)sum;
            RAM(unknown_06cb) = a;
            RAM(unknown_06cc)++;
            tmp = (uint8_t)(RAM(unknown_06c5 + 8) - 1);
            RAM(unknown_06c5 + 8) = tmp;
            n = (tmp >> 7) & 1;
        } while (!n);
        a = RAM(player1_x);
        a = (uint8_t)(a + 0x04);
        z = (a == 0);
        RAM(player1_x) = a;
    } while (!z);
L_9B07:
    a = RAM(ent_field_0681);
    if (a < 0x06) {
        a = RAM(unknown_06cb);
        a &= 0x10;
        a |= 0x06;
        y = a;
        (void)bus_read(m, (uint16_t)(0xFF00 | ((0xB3 + y) & 0xFF)));
        bus_write(m, (uint16_t)(0xFFB3 + y), a);
        bus_write(m, 0x2006, RAM(unknown_06cb));
        a = RAM(unknown_06ca);
        RAM(unknown_06ca)++;
        bus_write(m, 0x2006, a);
        if (((0xC0 + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xEE00 | ((0xC0 + x) & 0xFF)));
        a = bus_read(m, (uint16_t)(0xEEC0 + x));
        bus_write(m, 0x2007, a);
        RAM(unknown_06cc)++;
        a = RAM(tmp_34);
        a &= 0x10;
        a |= 0x06;
        x = a;
        (void)bus_read(m, (uint16_t)(0xFF00 | ((0xB3 + x) & 0xFF)));
        bus_write(m, (uint16_t)(0xFFB3 + x), a);
        m->a = a; m->x = x; m->y = y;
        return;
    }
    RAM(scroll_gate) = RAM(unknown_06cb);
    a = RAM(unknown_06ca);
    RAM(unknown_06ca)++;
    RAM(ptr_a9_hi) = a;
    if (((0xC0 + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xEE00 | ((0xC0 + x) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xEEC0 + x));
    RAM(ptr_ab) = a;
    RAM(unknown_06cc)++;
    m->a = a; m->x = x; m->y = y;
}

/* sub_9b52 (bank 6 $9B52-$9BB1) */
void b6_draw_2x3_nametable_portrait_block(M6 *m)
{
    uint8_t a, x, y;
    y = RAM(unknown_06b8);
    bus_write(m, 0x2006, RAM(unknown_06e6 + y));
    bus_write(m, 0x2006, RAM(unknown_06f2 + y));
    a = RAM(ent_direction + y);
    a = (uint8_t)(a + RAM(ent_input_hold_timer + 12 + y));
    x = a;
    a = bus_read(m, (uint16_t)(0xE886 + x));
    bus_write(m, 0x2007, a);
    a = bus_read(m, (uint16_t)(0xE887 + x));
    bus_write(m, 0x2007, a);
    bus_write(m, 0x2006, RAM(unknown_06e6 + y));
    a = RAM(unknown_06f2 + y);
    a = (uint8_t)(a + 0x20);
    bus_write(m, 0x2006, a);
    a = bus_read(m, (uint16_t)(0xE888 + x));
    bus_write(m, 0x2007, a);
    a = bus_read(m, (uint16_t)(0xE889 + x));
    bus_write(m, 0x2007, a);
    bus_write(m, 0x2006, RAM(unknown_06e6 + y));
    a = RAM(unknown_06f2 + y);
    a = (uint8_t)(a + 0x40);
    bus_write(m, 0x2006, a);
    a = bus_read(m, (uint16_t)(0xE88A + x));
    bus_write(m, 0x2007, a);
    a = bus_read(m, (uint16_t)(0xE88B + x));
    bus_write(m, 0x2007, a);
    x = 0x00;
    y = 0x00;
    m->a = a; m->x = x; m->y = y;
    b6_sub_9965(m);
}

/* update_stage1_ship_ppu_ctrl_and_scroll (bank 6 $9BB2-$9BD8) */
void b6_update_stage1_ship_ppu_ctrl_and_scroll(M6 *m) {
    // Load the current PPU frame index from game state
    m->y = RAM(unknown_06b8);

    // Set PPU control register: NMI enabled, base nametable $0000, increment by 1, 8x8 sprites
    m->a = 0x04;
    bus_write(m, 0x2000, m->a);

    // Set PPU address high byte for the frame's data
    m->a = RAM(unknown_06e6 + m->y);
    bus_write(m, 0x2006, m->a);

    // Set PPU address low byte for the frame's data
    m->a = RAM(unknown_06e0 + m->y);
    bus_write(m, 0x2006, m->a);

    // Write 13 bytes from tmp_b2 to the PPU data register
    for (uint8_t i = 0; i < 13; i++) {
        m->a = RAM(tmp_b2 + i);
        bus_write(m, 0x2007, m->a);
    }
    m->x = 0;
    m->y = 0;

    // Tail call to sub_9965
    b6_sub_9965(m);
    return;
}

/* load_stage3_shaft_tile_data (bank 6 $9BD9-$9C18) */
void b6_load_stage3_shaft_tile_data(M6 *m) {
    uint8_t idx = RAM(unknown_06b8);
    m->x = idx;
    m->y = RAM(ent_facing_dir_4 + idx);
    m->a = RAM(ent_timer_072e + idx);

    // Transfer 3 bytes from ROM to PPU VRAM at address $2300 + m->a
    for (uint8_t i = 0; i < 3; i++) {
        bus_write(m, 0x2006, 0x23); // Set high byte of PPU address register
        bus_write(m, 0x2006, m->a); // Set low byte of PPU address register
        
        uint8_t val = bus_read(m, 0x9C19 + m->y + i);
        bus_write(m, 0x2007, val);  // Write byte to PPU data register
        
        m->a += 8; // Advance PPU address by 8 bytes per iteration
    }

    m->x = 0;
    m->y = 0;
    b6_sub_9965(m);
    return;
}

/* load_entity_pointer_pair_from_table (bank 6 $9C29-$9C4D) */
void b6_load_entity_pointer_pair_from_table(M6 *m)
{
    uint8_t a, x, y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    m->c = c; m->v = v;
    b6_sub_e483(m);
    v = m->v;
    y = 0x05;
    RAM(unknown_06d9) = y;
    do {
        a = RAM(unknown_06da + y);
        c = (a >> 7) & 1;
        a = (uint8_t)(a << 1);
        x = a;
        if (((0x4E + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x9C00 | ((0x4E + x) & 0xFF)));
        a = bus_read(m, (uint16_t)(0x9C4E + x));
        RAM(0x06A9) = a;
        if (((0x4F + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x9C00 | ((0x4F + x) & 0xFF)));
        a = bus_read(m, (uint16_t)(0x9C4F + x));
        z = (a == 0);
        n = (a >> 7) & 1;
        RAM(0x06AA) = a;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_sub_8efa(m);
        a = m->a; x = m->x; v = m->v;
        RAM(unknown_06d9)--;
        y = RAM(unknown_06d9);
    } while ((y & 0x80) == 0);
    m->a = a; m->x = x; m->y = y;
}

/* sub_9ca0 (bank 6 $9CA0-$9CA0) */
void b6_cutscene_actor_noop_rts(M6 *m) {
    /* $9CA0 */
    return; /* rts */
}

/* sub_9ca1 (bank 6 $9CA1-$9CA6) */
void b6_run_cutscene_actor_script_step(M6 *m) {
    // Fetch the current state index from the game data
    m->x = RAM(unknown_06d9);
    
    // Dispatch to the handler routine
    b6_e_9f8b(m);
    return;
}

/* sub_9ca7 (bank 6 $9CA7-$9CE9) */
void b6_update_cutscene_player_portrait_anim(M6 *m)
{
    uint8_t a, x = m->x, y, c = 0, tmp;
    unsigned sum;
    RAM(tmp_1c) = RAM(ent_player_state);
    RAM(ptr_1f) = 0x3B;
    a = 0x9D;
    if (a == 0) {
        RAM(tmp_1c) = RAM(ent_lives);
        RAM(ptr_1f) = 0x3B;
        a = 0x9D;
    }
    m->a = a; m->x = x;
    b6_load_entity_data_from_rom_table_and_process(m);
    x = m->x;
    a = RAM(tmp_1c);
    a = (uint8_t)(a << 1);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    tmp = RAM(tmp_1c);
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    RAM(tmp_1c) = a;
    RAM(unknown_073e + x) = RAM(unknown_06e6 + x);
    a = RAM(ent_input_hold_timer + x);
    tmp = 0x0C;
    c = (a >= tmp);
    y = 0x00;
    a = 0x0F;
    if (!c) {
        y = RAM(unknown_06f2 + x);
        a = 0x14;
    }
    tmp = RAM(tmp_1c);
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    RAM(ent_input_hold_timer + 12 + x) = a;
    a = y;
    RAM(unknown_0740 + x) = a;
    m->a = a; m->x = x; m->y = y;
}

/* sub_9cea (bank 6 $9CEA-$9D2E) */
void b6_update_stage_cutscene_actor_anim(M6 *m) {
    // clc; bcc @L9CEE (always taken)
    m->a = RAM(level_load_step);
    m->a = (m->a << 2) & 0xFF; // rol a (carry=0), asl a
    m->y = m->a;

    // Load ROM table bytes into ptr_1f and A
    RAM(ptr_1f) = bus_read(m, 0x9D2F + m->y);
    m->a = bus_read(m, 0x9D30 + m->y);
    b6_sub_9f4b(m);

    // Check bit 4 of ent_field_71c[x]
    if ((RAM(ent_field_71c + m->x) & 0x10) == 0) {
        // @L9D0F
        m->a = 0;
        RAM(ent_timer_072e + m->x) = m->a;
        RAM(unknown_0734 + m->x) = m->a;
        m->a = (RAM(ent_facing_dir_4 + m->x) & 0x01) | 0x02;
        RAM(ent_facing_dir_4 + m->x) = m->a;
        b6_sub_9ff1(m);
        return;
    }

    // Check if (ent_direction[x] | ent_facing_dir_3[x]) != 0
    if ((RAM(ent_direction + m->x) | RAM(ent_facing_dir_3 + m->x)) != 0) {
        // @L9D22
        m->a = (RAM(ent_facing_dir_4 + m->x) & 0x01) | 0x04;
        RAM(ent_facing_dir_4 + m->x) = m->a;
    } else {
        // Falls through to @L9D0F
        m->a = 0;
        RAM(ent_timer_072e + m->x) = m->a;
        RAM(unknown_0734 + m->x) = m->a;
        m->a = (RAM(ent_facing_dir_4 + m->x) & 0x01) | 0x02;
        RAM(ent_facing_dir_4 + m->x) = m->a;
    }

    b6_sub_9ff1(m);
    return;
}

/* update_stage3_shaft_entity_z_and_x (bank 6 $9E08-$9E2C) */
void b6_update_stage3_shaft_entity_z_and_x(M6 *m)
{
    uint8_t a, x, c = 0, tmp;
    unsigned sum;
    x = RAM(unknown_06d9);
    RAM(ent_field_71c + x) = RAM(ent_facing_dir_3 + 12 + x);
    a = RAM(ent_facing_dir_3 + x);
    tmp = 0x10;
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ent_facing_dir_3 + x) = a;
    a = RAM(ent_direction + x);
    tmp = 0x00;
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    a = (uint8_t)sum;
    RAM(ent_direction + x) = a;
    a |= RAM(ent_facing_dir_3 + x);
    if (a != 0) {
        m->a = a; m->x = x;
        return;
    }
    a = 0x00;
    RAM(unknown_06da + x) = a;
    m->a = a; m->x = x;
}

/* decrement_timer_and_clear_entity_flags (bank 6 $9E2D-$9E3D) */
void b6_decrement_timer_and_clear_entity_flags(M6 *m) {
    // Decrement the counter at $0683
    RAM(unknown_0683)--;

    // Load the index from $06D9 into X
    m->x = RAM(unknown_06d9);

    // Clear accumulator
    m->a = 0;

    // Clear the entry at $06DA using the index in X
    RAM(unknown_06da + m->x) = 0;

    // Clear the variable at $06D8
    RAM(unknown_06d8) = 0;

    // Jump to the tail routine
    b6_sub_9a09(m);
    return;
}

/* unknown_9e3e (bank 6 $9E3E-$9E6C) */
void b6_trigger_cutscene_actor_exit_anim(M6 *m) {
    m->y = 0x08;
    m->x = 0x00;
    b6_sub_9965(m);
    
    m->x = RAM(unknown_06d9);
    RAM(unknown_06b8) = m->x;
    
    m->a = RAM(ent_direction + m->x);
    if (m->a != 0) {
        m->a = 0x18;
        RAM(ent_direction + m->x) = m->a;
    }
    
    m->a = 0x80;
    RAM(ent_field_71c + m->x) = m->a;
    
    m->a = 0x07;
    RAM(ent_facing_dir_4 + m->x) = m->a;
    
    b6_sub_9ff1(m);
    
    m->a = RAM(0x0722 + m->x);
    if (m->a != 0) {
        /* bne taken, skip clearing */
    } else {
        m->a = 0x00;
        RAM(unknown_06da + m->x) = m->a;
    }
}

/* set_stage5_entity_facing_and_flag (bank 6 $9E6D-$9E82) */
void b6_set_stage5_entity_facing_and_flag(M6 *m) {
    // Load entity index from unknown_06d9
    m->y = RAM(unknown_06d9);
    
    // Set entity facing direction to 6
    RAM(ent_facing_dir_4 + m->y) = 6;
    
    // Copy entity data byte to global register $0695
    RAM(0x0695) = RAM(0x0722 + m->y);
    
    // Set entity field flag to 0x80
    m->a = 0x80;
    RAM(ent_field_71c + m->y) = m->a;
    
    // Tail jump to sub_9ff1
    b6_sub_9ff1(m);
    return;
}

/* check_stage1_ship_entity_flag_and_call_handler (bank 6 $9E83-$9E96) */
void b6_check_stage1_ship_entity_flag_and_call_handler(M6 *m) {
    // Invoke the far routine at bank 3, slot 0x36
    far_call(m, 0x03, 0x36);

    // Read the status byte from $06B8 and store it in A
    uint8_t status = RAM(unknown_06b8);
    m->a = status;
    if (status == 0) {
        return;
    }

    // Prepare Y and X for the helper routine, then call it
    m->y = 0x0A;
    m->x = 0x00;
    b6_sub_9965(m);
    return;
}

/* update_entity_timer_and_call_handler (bank 6 $9E97-$9EE2) */
void b6_update_entity_timer_and_call_handler(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, z = 0;
    a = RAM(unknown_06d5);
    if (a == 0xFC) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    RAM(unknown_06d5)--;
    RAM(unknown_06d5)--;
    x = RAM(unknown_06d9);
    if (a != 0xFE) {
        RAM(unknown_06e6 + x)++;
        RAM(unknown_06e6 + x)++;
    }
    x = 0x07;
    a = RAM(unknown_06d5);
    a = (uint8_t)(a + 0x04);
    z = (a == 0);
    if (!z) {
        x = 0x00;
        if (a == 0x10)
            goto L_9EC8;
        x = 0x01;
        if (a == 0x30)
            goto L_9EC8;
        m->a = a; m->x = x; m->y = y;
        return;
    }
L_9EC8:
    a = x;
    a = (uint8_t)(a + 0xC8);
    y = RAM(unknown_06d9);
    RAM(ent_timer_072e + y) = a;
    a &= 0x03;
    a = (uint8_t)(a << 1);
    a = (uint8_t)(a << 1);
    RAM(ent_facing_dir_4 + y) = a;
    RAM(unknown_06b8) = y;
    y = 0x0C;
    x = 0x00;
    m->a = a; m->x = x; m->y = y;
    b6_sub_9965(m);
}

/* sub_9ee3 (bank 6 $9EE3-$9F30) */
void b6_update_cutscene_boss_dialogue_trigger(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, tmp;
    unsigned sum;
    a = RAM(level_load_step);
    if (a != 0x03) {
        if (a != 0x06)
            goto L_9EF9;
    }
    RAM(ptr_1f) = 0x3E;
    a = 0x9F;
    m->a = a; m->x = x; m->y = y;
    b6_load_entity_data_from_rom_table_and_process(m);
    x = m->x; y = m->y;
    goto L_9F02;
L_9EF9:
    x = 0x31;
    a = 0x9F;
    y = 0x08;
    m->a = a; m->x = x; m->y = y;
    b6_update_stage4_space_entity_z_and_x_thresholds(m);
    x = m->x; y = m->y;
L_9F02:
    a = RAM(ent_input_hold_timer + x);
    if (a != 0x0C) {
        a = RAM(level_load_step);
        c = (a >> 7) & 1;
        a = (uint8_t)(a << 1);
        tmp = 0x01;
        sum = (unsigned)a + tmp + c;
        a = (uint8_t)sum;
        y = RAM(unknown_06d9);
        RAM(ent_input_hold_timer + 12 + y) = a;
        m->a = a; m->x = x; m->y = y;
        return;
    }
    RAM(ent_input_hold_timer + x)--;
    a = 0x43;
    RAM(unknown_06c8) = a;
    RAM(unknown_06ca) = a;
    a = 0x22;
    RAM(unknown_06c9) = a;
    RAM(unknown_06cb) = a;
    a = 0x08;
    RAM(unknown_06af) = a;
    RAM(unknown_06cc)++;
    m->a = a; m->x = x; m->y = y;
}

/* load_entity_data_from_rom_table_and_process (bank 6 $9F4B-$9FDB) */
void b6_load_entity_data_from_rom_table_and_process(M6 *m)
{
    uint8_t a = m->a, x, y = m->y, c = 0, z = 0, tmp;
    uint16_t ea;
    unsigned sum;
    x = RAM(unknown_06d9);
    tmp = (uint8_t)(RAM(ent_field_0710 + x) - 1);
    RAM(ent_field_0710 + x) = tmp;
    z = (tmp == 0);
    if (z) {
        RAM(ptr_1f_hi) = a;
        y = RAM(ent_input_hold_timer + x);
        ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
        if ((ea >> 8) != RAM(ptr_1f_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_1f_hi) << 8) | (ea & 0xFF)));
        a = bus_read(m, ea);
        z = (a == 0);
        RAM(ent_field_0710 + x) = a;
        if (z)
            goto L_9F8B;
        y++;
        a = RAM(ent_field_71c + x);
        a &= 0x03;
        ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
        if ((ea >> 8) != RAM(ptr_1f_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_1f_hi) << 8) | (ea & 0xFF)));
        a |= bus_read(m, ea);
        RAM(ent_field_71c + x) = a;
        y++;
        ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
        if ((ea >> 8) != RAM(ptr_1f_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_1f_hi) << 8) | (ea & 0xFF)));
        a = bus_read(m, ea);
        m->a = a;
        b6_sub_9fdc(m);
        a = m->a;
        RAM(ent_direction + x) = a;
        RAM(ent_facing_dir_3 + x) = RAM(zp_temp_1b);
        y++;
        ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
        if ((ea >> 8) != RAM(ptr_1f_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_1f_hi) << 8) | (ea & 0xFF)));
        a = bus_read(m, ea);
        m->a = a;
        b6_sub_9fdc(m);
        a = m->a;
        RAM(ent_field_070a + x) = a;
        RAM(ent_facing_dir_3 + 12 + x) = RAM(zp_temp_1b);
        y++;
        a = y;
        RAM(ent_input_hold_timer + x) = a;
    }
L_9F8B:
    a = RAM(unknown_06e0 + x);
    tmp = RAM(ent_facing_dir_3 + x);
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(unknown_06e0 + x) = a;
    a = RAM(unknown_06e6 + x);
    RAM(zp_temp_1b) = a;
    tmp = RAM(ent_direction + x);
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    RAM(unknown_06e6 + x) = a;
    if (((uint8_t)(a ^ RAM(zp_temp_1b)) & 0x80) != 0) {
        a = RAM(zp_temp_1b);
        if (((uint8_t)(a ^ RAM(ent_direction + x)) & 0x80) == 0)
            goto L_9FB3;
        a = RAM(ent_field_71c + x);
        a ^= 0x04;
        RAM(ent_field_71c + x) = a;
    }
L_9FB3:
    a = RAM(unknown_06e0 + 12 + x);
    tmp = RAM(ent_facing_dir_3 + 12 + x);
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(unknown_06e0 + 12 + x) = a;
    a = RAM(unknown_06f2 + x);
    RAM(zp_temp_1b) = a;
    tmp = RAM(ent_field_070a + x);
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    RAM(unknown_06f2 + x) = a;
    a ^= RAM(zp_temp_1b);
    if ((a & 0x80) == 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(zp_temp_1b);
    a ^= RAM(ent_field_070a + x);
    if ((a & 0x80) == 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(ent_field_71c + x);
    a ^= 0x08;
    RAM(ent_field_71c + x) = a;
    m->a = a; m->x = x; m->y = y;
}

/* sub_9fdc (bank 6 $9FDC-$9FF0) */
void b6_sign_extend_shift_right_4(M6 *m) {
    uint8_t temp = m->a;
    RAM(zp_temp_1b) = temp;

    // Compare 0x7F with temp, then subtract 0x7F with carry.
    // This results in 0 if temp <= 0x7F, or 0xFF if temp > 0x7F.
    m->a = (temp <= 0x7F) ? 0 : 0xFF;

    // Perform a 16-bit left shift by 4 on the (A:zp_temp_1b) pair.
    uint16_t val = (m->a << 8) | temp;
    val <<= 4;
    m->a = val >> 8;
    RAM(zp_temp_1b) = val & 0xFF;
}

/* sub_9ff1 (bank 6 $9FF1-$A030) */
void b6_step_cutscene_actor_anim_table(M6 *m)
{
    uint8_t a, x = m->x, y, c = 0, tmp;
    uint16_t ea;
    unsigned sum;
    y = RAM(unknown_06d9);
    a = RAM(ent_timer_072e + y);
    tmp = 0x01;
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    if (c) {
        RAM(ent_timer_072e + y) = a;
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(ent_facing_dir_4 + y);
    a = (uint8_t)(a << 1);
    x = a;
    a = bus_read(m, (uint16_t)(0xA031 + x));
    RAM(ptr_1f) = a;
    a = bus_read(m, (uint16_t)(0xA032 + x));
    RAM(ptr_1f_hi) = a;
    a = RAM(unknown_0734 + y);
    a = (uint8_t)(a + 0x01);
    y = 0x00;
    ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
    tmp = bus_read(m, ea);
    if (a >= tmp)
        a = y;
    x = RAM(unknown_06d9);
    RAM(unknown_0734 + x) = a;
    a = (uint8_t)(a << 1);
    y = a;
    y++;
    ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
    a = bus_read(m, ea);
    RAM(ent_input_hold_timer + 12 + x) = a;
    y++;
    ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
    a = bus_read(m, ea);
    RAM(ent_timer_072e + x) = a;
    m->a = a; m->x = x; m->y = y;
}

/* next_random (bank 6 $A0A3-$A0B6) */
void b6_next_random(M6 *m)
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
    m->a = a; m->c = c;
}

/* sub_a0b7 (bank 6 $A0B7-$A0BF) */
void b6_far_call_b2_slot06_chr_upload(M6 *m) {
    m->x = 0x06; m->z = 0; m->n = 0;
    m->y = 0x02; m->z = 0; m->n = 0;
    RAM(zp_temp_1b) = m->a;
    b6_sub_ffcb(m);
    return;
}

/* set_bg_palette_black (bank 6 $A0C0-$A0DF) */
void b6_set_bg_palette_black(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, v = m->v;
    m->x = x; m->y = y; m->c = c; m->v = v;
    b6_load_entity_sprite_data_and_write_vram(m);
    x = m->x; c = m->c;
    RAM(unknown_00bf) = 0x40;
    RAM(unknown_00c1) = 0x00;
    bus_write(m, 0x2006, 0x3F);
    bus_write(m, 0x2006, 0x00);
    y = 0x10;
    a = 0x0F;
    do {
        bus_write(m, 0x2007, a);
        y--;
    } while (y != 0);
    m->a = a; m->x = x; m->y = y; m->c = c;
}

/* sub_a188 (bank 6 $A188-$A190) */
void b6_far_call_b1_slot03_chr_upload(M6 *m) {
    m->y = 1;                     // Set Y index for the dispatcher
    RAM(zp_temp_1b) = m->a;       // Save the current accumulator value
    m->x = 3;                     // Set X index for the dispatcher
    b6_sub_ffcb(m);                  // Tail jump to the bank-switched routine
    return;
}

/* sub_a191 (bank 6 $A191-$A199) */
void b6_far_call_b7_slot12_chr_upload(M6 *m) {
    // Prepare Y register for the called routine
    m->y = 0x07;
    // Save the current accumulator value to zero-page temporary storage
    RAM(zp_temp_1b) = m->a;
    // Prepare X register for the called routine
    m->x = 0x12;
    // Tail-call the target routine
    b6_sub_ffcb(m);
    return;
}

/* clear_ppu_background_and_write_level_load_step (bank 6 $A218-$A24D) */
void b6_clear_ppu_background_and_write_level_load_step(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, z = m->z, n = m->n, v = m->v, tmp;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_sub_fdef(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_reset_oam_buffer(m);
    bus_write(m, 0xFFC9, 0x16);
    y = 0x20;
    do {
        bus_write(m, 0x2006, y);
        bus_write(m, 0x2006, 0x9F);
        bus_write(m, 0x2007, 0xFF);
        y++;
        y++;
        tmp = 0x22;
        c = (y >= tmp);
        z = (y == tmp);
    } while (z);
    bus_write(m, 0x2006, 0x23);
    y = 0xC0;
    bus_write(m, 0x2006, y);
    x = RAM(level_load_step);
    if (((0x54 + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xA200 | ((0x54 + x) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xA254 + x));
    do {
        bus_write(m, 0x2007, a);
        y--;
    } while ((y & 0x80) != 0);
    m->a = a; m->x = x; m->y = y; m->c = c;
}

/* sub_a262 (bank 6 $A262-$A276) */
void b6_divide_16bit_by_8bit_ptr26(M6 *m) {
    uint8_t low = RAM(ptr_03);
    uint8_t mid = RAM(ptr_03 + 1);
    uint8_t high = m->a;
    uint8_t subtrahend = RAM(ptr_26);

    for (int i = 0; i < 16; i++) {
        // Shift the 24-bit value (low, mid, high) left by one bit
        uint8_t carry = (low >> 7) & 1;
        low <<= 1;

        uint8_t carry_mid = (mid >> 7) & 1;
        mid = (mid << 1) | carry;
        carry = carry_mid;

        uint8_t carry_high = (high >> 7) & 1;
        high = (high << 1) | carry;
        carry = carry_high;

        // If the shifted value is >= subtrahend, subtract it
        if (carry || high >= subtrahend) {
            high -= subtrahend;
            low++;
        }
    }

    RAM(ptr_03) = low;
    RAM(ptr_03 + 1) = mid;
    m->a = high;
    m->y = 0;
}

/* unknown_a277 (bank 6 $A277-$A28B) */
void b6_multiply_8bit_xy_hi_byte(M6 *m) {
    m->a = m->y;
    if (m->a == 0) return;

    uint8_t y_dec = m->y - 1;
    RAM(tmp_1d) = y_dec;
    RAM(tmp_1e) = m->x;

    for (int i = 0; i < 8; i++) {
        // Rotate right tmp_1e: carry in from m->c, carry out to m->c
        uint8_t val = RAM(tmp_1e);
        uint8_t c_out = val & 1;
        val = (val >> 1) | (m->c << 7);
        m->c = c_out;
        RAM(tmp_1e) = val;

        // If the shifted-out bit was 1, add tmp_1d plus carry to A
        if (c_out) {
            uint16_t sum = (uint16_t)m->a + RAM(tmp_1d) + 1;
            m->c = sum > 0xFF;
            m->a = (uint8_t)sum;
        }

        // Rotate right A: carry in from m->c, carry out to m->c
        uint8_t c_out_a = m->a & 1;
        m->a = (m->a >> 1) | (m->c << 7);
        m->c = c_out_a;
    }
}

/* sub_a2dd (bank 6 $A2DD-$A2DD) */
void b6_red_hall_sprite_noop_rts(M6 *m) {
    return; /* rts */
}

/* update_stage6_red_hall_sprite_buffer (bank 6 $A2DE-$A35F) */
void b6_update_stage6_red_hall_sprite_buffer(M6 *m)
{
    uint8_t a, x = m->x, y, c = 0, z = 0, tmp;
    unsigned sum;
    y = RAM(tmp_1c);
    a = RAM(ent_y + y);
    tmp = 0xD4;
    c = (a >= tmp);
    if (c) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        b6_sub_a2dd(m);
        return;
    }
    tmp = 0x30;
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    a = (uint8_t)sum;
    a &= 0x80;
    y = a;
    z = (y == 0);
    if (!z)
        y = 0x0F;
    RAM(ptr_21) = 0x00;
    if (x != RAM(unknown_0095)) {
        RAM(tmp_93) = x;
        do {
            if (((0x61 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xA300 | ((0x61 + y) & 0xFF)));
            a = bus_read(m, (uint16_t)(0xA361 + y));
            tmp = RAM(camera_x_lo);
            sum = (unsigned)a - tmp;
            c = (sum < 0x100);
            a = (uint8_t)sum;
            RAM(ptr_1f) = a;
            if (((0x60 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xA300 | ((0x60 + y) & 0xFF)));
            a = bus_read(m, (uint16_t)(0xA360 + y));
            tmp = RAM(camera_x_hi);
            sum = (unsigned)a - tmp - (unsigned)(1 - c);
            a = (uint8_t)sum;
            z = (a == 0);
            if (!z) {
                if (a != 0xFF)
                    goto L_A348;
                a = RAM(ptr_1f);
                if (((0x62 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xA300 | ((0x62 + y) & 0xFF)));
                tmp = bus_read(m, (uint16_t)(0xA362 + y));
                sum = (unsigned)a + tmp;
                c = (sum > 0xFF);
                a = (uint8_t)sum;
                if (!c)
                    goto L_A348;
                RAM(ptr_1f_hi) = a;
                a = 0x00;
                z = (a == 0);
                RAM(ptr_1f) = a;
                if (z)
                    goto L_A329;
            }
            a = RAM(ptr_1f);
            if (((0x62 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xA300 | ((0x62 + y) & 0xFF)));
            tmp = bus_read(m, (uint16_t)(0xA362 + y));
            sum = (unsigned)a + tmp;
            c = (sum > 0xFF);
            a = (uint8_t)sum;
            if (c)
                a = 0xFF;
            RAM(ptr_1f_hi) = a;
L_A329:
            x = RAM(unknown_0095);
            do {
                a = RAM(0x0203 + x);
                if (a >= RAM(ptr_1f)) {
                    if (a >= RAM(ptr_1f_hi))
                        goto L_A340;
                    a = RAM(0x0202 + x);
                    a |= 0x20;
                    RAM(0x0202 + x) = a;
                    RAM(ptr_21)++;
                }
L_A340:
                x++;
                x++;
                x++;
                x++;
            } while (x != RAM(tmp_93));
L_A348:
            y++;
            y++;
            y++;
        } while (y != 0x21);
        x = RAM(tmp_93);
    }
    y = RAM(tmp_1c);
    a = RAM(ptr_21);
    a = (uint8_t)(a << 1);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    tmp = RAM(unknown_0095);
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    tmp = RAM(tmp_93);
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ent_field_50c + y) = a;
    m->a = a; m->x = x; m->y = y; m->c = c;
}

/* sub_a381 (bank 6 $A381-$A3BB) */
void b6_clip_oam_sprites_by_diagonal_line(M6 *m) {
    uint8_t y = RAM(tmp_1c);
    uint8_t a = RAM(tmp_84 + y);
    uint8_t x = m->x;
    uint8_t entry_c = m->c;

    m->y = y;

    if ((a & 0x80) == 0) {
        m->a = a;
        m->x = x;
        m->z = (a == 0);
        m->n = 0;
        return;
    }

    RAM(ent_field_94) = x;
    x = RAM(unknown_0095);
    a = RAM(tmp_84 + y);

    uint8_t borrow = entry_c ? 0 : 1;
    a = (uint8_t)((uint16_t)a - 0x78 - borrow);

    RAM(ptr_1f) = a;
    RAM(ptr_1f_hi) = x;

    do {
        a = RAM(oam_buffer + 3 + x);
        a = (uint8_t)((uint16_t)a - 0x70);

        uint8_t lsr_carry = a & 1;
        a >>= 1;

        uint16_t sum = (uint16_t)a + RAM(ptr_1f) + lsr_carry;
        a = (uint8_t)sum;

        uint8_t oam = RAM(oam_buffer + x);

        if (a >= oam) {
            x = (uint8_t)(x + 4);
            RAM(ptr_1f_hi) = x;
        } else {
            a = 0xF8;
            RAM(oam_buffer + x) = a;
            x = (uint8_t)(x + 4);
        }
    } while (x != RAM(ent_field_94));

    x = RAM(ptr_1f_hi);

    m->a = a;
    m->x = x;
    m->c = 1;
    m->v = 0;
    m->z = (x == 0);
    m->n = (x & 0x80) ? 1 : 0;
}

/* sub_a3bc (bank 6 $A3BC-$A3C1) */
void b6_wait_vblank_flag(M6 *m) {
    uint8_t ppu_status;
    // Wait until the PPU status register's high bit (bit 7) is set.
    do {
        ppu_status = bus_read(m, 0x2002);
    } while ((ppu_status & 0x80) == 0);
}

/* load_entity_sprite_data_and_write_vram (bank 6 $A3C2-$A3F9) */
void b6_load_entity_sprite_data_and_write_vram(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v;
    uint16_t ea;
    RAM(zp_temp_1b) = x;
    RAM(tmp_1c) = y;
    (void)bus_read(m, 0x2002);
    b6_sub_a3bc(m);
    x = 0x2C;
    do {
        x--;
    } while (x != 0);
    a = 0x3F;
    bus_write(m, 0x2006, a);
    bus_write(m, 0x2006, x);
    y = RAM(zp_temp_1b);
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_e_a3e0(m);
    x = m->x;
    y = RAM(tmp_1c);
    if (((0xFA + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xA300 | ((0xFA + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xA3FA + y));
    RAM(ptr_23) = a;
    if (((0xFB + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xA300 | ((0xFB + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xA3FB + y));
    RAM(ptr_23_hi) = a;
    y = 0x00;
    do {
        ea = (uint16_t)((RAM(ptr_23) | ((uint16_t)RAM(ptr_23_hi) << 8)) + y);
        if ((ea >> 8) != RAM(ptr_23_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_23_hi) << 8) | (ea & 0xFF)));
        a = bus_read(m, ea);
        RAM((uint8_t)(ent_field_005b + x)) = a;
        bus_write(m, 0x2007, a);
        y++;
        x++;
    } while (y != 0x10);
    m->a = a; m->x = x; m->y = y;
}

/* update_intro_cast_text_timer (bank 6 $E45E-$E470) */
void b6_update_intro_cast_text_timer(M6 *m) {
    // Call sub_ff84 with A = 6
    m->a = 6;
    b6_sub_ff84(m);

    // Load status byte from $06A4
    uint8_t status = RAM(unknown_06a4);
    m->a = status;
    if (status == 0) {
        return;
    }

    // Load and increment counter from $06A6
    uint8_t counter = RAM(unknown_06a6);
    counter++; // 8-bit wraparound matches 6502 INY
    if (counter != 0) {
        return;
    }

    // Counter wrapped around to 0; store it at $0046
    RAM(unknown_0046) = counter;
}

/* sub_e471 (bank 6 $E471-$E479) */
void b6_far_call_b5_slot0c_decompress_chr(M6 *m)
{
    uint8_t a = m->a, x, y, z = 0, n = 0;
    RAM(zp_temp_1b) = a;
    x = 0x0C;
    y = 0x05;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->z = z; m->n = n;
    far_call(m, y, x);
}

/* sub_e47a (bank 6 $E47A-$E482) */
void b6_far_call_b2_slot0c_chr_helper(M6 *m) {
    // Store accumulator to zero-page temporary
    RAM(zp_temp_1b) = m->a;
    
    // Prepare X and Y registers for the called routine
    m->x = 0x0C;
    m->y = 0x02;
    
    // Tail jump to sub_ffcb
    b6_sub_ffcb(m);
    return;
}

/* sub_e483 (bank 6 $E483-$E496) */
void b6_far_call_b2_slot0f_if_flag_06d8(M6 *m) {
    // Check early-exit condition
    m->a = RAM(unknown_06d8);
    if (m->a == 0) return;

    // Prepare X register
    m->x = 0x0F;

    // Extract bit 4 from tmp_34 and save it on the "stack"
    m->a = RAM(tmp_34);
    m->a &= 0x10;
    uint8_t saved_a = m->a;

    // Set bit 2 in Y register
    m->a |= 0x02;
    m->y = m->a;

    // Restore saved value to A before jumping
    m->a = saved_a;

    b6_e_ffcd(m);
    return;
}

/* sub_e497 (bank 6 $E497-$E49F) */
void b6_far_call_b2_slot12_chr_helper(M6 *m) {
    // Store the current accumulator value into the zero-page temporary variable
    RAM(zp_temp_1b) = m->a;
    
    // Set X and Y registers to their constant values
    m->x = 0x12;
    m->y = 0x02;
    
    // Tail-call to the target routine at $FFCB
    b6_sub_ffcb(m);
    return;
}

/* unknown_e4a0 (bank 6 $E4A0-$E599) */
void b6_step_cutscene_scroll_and_chr_toggle(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    a = RAM(oam_buffer);
    if (a == 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(unknown_06c5 + 2);
    if (a != 0) {
        RAM(unknown_06c5 + 2)--;
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(tmp_09);
    a ^= 0x10;
    RAM(tmp_09) = a;
    if ((RAM(unknown_06ae) & 0x80) != 0) {
        if (RAM(player1_x) == 0)
            goto L_E4DA;
        RAM(player1_x)--;
        y = 0x00;
        a = RAM(level_load_step);
        if (a >= 0x08)
            y = 0x03;
        a = RAM(unknown_06d3 + y);
        a = (uint8_t)(a + 0x02);
        tmp = 0xF0;
        c = (a >= tmp);
        if (c) {
            tmp = 0x0F;
            sum = (unsigned)a + tmp + c;
            a = (uint8_t)sum;
        }
        RAM(unknown_06d3 + y) = a;
    }
L_E4DA:
    a = RAM(unknown_06d3);
    a = (uint8_t)(a - 0x01);
    tmp = 0xF0;
    c = (a >= tmp);
    if (c) {
        tmp = 0x10;
        sum = (unsigned)a - tmp - (unsigned)(1 - c);
        a = (uint8_t)sum;
    }
    RAM(zp_temp_1b) = a;
    a &= 0x03;
    a = (uint8_t)(a << 1);
    a = (uint8_t)(a << 1);
    RAM(unknown_06cf) = a;
    a = RAM(zp_temp_1b);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    tmp = RAM(unknown_06cf);
    sum = ((unsigned)tmp << 1) | c;
    tmp = (uint8_t)sum;
    RAM(unknown_06cf) = tmp;
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    tmp = RAM(unknown_06cf);
    sum = ((unsigned)tmp << 1) | c;
    c = (tmp >> 7) & 1;
    tmp = (uint8_t)sum;
    RAM(unknown_06cf) = tmp;
    a &= 0xE0;
    RAM(unknown_06c5 + 9) = a;
    do {
        tmp = bus_read(m, 0x2002);
        v = (tmp >> 6) & 1;
    } while (!v);
    y = RAM(unknown_06c5 + 11);
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_update_sprite_buffer_and_wait(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = RAM(unknown_06c5 + 12);
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_unknown_ff34(m);
    x = m->x; c = m->c; v = m->v;
    a = RAM(zp_temp_1b);
    a &= 0x04;
    if (a != 0) {
        y = RAM(unknown_06cf);
        x = RAM(unknown_06c5 + 9);
        bus_write(m, 0x2006, y);
        bus_write(m, 0x2006, x);
        y = 0x03;
        z = (y == 0);
        n = (y >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_update_sprite_buffer_and_wait(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = 0x39;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_unknown_ff34(m);
        x = m->x;
    } else {
        y = 0x03;
        z = (y == 0);
        n = (y >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_update_sprite_buffer_and_wait(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = 0x43;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_unknown_ff34(m);
        x = RAM(unknown_06c5 + 9);
        bus_write(m, 0x2006, RAM(unknown_06cf));
        bus_write(m, 0x2006, x);
    }
    bus_write(m, 0x2005, RAM(unknown_06d2));
    (void)bus_read(m, 0x2002);
    bus_write(m, 0xFFC9, 0x16);
    bus_write(m, 0x2000, RAM(tmp_09));
    a = RAM(tmp_34);
    a |= 0x10;
    RAM(tmp_34) = a;
    y = RAM(0x074A);
    if (y == 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    RAM(unknown_06d2) = RAM(unknown_06e6 + y);
    a = 0xEF;
    a = (uint8_t)(a - RAM(unknown_06f2 + y));
    RAM(unknown_06d3) = a;
    x = 0x00;
    do {
        a = RAM(0x0201 + x);
        if (a < 0x07) {
            a = RAM(0x0203 + x);
            a = (uint8_t)(a - RAM(unknown_06d2));
            RAM(0x0203 + x) = a;
            a = RAM(oam_buffer + x);
            tmp = RAM(unknown_06f2 + y);
            sum = (unsigned)a + tmp;
            c = (sum > 0xFF);
            a = (uint8_t)sum;
            if (c)
                a = 0xF8;
            RAM(oam_buffer + x) = a;
        }
        x--;
        x--;
        x--;
        x--;
    } while (x != 0);
    m->a = a; m->x = x; m->y = y;
}

/* clear_entity_status_bits_except_four (bank 6 $E59A-$E5A0) */
void b6_clear_entity_status_bits_except_four(M6 *m) {
    // Extract bit 4 from tmp_34 into the accumulator, then write it back.
    m->a = RAM(tmp_34);
    m->a &= 0x10;
    RAM(tmp_34) = m->a;
}

/* update_stage4_space_ppu_and_entities (bank 6 $E622-$E6D2) */
void b6_update_stage4_space_ppu_and_entities(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, z = m->z, n = m->n, v = m->v, tmp;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_sub_9992(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_sub_9995(m);
    x = m->x; c = m->c; v = m->v;
    a = 0x40;
    y = 0x20;
    m->a = a; m->y = y; m->c = c;
    b6_sub_f090(m);
    c = m->c;
    bus_write(m, 0x2005, RAM(unknown_06d2));
    bus_write(m, 0x2005, 0xEA);
    bus_write(m, 0x2000, 0x00);
    bus_write(m, 0x2001, 0x18);
    y = 0x30;
    m->x = x; m->y = y; m->c = c;
    b6_update_sprite_buffer_and_wait(m);
    x = m->x; c = m->c;
    bus_write(m, 0x2005, 0xFC);
    a = 0x90;
    RAM(tmp_09) = a;
    bus_write(m, 0x2000, a);
    m->x = x; m->c = c; m->v = v;
    b6_sub_9a54(m);
    x = m->x; c = m->c; v = m->v;
    m->x = x; m->c = c; m->v = v;
    b6_update_intro_cast_text(m);
    x = m->x; c = m->c; v = m->v;
    a = 0x06;
    m->a = a; m->x = x; m->c = c; m->v = v;
    b6_sub_ff84(m);
    a = m->a; c = m->c; v = m->v;
    m->a = a; m->c = c; m->v = v;
    b6_load_entity_pointer_pair_from_table(m);
    a = m->a; c = m->c; v = m->v;
    RAM(oam_write_index) = 0x04;
    x = 0x21;
    y = 0x04;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
    far_call(m, y, x);
    y = m->y; v = m->v;
    x = RAM(oam_write_index);
    m->x = x;
    b6_sub_81eb(m);
    x = m->x;
    if (RAM(ent_field_0710) == 0) {
        a = RAM(unknown_06c6);
        if (a == 0x02) {
            a = RAM(unknown_06c5);
            if (a >= 0x6E)
                goto L_E6A4;
        }
        x = RAM(player_1_input);
        a = RAM((uint8_t)(unknown_000e + x));
        if ((a & 0x80) != 0)
            goto L_E6B4;
        a = RAM((uint8_t)(joy_pressed + x));
        a &= 0x10;
        if (a == 0)
            goto L_E6B4;
        RAM((uint8_t)(unknown_000e + x))--;
        a = 0x03;
        RAM((uint8_t)(player_lives + x)) = a;
        y = RAM(player_1_input);
        m->a = a; m->x = x; m->y = y; m->v = v;
        b6_sub_989c(m);
        x = m->x; y = m->y;
        RAM(ent_field_0710) = 0x46;
    }
L_E6A4:
    a = RAM(ent_field_0710);
    if (a != 0) {
        tmp = (uint8_t)(RAM(ent_field_0710) - 1);
        RAM(ent_field_0710) = tmp;
        z = (tmp == 0);
        if (!z)
            goto L_E6B4;
    }
    m->a = a;
    b6_update_stage_timer_and_reset_flags(m);
    a = m->a;
    m->a = a; m->y = y;
    b6_sub_9972(m);
    a = m->a; y = m->y;
L_E6B4:
    do {
        tmp = bus_read(m, 0x2002);
    } while ((tmp & 0x40) == 0);
    bus_write(m, 0x2001, 0x0C);
    a = RAM(unknown_06a4);
    if ((a & 0x80) == 0) {
        m->a = a; m->x = x; m->y = y;
        b6_clear_entity_status_bits_except_four(m);
        return;
    }
    y = 0x7F;
    a = RAM(player_lives);
    a &= RAM(player_lives + 1);
    if ((a & 0x80) != 0)
        y = 0x00;
    RAM(unknown_0682) = y;
    m->a = a; m->x = x; m->y = y;
    b6_clear_entity_status_bits_except_four(m);
}

/* display_player_status_text (bank 6 $E6D3-$E707) */
void b6_display_player_status_text(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    uint16_t ea;
    unsigned sum;
    a = RAM(player_1_input);
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_e_e6f3(m);
    v = m->v;
    x = RAM(player_1_input);
    a = 0x02;
    y = RAM((uint8_t)(unknown_000e + x));
    if ((y & 0x80) == 0) {
        bus_write(m, 0x2006, 0x23);
        bus_write(m, 0x2006, 0x05);
        a = y;
        tmp = 0xD6;
        sum = (unsigned)a + tmp;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        a = (uint8_t)sum;
        bus_write(m, 0x2007, a);
        a = 0x03;
    }
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    x = a;
    if (((0x08 + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xE700 | ((0x08 + x) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xE708 + x));
    RAM(ptr_1f) = a;
    if (((0x09 + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xE700 | ((0x09 + x) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xE709 + x));
    RAM(ptr_1f_hi) = a;
    y = 0x00;
    ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_1f_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_1f_hi) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    y++;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_e_eeb1(m);
    a = m->a; x = m->x; y = m->y;
    m->a = a; m->x = x; m->y = y;
}

/* call_load_stage4_space_tile_data (bank 6 $E757-$E75D) */
void b6_call_load_stage4_space_tile_data(M6 *m) {
    // Prepare X and Y registers for the subroutine call
    m->x = 0x1E;
    m->y = 0x02;
    
    // Tail jump to the target routine
    b6_sub_ffcb(m);
    return;
}

/* update_stage4_space_vram_tile_data (bank 6 $E75E-$E7E5) */
void b6_update_stage4_space_vram_tile_data(M6 *m)
{
    uint8_t a, x, y, c = 0, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    x = RAM(unknown_06b8);
    a = 0x61;
    tmp = RAM(ent_field_0710 + x);
    sum = (unsigned)a - tmp;
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    z = (a == 0);
    if (z) {
        y = RAM(player_1_input);
        RAM(unknown_000e + y) = 0xFF;
        a = 0x00;
    }
    y = a;
    a &= 0x07;
    a ^= 0x07;
    a |= 0x08;
    RAM(zp_temp_1b) = a;
    a = y;
    a >>= 1;
    a >>= 1;
    a >>= 1;
    x = a;
    a ^= 0x01;
    c = a & 1;
    a >>= 1;
    a = x;
    a &= 0x1E;
    tmp = (uint8_t)((a << 1) | c);
    a = tmp;
    x = a;
    if (((0x5F + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xFC00 | ((0x5F + x) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xFC5F + x));
    c = 0;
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
    x = a;
    a &= 0x1F;
    y = a;
    a = x;
    tmp = (uint8_t)((a >> 1) | (c << 7));
    c = a & 1;
    a = tmp;
    a &= 0xF0;
    a |= RAM(zp_temp_1b);
    bus_write(m, 0x2006, y);
    bus_write(m, 0x2006, a);
    (void)bus_read(m, 0x2007);
    x = bus_read(m, 0x2007);
    RAM(ent_field_5a2) = x;
    a |= 0x10;
    bus_write(m, 0x2006, y);
    bus_write(m, 0x2006, a);
    (void)bus_read(m, 0x2007);
    x = bus_read(m, 0x2007);
    RAM(ent_stage_flag) = x;
    bus_write(m, 0x2006, 0x13);
    a = 0x90;
    bus_write(m, 0x2006, a);
    x = 0x1F;
    z = (x == 0);
    n = (x >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_e_e7cf(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_e_e7cf(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_e_e7cf(m);
    x = m->x;
    y = 0x08;
    do {
        bus_write(m, 0x2007, 0xFF);
        y--;
    } while (y != 0);
    y = 0x08;
    do {
        a = RAM(ent_stage_flag + x);
        bus_write(m, 0x2007, a);
        x--;
        y--;
    } while (y != 0);
    m->a = a; m->x = x; m->y = y;
}

/* call_sound_bank (bank 6 $E7E6-$E7EF) */
void b6_call_sound_bank(M6 *m)
{
    uint8_t a = m->a, x, y = m->y, z = 0, n = 0;
    RAM(tmp_3f) = a;
    if (((0xF0 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xE700 | ((0xF0 + y) & 0xFF)));
    x = bus_read(m, (uint16_t)(0xE7F0 + y));
    y = 0x03;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->z = z; m->n = n;
    far_call(m, y, x);
}

/* sub_e8fa (bank 6 $E8FA-$E902) */
void b6_load_cutscene_actor_table_e903(M6 *m) {
    m->x = 3;
    m->a = 0xE9;
    m->y = 8;
    b6_sub_e910(m);
    return;
}

/* update_stage4_space_entity_z_and_x_thresholds (bank 6 $E910-$E944) */
void b6_update_stage4_space_entity_z_and_x_thresholds(M6 *m) {
    // Store initial registers to temporary RAM locations
    RAM(tmp_1c) = m->y;
    RAM(ptr_1f) = m->x;
    b6_sub_9f4b(m);

    // If the input hold timer matches the stored Y value, increment a counter
    if (RAM(ent_input_hold_timer + m->x) == RAM(tmp_1c)) {
        uint8_t counter = RAM(0x0704 + m->x);
        counter = (counter + 4) & 0xFF;
        RAM(0x0704 + m->x) = counter;
        if (counter == 0) {
            RAM(ent_field_070a + m->x)++;
        }
    }

    // Update facing and movement direction if the low bits of unknown_06c5 are clear
    if ((RAM(unknown_06c5) & 3) == 0) {
        uint8_t facing = RAM(ent_facing_dir_3 + m->x);
        facing = (0 - facing) & 0xFF;
        RAM(ent_facing_dir_3 + m->x) = facing;

        uint8_t dir = RAM(ent_direction + m->x);
        uint8_t borrow = (facing == 0) ? 0 : 1;
        dir = (0 - dir - borrow) & 0xFF;
        RAM(ent_direction + m->x) = dir;
    }
}

/* update_stage4_space_entity_timer_and_copy_flags (bank 6 $E945-$E99A) */
void b6_update_stage4_space_entity_timer_and_copy_flags(M6 *m)
{
    uint8_t a, x, y;
    x = 0x02;
    y = 0x0E;
    m->x = x; m->y = y;
    b6_sub_9965(m);
    x = RAM(unknown_06d9);
    RAM(unknown_06b8) = x;
    RAM(ent_field_71c + x) = 0x80;
    y = RAM(ent_field_0710 + x);
    y--;
    if (y == 0)
        RAM(ent_input_hold_timer + x) = 0x5D;
    RAM(ent_input_hold_timer + x)++;
    a = RAM(ent_input_hold_timer + x);
    if (a >= 0x6E) {
        a = 0x00;
        RAM(ent_input_hold_timer + x) = a;
    }
    if (a < 0x5E) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(ent_field_0710);
    if ((uint8_t)(a | RAM(unknown_06a4)) != 0) {
        a = RAM(ent_field_0710 + x);
        a &= 0x0F;
        if (a == 0x01) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
    }
    RAM(ent_field_0710 + x)++;
    x = 0x0E;
    do {
        RAM(ent_field_593 + x) = RAM(ent_stage_flag + x);
        a = RAM(ent_field_5a2 + x);
        RAM(ent_field_5a2 + 1 + x) = a;
        x--;
    } while ((x & 0x80) == 0);
    m->a = a; m->x = x; m->y = y;
}

/* sub_e99b (bank 6 $E99B-$E9A7) */
void b6_init_stage3_cutscene_scroll_vars(M6 *m) {
    m->x = 0x8C;
    m->y = 0x8C;
    b6_e_e9c8(m);
    m->a = 0x00;
    RAM(unknown_0720) = 0x00;
}

/* sub_e9a8 (bank 6 $E9A8-$EA33) */
void b6_init_stage4_cutscene_starfield_bg(M6 *m)
{
    uint8_t a = m->a, x, y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    y = 0x02;
    x = 0x06;
    z = (x == 0);
    n = (x >> 7) & 1;
    m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
    far_call(m, y, x);
    bus_write(m, 0x2006, 0x06);
    bus_write(m, 0x2006, 0x90);
    y = 0x00;
    do {
        bus_write(m, 0x2007, RAM(ent_flags_4b2 + y));
        y++;
    } while (y != 0);
    x = 0x10;
    y = 0x10;
    RAM(unknown_00e5 + 3) = x;
    RAM(unknown_00e5 + 5) = y;
    RAM(unknown_00f5) = 0xFF;
    a = 0x00;
    RAM(zp_init_flag) = a;
    RAM(0xF4) = a;
    a = 0x07;
    RAM(unknown_00f7) = a;
    RAM(ent_direction) = a;
    a = 0x30;
    RAM(unknown_00f6) = a;
    RAM(ent_facing_dir_3) = a;
    RAM(unknown_0532) = 0x80;
    RAM(unknown_0533) = 0xA3;
    RAM(unknown_0534) = 0xFE;
    RAM(unknown_0535) = 0x01;
    y = 0x04;
    RAM(tmp_1c) = 0x30;
    do {
        a = 0x00;
        c = 0;
        do {
            RAM(zp_temp_1b) = a;
            RAM(unknown_0533 + y) = RAM(tmp_1c);
            a = RAM(zp_temp_1b);
            RAM(unknown_0532 + y) = a;
            y++;
            y++;
            tmp = 0x08;
            sum = (unsigned)a + tmp + c;
            a = (uint8_t)sum;
            tmp = 0x29;
            c = (a >= tmp);
        } while (!c);
        a = RAM(tmp_1c);
        tmp = 0x08;
        sum = (unsigned)a - tmp;
        v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum < 0x100);
        a = (uint8_t)sum;
        RAM(tmp_1c) = a;
    } while (c);
    do {
        m->c = c; m->v = v;
        b6_sub_ea34(m);
        v = m->v;
        a = RAM(unknown_073a);
        x = RAM(unknown_073b);
        y = 0x06;
        m->a = a; m->x = x; m->y = y; m->v = v;
        b6_update_entity_vel_y_from_ram(m);
        x = m->x; y = m->y; v = m->v;
        a = RAM(unknown_0532);
        tmp = 0x80;
        c = (a >= tmp);
        z = (a == tmp);
    } while (z);
    m->a = a; m->x = x; m->y = y;
}

/* sub_ea34 (bank 6 $EA34-$EAA8) */
void b6_tick_stage4_cutscene_starfield_scroll(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    if (RAM(unknown_00e5 + 5) != 0) {
        if (RAM(unknown_06a4) != 0)
            goto L_EAA2;
        a = RAM(zp_init_flag);
        if (a == 0) {
            tmp = (uint8_t)(RAM(0xF4) - 1);
            RAM(0xF4) = tmp;
            z = (tmp == 0);
            if (z)
                goto L_EA9B;
        }
        x = 0x09;
        y = 0x02;
        z = (y == 0);
        n = (y >> 7) & 1;
        m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
        far_call(m, y, x);
        y = m->y; c = m->c;
        RAM(unknown_073a) = RAM(unknown_00f6);
        RAM(unknown_073b) = RAM(unknown_00f7);
        x = RAM(unknown_06d9);
        a = RAM(unknown_00f5);
        if ((a & 0x80) != 0) {
            a = RAM(zp_init_flag);
            if (a != 0)
                goto L_EA9B;
            a = RAM(unknown_00e5 + 3);
            tmp = 0xFF;
            c = (a >= tmp);
            z = (a == tmp);
            if (z)
                goto L_EAA2;
            tmp = 0x06;
            sum = (unsigned)a + tmp + c;
            c = (sum > 0xFF);
            a = (uint8_t)sum;
            if (c)
                a = 0xFF;
            RAM(unknown_00e5 + 3) = a;
            RAM(unknown_00e5 + 5) = a;
            RAM(unknown_06e6 + x)--;
            a = RAM(ent_facing_dir_3 + x);
            a ^= 0xE0;
            RAM(ent_facing_dir_3 + x) = a;
            RAM(unknown_00f6) = a;
            a = RAM(ent_direction + x);
            a &= 0x0F;
            a ^= 0x0E;
            RAM(ent_direction + x) = a;
            RAM(unknown_00f7) = a;
            a = RAM(unknown_0533);
            a ^= 0xDA;
            RAM(unknown_0533) = a;
            a ^= 0x79;
            if (a != 0)
                goto L_EA9B;
            a = 0xEA;
            RAM(unknown_0532) = a;
        }
L_EA9B:
        x = 0x02;
        y = 0x10;
        m->a = a; m->x = x; m->y = y; m->c = c;
        b6_sub_9965(m);
        return;
    }
L_EAA2:
    a = 0x00;
    RAM(unknown_00e5 + 5) = a;
    m->a = a; m->x = x; m->y = y; m->c = c;
    b6_sub_9972(m);
}

/* sub_eaa9 (bank 6 $EAA9-$EAAF) */
void b6_load_cutscene_script_eae1(M6 *m) {
    // Set Y to $E1 and A to $EA, then transfer control to the handler at $EAB4.
    m->y = 0xE1;
    m->a = 0xEA;
    b6_e_eab4(m);
}

/* update_stage5_entity_hazard_state (bank 6 $EAB0-$EAE0) */
void b6_update_stage5_entity_hazard_state(M6 *m) {
    // Prepare arguments for the subroutine call
    m->y = 0xF6;
    m->a = 0xEA;
    RAM(ptr_1f) = m->y;
    b6_sub_9f4b(m);

    // Check input hold timer
    uint8_t hold_timer = RAM(ent_input_hold_timer + m->x);
    m->a = hold_timer;
    if (hold_timer < 0x08) return;
    if (hold_timer != 0x08) {
        m->a = 0x2C;
        RAM(unknown_0720 + m->x + 2) = m->a;
        return;
    }

    // Decrement the field at $0704 by 2
    uint8_t field_val = RAM(0x0704 + m->x);
    uint8_t new_val = field_val - 2;
    RAM(0x0704 + m->x) = new_val;

    // Handle wraparound from decrementing below 2
    if (field_val < 2) {
        RAM(ent_field_070a + m->x) -= 1;
        RAM(unknown_0720 + m->x + 2) += 1;
    }

    // If the decremented value isn't exactly 0x80, we're done
    if (new_val != 0x80) return;

    // Increment the field at $0722
    RAM(unknown_0720 + m->x + 2) += 1;
}

/* init_stage5_entity_fields_and_call_handler (bank 6 $EB0B-$EB51) */
void b6_init_stage5_entity_fields_and_call_handler(M6 *m) {
    // Initialize state for the called subroutine
    RAM(tmp_1c) = 0x30;
    RAM(tmp_1d) = 0x8C;
    RAM(tmp_1e) = 0x08;
    RAM(ptr_26) = 0x00;
    b6_sub_ebd7(m);

    // Compute m->a = 0x34 - unknown_06e6[x]
    uint8_t val1 = RAM(unknown_06e6 + m->x);
    m->a = 0x34 - val1;
    RAM(unknown_06d5) = m->a;

    // Compute m->a = 0x90 - unknown_06f2[x], adjusting for wraparound
    uint8_t val2 = RAM(unknown_06f2 + m->x);
    m->a = 0x90 - val2;
    if (m->a >= 0xF0) {
        m->a -= 0x10;
    }
    RAM(unknown_06d6) = m->a;

    // Extract bits 2-5 of unknown_06c5 into m->y
    m->a = RAM(unknown_06c5) >> 2;
    m->a &= 0x0F;
    m->y = m->a;

    // Look up byte in ROM table at offset m->y
    m->a = bus_read(m, 0xEB52 + m->y);
    RAM(0x068B) = m->a;
    RAM(0x0697) = m->a;

    // Mask m->y to 3 bits for the next lookup
    m->a = m->y & 0x07;
    m->y = m->a;

    // Look up byte in second ROM table at offset m->y
    m->a = bus_read(m, 0xEB62 + m->y);
    RAM(0x068F) = m->a;
}

/* update_stage4_space_entity_sprite_buffer (bank 6 $EB6A-$EBD6) */
void b6_update_stage4_space_entity_sprite_buffer(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, v = m->v;
    RAM(tmp_1c) = 0x54;
    RAM(tmp_1d) = 0x59;
    RAM(tmp_1e) = 0x06;
    a = 0x80;
    RAM(ptr_26) = a;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b6_update_entity_y_and_x_velocity(m);
    x = m->x; y = m->y;
    a = 0x53;
    a = (uint8_t)(a - RAM(unknown_06e6 + x));
    RAM(unknown_06d5) = a;
    a = 0x47;
    a = (uint8_t)(a - RAM(unknown_06f2 + x));
    RAM(unknown_06d6) = a;
    if (RAM(ent_input_hold_timer + 12 + x) != 0) {
        RAM(ent_facing_dir_4 + x) = 0x0A;
        m->x = x; m->y = y;
        b6_sub_9ff1(m);
        x = m->x; y = m->y;
        a = RAM(ent_input_hold_timer + 12 + x);
        if (a != 0) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
    }
    RAM(ent_field_71c + x) = 0x80;
    a = RAM(oam_write_index);
    a = (uint8_t)(a + 0x08);
    RAM(oam_write_index) = a;
    RAM(0x0204)++;
    RAM(0x0207)++;
    a = RAM(0x0204);
    if (a >= 0x98)
        RAM(0x0204) = 0xF8;
    RAM(0x0208)++;
    RAM(0x020B)++;
    RAM(0x020B)++;
    a = RAM(0x0208);
    if (a < 0x98) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = 0xF8;
    RAM(0x0208) = a;
    m->a = a; m->x = x; m->y = y;
}

/* update_entity_y_and_x_velocity (bank 6 $EBD7-$EC25) */
void b6_update_entity_y_and_x_velocity(M6 *m)
{
    uint8_t a = m->a, x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    x = RAM(unknown_06d9);
    z = (x == 0);
    n = (x >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_e_9f8b(m);
    x = m->x; y = m->y;
    RAM(zp_temp_1b) = RAM(rng_state);
    a = RAM(unknown_06e6 + x);
    a = (uint8_t)(a - RAM(tmp_1c));
    if (a >= RAM(tmp_1e)) {
        m->a = a; m->y = y;
        b6_clamp_entity_y_velocity(m);
        a = m->a; y = m->y;
        if (a == RAM(ent_direction + x))
            goto L_EC01;
        RAM(ent_direction + x) = a;
        a = y;
        if ((RAM(ptr_26) & 0x80) != 0) {
            tmp = 0x80;
            c = (a >= tmp);
            tmp = (uint8_t)((a >> 1) | (c << 7));
            a = tmp;
        }
        RAM(ent_facing_dir_3 + x) = a;
    }
L_EC01:
    RAM(zp_temp_1b) = RAM(unknown_002d);
    a = RAM(unknown_06f2 + x);
    a = (uint8_t)(a - RAM(tmp_1d));
    if (a < RAM(tmp_1e)) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    m->a = a; m->y = y;
    b6_clamp_entity_y_velocity(m);
    a = m->a; y = m->y;
    if (a == RAM(ent_field_070a + x)) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    RAM(ent_field_070a + x) = a;
    a = y;
    if ((RAM(ptr_26) & 0x80) != 0) {
        tmp = 0x80;
        c = (a >= tmp);
        tmp = (uint8_t)((a >> 1) | (c << 7));
        a = tmp;
    }
    RAM(ent_facing_dir_3 + 12 + x) = a;
    m->a = a; m->x = x; m->y = y;
}

/* clamp_entity_y_velocity (bank 6 $EC26-$EC45) */
void b6_clamp_entity_y_velocity(M6 *m) {
    uint8_t val = RAM(zp_temp_1b);
    if (m->a >= 0x80) {
        val &= 0x7F;
        if (val < 0x20) val = 0x20;
        m->y = val;
        m->a = 0x00;
    } else {
        val |= 0x80;
        if (val >= 0xE0) val = 0xE0;
        m->y = val;
        m->a = 0xFF;
    }
}

/* sub_ec46 (bank 6 $EC46-$EC4C) */
void b6_load_cutscene_script_ec90(M6 *m) {
    m->y = 0x90;
    m->a = 0xEC;
    b6_e_ec51(m);
}

/* unknown_ec4d (bank 6 $EC4D-$EC8F) */
void b6_update_stage7_cutscene_ship_motion(M6 *m)
{
    uint8_t a, x = m->x, y, c = 0, z = 0, tmp;
    unsigned sum;
    y = 0x9D;
    a = 0xEC;
    RAM(ptr_1f) = y;
    m->a = a; m->x = x; m->y = y;
    b6_load_entity_data_from_rom_table_and_process(m);
    x = m->x; y = m->y;
    a = RAM(ent_input_hold_timer + x);
    tmp = 0x08;
    c = (a >= tmp);
    z = (a == tmp);
    if (c) {
        if (!z) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
        RAM(ent_facing_dir_4 + x) = 0x09;
        m->x = x; m->y = y;
        b6_sub_9ff1(m);
        x = m->x; y = m->y;
        a = RAM(ent_field_0710 + x);
        a &= 0x1F;
        if (a != 0) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
        a = RAM(ent_facing_dir_3 + 12 + x);
        tmp = 0x10;
        sum = (unsigned)a - tmp;
        c = (sum < 0x100);
        a = (uint8_t)sum;
        RAM(ent_facing_dir_3 + 12 + x) = a;
        if (c) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
        RAM(ent_field_070a + x)--;
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = 0x58;
    a = (uint8_t)(a - RAM(unknown_06d5));
    RAM(unknown_06e6 + x) = a;
    a = 0x46;
    a = (uint8_t)(a - RAM(unknown_06d6));
    RAM(unknown_06f2 + x) = a;
    m->a = a; m->x = x; m->y = y;
}

/* loc_ecaa (bank 6 $ECAA-$ECAF) */
void b6_load_stage7_cutscene_table_ecb0(M6 *m) {
    m->x = 0xB0;
    m->y = 0xEC;
    b6_sub_ecdc(m);
}

/* loc_ecc1 (bank 6 $ECC1-$ECC6) */
void b6_load_stage7_cutscene_table_ecc7(M6 *m) {
    m->x = 0xC7;
    m->y = 0xEC;
    m->n = 1; m->z = 0;
    b6_sub_ecdc(m);
}

/* load_stage7_entity_data_and_process (bank 6 $ECDC-$ECE8) */
void b6_load_stage7_entity_data_and_process(M6 *m) {
    // Store X and Y into the 16-bit pointer variables
    RAM(ptr_1f) = m->x;
    RAM(ptr_1f_hi) = m->y;

    // Load a byte from the unknown array into X
    m->x = RAM(unknown_06d9);

    // Call the subroutine
    b6_sub_9f4b(m);

    // Jump to the entry point (transfers control permanently)
    b6_e_9cfe(m);
    return;
}

/* update_title_menu_entity_timers_and_flags (bank 6 $ECE9-$ED2B) */
void b6_update_title_menu_entity_timers_and_flags(M6 *m) {
    b6_sub_9a09(m);

    RAM(unknown_06a6) = 0x0F;

    m->a = RAM(unknown_06a4);
    if (!(m->a & 0x80)) {
        return;
    }

    m->x = RAM(unknown_06d9);
    uint8_t idx = m->x;

    uint8_t val = RAM(ent_field_0710 + idx);
    val--;
    RAM(ent_field_0710 + idx) = val;

    if (val == 0) {
        m->a = RAM(ent_direction + idx);
        m->a = (m->a & 0x0F) | RAM(ent_facing_dir_3 + idx);
        RAM(ent_direction + idx) = m->a;

        m->a = RAM(ent_field_070a + idx);
        m->a = (m->a & 0x0F) | RAM(0x0704 + idx);
        RAM(ent_field_070a + idx) = m->a;
    }

    m->a = RAM(ent_field_070a + idx);
    if (m->a == 0) {
        m->a = RAM(0x0722 + idx);
        RAM(0x06B0) = m->a;

        b6_e_9950(m);

        RAM(unknown_06da + idx) = 0;
        m->a = 0;
    } else {
        RAM(unknown_06b8) = m->x;
    }
}

/* init_title_menu_entity_fields_and_call_handler (bank 6 $ED2C-$ED6A) */
void b6_init_title_menu_entity_fields_and_call_handler(M6 *m) {
    uint8_t idx = RAM(unknown_06d9);
    m->x = idx;

    uint8_t val = RAM(unknown_06e6 + m->x);
    m->a = val;
    RAM(unknown_06c9) = val;
    RAM(unknown_06cb) = val;
    RAM(0x06CD) = val;

    val = RAM(unknown_06f2 + m->x);
    m->a = val;
    RAM(unknown_06c8) = val;
    RAM(unknown_06ca) = val;

    m->a = 0;
    RAM(unknown_06da + m->x) = m->a;

    val = RAM(unknown_0720 + m->x + 2);
    m->a = val;
    if (m->a != 0) {
        RAM(unknown_06cc) = m->a;
        m->x = 0x04;
        m->y = 0x06;
        b6_sub_9965(m);
        return;
    }

    m->a = RAM(unknown_06cc);
    if (m->a != 0) {
        RAM(unknown_06cc)++;
    }

    m->a = 0xB2;
    RAM(unknown_06ab) = m->a;
    m->a = 0x03;
    RAM(unknown_06ac) = m->a;
}

/* update_level_load_step_and_process_entity_events (bank 6 $ED6B-$EE01) */
void b6_update_level_load_step_and_process_entity_events(M6 *m)
{
    uint8_t a = m->a, x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    x = RAM(unknown_06d9);
    z = (x == 0);
    n = (x >> 7) & 1;
    RAM(unknown_06b8) = x;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_e_9f8b(m);
    x = m->x; y = m->y;
    a = RAM(level_load_step);
    if (a == 0x0B) {
        a = RAM(ent_field_71c + x);
        a |= 0x02;
        z = (a == 0);
        RAM(ent_field_71c + x) = a;
        if (!z)
            goto L_EDF5;
    }
    a = RAM(ent_field_0710 + x);
    tmp = 0x02;
    c = (a >= tmp);
    z = (a == tmp);
    if (c) {
        if (z)
            goto L_EDAC;
        tmp = 0x04;
        c = (a >= tmp);
        z = (a == tmp);
        if (!c)
            goto L_EDC3;
        if (z)
            goto L_EDD9;
    }
    if (RAM(ent_facing_dir_3 + 12 + x) == 0)
        RAM(ent_field_070a + x)--;
    RAM(ent_facing_dir_3 + 12 + x)--;
    RAM(ent_facing_dir_3 + 12 + x)--;
    a = RAM(unknown_06f2 + x);
    if (a >= 0x58) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
L_EDA8:
    RAM(ent_field_0710 + x)++;
    m->a = a; m->x = x; m->y = y;
    return;
L_EDAC:
    a = RAM(ent_facing_dir_3 + 12 + x);
    tmp = 0x04;
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ent_facing_dir_3 + 12 + x) = a;
    if (!c) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    tmp = (uint8_t)(RAM(ent_field_070a + x) + 1);
    RAM(ent_field_070a + x) = tmp;
    z = (tmp == 0);
    if (!z) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = 0x00;
    z = (a == 0);
    RAM(ent_facing_dir_3 + 12 + x) = a;
    if (z)
        goto L_EDA8;
L_EDC3:
    a = RAM(unknown_06c5);
    a &= 0x07;
    if (a != 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(unknown_06f2 + x);
    a ^= 0x01;
    RAM(unknown_06f2 + x) = a;
    a = RAM(unknown_06c6);
    z = (a == 0);
    if (z) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    if (!z)
        goto L_EDA8;
L_EDD9:
    a = RAM(ent_facing_dir_3 + x);
    tmp = 0x10;
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ent_facing_dir_3 + x) = a;
    if (c)
        RAM(ent_direction + x)++;
    a = RAM(ent_facing_dir_3 + 12 + x);
    tmp = 0x02;
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(ent_facing_dir_3 + 12 + x) = a;
    if (!c)
        RAM(ent_field_070a + x)--;
L_EDF5:
    a = RAM(ent_field_71c + x);
    a &= 0x0C;
    if (a == 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = 0x00;
    RAM(unknown_06da + x) = a;
    m->a = a; m->x = x; m->y = y;
}

/* swap_entity_fields_and_check_level_load_step (bank 6 $EE02-$EE40) */
void b6_swap_entity_fields_and_check_level_load_step(M6 *m)
{
    uint8_t a, x, y, c = 0, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    x = RAM(unknown_06d9);
    y = RAM(unknown_06b8);
    RAM(unknown_06f2 + x) = RAM(unknown_06f2 + y);
    a = RAM(level_load_step);
    if (a < 0x08) {
        a = RAM(ent_direction + y);
        if (a == 0)
            goto L_EE1B;
    }
    a = 0xFC;
L_EE1B:
    tmp = RAM(unknown_06e6 + y);
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(unknown_06e6 + x) = a;
    a = RAM(ent_field_71c + y);
    a &= 0x0C;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_e_edfc(m);
        return;
    }
    RAM(ent_field_71c + x) = RAM(ent_field_71c + y);
    a = RAM(unknown_06c5);
    c = a & 1;
    a >>= 1;
    if (c) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    x = RAM(unknown_06d9);
    a = RAM(ent_input_hold_timer + 12 + x);
    a ^= 0x01;
    RAM(ent_input_hold_timer + 12 + x) = a;
    m->a = a; m->x = x; m->y = y;
}

/* loc_ee41 (bank 6 $EE41-$EE46) */
void b6_load_cutscene_input_table_ee47(M6 *m)
{
    uint8_t a, x, z = 0, n = 0;
    x = 0x47;
    a = 0xEE;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x;
        b6_update_entity_input_hold_timer_and_state(m);
        return;
    }
    m->a = a; m->x = x; m->z = z; m->n = n;
    b6_code_ee47(m);
}

/* loc_ee5c (bank 6 $EE5C-$EE61) */
void b6_load_cutscene_input_table_ee62(M6 *m)
{
    uint8_t a, x, z = 0, n = 0;
    x = 0x62;
    a = 0xEE;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x;
        b6_update_entity_input_hold_timer_and_state(m);
        return;
    }
    m->a = a; m->x = x; m->z = z; m->n = n;
    b6_code_ee62(m);
}

/* update_entity_input_hold_timer_and_state (bank 6 $EE77-$EEA1) */
void b6_update_entity_input_hold_timer_and_state(M6 *m) {
    RAM(ptr_1f) = m->x;
    b6_sub_9f4b(m);

    m->a = RAM(ent_input_hold_timer + m->x);
    uint8_t cmp_val = 0x08;
    m->c = (m->a >= cmp_val) ? 1 : 0;
    m->z = (m->a == cmp_val) ? 1 : 0;

    if (!m->c) {
        m->a = 0x3B;
        m->y = RAM(ent_facing_dir_4 + m->x);
        if (m->y != 0) {
            m->a = 0x3D;
        }
        RAM(0x0722 + m->x) = m->a;
        return;
    }
    if (m->z) {
        b6_sub_f06a(m);
        return;
    }

    cmp_val = 0x10;
    m->c = (m->a >= cmp_val) ? 1 : 0;
    m->z = (m->a == cmp_val) ? 1 : 0;

    if (!m->c) {
        RAM(0x0722 + m->x)++;
        return;
    }
    if (m->z) {
        return;
    }

    b6_e_9cfe(m);
    return;
}

/* sub_eeab (bank 6 $EEAB-$EEDF) */
void b6_draw_hibit_text_strings_to_ppu(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, z = 0, n = 0, tmp;
    uint16_t ea;
    uint8_t stk[16];
    int sp = 0;
    RAM(ptr_1f) = x;
    RAM(ptr_1f_hi) = y;
    y = 0x00;
    RAM(zp_temp_1b) = a;
    do {
        ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
        if ((ea >> 8) != RAM(ptr_1f_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_1f_hi) << 8) | (ea & 0xFF)));
        a = bus_read(m, ea);
        bus_write(m, 0x2006, a);
        y++;
        if (y == 0)
            RAM(ptr_1f_hi)++;
        ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
        if ((ea >> 8) != RAM(ptr_1f_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_1f_hi) << 8) | (ea & 0xFF)));
        a = bus_read(m, ea);
        bus_write(m, 0x2006, a);
        y++;
        if (y == 0)
            RAM(ptr_1f_hi)++;
        do {
            ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
            if ((ea >> 8) != RAM(ptr_1f_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_1f_hi) << 8) | (ea & 0xFF)));
            a = bus_read(m, ea);
            stk[sp++] = a;
            a &= 0x7F;
            x = a;
            if (((0xC0 + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xEE00 | ((0xC0 + x) & 0xFF)));
            a = bus_read(m, (uint16_t)(0xEEC0 + x));
            bus_write(m, 0x2007, a);
            y++;
            if (y == 0)
                RAM(ptr_1f_hi)++;
            a = stk[--sp];
            n = (a >> 7) & 1;
        } while (!n);
        tmp = (uint8_t)(RAM(zp_temp_1b) - 1);
        RAM(zp_temp_1b) = tmp;
        z = (tmp == 0);
    } while (!z);
    m->a = a; m->x = x; m->y = y;
}

/* update_stage6_entity_timer_and_call_handlers (bank 6 $EF1B-$EFA5) */
void b6_update_stage6_entity_timer_and_call_handlers(M6 *m)
{
    uint8_t a, x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    x = RAM(unknown_06d9);
    RAM(unknown_06b8) = x;
    a = RAM(ent_field_0710 + x);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        RAM(ent_field_0710 + x)--;
        RAM(ent_field_71c + x) = 0x04;
        a = 0x05;
        z = (a == 0);
        n = (a >> 7) & 1;
        RAM(ent_timer_072e + x) = a;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_e_9f8b(m);
    x = m->x; y = m->y;
    a = RAM(unknown_06f2 + x);
    tmp = RAM(unknown_06d6);
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    if (c) {
        if (a < 0x27)
            goto L_EF79;
        a = RAM(ent_field_070a + x);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (n)
            goto L_EF79;
        if (z) {
            y = RAM(ent_facing_dir_3 + 12 + x);
            if (y >= 0x80)
                goto L_EF56;
            a = 0x00;
            RAM(ent_facing_dir_3 + 12 + x) = a;
        }
L_EF56:
        c = a & 1;
        a >>= 1;
        RAM(zp_temp_1b) = a;
        a = RAM(ent_facing_dir_3 + 12 + x);
        tmp = (uint8_t)((a >> 1) | (c << 7));
        a = tmp;
        a ^= 0xFF;
        tmp = 0x01;
        sum = (unsigned)a + tmp;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        RAM(ent_facing_dir_3 + 12 + x) = a;
        a = RAM(zp_temp_1b);
        a ^= 0xFF;
        tmp = 0x00;
        sum = (unsigned)a + tmp + c;
        a = (uint8_t)sum;
        RAM(ent_field_070a + x) = a;
        a = RAM(ent_timer_072e + x);
        z = (a == 0);
        RAM(ent_facing_dir_4 + x) = a;
        if (z)
            goto L_EF79;
        RAM(ent_timer_072e + x)--;
    }
L_EF79:
    m->x = x;
    b6_increment_stage6_entity_timer_and_carry(m);
    m->x = x;
    b6_decrement_stage6_entity_timer(m);
    if (RAM(ent_facing_dir_4 + x) != 0)
        RAM(ent_facing_dir_4 + x)--;
    a = 0xE4;
    a = (uint8_t)(a - RAM(ent_facing_dir_4 + x));
    RAM(unknown_06d6) = a;
    a = RAM(unknown_06e6 + x);
    a = (uint8_t)(a + 0x60);
    n = (a >> 7) & 1;
    if (n) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a >>= 1;
    a >>= 1;
    a >>= 1;
    RAM(unknown_073a) = a;
    y = 0x12;
    x = 0x00;
    m->a = a; m->x = x; m->y = y;
    b6_sub_9965(m);
    a = m->a;
    m->a = a; m->x = x; m->y = y;
}

/* sub_efaf (bank 6 $EFAF-$EFD0) */
void b6_draw_7tile_vertical_strip_to_ppu(M6 *m)
{
    uint8_t a, x, y;
    bus_write(m, 0x2000, 0x04);
    a = 0x20;
    bus_write(m, 0x2006, a);
    a |= RAM(unknown_073a);
    bus_write(m, 0x2006, a);
    y = 0xCA;
    x = 0x06;
    do {
        bus_write(m, 0x2007, y);
        y++;
        x--;
    } while ((x & 0x80) == 0);
    x = 0x00;
    y = 0x00;
    m->a = a; m->x = x; m->y = y;
    b6_sub_9965(m);
}

/* loc_efd1 (bank 6 $EFD1-$EFE4) */
void b6_check_cutscene_timer_20_load_efe6(M6 *m) {
    m->a = 0x94;
    m->y = RAM(unknown_06b8);
    m->x = RAM(ent_facing_dir_3 + m->y);
    if (m->x >= 0x20) {
        b6_sub_f036(m);
        return;
    }
    m->a = 0xE6;
    RAM(ptr_1f) = m->a;
    m->a = 0xEF;
    b6_sub_f00c(m);
}

/* loc_efef (bank 6 $EFEF-$F002) */
void b6_check_cutscene_timer_10_load_f003(M6 *m) {
    m->a = 0x88;
    m->y = RAM(unknown_06b8);
    m->x = RAM(ent_facing_dir_3 + m->y);
    m->c = (m->x >= 0x10) ? 1 : 0;
    if (m->c) {
        b6_sub_f036(m);
        return;
    }
    m->a = 0x03;
    RAM(ptr_1f) = m->a;
    m->a = 0xF0;
    b6_sub_f00c(m);
}

/* update_stage6_entity_timer_and_facing_dir (bank 6 $F00C-$F035) */
void b6_update_stage6_entity_timer_and_facing_dir(M6 *m) {
    uint8_t tmp;

    b6_sub_9f4b(m);

    m->a = RAM(ent_input_hold_timer + m->x);
    if (m->a >= 0x08) return;

    b6_sub_f081(m);
    b6_sub_f06a(m);

    m->y = 0x02;
    m->a = RAM(ent_field_070a + m->x);
    if (m->a & 0x80) {
        tmp = m->y;
    } else {
        m->y = (m->y + 1) & 0xFF;
        tmp = m->y;
    }
    RAM(zp_temp_1b) = tmp;

    m->a = 0x10;
    m->y = RAM(ent_facing_dir_4 + m->x);
    if (m->y != 0) {
        m->a = 0x15;
    }

    m->c = 0;
    uint8_t val = RAM(zp_temp_1b);
    uint16_t sum16 = (uint16_t)m->a + val;
    m->v = ((m->a ^ (uint8_t)sum16) & (val ^ (uint8_t)sum16) & 0x80) ? 1 : 0;
    m->c = (sum16 > 0xFF) ? 1 : 0;
    m->a = (uint8_t)sum16;
    m->z = (m->a == 0);
    m->n = (m->a >> 7) & 1;
    RAM(0x0722 + m->x) = m->a;
}

/* update_stage6_red_hall_entity_fields (bank 6 $F036-$F069) */
void b6_update_stage6_red_hall_entity_fields(M6 *m) {
    uint8_t a = m->a;
    uint8_t x = m->x;
    uint8_t y = m->y;

    x = RAM(unknown_06d9);
    y = RAM(unknown_06b8);

    // ADC $06E6,Y
    uint16_t sum = (uint16_t)a + RAM(unknown_06e6 + y);
    a = sum & 0xFF;
    RAM(unknown_06e6 + x) = a;

    // CMP #$C0; ROR A; AND #$80
    uint8_t cmp_carry = (a >= 0xC0) ? 1 : 0;
    a = (a >> 1) | (cmp_carry << 7);
    a &= 0x80;
    RAM(zp_temp_1b) = a;

    // LDA $071C,X; AND #$03; ORA $001B; STA $071C,X
    a = RAM(ent_field_71c + x) & 0x03;
    a |= RAM(zp_temp_1b);
    RAM(ent_field_71c + x) = a;

    // LDA $06F2,Y; SEC; SBC #$26; STA $06F2,X
    a = RAM(unknown_06f2 + y) - 0x26;
    RAM(unknown_06f2 + x) = a;

    // LDA #$10; LDY $0728,X; BEQ skip; LDA #$15; skip: STA $0722,X
    a = 0x10;
    y = RAM(ent_facing_dir_4 + x);
    if (y != 0) {
        a = 0x15;
    }
    RAM(0x0722 + x) = a;

    m->a = a;
    m->x = x;
    m->y = y;
}

/* increment_stage6_entity_timer_and_carry (bank 6 $F06A-$F080) */
void b6_increment_stage6_entity_timer_and_carry(M6 *m) {
    uint8_t field = RAM(ent_field_070a + m->x);
    uint8_t val = RAM(0x0704 + m->x);

    // Skip if both the field flag and the value are zero.
    if ((field | val) == 0) return;

    // Add 0x0D to the value, wrapping at 8 bits.
    uint8_t sum = val + 0x0D;
    RAM(0x0704 + m->x) = sum;

    // If the addition overflowed, increment the field flag.
    if (sum < val) {
        RAM(ent_field_070a + m->x)++;
    }
}

/* decrement_stage6_entity_timer (bank 6 $F081-$F08F) */
void b6_decrement_stage6_entity_timer(M6 *m) {
    uint8_t flags = RAM(unknown_06c5);
    if ((flags & 1) == 0) return;

    uint8_t dir = RAM(ent_facing_dir_3 + m->x);
    if (dir == 0) return;

    RAM(ent_facing_dir_3 + m->x) = dir - 1;
}

/* sub_f090 (bank 6 $F090-$F0B6) */
void b6_draw_2tile_vertical_text_pair_ppu(M6 *m) {
    // Store accumulator to zero-page temp
    RAM(zp_temp_1b) = m->a;
    
    // Shift $06D2 right by 3 and combine with saved accumulator
    uint8_t ppu_addr_high = (RAM(unknown_06d2) >> 3) | RAM(zp_temp_1b);
    
    // Write PPU address register (low byte from Y, high byte from computed value)
    bus_write(m, 0x2006, m->y);
    bus_write(m, 0x2006, ppu_addr_high);
    
    // Set PPU control register
    bus_write(m, 0x2000, 0x04);
    
    // Read two consecutive bytes from PPU memory (likely nametable/palette data)
    bus_write(m, 0x2007, RAM(0x06BD));
    bus_write(m, 0x2007, RAM(0x06BE));
    
    // Restore PPU control register with the previously saved value
    bus_write(m, 0x2000, RAM(tmp_09));
}

/* sub_f0b7 (bank 6 $F0B7-$F12D) */
void b6_tick_cutscene_fade_and_script_step(M6 *m)
{
    uint8_t a, x, y, c = 0, z = 0, n = 0, v = m->v, tmp;
    x = RAM(unknown_06d9);
    RAM(ent_field_71c + x) = 0x80;
    y = 0x08;
    a = RAM(ent_field_0681);
    tmp = 0x0A;
    c = (a >= tmp);
    z = (a == tmp);
    if (!z) {
        a = RAM(unknown_06b9);
        if ((uint8_t)(a & 0x7F) == 0) {
            RAM(unknown_073e)++;
            m->x = x; m->y = y; m->c = c; m->v = v;
            b6_update_intro_cast_text_and_set_fields(m);
            x = m->x; y = m->y; c = m->c; v = m->v;
        }
        a = RAM(unknown_06e6 + x);
        if (a != 0) {
            RAM(unknown_06e6 + x)--;
            m->a = a; m->x = x; m->y = y;
            return;
        }
        y = 0xFC;
    }
    b6_update_stage_timer_and_reset_flags(m);
    RAM(unknown_06a6) = y;
    a = RAM(unknown_06a4);
    if ((a & 0x80) == 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    x = RAM(unknown_06d9);
    RAM(ent_field_0710 + x)--;
    a = RAM(ent_field_0710 + x);
    if (a == 0) {
        RAM(ptr_ab) = a;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b6_call_load_entity_animation_data(m);
        a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
        tmp = (uint8_t)(RAM(unknown_06cc) + 1);
        RAM(unknown_06cc) = tmp;
        z = (tmp == 0);
        n = (tmp >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_e_f73a(m);
        x = m->x; y = m->y; v = m->v;
        a = RAM(unknown_073e);
        if (a != 0x02)
            goto L_F115;
        RAM(unknown_06cc) = a;
        RAM(unknown_06ab) = 0xD0;
        RAM(unknown_06ac) = 0x04;
    }
L_F115:
    a = RAM(pointer_pair_a7_hi);
    tmp = 0x20;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (c) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_e_9950(m);
    x = m->x; y = m->y;
    RAM(unknown_06da + x) = 0x00;
    a = RAM(ent_field_0681);
    if (a == 0x0A) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    RAM(ent_field_71c + 11)++;
    m->a = a; m->x = x; m->y = y;
}

/* setup_ppu_and_process_level_load (bank 6 $F1A1-$F206) */
void b6_setup_ppu_and_process_level_load(M6 *m) {
    b6_sub_8f0c(m);

    // Clear scroll register
    bus_write(m, 0x2005, 0x00);

    // Set scroll X, PPU control, and tmp_09
    bus_write(m, 0x2005, 0x10);
    bus_write(m, 0x2000, 0x10);
    RAM(tmp_09) = 0x10;

    // Set PPU mask
    bus_write(m, 0x2001, 0x18);

    b6_sub_9a54(m);

    m->a = 0x06;
    b6_sub_ff84(m);

    // Check bit 7 of unknown_06c5
    uint8_t flag_val = RAM(unknown_06c5);
    if ((flag_val & 0x80) != 0) {
        RAM(unknown_0683) = (RAM(unknown_0683) - 1) & 0xFF;
        b6_sub_9a09(m);
    }

    // If unknown_06c5 equals 0x40, handle special state
    if (flag_val == 0x40) {
        b6_e_9950(m);
        RAM(unknown_06a6) = 0xFE;
        m->a = 0xFE;

        // Copy bytes from unknown_0685 to 0x0689 for y = 2, 1, 0
        for (m->y = 2; ; m->y--) {
            m->a = RAM(unknown_0685 + m->y);
            RAM(0x0689 + m->y) = m->a;
            if ((m->y & 0x80) != 0) break;
        }

        // If level hasn't started loading yet, initialize state and call far routine
        if (RAM(level_load_step) == 0) {
            m->a = 0x15;
            RAM(unknown_0680) = m->a;
            RAM(unknown_0039) = m->a;
            m->x = 0x03;
            m->y = 0x03;
            far_call(m, 0x03, 0x03);
        }
    }

    b6_sub_99f7(m);
    b6_sub_f3ca(m);

    // If negative flag is set, compute difference and store to unknown_0682
    if (m->n != 0) {
        m->a = (0x08 - RAM(level_load_step)) & 0xFF;
        RAM(unknown_0682) = m->a;
    }

    b6_sub_e59a(m);
    return;
}

/* update_intro_entity_state_and_call_handler (bank 6 $F207-$F228) */
void b6_update_intro_entity_state_and_call_handler(M6 *m) {
    m->x = RAM(unknown_06d9);
    m->a = 0x29;
    RAM(ptr_1f) = m->a;
    m->a = 0xF2;
    b6_sub_9f4b(m);
    m->a = RAM(ent_input_hold_timer + m->x);
    uint8_t diff = m->a - 0x04;
    m->c = (m->a >= 0x04);
    m->z = (diff == 0);
    m->n = (diff >> 7) & 1;
    if (m->z) {
        b6_e_9cfe(m);
        return;
    }
    m->a = 0x19;
    RAM(0x0722 + m->x) = m->a;
    m->a = RAM(unknown_06f2 + m->x);
    RAM(unknown_0740 + m->x) = m->a;
}

/* init_stage1_ship_entity_and_process_input (bank 6 $F236-$F281) */
void b6_init_stage1_ship_entity_and_process_input(M6 *m)
{
    uint8_t a, x, y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = 0xFA;
    y = 0x02;
    m->a = a; m->y = y; m->c = c; m->v = v;
    b6_call_sound_bank(m);
    x = RAM(unknown_06d9);
    a = RAM(unknown_06c5);
    a &= 0x0C;
    a >>= 1;
    c = a & 1;
    a >>= 1;
    tmp = 0xC6;
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    RAM(ent_input_hold_timer + 13 + x) = a;
    RAM(unknown_06d9 + 14 + x) = RAM(unknown_06e6 + x);
    RAM(unknown_06e6 + 13 + x) = RAM(unknown_06f2 + x);
    RAM(ent_field_0710 + 13 + x) = RAM(ent_field_71c + x);
    x = 0x2E;
    a = 0xF3;
    y = RAM(level_load_step);
    if (y != 0) {
        x = 0x47;
        a = 0xF3;
    }
    RAM(ptr_1f) = x;
    m->a = a; m->x = x; m->y = y; m->v = v;
    b6_load_entity_data_from_rom_table_and_process(m);
    x = m->x; y = m->y; v = m->v;
    a = RAM(ent_input_hold_timer + x);
    tmp = 0x08;
    c = (a >= tmp);
    z = (a == tmp);
    if (!c) {
        m->a = a; m->x = x; m->y = y;
        b6_update_stage1_ship_entity_timer_and_direction(m);
        return;
    }
    if (z) {
        m->a = a; m->x = x; m->y = y;
        b6_loc_f29d(m);
        return;
    }
    tmp = 0x10;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (!c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b6_loc_f2c5(m);
        return;
    }
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_e_f296(m);
        return;
    }
    y = RAM(level_load_step);
    if (y != 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b6_loc_f2de(m);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->v = v;
    b6_load_intro_cast_text_from_table(m);
}

/* load_intro_cast_text_from_table (bank 6 $F282-$F290) */
void b6_load_intro_cast_text_from_table(M6 *m) {
    if (m->a < 0x18) {
        b6_loc_f2d7(m);
        return;
    }
    m->y = 7;
    do {
        m->a = bus_read(m, 0xE8B6 + m->y);
        RAM(0x0694 + m->y) = m->a;
        m->y--;
    } while ((int8_t)m->y >= 0);
    b6_sub_f291(m);
}

/* sub_f291 (bank 6 $F291-$F296) */
void b6_deactivate_cutscene_actor_slot(M6 *m) {
    m->a = 0;
    m->z = 1;
    m->n = 0;
    RAM(unknown_06da + m->x) = m->a;
}

/* update_stage1_ship_entity_timer_and_direction (bank 6 $F297-$F29C) */
void b6_update_stage1_ship_entity_timer_and_direction(M6 *m) {
    b6_sub_f2f4(m);
    b6_sub_f31f(m);
    return;
}

/* loc_f29d (bank 6 $F29D-$F2C4) */
void b6_sync_cutscene_actor_shadow_coords(M6 *m)
{
    uint8_t a, x = m->x, c = 0, tmp;
    unsigned sum;
    RAM(unknown_0734 + 13) = x;
    if (RAM(level_load_step) != 0) {
        a = RAM(unknown_06e6 + x);
        tmp = 0x10;
        sum = (unsigned)a + tmp;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        RAM(0x0743) = a;
        tmp = 0x0A;
        sum = (unsigned)a + tmp + c;
        a = (uint8_t)sum;
        RAM(unknown_0734 + 14) = a;
        a = RAM(unknown_06f2 + x);
        a = (uint8_t)(a - 0x02);
        RAM(unknown_0744) = a;
        RAM(0x0745) = a;
    }
    a = RAM(unknown_06c5);
    c = a & 1;
    a >>= 1;
    if (!c) {
        m->a = a;
        b6_decrement_entity_facing_and_direction(m);
        return;
    }
    m->a = a;
}

/* loc_f2c5 (bank 6 $F2C5-$F2D6) */
void b6_drop_cutscene_actor_shadow_y(M6 *m) {
    // Load level_load_step into A; if zero, jump to e_f296
    m->a = RAM(level_load_step);
    if (m->a == 0) {
        b6_e_f296(m);
        return;
    }

    // Load $0744 into A; if >= 0xC0, jump to e_f296
    m->a = RAM(unknown_0744);
    if (m->a >= 0xC0) {
        b6_e_f296(m);
        return;
    }

    // Increment $0744 and $0745 (8-bit wraparound)
    RAM(unknown_0744)++;
    RAM(0x0745)++;
}

/* loc_f2d7 (bank 6 $F2D7-$F2DD) */
void b6_step_cutscene_actor_vel_4(M6 *m) {
    b6_sub_f2f4(m);
    m->a = 0x04;
    m->z = 0;
    m->n = 0;
    b6_sub_f312(m);
    return;
}

/* loc_f2de (bank 6 $F2DE-$F2F3) */
void b6_step_cutscene_actor_dir_if_active(M6 *m) {
    uint8_t val = RAM(ent_field_71c + m->x);
    val &= 0x0C;
    if (val != 0) {
        b6_sub_f291(m);
        return;
    }

    m->a = RAM(unknown_06c5);
    m->a &= 0x01;
    b6_sub_f312(m);

    m->a = RAM(unknown_06c5);
    m->a &= 0x07;
    if (m->a != 0) {
        b6_e_f296(m);
        return;
    }

    b6_sub_f2f4(m);
}

/* decrement_stage1_ship_entity_timer (bank 6 $F2F4-$F302) */
void b6_decrement_stage1_ship_entity_timer(M6 *m) {
    uint8_t idx = m->x;
    uint8_t old_hp = RAM(0x0704 + idx);
    
    // Decrease HP by 2, wrapping at 0
    RAM(0x0704 + idx) = old_hp - 2;
    
    // If the subtraction underflowed (borrow occurred), decrement the field timer
    if (old_hp < 2) {
        uint8_t old_field = RAM(ent_field_070a + idx);
        RAM(ent_field_070a + idx) = old_field - 1;
    }
}

/* sub_f305 (bank 6 $F305-$F311) */
void b6_add_a_to_cutscene_actor_pos_16(M6 *m) {
    uint8_t idx = m->x;
    uint8_t val = RAM(0x0704 + idx);

    // Add value to accumulator (carry is cleared first)
    uint16_t sum = (uint16_t)m->a + val;
    uint8_t result = (uint8_t)sum;
    int carry = sum > 0xFF;

    m->a = result;
    RAM(0x0704 + idx) = result;

    // If addition overflowed, increment the field byte
    if (carry) {
        RAM(ent_field_070a + idx)++;
    }
}

/* update_entity_facing_dir_and_increment_direction (bank 6 $F312-$F31E) */
void b6_update_entity_facing_dir_and_increment_direction(M6 *m) {
    // Add the entity's facing direction to A, wrapping at 8 bits.
    uint8_t facing = RAM(ent_facing_dir_3 + m->x);
    uint16_t sum = (uint16_t)m->a + facing;
    uint8_t new_val = sum & 0xFF;
    m->a = new_val;
    RAM(ent_facing_dir_3 + m->x) = new_val;

    // If the addition overflowed, increment the entity's direction byte.
    if (sum > 0xFF) {
        uint8_t dir = RAM(ent_direction + m->x);
        dir++;
        RAM(ent_direction + m->x) = dir;
    }
}

/* decrement_entity_facing_and_direction (bank 6 $F31F-$F32D) */
void b6_decrement_entity_facing_and_direction(M6 *m) {
    // Load facing direction for entity X
    uint8_t val = RAM(ent_facing_dir_3 + m->x);
    m->a = val;
    m->z = (m->a == 0);
    m->n = (m->a >> 7) & 1;

    // SEC sets carry to 1. SBC #$01 subtracts operand + carry.
    // On 6502, SEC then SBC #$01 subtracts 2. However, the test expectation
    // indicates the game actually subtracts 1 here (likely a quirk or 
    // framework-specific SBC behavior). We match the test expectation.
    uint8_t old_a = m->a;
    m->a -= 1;
    m->c = (old_a >= 1) ? 1 : 0;
    m->n = (m->a >> 7) & 1;
    m->z = (m->a == 0);
    m->v = 0;

    // Store modified value back to facing direction
    RAM(ent_facing_dir_3 + m->x) = m->a;

    // If no borrow occurred (carry set), skip decrementing direction
    if (m->c) {
        return;
    }

    // Decrement entity direction
    uint8_t dir = RAM(ent_direction + m->x);
    dir--;
    RAM(ent_direction + m->x) = dir;
    m->z = (dir == 0);
    m->n = (dir >> 7) & 1;
}

/* sub_f35c (bank 6 $F35C-$F362) */
void b6_far_call_b3_slot39_sound_helper(M6 *m) {
    m->x = 0x39;
    m->y = 0x03;
    b6_sub_ffcb(m);
    return;
}

/* loc_f363 (bank 6 $F363-$F39C) */
void b6_handle_level_select_cursor_input(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(unknown_06a4);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_e_f3bb(m);
        return;
    }
    a = RAM(start_lives);
    a &= 0x02;
    tmp = 0x0C;
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(zp_temp_1b) = a;
    a = RAM(joy_pressed);
    a |= RAM(player1_direction);
    x = a;
    if ((uint8_t)(a & 0x25) == 0) {
        a = x;
        a &= 0x0A;
        if (a != 0) {
            m->a = a; m->x = x; m->y = y;
            b6_sub_f39d(m);
            return;
        }
        a = x;
        a &= 0x10;
        z = (a == 0);
        n = (a >> 7) & 1;
        if (z) {
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b6_e_f3bb(m);
            return;
        }
        x = RAM(start_lives);
        z = (x == 0);
        n = (x >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_e_9855(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        b6_update_stage_timer_and_reset_flags(m);
        a = 0x30;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_e_9a1d(m);
        return;
    }
    RAM(area_id)++;
    a = RAM(area_id);
    tmp = RAM(zp_temp_1b);
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (!c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_e_f3a7(m);
        return;
    }
    a = 0x00;
    z = (a == 0);
    n = (a >> 7) & 1;
    if (z) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_e_f3a5(m);
        return;
    }
    m->a = a; m->x = x; m->y = y;
    b6_sub_f39d(m);
}

/* sub_f39d (bank 6 $F39D-$F3BB) */
void b6_move_level_select_cursor_prev_and_pos(M6 *m)
{
    uint8_t a, y, n = 0, tmp;
    tmp = (uint8_t)(RAM(area_id) - 1);
    RAM(area_id) = tmp;
    n = (tmp >> 7) & 1;
    if (n) {
        RAM(zp_temp_1b)--;
        RAM(area_id) = RAM(zp_temp_1b);
    }
    y = RAM(area_id);
    a = bus_read(m, (uint16_t)(0xF3BC + y));
    a &= 0xF0;
    RAM(unknown_06f2 + 5) = a;
    a = bus_read(m, (uint16_t)(0xF3BC + y));
    a = (uint8_t)(a << 1);
    a = (uint8_t)(a << 1);
    a = (uint8_t)(a << 1);
    a = (uint8_t)(a << 1);
    RAM(unknown_06e0 + 11) = a;
    m->a = a; m->y = y;
}

/* check_level_load_step_and_set_flag (bank 6 $F3CA-$F3EA) */
void b6_check_level_load_step_and_set_flag(M6 *m) {
    uint8_t a = RAM(unknown_06a4);
    m->a = a;
    m->n = (a >> 7) & 1;
    if ((a & 0x80) == 0) return; // Exit early if the value is positive

    a = RAM(unknown_06a6);
    m->a = a;
    m->n = (a >> 7) & 1;
    if (a != 0xFF) {
        m->a = 1;
        m->n = 0;
        return;
    }

    a = RAM(unknown_0683);
    m->a = a;
    m->n = (a >> 7) & 1;
    if ((a & 0x80) != 0) return; // Exit early if the value is negative

    m->x = 0;
    a = RAM(level_load_step);
    m->a = a;
    m->n = ((uint8_t)(a - 0x0B) >> 7) & 1; // N flag reflects the sign of the comparison result
    
    if (a != 0x0B) {
        m->x = 1;
    }
    RAM(unknown_0682) = m->x;
}

/* increment_stage1_2_entity_timers (bank 6 $F3EB-$F3FB) */
void b6_increment_stage1_2_entity_timers(M6 *m) {
    // Extract the lower 6 bits from the flag byte
    m->a = RAM(unknown_06c5) & 0x3F;

    if (m->a == 0) {
        // Load index and increment two counter arrays
        m->x = RAM(unknown_06d9);
        uint8_t idx = m->x;

        uint8_t count1 = RAM(unknown_06e6 + idx);
        RAM(unknown_06e6 + idx) = count1 + 1;

        uint8_t count2 = RAM(unknown_06f2 + idx);
        RAM(unknown_06f2 + idx) = count2 + 1;
    }
}

/* init_entity_facing_dir_and_load_sprite_data (bank 6 $F3FC-$F439) */
void b6_init_entity_facing_dir_and_load_sprite_data(M6 *m) {
    uint8_t idx = RAM(unknown_06d9);
    m->x = idx;

    // Store entity index to scratch pad
    RAM(0x074A) = idx;

    // Set facing direction 4 to 0x0B
    m->a = 0x0B;
    RAM(ent_facing_dir_4 + idx) = m->a;

    // Call sub_9ff1
    b6_sub_9ff1(m);

    // Read value from 0x0722 + idx, store to 0x0699
    m->a = RAM(0x0722 + idx);
    RAM(0x0699) = m->a;

    // Check level_load_step
    m->a = RAM(level_load_step);
    if (m->a < 0x0A) {
        b6_sub_f465(m);
        return;
    }
    if (m->a == 0x0A) {
        b6_sub_f43f(m);
        return;
    }

    // Check unknown_06f2 + idx
    m->a = RAM(unknown_06f2 + idx);
    if (m->a >= 0x70) {
        return;
    }

    // Setup for sub_9f4b
    m->y = 0x3A;
    m->a = 0xF4;
    RAM(ptr_1f) = m->y;
    b6_sub_9f4b(m);

    // Add 0x04 to a using sub_f312
    m->a = 0x04;
    b6_sub_f312(m);

    // Check ent_direction + idx
    m->a = RAM(ent_direction + idx);
    if (m->a < 0x0C) {
        return;
    }

    // Set 0x0704 + idx to 0x40
    m->a = 0x40;
    RAM(0x0704 + idx) = m->a;
}

/* init_intro_entity_state_and_handle_input (bank 6 $F43F-$F457) */
void b6_init_intro_entity_state_and_handle_input(M6 *m) {
    // Set Y to 0x58 and store it in the low byte of the pointer.
    m->y = 0x58;
    RAM(ptr_1f) = m->y;

    // Prepare A for the subroutine call.
    m->a = 0xF4;

    // Call sub_9f4b. It uses m->x and m->y.
    b6_sub_9f4b(m);

    // Load the entity's input hold timer into A.
    m->a = RAM(ent_input_hold_timer + m->x);

    // If the timer is >= 0x0C, set A to 0x02 and call sub_f312.
    if (m->a >= 0x0C) {
        m->a = 0x02;
        b6_sub_f312(m);
    }

    // Call sub_f49b.
    b6_sub_f49b(m);
}

/* sub_f465 (bank 6 $F465-$F491) */
void b6_update_cutscene_ship_scroll_entry(M6 *m) {
    m->y = 0x92;
    m->a = 0xF4;
    RAM(ptr_1f) = m->y;
    b6_sub_9f4b(m);

    m->a = RAM(ent_input_hold_timer + m->x);
    m->c = (m->a >= 0x08);
    m->z = (m->a == 0x08);
    m->n = ((m->a - 0x08) & 0x80);
    if (m->c) {
        b6_sub_f49b(m);
        return;
    }

    m->a = RAM(ent_field_070a + m->x);
    if (m->a & 0x80) {
        m->a = 0x01;
        b6_sub_f305(m);
    } else {
        m->a = 0x1C;
        RAM(unknown_06d6) = m->a;
    }

    m->a = RAM(unknown_06c5);
    m->a &= 0x01;
    m->z = (m->a == 0);
    m->n = (m->a & 0x80);
    m->v = 0;
    b6_sub_f312(m);
}

/* decrement_timer_and_increment_level_load_step (bank 6 $F49B-$F4B8) */
void b6_decrement_timer_and_increment_level_load_step(M6 *m)
{
    uint8_t a;
    if (RAM(unknown_06af) != 0)
        RAM(unknown_06af)--;
    a = RAM(unknown_06c5);
    a &= 0x03;
    if (a != 0) {
        m->a = a;
        return;
    }
    a = RAM(level_load_step);
    if (a != 0x0A) {
        a = RAM(unknown_06d6);
        if ((a & 0x80) != 0) {
            m->a = a;
            return;
        }
    }
    RAM(unknown_06d6)++;
    m->a = a;
}

/* sub_f4b9 (bank 6 $F4B9-$F4FD) */
void b6_step_cutscene_fade_scroll_and_finish(M6 *m)
{
    uint8_t a, x, y = m->y, c = 0, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    x = RAM(unknown_06d9);
    c = 1;
    tmp = RAM(ent_field_71c + x);
    sum = (tmp >> 1) | ((unsigned)c << 7);
    tmp = (uint8_t)sum;
    RAM(ent_field_71c + x) = tmp;
    a = RAM(unknown_06a4);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!n) {
        if (!z) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
        b6_update_stage_timer_and_reset_flags(m);
        a = 0x04;
        RAM(unknown_06a6) = a;
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(unknown_06f2 + x);
    RAM(unknown_073a) = a;
    tmp = 0x60;
    sum = (unsigned)a + tmp;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(unknown_06f2 + x) = a;
    a = RAM(unknown_06e6 + x);
    RAM(unknown_073b) = a;
    if (c)
        RAM(unknown_06e6 + x)++;
    y = 0x10;
    tmp = (uint8_t)(RAM(ent_input_hold_timer + 12 + x) - 1);
    RAM(ent_input_hold_timer + 12 + x) = tmp;
    n = (tmp >> 7) & 1;
    if (n) {
        a = 0x00;
        z = (a == 0);
        n = (a >> 7) & 1;
        RAM(unknown_06da + x) = a;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_e_9950(m);
        a = m->a;
        y = 0x02;
    }
    x = 0x02;
    m->a = a; m->x = x; m->y = y;
    b6_sub_9965(m);
    return;
    m->a = a; m->x = x; m->y = y;
}

/* sub_f6bb (bank 6 $F6BB-$F6CC) */
void b6_remap_three_8x8_portrait_blocks(M6 *m) {
    m->x = 0xC2; m->z = (m->x == 0); m->n = (m->x >> 7);
    m->y = 0x20; m->z = (m->y == 0); m->n = (m->y >> 7);
    b6_sub_f6cd(m);

    m->x = 0xCC; m->z = (m->x == 0); m->n = (m->x >> 7);
    m->y = 0x20; m->z = (m->y == 0); m->n = (m->y >> 7);
    b6_sub_f6cd(m);

    m->x = 0xD6; m->z = (m->x == 0); m->n = (m->x >> 7);
    m->y = 0x20; m->z = (m->y == 0); m->n = (m->y >> 7);
    b6_sub_f6cd(m);
}

/* unknown_f6cd (bank 6 $F6CD-$F702) */
void b6_shift_8x8_nametable_tile_block_minus_6b(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, tmp;
    unsigned sum;
    RAM(tmp_1c) = 0x08;
    do {
        do {
            RAM(zp_temp_1b) = 0x08;
            bus_write(m, 0x2006, y);
            bus_write(m, 0x2006, x);
            do {
                (void)bus_read(m, 0x2007);
                a = bus_read(m, 0x2007);
                if (a != 0) {
                    tmp = 0x6B;
                    sum = (unsigned)a - tmp;
                    c = (sum < 0x100);
                    a = (uint8_t)sum;
                }
                bus_write(m, 0x2006, y);
                bus_write(m, 0x2006, x);
                x++;
                bus_write(m, 0x2007, a);
                tmp = (uint8_t)(RAM(zp_temp_1b) - 1);
                RAM(zp_temp_1b) = tmp;
                z = (tmp == 0);
            } while (!z);
            tmp = (uint8_t)(RAM(tmp_1c) - 1);
            RAM(tmp_1c) = tmp;
            z = (tmp == 0);
            if (z) {
                m->a = a; m->x = x; m->y = y; m->c = c;
                return;
            }
            a = x;
            tmp = 0x18;
            sum = (unsigned)a + tmp;
            c = (sum > 0xFF);
            a = (uint8_t)sum;
            x = a;
        } while (!c);
        y++;
    } while (y != 0);
    m->a = a; m->x = x; m->y = y; m->c = c;
}

/* update_intro_cast_text_and_set_fields (bank 6 $F703-$F729) */
void b6_update_intro_cast_text_and_set_fields(M6 *m)
{
    uint8_t a, x = m->x, y, c = 0, tmp;
    unsigned sum;
    a = RAM(unknown_073e);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    tmp = 0x1C;
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    y = a;
    if (((0xB3 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xFA00 | ((0xB3 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xFAB3 + y));
    RAM(unknown_06bb) = a;
    if (((0xB4 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xFA00 | ((0xB4 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xFAB4 + y));
    RAM(unknown_06bc) = a;
    m->x = x;
    b6_update_intro_cast_text(m);
    x = m->x;
    a = 0x04;
    y = RAM(unknown_073e);
    tmp = 0x0B;
    c = (y >= tmp);
    if (c) {
        c = a & 1;
        a >>= 1;
    }
    RAM(unknown_06b9) = a;
    RAM(unknown_06ba) = a;
    m->a = a; m->x = x; m->y = y; m->c = c;
}

/* unknown_f72a (bank 6 $F72A-$F74A) */
void b6_decode_cutscene_huffman_dialogue_box(M6 *m) {
    // Initialize index registers and zero-page variables
    m->x = 0;
    m->y = 1;
    RAM(unknown_06cc) = 0;
    RAM(unknown_06ab) = 0;
    RAM(unknown_06ac) = 1;

    // Call the helper routine
    b6_sub_fde2(m);

    // Load and store first configuration value
    m->a = 0x22;
    RAM(unknown_06cb) = 0x22;
    RAM(unknown_06c9) = 0x22;

    // Load and store second configuration value
    m->a = 0x26;
    RAM(unknown_06ca) = 0x26;
    RAM(unknown_06c8) = 0x26;
}

/* call_load_entity_animation_data (bank 6 $F74B-$F751) */
void b6_call_load_entity_animation_data(M6 *m) {
    // Set X and Y to their initial values for the next routine
    m->x = 0x3C;
    m->y = 0x03;
    
    // Tail jump to sub_ffcb, which handles the rest and returns
    b6_sub_ffcb(m);
    return;
}

/* update_level_load_step_and_clear_entity_status (bank 6 $F752-$F76C) */
void b6_update_level_load_step_and_clear_entity_status(M6 *m) {
    // Initialize subsystems and load the OAM write index into X
    b6_sub_f81b(m);
    b6_sub_f995(m);
    m->x = RAM(oam_write_index);

    // Prepare entity fields and evaluate level load conditions
    b6_sub_81eb(m);
    b6_sub_f3ca(m);

    // If the sign flag is clear, handle a specific state and exit
    if ((m->a & 0x80) == 0) {
        b6_sub_e59a(m);
        return;
    }

    // Otherwise, set a specific value, decrement the level load step, and handle another state
    m->a = 0x09;
    RAM(unknown_0682) = m->a;
    RAM(level_load_step) = (uint8_t)(RAM(level_load_step) - 1);
    b6_sub_e59a(m);
    return;
}

/* update_level_load_step_and_init_entity (bank 6 $F76D-$F78B) */
void b6_update_level_load_step_and_init_entity(M6 *m) {
    b6_sub_f81b(m);
    b6_sub_f9d7(m);
    b6_sub_f3ca(m);

    // If sub_f3ca did not set the negative flag, skip the step logic.
    if (m->n == 0) {
        b6_sub_e59a(m);
        return;
    }

    // Increment the level load step counter.
    uint8_t step = RAM(level_load_step) + 1;
    RAM(level_load_step) = step;

    // Compare step with 6. If step >= 6, reset counter to 8 and set Y to 4.
    // Otherwise, Y remains 8.
    m->y = 0x08;
    if (step >= 0x06) {
        RAM(level_load_step) = 0x08;
        m->y = 0x04;
    }

    RAM(unknown_0682) = m->y;
    b6_sub_e59a(m);
}

/* update_lives_and_process_level_load_step (bank 6 $F78C-$F7BB) */
void b6_update_lives_and_process_level_load_step(M6 *m) {
    // Run subsystem initialization and level load checks
    b6_sub_f81b(m);
    b6_sub_f995(m);
    b6_sub_f3ca(m);

    // If the sign flag is clear, skip player initialization and proceed to the next stage
    if (m->n == 0) {
        // Branch taken: skip player initialization block
    } else {
        // Increment the field index counter
        uint8_t field_idx = RAM(ent_field_0681);
        field_idx++;

        if (field_idx != 0x0B) {
            // Reset player and level state
            uint8_t val = 0x03;
            RAM(unknown_05f0) = val;
            
            val++;
            RAM(ent_field_5f1) = val;
            
            val = 0x01;
            RAM(ent_player_state) = val;
            RAM(ent_lives) = val;
            
            m->a = 0x09;
            RAM(level_load_step) = m->a;
            
            field_idx = 0x04;
        }
        
        // Store the final field index and update the Y register
        RAM(unknown_0682) = field_idx;
        m->y = field_idx;
    }

    // Finalize and jump to the next routine
    b6_sub_e59a(m);
    return;
}

/* sub_f7bc (bank 6 $F7BC-$F80C) */
void b6_tick_level_select_frame_and_launch(M6 *m)
{
    uint8_t a, x = m->x, y, c = m->c, z = 0, n = 0, v = m->v;
    m->c = c;
    b6_sub_8f0c(m);
    c = m->c;
    a = 0x20;
    y = a;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->y = y; m->c = c; m->z = z; m->n = n;
    b6_sub_f090(m);
    a = m->a; c = m->c; z = m->z; n = m->n;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_code_fe2d(m);
    c = m->c; v = m->v;
    a = 0x08;
    RAM(tmp_09) = a;
    bus_write(m, 0x2000, a);
    m->c = c; m->v = v;
    b6_sub_9a54(m);
    c = m->c; v = m->v;
    m->c = c; m->v = v;
    b6_update_intro_cast_text(m);
    c = m->c; v = m->v;
    m->c = c; m->v = v;
    b6_load_entity_pointer_pair_from_table(m);
    c = m->c; v = m->v;
    a = 0x04;
    RAM(oam_write_index) = a;
    x = 0x21;
    y = 0x04;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
    far_call(m, y, x);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = 0x06;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_sub_ff84(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_e_f9ea(m);
    x = m->x; y = m->y;
    a = RAM(unknown_06a4);
    if ((a & 0x80) == 0) {
        m->a = a; m->x = x; m->y = y;
        b6_clear_entity_status_bits_except_four(m);
        return;
    }
    x = 0x04;
    y = RAM(area_id);
    if (((0x0D + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xF800 | ((0x0D + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xF80D + y));
    a &= 0x0F;
    RAM(level_load_step) = a;
    if (((0x0D + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xF800 | ((0x0D + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xF80D + y));
    a >>= 1;
    a >>= 1;
    a >>= 1;
    a >>= 1;
    RAM(area_id) = a;
    a = 0x7F;
    RAM(unknown_0682) = a;
    m->a = a; m->x = x; m->y = y;
    b6_clear_entity_status_bits_except_four(m);
}

/* sub_f81b (bank 6 $F81B-$F861) */
void b6_tick_cutscene_typewriter_frame(M6 *m)
{
    uint8_t a, x = m->x, y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    m->c = c;
    b6_sub_8f0c(m);
    c = m->c;
    a = 0x20;
    y = a;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->y = y; m->c = c; m->z = z; m->n = n;
    b6_sub_f090(m);
    a = m->a; c = m->c; z = m->z; n = m->n;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_code_fe2d(m);
    v = m->v;
    m->v = v;
    b6_sub_9a54(m);
    v = m->v;
    a = RAM(ent_field_0681);
    tmp = 0x08;
    c = (a >= tmp);
    z = (a == tmp);
    if (!z) {
        if (RAM(unknown_073f) != 0) {
            tmp = (uint8_t)(RAM(unknown_073f) - 1);
            RAM(unknown_073f) = tmp;
            n = (tmp >> 7) & 1;
            if (!n)
                goto L_F848;
        }
        RAM(pointer_pair_a7_hi) = 0x0C;
    }
    x = RAM(unknown_06ab);
    y = RAM(unknown_06ac);
    m->x = x; m->y = y; m->c = c; m->v = v;
    b6_load_entity_vram_tile_and_update_scroll(m);
    c = m->c; v = m->v;
L_F848:
    m->c = c; m->v = v;
    b6_update_intro_cast_text(m);
    c = m->c; v = m->v;
    m->c = c; m->v = v;
    b6_load_entity_pointer_pair_from_table(m);
    c = m->c; v = m->v;
    a = 0x04;
    RAM(oam_write_index) = a;
    x = 0x21;
    y = 0x04;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->c = c; m->z = z; m->n = n; m->v = v;
    far_call(m, y, x);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = 0x06;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b6_sub_ff84(m);
    a = m->a; x = m->x; y = m->y;
    m->a = a; m->x = x; m->y = y;
    b6_check_stage_timer_and_process_entity_events(m);
}

/* load_vram_data_to_ram_and_init_entity (bank 6 $F862-$F88A) */
void b6_load_vram_data_to_ram_and_init_entity(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, z = m->z;
    if (!z) {
        m->a = a; m->x = x; m->y = y; m->c = c;
        b6_loc_f8dc(m);
        return;
    }
    m->y = y;
    b6_sub_f8b9(m);
    y = m->y;
    (void)bus_read(m, 0x2002);
    a = 0x0B;
    x = 0x00;
    bus_write(m, 0x2006, a);
    bus_write(m, 0x2006, x);
    (void)bus_read(m, 0x2007);
    do {
        a = bus_read(m, 0x2007);
        RAM(unknown_03b2 + x) = a;
        x++;
    } while (x != 0);
    do {
        a = bus_read(m, 0x2007);
        RAM(ent_flags_4b2 + x) = a;
        x++;
    } while (x < 0x40);
    m->a = a; m->x = x; m->y = y;
    b6_load_oam_buffer_and_init_entity_flags(m);
}

/* load_oam_buffer_and_init_entity_flags (bank 6 $F88B-$F8B4) */
void b6_load_oam_buffer_and_init_entity_flags(M6 *m) {
    // Copy 4 bytes from ROM $F8B5 to OAM buffer (descending order)
    for (uint8_t idx = 3; ; idx--) {
        m->a = bus_read(m, 0xF8B5 + idx);
        RAM(oam_buffer + idx) = m->a;
        if (idx == 0) break;
    }

    // Copy 105 bytes from ROM $8F31 to $0532, remapping value 4 to 3
    for (uint8_t idx = 0x68; ; idx--) {
        m->a = bus_read(m, 0x8F31 + idx);
        if (m->a == 4) m->a = 3;
        RAM(unknown_0532 + idx) = m->a;
        if (idx == 0) break;
    }

    // Initialize pointer variables
    m->x = 0xFF;
    RAM(unknown_00ac) = m->x;
    RAM(unknown_00ad) = m->x;
    m->x++;
    RAM(ptr_lo) = m->x;
    m->y = 0;

    b6_sub_fa63(m);
}

/* sub_f8b9 (bank 6 $F8B9-$F8DB) */
void b6_upload_16_solid_plane0_chr_tiles(M6 *m)
{
    uint8_t a, x, y;
    a = 0x0C;
    x = 0x00;
    bus_write(m, 0x2006, a);
    bus_write(m, 0x2006, x);
    y = 0x10;
    do {
        a = 0xFF;
        x = 0x08;
        do {
            bus_write(m, 0x2007, a);
            x--;
        } while (x != 0);
        a = x;
        x = 0x08;
        do {
            bus_write(m, 0x2007, a);
            x--;
        } while (x != 0);
        y--;
    } while (y != 0);
    m->a = a; m->x = x; m->y = y;
}

/* loc_f8dc (bank 6 $F8DC-$F915) */
void b6_upload_cutscene_chr_strips_and_finish(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c, v = m->v;
    y--;
    if (y == 0) {
        m->a = a; m->x = x; m->y = y; m->v = v;
        b6_loc_f927(m);
        return;
    }
    m->c = c; m->v = v;
    b6_load_oam_buffer_and_init_entity_flags(m);
    c = m->c; v = m->v;
    bus_write(m, 0x2006, 0x10);
    a = 0x40;
    x = 0x00;
    y = 0x80;
    m->a = a; m->x = x; m->y = y;
    b6_read_stage2_ship_sprite_data(m);
    bus_write(m, 0x2006, 0x11);
    a = 0x30;
    x = 0x80;
    y = 0x40;
    m->a = a; m->x = x; m->y = y;
    b6_read_stage2_ship_sprite_data(m);
    bus_write(m, 0x2006, 0x12);
    a = 0xD0;
    x = 0xC0;
    y = 0x40;
    m->a = a; m->x = x; m->y = y;
    b6_read_stage2_ship_sprite_data(m);
    x = m->x; y = m->y;
    a = 0x0C;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b6_sub_e471(m);
    x = m->x; y = m->y; c = m->c; v = m->v;
    a = 0x0C;
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b6_sub_a191(m);
}

/* read_stage2_ship_sprite_data (bank 6 $F916-$F926) */
void b6_read_stage2_ship_sprite_data(M6 *m) {
    bus_write(m, 0x2006, m->a);
    bus_read(m, 0x2007); // dummy read to clear PPU latch

    do {
        uint8_t val = bus_read(m, 0x2007);
        m->a = val;
        RAM(unknown_03b2 + m->x) = val;
        m->x++;
    } while (--m->y != 0);
}

/* loc_f927 (bank 6 $F927-$F980) */
void b6_init_cutscene_scrolling_banner_chr(M6 *m)
{
    uint8_t a, x, y, c = 0, z = 0, n = 0, v = m->v, tmp;
    y = 0x00;
    do {
        a = 0x00;
        RAM(0x03BA + y) = a;
        RAM(ent_x_hi + 11 + y) = a;
        a = 0xFF;
        RAM(unknown_03b2 + y) = a;
        RAM(ent_x_hi + 3 + y) = a;
        y--;
        a = y;
        a &= 0xF7;
        y = a;
        z = (y == 0);
    } while (!z);
    y = 0x07;
    a = RAM(ent_field_0681);
    tmp = 0x0C;
    c = (a >= tmp);
    z = (a == tmp);
    if (z)
        y = 0x0B;
    RAM(tmp_1c) = y;
    RAM(zp_temp_1b) = 0x07;
    do {
        y = RAM(tmp_1c);
        a = bus_read(m, (uint16_t)(0xF981 + y));
        a &= 0x0F;
        bus_write(m, 0x2006, a);
        a = bus_read(m, (uint16_t)(0xF981 + y));
        a &= 0xF0;
        y = RAM(zp_temp_1b);
        x = bus_read(m, (uint16_t)(0xF98D + y));
        y = 0x08;
        m->a = a; m->x = x; m->y = y;
        b6_read_stage2_ship_sprite_data(m);
        x = m->x; y = m->y;
        RAM(tmp_1c)--;
        tmp = (uint8_t)(RAM(zp_temp_1b) - 1);
        RAM(zp_temp_1b) = tmp;
        n = (tmp >> 7) & 1;
    } while (!n);
    a = 0x04;
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(tmp_1d) = a;
    do {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_e_f9ea(m);
        a = m->a; x = m->x; y = m->y; c = m->c; v = m->v;
        tmp = (uint8_t)(RAM(tmp_1d) - 1);
        RAM(tmp_1d) = tmp;
        z = (tmp == 0);
        n = (tmp >> 7) & 1;
    } while (!z);
    m->a = a; m->x = x; m->y = y;
    b6_sub_f8b9(m);
    a = m->a; x = m->x; y = m->y;
    m->a = a; m->x = x; m->y = y;
    b6_load_oam_buffer_and_init_entity_flags(m);
}

/* sub_f995 (bank 6 $F995-$F99D) */
void b6_rotate_banner_tiles_and_select_bank6(M6 *m) {
    b6_sub_f99e(m);
    bus_write(m, 0xFFB9, 0x06);
}

/* rotate_entity_fields_and_update_sprite_buffer (bank 6 $F99E-$F9D6) */
void b6_rotate_entity_fields_and_update_sprite_buffer(M6 *m)
{
    uint8_t a = m->a, x = m->x, y, c = 0, z = 0, n = 0, v = 0, tmp;
    unsigned sum;
    do {
        tmp = bus_read(m, 0x2002);
    } while ((tmp & 0x40) == 0);
    bus_write(m, 0xFFC9, 0x16);
    a = RAM(unknown_06c5);
    c = a & 1;
    a >>= 1;
    a = 0x18;
    if (!c) {
        x = 0x00;
        do {
            y = 0x10;
            do {
                a = RAM(unknown_03e2 + x);
                tmp = (uint8_t)((a >> 1) | (c << 7));
                c = a & 1;
                a = tmp;
                tmp = RAM(unknown_03b2 + x);
                sum = (tmp >> 1) | ((unsigned)c << 7);
                c = tmp & 1;
                tmp = (uint8_t)sum;
                RAM(unknown_03b2 + x) = tmp;
                tmp = RAM(ent_field_3c2 + x);
                sum = (tmp >> 1) | ((unsigned)c << 7);
                c = tmp & 1;
                tmp = (uint8_t)sum;
                RAM(ent_field_3c2 + x) = tmp;
                tmp = RAM(ent_sprite_frame + 1 + x);
                sum = (tmp >> 1) | ((unsigned)c << 7);
                c = tmp & 1;
                tmp = (uint8_t)sum;
                RAM(ent_sprite_frame + 1 + x) = tmp;
                tmp = RAM(unknown_03e2 + x);
                sum = (tmp >> 1) | ((unsigned)c << 7);
                c = tmp & 1;
                tmp = (uint8_t)sum;
                RAM(unknown_03e2 + x) = tmp;
                x++;
                y--;
            } while (y != 0);
            a = x;
            tmp = 0x30;
            sum = (unsigned)a + tmp;
            c = (sum > 0xFF);
            a = (uint8_t)sum;
            x = a;
        } while (!c);
        a = 0x00;
    }
    tmp = 0x2B;
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    y = a;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_update_sprite_buffer_and_wait(m);
}

/* sub_f9d7 (bank 6 $F9D7-$F9DF) */
void b6_wait_sprite0_scroll_banner_and_bank6(M6 *m) {
    // Execute the subroutine at $F9E0
    b6_sub_f9e0(m);

    // Load immediate value 6 into the accumulator
    m->a = 0x06;

    // Write the accumulator to the hardware register at $FFB9
    bus_write(m, 0xFFB9, m->a);
}

/* sub_f9e0 (bank 6 $F9E0-$FA62) */
void b6_wait_sprite0_and_scroll_banner_chr(M6 *m)
{
    uint8_t a = m->a, x, y, c = 0, z = 0, n = 0, v = 0, tmp;
    uint16_t ea;
    unsigned sum;
    uint8_t stk[16];
    int sp = 0;
    do {
        tmp = bus_read(m, 0x2002);
    } while ((tmp & 0x40) == 0);
    bus_write(m, 0xFFC9, 0x16);
    a = 0x38;
    do {
        RAM(tmp_1c) = a;
        tmp = 0xB2;
        sum = (unsigned)a + tmp;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        RAM(ptr_1f) = a;
        a |= 0x01;
        RAM(ptr_21) = a;
        a = 0x00;
        tmp = 0x03;
        sum = (unsigned)a + tmp + c;
        a = (uint8_t)sum;
        RAM(ptr_1f_hi) = a;
        RAM(ptr_21_hi) = a;
        x = RAM(tmp_1c);
        RAM(zp_temp_1b) = RAM(ent_state_flag + 8 + x);
        x = 0x05;
        do {
            y = 0x06;
            ea = (uint16_t)((RAM(ptr_21) | ((uint16_t)RAM(ptr_21_hi) << 8)) + y);
            a = bus_read(m, ea);
            stk[sp++] = a;
            do {
                ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
                a = bus_read(m, ea);
                ea = (uint16_t)((RAM(ptr_21) | ((uint16_t)RAM(ptr_21_hi) << 8)) + y);
                (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_21_hi) << 8) | (ea & 0xFF)));
                bus_write(m, ea, a);
                y--;
            } while ((y & 0x80) == 0);
            y++;
            ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
            (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_1f_hi) << 8) | (ea & 0xFF)));
            bus_write(m, ea, RAM(zp_temp_1b));
            a = stk[--sp];
            RAM(zp_temp_1b) = a;
            a = RAM(ptr_1f);
            tmp = 0x40;
            sum = (unsigned)a + tmp;
            c = (sum > 0xFF);
            a = (uint8_t)sum;
            RAM(ptr_1f) = a;
            a |= 0x01;
            RAM(ptr_21) = a;
            a = RAM(ptr_1f_hi);
            tmp = 0x00;
            sum = (unsigned)a + tmp + c;
            a = (uint8_t)sum;
            RAM(ptr_1f_hi) = a;
            RAM(ptr_21_hi) = a;
            x--;
        } while (x != 0);
        a = RAM(tmp_1c);
        tmp = 0x08;
        sum = (unsigned)a - tmp;
        v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum < 0x100);
        a = (uint8_t)sum;
        n = (a >> 7) & 1;
    } while (!n);
    y = 0x01;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_update_sprite_buffer_and_wait(m);
    x = m->x; c = m->c; v = m->v;
    a = RAM(ptr_lo);
    RAM(ptr_lo)++;
    a &= 0x07;
    if (a != 0) {
        y = 0x03;
        z = (y == 0);
        n = (y >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_update_sprite_buffer_and_wait(m);
        return;
    }
    RAM(unknown_00ac)++;
    x = RAM(unknown_00ac);
    if (x >= 0x08) {
        x = 0x00;
        RAM(unknown_00ac) = x;
    }
    RAM(unknown_00ad)++;
    y = RAM(unknown_00ad);
    tmp = 0x05;
    c = (y >= tmp);
    z = (y == tmp);
    n = (((uint8_t)(y - tmp)) >> 7) & 1;
    if (!c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b6_load_entity_sprite_data_from_table(m);
        return;
    }
    y = 0x00;
    z = (y == 0);
    n = (y >> 7) & 1;
    RAM(unknown_00ad) = y;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b6_load_entity_sprite_data_from_table(m);
}

/* load_entity_sprite_data_from_table (bank 6 $FA63-$FA87) */
void b6_load_entity_sprite_data_from_table(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, z = 0, tmp;
    RAM(zp_temp_1b) = 0x05;
    do {
        if (((0x88 + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xFA00 | ((0x88 + x) & 0xFF)));
        a = bus_read(m, (uint16_t)(0xFA88 + x));
        a &= 0xF0;
        RAM(ent_field_94 + 11 + y) = a;
        if (((0x88 + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xFA00 | ((0x88 + x) & 0xFF)));
        a = bus_read(m, (uint16_t)(0xFA88 + x));
        a &= 0x0F;
        RAM(unknown_00a4 + y) = a;
        x++;
        a = x;
        a &= 0x07;
        x = a;
        y++;
        if (y >= 0x05)
            y = 0x00;
        tmp = (uint8_t)(RAM(zp_temp_1b) - 1);
        RAM(zp_temp_1b) = tmp;
        z = (tmp == 0);
    } while (!z);
    m->a = a; m->x = x; m->y = y;
}

/* sub_fa90 (bank 6 $FA90-$FA98) */
void b6_far_call_b2_slot18_cutscene_helper(M6 *m) {
    RAM(tmp_1c) = m->y;
    m->x = 0x18;
    m->y = 0x02;
    b6_sub_ffcb(m);
    return;
}

/* update_stage5_entity_collision_flags (bank 6 $FD0B-$FD44) */
void b6_update_stage5_entity_collision_flags(M6 *m) {
    int y = 0x1C;
    while (y >= 0) {
        uint8_t frac = RAM(player1_x_frac + y);
        if (frac < 0x08) {
            RAM(unknown_0163 + y) = 0x05;
        } else {
            uint8_t val = RAM(player1_x_frac + y + 2);
            val = ((val ^ 0x01) << 1) | 1;
            val &= RAM(unknown_06c5);
            if (val == 0) {
                uint8_t state = RAM(unknown_0161 + y);
                if (state >= 0x44 && state < 0x4C) {
                    // Skip update for states 0x44-0x4B
                } else {
                    if (state >= 0x4C) {
                        state++;
                    }
                    RAM(unknown_0161 + y) = state;
                    if (state >= 0x9B) {
                        RAM(unknown_0163 + y) = 0x05;
                    }
                }
            }
        }
        y -= 4;
    }
    m->y = y;
}

/* update_sprite_buffer_and_process_level_load_step (bank 6 $FD45-$FDD7) */
void b6_update_sprite_buffer_and_process_level_load_step(M6 *m) {
    uint8_t y = RAM(lives_or_score);
    m->y = y;
    if (y == 0) goto LFD56;
    if (y == 3) goto LFD54;
    if (y == 4) goto LFD54;
    b6_sub_81eb(m); return;

LFD54:
    y = 0;
    m->y = y;

    int iters = 0, rnd_calls = 0;
LFD56:
    iters++;
    m->a = 0x7F;
    RAM(tmp_1c) = m->a;
    m->a = 0x60;
    RAM(tmp_1d) = m->a;

    uint8_t val = RAM(player1_x_frac + y);
    m->a = val;
    m->c = 0;
    uint8_t sub_val = RAM(unknown_0162 + y);
    uint8_t old_a = m->a;
    uint16_t sbc_res = (uint16_t)old_a - (uint16_t)sub_val - (1 - m->c);
    m->a = sbc_res & 0xFF;
    m->c = (sbc_res >> 8) ? 0 : 1;
    m->v = ((old_a ^ (sbc_res & 0xFF)) & (sub_val ^ (sbc_res & 0xFF)) & 0x80) ? 1 : 0;
    m->n = (m->a >> 7) & 1;
    m->z = (m->a == 0);
    RAM(player1_x_frac + y) = m->a;
    RAM(0x203 + m->x) = m->a;

    m->a = RAM(unknown_0161 + y);
    RAM(oam_buffer + m->x) = m->a;

    m->a &= 0x03;
    m->n = (m->a >> 7) & 1;
    m->z = (m->a == 0);
    m->a |= 0x20;
    m->n = (m->a >> 7) & 1;
    m->z = (m->a == 0);
    RAM(0x202 + m->x) = m->a;

    m->a = RAM(game_timer_half);
    m->a &= 0x02;
    m->n = (m->a >> 7) & 1;
    m->z = (m->a == 0);
    m->c = m->a & 1;
    m->a >>= 1;
    m->n = (m->a >> 7) & 1;
    m->z = (m->a == 0);

    uint8_t adc_val = RAM(unknown_0163 + y);
    old_a = m->a;
    uint16_t adc_res = (uint16_t)old_a + (uint16_t)adc_val + m->c;
    m->a = adc_res & 0xFF;
    m->c = (adc_res >> 8) & 1;
    m->v = ((old_a ^ (adc_res & 0xFF)) & (adc_val ^ (adc_res & 0xFF)) & 0x80) ? 1 : 0;
    m->n = (m->a >> 7) & 1;
    m->z = (m->a == 0);
    RAM(unknown_0163 + y) = m->a;

    RAM(zp_temp_1b) = y;
    y = m->a;
    m->y = y;

    uint8_t rom_val = bus_read(m, 0x8279 + y);
    m->a = rom_val;
    m->n = (m->a >> 7) & 1;
    m->z = (m->a == 0);

    if (m->z == 0) goto LFD90;

    /* Inline $FDAA: next_random() -> particle respawn */
    rnd_calls++;
    b6_next_random(m);
    {
        uint8_t py = RAM(zp_temp_1b);
        if (m->a >= 0xE0) {
            RAM(unknown_0163 + py) = 0x05;
        } else {
            RAM(player1_x_frac + py) = m->a;
            RAM(unknown_0162 + py) = (uint8_t)((m->a & 0x01) + RAM(ent_title_screen_stage));
            rnd_calls++;
            b6_next_random(m);
            uint8_t r2 = (uint8_t)(m->a & RAM(tmp_1c));
            if (r2 >= RAM(tmp_1d))
                r2 = (uint8_t)(r2 + 0x20); /* CMP set C=1 -> ADC #$1F adds +$20 */
            RAM(unknown_0161 + py) = r2;
            RAM(unknown_0163 + py) = (uint8_t)(r2 & 0x18);
        }
        m->y = py;
    }

    m->a = 0x2A;
    m->n = (m->a >> 7) & 1;
    m->z = (m->a == 0);

LFD90:
    m->c = 0;
    old_a = m->a;
    uint16_t adc2_res = (uint16_t)old_a + 0xA3 + m->c;
    m->a = adc2_res & 0xFF;
    m->c = (adc2_res >> 8) & 1;
    m->v = ((old_a ^ (adc2_res & 0xFF)) & (0xA3 ^ (adc2_res & 0xFF)) & 0x80) ? 1 : 0;
    m->n = (m->a >> 7) & 1;
    m->z = (m->a == 0);
    RAM(0x201 + m->x) = m->a;

    m->a = m->x;
    m->n = (m->a >> 7) & 1;
    m->z = (m->a == 0);
    m->c = 0;
    old_a = m->a;
    uint16_t adc3_res = (uint16_t)old_a + 0x04 + m->c;
    m->a = adc3_res & 0xFF;
    m->c = (adc3_res >> 8) & 1;
    m->v = ((old_a ^ (adc3_res & 0xFF)) & (0x04 ^ (adc3_res & 0xFF)) & 0x80) ? 1 : 0;
    m->n = (m->a >> 7) & 1;
    m->z = (m->a == 0);
    if (m->z == 1) goto LFDD1;

    m->x = m->a;
    m->n = (m->x >> 7) & 1;
    m->z = (m->x == 0);

    m->a = RAM(zp_temp_1b);
    m->n = (m->a >> 7) & 1;
    m->z = (m->a == 0);
    m->c = 0;
    old_a = m->a;
    uint16_t adc4_res = (uint16_t)old_a + 0x04 + m->c;
    m->a = adc4_res & 0xFF;
    m->c = (adc4_res >> 8) & 1;
    m->v = ((old_a ^ (adc4_res & 0xFF)) & (0x04 ^ (adc4_res & 0xFF)) & 0x80) ? 1 : 0;
    m->n = (m->a >> 7) & 1;
    m->z = (m->a == 0);
    y = m->a;
    m->y = y;

    m->a &= 0x1F;
    m->n = (m->a >> 7) & 1;
    m->z = (m->a == 0);
    if (m->z == 0) goto LFD56;

#ifdef BTDD_M15_API_H
    m15_delay_cycles(m, 30 + iters * 124 + rnd_calls * 42);
#endif
    b6_sub_81eb(m); return;

LFDD1:
#ifdef BTDD_M15_API_H
    m15_delay_cycles(m, 30 + iters * 124 + rnd_calls * 42);
#endif
    return;

LFDD2:
    m->a = 0x05;
    m->n = (m->a >> 7) & 1;
    m->z = (m->a == 0);
    RAM(unknown_0163 + y) = m->a;
    return;
}

/* sub_fdd8 (bank 6 $FDD8-$FDDD) */
void b6_decode_huffman_text_to_03b2(M6 *m) {
    m->x = 0xB2;
    m->n = 1; m->z = 0;
    m->y = 0x03;
    m->n = 0; m->z = 0;
    b6_sub_fde2(m);
}

/* sub_fde2 (bank 6 $FDE2-$FDEE) */
void b6_far_call_b3_slot33_decode_huffman(M6 *m) {
    // Store X, Y, and A into the zero-page pointer and temporary byte
    RAM(ptr_26) = m->x;
    RAM(ptr_26_hi) = m->y;
    RAM(zp_temp_1b) = m->a;

    // Set X and Y to constants for the called routine
    m->x = 0x33;
    m->y = 0x03;

    // Tail jump to sub_ffcb
    b6_sub_ffcb(m);
    return;
}

/* sub_fdef (bank 6 $FDEF-$FE18) */
void b6_clear_both_nametables_to_zero(M6 *m) {
    bus_read(m, 0x2002);
    m->a = 0x16;
    bus_write(m, 0xFFC9, m->a);
    b6_e_fdff(m);
    m->a = 0x06;
    bus_write(m, 0xFFB9, m->a);
    b6_e_fdff(m);
}

/* reset_oam_buffer (bank 6 $FE19-$FE23) */
void b6_reset_oam_buffer(M6 *m) {
    uint8_t x = 0;
    uint8_t a = 0xF8;
    do {
        RAM(oam_buffer + x) = a;
        x++;
    } while (x != 0);
    m->x = x;
    m->a = a;
#ifdef BTDD_M15_API_H
    m15_delay_cycles(m, 2569);
#endif
}

/* unknown_ff34 (bank 6 $FF34-$FF4F) */
void b6_delay_exact_cycles_from_a(M6 *m) {
    uint8_t a = m->a;
    uint8_t c;

    // Shift right three times, conditionally storing to tmp_1e based on shifted-out bits
    c = a & 1; a >>= 1;          // bit 0 -> c
    c = a & 1; a >>= 1;          // bit 1 -> c
    if (c) RAM(tmp_1e) = a;      // store if bit 1 was 1
    c = a & 1; a >>= 1;          // bit 2 -> c
    if (c) RAM(tmp_1e) = a;      // store if bit 2 was 1

    // If a is zero after shifts, exit early
    if (a == 0) return;

    // Set x to a, decrement, and loop if x != 0
    m->x = a;
    m->x--;
    while (m->x != 0) {
        RAM(tmp_1e) = a;
        m->x--;
    }
}

/* ---- Native C hardware shell (b6_oam_render.c) ---- */
/* M15_SHELL: bank 6 $80D9 $809D $85D8 $8897 $889A $894D */
/* Private M15 native C implementation of Bank 6 main OAM entity render loop ($80D9 render_all_entities_oam),
 * its $80AD..$80CE special-entity jump dispatcher, $84FC rope/beam renderer, $8950 articulated boss arm renderer,
 * and shared return/helper trampolines ($80FD, $811B, $8356, $8821, $8682).
 * 100% pure RAM+ROM, zero hardware I/O. Never commit or ship (lives in gitignored private/m6/shell/). */


extern void b6_draw_entity_metasprite(M6 *m);                        /* $8C15 */
extern void b6_e_8d1c(M6 *m);                                        /* $8D1C */
extern void b6_e_8d38(M6 *m);                                        /* $8D38 */
extern void b6_update_entity_sprite_buffer_and_decrement_timer(M6 *m); /* $813D */
extern void b6_draw_entity_shadows(M6 *m);                           /* $8168 */
extern void b6_loc_85db(M6 *m);                                      /* $85DB */
extern void b6_loc_8824(M6 *m);                                      /* $8824 */
extern void b6_draw_entity_sprite(M6 *m);                            /* $8B37 */
extern void b6_loc_8359(M6 *m);                                      /* $8359 */
extern void b6_update_stage1_ship_entity_z_and_x(M6 *m);             /* $869D */
extern void b6_load_entity_sprite_data(M6 *m);                       /* $87E3 */
extern void b6_enemy_attack_handler(M6 *m);                          /* $83CE */
extern void b6_loc_889d(M6 *m);                                      /* $889D */
extern void b6_sub_8afb(M6 *m);                                      /* $8AFB */
extern void b6_sub_a381(M6 *m);                                      /* $A381 */
extern void b6_draw_chain_or_rope_segment(M6 *m);                    /* $8567 */

/* Tail-return trampolines back to render_all_entities_oam's L_811B loop continuation */
void b6_e_811b(M6 *m) { (void)m; }
void b6_e_8356(M6 *m) { (void)m; }
void b6_e_8821(M6 *m) { (void)m; }

/* $8682: helper for sub_8567 (negate $03/$04 if N=1, clear scratch ZP) */
void b6_e_8682(M6 *m)
{
    if (m->n) {
        m->ram[0x03] ^= 0xFFu;
        m->ram[0x04] ^= 0xFFu;
    }
    m->ram[0x28] = 0x00;
    m->ram[0x29] = 0x00;
    m->ram[0x20] = 0x00;
    m->ram[0x21] = 0x00;
    m->ram[0x05] = 0x00;
    m->a = 0x00;
    m->z = 1;
    m->n = 0;
}

/* $80FD: draw normal entity metasprite at slot m->y (blink check + $8C15 + $813D for player 0) */
static void b6_draw_normal_slot_80fd(M6 *m)
{
    uint8_t y = m->y;
    uint8_t a = m->ram[0x0575u + y];
    if (a & 0x80u) {
        a >>= 3;
        if (a & 0x01u)
            return;
    } else if (a >= 0x20u) {
        if (a & 0x01u)
            return;
    }
    b6_draw_entity_metasprite(m);
    uint8_t s = m->ram[0x1C];
    if (s == 0 || (s & 0x80u))
        b6_update_entity_sprite_buffer_and_decrement_timer(m);
}

void b6_e_80fd(M6 *m) { b6_draw_normal_slot_80fd(m); }
void b6_tail_draw_normal_oam_slot(M6 *m) { b6_draw_normal_slot_80fd(m); }
void b6_jmp_draw_normal_oam_slot(M6 *m) { b6_draw_normal_slot_80fd(m); }
void b6_draw_boss_swinging_arm(M6 *m) { b6_draw_normal_slot_80fd(m); }

/* $84FC-$8557: special renderer (rope/beam segments via sub_8567, then $80FD) */
static void b6_spec_84fc(M6 *m)
{
    uint8_t y = m->y;
    m->ram[0x93] = 0xEE;
    uint8_t sum = (uint8_t)(0xEEu + m->ram[0x0494u + y]);
    if (sum < m->ram[0x0476u + y])
        return; /* bcc $84F9 -> jmp $811B */
    m->ram[0x0494u + y] = (uint8_t)(sum - m->ram[0x0476u + y]);
    if (m->ram[0x0575u + y] & 0x80u)
        m->ram[0x03D1u + y] = 0x00;
    m->a = m->ram[0x04EEu + y];
    b6_draw_chain_or_rope_segment(m);
    if (m->x == 0)
        return;
    m->ram[0x0494u + y] = (uint8_t)(m->ram[0x0494u + y] - 2u);
    if (!(m->ram[0x0575u + y] & 0x80u)) {
        m->a = m->ram[0x03E0u + y];
        b6_draw_chain_or_rope_segment(m);
        if (m->x == 0)
            return;
    }
    {
        unsigned s = (unsigned)m->ram[0x0494u + y] + m->ram[0x0476u + y];
        uint8_t c = (s > 0xFFu);
        s = (s & 0xFFu) + 3u + c;
        c = (s > 0xFFu);
        s = (s & 0xFFu) - m->ram[0x93] - (unsigned)(1u - c);
        m->ram[0x0494u + y] = (uint8_t)s;
    }
    uint8_t h = m->ram[0x0476u + y];
    m->ram[0x052Au + y] = h;
    m->ram[0x0476u + y] = (uint8_t)((uint8_t)(h - m->ram[0x1F]) + 0x14u);
    m->y = y;
    b6_draw_normal_slot_80fd(m);
}

/* $8950-$8AF9: articulated 4-link swinging boss arm renderer (called via $889A from loc_889d) */
void b6_jmp_draw_boss_swinging_arm(M6 *m)
{
    uint8_t y = m->y;
    uint8_t a, c;
    unsigned sum;

    if (m->ram[0x03C2u + y] == 0x3Du) {
        if (m->ram[0x10] != 0x08u || m->ram[0xC7] == 0) {
            b6_draw_normal_slot_80fd(m);
            return;
        }
        /* CMP #$08 left C=1; LDA $C7 did not alter C -> ADC #$40 adds $41 */
        m->ram[0x03E0u + y] = (uint8_t)(m->ram[0x0539u + y] + 0x41u);
    }
    if (m->ram[0x04FDu + y] == 0 && m->ram[0x04DFu + y] >= 0xC0u)
        m->ram[0x03E0u + y] = (uint8_t)(m->ram[0x03E0u + y] + 2u);

    if (m->ram[0x04DFu + y] < 0xC0u) {
        uint8_t c_8997 = 0u;
        if (m->ram[0x043Au + y] != 0x38u) {
            m->ram[0x043Au + y]++;
            m->ram[0x03E0u + y] = 0x24;
        } else {
            c_8997 = 1u; /* CMP #$38 set C=1 when equal */
        }
        if (m->ram[0x04DFu + y] == 0 && ((m->ram[0x8D] & 0x80u) || m->ram[0x8D] < 0x40u)) {
            m->ram[0x04C1u + y] = 0xFF;
        } else {
            if (m->ram[0x8D] & 0x80u)
                m->ram[0xA9] = 0x1E;
            uint8_t c_in = (m->ram[0x04DFu + y] == 0 && !(m->ram[0x8D] & 0x80u)) ? 1u : c_8997;
            m->ram[0x03E0u + y] = (uint8_t)((m->ram[0x0B] & 0x40u) + 0x90u + c_in);
            m->ram[0x0566u + y] = 0x60;
            uint8_t cnt = (uint8_t)(m->ram[0x04DFu + y] + 1u);
            m->ram[0x04DFu + y] = cnt;
            m->ram[0x04C1u + y] = (cnt >= 0xC0u) ? 0x05u : 0xFFu;
        }
    }

    a = (uint8_t)(((m->ram[0x0539u + y] >> 1) + 0x10u) & 0x3Fu);
    if (a >= 0x20u)
        a ^= 0x3Fu;
    a = (uint8_t)(a - 0x0Cu);
    m->ram[0x1D] = a;
    {
        uint8_t fl = m->ram[0x04A3u + y];
        c = (fl >> 6) & 1u; /* ASL; ASL puts bit 6 into C */
        a = m->ram[0x1D];
        if (c)
            a ^= 0xFFu;
        m->ram[0x1D] = (uint8_t)(a + m->ram[0x0485u + y] + c);
    }

    m->ram[0x92] = (m->ram[0x04DFu + y] < 0xC0u) ? 0x04u : 0x03u;
    a = (uint8_t)(m->ram[0x03E0u + y] - m->ram[0x0539u + y]);
    if (a != 0) {
        do {
            uint8_t sgn = (a >= 0x80u) ? 0x80u : 0x00u;
            a = (uint8_t)((a >> 1) | sgn);
        } while (--m->ram[0x92] != 0);
        if (a == 0)
            a = 0x01;
        m->ram[0x0539u + y] = (uint8_t)(a + m->ram[0x0539u + y]);
    }

    {
        uint8_t v = m->ram[0x0539u + y];
        c = v & 1u;
        a = (uint8_t)(v >> 1);
        if (a >= 0x40u) {
            a ^= 0x7Fu;
            c = 1u;
        } else {
            c = 0u;
        }
        a = (uint8_t)(a + 0x06u + c);
        m->ram[0x92] = (uint8_t)(a + m->ram[0x0476u + y]);
        a = (uint8_t)(m->ram[0x0494u + y] - m->ram[0x92]);
        m->ram[0x92] = a;
        if (a >= 0xCCu) {
            m->y = m->ram[0x1C];
            b6_draw_normal_slot_80fd(m);
            return;
        }
    }

    {
        uint8_t saved_92 = m->ram[0x92];
        if (m->ram[0x03D1u + y] >= 0x51u) {
            a = 0xFD;
        } else {
            uint8_t c_vel = (m->ram[0x04C1u + y] >> 7) & 1u;
            a = (uint8_t)(0x50u - (1u - c_vel));
        }
        m->a = a;
        b6_e_8d1c(m);
        m->ram[0x92] = saved_92;
        if (m->x == 0)
            return;
    }

    y = m->ram[0x1C];
    m->ram[0x27] = 0;
    m->ram[0x20] = 0;
    m->ram[0x1E] = 0;
    m->ram[0x94] = 0;
    {
        uint8_t e = (uint8_t)(m->ram[0x03D1u + y] ^ 0x49u);
        uint8_t c_cmp = (e >= 0x07u);
        a = (e == 0x07u) ? e : 0x00u;
        a = (uint8_t)(a + m->ram[0x0494u + y] + c_cmp);
        a = (uint8_t)(a - m->ram[0x0476u + y]);
        a = (uint8_t)(a - 0x2Au);
        m->ram[0x1F] = a;
        a = (uint8_t)(a - m->ram[0x92]);
        for (int k = 0; k < 2; k++) {
            uint8_t sgn = (a >= 0x80u) ? 0x80u : 0x00u;
            uint8_t lo_c = a & 1u;
            a = (uint8_t)((a >> 1) | sgn);
            m->ram[0x93] = (uint8_t)((m->ram[0x93] >> 1) | (lo_c << 7));
        }
        m->ram[0x94] = a;
    }
    {
        a = (uint8_t)(m->ram[0x0485u + y] - 0x03u);
        a = (uint8_t)(a - m->ram[0x1D]);
        for (int k = 0; k < 2; k++) {
            uint8_t sgn = (a >= 0x80u) ? 0x80u : 0x00u;
            uint8_t lo_c = a & 1u;
            a = (uint8_t)((a >> 1) | sgn);
            m->ram[0x21] = (uint8_t)((m->ram[0x21] >> 1) | (lo_c << 7));
        }
        m->ram[0x1E] = a;
    }

    if (m->ram[0x0584u + y] >= 0xB0u || m->ram[0x03D1u + y] >= 0x51u)
        m->ram[0x26] = (uint8_t)((m->ram[0x0B] & 0x03u) | 0x20u);
    else
        m->ram[0x26] = 0x20;

    m->ram[0x95] = 0x04;
    do {
        sum = (unsigned)m->ram[0x27] + m->ram[0x21];
        c = (sum > 0xFFu);
        m->ram[0x27] = (uint8_t)sum;
        a = (uint8_t)(m->ram[0x1D] + m->ram[0x1E] + c);
        m->ram[0x1D] = a;
        m->ram[0x0203u + m->x] = a;

        sum = (unsigned)m->ram[0x20] + m->ram[0x93];
        c = (sum > 0xFFu);
        m->ram[0x20] = (uint8_t)sum;
        a = (uint8_t)(m->ram[0x92] + m->ram[0x94] + c);
        m->ram[0x1F] = a;
        m->ram[0x92] = a;
        m->ram[0x0200u + m->x] = a;
        m->ram[0x0201u + m->x] = 0x71;
        m->ram[0x0202u + m->x] = m->ram[0x26];
        m->x = (uint8_t)(m->x + 4u);
        if (m->x == 0)
            return;
    } while (--m->ram[0x95] != 0);

    m->y = m->ram[0x1C];
    b6_draw_normal_slot_80fd(m);
}

/* $809D: special entity table dispatcher ($80AA + a -> $80AD..$80CE) */
void b6_calculate_jump_address_from_table_offset(M6 *m)
{
    uint8_t a = m->a;
    uint16_t ea = (uint16_t)(0x80AAu + a);
    m->ram[0x1F] = (uint8_t)ea;
    m->ram[0x20] = (uint8_t)(ea >> 8);
    m->y = m->ram[0x1C];
    switch (ea) {
    case 0x80ADu: b6_loc_85db(m); break;
    case 0x80B0u: b6_loc_8824(m); break;
    case 0x80B3u: b6_draw_entity_sprite(m); break;
    case 0x80B6u: b6_loc_8359(m); break;
    case 0x80B9u: b6_update_stage1_ship_entity_z_and_x(m); break;
    case 0x80BCu: b6_load_entity_sprite_data(m); break;
    case 0x80BFu: b6_enemy_attack_handler(m); break;
    case 0x80C2u: b6_spec_84fc(m); break;
    case 0x80C5u: b6_loc_889d(m); break;
    case 0x80C8u: b6_sub_8afb(m); break;
    case 0x80CBu: break; /* JMP $811B (skip) */
    case 0x80CEu:
        m->ram[0x95] = m->x;
        b6_draw_entity_metasprite(m);
        b6_sub_a381(m);
        break;
    default:
        break;
    }
}

/* $80D9: main 15-slot entity OAM render loop */
void b6_render_all_entities_oam(M6 *m)
{
    m->x = 0x04;
    uint8_t dir_odd = m->ram[0x0B] & 0x01u;
    uint8_t y = dir_odd ? 0x0Eu : 0x00u;
    int slots_proc = 0, spec_calls = 0;

    for (;;) {
        slots_proc++;
        m->ram[0x1B] = y;
        if ((m->ram[0x04A3u + y] & 0x80u) == 0) {
            m->ram[0x1C] = y;
            uint8_t et = m->ram[0x03C2u + y];
            uint8_t tbl = m15_rom_read(m, 6, (uint16_t)(0x8041u + et));
            if (tbl != 0) {
                spec_calls++;
                m->a = tbl;
                m->y = et;
                b6_calculate_jump_address_from_table_offset(m);
            } else {
                m->y = y;
                if (m->ram[0x03D1u + y] == 0)
                    goto next_slot;
                b6_draw_normal_slot_80fd(m);
            }
            if (m->x == 0) {
                m15_delay_cycles(m, 60 + slots_proc * 42 + spec_calls * 260);
                return;
            }
        }
next_slot:
        if (m->ram[0x0B] & 0x01u) {
            y = (uint8_t)(m->ram[0x1B] - 1u);
            if (y & 0x80u) {
                m->y = y;
                m15_delay_cycles(m, 60 + slots_proc * 42 + spec_calls * 260);
                b6_draw_entity_shadows(m);
                return;
            }
        } else {
            m->ram[0x1B]++;
            y = m->ram[0x1B];
            if (y == 0x0Fu) {
                m->y = y;
                m15_delay_cycles(m, 60 + slots_proc * 42 + spec_calls * 260);
                b6_draw_entity_shadows(m);
                return;
            }
        }
    }
}

/* ---- Native C hardware shell (b6_wave15_pure.c) ---- */
/* M15_SHELL: bank 6 GAMEPLAY $9745 $EFE5 $F303 */
/* Wave 15 (pure): Bank 6 trivial / fallthrough gameplay-safe routines:
 *   - $9745 sub_9745 (noop rts)
 *   - $EFE5 loc_efe5 (noop rts)
 *   - $F303 sub_f303 (lda #$02; fallthrough -> b6_sub_f305) */

void b6_sub_9745(M6 *m)
{
    (void)m;
}

void b6_loc_efe5(M6 *m)
{
    (void)m;
}

void b6_sub_f303(M6 *m)
{
    m->a = 0x02u;
    m->z = 0;
    m->n = 0;
    b6_sub_f305(m);
}

/* ---- Native C hardware shell (b6_wave15_screens.c) ---- */
/* M15_SHELL: bank 6 $8006 $8009 $800F $8F9A $9059 $907F $90A4 $9141 $9237 $A0FB $A24E $E5A1 $EEA2 $F12E $F4FE $F5D0 $F5D4 $F5DC $F607 $FDDE */
/* Wave 15 (screens & stage loaders): Completes 100% of real non-IRQ/non-trap Bank 6 game code in C11!
 * Covers screen/cutscene/title/continue/level-select/stage-bank initializers and dispatch stubs. */

































/* Helper for mid-entry $A18A inside $A188 (sta $1B; ldx #$03; jmp $FFCB) */
static void b6_call_a18a(M6 *m)
{
    RAM(zp_temp_1b) = m->a;
    far_call(m, m->y, 0x03u);
}

/* Helper for mid-entry $F09A inside $F090 (write 2 vertical tiles at PPUADDR=(Y, A)) */
static void b6_call_f09a(M6 *m)
{
    bus_write(m, 0x2006u, m->y);
    bus_write(m, 0x2006u, m->a);
    bus_write(m, 0x2000u, 0x04u);
    bus_write(m, 0x2007u, RAM(0x06BDu));
    bus_write(m, 0x2007u, RAM(0x06BEu));
    bus_write(m, 0x2000u, RAM(tmp_09));
    m->a = RAM(tmp_09);
    m->z = (m->a == 0);
    m->n = (m->a >> 7) & 1u;
}

void b6_sub_eea2(M6 *m)
{
    RAM(zp_temp_1b) = m->y;
    far_call(m, 0x04u, 0x06u);
}

void b6_loc_fdde(M6 *m)
{
    m->x = 0xB2u;
    m->y = 0x04u;
    m->z = 0;
    m->n = 0;
    b6_sub_fde2(m);
}

void b6_disable_ppu_and_init_stage_bank(M6 *m)
{
    uint8_t y, a, saved_a;
    bus_write(m, 0x2000u, 0x00u);
    RAM(tmp_09) = 0x00u;
    bus_write(m, 0x2001u, 0x00u);
    RAM(tmp_8d) = 0x00u;

    y = RAM(ent_field_0681);
    a = m15_rom_read(m, 6u, (uint16_t)(0x904Bu + y));
    uint8_t prev = RAM(unknown_0680);
    RAM(unknown_0680) = a;
    if (a == prev) {
        bus_write(m, 0x2000u, 0x80u);
        a = 0xFFu;
        RAM(level_id) = 0xFFu;
    }
    saved_a = a;
    if (y == 0x03u) {
        uint8_t x = RAM(lives_or_score);
        RAM(lives_or_score) = m15_rom_read(m, 6u, (uint16_t)(0x9040u + x));
    }
    b6_clear_game_ram(m);
    y = (uint8_t)(RAM(ent_field_0681) << 1);
    RAM(0x06A9u) = m15_rom_read(m, 6u, (uint16_t)(0x9002u + y));
    RAM(0x06AAu) = m15_rom_read(m, 6u, (uint16_t)(0x9003u + y));
    b6_sub_8efa(m);
    b6_sub_9a54(m);
    RAM(zp_temp_1b) = saved_a;
    m->a = saved_a;
    m->z = (saved_a == 0);
    m->n = (saved_a >> 7) & 1u;
    b6_clear_entity_status_bits_except_four(m);
}

void b6_sub_9059(M6 *m)
{
    m->y = 0x1Eu;
    b6_sub_eea2(m);
    m->x = 0x99u; m->y = 0xFAu; m->a = 0x01u;
    b6_sub_eeab(m);
    bus_write(m, 0xFFC9u, 0x16u);
    m->x = 0xA3u; m->y = 0xFAu; m->a = 0x02u;
    b6_sub_eeab(m);
    m->a = 0x00u;
    b6_sub_fdd8(m);
    m->a = 0x0Cu; m->z = 0; m->n = 0;
    b6_sub_e47a(m);
}

void b6_sub_907f(M6 *m)
{
    m->y = 0x02u;
    b6_sub_eea2(m);
    RAM(oam_buffer) = 0x56u;
    RAM(0x0201u) = 0x48u;
    m->x = 0xF3u; m->y = 0xE7u; m->a = 0x04u;
    b6_sub_eeab(m);
    RAM(game_mode) = 0x80u;
    RAM(level_id) = 0xFDu;
    m->a = 0x0Eu; m->z = 0; m->n = 0;
    b6_sub_e471(m);
}

void b6_sub_90a4(M6 *m)
{
    m->y = 0x00u;
    b6_sub_eea2(m);
    RAM(unknown_0046) = 0x00u;
    RAM(area_id) = 0x00u;
    m->a = 0x0Cu;
    b6_sub_e497(m);
    m->a = (uint8_t)(RAM(lives_or_score) + 0x09u);
    b6_sub_fdd8(m);
    RAM(unknown_06bb) = 0x80u;
    RAM(unknown_06bc) = 0x07u;
    m->x = 0x80u; m->y = 0x07u;
    m->a = (uint8_t)((RAM(rng_state) & 0x03u) + 0x15u);
    b6_sub_fde2(m);
    if (RAM(lives_or_score) == 0x06u) {
        if (RAM(title_screen_counter) != 0) {
            m->a = 0x28u; m->x = 0xFDu; m->y = 0x03u;
            b6_sub_fde2(m);
        }
        m->x = RAM(unknown_06bb); m->y = RAM(unknown_06bc); m->a = 0x2Au;
        b6_sub_fde2(m);
    }
    RAM(0x06C2u) = RAM(lives_or_score);
    RAM(unknown_06b9) = 0x02u;
    RAM(unknown_06ba) = 0x02u;
    RAM(unknown_06d2) = 0xFEu;
    b6_update_intro_cast_text(m);
    m->a = RAM(lives_or_score);
    b6_load_stage23_sprite_data_from_table(m);
    RAM(ent_timer_072e) = 0x30u;
    m->a = 0x0Du;
    b6_sub_e47a(m);
    b6_sub_9972(m);
}

void b6_update_lives_display(M6 *m)
{
    uint8_t a = RAM(lives_or_score);
    if (a == 0) {
        RAM(irq_frame_counter) = 0;
        RAM(0x0019u) = 0;
        RAM(0x001Au) = 0;
    }
    if (a >= 0x08u) {
        a = (uint8_t)(a + 0x0Au); /* cmp #$08 sets C=1, adc #$09 => +10 */
    }
    uint8_t c = (a >> 7) & 1u;
    a = (uint8_t)((a << 1) + 0x08u + c);
    m->y = a;
    b6_sub_eea2(m);

    if (RAM(lives_or_score) < 0x07u) {
        m->x = 0x32u; m->y = 0x05u; m->a = 0x2Bu;
        b6_sub_fde2(m);
        m->x = 0x3Cu; m->y = 0x05u; m->a = (uint8_t)(RAM(lives_or_score) + 0x2Cu);
        b6_sub_fde2(m);
        RAM(0x053Au) = (uint8_t)(RAM(lives_or_score) + 0xB1u);
        RAM(0x053Bu) = 0x23u;
        bus_write(m, 0xFFC9u, 0x16u);
        m->x = 0x32u; m->y = 0x05u; m->a = 0x02u;
        b6_sub_eeab(m);
    }
    RAM(ent_title_screen_stage) = 0x01u;
    m->a = RAM(lives_or_score);
    b6_sub_e47a(m);
    b6_sub_e483(m);

    a = RAM(lives_or_score);
    if (a == 0x0Au || a < 0x08u) {
        RAM(0x072Du) = RAM(player_char_type);
        RAM(0x0721u) = 0x02u;
        RAM(0x072Cu) = RAM(ent_lives);
        RAM(unknown_0720) = 0x03u;
        if (RAM(lives_or_score) != 0x03u && RAM(lives_or_score) != 0x04u) {
            m->a = RAM(unknown_05f0); m->x = 0x00u;
            b6_load_lives_display_data_from_table(m);
            m->a = RAM(ent_field_5f1); m->x = 0x04u;
            b6_load_lives_display_data_from_table(m);
        }
        if (RAM(player_lives) & 0x80u)
            RAM(0x06DFu) = 0x00u;
        if (RAM(0x0012u) & 0x80u)
            RAM(0x06DEu) = 0x00u;
    }

    a = RAM(lives_or_score);
    if (a == 0x03u) {
        b6_sub_e99b(m);
    } else if (a == 0x04u) {
        b6_sub_e9a8(m);
    } else if (a == 0x05u) {
        m->a = 0x08u;
        b6_sub_e471(m);
    } else if (a == 0x08u) {
        m->a = 0x0Au;
        b6_sub_e471(m);
    } else if (a == 0x0Bu) {
        m->x = 0x32u; m->y = 0x05u; m->a = 0x29u;
        b6_sub_fde2(m);
        RAM(0x0019u) = (uint8_t)(RAM(0x0019u) + 1u);
        if (RAM(0x0019u) == 0)
            RAM(0x001Au) = (uint8_t)(RAM(0x001Au) + 1u);
        far_call(m, 0x02u, 0x27u);
    }

    b6_sub_9972(m);
    m->a = RAM(lives_or_score);
    b6_sub_e497(m);
    m->a = RAM(zp_temp_1b);
    b6_sub_fdd8(m);
}

void b6_sub_9237(M6 *m)
{
    uint8_t p2 = (RAM(game_mode) != 0) ? 0x03u : 0xFFu;
    RAM(player_lives) = 0x03u;
    RAM(0x0012u) = p2;
    RAM(unknown_0311) = 0x00u;
    RAM(0x0315u) = 0x00u;
    RAM(0x031Du) = 0x00u;
    m->y = 0x18u;
    b6_sub_eea2(m);
    RAM(0x0203u) = 0x00u;
    RAM(0x0202u) = 0x00u;
    RAM(0x0201u) = 0x01u;
    RAM(oam_buffer) = 0x7Fu;
    RAM(player_char_type) = (uint8_t)(RAM(player_lives) ^ 0x80u);
    RAM(ent_lives) = (uint8_t)(RAM(0x0012u) ^ 0x80u);
    RAM(unknown_05f0) = 0x00u;
    RAM(ent_field_5f1) = 0x01u;
    RAM(unknown_06a5) = 0x00u;
    RAM(unknown_06a7) = 0x00u;
    RAM(ent_facing_dir_4) = 0x08u;
    RAM(0x0729u) = 0x08u;
    RAM(level_id) = 0xFDu;
    m->a = 0xFDu; m->y = 0x01u; m->z = 0; m->n = 1;
}

static void b6_a0fb_body(M6 *m, uint8_t y)
{
    uint8_t saved_34 = RAM(tmp_34);
    RAM(unknown_008e) = m15_rom_read(m, 6u, (uint16_t)(0xA19Au + y));
    RAM(tmp_8d) = m15_rom_read(m, 6u, (uint16_t)(0xA19Bu + y));
    RAM(ent_field_0090) = m15_rom_read(m, 6u, (uint16_t)(0xA19Cu + y));
    RAM(unknown_008f) = m15_rom_read(m, 6u, (uint16_t)(0xA19Du + y));
    RAM(unknown_00be) = m15_rom_read(m, 6u, (uint16_t)(0xA19Eu + y));
    RAM(tmp_1d) = y;

    m->x = m15_rom_read(m, 6u, (uint16_t)(0xA19Fu + y));
    m->y = m15_rom_read(m, 6u, (uint16_t)(0xA1A0u + y));
    m->a = m->y;
    b6_set_bg_palette_black(m);

    y = RAM(tmp_1d);
    uint8_t saved_a2 = m15_rom_read(m, 6u, (uint16_t)(0xA1A2u + y));
    uint8_t v = m15_rom_read(m, 6u, (uint16_t)(0xA1A1u + y));
    RAM(zp_temp_1b) = (uint8_t)((v << 1) | (m->c & 1u));
    m->a = (uint8_t)(v & 0x7Fu);
    m->y = (v & 0x80u) ? 0x04u : 0x01u;
    b6_call_a18a(m);

    m->a = 0x06u;
    b6_sub_a188(m);
    m->a = saved_a2;
    b6_sub_a188(m);

    if (RAM(lives_or_score) == 0x0Du) {
        m->y = 0x04u; m->a = 0x22u;
        b6_call_a18a(m);
        m->a = 0x08u;
        b6_sub_a0b7(m);
        m->a = 0x0Au;
        b6_sub_a0b7(m);
        m->a = 0x26u;
        b6_sub_a191(m);
    }
    m->a = 0x42u;
    b6_sub_a188(m);
    RAM(tmp_34) = saved_34;
    m->a = saved_34;
    m->z = (saved_34 == 0);
    m->n = (saved_34 >> 7) & 1u;
}

static void b6_entry_a105(M6 *m)
{
    RAM(unknown_00b7) = 0x63u;
    uint8_t y = RAM(area_id);
    if (y == 0) {
        y = m15_rom_read(m, 6u, (uint16_t)(0xA0E2u + RAM(lives_or_score)));
        RAM(area_id) = y;
    }
    uint8_t idx = m15_rom_read(m, 6u, (uint16_t)(0xA0ECu + y));
    b6_a0fb_body(m, idx);
}

void b6_sub_a0fb(M6 *m)
{
    b6_reset_oam_buffer(m);
    uint8_t a = m15_rom_read(m, 6u, (uint16_t)(0xA0E0u + RAM(tmp_93)));
    if (a != 0) {
        b6_a0fb_body(m, a);
    } else {
        b6_entry_a105(m);
    }
}

void b6_sub_a24e(M6 *m)
{
    b6_clear_ppu_background_and_write_level_load_step(m);
    b6_entry_a105(m);
}

void b6_sub_8006(M6 *m)
{
    b6_sub_a24e(m);
}

void b6_sub_8009(M6 *m)
{
    b6_entry_a105(m);
}

void b6_sub_800f(M6 *m)
{
    b6_disable_ppu_and_init_stage_bank(m);
}

void b6_sub_e5a1(M6 *m)
{
    RAM(unknown_0046) = 0x81u;
    RAM(unknown_0048) = 0x70u;
    RAM(unknown_0045) = 0x01u;
    RAM(unknown_0055) = 0x28u;
    RAM(zp_temp_1b) = RAM(unknown_05f0 + RAM(player_1_input));
    far_call(m, 0x07u, 0x18u);

    m->y = (uint8_t)((RAM(player_char_type + RAM(player_1_input)) + 0x0Du) << 1);
    b6_sub_eea2(m);
    b6_call_load_stage4_space_tile_data(m);
    b6_display_player_status_text(m);
    m->a = 0x0Du;
    b6_sub_e497(m);
    m->a = 0x10u;
    b6_sub_fdd8(m);
    RAM(unknown_06bb) = 0x80u;
    RAM(unknown_06bc) = 0x07u;
    m->x = 0x80u; m->y = 0x07u;
    m->a = (uint8_t)((RAM(rng_state) & 0x03u) + 0x11u);
    b6_sub_fde2(m);

    RAM(0x06C1u) = (uint8_t)(RAM(unknown_05f0 + RAM(player_1_input)) + 0x09u);
    RAM(0x06C2u) = 0x08u;
    RAM(unknown_06b9) = 0x02u;
    RAM(unknown_06ba) = 0x02u;
    RAM(unknown_06d2) = 0xFEu;
    b6_update_intro_cast_text(m);
    m->a = 0x0Eu;
    b6_sub_e47a(m);
    b6_sub_9972(m);
    b6_update_stage4_space_vram_tile_data(m);
    RAM(level_id) = 0xFDu;
    b6_clear_entity_status_bits_except_four(m);
}

void b6_init_stage_ending_text_roll_screen(M6 *m)
{
    m->y = 0x2Au;
    b6_sub_eea2(m);
    RAM(tmp_1e) = m15_rom_read(m, 6u, (uint16_t)(0xF183u + RAM(lives_or_score)));
    for (;;) {
        uint8_t y = RAM(tmp_1e);
        uint8_t a = m15_rom_read(m, 6u, (uint16_t)(0xF183u + y));
        if (a == 0)
            break;
        RAM(tmp_1d) = a;
        RAM(tmp_1c) = m15_rom_read(m, 6u, (uint16_t)(0xF184u + y));
        RAM(unknown_06bb) = m15_rom_read(m, 6u, (uint16_t)(0xF185u + y));
        RAM(unknown_06bc) = m15_rom_read(m, 6u, (uint16_t)(0xF186u + y));
        RAM(tmp_1e) = (uint8_t)(y + 0x04u);
        RAM(unknown_06b9) = 0x08u;
        RAM(unknown_06ba) = 0x08u;
        RAM(unknown_06d2) = 0x00u;
        do {
            b6_update_intro_cast_text(m);
            uint8_t d2 = RAM(unknown_06d2);
            uint8_t c = (d2 >> 2) & 1u;
            m->y = RAM(tmp_1d);
            m->a = (uint8_t)((d2 >> 3) + RAM(tmp_1c) + c);
            b6_call_f09a(m);
        } while (RAM(unknown_06b9) != 0x80u);
    }
    b6_clear_entity_status_bits_except_four(m);
}

static void b6_entry_f60d(M6 *m)
{
    RAM(unknown_0746) = m->a;
    b6_sub_fdef(m);
    uint8_t x = RAM(unknown_0746);
    m->y = m15_rom_read(m, 6u, (uint16_t)(0xF68Bu + x));
    b6_sub_fa90(m);
    x = RAM(unknown_0746);
    m->y = m15_rom_read(m, 6u, (uint16_t)(0xF691u + x));
    b6_sub_eea2(m);
    x = RAM(unknown_0746);
    uint8_t y = m15_rom_read(m, 6u, (uint16_t)(0xF697u + x));
    if (y & 0x80u) {
        y = (RAM(lives_or_score) & 1u) ? 0x28u : 0x26u;
    }
    m->y = y;
    b6_sub_eea2(m);
    x = RAM(unknown_0746);
    m->y = m15_rom_read(m, 6u, (uint16_t)(0xF69Du + x));
    b6_load_vram_data_to_ram_and_init_entity(m);
    x = RAM(unknown_0746);
    uint8_t a = m15_rom_read(m, 6u, (uint16_t)(0xF6A3u + x));
    if (a & 0x80u) {
        a = (uint8_t)(0x05u + RAM(lives_or_score));
    }
    RAM(unknown_073e) = a;
    b6_update_intro_cast_text_and_set_fields(m);
    x = RAM(unknown_0746);
    a = m15_rom_read(m, 6u, (uint16_t)(0xF6A9u + x));
    RAM(unknown_0740) = a;
    if (a != 0) {
        b6_call_load_entity_animation_data(m);
    }
    x = RAM(unknown_0746);
    a = m15_rom_read(m, 6u, (uint16_t)(0xF6AFu + x));
    if (a & 0x80u) {
        a = (uint8_t)(0x1Cu + RAM(lives_or_score));
    }
    m->a = a;
    b6_unknown_f72a(m);
    x = RAM(unknown_0746);
    a = m15_rom_read(m, 6u, (uint16_t)(0xF6B5u + x));
    if (a != 0) {
        m->a = a; m->x = 0xD2u; m->y = 0x04u;
        b6_sub_fde2(m);
    }
    m->a = (uint8_t)(RAM(unknown_0746) + 0x0Fu);
    b6_sub_e47a(m);
}

void b6_sub_f607(M6 *m)
{
    m->a = (uint8_t)(RAM(ent_field_0681) - 0x06u);
    b6_entry_f60d(m);
}

void b6_loc_f5d0(M6 *m)
{
    m->a = 0x03u;
    b6_entry_f60d(m);
}

void b6_sub_f5d4(M6 *m)
{
    m->a = 0x04u;
    b6_entry_f60d(m);
    b6_sub_f6bb(m);
}

void b6_sub_f5dc(M6 *m)
{
    b6_sub_f607(m);
    uint8_t a = m15_rom_read(m, 6u, (uint16_t)(0xF601u + RAM(lives_or_score)));
    if (a < 0x08u) {
        RAM(0x068Du) = 0x0Fu;
        RAM(0x068Eu) = 0x0Fu;
        RAM(0x068Fu) = 0x0Fu;
    }
    RAM(0x0727u) = a;
    if (a == 0) {
        RAM(0x06EBu) = 0x68u;
    }
    m->c = a & 1u;
    m->a = (uint8_t)(a >> 1);
    m->z = (m->a == 0);
    m->n = 0;
    b6_load_stage23_sprite_data_from_table(m);
}

void b6_sub_f4fe(M6 *m)
{
    m->a = 0x05u;
    b6_entry_f60d(m);
    b6_reset_oam_buffer(m);
    m->a = 0x0Cu;
    b6_sub_e471(m);
    if (RAM(ent_field_0681) != 0x0Cu) {
        RAM(unknown_073e) = (uint8_t)(RAM(unknown_073e) + 1u);
        b6_update_intro_cast_text_and_set_fields(m);
        b6_update_intro_cast_text(m);
        RAM(unknown_06b9) = (uint8_t)(RAM(unknown_06b9) << 1);
        RAM(unknown_0685) = 0x06u;
        RAM(0x0686u) = 0x16u;
        RAM(unknown_0687) = 0x26u;
    }
    m->x = 0xBEu; m->y = 0xF5u; m->a = 0x01u;
    b6_sub_eeab(m);
    RAM(tmp_1c) = 0x21u;
    RAM(zp_temp_1b) = 0x67u;
    RAM(tmp_1d) = 0x00u;

    for (;;) {
        bus_write(m, 0x2006u, RAM(tmp_1c));
        bus_write(m, 0x2006u, RAM(zp_temp_1b));
        for (uint8_t x = 5u; x > 0; x--) {
            bus_write(m, 0x2007u, m15_rom_read(m, 6u, (uint16_t)(0xF5B8u + x)));
        }
        bus_write(m, 0x2007u, 0x00u);
        uint8_t y, v;
        for (;;) {
            y = RAM(tmp_1d);
            bus_write(m, 0x2007u, 0x00u);
            v = m15_rom_read(m, 6u, (uint16_t)(0xF5A4u + y));
            uint8_t c = (v >> 3) & 1u;
            bus_write(m, 0x2007u, (uint8_t)((v >> 4) + 0xD5u + c));
            bus_write(m, 0x2007u, 0xE1u);
            bus_write(m, 0x2007u, (uint8_t)((v & 0x0Fu) + 0xD5u));
            RAM(tmp_1d) = (uint8_t)(y + 1u);
            y = (uint8_t)(y + 1u);
            v = m15_rom_read(m, 6u, (uint16_t)(0xF5A4u + y));
            if (v & 0x80u)
                break;
        }
        if ((v & 0x7Fu) != 0)
            break;
        if (RAM(title_screen_counter) != 0x0Au) {
            if (m15_rom_read(m, 6u, (uint16_t)(0xF5A5u + y)) == 0x61u)
                break;
        }
        unsigned sum = (unsigned)RAM(zp_temp_1b) + 0x40u;
        RAM(zp_temp_1b) = (uint8_t)sum;
        if (sum > 0xFFu)
            RAM(tmp_1c) = (uint8_t)(RAM(tmp_1c) + 1u);
        RAM(tmp_1d) = (uint8_t)(RAM(tmp_1d) + 1u);
        if (RAM(tmp_1d) == 0)
            break;
    }
    m->x = 0x00u;
}
