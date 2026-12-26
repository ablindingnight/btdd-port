/* M15 Bank 4 native C routines (generated from verified M6 C; contains no ROM data). */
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

/* Forward declarations for all routines in bank 4 */
void b4_add_camera_x_signed_delta(M6 *m);
void b4_add_camera_y_signed_delta(M6 *m);
void b4_build_stage4_chr_tile_buffer(M6 *m);
void b4_center_players_y_and_nudge_camera_x(M6 *m);
void b4_check_players_left_edge_camera_push(M6 *m);
void b4_clamp_stage1_ship_camera_x(M6 *m);
void b4_clamp_stage2_ship_camera_x(M6 *m);
void b4_clamp_stage4_camera_y_min(M6 *m);
void b4_clear_ppu_background_to_zero(M6 *m);
void b4_clear_stage5_entity_fields(M6 *m);
void b4_code_80c9(M6 *m);
void b4_decode_nametable_rle_block_to_ppudata(M6 *m);
void b4_decode_nametable_rle_header_nibble(M6 *m);
void b4_decode_rle_chr_tile_set_b4(M6 *m);
void b4_dispatch_b4_slot03_load_rle_chr_set(M6 *m);
void b4_dispatch_b4_slot06_render_entity_data(M6 *m);
void b4_dispatch_b4_slot0f_update_camera(M6 *m);
void b4_dispatch_b4_slot12_stage5_tiles(M6 *m);
void b4_dispatch_b4_slot15_stage4_chr_buf(M6 *m);
void b4_dispatch_b4_slot18_entity_interact(M6 *m);
void b4_dispatch_b4_slot1b_update_entity_pos(M6 *m);
void b4_dispatch_b4_slot1e_load_metasprite_c756(M6 *m);
void b4_dispatch_b4_slot21_update_metasprite(M6 *m);
void b4_dispatch_b4_slot24_draw_metasprite(M6 *m);
void b4_dispatch_b4_slot27_load_metasprite_b987(M6 *m);
void b4_draw_metasprite(M6 *m);
void b4_e_ab4d(M6 *m);
void b4_e_ada2(M6 *m);
void b4_e_b622(M6 *m);
void b4_e_b6ff(M6 *m);
void b4_e_b749(M6 *m);
void b4_e_b74d(M6 *m);
void b4_e_b8d5(M6 *m);
void b4_e_c5a5(M6 *m);
void b4_e_c5d4(M6 *m);
void b4_e_c62f(M6 *m);
void b4_e_c88f(M6 *m);
void b4_entity_interaction_handler(M6 *m);
void b4_far_call_slot03_helper_b4(M6 *m);
void b4_follow_players_horizontal_camera(M6 *m);
void b4_invoke_player_1_input_handler(M6 *m);
void b4_load_bg_and_sprite_palettes_from_ptr23(M6 *m);
void b4_load_entity_sprite_data_and_set_state(M6 *m);
void b4_load_metasprite_b987(M6 *m);
void b4_load_metasprite_c6c5(M6 *m);
void b4_load_metasprite_c756(M6 *m);
void b4_load_stage5_entity_metasprite_data(M6 *m);
void b4_load_stage5_entity_tile_data(M6 *m);
void b4_loc_b510(M6 *m);
void b4_loc_b72f(M6 *m);
void b4_process_entity_render_data(M6 *m);
void b4_rle_chr_upload_done_rts_b4(M6 *m);
void b4_stage2_camera_noop_rts(M6 *m);
void b4_stage5_metasprite_noop_rts(M6 *m);
void b4_step_camera_y_toward_target(M6 *m);
void b4_sub_800f(M6 *m);
void b4_sub_802a(M6 *m);
void b4_sub_802b(M6 *m);
void b4_sub_ab62(M6 *m);
void b4_sub_ab77(M6 *m);
void b4_sub_abb5(M6 *m);
void b4_sub_abc3(M6 *m);
void b4_sub_af7c(M6 *m);
void b4_sub_b75d(M6 *m);
void b4_sub_b76e(M6 *m);
void b4_sub_b947(M6 *m);
void b4_sub_c597(M6 *m);
void b4_sub_c59c(M6 *m);
void b4_sub_c5fe(M6 *m);
void b4_sub_c61a(M6 *m);
void b4_sub_c691(M6 *m);
void b4_sub_c706(M6 *m);
void b4_sub_ffcb(M6 *m);
void b4_update_camera_x_hi_and_scroll(M6 *m);
void b4_update_entity_metasprite_data_and_render(M6 *m);
void b4_update_entity_position_and_state(M6 *m);
void b4_update_entity_sprite_buffer_and_render(M6 *m);
void b4_update_oam_dma_data(M6 *m);
void b4_update_stage2_ship_camera_and_scroll(M6 *m);
void b4_update_stage2_ship_camera_x_and_call_handlers(M6 *m);
void b4_update_stage2_ship_scroll_gate_and_call_handler(M6 *m);
void b4_update_stage3_hoverbike_accel_scroll(M6 *m);
void b4_update_stage4_space_camera_scroll(M6 *m);
void b4_update_stage4_space_entity_y_from_camera(M6 *m);
void b4_update_stage5_entity_z_and_x_flags(M6 *m);
void b4_update_stage_camera_and_scroll(M6 *m);

void b4_sub_ab2e(M6 *m);
void b4_sub_b3a0(M6 *m);

void b4_code_80c9(M6 *m) { m6_call(m, 0x80C9u); }
void b4_e_ab4d(M6 *m) { m6_call(m, 0xAB4Du); }
void b4_e_ada2(M6 *m) { m6_call(m, 0xADA2u); }
void b4_e_b749(M6 *m) { m6_call(m, 0xB749u); }
void b4_e_b74d(M6 *m) { m6_call(m, 0xB74Du); }
void b4_e_c5a5(M6 *m) { m6_call(m, 0xC5A5u); }
void b4_e_c5d4(M6 *m) { m6_call(m, 0xC5D4u); }
void b4_e_c62f(M6 *m) { m6_call(m, 0xC62Fu); }
void b4_e_c88f(M6 *m) { m6_call(m, 0xC88Fu); }
void b4_loc_b72f(M6 *m) { b4_clamp_stage4_camera_y_min(m); }
void b4_sub_802a(M6 *m) { b4_rle_chr_upload_done_rts_b4(m); }
void b4_sub_802b(M6 *m) { b4_decode_rle_chr_tile_set_b4(m); }
void b4_sub_ab2e(M6 *m) { b4_update_stage5_entity_z_and_x_flags(m); }
void b4_sub_ab62(M6 *m) { b4_clear_stage5_entity_fields(m); }
void b4_sub_ab77(M6 *m) { b4_update_entity_position_and_state(m); }
void b4_sub_abb5(M6 *m) { b4_invoke_player_1_input_handler(m); }
void b4_sub_abc3(M6 *m) { b4_entity_interaction_handler(m); }
void b4_sub_af7c(M6 *m) { b4_build_stage4_chr_tile_buffer(m); }
void b4_sub_b3a0(M6 *m) { b4_center_players_y_and_nudge_camera_x(m); }
void b4_sub_b75d(M6 *m) { b4_add_camera_x_signed_delta(m); }
void b4_sub_b76e(M6 *m) { b4_check_players_left_edge_camera_push(m); }
void b4_sub_b947(M6 *m) { b4_load_stage5_entity_metasprite_data(m); }
void b4_sub_c597(M6 *m) { b4_far_call_slot03_helper_b4(m); }
void b4_sub_c59c(M6 *m) { b4_load_bg_and_sprite_palettes_from_ptr23(m); }
void b4_sub_c5fe(M6 *m) { b4_decode_nametable_rle_header_nibble(m); }
void b4_sub_c61a(M6 *m) { b4_decode_nametable_rle_block_to_ppudata(m); }
void b4_sub_c691(M6 *m) { b4_update_entity_metasprite_data_and_render(m); }
void b4_sub_c706(M6 *m) { b4_update_entity_sprite_buffer_and_render(m); }
void b4_sub_ffcb(M6 *m) { m6_call(m, 0xFFCBu); }

/* sub_8003 (bank 4 $8003-$8005) */
void b4_dispatch_b4_slot03_load_rle_chr_set(M6 *m)
{
    b4_sub_802b(m);
}

/* sub_8006 (bank 4 $8006-$8008) */
void b4_dispatch_b4_slot06_render_entity_data(M6 *m)
{
    b4_process_entity_render_data(m);
}

/* sub_8012 (bank 4 $8012-$8014) */
void b4_dispatch_b4_slot12_stage5_tiles(M6 *m)
{
    b4_load_stage5_entity_tile_data(m);
}

/* sub_8015 (bank 4 $8015-$8017) */
void b4_dispatch_b4_slot15_stage4_chr_buf(M6 *m)
{
    b4_sub_af7c(m);
}

/* sub_8018 (bank 4 $8018-$801A) */
void b4_dispatch_b4_slot18_entity_interact(M6 *m) {
    b4_sub_abc3(m);
    return;
}

/* sub_801b (bank 4 $801B-$801D) */
void b4_dispatch_b4_slot1b_update_entity_pos(M6 *m) {
    b4_sub_ab77(m);
    return;
}

/* sub_801e (bank 4 $801E-$8020) */
void b4_dispatch_b4_slot1e_load_metasprite_c756(M6 *m) {
    b4_load_metasprite_c756(m);
}

/* sub_8021 (bank 4 $8021-$8023) */
void b4_dispatch_b4_slot21_update_metasprite(M6 *m) {
    b4_sub_c691(m);
    return;
}

/* sub_8024 (bank 4 $8024-$8026) */
void b4_dispatch_b4_slot24_draw_metasprite(M6 *m) {
    b4_e_c88f(m);
    return;
}

/* sub_8027 (bank 4 $8027-$8029) */
void b4_dispatch_b4_slot27_load_metasprite_b987(M6 *m) {
    b4_load_metasprite_b987(m);
    return;
}

/* sub_802a (bank 4 $802A-$802A) */
void b4_rle_chr_upload_done_rts_b4(M6 *m)
{
}

/* sub_802b (bank 4 $802B-$80C8) */
void b4_decode_rle_chr_tile_set_b4(M6 *m)
{
    uint8_t a, x, y, c = 0, z = 0, n = 0, v = 0, tmp;
    uint16_t ea;
    unsigned sum;
    x = RAM(zp_temp_1b);
    (void)bus_read(m, 0x2002);
    a = bus_read(m, (uint16_t)(0x80C9 + x));
    RAM(ptr_01) = a;
    a = bus_read(m, (uint16_t)(0x80CA + x));
    RAM(ptr_01_hi) = a;
    y = 0x00;
    ea = (uint16_t)((RAM(ptr_01) | ((uint16_t)RAM(ptr_01_hi) << 8)) + y);
    a = bus_read(m, ea);
    x = a;
    y++;
    ea = (uint16_t)((RAM(ptr_01) | ((uint16_t)RAM(ptr_01_hi) << 8)) + y);
    a = bus_read(m, ea);
    bus_write(m, 0x2006, a);
    bus_write(m, 0x2006, x);
    RAM(tmp_00) = y;
L_804A:
    y = RAM(tmp_00);
    y++;
    ea = (uint16_t)((RAM(ptr_01) | ((uint16_t)RAM(ptr_01_hi) << 8)) + y);
    a = bus_read(m, ea);
    if (a == 0) {
        m->a = a; m->x = x; m->y = y;
        b4_sub_802a(m);
        return;
    }
    RAM(tmp_05) = a;
    y++;
    ea = (uint16_t)((RAM(ptr_01) | ((uint16_t)RAM(ptr_01_hi) << 8)) + y);
    a = bus_read(m, ea);
    RAM(ptr_06) = a;
    y++;
    ea = (uint16_t)((RAM(ptr_01) | ((uint16_t)RAM(ptr_01_hi) << 8)) + y);
    a = bus_read(m, ea);
    RAM(pointer_pair_06_hi) = a;
    RAM(tmp_00) = y;
    y = 0x00;
    ea = (uint16_t)((RAM(ptr_06) | ((uint16_t)RAM(pointer_pair_06_hi) << 8)) + y);
    a = bus_read(m, ea);
    RAM(ptr_21) = a;
    y++;
    ea = (uint16_t)((RAM(ptr_06) | ((uint16_t)RAM(pointer_pair_06_hi) << 8)) + y);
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
            do {
                ea = (uint16_t)((RAM(ptr_06) | ((uint16_t)RAM(pointer_pair_06_hi) << 8)) + y);
                a = bus_read(m, ea);
                y++;
                if (y == 0)
                    RAM(pointer_pair_06_hi)++;
                tmp = RAM(ptr_21);
                c = (a >= tmp);
                z = (a == tmp);
                if (z)
                    goto L_80AD;
                tmp = RAM(ptr_21_hi);
                c = (a >= tmp);
                z = (a == tmp);
                if (z)
                    goto L_80A9;
                bus_write(m, 0x2007, a);
                tmp = (uint8_t)(RAM(ptr_1f) + 1);
                RAM(ptr_1f) = tmp;
                z = (tmp == 0);
            } while (!z);
            tmp = (uint8_t)(RAM(ptr_1f_hi) + 1);
            RAM(ptr_1f_hi) = tmp;
            z = (tmp == 0);
        } while (!z);
L_80A6:
        goto L_804A;
L_80A9:
        x = 0xFF;
        if (x != 0)
            goto L_80AF;
L_80AD:
        x = 0x00;
L_80AF:
        ea = (uint16_t)((RAM(ptr_06) | ((uint16_t)RAM(pointer_pair_06_hi) << 8)) + y);
        a = bus_read(m, ea);
        RAM(tmp_05) = a;
        y++;
        if (y == 0)
            RAM(pointer_pair_06_hi)++;
        do {
            bus_write(m, 0x2007, x);
            tmp = (uint8_t)(RAM(ptr_1f) + 1);
            RAM(ptr_1f) = tmp;
            z = (tmp == 0);
            if (z) {
                tmp = (uint8_t)(RAM(ptr_1f_hi) + 1);
                RAM(ptr_1f_hi) = tmp;
                z = (tmp == 0);
                if (z)
                    goto L_80A6;
            }
            tmp = (uint8_t)(RAM(tmp_05) - 1);
            RAM(tmp_05) = tmp;
            z = (tmp == 0);
            n = (tmp >> 7) & 1;
        } while (!z);
    } while (z);
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b4_code_80c9(m);
}

/* update_stage5_entity_z_and_x_flags (bank 4 $AB2E-$AB61) */
void b4_update_stage5_entity_z_and_x_flags(M6 *m) {
    // Early exit if the flag byte is non-zero
    uint8_t bf_val = RAM(unknown_00bf);
    if (bf_val != 0) {
        b4_sub_ab62(m);
        return;
    }

    m->x = 2;

    // Save field_50c[2] for later use
    uint8_t saved_field_50c = RAM(ent_field_50c + 2);
    
    // Load unknown_04fd[2] into Y register
    m->y = RAM(unknown_04fd + 2);
    
    // Load ent_x[2] into A register
    m->a = RAM(ent_x + 2);
    
    // Call helper routine
    b4_e_ab4d(m);
    
    // Store the result into ent_player_dir[2]
    RAM(ent_player_dir + 2) = m->a;
    
    // Update unknown_04fd[2] with the current Y value
    RAM(unknown_04fd + 2) = m->y;
    
    // Restore A from the saved field_50c value, then move it to Y
    m->a = saved_field_50c;
    m->y = m->a;
    
    // Load ent_y[2] into A register
    m->a = RAM(ent_y + 2);
    
    // Save Y to zero-page temp
    RAM(zp_temp_1b) = m->y;
    
    // Apply bit manipulation to A
    m->a &= 0x1F;
    if (m->a >= 0x10) {
        m->a ^= 0x1F;
    }
    
    // Store the modified value back to field_50c[2]
    RAM(ent_field_50c + 2) = m->a;
    m->y = m->a;
    
    // Subtract the saved Y value from A
    m->a -= RAM(zp_temp_1b);
    
    // Store the final result to ent_facing_dir[2]
    RAM(ent_facing_dir + 2) = m->a;
}

/* clear_stage5_entity_fields (bank 4 $AB62-$AB76) */
void b4_clear_stage5_entity_fields(M6 *m) {
    m->a = 0;
    m->z = 1;
    m->n = 0;
    RAM(unknown_0400) = 0;
    RAM(player1_y) = 0;
    RAM(0x04FF) = 0;
    RAM(0x050E) = 0;
    RAM(0x04F0) = 0;
    RAM(0x05A4) = 0;
}

/* update_entity_position_and_state (bank 4 $AB77-$ABA8) */
void b4_update_entity_position_and_state(M6 *m) {
    // Retrieve player 1's entity index
    m->x = RAM(player_1_input);

    // Decrement entity X position by 4 and store the result
    m->a = RAM(ent_x + m->x) - 4;
    RAM(ent_x + m->x) = m->a;
    RAM(zp_temp_1b) = m->a;

    // Load entity state into Y
    m->y = RAM(ent_state + m->x);

    // Look up entity Y position from ROM table based on state
    m->a = bus_read(m, 0xABB1 + m->y);
    RAM(ent_y + m->x) = m->a;

    // Look up entity field 50C from ROM table based on state
    m->a = bus_read(m, 0xABAD + m->y);
    RAM(ent_field_50c + m->x) = m->a;

    // Look up another parameter from ROM table based on state
    m->x = bus_read(m, 0xABA9 + m->y);

    // Restore the adjusted X position into A and call the helper routine
    m->a = RAM(zp_temp_1b);
    b4_e_ada2(m);

    // Reset the entity state to 0
    m->x = RAM(player_1_input);
    m->a = 0;
    RAM(ent_state + m->x) = m->a;

    // Set up arguments for the tail call
    m->a = 0x5B;
    m->x = 0x0F;

    // Tail jump to sub_abb5
    b4_sub_abb5(m); return;
}

/* entity_interaction_handler (bank 4 $ABC3-$ACEB) */
void b4_entity_interaction_handler(M6 *m)
{
    uint8_t a, x, y = m->y, c = 0, z = 0, v = m->v, tmp;
    unsigned sum;
    x = RAM(player_1_input);
    RAM(tmp_34) = 0x00;
    if (RAM(ent_player_action + x) == 0) {
        a = RAM(ent_z + x);
        RAM(ent_player_action + x) = a;
        y = a;
        if (y == 0x40)
            goto L_ABDF;
        if (((0xEB + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xAC00 | ((0xEB + y) & 0xFF)));
        a = bus_read(m, (uint16_t)(0xACEB + y));
        RAM(ent_z + x) = a;
    }
L_ABDF:
    a = RAM(ent_timer_584 + x);
    if (a != 0) {
        tmp = (uint8_t)(RAM(ent_timer_584 + x) - 1);
        RAM(ent_timer_584 + x) = tmp;
        z = (tmp == 0);
        if (z) {
            a = RAM(level_load_step);
            tmp = 0x05;
            c = (a >= tmp);
            z = (a == tmp);
            if (z) {
                a = RAM(ent_player_action + x);
                tmp = 0x10;
                c = (a >= tmp);
                if (!c) {
                    m->a = a; m->x = x; m->y = y;
                    return;
                }
            }
            a = RAM(ent_flags_4a3 + x);
            tmp = (uint8_t)((a >> 1) | (c << 7));
            c = a & 1;
            a = tmp;
            a = 0x24;
            if (c)
                a = 0x61;
            y = RAM(level_load_step);
            if (y == 0x05)
                goto L_AC64;
            a = 0x3A;
            if (y == 0x08)
                goto L_AC64;
            a = 0x86;
            if (a != 0)
                goto L_AC64;
        }
        if (a != 0x10) {
            if (a == 0x58)
                goto L_AC1C;
            if (a != 0xA0) {
                m->a = a; m->x = x; m->y = y;
                return;
            }
        }
L_AC1C:
        a = RAM(level_load_step);
        if (a == 0x05) {
            a = RAM(ent_x + x);
            tmp = 0x08;
            sum = (unsigned)a - tmp;
            v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
            a = (uint8_t)sum;
            RAM(ent_x + x) = a;
            RAM(ent_sprite_frame + x) = 0x0A;
        }
        c = 0;
        a = 0x63;
        x = 0x0C;
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b4_invoke_player_1_input_handler(m);
        return;
    }
    if (RAM(ent_field_50c + x) != 0) {
        RAM(ent_counter_4df + x)++;
        a = RAM(ent_field_94 + 7);
        if (a != 0x80) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
        a = RAM(ent_counter_4df + x);
        a &= 0x03;
        if (a != 0) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
        m->a = a; m->x = x; m->y = y; m->v = v;
        b4_load_entity_sprite_data_and_set_state(m);
        return;
    }
    if (RAM(ent_field_593 + x) != 0)
        goto L_AC68;
    a = RAM(ent_hp + x);
    if ((a & 0x80) != 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = 0x50;
    y = RAM(level_load_step);
    if (y != 0x08)
        a = 0x13;
L_AC64:
    RAM(ent_field_50c + x) = a;
    m->a = a; m->x = x; m->y = y;
    return;
L_AC68:
    a = RAM(tmp_c7);
    if (a != 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(level_load_step);
    tmp = 0x08;
    c = (a >= tmp);
    z = (a == tmp);
    if (z)
        RAM(scroll_gate) = 0x1E;
    a = RAM(game_timer);
    a &= 0x01;
    y = a;
    if (RAM(ent_field_3c2 + y) == 0) {
        a = y;
        a ^= 0x01;
        y = a;
        a = RAM(ent_field_3c2 + y);
        if (a == 0) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
    }
    a = RAM(ent_timer_584 + y);
    a |= RAM(ent_field_548 + y);
    a |= RAM(unknown_04fd + y);
    if (a != 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(ent_state_575 + y);
    a |= RAM(ent_player_action + y);
    a |= RAM(unknown_0539 + y);
    if ((a & 0x80) != 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(ent_x + x);
    tmp = RAM(ent_x + y);
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    c = (sum < 0x100);
    a = (uint8_t)sum;
    tmp = 0x08;
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    if (a >= 0x10) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = RAM(level_load_step);
    if (a != 0x05) {
        a = RAM(unknown_00e5 + 5);
        if ((a & 0x80) != 0) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
        a = RAM(ent_x_hi + x);
        if (a >= 0x0F) {
            a = 0x48;
            if (a != 0)
                goto L_AC64;
        }
        a = RAM(joy_held + y);
        a &= 0x08;
        if (a == 0) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
        a = 0x22;
        if (a != 0)
            goto L_ACD4;
    }
    a = RAM(ent_y + y);
    if (a >= 0xA6) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    a = 0x42;
L_ACD4:
    if (a < RAM(ent_z + y)) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    RAM(ent_x + y) = RAM(ent_x + x);
    a = 0xFF;
    RAM(ent_timer_584 + y) = a;
    RAM(ent_hp + x) = a;
    a = x;
    RAM(ent_field_593 + y) = a;
    m->a = a; m->x = x; m->y = y;
}

/* load_entity_sprite_data_and_set_state (bank 4 $AD67-$ADFF) */
void b4_load_entity_sprite_data_and_set_state(M6 *m)
{
    uint8_t a, x = m->x, y, c = 0, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    do {
        y = RAM(ent_field_50c + x);
        if (((0x00 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xAE00 | ((0x00 + y) & 0xFF)));
        a = bus_read(m, (uint16_t)(0xAE00 + y));
        tmp = 0xFF;
        c = (a >= tmp);
        z = (a == tmp);
        if (!z)
            goto L_AD7D;
        a = 0x5F;
        x = 0x12;
        m->a = a; m->x = x; m->c = c; m->v = v;
        b4_invoke_player_1_input_handler(m);
        a = m->a; x = m->x; v = m->v;
        tmp = (uint8_t)(RAM(ent_field_50c + x) + 1);
        RAM(ent_field_50c + x) = tmp;
        z = (tmp == 0);
    } while (!z);
L_AD7D:
    tmp = 0x79;
    c = (a >= tmp);
    a = RAM(ent_x + x);
    x = 0x1A;
    if (!c) {
        x = 0x00;
        y = RAM(level_load_step);
        tmp = 0x05;
        c = (y >= tmp);
        z = (y == tmp);
        if (z)
            goto L_ADA2;
        x = 0x0D;
        tmp = 0x08;
        c = (y >= tmp);
        z = (y == tmp);
        if (z)
            goto L_ADA2;
        x = 0x34;
        y = RAM(unknown_0089);
        tmp = 0xB0;
        c = (y >= tmp);
        if (!c)
            goto L_ADA2;
        tmp = 0xB8;
        c = (y >= tmp);
        if (c)
            goto L_ADA2;
        x = 0x41;
    }
L_ADA2:
    if (((0xF3 + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xAC00 | ((0xF3 + x) & 0xFF)));
    tmp = bus_read(m, (uint16_t)(0xACF3 + x));
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    a = (uint8_t)sum;
    a >>= 1;
    a >>= 1;
    a >>= 1;
    if (((0xF2 + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xAC00 | ((0xF2 + x) & 0xFF)));
    y = bus_read(m, (uint16_t)(0xACF2 + x));
    RAM(unknown_00ac) = y;
    y = 0x04;
    RAM(ptr_a9_hi) = y;
    do {
        a &= 0x1F;
        if (((0xF5 + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xAC00 | ((0xF5 + x) & 0xFF)));
        a |= bus_read(m, (uint16_t)(0xACF5 + x));
        RAM(0x017B + y) = a;
        if (((0xF4 + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xAC00 | ((0xF4 + x) & 0xFF)));
        a = bus_read(m, (uint16_t)(0xACF4 + x));
        RAM(0x0176 + y) = a;
        a = RAM(0x017B + y);
        x++;
        x++;
        y--;
    } while ((y & 0x80) == 0);
    if (((0xF4 + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xAC00 | ((0xF4 + x) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xACF4 + x));
    RAM(ptr_ab) = a;
    x = RAM(player_1_input);
    y = RAM(ent_field_50c + x);
    RAM(ent_field_50c + x)++;
    if (((0x00 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xAE00 | ((0x00 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xAE00 + y));
    if (a != 0) {
        x = a;
        y = 0x00;
        do {
            if (((0x9F + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xAE00 | ((0x9F + x) & 0xFF)));
            a = bus_read(m, (uint16_t)(0xAE9F + x));
            RAM(player1_x_frac + y) = a;
            x++;
            y++;
        } while (y != 0x14);
        x = RAM(player_1_input);
        a = 0x85;
        RAM(ent_field_94 + 7) = a;
        m->a = a; m->x = x; m->y = y;
        return;
    }
    x = RAM(player_1_input);
    RAM(ent_field_50c + x) = a;
    if (((0x01 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xAE00 | ((0x01 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xAE01 + y));
    n = (a >> 7) & 1;
    RAM(ent_field_593 + x) = a;
    if (!n) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    RAM(ent_state_575 + x) = a;
    m->a = a; m->x = x; m->y = y;
}

/* sub_af7c (bank 4 $AF7C-$B053) */
void b4_build_stage4_chr_tile_buffer(M6 *m) {
    uint8_t ec = RAM(unknown_00ec);
    uint8_t eb = RAM(unknown_00eb);

    /* A = $EC - $EB, with C forced to 1 before SBC. */
    uint8_t diff = (uint8_t)(ec - eb);
    uint8_t add;
    if (diff == 0) {
        add = 0x00;
    } else {
        /* ROL carry-out is bit 7 of the difference. */
        add = (diff & 0x80) ? 0x02 : 0xFE;
    }

    /* Two separate 8-bit adds; the carry between them is cleared. */
    uint8_t low = (uint8_t)(ec + add);
    RAM(unknown_00ec) = low;
    uint8_t high = (uint8_t)(low + RAM(0xC4));
    RAM(0xC4) = high;

    uint8_t y = (uint8_t)((high >> 4) & 0x03);

    RAM(unknown_00eb) = 0x10;
    RAM(ptr_1f) = bus_read(m, (uint16_t)(0xB054 + y));
    RAM(ptr_1f_hi) = bus_read(m, (uint16_t)(0xB058 + y));

    /* Copy 0xB0 bytes from the indirect pointer into $0680-$072F. */
    uint8_t x = 0x00;
    while (x != 0xB0) {
        for (uint8_t i = 0; i < 4; i++) {
            uint8_t off = (uint8_t)(x + i);
            uint16_t base = (uint16_t)RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8);
            uint16_t addr = (uint16_t)(base + off);
            uint8_t val;
            if (addr >= 0x0800) {
                val = bus_read(m, addr);
            } else {
                val = RAM(addr);
            }
            RAM((uint16_t)(0x0680 + x + i)) = val;
        }
        x = (uint8_t)(x + 4);
    }

    uint8_t timer = RAM(game_timer);
    uint8_t y2 = (uint8_t)(((timer >> 2) & 0x03) << 3);

    /* Fill six 8-byte columns at $0730,$0738,$0740,$0748,$0750,$0758. */
    RAM(zp_temp_1b) = 0x08;
    x = 0x30;
    while (x != 0x38) {
        RAM((uint16_t)(0x0700 + x)) = bus_read(m, (uint16_t)(0xB334 + y2));
        RAM((uint16_t)(0x0708 + x)) = bus_read(m, (uint16_t)(0xB335 + y2));
        RAM((uint16_t)(0x0710 + x)) = bus_read(m, (uint16_t)(0xB336 + y2));
        RAM((uint16_t)(0x0718 + x)) = bus_read(m, (uint16_t)(0xB337 + y2));
        RAM((uint16_t)(0x0720 + x)) = bus_read(m, (uint16_t)(0xB338 + y2));
        RAM((uint16_t)(0x0728 + x)) = bus_read(m, (uint16_t)(0xB339 + y2));
        x++;
        RAM(zp_temp_1b) = (uint8_t)(RAM(zp_temp_1b) - 1);
    }

    RAM(0x0760) = 0xFF;
    RAM(0x0768) = 0xFF;
    RAM(0x0769) = 0xFF;
    RAM(0x0767) = 0xFF;
    RAM(unknown_076f) = 0xFF;
    RAM(0x0761) = 0x00;
    RAM(0x0762) = 0x00;
    RAM(0x076A) = 0x00;

    /* Fill $0770-$077F. */
    uint8_t y3 = (uint8_t)(y2 << 1);
    RAM(zp_temp_1b) = 0x10;
    x = 0x70;
    while (x != 0x80) {
        RAM((uint16_t)(0x0700 + x)) = bus_read(m, (uint16_t)(0xB354 + y3));
        y3++;
        x++;
        RAM(zp_temp_1b) = (uint8_t)(RAM(zp_temp_1b) - 1);
    }

    /* Fill $0763-$0766 and $076B-$076E. */
    uint8_t y4 = (uint8_t)((timer >> 2) & 0x07);
    uint8_t a = 0x00;
    x = 0x60;
    do {
        a = bus_read(m, (uint16_t)(0xB05C + y4));
        RAM((uint16_t)(0x0703 + x)) = a;

        a = bus_read(m, (uint16_t)(0xB068 + y4));
        RAM((uint16_t)(0x070B + x)) = a;

        y4++;
        x++;
    } while (x != 0x64);

    m->a = a;
    m->x = x;
    m->y = y4;

    /* Final flags are from CMP X, #$64 with X = $64. */
    m->c = 1;
    m->z = 1;
    m->n = 0;
    m->v = 0;
#ifdef BTDD_M15_API_H
    m15_delay_cycles(m, 3769);
#endif
}

/* sub_b3a0 (bank 4 $B3A0-$B3C8) */
void b4_center_players_y_and_nudge_camera_x(M6 *m) {
    uint8_t timer = RAM(game_timer) & 0x03;

    /* Only run on every 4th game timer tick. */
    if (timer != 0) {
        m->a = timer;
        m->z = 0;
        m->n = 0;
        return;
    }

    uint8_t x;
    uint8_t a;
    uint8_t last_y;

    /* Move both entity Y values one step toward $C8. */
    for (x = 1; x != 0xFF; x--) {
        last_y = RAM(ent_y + x);

        if (last_y == 0xC8) {
            a = last_y;
        } else if (last_y >= 0xC8) {
            /* CMP carry is 1, so ADC adds $FE + 1. */
            a = (uint8_t)(last_y - 1);
            RAM(ent_y + x) = a;
        } else {
            /* CMP carry is 0, so ADC adds $01. */
            a = (uint8_t)(last_y + 1);
            RAM(ent_y + x) = a;
        }
    }

    m->x = 0xFF;

    /* Final carry/V come from the last entity compare/ADC. */
    m->c = (last_y >= 0xC8) ? 1 : 0;
    m->v = (last_y == 0x7F) ? 1 : 0;

    /* Advance the camera X coordinate by one. */
    uint8_t lo = RAM(camera_x_lo);
    m->a = lo;

    if (lo == 0) {
        m->z = 1;
        m->n = 0;
        return;
    }

    uint8_t new_lo = (uint8_t)(lo + 1);
    RAM(camera_x_lo) = new_lo;

    if (new_lo != 0) {
        m->z = 0;
        m->n = (new_lo & 0x80) ? 1 : 0;
        return;
    }

    uint8_t hi = RAM(camera_x_hi);
    uint8_t new_hi = (uint8_t)(hi + 1);
    RAM(camera_x_hi) = new_hi;

    m->z = (new_hi == 0) ? 1 : 0;
    m->n = (new_hi & 0x80) ? 1 : 0;
}

/* update_camera_x_hi_and_scroll (bank 4 $B3C9-$B3F4) */
void b4_update_camera_x_hi_and_scroll(M6 *m) {
    b4_e_b622(m);

    // Select table offset based on level load step
    uint8_t y = (RAM(level_load_step) == 6) ? 6 : 5;

    // Check first ROM table entry against camera high byte
    uint8_t val = bus_read(m, 0xB393 + y) ^ RAM(camera_x_hi);

    if (val == 0) {
        // Match found: increment camera high byte and clear low byte
        RAM(camera_x_hi) = (RAM(camera_x_hi) + 1) & 0xFF;
        RAM(camera_x_lo) = 0;
    } else {
        // No match: check second ROM table entry
        val = bus_read(m, 0xB399 + y) ^ RAM(camera_x_hi);
        if (val == 0) {
            RAM(camera_x_lo) = 0;
        }
    }

    m->a = val;
    m->y = y;
}

/* clamp_stage2_ship_camera_x (bank 4 $B3F5-$B427) */
void b4_clamp_stage2_ship_camera_x(M6 *m)
{
    uint8_t a, y = m->y, c = 0, tmp;
L_B3F5:
    if ((RAM(camera_x_lo) & 0x80) != 0) {
        a = 0xA0;
        if (a != 0)
            goto L_B3FF;
L_B3FD:
        a = 0x10;
L_B3FF:
        tmp = RAM(camera_x_lo);
        c = (a >= tmp);
        if (c) {
            m->a = a; m->y = y;
            return;
        }
        if (!c)
            goto L_B425;
        a = RAM(camera_x_hi);
        if (a == 0x03)
            goto L_B41F;
        if (a == 0x06)
            goto L_B3F5;
        a ^= 0x02;
        if (a == 0)
            goto L_B3FD;
        a ^= 0x07;
        if (a != 0) {
            m->a = a; m->y = y;
            return;
        }
        y = RAM(camera_x_lo);
        if ((y & 0x80) == 0)
            goto L_B3FD;
        RAM(camera_x_lo) = a;
        RAM(camera_x_hi)++;
    }
L_B41F:
    a = 0x10;
    if (a < RAM(camera_x_lo)) {
        m->a = a; m->y = y;
        return;
    }
L_B425:
    RAM(camera_x_lo) = a;
    m->a = a; m->y = y;
}

/* update_stage2_ship_camera_x_and_call_handlers (bank 4 $B465-$B4A7) */
void b4_update_stage2_ship_camera_x_and_call_handlers(M6 *m)
{
    uint8_t a, x = m->x, y, c = 0, z = 0, n = 0, v = m->v, tmp;
    y = RAM(camera_x_hi);
    tmp = 0x06;
    c = (y >= tmp);
    if (!c) {
        if ((RAM(unknown_003a) & 0x80) == 0)
            goto L_B47A;
        a = RAM(camera_x_lo);
        a ^= 0x10;
        if (a != 0) {
            if (((0x61 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xB400 | ((0x61 + y) & 0xFF)));
            a = bus_read(m, (uint16_t)(0xB461 + y));
        }
        RAM(unknown_00e4) = a;
    }
L_B47A:
    a = RAM(camera_x_hi);
    if (a != 0) {
        tmp = 0x05;
        c = (a >= tmp);
        z = (a == tmp);
        n = (((uint8_t)(a - tmp)) >> 7) & 1;
        if (!z)
            goto L_B4A2;
        a = RAM(ent_timer_584);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (z)
            goto L_B4A2;
        a = RAM(stage2_ship_camera_x);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (z)
            goto L_B4A2;
    }
    a = RAM(stage2_ship_camera_x);
    a |= RAM(ent_timer_584);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!z) {
        a = RAM(game_timer);
        tmp = (uint8_t)((a >> 1) | (c << 7));
        c = a & 1;
        a = tmp;
        if (c) {
            m->a = a; m->x = x; m->y = y;
            return;
        }
        a = RAM(camera_x_lo);
        tmp = 0x10;
        c = (a >= tmp);
        z = (a == tmp);
        n = (((uint8_t)(a - tmp)) >> 7) & 1;
        if (c)
            goto L_B4A2;
        RAM(camera_x_lo)++;
        m->a = a; m->x = x; m->y = y;
        return;
    }
L_B4A2:
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b4_e_b622(m);
    a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    jump_to(m, 0xB405);
}

/* sub_b4a8 (bank 4 $B4A8-$B50E) */
void b4_update_stage3_hoverbike_accel_scroll(M6 *m)
{
    uint8_t low  = RAM(ent_stage_2_timer);
    uint8_t high = RAM(unknown_00cb);

    /* Decrement the $CA:$CB timer by 5, saturating at 0. */
    uint8_t new_low = (uint8_t)(low - 5);
    RAM(ent_stage_2_timer) = new_low;

    uint8_t high_result;
    if (low >= 5) {
        high_result = high;
    } else if (high != 0) {
        high_result = (uint8_t)(high - 1);
    } else {
        high_result = 0;
        RAM(ent_stage_2_timer) = 0;
    }
    RAM(unknown_00cb) = high_result;

    uint8_t x = high_result;
    uint8_t a = (uint8_t)(x ^ RAM(zp_temp_1b));

    if (a == 0) {
        RAM(ent_stage_2_timer) = 0;
    }

    /* Add the 16-bit value X:CA into the two indexed entity blocks. */
    for (uint8_t y = 2; y != 0; --y) {
        uint8_t carry = 0;

        uint8_t val = RAM(unknown_0448 + y);
        uint16_t sum = (uint16_t)val + RAM(ent_stage_2_timer);
        val = (uint8_t)sum;
        RAM(unknown_0448 + y) = val;
        carry = (uint8_t)(sum >> 8);

        val = x;
        sum = (uint16_t)val + RAM(0x03FD + y) + carry;
        val = (uint8_t)sum;
        RAM(0x03FD + y) = val;
        carry = (uint8_t)(sum >> 8);

        val = RAM(0x03EE + y);
        sum = (uint16_t)val + carry;
        val = (uint8_t)sum;
        RAM(0x03EE + y) = val;
    }

    /* Final 8-bit addition into $CC. */
    uint8_t ca = RAM(ent_stage_2_timer);
    uint8_t cc = RAM(0xCC);
    uint16_t sum = (uint16_t)ca + cc;
    uint8_t res = (uint8_t)sum;
    RAM(0xCC) = res;

    m->a = res;
    m->x = x;
    m->y = 0;
    m->c = (uint8_t)(sum >> 8);
    m->z = (res == 0) ? 1 : 0;
    m->n = (res & 0x80) ? 1 : 0;
    m->v = (((uint8_t)(~(ca ^ cc)) & (ca ^ res)) & 0x80) ? 1 : 0;

    b4_e_b6ff(m);
}

/* loc_b50f (bank 4 $B50F-$B50F) */
void b4_stage2_camera_noop_rts(M6 *m) {
    return;
}

/* sub_b618 (bank 4 $B618-$B713) */
void b4_follow_players_horizontal_camera(M6 *m)
{
}

/* loc_b714 (bank 4 $B714-$B72E) */
void b4_update_stage4_space_camera_scroll(M6 *m)
{
    uint8_t a, x, y, c = m->c, z = 0, n = 0, v = m->v;
    RAM(0xF8) = RAM(camera_x_lo);
    a = RAM(ent_player_dir + 2);
    m->a = a; m->c = c; m->v = v;
    b4_sub_b75d(m);
    a = m->a; c = m->c; v = m->v;
    y = 0x00;
    x = RAM(ent_field_5a2 + 2);
    if ((x & 0x80) == 0) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b4_update_stage4_space_entity_y_from_camera(m);
        return;
    }
    y--;
    a = RAM(camera_y_hi);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!n) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xB749);
        return;
    }
    a = RAM(unknown_03e2);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!n) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        jump_to(m, 0xB749);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->v = v;
    b4_loc_b72f(m);
}

/* loc_b72f (bank 4 $B72F-$B736) */
void b4_clamp_stage4_camera_y_min(M6 *m)
{
    uint8_t a, c = 0, z = 0, n = 0, tmp;
    a = RAM(camera_y_lo);
    tmp = 0xDA;
    c = (a >= tmp);
    z = (a == tmp);
    n = (((uint8_t)(a - tmp)) >> 7) & 1;
    if (!c) {
        m->a = a; m->c = c; m->z = z; m->n = n;
        b4_e_b74d(m);
        return;
    }
    if (c) {
        m->a = a; m->c = c; m->z = z; m->n = n;
        b4_e_b749(m);
        return;
    }
    m->a = a; m->c = c;
    b4_update_stage4_space_entity_y_from_camera(m);
}

/* update_stage4_space_entity_y_from_camera (bank 4 $B737-$B75C) */
void b4_update_stage4_space_entity_y_from_camera(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    unsigned sum;
    a = RAM(camera_y_hi);
    z = (a == 0);
    n = (a >> 7) & 1;
    if (!n) {
        a = RAM(unknown_03e2);
        z = (a == 0);
        n = (a >> 7) & 1;
        if (!n)
            goto L_B749;
        a = x;
        z = (a == 0);
        n = (a >> 7) & 1;
        if (n)
            goto L_B749;
        a = RAM(camera_y_lo);
        tmp = 0x43;
        c = (a >= tmp);
        z = (a == tmp);
        n = (((uint8_t)(a - tmp)) >> 7) & 1;
        if (c)
            goto L_B74D;
    }
L_B749:
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b4_e_b8d5(m);
    a = m->a; x = m->x; y = m->y;
    m->a = a; m->x = x; m->y = y;
    return;
L_B74D:
    a = x;
    tmp = RAM(player1_y);
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(player1_y) = a;
    a = y;
    tmp = RAM(ent_y_hi + 2);
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    RAM(ent_y_hi + 2) = a;
    m->a = a; m->x = x; m->y = y;
}

/* sub_b75d (bank 4 $B75D-$B76D) */
void b4_add_camera_x_signed_delta(M6 *m) {
    uint8_t y = (m->a >= 0x80) ? 0xFF : 0;
    uint8_t c = 0;
    uint8_t lo = RAM(camera_x_lo);
    uint8_t hi = RAM(camera_x_hi);
    
    uint8_t sum_lo = m->a + lo;
    c = (sum_lo < lo) ? 1 : 0;
    uint8_t sum_hi = y + hi + c;
    
    RAM(camera_x_lo) = sum_lo;
    RAM(camera_x_hi) = sum_hi;
    
    m->a = sum_hi;
    m->y = y;
    
    b4_sub_b76e(m);
    return;
}

/* sub_b76e (bank 4 $B76E-$B789) */
void b4_check_players_left_edge_camera_push(M6 *m)
{
}

/* sub_b78a (bank 4 $B78A-$B856) */
void b4_update_stage_camera_and_scroll(M6 *m) {
    b4_loc_b510(m);
}

/* clamp_stage1_ship_camera_x (bank 4 $B857-$B880) */
void b4_clamp_stage1_ship_camera_x(M6 *m) {
    uint8_t y = RAM(level_load_step);
    uint8_t a = RAM(0xA7);
    uint8_t cmp_val = bus_read(m, 0xB880 + y);
    
    if (a < cmp_val) {
        a = cmp_val;
        RAM(0xA7) = cmp_val;
    }
    
    y = RAM(0xA7);
    if (y == 0) {
        m->a = a;
        m->y = y;
        m->z = 1;
        m->n = 0;
        return;
    }

    uint8_t lo = RAM(camera_x_lo);
    uint8_t hi = RAM(camera_x_hi);
    uint8_t b1 = bus_read(m, 0xB890 + y);
    uint8_t b2 = bus_read(m, 0xB88F + y);

    // 16-bit subtraction: (hi << 8 | lo) - (b2 << 8 | b1)
    // Returns early if the camera X is less than the ROM value (borrow out)
    unsigned sub_lo = (unsigned)lo - b1;
    uint8_t c_lo = (sub_lo < 0x100u) ? 1u : 0u;
    unsigned sub_hi = (unsigned)hi - b2 - (unsigned)(1u - c_lo);
    uint8_t c_hi = (sub_hi < 0x100u) ? 1u : 0u;
    uint8_t res_hi = (uint8_t)sub_hi;
    if (!c_hi) {
        m->a = res_hi;
        m->y = y;
        m->c = 0;
        m->z = (res_hi == 0);
        m->n = (res_hi >> 7) & 1u;
        return;
    }

    uint8_t v = bus_read(m, 0xB891 + y);
    RAM(pointer_pair_a7_hi) = v;
    y += 3;
    RAM(0xA7) = y;
    m->a = v;
    m->y = y;
    m->c = 1;
    m->z = (y == 0);
    m->n = (y >> 7) & 1u;
}

/* sub_b8d1 (bank 4 $B8D1-$B8F8) */
void b4_add_camera_y_signed_delta(M6 *m) {
    m->x = 0xFF;
    m->y = 0xFF;

    uint8_t lo = RAM(camera_y_lo);
    m->a = 0xFF + lo;
    uint8_t c_lo = (m->a < lo);
    RAM(camera_y_lo) = m->a;

    uint8_t hi = RAM(camera_y_hi);
    m->a = 0xFF + hi + c_lo;
    RAM(camera_y_hi) = m->a;

    // clc
    // txa
    m->a = 0xFF;
    uint8_t val = RAM(unknown_0089);
    m->a += val;
    uint8_t c1 = (m->a < val);

    // cmp #$F0 / bcc @LB8F6
    if (m->a < 0xF0) {
        // branch taken, skip adjustment
    } else {
        // sbc #$10
        uint8_t a_before = m->a;
        m->a -= 0x10;
        if (!c1) m->a--;
        // c2 is the carry flag after sbc #$10
        uint8_t c2 = (a_before >= 0x10) && (c1 || a_before >= 0x11);

        // bcs @LB8F6
        if (c2) {
            // branch taken, skip further adjustment
        } else {
            // @LB8EE: adc $89 (carry is 0)
            m->a += val;
            // cmp #$F0 / bcc @LB8F6
            if (m->a < 0xF0) {
                // branch taken
            } else {
                // adc #$0F
                m->a += 0x0F;
            }
        }
    }

    RAM(unknown_0089) = m->a;
}

/* load_stage5_entity_tile_data (bank 4 $B8F9-$B932) */
void b4_load_stage5_entity_tile_data(M6 *m) {
    uint8_t a = RAM(level_load_step);
    uint8_t x = m->x;
    uint8_t y = m->y;

    if (a == 0x08) {
        b4_sub_b947(m);
        return;
    }
    if (a != 0x02) {
        m->a = a;
        m->x = x;
        m->y = y;
        return;
    }

    // Clear PPU IRQ flag and set address to $1770
    bus_read(m, 0x2002);
    bus_write(m, 0x2006, 0x17);
    bus_write(m, 0x2006, 0x70);
    bus_read(m, 0x2007);

    // Read scatter indices from ROM and copy 8 bytes from PPU per index
    for (y = 0x70; y != 0x84; y++) {
        x = bus_read(m, 0xB8C3 + y);
        for (int i = 0; i < 8; i++) {
            a = bus_read(m, 0x2007);
            RAM(0x0640 + x) = a;
            x++;
        }
    }

    // Copy 98 bytes from ROM table to RAM $0720
    y = 0x61;
    do {
        a = bus_read(m, 0xBC47 + y);
        RAM(unknown_0720 + y) = a;
        y--;
    } while ((y & 0x80) == 0);

    m->a = a;
    m->x = x;
    m->y = y;
}

/* load_stage5_entity_metasprite_data (bank 4 $B947-$B978) */
void b4_load_stage5_entity_metasprite_data(M6 *m) {
    uint8_t x = 0;
    uint8_t y = 0;
    uint8_t a = 0;

    RAM(ptr_1f) = 0;
    RAM(ptr_1f_hi) = 6;

    for (int i = 0; i < 34; i++) {
        uint16_t dest = (uint16_t)RAM(ptr_1f_hi) << 8 | RAM(ptr_1f);
        // Copy 13 bytes from ROM to the current destination pointer
        for (y = 0; y < 13; y++) {
            a = bus_read(m, 0xB97A + y);
            RAM(dest + y) = a;
        }

        x++;
        if (x == 0x22) {
            b4_load_metasprite_b987(m);
            return;
        }

        y = 0;
        if (x == 0x0F) {
            RAM(ptr_1f)++;
        }

        // Advance destination pointer by 0x0B, handling 8-bit carry
        uint8_t new_lo = RAM(ptr_1f) + 0x0B;
        uint8_t carry = (new_lo < RAM(ptr_1f));
        RAM(ptr_1f) = new_lo;
        if (carry) {
            RAM(ptr_1f_hi)++;
        }
    }

    m->a = a;
    m->x = x;
    m->y = y;
    b4_load_metasprite_b987(m);
}

/* process_entity_render_data (bank 4 $C4C1-$C596) */
void b4_process_entity_render_data(M6 *m)
{
    uint8_t a, x = m->x, y, c = m->c, z = 0, n = 0, v = m->v, tmp;
    uint16_t ea;
    unsigned sum;
    uint8_t stk[16];
    int sp = 0;
    y = RAM(zp_temp_1b);
    if (((0xD5 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xC800 | ((0xD5 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xC8D5 + y));
    RAM(ptr_23) = a;
    if (((0xD6 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xC800 | ((0xD6 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xC8D6 + y));
    RAM(ptr_23_hi) = a;
    y = 0x00;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b4_sub_c59c(m);
    a = m->a; x = m->x; v = m->v;
    y = RAM(zp_temp_1b);
    tmp = 0x34;
    c = (y >= tmp);
    z = (y == tmp);
    n = (((uint8_t)(y - tmp)) >> 7) & 1;
    if (!c) {
        tmp = 0x29;
        c = (y >= tmp);
        z = (y == tmp);
        n = (((uint8_t)(y - tmp)) >> 7) & 1;
        if (!c) {
            tmp = 0x20;
            c = (y >= tmp);
            z = (y == tmp);
            n = (((uint8_t)(y - tmp)) >> 7) & 1;
            if (c)
                goto L_C4E3;
        }
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b4_clear_ppu_background_to_zero(m);
        a = m->a; x = m->x; y = m->y; c = m->c; z = m->z; n = m->n; v = m->v;
    }
L_C4E3:
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b4_update_oam_dma_data(m);
    c = m->c; v = m->v;
    do {
        y = 0x04;
        ea = (uint16_t)((RAM(ptr_23) | ((uint16_t)RAM(ptr_23_hi) << 8)) + y);
        if ((ea >> 8) != RAM(ptr_23_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_23_hi) << 8) | (ea & 0xFF)));
        a = bus_read(m, ea);
        RAM(ptr_1f) = a;
        y++;
        ea = (uint16_t)((RAM(ptr_23) | ((uint16_t)RAM(ptr_23_hi) << 8)) + y);
        if ((ea >> 8) != RAM(ptr_23_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_23_hi) << 8) | (ea & 0xFF)));
        a = bus_read(m, ea);
        RAM(ptr_1f_hi) = a;
        y++;
        ea = (uint16_t)((RAM(ptr_23) | ((uint16_t)RAM(ptr_23_hi) << 8)) + y);
        if ((ea >> 8) != RAM(ptr_23_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_23_hi) << 8) | (ea & 0xFF)));
        a = bus_read(m, ea);
        a &= 0x10;
        a |= 0x04;
        x = a;
        (void)bus_read(m, (uint16_t)(0xFF00 | ((0xB3 + x) & 0xFF)));
        bus_write(m, (uint16_t)(0xFFB3 + x), a);
        RAM(tmp_34) = a;
        ea = (uint16_t)((RAM(ptr_23) | ((uint16_t)RAM(ptr_23_hi) << 8)) + y);
        if ((ea >> 8) != RAM(ptr_23_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_23_hi) << 8) | (ea & 0xFF)));
        a = bus_read(m, ea);
        a &= 0x23;
        bus_write(m, 0x2006, a);
        y++;
        ea = (uint16_t)((RAM(ptr_23) | ((uint16_t)RAM(ptr_23_hi) << 8)) + y);
        if ((ea >> 8) != RAM(ptr_23_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_23_hi) << 8) | (ea & 0xFF)));
        a = bus_read(m, ea);
        z = (a == 0);
        n = (a >> 7) & 1;
        bus_write(m, 0x2006, a);
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b4_sub_c61a(m);
        x = m->x; y = m->y; c = m->c; v = m->v;
        a = y;
        stk[sp++] = a;
        bus_write(m, 0x2006, 0x23);
        y = 0x08;
        ea = (uint16_t)((RAM(ptr_23) | ((uint16_t)RAM(ptr_23_hi) << 8)) + y);
        if ((ea >> 8) != RAM(ptr_23_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_23_hi) << 8) | (ea & 0xFF)));
        a = bus_read(m, ea);
        a |= 0xC0;
        bus_write(m, 0x2006, a);
        a = stk[--sp];
        y = a;
        z = (y == 0);
        n = (y >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b4_sub_c5fe(m);
        x = m->x;
        y = 0x08;
        ea = (uint16_t)((RAM(ptr_23) | ((uint16_t)RAM(ptr_23_hi) << 8)) + y);
        if ((ea >> 8) != RAM(ptr_23_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_23_hi) << 8) | (ea & 0xFF)));
        a = bus_read(m, ea);
        if ((a & 0x80) == 0)
            goto L_C538;
        a = 0x05;
        tmp = RAM(ptr_23);
        sum = (unsigned)a + tmp;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        RAM(ptr_23) = a;
        a = RAM(ptr_23_hi);
        tmp = 0x00;
        sum = (unsigned)a + tmp + c;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        z = (a == 0);
        RAM(ptr_23_hi) = a;
    } while (!z);
L_C538:
    y++;
    do {
        do {
            do {
                a = y;
                tmp = RAM(ptr_23);
                sum = (unsigned)a + tmp;
                c = (sum > 0xFF);
                a = (uint8_t)sum;
                RAM(ptr_23) = a;
                a = RAM(ptr_23_hi);
                tmp = 0x00;
                sum = (unsigned)a + tmp + c;
                v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
                a = (uint8_t)sum;
                RAM(ptr_23_hi) = a;
                y = 0x00;
                ea = (uint16_t)((RAM(ptr_23) | ((uint16_t)RAM(ptr_23_hi) << 8)) + y);
                if ((ea >> 8) != RAM(ptr_23_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_23_hi) << 8) | (ea & 0xFF)));
                a = bus_read(m, ea);
                c = (a >> 7) & 1;
                a = (uint8_t)(a << 1);
                z = (a == 0);
                if (z)
                    goto L_C56D;
                RAM(zp_temp_1b) = a;
                if (!c)
                    goto L_C564;
                tmp = 0x3F;
                c = (a >= tmp);
                z = (a == tmp);
                n = (((uint8_t)(a - tmp)) >> 7) & 1;
                if (!c)
                    goto L_C55D;
                y = 0x01;
                z = (y == 0);
                n = (y >> 7) & 1;
                m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
                b4_sub_c597(m);
                a = m->a; x = m->x; c = m->c; v = m->v;
                y = 0x01;
                z = (y == 0);
                n = (y >> 7) & 1;
            } while (!z);
L_C55D:
            m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
            b4_sub_802b(m);
            a = m->a; x = m->x; c = m->c; v = m->v;
            y = 0x01;
        } while (y != 0);
L_C564:
        y = 0x07;
        z = (y == 0);
        n = (y >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b4_sub_c597(m);
        a = m->a; x = m->x; c = m->c; v = m->v;
        y = 0x01;
    } while (y != 0);
L_C56D:
    if (c) {
        RAM(unknown_0096) = a;
        RAM(ptr_21) = a;
        RAM(ptr_26) = a;
        RAM(ptr_26_hi) = a;
        RAM(tmp_1c) = a;
        y++;
        ea = (uint16_t)((RAM(ptr_23) | ((uint16_t)RAM(ptr_23_hi) << 8)) + y);
        if ((ea >> 8) != RAM(ptr_23_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_23_hi) << 8) | (ea & 0xFF)));
        a = bus_read(m, ea);
        x = a;
        y++;
        ea = (uint16_t)((RAM(ptr_23) | ((uint16_t)RAM(ptr_23_hi) << 8)) + y);
        if ((ea >> 8) != RAM(ptr_23_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_23_hi) << 8) | (ea & 0xFF)));
        a = bus_read(m, ea);
        RAM(tmp_1d) = a;
        y++;
        ea = (uint16_t)((RAM(ptr_23) | ((uint16_t)RAM(ptr_23_hi) << 8)) + y);
        if ((ea >> 8) != RAM(ptr_23_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_23_hi) << 8) | (ea & 0xFF)));
        a = bus_read(m, ea);
        RAM(tmp_92) = a;
        y++;
        ea = (uint16_t)((RAM(ptr_23) | ((uint16_t)RAM(ptr_23_hi) << 8)) + y);
        if ((ea >> 8) != RAM(ptr_23_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_23_hi) << 8) | (ea & 0xFF)));
        a = bus_read(m, ea);
        RAM(ptr_1f) = a;
        y++;
        ea = (uint16_t)((RAM(ptr_23) | ((uint16_t)RAM(ptr_23_hi) << 8)) + y);
        if ((ea >> 8) != RAM(ptr_23_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_23_hi) << 8) | (ea & 0xFF)));
        a = bus_read(m, ea);
        z = (a == 0);
        n = (a >> 7) & 1;
        m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
        b4_draw_metasprite(m);
        x = m->x; y = m->y;
    }
    a = 0x06;
    RAM(tmp_34) = a;
    m->a = a; m->x = x; m->y = y;
}

/* sub_c597 (bank 4 $C597-$C59B) */
void b4_far_call_slot03_helper_b4(M6 *m) {
    // Select bank-switching mode index 3.
    m->x = 3;
    // Transfer control to the bank-switching handler at $FFCB.
    b4_sub_ffcb(m);
    return;
}

/* sub_c59c (bank 4 $C59C-$C5BD) */
void b4_load_bg_and_sprite_palettes_from_ptr23(M6 *m)
{
    uint8_t a = m->a, x, y, c = m->c, z = 0, n = 0, v = m->v;
    uint16_t ea;
    x = 0x00;
    y = 0x00;
    z = (y == 0);
    n = (y >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b4_e_c5a5(m);
    x = m->x;
    y = 0x02;
    ea = (uint16_t)((RAM(ptr_23) | ((uint16_t)RAM(ptr_23_hi) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_23_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_23_hi) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    RAM(ptr_1f) = a;
    y++;
    ea = (uint16_t)((RAM(ptr_23) | ((uint16_t)RAM(ptr_23_hi) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_23_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_23_hi) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    RAM(ptr_1f_hi) = a;
    y = 0x00;
    do {
        ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
        if ((ea >> 8) != RAM(ptr_1f_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_1f_hi) << 8) | (ea & 0xFF)));
        a = bus_read(m, ea);
        RAM((uint8_t)(ent_field_005b + x)) = a;
        RAM(unknown_0684 + x) = a;
        x++;
        y++;
    } while (y < 0x10);
    m->a = a; m->x = x; m->y = y;
}

/* clear_ppu_background_to_zero (bank 4 $C5C4-$C5EA) */
void b4_clear_ppu_background_to_zero(M6 *m) {
    bus_read(m, 0x2002);
    m->a = 0x14;
    bus_write(m, 0xFFC7, m->a);
    b4_e_c5d4(m);
    
    m->a = 0x04;
    bus_write(m, 0xFFB7, m->a);
    
    m->a = 0x20;
    bus_write(m, 0x2006, m->a);
    m->a = 0x00;
    bus_write(m, 0x2006, m->a);
    
    m->x = m->a;
    m->y = 4;
    
    for (;;) {
        bus_write(m, 0x2007, m->a);
        m->x--;
        if (m->x != 0) continue;
        m->y--;
        if (m->y != 0) continue;
        break;
    }
}

/* update_oam_dma_data (bank 4 $C5EB-$C5FD) */
void b4_update_oam_dma_data(M6 *m) {
    uint8_t idx = 0;
    uint8_t fill_val = 0xF8;

    // Fill 248 bytes of the OAM buffer with 0xF8
    do {
        RAM(oam_buffer + idx) = fill_val;
        idx++;
    } while (idx != 0);

    // Set OAM address register to 0
    bus_write(m, 0x2003, 0);

    // Trigger 256-byte OAM DMA transfer
    bus_write(m, 0x4014, 0x02);
}

/* sub_c5fe (bank 4 $C5FE-$C619) */
void b4_decode_nametable_rle_header_nibble(M6 *m) {
    uint16_t ptr = RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f + 1) << 8);
    uint8_t y = m->y;

    uint16_t ea = ptr + y;
    uint8_t val;

    // Handle page crossing for (ptr),y addressing
    if ((ea ^ ptr) & 0x100) bus_read(m, (uint16_t)(ea ^ 0x100));
    val = bus_read(m, ea);

    if (val == 0) {
        m->y = y;
        return;
    }

    uint8_t high = val >> 4;
    RAM(zp_temp_1b) = high;
    RAM(tmp_1c) = (high - 1) ^ 7;
    RAM(tmp_1d) = val & 0x0F;

    y++;
    m->y = y;

    b4_e_c62f(m);
    return;
}

/* sub_c61a (bank 4 $C61A-$C690) */
void b4_decode_nametable_rle_block_to_ppudata(M6 *m)
{
    uint8_t a, x, y, c = 0, z = 0, n = 0, tmp;
    uint16_t ea;
    unsigned sum;
    y = 0x00;
    ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
    a = bus_read(m, ea);
    RAM(zp_temp_1b) = a;
    a &= 0x7F;
    a = (uint8_t)(a - 0x01);
    a ^= 0x1F;
    RAM(tmp_1c) = a;
    y++;
    ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
    a = bus_read(m, ea);
    RAM(tmp_1d) = a;
    y++;
    x = RAM(zp_temp_1b);
    RAM(tmp_1e) = x;
L_C633:
    RAM(ptr_26_hi) = 0x00;
    ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
    a = bus_read(m, ea);
    tmp = 0x40;
    c = (a >= tmp);
    if (c) {
        a &= 0x3F;
        RAM(ptr_26) = a;
        ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
        a = bus_read(m, ea);
        tmp = (uint8_t)((a << 1) | c);
        c = (a >> 7) & 1;
        a = tmp;
        a = RAM(ptr_26);
        if (!c) {
            RAM(ptr_26_hi)--;
            RAM(ptr_26_hi)--;
        }
        RAM(ptr_26_hi)++;
    }
    RAM(ptr_26) = a;
    y++;
L_C651:
    ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
    a = bus_read(m, ea);
    y++;
L_C654:
    do {
        bus_write(m, 0x2007, a);
        a = (uint8_t)(a + RAM(ptr_26_hi));
        tmp = (uint8_t)(RAM(tmp_1e) - 1);
        RAM(tmp_1e) = tmp;
        z = (tmp == 0);
        if (z) {
            tmp = (uint8_t)(RAM(tmp_1d) - 1);
            RAM(tmp_1d) = tmp;
            z = (tmp == 0);
            if (z) {
                m->a = a; m->x = x; m->y = y;
                return;
            }
            RAM(zp_cur_atk_id) = a;
            a = y;
            tmp = RAM(ptr_1f);
            sum = (unsigned)a + tmp;
            c = (sum > 0xFF);
            a = (uint8_t)sum;
            RAM(ptr_1f) = a;
            if (c)
                RAM(ptr_1f_hi)++;
            y = 0x00;
            x = RAM(tmp_1c);
            if (x != 0) {
                do {
                    (void)bus_read(m, 0x2007);
                    x--;
                } while (x != 0);
            }
            a = RAM(zp_cur_atk_id);
            x = RAM(zp_temp_1b);
            RAM(tmp_1e) = x;
        }
        tmp = (uint8_t)(RAM(ptr_26) - 1);
        RAM(ptr_26) = tmp;
        z = (tmp == 0);
        if (z)
            goto L_C633;
        x = RAM(ptr_26_hi);
        z = (x == 0);
        n = (x >> 7) & 1;
        if (z)
            goto L_C651;
    } while (!n);
    a = (uint8_t)(a + 0x01);
    goto L_C654;
    m->a = a; m->x = x; m->y = y;
}

/* update_entity_metasprite_data_and_render (bank 4 $C691-$C6C4) */
void b4_update_entity_metasprite_data_and_render(M6 *m) {
    // First pass: iterate 5 down to 0, call handler if bit 7 is set
    RAM(unknown_06d9) = 5;
    do {
        m->y = RAM(unknown_06d9);
        m->a = RAM(0x0722 + m->y);
        if (m->a & 0x80) {
            b4_load_metasprite_c6c5(m);
        }
        RAM(unknown_06d9)--;
    } while (!(RAM(unknown_06d9) & 0x80));

    // Second pass: iterate 5 down to 0, call handler if bit 7 is clear
    RAM(unknown_06d9) = 5;
    do {
        m->y = RAM(unknown_06d9);
        m->a = RAM(0x0722 + m->y);
        if (!(m->a & 0x80)) {
            b4_load_metasprite_c6c5(m);
        }
        RAM(unknown_06d9)--;
    } while (!(RAM(unknown_06d9) & 0x80));

    // Final calls with y = 0 and y = 1
    m->y = 0;
    b4_sub_c706(m);
    m->y = 1;
    b4_sub_c706(m);
    return;
}

/* load_metasprite_c6c5 (bank 4 $C6C5-$C705) */
void b4_load_metasprite_c6c5(M6 *m) {
    // Check if metasprite data is empty
    m->a = RAM(unknown_06da + m->y);
    if (m->a == 0) return;

    // Load palette/attributes and other fields
    m->a = RAM(unknown_06e6 + m->y);
    RAM(tmp_1d) = m->a;

    m->a = RAM(unknown_06f2 + m->y);
    RAM(tmp_92) = m->a;

    // Check if entity is inactive or hidden
    m->a = RAM(ent_field_71c + m->y);
    if (m->a & 0x80) return;

    // Mask and store pointer index and a flag
    RAM(ptr_21) = m->a & 0x63;
    RAM(unknown_0096) = m->a & 0x40;
    RAM(tmp_1c) = 0;

    // Shift lower 4 bits of field into ptr_26:ptr_26_hi via carry
    uint8_t field_val = RAM(ent_field_71c + m->y);
    uint8_t c = field_val & 1; field_val >>= 1;
    c = field_val & 1; field_val >>= 1;
    c = field_val & 1; field_val >>= 1;
    uint8_t p26 = RAM(ptr_26);
    p26 = (p26 >> 1) | (c << 7);
    RAM(ptr_26) = p26;

    c = field_val & 1; field_val >>= 1;
    uint8_t p26h = RAM(ptr_26_hi);
    p26h = (p26h >> 1) | (c << 7);
    RAM(ptr_26_hi) = p26h;

    // Update Y register for ROM lookup
    m->a = RAM(unknown_0720 + 2 + m->y);
    m->y = (uint8_t)(m->a << 1);

    // Load ROM data into ptr_1f
    m->a = bus_read(m, 0xBCA8 + m->y);
    RAM(ptr_1f) = m->a;

    // Load next ROM byte into A
    m->a = bus_read(m, 0xBCA9 + m->y);

    // Check OAM write index
    m->x = RAM(oam_write_index);
    if (m->x == 0) return;

    // Call metasprite drawer
    b4_draw_metasprite(m);
}

/* update_entity_sprite_buffer_and_render (bank 4 $C706-$C755) */
void b4_update_entity_sprite_buffer_and_render(M6 *m)
{
    uint8_t a = m->a, x, y = m->y;
    x = RAM(oam_write_index);
    if (x != 0) {
        a = RAM(unknown_0720 + y);
        if ((a & 0x80) != 0)
            goto L_C752;
        a = RAM(unknown_0744 + y);
        if (a == 0)
            goto L_C752;
        a = (uint8_t)(a - 0x0D);
        RAM(zp_temp_1b) = a;
        a = RAM(unknown_0734 + 14 + y);
        a = (uint8_t)(a + 0x03);
        RAM(tmp_1c) = a;
        y = RAM(unknown_0734 + 13);
        a = RAM(unknown_06f2 + y);
        a = (uint8_t)(a - 0x0E);
        RAM(tmp_1d) = a;
        a = RAM(zp_temp_1b);
        do {
            RAM(zp_temp_1b) = a;
            RAM(oam_buffer + x) = a;
            RAM(0x0201 + x) = 0x81;
            RAM(0x0202 + x) = 0x01;
            a = RAM(tmp_1c);
            RAM(0x0203 + x) = a;
            x++;
            x++;
            x++;
            x++;
            if (x == 0)
                goto L_C752;
            a = RAM(zp_temp_1b);
            a = (uint8_t)(a - 0x08);
        } while (a >= RAM(tmp_1d));
    }
L_C752:
    RAM(oam_write_index) = x;
    m->a = a; m->x = x; m->y = y;
}

/* load_metasprite_c756 (bank 4 $C756-$C7AF) */
void b4_load_metasprite_c756(M6 *m)
{
    uint8_t a, x = m->x, y = m->y, c = 0, n = 0, v = 0, tmp;
    unsigned sum;
    a = RAM(unknown_06ad);
    tmp = 0x01;
    sum = (unsigned)a - tmp;
    c = (sum < 0x100);
    a = (uint8_t)sum;
    RAM(unknown_06ad) = a;
    a = RAM(unknown_06ae);
    tmp = 0x00;
    sum = (unsigned)a - tmp - (unsigned)(1 - c);
    v = (((a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    n = (a >> 7) & 1;
    RAM(unknown_06ae) = a;
    if (!n) {
        RAM(unknown_06af)++;
        m->a = a; m->x = x; m->y = y;
        return;
    }
    y = RAM(level_load_step);
    if (y >= 0x08) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    tmp = 0xFF;
    c = (a >= tmp);
    if (c) {
        a = RAM(unknown_06ad);
        tmp = 0xD9;
        c = (a >= tmp);
        if (!c)
            goto L_C785;
        a = (uint8_t)(a << 1);
        tmp = 0x28;
        sum = (unsigned)a + tmp;
        v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
        c = (sum > 0xFF);
        a = (uint8_t)sum;
        goto L_C787;
    }
L_C785:
    a = 0xDA;
L_C787:
    RAM(tmp_92) = a;
    tmp = RAM(ptr_26_hi);
    sum = (tmp >> 1) | ((unsigned)c << 7);
    tmp = (uint8_t)sum;
    RAM(ptr_26_hi) = tmp;
    RAM(tmp_1d) = 0xB4;
    RAM(ptr_26) = 0x00;
    a = 0x00;
    RAM(unknown_0096) = a;
    RAM(ptr_21) = a;
    RAM(tmp_1c) = 0x03;
    a = RAM(level_load_step);
    a = (uint8_t)(a << 1);
    a = (uint8_t)(a << 1);
    y = a;
    if (((0xA8 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xBC00 | ((0xA8 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xBCA8 + y));
    RAM(ptr_1f) = a;
    if (((0xA9 + y) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0xBC00 | ((0xA9 + y) & 0xFF)));
    a = bus_read(m, (uint16_t)(0xBCA9 + y));
    x = RAM(oam_write_index);
    m->a = a; m->x = x; m->y = y; m->v = v;
    b4_draw_metasprite(m);
}

/* ---- Native C hardware shell (b4_wave12_stage5.c) ---- */
/* M15_SHELL: bank 4 GAMEPLAY $B987 */
/* Wave 12: Stage 5 #1 hotspot — $B987 load_metasprite_b987 (fixed 38-byte RAM+ROM table copy). */

void b4_load_metasprite_b987(M6 *m)
{
    uint8_t b2 = (uint8_t)(RAM(0x00B2u) + 1u);
    RAM(0x00B2u) = b2;
    uint8_t idx = b2 & 0x0Fu;
    uint8_t src_lo = bus_read(m, (uint16_t)(0xB9C7u + idx));
    uint8_t src_hi = bus_read(m, (uint16_t)(0xB9D7u + idx));
    RAM(ptr_1f) = src_lo;
    RAM(ptr_1f_hi) = src_hi;
    uint16_t src = (uint16_t)((unsigned)src_lo | ((unsigned)src_hi << 8));

    uint16_t dst = 0x0600u;
    RAM(ptr_21) = 0x00u;
    RAM(ptr_21_hi) = 0x06u;

    uint8_t y = 0;
    for (int x = 3; x >= 0; x--) {
        RAM((uint16_t)(0x00F6u + (unsigned)x)) = bus_read(m, (uint16_t)(src + y));
        y++;
    }
    while (y != 0x26u) {
        uint8_t v = bus_read(m, (uint16_t)(src + y));
        RAM((uint16_t)(dst + y)) = v;
        if (y == 0x12u) {
            dst = (uint16_t)((dst & 0xFF00u) | ((dst + 1u) & 0xFFu));
        }
        dst = (uint16_t)(dst + 0x0Au);
        y++;
    }
    RAM(ptr_21) = (uint8_t)(dst & 0xFFu);
    RAM(ptr_21_hi) = (uint8_t)(dst >> 8);
    m->a = RAM(ptr_21_hi);
    m->x = 0xFFu;
    m->y = y;
    m->c = 1u;
    m->z = 1u;
    m->n = 0u;
    m15_delay_cycles(m, 950);
}

/* ---- Native C hardware shell (b4_wave14.c) ---- */
/* M15_SHELL: bank 4 GAMEPLAY $B8BE $B979 */
/* Wave 14: Completes 100% of real non-polling Bank 4 gameplay code in native C11:
 *   - $B8BE step_camera_y_toward_target (1-pixel signed vertical camera step -> b4_e_b8d5)
 *   - $B979 stage5_metasprite_noop_rts */

void b4_step_camera_y_toward_target(M6 *m)
{
    uint8_t cy = RAM(unknown_008f);
    uint8_t tgt = RAM(pointer_pair_a7_hi);
    unsigned diff = (unsigned)cy - (unsigned)tgt;
    uint8_t a = (uint8_t)diff;
    uint8_t c = (diff < 0x100u) ? 1u : 0u;
    uint8_t v = (((cy ^ tgt) & (cy ^ a)) & 0x80u) ? 1u : 0u;
    if (a == 0) {
        m->a = 0; m->c = c; m->z = 1; m->n = 0; m->v = v;
        return;
    }
    uint8_t nc = (a >> 7) & 1u;
    a = (uint8_t)((a << 1) | c);
    m->a = a; m->c = nc; m->v = v;
    if (!nc) {
        m->x = 0xFFu;
        m->y = 0xFFu;
    } else {
        m->x = 0x01u;
        m->y = 0x00u;
    }
    b4_e_b8d5(m);
}

void b4_stage5_metasprite_noop_rts(M6 *m)
{
    (void)m;
}

/* ---- Native C hardware shell (b4_wave9_camera.c) ---- */
/* M15_SHELL: bank 4 GAMEPLAY $800F $ABB5 $B428 $B510 $C7B0 */
/* Private M15 Wave 9 native C Bank 4 camera/scroll & metasprite routines:
 *   - $ABB5 invoke_player_1_input_handler + b4_e_abb7 + b4_e_ac33 (Bank 3 SFX far_call preserving $88)
 *   - $B510 loc_b510 + b4_e_b622 + b4_e_b8d5 -> unlocks #17 b4:$B78A update_stage_camera_and_scroll!
 *   - $C7B0 draw_metasprite + b4_e_c896 -> cycle-instrumented metasprite renderer (unlocks 16 routines!)
 * Never commit or ship (lives in gitignored private/m6/shell/). */


/* =========================================================================
 * Bank 3 SFX Dispatch Helpers ($ABB5, $ABB7, $AC33)
 * ========================================================================= */

void b4_e_abb7(M6 *m)
{
    far_call(m, 0x03u, m->x);
    m->x = RAM(player_1_input);
    m->a = 0x00u;
    RAM(tmp_34) = 0x00u;
    m->z = 1;
    m->n = 0;
}

void b4_invoke_player_1_input_handler(M6 *m)
{
    RAM(tmp_3f) = m->a;
    b4_e_abb7(m);
}

void b4_e_ac33(M6 *m)
{
    m->x = 0x0Cu;
    b4_invoke_player_1_input_handler(m);
}

/* =========================================================================
 * Camera & Scroll Helpers ($B8D5, $B622, $B510)
 * ========================================================================= */

void b4_e_b8d5(M6 *m)
{
    uint8_t x = m->x, y = m->y;
    unsigned sum = (unsigned)x + RAM(camera_y_lo);
    uint8_t c = (sum > 0xFFu) ? 1u : 0u;
    RAM(camera_y_lo) = (uint8_t)sum;
    sum = (unsigned)y + RAM(camera_y_hi) + c;
    RAM(camera_y_hi) = (uint8_t)sum;

    uint8_t a;
    if ((x & 0x80u) != 0) {
        sum = (unsigned)x + RAM(unknown_0089);
        a = (uint8_t)sum;
        if (a >= 0xF0u)
            a = (uint8_t)(a - 0x10u);
    } else {
        sum = (unsigned)x + RAM(unknown_0089);
        a = (uint8_t)sum;
        if (a >= 0xF0u)
            a = (uint8_t)(a + 0x10u);
    }
    RAM(unknown_0089) = a;
    m->a = a; m->z = (a == 0); m->n = (a >> 7) & 1u;
}

void b4_e_b622(M6 *m)
{
    uint8_t a, x, y, c;
    unsigned sum;

    a = RAM(scroll_gate);
    if (a != 0) {
        RAM(scroll_gate) = (uint8_t)(a - 1u);
        if (a == 0x1Eu) {
            m->a = a; m->c = 1u; m->z = 1; m->n = 0;
            return;
        }
    }
    x = RAM(unknown_00e4);
    if (x != 0) {
        y = (x & 0x80u) ? 0xFFu : 0x00u;
        goto L_B6FE;
    }

    if (RAM(ent_type) != 0) {
        a = RAM(ent_pos_x);
        RAM(zp_temp_1b) = a;
        if (RAM(0x03C3u) != 0) {
            sum = (unsigned)a + RAM(0x0486u);
            c = (sum > 0xFFu) ? 1u : 0u;
            a = (uint8_t)(((uint8_t)sum >> 1) | (c << 7));
            RAM(zp_temp_1b) = a;
            a = RAM(ent_pos_x);
            if (a < RAM(0x0486u))
                a = RAM(0x0486u);
        }
    } else {
        if (RAM(0x03C3u) == 0) {
            m->a = 0; m->z = 1; m->n = 0;
            return;
        }
        a = RAM(0x0486u);
        RAM(zp_temp_1b) = a;
    }

    RAM(tmp_1c) = a;
    x = RAM(lives_or_score);
    if (x == 0x09u)
        goto L_B6D7;
    if (x == 0x08u) {
        y = a;
        RAM(zp_temp_1b) = (uint8_t)(RAM(zp_temp_1b) - RAM(0x04FFu));
        a = (uint8_t)(y - RAM(0x04FFu));
        goto L_B6D7;
    }
    if (x == 0x06u || x == 0x05u) {
        if (x == 0x05u) {
            if (RAM(unknown_00bf) != 0)
                goto L_B6BF;
            if ((RAM(unknown_008e) & 0x80u) != 0)
                goto L_B70D;
        }
        a = RAM(zp_temp_1b);
        if (a < 0x90u && a >= 0x70u) {
            m->a = a; m->c = 1u; m->z = (a == 0x70u); m->n = 0;
            return;
        }
        if (x < 0x03u || x >= 0x06u)
            goto L_B6E1;
        x = RAM(scroll_gate);
        if (x == 0)
            goto L_B6BF;
        y = 0xFFu;
        if (x >= 0x0Au) {
            x = 0xFFu;
            goto L_B6D2;
        }
        goto L_B6CB;
    }
    if (x == 0x02u) {
        if (RAM(unknown_00e5) == 0)
            goto L_B6D7;
        if ((RAM(unknown_00e6) & 0x80u) == 0)
            goto L_B6D7;
        a = RAM(zp_temp_1b);
        if (RAM(scroll_gate) != 0)
            goto L_B6D7;
    }

L_B6BF:
    if (a >= 0x90u)
        goto L_B6D7;
    y = 0xFFu;
    x = 0xFDu;
    if (a < 0x30u)
        goto L_B6FE;
L_B6CB:
    x = 0xFEu;
    if (a < 0x60u)
        goto L_B6FE;
    x++;
L_B6D2:
    if (a < 0x70u)
        goto L_B6FE;
    m->a = a; m->x = x; m->y = y; m->c = 1u; m->z = (a == 0x70u); m->n = 0;
    return;

L_B6D7:
    if (RAM(unknown_00bf) == 0 && RAM(lives_or_score) == 0x05u) {
        m->a = a; m->x = 0x05u; m->c = 1u; m->z = 1; m->n = 0;
        return;
    }
L_B6E1:
    x = 0x03u;
    y = RAM(scroll_gate);
    if (y != 0) {
        if (y >= 0x0Au)
            goto L_B6F6;
        goto L_B6F1;
    }
    if (a >= 0xD0u)
        goto L_B6FC;
L_B6F1:
    x--;
    if (a >= 0xA0u)
        goto L_B6FC;
L_B6F6:
    x = 0x01u;
    if (a < 0x80u) {
        m->a = a; m->x = x; m->y = y; m->c = 0u;
        return;
    }
L_B6FC:
    y = 0x00u;
L_B6FE:
    sum = (unsigned)x + RAM(tmp_8d);
    c = (sum > 0xFFu) ? 1u : 0u;
    RAM(tmp_8d) = (uint8_t)sum;
    sum = (unsigned)y + RAM(unknown_008e) + c;
    a = (uint8_t)sum;
    RAM(unknown_008e) = a;
    if (a != 0xFFu) {
        m->a = a; m->x = x; m->y = y; m->z = 0; m->n = (a >> 7) & 1u;
        return;
    }
L_B70D:
    RAM(tmp_8d) = 0x00u;
    RAM(unknown_008e) = 0x00u;
    m->a = 0x00u; m->x = x; m->y = y; m->z = 1; m->n = 0;
}

void b4_loc_b510(M6 *m)
{
    uint8_t a, x, y, c;
    unsigned sum;

    b4_e_b622(m);
    RAM(unknown_00e4) = 0x00u;
    RAM(unknown_00e6) = 0x00u;
    y = RAM(unknown_00e5);
    if (y == 0 || RAM(unknown_00e9) != 0) {
        m->y = y;
        m15_delay_cycles(m, 55);
        return;
    }
    if ((RAM(ent_speed + y) | RAM(ent_move_dir + y)) == 0) {
        m->y = y;
        m15_delay_cycles(m, 65);
        return;
    }
    a = RAM(ent_flags_4a3 + y);
    y = 0x01u;
    if ((a & 0x03u) == 0)
        RAM(unknown_00e6) = y;
    do {
        if (RAM(ent_type + y) != 0 && RAM(ent_is_boss + y) == 0) {
            m->a = 0; m->y = y; m->z = 1; m->n = 0;
            m15_delay_cycles(m, 85);
            return;
        }
        y--;
    } while ((y & 0x80u) == 0);

    y = RAM(0x00E8u);
    a = RAM(ent_field_50c + y);
    if ((a & 0x80u) == 0) {
        if (RAM(unknown_008e) >= 0x24u && RAM(ent_field_0090) == 0x15u) {
            if (a == 0x02u) {
                m->a = 0xA4u; m->x = 0x15u; m->y = y;
                b4_invoke_player_1_input_handler(m);
            }
            if (a >= 0x20u) {
                if (a == 0x7Fu) {
                    RAM(unknown_0039) = 0x0Fu;
                    m->x = 0x03u;
                    b4_e_abb7(m);
                    a = 0x01u;
                }
                if ((a & 0x03u) == 0)
                    RAM(tmp_8d) ^= 0x04u;
            }
            y = RAM(0x00E8u);
            a = (uint8_t)(RAM(ent_field_50c + y) - 1u);
        }
        a = (uint8_t)(a + 0x02u);
        RAM(ent_field_50c + y) = a;
        if (a >= 0x30u) {
            c = RAM(ent_z + y) & 1u;
            if (c) {
                RAM(ent_x + y) = (uint8_t)(RAM(ent_x + y) - 0x02u);
            }
        }
        if ((RAM(ent_flags_4a3 + y) & 0x03u) == 0) {
            a = RAM(tmp_8d);
            if (a != 0) {
                if ((a & 0x80u) == 0) {
                    RAM(tmp_8d) = (uint8_t)(a - 1u);
                } else {
                    RAM(tmp_8d) = (uint8_t)(a + 1u);
                    if (RAM(tmp_8d) == 0)
                        RAM(unknown_008e)++;
                }
            }
        }
        m->y = y;
        m15_delay_cycles(m, 140);
        return;
    }

    /* @LB5B8 */
    sum = (unsigned)RAM(ent_move_dir + y) - 1u;
    c = (sum < 0x100u) ? 1u : 0u;
    RAM(ent_move_dir + y) = (uint8_t)sum;
    RAM(ent_speed + y) = (uint8_t)(RAM(ent_speed + y) - (1u - c));
    if ((RAM(ent_flags_4a3 + y) & 0x03u) != 0) {
        m->a = 0x9Fu; m->y = y;
        b4_e_ac33(m);
        x = RAM(0x00E8u);
        RAM(ent_field_5a2 + x) = 0x01u;
        RAM(tmp_8d)++;
        if (RAM(tmp_8d) == 0) RAM(unknown_008e)++;
        RAM(ent_x + x)++;
        if (RAM(ent_x + x) == 0) RAM(ent_x_hi + x)++;
        m->x = x;
        m15_delay_cycles(m, 150);
        return;
    }

    y = 0x01u;
    RAM(zp_temp_1b) = y;
    if (RAM(unknown_008e) == 0x27u)
        RAM(zp_temp_1b)++;
    do {
        if (RAM(ent_type + y) != 0) {
            sum = (unsigned)RAM(ent_z + y) - RAM(zp_temp_1b);
            c = (sum < 0x100u) ? 1u : 0u;
            RAM(ent_z + y) = (uint8_t)sum;
            RAM(ent_z_hi + y) = (uint8_t)(RAM(ent_z_hi + y) - (1u - c));
        }
        y--;
    } while ((y & 0x80u) == 0);
    RAM(unknown_00e6) = y;
    y++;
    m->x = RAM(zp_temp_1b);
    m->y = y;
    b4_e_b8d5(m);
    m15_delay_cycles(m, 165);
}

/* =========================================================================
 * Metasprite Renderer ($C7B0, $C896)
 * ========================================================================= */

static uint8_t ptr1f_read(M6 *m, uint8_t y)
{
    uint16_t base = (uint16_t)RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8);
    return bus_read(m, (uint16_t)(base + y));
}

void b4_draw_metasprite(M6 *m)
{
    uint8_t a = m->a, x = m->x, y = 0x00u, c = 0u;
    unsigned sum;
    int sprites = 0;

    RAM(ptr_1f_hi) = a;
    a = ptr1f_read(m, y);
    if ((a & 0x80u) == 0) {
        uint8_t s91 = RAM(tmp_1d);
        RAM(zp_temp_91) = s91;
        sum = (unsigned)s91 - a;
        c = (sum < 0x100u) ? 1u : 0u;
        a = (uint8_t)sum;
        y++;
        RAM(tmp_1d) = a;
        if (((a ^ s91) & 0x80u) != 0) {
            uint8_t t = (uint8_t)(s91 - 0x40u - (1u - c));
            if (t & 0x80u) {
                m->a = t; m->x = x; m->y = y; m->n = 1; m->z = 0;
                m15_delay_cycles(m, 45);
                return;
            }
        }
        uint8_t b = ptr1f_read(m, y);
        sum = (unsigned)RAM(tmp_92) + b;
        c = (sum > 0xFFu) ? 1u : 0u;
        a = (uint8_t)sum;
        RAM(tmp_92) = a;
        {
            uint8_t r = (uint8_t)((a >> 1) | (c << 7));
            if (((r ^ b) & 0x80u) != 0) {
                m->a = (uint8_t)(r ^ b); m->x = x; m->y = y; m->n = 1; m->z = 0;
                m15_delay_cycles(m, 60);
                return;
            }
        }
        y++;
        a = ptr1f_read(m, y);
    }

    a &= 0x7Fu;
    if (a == 0) {
        RAM(oam_write_index) = x;
        m->a = 0; m->x = x; m->y = y; m->z = 1; m->n = 0;
        m15_delay_cycles(m, 55);
        return;
    }

    if (a < 0x40u) {
        /* Format A: packed 1-byte per sprite */
        RAM(tmp_97) = a;
    L_C7E5:
        y++;
        RAM(ent_field_0098) = ptr1f_read(m, y);
        RAM(tmp_97)++;
    L_C7EC:
        RAM(tmp_97)--;
        if (RAM(tmp_97) == 0) {
            RAM(oam_write_index) = x;
            m->x = x; m->y = y; m->z = 1; m->n = 0;
            m15_delay_cycles(m, 60 + sprites * 52);
            return;
        }
        sprites++;
        RAM(0x0201u + x) = RAM(ent_field_0098);
        RAM(ent_field_0098)++;
        y++;
        a = ptr1f_read(m, y);
        if ((a & 0x80u) != 0 && a == 0xFFu)
            goto L_C7E5;
        /* c is 0 if a < 0xFF (from cmp #$FF when bit7=1) or unchanged from earlier?
         * Actually: if a >= 0x80, cmp #$FF clears c (since a != 0xFF); then `lsr a; lsr a` shifts bit 0..1 out (bit 0 of a&0xE0 is 0 -> c=0!). */
        a = (uint8_t)((a & 0xE0u) >> 2);
        sum = (unsigned)a + RAM(tmp_1d);
        c = (sum > 0xFFu) ? 1u : 0u;
        a = (uint8_t)sum;
        RAM(0x0203u + x) = a;
        if ((((uint8_t)((a >> 1) | (c << 7)) ^ RAM(ptr_26)) & 0x80u) != 0)
            goto L_C7EC;
        {
            uint8_t d = ptr1f_read(m, y);
            uint8_t dy = (uint8_t)((((d & 0x1Cu) << 1) ^ 0xFFu));
            sum = (unsigned)dy + RAM(tmp_92) + 1u;
            c = (sum > 0xFFu) ? 1u : 0u;
            a = (uint8_t)sum;
            RAM(oam_buffer + x) = a;
            if ((((uint8_t)((a >> 1) | (c << 7)) ^ RAM(ptr_26_hi)) & 0x80u) == 0)
                goto L_C7EC;
            RAM(0x0202u + x) = (uint8_t)((d & 0x03u) | RAM(ptr_21));
            x = (uint8_t)(x + 4u);
            if (x != 0)
                goto L_C7EC;
        }
        RAM(oam_write_index) = x;
        m->x = x; m->y = y; m->z = 1; m->n = 0;
        m15_delay_cycles(m, 60 + sprites * 52);
        return;
    }

    /* Format B: ($C833) explicit X/Y bytes + attribute opcodes */
    a &= 0x3Fu;
    RAM(tmp_97) = a;
L_C837:
    if (a == 0) {
        y++;
        RAM(tmp_93) = (uint8_t)(ptr1f_read(m, y) ^ RAM(ptr_21));
        y++;
        goto L_C853;
    }
    y++;
    RAM(ent_field_0098) = ptr1f_read(m, y);
    RAM(tmp_97)++;
    y++;
L_C841:
    RAM(tmp_97)--;
    if (RAM(tmp_97) == 0) {
        RAM(oam_write_index) = x;
        m->x = x; m->y = y; m->z = 1; m->n = 0;
        m15_delay_cycles(m, 65 + sprites * 58);
        return;
    }
    sprites++;
    if (RAM(ent_field_0098) == 0) {
        a = ptr1f_read(m, y);
        y++;
    } else {
        a = RAM(ent_field_0098);
        RAM(ent_field_0098)++;
    }
    RAM(0x0201u + x) = a;
L_C853:
    a = ptr1f_read(m, y);
    if (a >= 0xFEu) {
        /* Note: $C837 tests Z from cmp #$FE: FE -> Z=1 (beq @LC885), FF -> Z=0! */
        a = (uint8_t)(a - 0xFEu);
        goto L_C837;
    }
    /* cmp #$FE set c=0 because a < 0xFE */
    sum = (unsigned)a + RAM(tmp_1d);
    c = (sum > 0xFFu) ? 1u : 0u;
    a = (uint8_t)sum;
    RAM(0x0203u + x) = a;
    if ((((uint8_t)((a >> 1) | (c << 7)) ^ RAM(ptr_26)) & 0x80u) != 0) {
        y = (uint8_t)(y + 2u);
        goto L_C841;
    }
    y++;
    sum = (unsigned)RAM(tmp_92) - ptr1f_read(m, y);
    c = (sum < 0x100u) ? 1u : 0u;
    a = (uint8_t)sum;
    RAM(oam_buffer + x) = a;
    if ((((uint8_t)((a >> 1) | (c << 7)) ^ RAM(ptr_26_hi)) & 0x80u) == 0) {
        y++;
        goto L_C841;
    }
    y++;
    RAM(0x0202u + x) = RAM(tmp_93);
    x = (uint8_t)(x + 4u);
    if (x != 0)
        goto L_C841;

    RAM(oam_write_index) = x;
    m->x = x; m->y = y; m->z = 1; m->n = 0;
    m15_delay_cycles(m, 65 + sprites * 58);
}

void b4_e_c896(M6 *m)
{
    uint8_t y = m->y;
    uint8_t lives = RAM(player_lives + y);
    if ((lives & 0x80u) != 0) {
        m->a = lives; m->n = 1; m->z = 0;
        return;
    }
    uint8_t x = RAM(unknown_05f0 + y);
    RAM(tmp_1d) = m15_rom_read(m, 4, (uint16_t)(0xC8C9u + x));
    RAM(tmp_92) = m15_rom_read(m, 4, (uint16_t)(0xC8CFu + x));
    RAM(ptr_21) = 0x00u;
    RAM(unknown_0096) = 0x00u;
    RAM(tmp_1c) = 0x00u;
    RAM(ptr_26) = 0x00u;
    RAM(ptr_26_hi) = 0x00u;
    uint8_t idx = (uint8_t)((uint8_t)(y + 0x23u) << 1);
    RAM(ptr_1f) = m15_rom_read(m, 4, (uint16_t)(0xBCA8u + idx));
    m->a = m15_rom_read(m, 4, (uint16_t)(0xBCA9u + idx));
    m->x = RAM(oam_write_index);
    m->y = idx;
    b4_draw_metasprite(m);
}

/* =========================================================================
 * Stage 3 Hoverbike Acceleration & Scroll Gate ($B428, $B4BB, $B6FF)
 * ========================================================================= */

void b4_e_b6ff(M6 *m)
{
    unsigned sum = (unsigned)m->x + RAM(tmp_8d) + (m->c ? 1u : 0u);
    uint8_t c = (sum > 0xFFu) ? 1u : 0u;
    RAM(tmp_8d) = (uint8_t)sum;
    sum = (unsigned)m->y + RAM(unknown_008e) + c;
    uint8_t a = (uint8_t)sum;
    RAM(unknown_008e) = a;
    if (a == 0xFFu) {
        RAM(tmp_8d) = 0x00u;
        RAM(unknown_008e) = 0x00u;
        a = 0x00u;
    }
    m->a = a; m->z = (a == 0); m->n = (a >> 7) & 1u;
}

void b4_e_b4bb(M6 *m)
{
    uint8_t a, x, y, c;
    unsigned sum;

    if ((RAM(game_timer_half) | RAM(game_timer)) == 0)
        RAM(unknown_003a)++;
    RAM(zp_temp_1b) = 0x03u;
    if (RAM(tmp_c7) != 0) {
        /* @LB4A8 decelerate */
        sum = (unsigned)RAM(ent_stage_2_timer) - 0x05u;
        c = (sum < 0x100u) ? 1u : 0u;
        RAM(ent_stage_2_timer) = (uint8_t)sum;
        sum = (unsigned)RAM(unknown_00cb) - (1u - c);
        if (sum >= 0x100u) {
            RAM(ent_stage_2_timer) = 0x00u;
            a = 0x00u;
        } else {
            a = (uint8_t)sum;
        }
    } else {
        if (RAM(unknown_008e) >= 0x1Cu) {
            RAM(zp_temp_1b) = (uint8_t)(RAM(zp_temp_1b) + 2u);
            c = 1u;
        } else {
            c = 0u;
        }
        sum = 0x14u + (unsigned)RAM(ent_stage_2_timer) + c;
        c = (sum > 0xFFu) ? 1u : 0u;
        RAM(ent_stage_2_timer) = (uint8_t)sum;
        sum = (unsigned)RAM(unknown_00cb) + c;
        a = (uint8_t)sum;
    }
    /* @LB4DF */
    RAM(unknown_00cb) = a;
    x = a;
    if ((a ^ RAM(zp_temp_1b)) == 0)
        RAM(ent_stage_2_timer) = 0x00u;
    for (y = 2; y != 0; y--) {
        sum = (unsigned)RAM(unknown_0448 + y) + RAM(ent_stage_2_timer);
        c = (sum > 0xFFu) ? 1u : 0u;
        RAM(unknown_0448 + y) = (uint8_t)sum;
        sum = (unsigned)x + RAM(0x03FDu + y) + c;
        c = (sum > 0xFFu) ? 1u : 0u;
        RAM(0x03FDu + y) = (uint8_t)sum;
        RAM(0x03EEu + y) = (uint8_t)(RAM(0x03EEu + y) + c);
    }
    sum = (unsigned)RAM(ent_stage_2_timer) + RAM(0x00CCu);
    RAM(0x00CCu) = (uint8_t)sum;
    m->a = (uint8_t)sum;
    m->x = x;
    m->y = 0x00u;
    m->c = (sum > 0xFFu) ? 1u : 0u;
    b4_e_b6ff(m);
    m15_delay_cycles(m, 140);
}

void b4_update_stage2_ship_scroll_gate_and_call_handler(M6 *m)
{
    if (RAM(0x00D7u) != 0)
        return;
    uint8_t c7 = RAM(tmp_c7);
    if (c7 != 0 && c7 < 0x10u) {
        b4_e_b4bb(m);
        return;
    }
    for (uint8_t y = 1;; y--) {
        if (RAM(ent_type + y) != 0 && (RAM(unknown_0539 + y) & 0x40u) == 0) {
            m->y = y;
            b4_update_stage2_ship_camera_x_and_call_handlers(m);
            return;
        }
        if (y == 0) break;
    }
    uint8_t spd = (uint8_t)(RAM(ent_stage_2_timer) | RAM(unknown_00cb));
    if (spd != 0) {
        b4_e_b4bb(m);
        return;
    }
    RAM(scroll_gate) = 0x00u;
    RAM(unknown_0039) = 0x16u;
    far_call(m, 0x03u, 0x03u);
    RAM(tmp_34) = 0x00u;
    b4_e_b4bb(m);
}

/* =========================================================================
 * Main Per-Frame Camera & Scroll Dispatcher ($8012 -> $B7E4)
 * ========================================================================= */

void b4_e_b7e4(M6 *m)
{
    uint8_t a, x, y;
    unsigned sum;

    if (RAM(unknown_00c8) != 0) {
        RAM(unknown_00c8)--;
        a = RAM(stage_3_counter);
        RAM(stage_3_counter) = (uint8_t)(a + 1u);
        if ((a & 0x80u) == 0)
            RAM(stage_3_counter) = (uint8_t)(RAM(stage_3_counter) - 2u);
    }
    RAM(unknown_00e7) = RAM(unknown_00e4);

    a = RAM(level_load_step);
    if (a == 0x04u) {
        m6_call(m, 0xB714u);
        return;
    }
    if (a == 0x02u) {
        b4_loc_b510(m);
        return;
    }
    if (a == 0x05u) {
        b4_update_stage2_ship_scroll_gate_and_call_handler(m);
        return;
    }
    if (a == 0x08u) {
        /* @LB790 */
        if (RAM(0x00EAu) == 0 && RAM(unknown_008e) == 0 && RAM(tmp_8d) < 0x40u) {
            b4_sub_ab62(m);
            RAM(tmp_8d)++;
            m15_delay_cycles(m, 95);
            return;
        }
        b4_sub_ab2e(m);
        x = RAM(0x05A4u);
        y = (x & 0x80u) ? 0xFFu : 0x00u;
        m->x = x; m->y = y;
        b4_e_b8d5(m);
        m6_call(m, 0xB76Fu);
        if (RAM(scroll_gate) < 0x1Bu) {
            x = RAM(0x04F0u);
            y = (x & 0x80u) ? 0xFFu : 0x00u;
            sum = (unsigned)x + RAM(tmp_8d);
            uint8_t c = (sum > 0xFFu) ? 1u : 0u;
            RAM(tmp_8d) = (uint8_t)sum;
            sum = (unsigned)y + RAM(unknown_008e) + c;
            RAM(unknown_008e) = (uint8_t)sum;
            if (RAM(unknown_008e) == 0xFFu) {
                RAM(tmp_8d) = 0x00u;
                RAM(unknown_008e) = 0x00u;
            }
        }
        if (RAM(0x00EAu) != 0) {
            m6_call(m, 0xB3D8u);
            return;
        }
        if (RAM(unknown_008e) != 0x11u) {
            b4_e_b622(m);
        }
        m15_delay_cycles(m, 170);
        return;
    }
    if (a == 0x09u) {
        b4_update_camera_x_hi_and_scroll(m);
        return;
    }
    if (a == 0x06u) {
        if (RAM(tmp_c7) != 0)
            b4_sub_b3a0(m);
        else
            b4_update_camera_x_hi_and_scroll(m);
        return;
    }

    /* Stage 1 & general auto-scroll ($B80E..$B856) */
    a = RAM(scroll_gate);
    if (a != 0) {
        a = (a >= 0x03u) ? (uint8_t)(a - 0x03u) : 0x00u;
        RAM(scroll_gate) = a;
        m->a = a; m->z = (a == 0); m->n = (a >> 7) & 1u;
        m15_delay_cycles(m, 65);
        return;
    }
    if (RAM(unknown_008e) == 0x07u && RAM(tmp_8d) >= 0xC0u) {
        m15_delay_cycles(m, 70);
        return;
    }
    if ((RAM(game_timer) & 0x01u) != 0) {
        m15_delay_cycles(m, 75);
        return;
    }
    RAM(tmp_8d)++;
    if (RAM(tmp_8d) == 0)
        RAM(unknown_008e)++;
    b4_clamp_stage1_ship_camera_x(m);
    sum = (unsigned)RAM(pointer_pair_a7_hi) + RAM(0x00E2u);
    RAM(0x00E2u) = (uint8_t)sum;
    if (sum > 0xFFu) {
        if ((RAM(pointer_pair_a7_hi) & 0x01u) == 0) {
            m->y = 0x00u;
            m->x = 0x01u;
            b4_e_b8d5(m);
        } else {
            b4_add_camera_y_signed_delta(m);
        }
    }
    m15_delay_cycles(m, 145);
}

void b4_sub_800f(M6 *m)
{
    b4_e_b7e4(m);
}
