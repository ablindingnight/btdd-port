/* M15 Bank 2 native C routines (generated from verified M6 C; contains no ROM data). */
#include "m15_api.h"
#include "m15_ram.h"

#if defined(__clang__)
#pragma clang diagnostic ignored "-Wunused-variable"
#pragma clang diagnostic ignored "-Wunused-parameter"
#pragma clang diagnostic ignored "-Wunused-label"
#pragma clang diagnostic ignored "-Wunused-but-set-variable"
#pragma clang diagnostic ignored "-Wsign-compare"
#pragma clang diagnostic ignored "-Wbitwise-op-parentheses"
#elif defined(__GNUC__)
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wunused-label"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wparentheses"
#pragma GCC diagnostic ignored "-Wtype-limits"
#elif defined(_MSC_VER)
#pragma warning(disable: 4100 4101 4102 4189 4244 4245 4310 4702)
#endif

/* Forward declarations for all routines in bank 2 */
void b2_align_player_pos_for_stage_cutscene(M6 *m);
void b2_calc_stage5_gate_ptr21_offset(M6 *m);
void b2_dispatch_b2_slot03_stage_chr_sprites(M6 *m);
void b2_dispatch_b2_slot06_load_stage5_table(M6 *m);
void b2_dispatch_b2_slot09_stage3_tunnel_step(M6 *m);
void b2_dispatch_b2_slot0c_spawn_stage_wave(M6 *m);
void b2_dispatch_b2_slot0f_spawn_wave_mid(M6 *m);
void b2_dispatch_b2_slot12_init_stage_oam_buf(M6 *m);
void b2_dispatch_b2_slot15_update_stage_ent(M6 *m);
void b2_dispatch_b2_slot18_init_stage2_ship(M6 *m);
void b2_dispatch_b2_slot1b_spawn_init(M6 *m);
void b2_dispatch_b2_slot1e_load_stage4_tiles(M6 *m);
void b2_dispatch_b2_slot21_check_stage5_gate(M6 *m);
void b2_dispatch_b2_slot24_align_cutscene_pos(M6 *m);
void b2_dispatch_b2_slot27_format_playtime(M6 *m);
void b2_e_f67e(M6 *m);
void b2_e_ffcd(M6 *m);
void b2_far_call_bank4_preserve_return_bank(M6 *m);
void b2_fill_32_alt_tiles_to_ppudata(M6 *m);
void b2_fill_checkerboard_nametable_pattern(M6 *m);
void b2_format_playtime_ascii_or_ages_str(M6 *m);
void b2_init_stage2_ship_entity_fields(M6 *m);
void b2_init_stage_oam_and_06xx_state_table(M6 *m);
void b2_load_entity_state_from_stage_table(M6 *m);
void b2_load_stage3_shaft_entity_sprite_data(M6 *m);
void b2_load_stage4_space_tile_data(M6 *m);
void b2_load_stage5_entity_data_from_table(M6 *m);
void b2_loc_fc20(M6 *m);
void b2_loc_fc8f(M6 *m);
void b2_scan_stage5_gate_x_intervals(M6 *m);
void b2_select_axrom_bank_b2(M6 *m);
void b2_sign_extend_shift_left4_hi_lo(M6 *m);
void b2_spawn_stage_wave_entity_to_06da(M6 *m);
void b2_store_ptr21_and_return(M6 *m);
void b2_sub_8003(M6 *m);
void b2_sub_eed0(M6 *m);
void b2_sub_efb4(M6 *m);
void b2_sub_efe1(M6 *m);
void b2_sub_f3e0(M6 *m);
void b2_sub_f3ff(M6 *m);
void b2_sub_f412(M6 *m);
void b2_sub_f451(M6 *m);
void b2_sub_f4ad(M6 *m);
void b2_sub_f60f(M6 *m);
void b2_sub_f66e(M6 *m);
void b2_sub_f734(M6 *m);
void b2_sub_fb50(M6 *m);
void b2_sub_fbba(M6 *m);
void b2_sub_fd44(M6 *m);
void b2_update_stage1_ship_entity_sprite_buffer(M6 *m);
void b2_update_stage3_tunnel_scroll_bands(M6 *m);
void b2_update_stage4_space_entity_flags(M6 *m);
void b2_update_stage5_entity_z_and_call_handler(M6 *m);
void b2_update_stage5_entity_z_from_flags_and_x(M6 *m);
void b2_update_stage5_scrolling_entity_state(M6 *m);
void b2_write_4_seq_tiles_to_ppudata(M6 *m);

void b2_loc_fc5a(M6 *m);
void b2_sub_fc57(M6 *m);

void b2_e_f67e(M6 *m) { m6_call(m, 0xF67Eu); }
void b2_e_ffcd(M6 *m) { m6_call(m, 0xFFCDu); }
void b2_loc_fc5a(M6 *m) { b2_update_stage5_entity_z_and_call_handler(m); }
void b2_sub_eed0(M6 *m) { b2_update_stage5_scrolling_entity_state(m); }
void b2_sub_efb4(M6 *m) { b2_load_stage5_entity_data_from_table(m); }
void b2_sub_efe1(M6 *m) { b2_update_stage3_tunnel_scroll_bands(m); }
void b2_sub_f3e0(M6 *m) { b2_init_stage2_ship_entity_fields(m); }
void b2_sub_f3ff(M6 *m) { b2_fill_32_alt_tiles_to_ppudata(m); }
void b2_sub_f412(M6 *m) { b2_fill_checkerboard_nametable_pattern(m); }
void b2_sub_f451(M6 *m) { b2_write_4_seq_tiles_to_ppudata(m); }
void b2_sub_f4ad(M6 *m) { b2_init_stage_oam_and_06xx_state_table(m); }
void b2_sub_f60f(M6 *m) { b2_load_entity_state_from_stage_table(m); }
void b2_sub_f66e(M6 *m) { b2_spawn_stage_wave_entity_to_06da(m); }
void b2_sub_f734(M6 *m) { b2_sign_extend_shift_left4_hi_lo(m); }
void b2_sub_fb50(M6 *m) { b2_format_playtime_ascii_or_ages_str(m); }
void b2_sub_fbba(M6 *m) { b2_align_player_pos_for_stage_cutscene(m); }
void b2_sub_fc57(M6 *m) { b2_store_ptr21_and_return(m); }

/* sub_8006 (bank 2 $8006-$8008) */
void b2_dispatch_b2_slot06_load_stage5_table(M6 *m) {
    b2_sub_efb4(m);
    return;
}

/* sub_8009 (bank 2 $8009-$800B) */
void b2_dispatch_b2_slot09_stage3_tunnel_step(M6 *m)
{
    b2_sub_efe1(m);
}

/* sub_800c (bank 2 $800C-$800E) */
void b2_dispatch_b2_slot0c_spawn_stage_wave(M6 *m) {
    b2_sub_f66e(m);
}

/* sub_800f (bank 2 $800F-$8011) */
void b2_dispatch_b2_slot0f_spawn_wave_mid(M6 *m)
{
    b2_e_f67e(m);
}

/* sub_8012 (bank 2 $8012-$8014) */
void b2_dispatch_b2_slot12_init_stage_oam_buf(M6 *m)
{
    b2_sub_f4ad(m);
}

/* sub_8015 (bank 2 $8015-$8017) */
void b2_dispatch_b2_slot15_update_stage_ent(M6 *m)
{
    b2_sub_eed0(m);
}

/* sub_8018 (bank 2 $8018-$801A) */
void b2_dispatch_b2_slot18_init_stage2_ship(M6 *m) {
    b2_sub_f3e0(m);
    return;
}

/* sub_801b (bank 2 $801B-$801D) */
void b2_dispatch_b2_slot1b_spawn_init(M6 *m) {
    b2_sub_f60f(m);
    return;
}

/* sub_801e (bank 2 $801E-$8020) */
void b2_dispatch_b2_slot1e_load_stage4_tiles(M6 *m)
{
    b2_load_stage4_space_tile_data(m);
}

/* sub_8021 (bank 2 $8021-$8023) */
void b2_dispatch_b2_slot21_check_stage5_gate(M6 *m)
{
    b2_update_stage5_entity_z_from_flags_and_x(m);
}

/* sub_8024 (bank 2 $8024-$8026) */
void b2_dispatch_b2_slot24_align_cutscene_pos(M6 *m)
{
    b2_sub_fbba(m);
}

/* sub_8027 (bank 2 $8027-$8029) */
void b2_dispatch_b2_slot27_format_playtime(M6 *m) {
    b2_sub_fb50(m);
    return;
}

/* sub_eed0 (bank 2 $EED0-$EFB3) */
void b2_update_stage5_scrolling_entity_state(M6 *m)
{
    uint8_t a, x, y = m->y, c = m->c, z = 0, tmp;
    unsigned sum;
L_EED0:
    x = RAM(cur_ent_slot);
    RAM(zp_temp_1b) = 0x00;
    a = RAM(ent_y + x);
    if (a != 0) {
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
        tmp = (uint8_t)sum;
        RAM(zp_temp_1b) = tmp;
        c = (a >> 7) & 1;
        a = (uint8_t)(a << 1);
        tmp = RAM(zp_temp_1b);
        sum = ((unsigned)tmp << 1) | c;
        c = (tmp >> 7) & 1;
        tmp = (uint8_t)sum;
        RAM(zp_temp_1b) = tmp;
        RAM(ent_move_dir + x) = a;
        RAM(ent_speed + x) = RAM(zp_temp_1b);
        RAM(ent_y + x) = 0x00;
        RAM(ent_field_593 + x) = 0x80;
    }
    RAM(ent_sprite_frame + x) = 0x23;
    if (RAM(ent_field_4ee + x) == 0) {
        RAM(stage_obj_slot + 3) = x;
        if ((RAM(tmp_87) & 0x80) == 0) {
            a = RAM(ent_pos_x + x);
            if (a == 0)
                goto L_EF15;
            tmp = RAM(ent_timer_584 + x);
            c = (a >= tmp);
            z = (a == tmp);
            if (!c)
                goto L_EF2E;
            if (z)
                goto L_EF2E;
        }
L_EF15:
        a = RAM(ent_flags_4a3 + x);
        if ((uint8_t)(a & 0x03) == 0) {
            a = RAM(game_timer);
            tmp = (uint8_t)((a >> 1) | (c << 7));
            c = a & 1;
            a = tmp;
            a = 0x01;
            tmp = 0x00;
            sum = (unsigned)a + tmp + c;
            a = (uint8_t)sum;
            RAM(camera_pan_vel_x) = a;
            m->a = a; m->x = x; m->y = y;
            return;
        }
        RAM(ent_x + x)--;
        tmp = (uint8_t)(RAM(ent_x + x) - 1);
        RAM(ent_x + x) = tmp;
        z = (tmp == 0);
        if (!z)
            goto L_EF87;
L_EF2E:
        RAM(stage_obj_slot) = x;
        RAM(ent_field_4ee + x)++;
    }
    a = RAM(ent_counter_4df + x);
    if (a != 0) {
        y = RAM(tmp_87);
        if ((y & 0x80) == 0) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
        RAM(ent_counter_4df + x)++;
        if (a < RAM(ent_field_593 + x)) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
        RAM(ent_state_575 + x) = a;
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(ent_move_dir + x);
    if ((uint8_t)(a | RAM(ent_speed + x)) == 0) {
        y = 0x01;
        do {
            if (RAM(ent_type + y) != 0) {
                if (RAM(ent_field_593 + x) == 0) {
                    if ((RAM(ent_pos_x + y) & 0x80) == 0)
                        goto L_EF82;
                }
                a = RAM(ent_pos_depth + y);
                tmp = 0xD0;
                c = (a >= tmp);
                if (c)
                    goto L_EF82;
                a = RAM(ent_flags_4a3 + y);
                a |= RAM(ent_state_575 + y);
                a &= 0x80;
                a |= RAM(ent_height + y);
                if ((uint8_t)(a | RAM(ent_is_boss + y)) != 0)
                    goto L_EF82;
            }
            y--;
        } while ((y & 0x80) == 0);
        RAM(stage_obj_slot) = 0x00;
        RAM(ent_counter_4df + x)++;
L_EF82:
        a = RAM(ent_counter_4df + x);
        if (a != 0) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
    }
L_EF87:
    if ((RAM(ent_field_50c + x) & 0x80) != 0) {
        a = RAM(ent_flags_4a3 + x);
        if ((uint8_t)(a & 0x03) == 0)
            goto L_EFAD;
        a = RAM(ent_move_dir + x);
        a |= RAM(ent_speed + x);
        if (a != 0)
            goto L_EFAD;
        RAM(ent_field_50c + x) = a;
        RAM(ent_flags_4a3 + x) = a;
        RAM(ent_y + x) = 0x28;
        goto L_EED0;
    }
L_EFAD:
    a = 0x1E;
    RAM(scroll_gate) = a;
    RAM(stage_obj_slot) = x;
    m->a = a; m->x = x; m->y = y;
}

/* load_stage5_entity_data_from_table (bank 2 $EFB4-$EFBF) */
void b2_load_stage5_entity_data_from_table(M6 *m) {
    uint8_t data;
    uint8_t i = 0;

    // Copy 256 bytes from ROM $E7D0 into the tmp_b2 buffer.
    // The 6502 loop runs exactly 256 times because Y wraps to 0.
    do {
        data = bus_read(m, 0xE7D0 + i);
        RAM(ent_flags_4b2 + i) = data;
        i++;
    } while (i != 0);

    m->a = data;
    m->y = i;
}

/* update_stage4_space_entity_flags (bank 2 $EFC0-$EFE0) */
void b2_update_stage4_space_entity_flags(M6 *m) {
    // Initialize stage-related state variables
    RAM(stage_split_work) = 0x40;
    RAM(camera_pan_vel_x) = 0xF1;
    RAM(stage_obj_slot) = 0x06;
    RAM(stage_scroll_band_idx) = 0x06;
    RAM(stage_scroll_step) = 0x58;
    RAM(nmi_save_1b) = 0x03;

    // Advance the stage counter if the condition at $EA is met
    uint8_t ea_value = RAM(stage5_subarea_id);
    m->a = ea_value;
    if (ea_value >= 0xA0) {
        RAM(nmi_save_1b) = (RAM(nmi_save_1b) + 1) & 0xFF;
    }
}

/* sub_efe1 (bank 2 $EFE1-$F130) */
void b2_update_stage3_tunnel_scroll_bands(M6 *m)
{
    uint8_t a, x, y, c = 0, z = 0, tmp;
    uint16_t ea;
    unsigned sum;
    b2_update_stage4_space_entity_flags(m);
    x = 0x00;
    RAM(zp_temp_1b) = RAM(nmi_save_1b);
    if (RAM(zp_init_flag) == 0) {
        RAM(zp_temp_1b)--;
        if ((RAM(scroll_band_cnt) & 0x80) != 0) {
            a = RAM(stage_obj_slot);
            RAM(scroll_band_cnt) = a;
            RAM(stage_obj_slot + 11) = a;
            RAM(boss_target_slot) = RAM(stage_split_work);
            RAM(stage_scroll_work) = RAM(camera_pan_vel_x);
            a = RAM(stage_obj_slot + 5);
            a >>= 1;
            RAM(boss_attack_timer) = a;
        }
        do {
            do {
                do {
                    do {
                        if (x >= 0x10)
                            goto L_F048;
                        a = RAM(stage_obj_slot + 5);
                        tmp = RAM(boss_attack_timer);
                        sum = (unsigned)a + tmp;
                        c = (sum > 0xFF);
                        a = (uint8_t)sum;
                        RAM(boss_attack_timer) = a;
                        if (c) {
                            RAM((uint8_t)(tmp_94 + 11 + x)) = RAM(boss_target_slot);
                            RAM((uint8_t)(ptr_a0 + x)) = RAM(stage_scroll_work);
                            x++;
                            x++;
                        }
                        RAM(boss_target_slot)++;
                        a = RAM(boss_target_slot);
                    } while ((uint8_t)(a & 0x08) == 0);
                    if (RAM(stage_obj_slot + 11) == 0)
                        goto L_F039;
                    RAM(stage_obj_slot + 11)--;
                    a = RAM(stage_scroll_step);
                    tmp = RAM(boss_target_slot);
                    sum = (unsigned)a + tmp;
                    c = (sum > 0xFF);
                    a = (uint8_t)sum;
                    RAM(boss_target_slot) = a;
                } while (!c);
                RAM(stage_scroll_work)++;
            } while (c);
L_F039:
            RAM(boss_target_slot) = 0x12;
            a = 0x05;
            z = (a == 0);
            RAM(stage_scroll_work) = a;
        } while (!z);
    }
    RAM(zp_temp_1b)++;
    goto L_F0EB;
L_F048:
    a = 0x08;
    a = (uint8_t)(a + RAM(stage_scroll_step));
    tmp = RAM(stage_aux_lo);
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(stage_aux_lo) = a;
    if (c)
        RAM(stage_aux_hi)++;
    RAM(tunnel_chr_bitmask) = 0x80;
    RAM(stage_obj_slot + 10) = RAM(stage_scroll_band_idx);
    a = 0x00;
    RAM(starfield_step_tmr) = a;
    RAM(zp_init_flag) = a;
    RAM(nmi_save_26) = 0x08;
    RAM(ent_flags_4b2) = 0x01;
    a = RAM(stage_obj_slot + 3);
    a >>= 1;
    RAM(active_hazard_count) = a;
L_F072:
    c = 0;
L_F073:
    a = RAM(stage_obj_slot + 3);
    tmp = RAM(active_hazard_count);
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(active_hazard_count) = a;
    if (c) {
        y = 0x08;
        x = RAM(nmi_save_26);
        do {
            ea = (uint16_t)((RAM(vram_hud_dirty_flag) | ((uint16_t)RAM(stage_spawn_ptr_lo) << 8)) + y);
            a = bus_read(m, ea);
            a &= RAM(tunnel_chr_bitmask);
            tmp = RAM(tunnel_chr_bitmask);
            c = (a >= tmp);
            tmp = RAM(ent_state_flag + 8 + x);
            sum = ((unsigned)tmp << 1) | c;
            tmp = (uint8_t)sum;
            RAM(ent_state_flag + 8 + x) = tmp;
            ea = (uint16_t)((RAM(ptr_ab) | ((uint16_t)RAM(ptr_ab_hi) << 8)) + y);
            a = bus_read(m, ea);
            a &= RAM(tunnel_chr_bitmask);
            tmp = RAM(tunnel_chr_bitmask);
            c = (a >= tmp);
            tmp = RAM(ent_state_flag + 7 + x);
            sum = ((unsigned)tmp << 1) | c;
            tmp = (uint8_t)sum;
            RAM(ent_state_flag + 7 + x) = tmp;
            ea = (uint16_t)((RAM(scroll_gate) | ((uint16_t)RAM(vram_queue_idx) << 8)) + y);
            a = bus_read(m, ea);
            a &= RAM(tunnel_chr_bitmask);
            tmp = RAM(tunnel_chr_bitmask);
            c = (a >= tmp);
            tmp = RAM(ent_state_flag + 6 + x);
            sum = ((unsigned)tmp << 1) | c;
            tmp = (uint8_t)sum;
            RAM(ent_state_flag + 6 + x) = tmp;
            ea = (uint16_t)((RAM(cam_clamp_idx) | ((uint16_t)RAM(cam_y_target_tmp) << 8)) + y);
            a = bus_read(m, ea);
            a &= RAM(tunnel_chr_bitmask);
            tmp = RAM(tunnel_chr_bitmask);
            c = (a >= tmp);
            tmp = RAM(ent_state_flag + 5 + x);
            sum = ((unsigned)tmp << 1) | c;
            tmp = (uint8_t)sum;
            RAM(ent_state_flag + 5 + x) = tmp;
            ea = (uint16_t)((RAM(ptr_a5) | ((uint16_t)RAM(ptr_a5 + 1) << 8)) + y);
            a = bus_read(m, ea);
            a &= RAM(tunnel_chr_bitmask);
            tmp = RAM(tunnel_chr_bitmask);
            c = (a >= tmp);
            tmp = RAM(ent_state_flag + 4 + x);
            sum = ((unsigned)tmp << 1) | c;
            tmp = (uint8_t)sum;
            RAM(ent_state_flag + 4 + x) = tmp;
            ea = (uint16_t)((RAM(ptr_a3) | ((uint16_t)RAM(ptr_a3_hi) << 8)) + y);
            a = bus_read(m, ea);
            a &= RAM(tunnel_chr_bitmask);
            tmp = RAM(tunnel_chr_bitmask);
            c = (a >= tmp);
            tmp = RAM(ent_state_flag + 3 + x);
            sum = ((unsigned)tmp << 1) | c;
            tmp = (uint8_t)sum;
            RAM(ent_state_flag + 3 + x) = tmp;
            ea = (uint16_t)((RAM(ptr_a0 + 1) | ((uint16_t)RAM(chr_copy_flag_a2) << 8)) + y);
            a = bus_read(m, ea);
            a &= RAM(tunnel_chr_bitmask);
            tmp = RAM(tunnel_chr_bitmask);
            c = (a >= tmp);
            tmp = RAM(unknown_04b3 + x);
            sum = ((unsigned)tmp << 1) | c;
            tmp = (uint8_t)sum;
            RAM(unknown_04b3 + x) = tmp;
            ea = (uint16_t)((RAM(tmp_94 + 11) | ((uint16_t)RAM(ptr_a0) << 8)) + y);
            a = bus_read(m, ea);
            a &= RAM(tunnel_chr_bitmask);
            tmp = RAM(tunnel_chr_bitmask);
            c = (a >= tmp);
            tmp = RAM(ent_flags_4b2 + x);
            sum = ((unsigned)tmp << 1) | c;
            c = (tmp >> 7) & 1;
            tmp = (uint8_t)sum;
            RAM(ent_flags_4b2 + x) = tmp;
            a = y;
            z = (a == 0);
            if (z)
                goto L_F0D0;
            x = RAM(zp_init_flag);
            y = 0x00;
        } while (y == 0);
L_F0D0:
        if (!c)
            goto L_F0EB;
        a = x;
        tmp = 0x0F;
        sum = (unsigned)a + tmp + c;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        RAM(zp_init_flag) = a;
        x = a;
        tmp = 0x08;
        sum = (unsigned)a + tmp + c;
        a = (uint8_t)sum;
        RAM(nmi_save_26) = a;
        if (x >= RAM(stage_scroll_step))
            goto L_F128;
        a = 0x01;
        RAM(ent_flags_4b2 + x) = a;
        tmp = (uint8_t)(RAM(zp_temp_1b) - 1);
        RAM(zp_temp_1b) = tmp;
        z = (tmp == 0);
        if (z)
            goto L_F12E;
    }
L_F0EB:
    tmp = RAM(tunnel_chr_bitmask);
    c = tmp & 1;
    tmp >>= 1;
    RAM(tunnel_chr_bitmask) = tmp;
    if (!c)
        goto L_F073;
    tmp = RAM(tunnel_chr_bitmask);
    sum = (tmp >> 1) | ((unsigned)c << 7);
    tmp = (uint8_t)sum;
    RAM(tunnel_chr_bitmask) = tmp;
    tmp = (uint8_t)(RAM(stage_obj_slot + 10) - 1);
    RAM(stage_obj_slot + 10) = tmp;
    z = (tmp == 0);
    if (!z) {
        x = 0x0E;
        do {
            if ((RAM((uint8_t)(ptr_a0 + x)) & 0x80) != 0) {
                a = RAM((uint8_t)(tmp_94 + 11 + x));
                tmp = 0x10;
                sum = (unsigned)a + tmp;
                c = (sum > 0xFF);
                a = (uint8_t)sum;
                RAM((uint8_t)(tmp_94 + 11 + x)) = a;
                if (!c)
                    goto L_F106;
                RAM((uint8_t)(ptr_a0 + x))++;
            }
L_F106:
            x--;
            x--;
        } while ((x & 0x80) == 0);
        goto L_F072;
    }
    do {
        x = RAM(nmi_save_26);
        x--;
        y = 0x08;
        do {
            tmp = RAM(ent_state_04ba + x);
            tmp = (uint8_t)(tmp << 1);
            RAM(ent_state_04ba + x) = tmp;
            tmp = RAM(ent_flags_4b2 + x);
            c = (tmp >> 7) & 1;
            tmp = (uint8_t)(tmp << 1);
            RAM(ent_flags_4b2 + x) = tmp;
            x--;
            y--;
        } while (y != 0);
    } while (!c);
    a = 0x00;
    do {
        RAM(ent_state_04ba + 8 + x) = a;
        x++;
    } while (x < 0x60);
L_F128:
    RAM(scroll_band_cnt)--;
    a = 0x00;
    RAM(zp_init_flag) = a;
L_F12E:
    RAM(starfield_step_tmr)++;
    m->a = a; m->x = x; m->y = y;
}

/* init_stage2_ship_entity_fields (bank 2 $F3E0-$F3FE) */
void b2_init_stage2_ship_entity_fields(M6 *m) {
    m->x = 0xB0;
    RAM(zp_temp_1b) = m->x;
    m->y = RAM(tmp_1c);
    m->a = 0x12;
    bus_write(m, 0xFFC5, m->a);
    b2_sub_f412(m);
    m->a = 0x02;
    bus_write(m, 0xFFB5, m->a);
    b2_sub_f412(m);
    m->x = 0x20;
    m->a = 0x00;
    b2_sub_f3ff(m);
    m->a = 0x60;
    b2_sub_f3ff(m); return;
}

/* sub_f3ff (bank 2 $F3FF-$F411) */
void b2_fill_32_alt_tiles_to_ppudata(M6 *m) {
    bus_write(m, 0x2006, m->x);
    bus_write(m, 0x2006, m->a);
    m->y = 0x20;
    m->a = 0x02;
    while (m->y != 0) {
        bus_write(m, 0x2007, m->a);
        m->a ^= 0x03;
        m->y--;
    }
}

/* sub_f412 (bank 2 $F412-$F450) */
void b2_fill_checkerboard_nametable_pattern(M6 *m)
{
    uint8_t a = m->a, x = m->x, y, z = 0, tmp;
    RAM(prg_bank_shadow) = a;
    bus_write(m, 0x2006, 0x20);
    bus_write(m, 0x2006, 0x80);
    a = 0x1A;
    z = (a == 0);
    RAM(tmp_1e) = a;
    if (!z)
        goto L_F435;
L_F424:
    a = RAM(tmp_1d);
    a = (uint8_t)(a + 0x04);
    if (a < 0x10)
        goto L_F437;
    a = RAM(zp_temp_1b);
    RAM(zp_temp_1b) = RAM(tmp_1c);
    RAM(tmp_1c) = a;
L_F435:
    a = 0x00;
L_F437:
    RAM(tmp_1d) = a;
    y = 0x04;
    do {
        a = RAM(zp_temp_1b);
        m->a = a; m->x = x;
        b2_sub_f451(m);
        x = m->x;
        a = RAM(tmp_1c);
        m->a = a;
        b2_sub_f451(m);
        x = m->x;
        y--;
    } while (y != 0);
    tmp = (uint8_t)(RAM(tmp_1e) - 1);
    RAM(tmp_1e) = tmp;
    z = (tmp == 0);
    if (!z)
        goto L_F424;
    a = 0x06;
    RAM(prg_bank_shadow) = a;
    m->a = a; m->x = x; m->y = y;
}

/* sub_f451 (bank 2 $F451-$F464) */
void b2_write_4_seq_tiles_to_ppudata(M6 *m)
{
    uint8_t a = m->a, x;
    a = (uint8_t)(a + RAM(tmp_1d));
    x = a;
    bus_write(m, 0x2007, x);
    x++;
    bus_write(m, 0x2007, x);
    x++;
    bus_write(m, 0x2007, x);
    x++;
    bus_write(m, 0x2007, x);
    m->a = a; m->x = x;
}

/* load_stage4_space_tile_data (bank 2 $F465-$F484) */
void b2_load_stage4_space_tile_data(M6 *m) {
    uint8_t x = RAM(cur_ent_slot);
    uint8_t a = RAM(player_char_id + x);
    a = (a << 3) & 0xFF;
    x = a;

    m->y = 8;
    m->a = 0x23;
    bus_write(m, 0x2006, m->a);
    m->a = 0x76;
    bus_write(m, 0x2006, m->a);

    for (int i = 0; i < 8; i++) {
        m->a = bus_read(m, 0xF485 + x);
        bus_write(m, 0x2007, m->a);
        x++;
    }
    m->x = x;
    m->y = 0;
}

/* sub_f4ad (bank 2 $F4AD-$F52E) */
void b2_init_stage_oam_and_06xx_state_table(M6 *m) {
    uint8_t y_idx = RAM(zp_temp_1b) << 4;
    m->y = y_idx;

    RAM(oam_buffer) = bus_read(m, 0xF52F + y_idx);
    RAM(oam_buffer + 1) = bus_read(m, 0xF530 + y_idx);
    RAM(oam_buffer + 2) = bus_read(m, 0xF531 + y_idx);
    RAM(oam_buffer + 3) = bus_read(m, 0xF532 + y_idx);
    RAM(cutscene_split_y) = bus_read(m, 0xF533 + y_idx);
    RAM(cutscene_split_chr) = bus_read(m, 0xF534 + y_idx);
    RAM(cutscene_scroll_x) = bus_read(m, 0xF535 + y_idx);
    RAM(cutscene_scroll_y) = bus_read(m, 0xF536 + y_idx);

    uint8_t tmp = bus_read(m, 0xF537 + y_idx);
    RAM(cutscene_line_ppu_hi) = tmp;
    RAM(cutscene_char_ppu_hi) = tmp;

    tmp = bus_read(m, 0xF538 + y_idx);
    RAM(cutscene_line_ppu_lo) = tmp;
    RAM(cutscene_char_ppu_lo) = tmp;

    RAM(cutscene_wait_hi) = bus_read(m, 0xF539 + y_idx);
    RAM(cutscene_wait_lo) = bus_read(m, 0xF53A + y_idx);
    RAM(cutscene_char_delay) = bus_read(m, 0xF53B + y_idx);
    RAM(cutscene_spr_y) = bus_read(m, 0xF53C + y_idx);
    RAM(cutscene_scroll_pending) = bus_read(m, 0xF53D + y_idx);

    RAM(cutscene_text_idx) = 0;
    RAM(cutscene_scroll_step) = 0;

    m->x = RAM(level_load_step);
    m->a = (m->x < 8) ? 0x07 : 0x14;
    RAM(cutscene_line_limit) = m->a;

    tmp = bus_read(m, 0xF53E + y_idx);
    RAM(zp_temp_1b) = tmp;
    m->a = tmp;
}

/* load_entity_state_from_stage_table (bank 2 $F60F-$F641) */
void b2_load_entity_state_from_stage_table(M6 *m) {
    // Entity index and Y offset come from the pointer stored in zero page
    uint8_t ent_idx = RAM(ptr_1f_hi);
    uint8_t y_off   = RAM(ptr_1f);

    // Initialize entity field byte
    RAM(ent_type + ent_idx) = 0x53;

    // Load HP and state from ROM table
    uint8_t val = bus_read(m, 0xF642 + y_off);
    RAM(ent_hp + ent_idx) = val;
    RAM(ent_counter_4df + ent_idx) = val;

    // Load Z coordinate
    val = bus_read(m, 0xF64D + y_off);
    RAM(ent_z + ent_idx) = val;

    // Load Y coordinate
    val = bus_read(m, 0xF658 + y_off);
    RAM(ent_y + ent_idx) = val;

    // Load temporary value and store it alongside the entity
    val = bus_read(m, 0xF663 + y_off);
    RAM(ent_timer_584 + ent_idx) = val;

    // Handle special case for value 0x09: copy X coordinates from temp vars
    if (val == 0x09) {
        RAM(ent_x + ent_idx) = RAM(tmp_1d);
        RAM(ent_x_hi + ent_idx) = RAM(tmp_1e);
        m->a = RAM(tmp_1e);
    } else {
        m->a = val;
    }

    // Set final register outputs
    m->x = ent_idx;
    m->y = y_off;
}

/* sub_f66e (bank 2 $F66E-$F733) */
void b2_spawn_stage_wave_entity_to_06da(M6 *m)
{
    uint8_t a, x = m->x, y, c = 0, z = 0, n = 0, v = m->v, tmp;
    uint16_t ea;
    unsigned sum;
    uint8_t stk[16];
    int sp = 0;
    a = RAM(zp_temp_1b);
    a = (uint8_t)(a << 1);
    y = a;
    if (((0x49 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xF700 | ((0x49 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xF749 + y));
    RAM(cutscene_script_ptr_lo) = a;
    if (((0x4A + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xF700 | ((0x4A + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xF74A + y));
    RAM(cutscene_script_ptr_hi) = a;
    RAM(ptr_1f) = RAM(cutscene_script_ptr_lo);
    RAM(ptr_1f_hi) = RAM(cutscene_script_ptr_hi);
    y = 0x00;
    a = RAM(cutscene_timer_hi);
    a &= 0x7F;
    ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_1f_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_1f_hi) << 8) | (ea & 0xFF)));
    tmp = bus_read(m, ea);
    c = (a >= tmp);
    z = (a == tmp);
    if (z) {
        y++;
        a = RAM(cutscene_timer_lo);
        ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
        if ((ea >> 8) != RAM(ptr_1f_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_1f_hi) << 8) | (ea & 0xFF)));
        tmp = bus_read(m, ea);
        c = (a >= tmp);
    }
    if (!c) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    x = 0x05;
    do {
        a = RAM(actor_type + x);
        if (a == 0)
            goto L_F6A6;
        x--;
    } while ((x & 0x80) == 0);
    m->a = a; m->x = x; m->y = y;
    return;
L_F6A6:
    y = 0x02;
    ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_1f_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_1f_hi) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    if ((a & 0x80) != 0)
        goto L_F704;
    RAM(actor_type + x) = a;
    y++;
    ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_1f_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_1f_hi) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    RAM(actor_x + x) = a;
    y++;
    ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_1f_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_1f_hi) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    RAM(actor_y + x) = a;
    y++;
    ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_1f_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_1f_hi) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    m->a = a;
    b2_sub_f734(m);
    a = m->a;
    RAM(actor_param_6fe + x) = a;
    RAM(actor_script_id + x) = RAM(zp_temp_1b);
    y++;
    ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_1f_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_1f_hi) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    m->a = a;
    b2_sub_f734(m);
    a = m->a;
    RAM(actor_timer + x) = a;
    RAM(actor_script_id + 12 + x) = RAM(zp_temp_1b);
    y++;
    ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_1f_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_1f_hi) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    RAM(actor_anim_timer + 12 + x) = a;
    a = 0x00;
    RAM(actor_substate + x) = a;
    RAM(actor_anim_step + x) = a;
    RAM(actor_oam_attr + x) = a;
    RAM(actor_anim_frame + x) = 0xFF;
    RAM(actor_param_710 + x) = 0x01;
    a = 0x08;
L_F6F4:
    tmp = RAM(cutscene_script_ptr_lo);
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(cutscene_script_ptr_lo) = a;
    a = RAM(cutscene_script_ptr_hi);
    tmp = 0x00;
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    RAM(cutscene_script_ptr_hi) = a;
    m->a = a; m->x = x; m->y = y;
    return;
L_F704:
    a &= 0x7F;
    if (a != 0) {
        x = a;
        y++;
        ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
        if ((ea >> 8) != RAM(ptr_1f_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_1f_hi) << 8) | (ea & 0xFF)));
        a = bus_read(m, ea);
        RAM(sfx_far_call_param) = a;
        y = 0x03;
        a = RAM(prg_bank_shadow);
        stk[sp++] = a;
        a &= 0x10;
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b2_e_ffcd(m);
        x = m->x; y = m->y;
        a = stk[--sp];
        RAM(prg_bank_shadow) = a;
        a = 0x04;
        if (a != 0)
            goto L_F6F4;
    }
    RAM(music_ch_active) = a;
    RAM(0x0305) = a;
    RAM(0x0309) = a;
    RAM(0x030D) = a;
    RAM(oam_buffer) = 0xA8;
    a = 0x04;
    if (a != 0)
        goto L_F6F4;
    m->a = a; m->x = x; m->y = y;
    b2_sub_f734(m);
}

/* sub_f734 (bank 2 $F734-$F748) */
void b2_sign_extend_shift_left4_hi_lo(M6 *m) {
    uint8_t val = m->a;
    RAM(zp_temp_1b) = val;

    // LDA #$7F / CMP zp / SBC #$7F yields 0x00 if val <= 0x7F, else 0xFF.
    m->a = (val > 0x7F) ? 0xFF : 0;

    // Four ASL/ROL pairs shift val left by 4 bits into zp_temp_1b,
    // and shift m->a left by 4 bits while feeding val's top nibble into it.
    m->a = (m->a << 4) | (val >> 4);
    RAM(zp_temp_1b) = val << 4;
}

/* sub_fb50 (bank 2 $FB50-$FB9D) */
void b2_format_playtime_ascii_or_ages_str(M6 *m)
{
    uint8_t a, x, y, c = 0, z = 0, tmp;
    unsigned sum;
    x = 0x00;
    do {
        RAM(zp_temp_1b) = x;
        RAM(tmp_1c) = 0x2F;
        do {
            x = RAM(zp_temp_1b);
            RAM(tmp_1d) = 0x03;
            y = 0x00;
            RAM(tmp_1c)++;
            c = 1;
            do {
                a = RAM(irq_frame_counter + y);
                RAM(ptr_1f + y) = a;
                tmp = bus_read(m, (uint16_t)(0xFBA6 + x));
                sum = (unsigned)a - tmp - (unsigned)(1 - c);
                c = (sum < 0x100);
                a = (uint8_t)sum;
                RAM(irq_frame_counter + y) = a;
                x++;
                y++;
                tmp = (uint8_t)(RAM(tmp_1d) - 1);
                RAM(tmp_1d) = tmp;
                z = (tmp == 0);
            } while (!z);
        } while (c);
        do {
            RAM(start_lives + y) = RAM(tmp_1e + y);
            y--;
        } while (y != 0);
        a = RAM(tmp_1c);
        if (a >= 0x3A)
            goto L_FB92;
        y = bus_read(m, (uint16_t)(0xFBA6 + x));
        RAM(ent_flags_4b2 + y) = a;
        x++;
    } while (x != 0x14);
    m->a = a; m->x = x; m->y = y;
    return;
L_FB92:
    do {
        a = bus_read(m, (uint16_t)(0xFB9E + y));
        RAM(unknown_0553 + y) = a;
        y++;
    } while (y != 0x08);
    m->a = a; m->x = x; m->y = y;
}

/* sub_fbba (bank 2 $FBBA-$FC08) */
void b2_align_player_pos_for_stage_cutscene(M6 *m)
{
    uint8_t a, x, c = 0, z = 0, tmp;
    x = RAM(cur_ent_slot);
    if (RAM(stage_scroll_work) != 0) {
        if ((RAM(ent_x_hi + 2) & 0x80) != 0)
            goto L_FC00;
        a = RAM(unknown_0400);
        if (a < 0x60)
            goto L_FC00;
        RAM(ent_state_575 + x) = 0x02;
        a = RAM(ent_x + x);
        a &= 0xFC;
        tmp = bus_read(m, (uint16_t)(0xFC09 + x));
        c = (a >= tmp);
        z = (a == tmp);
        if (!z) {
            RAM(ent_x + x)--;
            if (c)
                goto L_FBE6;
            RAM(ent_x + x)++;
            RAM(ent_x + x)++;
        }
L_FBE6:
        a = RAM(ent_y + x);
        a &= 0xFC;
        tmp = 0xAC;
        c = (a >= tmp);
        z = (a == tmp);
        if (!z) {
            RAM(ent_y + x)++;
            if (!c)
                goto L_FBFA;
            RAM(ent_y + x)--;
            RAM(ent_y + x)--;
        }
L_FBFA:
        a = RAM((uint8_t)(joy_held + x));
        a &= 0xF0;
        RAM((uint8_t)(joy_held + x)) = a;
    }
L_FC00:
    a = 0x00;
    RAM(ent_speed + x) = a;
    RAM(ent_field_5a2 + x) = a;
    m->a = a; m->x = x;
}

/* update_stage5_entity_z_from_flags_and_x (bank 2 $FC0B-$FC1F) */
void b2_update_stage5_entity_z_from_flags_and_x(M6 *m)
{
    uint8_t a, x, y, c = m->c, tmp;
    unsigned sum;
    x = RAM(cur_ent_slot);
    y = 0x00;
    RAM(ptr_21) = y;
    a = RAM(ent_flags_4a3 + x);
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    tmp = (uint8_t)((a << 1) | c);
    c = (a >> 7) & 1;
    a = tmp;
    a = 0x18;
    if (c) {
        a = 0xE8;
        y--;
    }
    tmp = RAM(ent_x + x);
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    m->a = a; m->x = x; m->y = y; m->c = c;
    b2_loc_fc20(m);
}

/* sub_fc57 (bank 2 $FC57-$FC59) */
void b2_store_ptr21_and_return(M6 *m) {
    // Store the accumulator value into the pointer variable at $0021
    RAM(ptr_21) = m->a;
}

/* update_stage5_entity_z_and_call_handler (bank 2 $FC5A-$FC8E) */
void b2_update_stage5_entity_z_and_call_handler(M6 *m)
{
    uint8_t a, x = m->x, y, c = m->c, z = 0, tmp;
    unsigned sum;
    y = RAM(ptr_1f);
    a = 0x01;
    RAM(ent_field_548 + y) = a;
    RAM(ent_state_575 + y) = a;
    RAM(ptr_1f_hi) = 0x05;
    a = RAM(tmp_1d);
    a &= 0xE0;
    a |= 0x10;
    RAM(tmp_1d) = a;
    tmp = RAM(camera_x_lo);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    c = (sum < 0x100);
    a = (uint8_t)sum;
    y = a;
    a = RAM(tmp_1e);
    tmp = RAM(camera_x_hi);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    c = (sum < 0x100);
    a = (uint8_t)sum;
    z = (a == 0);
    if (z) {
        a = y;
        tmp = 0x14;
        sum = (unsigned)a + tmp + c;
        a = (uint8_t)sum;
        if (a < 0x28)
            goto L_FC8C;
        RAM(ptr_1f_hi)--;
        a = RAM(tmp_1d);
        a ^= RAM(ptr_21);
        if ((uint8_t)(a & 0x20) != 0)
            goto L_FC8C;
        RAM(ptr_1f_hi)--;
    }
L_FC8C:
    a = RAM(player_char_type + x);
    m->a = a; m->y = y;
    b2_loc_fc8f(m);
}

/* sub_ff80 (bank 2 $FF80-$FF83) */
void b2_select_axrom_bank_b2(M6 *m) {
    bus_write(m, 0xFFB3, m->a);
}

/* ---- Native C hardware shell (b2_wave10_helpers.c) ---- */
/* M15_SHELL: bank 2 GAMEPLAY $FC20 $FC8F */
/* Private M15 Wave 10 native C Bank 2 leaf blockers ($FC20, $FC8F -> unblocks 34 Bank 2 routines!).
 * Never commit or ship (lives in gitignored private/m6/shell/). */

void b2_loc_fc20(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = m->y, c = m->c;
    unsigned sum;
    int iters = 0;

    RAM(zp_temp_1b) = a;
    RAM(tmp_1d) = a;
    sum = (unsigned)y + RAM(ent_x_hi + x) + c;
    c = (sum > 0xFFu) ? 1u : 0u;
    a = (uint8_t)sum;
    RAM(tmp_1c) = a;
    RAM(tmp_1e) = a;
    y = 0x04u;

    do {
        iters++;
        a = RAM(tmp_1c);
        c = (a >= 0x0Eu) ? 1u : 0u;
        if (!c)
            break;
        if (a == 0x0Eu) {
            a = RAM(zp_temp_1b);
            if (a < 0x88u) {
                c = 0u;
                break;
            }
            if (a < 0xB8u) {
                /* bcc $FC5A: sub_fc57 is $FC57-$FC59 (`sta ptr_21; rts`), $FC5A is next routine! */
                m->a = a; m->x = x; m->y = y; m->c = 0u; m->z = 0; m->n = (a >> 7) & 1u;
                m15_delay_cycles(m, 30 + iters * 28);
                b2_loc_fc5a(m);
                return;
            }
            c = 1u;
        }
        sum = (unsigned)RAM(zp_temp_1b) - 0x60u - (unsigned)(1u - c);
        c = (sum < 0x100u) ? 1u : 0u;
        RAM(zp_temp_1b) = (uint8_t)sum;
        sum = (unsigned)RAM(tmp_1c) - (unsigned)(1u - c);
        c = (sum < 0x100u) ? 1u : 0u;
        RAM(tmp_1c) = (uint8_t)sum;
        RAM(ptr_21) ^= 0x20u;
        y--;
    } while (y != 0);

    m->a = 0x00u; m->x = x; m->y = y; m->c = c; m->z = 1; m->n = 0;
    m15_delay_cycles(m, 30 + iters * 28);
    b2_sub_fc57(m);
}

void b2_loc_fc8f(M6 *m)
{
    uint8_t a = m->a;
    uint8_t c = (a >> 7) & 1u;
    a = (uint8_t)(a << 1);
    unsigned sum = (unsigned)a + 0xA4u + c;
    m->v = ((~(a ^ 0xA4u) & (a ^ sum)) & 0x80u) ? 1u : 0u;
    m->c = (sum > 0xFFu) ? 1u : 0u;
    m->a = (uint8_t)sum;
    m->z = (m->a == 0);
    m->n = (m->a >> 7) & 1u;
    b2_sub_fc57(m);
}

/* ---- Native C hardware shell (b2_wave9_sprites.c) ---- */
/* M15_SHELL: bank 2 GAMEPLAY $8003 $FD44 $FD50 $FD6C */
/* Private M15 Wave 9 native C Bank 2 per-frame sprite CHR staging ($8003 -> $FD79, $FD44, $FD50, $FD6C).
 * Eliminates #6 hot interpreted routine (151K+ Stage 1 instructions = 3.4%!).
 * Never commit or ship (lives in gitignored private/m6/shell/). */


void b2_sub_fd44(M6 *m)
{
    uint8_t saved_34 = RAM(prg_bank_shadow);
    far_call(m, 0x04u, m->x);
    RAM(prg_bank_shadow) = saved_34;
    m->a = saved_34;
    m->z = (saved_34 == 0);
    m->n = (saved_34 >> 7) & 1u;
}

void b2_load_stage3_shaft_entity_sprite_data(M6 *m)
{
    uint8_t y = (uint8_t)(RAM(game_timer) & 0x07u);
    uint8_t lo = m15_rom_read(m, 2, (uint16_t)(0xFD3Cu + y));
    uint8_t hi = m15_rom_read(m, 2, (uint16_t)(0xFD34u + y));
    RAM(ptr_1f) = lo;
    RAM(ptr_1f_hi) = hi;
    uint16_t base = (uint16_t)lo | ((uint16_t)hi << 8);
    for (uint8_t i = 0; i < 0x14u; i++) {
        RAM(unknown_0700 + i) = bus_read(m, (uint16_t)(base + i));
    }
    m->y = 0x14u;
    m->c = 1u; m->z = 1; m->n = 0;
    m15_delay_cycles(m, 340);
}

static void stage_sprite_chr_rows(M6 *m, uint8_t x, uint8_t a, uint8_t y, uint8_t c)
{
    RAM(chr_copy_flag_a2) = x;
    RAM(ptr_a3) = a;
    if (c) {
        RAM(zp_temp_1b) = m15_rom_read(m, 2, (uint16_t)(0xFF08u + y));
        y = m15_rom_read(m, 2, (uint16_t)(0xFF07u + y));
    } else {
        RAM(zp_temp_1b) = m15_rom_read(m, 2, (uint16_t)(0xFE08u + y));
        y = m15_rom_read(m, 2, (uint16_t)(0xFE07u + y));
    }
    uint8_t ix = 0x00u;
    do {
        RAM(ship_oam_buf_y + ix) = y;
        y++;
        RAM(ship_oam_buf_tile + ix) = RAM(zp_temp_1b);
        ix = (uint8_t)(ix + 0x06u);
    } while (ix < 0x60u);
    m->a = ix; m->x = ix; m->y = y;
    m->c = 1u; m->z = 1; m->n = 0;
    m15_delay_cycles(m, 534);
}

void b2_update_stage1_ship_entity_sprite_buffer(M6 *m)
{
    stage_sprite_chr_rows(m, m->x, m->a, 0x5Cu, 1u);
}

void b2_e_fd79(M6 *m)
{
    uint8_t a, x, y, c;
    if (RAM(stage_split_work) != 0) {
        RAM(split_scroll_y) = 0x90u;
        m->a = 0x90u; m->z = 0; m->n = 1;
        m15_delay_cycles(m, 20);
        return;
    }
    a = RAM(level_load_step);
    if (a == 0x03u) {
        if ((a & RAM(game_timer)) == 0) {
            m->x = 0x15u;
            b2_sub_fd44(m);
            stage_sprite_chr_rows(m, 0x10u, 0x10u, 0x5Cu, 1u);
            return;
        }
    } else if (a == 0x08u) {
        m->x = 0x27u;
        b2_sub_fd44(m);
    } else if (a == 0x02u) {
        RAM(split_scroll_y) = 0x81u;
        b2_load_stage3_shaft_entity_sprite_data(m);
        if ((RAM(game_timer) & 0x01u) != 0) {
            RAM(split_scroll_y)--;
            m->a = RAM(game_timer) >> 1;
            m->c = 1u;
            m->z = (RAM(split_scroll_y) == 0);
            m->n = (RAM(split_scroll_y) >> 7) & 1u;
            m15_delay_cycles(m, 65);
            return;
        }
    }
    /* @LFDAF */
    RAM(ship_spr_toggle)++;
    x = 0x00u;
    if (RAM(p2_anim_id) != RAM(0x03D2u)) {
        x = 0x01u;
        if (RAM(player_anim_id) != RAM(ent_sprite_frame)) {
            x = (uint8_t)(RAM(ship_spr_toggle) & 0x01u);
        }
    }
    a = RAM(player_anim_id + x);
    RAM(ent_sprite_frame + x) = a;
    c = (a >> 7) & 1u;
    y = (uint8_t)(a << 1);
    RAM(zp_temp_1b) = (uint8_t)((a << 1) | c);
    /* Exact 6502: asl a (c = old bit7(a)); tay; lda #$10; rol zp_temp_1b (new c = old bit7(a)!) */
    stage_sprite_chr_rows(m, x, 0x10u, y, c);
}

void b2_sub_8003(M6 *m)
{
    b2_e_fd79(m);
}
