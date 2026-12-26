/* M15 Bank 1 native C routines (generated from verified M6 C; contains no ROM data). */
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

/* Forward declarations for all routines in bank 1 */
void b1_copy_chr_bytes_to_ppudata_b1(M6 *m);
void b1_decode_rle_chr_tiles_b1(M6 *m);
void b1_dispatch_b1_slot03_load_chr_set(M6 *m);
void b1_dispatch_b1_slot09_load_stage5_entity(M6 *m);
void b1_dispatch_b1_slot0c_load_chr_set(M6 *m);
void b1_dispatch_b1_slot0f_boss_death_fade(M6 *m);
void b1_dispatch_b1_slot12_init_stage_entry(M6 *m);
void b1_dispatch_chr_upload_mode_b1(M6 *m);
void b1_fill_zero_bytes_to_ppudata_b1(M6 *m);
void b1_finish_chr_upload_clear_flag_b1(M6 *m);
void b1_init_stage_entry_camera_and_players_b1(M6 *m);
void b1_load_chr_tile_set_from_table_b1(M6 *m);
void b1_load_stage5_entity_state_and_position(M6 *m);
void b1_loc_8015(M6 *m);
void b1_sub_8081(M6 *m);
void b1_sub_808f(M6 *m);
void b1_sub_809c(M6 *m);
void b1_sub_811b(M6 *m);
void b1_sub_8174(M6 *m);
void b1_sub_818a(M6 *m);
void b1_sub_f513(M6 *m);
void b1_sub_f569(M6 *m);
void b1_update_boss_shake_and_palette_fade_b1(M6 *m);
void b1_upload_1bpp_chr_tile_both_planes_b1(M6 *m);
void b1_upload_1bpp_chr_tile_plane0_b1(M6 *m);
void b1_upload_1bpp_chr_tile_plane1_b1(M6 *m);
void b1_upload_inverted_chr_tiles_817e(M6 *m);
void b1_upload_raw_chr_tile_16b_b1(M6 *m);

void b1_loc_8015(M6 *m) { b1_load_chr_tile_set_from_table_b1(m); }
void b1_sub_8081(M6 *m) { b1_dispatch_chr_upload_mode_b1(m); }
void b1_sub_808f(M6 *m) { b1_finish_chr_upload_clear_flag_b1(m); }
void b1_sub_809c(M6 *m) { b1_decode_rle_chr_tiles_b1(m); }
void b1_sub_811b(M6 *m) { b1_upload_raw_chr_tile_16b_b1(m); }
void b1_sub_8174(M6 *m) { b1_copy_chr_bytes_to_ppudata_b1(m); }
void b1_sub_818a(M6 *m) { b1_fill_zero_bytes_to_ppudata_b1(m); }
void b1_sub_f513(M6 *m) { b1_load_stage5_entity_state_and_position(m); }
void b1_sub_f569(M6 *m) { b1_update_boss_shake_and_palette_fade_b1(m); }

/* sub_8003 (bank 1 $8003-$8005) */
void b1_dispatch_b1_slot03_load_chr_set(M6 *m)
{
    b1_loc_8015(m);
}

/* sub_8009 (bank 1 $8009-$800B) */
void b1_dispatch_b1_slot09_load_stage5_entity(M6 *m) {
    b1_sub_f513(m);
}

/* sub_800c (bank 1 $800C-$800E) */
void b1_dispatch_b1_slot0c_load_chr_set(M6 *m)
{
    b1_loc_8015(m);
}

/* sub_800f (bank 1 $800F-$8011) */
void b1_dispatch_b1_slot0f_boss_death_fade(M6 *m)
{
    b1_sub_f569(m);
}

/* loc_8015 (bank 1 $8015-$8080) */
void b1_load_chr_tile_set_from_table_b1(M6 *m)
{
    uint8_t a, x, y, c = 0, v = 0, tmp;
    uint16_t ea;
    unsigned sum;
    x = RAM(zp_temp_1b);
    RAM(tmp_00) = 0x01;
    (void)bus_read(m, 0x2002);
    if (((0x93 + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8100 | ((0x93 + x) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x8193 + x));
    RAM(ptr_01) = a;
    if (((0x94 + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8100 | ((0x94 + x) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x8194 + x));
    RAM(ptr_01_hi) = a;
    y = 0x00;
    ea = (uint16_t)((RAM(ptr_01) | ((uint16_t)RAM(ptr_01_hi) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_01_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_01_hi) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    RAM(ptr_03) = a;
    y++;
    ea = (uint16_t)((RAM(ptr_01) | ((uint16_t)RAM(ptr_01_hi) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_01_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_01_hi) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    RAM(ptr_03 + 1) = a;
    a = y;
    c = 1;
    tmp = RAM(ptr_01);
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ptr_01) = a;
    a = RAM(ptr_01_hi);
    tmp = 0x00;
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    RAM(ptr_01_hi) = a;
L_803F:
    y = 0x00;
    ea = (uint16_t)((RAM(ptr_01) | ((uint16_t)RAM(ptr_01_hi) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_01_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_01_hi) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    if (a == 0) {
        m->a = a; m->x = x; m->y = y;
        b1_sub_808f(m);
        return;
    }
    RAM(tmp_05) = a;
    y++;
    ea = (uint16_t)((RAM(ptr_01) | ((uint16_t)RAM(ptr_01_hi) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_01_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_01_hi) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    RAM(stage_counter) = a;
    y++;
    ea = (uint16_t)((RAM(ptr_01) | ((uint16_t)RAM(ptr_01_hi) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_01_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_01_hi) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    RAM(ptr_06) = a;
    y++;
    ea = (uint16_t)((RAM(ptr_01) | ((uint16_t)RAM(ptr_01_hi) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_01_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_01_hi) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    RAM(pointer_pair_06_hi) = a;
    a = y;
    c = 1;
    tmp = RAM(ptr_01);
    sum = (unsigned)a + tmp + c;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ptr_01) = a;
    a = RAM(ptr_01_hi);
    tmp = 0x00;
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    RAM(ptr_01_hi) = a;
    a = RAM(stage_counter);
    if (a == 0x04) {
        m->a = a; m->x = x; m->y = y;
        b1_sub_809c(m);
        return;
    }
L_8068:
    if (RAM(tmp_05) == 0)
        goto L_803F;
    bus_write(m, 0x2006, RAM(ptr_03 + 1));
    bus_write(m, 0x2006, RAM(ptr_03));
    a = RAM(stage_counter);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    if (c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b1_sub_8081(m);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b1_sub_8081(m);
    x = m->x; y = m->y; v = m->v;
    goto L_8068;
}

/* sub_8081 (bank 1 $8081-$808E) */
void b1_dispatch_chr_upload_mode_b1(M6 *m)
{
    uint8_t a = m->a, x, z = 0, n = 0;
    uint16_t ea;
    x = a;
    if (((0x94 + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8000 | ((0x94 + x) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x8094 + x));
    RAM(ptr_26) = a;
    if (((0x95 + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8000 | ((0x95 + x) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x8095 + x));
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ptr_26_hi) = a;
    ea = (uint16_t)(RAM(ptr_26) | ((uint16_t)RAM(ptr_26_hi) << 8));
    m->a = a; m->x = x; m->z = z; m->n = n;
    jump_to(m, ea);
}

/* sub_808f (bank 1 $808F-$8093) */
void b1_finish_chr_upload_clear_flag_b1(M6 *m) {
    // Set accumulator to zero
    m->a = 0;
    // Store zero to tmp_00
    RAM(tmp_00) = 0;
}

/* sub_809c (bank 1 $809C-$811A) */
void b1_decode_rle_chr_tiles_b1(M6 *m)
{
    uint8_t a, x = m->x, y, c = 0, z = 0, n = 0, v = 0, tmp;
    uint16_t ea;
    unsigned sum;
    y = 0x00;
    ea = (uint16_t)((RAM(ptr_06) | ((uint16_t)RAM(pointer_pair_06_hi) << 8)) + y);
    if ((ea >> 8) != RAM(pointer_pair_06_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(pointer_pair_06_hi) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    RAM(ptr_21) = a;
    y++;
    ea = (uint16_t)((RAM(ptr_06) | ((uint16_t)RAM(pointer_pair_06_hi) << 8)) + y);
    if ((ea >> 8) != RAM(pointer_pair_06_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(pointer_pair_06_hi) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    RAM(ptr_21_hi) = a;
    y++;
    bus_write(m, 0x2006, RAM(ptr_03 + 1));
    bus_write(m, 0x2006, RAM(ptr_03));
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
    tmp = RAM(ptr_03);
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ptr_03) = a;
    a = RAM(ptr_1f_hi);
    tmp = RAM(ptr_03 + 1);
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    RAM(ptr_03 + 1) = a;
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
                if ((ea >> 8) != RAM(pointer_pair_06_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(pointer_pair_06_hi) << 8) | (ea & 0xFF)));
                a = bus_read(m, ea);
                y++;
                if (y == 0)
                    RAM(pointer_pair_06_hi)++;
                tmp = RAM(ptr_21);
                c = (a >= tmp);
                z = (a == tmp);
                if (z)
                    goto L_80FF;
                tmp = RAM(ptr_21_hi);
                c = (a >= tmp);
                z = (a == tmp);
                if (z)
                    goto L_80FB;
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
        jump_to(m, 0x803F);
        return;
L_80FB:
        x = 0xFF;
        if (x != 0)
            goto L_8101;
L_80FF:
        x = 0x00;
L_8101:
        ea = (uint16_t)((RAM(ptr_06) | ((uint16_t)RAM(pointer_pair_06_hi) << 8)) + y);
        if ((ea >> 8) != RAM(pointer_pair_06_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(pointer_pair_06_hi) << 8) | (ea & 0xFF)));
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
                n = (tmp >> 7) & 1;
                if (z) {
                    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
                    jump_to(m, 0x803F);
                    return;
                }
            }
            tmp = (uint8_t)(RAM(tmp_05) - 1);
            RAM(tmp_05) = tmp;
            z = (tmp == 0);
        } while (!z);
    } while (z);
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b1_sub_811b(m);
}

/* sub_811b (bank 1 $811B-$8126) */
void b1_upload_raw_chr_tile_16b_b1(M6 *m)
{
    uint8_t a, x, y, z = 0, n = 0;
    y = 0x00;
    x = 0x10;
    m->x = x; m->y = y;
    b1_sub_8174(m);
    x = m->x; y = m->y;
    a = 0x10;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->z = z; m->n = n;
    jump_to(m, 0x8159);
}

/* sub_8127 (bank 1 $8127-$8137) */
void b1_upload_1bpp_chr_tile_plane0_b1(M6 *m)
{
    uint8_t a, x, y, z = 0, n = 0;
    y = 0x00;
    x = 0x08;
    m->x = x; m->y = y;
    b1_sub_8174(m);
    y = m->y;
    x = 0x08;
    m->x = x;
    b1_sub_818a(m);
    x = m->x;
    a = 0x08;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->z = z; m->n = n;
    jump_to(m, 0x8159);
}

/* sub_8138 (bank 1 $8138-$8148) */
void b1_upload_1bpp_chr_tile_plane1_b1(M6 *m)
{
    uint8_t a, x, y, z = 0, n = 0;
    y = 0x00;
    x = 0x08;
    m->x = x;
    b1_sub_818a(m);
    x = 0x08;
    m->x = x; m->y = y;
    b1_sub_8174(m);
    x = m->x; y = m->y;
    a = 0x08;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->z = z; m->n = n;
    jump_to(m, 0x8159);
}

/* sub_8149 (bank 1 $8149-$8173) */
void b1_upload_1bpp_chr_tile_both_planes_b1(M6 *m)
{
    uint8_t a, x, y, c = 0, tmp;
    unsigned sum;
    y = 0x00;
    x = 0x08;
    m->x = x; m->y = y;
    b1_sub_8174(m);
    y = 0x00;
    x = 0x08;
    m->x = x; m->y = y;
    b1_sub_8174(m);
    x = m->x; y = m->y;
    a = 0x08;
    tmp = RAM(ptr_06);
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ptr_06) = a;
    a = RAM(pointer_pair_06_hi);
    tmp = 0x00;
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    RAM(pointer_pair_06_hi) = a;
    a = RAM(ptr_03);
    tmp = 0x10;
    sum = (unsigned)a + tmp;
    c = (sum > 0xFF);
    a = (uint8_t)sum;
    RAM(ptr_03) = a;
    a = RAM(ptr_03 + 1);
    tmp = 0x00;
    sum = (unsigned)a + tmp + c;
    a = (uint8_t)sum;
    RAM(ptr_03 + 1) = a;
    RAM(tmp_05)--;
    m->a = a; m->x = x; m->y = y;
}

/* sub_8174 (bank 1 $8174-$817D) */
void b1_copy_chr_bytes_to_ppudata_b1(M6 *m) {
    uint16_t base = RAM(ptr_06) | ((uint16_t)RAM(ptr_06 + 1) << 8);
    do {
        m->a = bus_read(m, base + m->y);
        bus_write(m, 0x2007, m->a);
        m->y++;
        m->x--;
    } while (m->x != 0);
}

/* sub_818a (bank 1 $818A-$8192) */
void b1_fill_zero_bytes_to_ppudata_b1(M6 *m) {
    m->a = 0;
    do {
        bus_write(m, 0x2007, m->a);
        m->x--;
    } while (m->x != 0);
}

/* load_stage5_entity_state_and_position (bank 1 $F513-$F53F) */
void b1_load_stage5_entity_state_and_position(M6 *m) {
    m->x = RAM(player_1_input);
    m->a = RAM(tmp_84 + m->x);
    
    m->c = 0;
    uint8_t old_a = m->a;
    m->a = old_a + 1;
    m->c = (m->a < old_a);
    m->v = ((m->a ^ old_a) & (m->a ^ 1) & 0x80) >> 7;
    m->z = (m->a == 0);
    m->n = (m->a & 0x80);
    
    while (1) {
        RAM(tmp_84 + m->x) = m->a;
        
        m->y = m->a;
        m->z = (m->y == 0);
        m->n = (m->y & 0x80);
        
        m->a = bus_read(m, 0xF4AB + m->y);
        m->z = (m->a == 0);
        m->n = (m->a & 0x80);
        
        if (m->z) {
            m->a = bus_read(m, 0xF4AC + m->y);
            m->z = (m->a == 0);
            m->n = (m->a & 0x80);
            continue;
        }
        break;
    }
    
    RAM(ent_state + m->x) = m->a;
    
    m->a = bus_read(m, 0xF4C5 + m->y);
    m->z = (m->a == 0);
    m->n = (m->a & 0x80);
    RAM(ent_x + m->x) = m->a;
    
    m->a = bus_read(m, 0xF4DF + m->y);
    m->z = (m->a == 0);
    m->n = (m->a & 0x80);
    RAM(ent_z + m->x) = m->a;
    
    m->a = bus_read(m, 0xF4F9 + m->y);
    m->z = (m->a == 0);
    m->n = (m->a & 0x80);
    RAM(ent_flags_4a3 + m->x) = m->a;
}

/* sub_f569 (bank 1 $F569-$F5FE) */
void b1_update_boss_shake_and_palette_fade_b1(M6 *m) {
    uint8_t x, y, a, carry, val, ex, f, rom1, rom2, res, yv;
    uint16_t sum, sub;

    RAM(scroll_gate) = 0x1E;

    x = 0x01;
    for (;;) {
        yv = RAM(ent_y + x);
        carry = (yv >= 0xE7) ? 1 : 0;

        if (yv != 0xE7) {
            a = carry ? 0xFE : 0x01;
            sum = (uint16_t)a + yv + carry;
            a = (uint8_t)sum;
            carry = (sum & 0x100) ? 1 : 0;
            RAM(ent_y + x) = a;
        }

        x--;
        if (x & 0x80) break;
    }

    RAM(tmp_c7) = 0x03;
    x = RAM(player_1_input);
    y = RAM(ent_state_575 + x);
    carry = (y >= 0x05) ? 1 : 0;

    if (y == 0x05) {
        f = RAM(ent_field_548 + x);
        f++;
        RAM(ent_field_548 + x) = f;

        a = f;
        a >>= 1;
        a >>= 1;
        y = a;

        if (y >= 0x1A) {
            RAM(ent_x_hi + x) = a;
        }

        x = 0x03;
        for (;;) {
            rom1 = bus_read(m, 0xF565 + x);
            rom2 = bus_read(m, 0xF540 + y);

            sub = (uint16_t)rom1 - rom2;
            res = (uint8_t)sub;
            carry = (sub & 0x100) ? 0 : 1;

            if (carry) {
                if (res >= 0x40) {
                    a = 0x20;
                } else {
                    a = res;
                }
            } else {
                a = 0x0F;
            }

            RAM(unknown_005f + x) = a;

            x--;
            if (x & 0x80) break;
        }

        RAM(0x9B) = 0x84;
        RAM(unknown_00c1) = 0x00;

        m->a = 0x00;
        m->x = x;
        m->y = y;
        return;
    }

    RAM(ent_field_548 + x) = 0x01;
    a = RAM(ent_pos_x + x);
    sub = (uint16_t)a - 0x60 - (carry ? 0 : 1);
    a = (uint8_t)sub;

    carry = (a >= 0x40) ? 1 : 0;
    if (carry) {
        ex = RAM(ent_x + x);
        ex++;
        RAM(ent_x + x) = ex;

        sum = (uint16_t)a + 0x40 + carry;
        a = (uint8_t)sum;
        carry = (sum & 0x100) ? 1 : 0;

        if (!carry) {
            ex = RAM(ent_x + x);
            ex--;
            RAM(ent_x + x) = ex;

            ex = RAM(ent_x + x);
            ex--;
            RAM(ent_x + x) = ex;
        }
    }

    a = RAM(ent_field_000c);
    a &= 0x02;
    a ^= RAM(ent_x + x);
    RAM(ent_x + x) = a;

    ex = RAM(ent_state_575 + x);
    ex--;
    RAM(ent_state_575 + x) = ex;

    if (y >= 0x80) {
        val = 0x89;
    } else if (y >= 0x40) {
        val = 0x87;
    } else {
        val = 0x8B;
    }

    RAM(unknown_03d1 + x) = val;

    m->a = val;
    m->x = x;
    m->y = y;
}

/* ---- Native C hardware shell (b1_wave14.c) ---- */
/* M15_SHELL: bank 1 GAMEPLAY $8012 $817E $F5FF */
/* Wave 14: Completes 100% of real non-vector Bank 1 code in native C11:
 *   - $817E upload_inverted_chr_tiles_817e (inverted CHR-RAM tile uploader)
 *   - $F5FF init_stage_entry_camera_and_players_b1 + $8012 slot12 dispatch */


void b1_upload_inverted_chr_tiles_817e(M6 *m)
{
    uint16_t base = (uint16_t)RAM(ptr_06) | ((uint16_t)RAM(ptr_06_hi) << 8);
    uint8_t x = m->x, y = m->y, a = m->a;
    int iters = 0;
    do {
        iters++;
        a = (uint8_t)(bus_read(m, (uint16_t)(base + y)) ^ 0xFFu);
        bus_write(m, 0x2007u, a);
        y++;
        x--;
    } while (x != 0);
    m->a = a; m->x = 0; m->y = y; m->z = 1; m->n = 0;
    m15_delay_cycles(m, iters * 16 + 5);
}

void b1_init_stage_entry_camera_and_players_b1(M6 *m)
{
    uint8_t a, x, y;
    RAM(unknown_0449) = RAM(level_id);
    RAM(level_id) = 0xFEu;
    RAM(unknown_00c2) = 0x00u;
    bus_write(m, 0x2001u, 0x00u);

    y = RAM(unknown_00dd);
    RAM(tmp_93) = (uint8_t)(m15_rom_read(m, 1u, (uint16_t)(0xF697u + y)) & 0x7Fu);
    far_call(m, 0x16u, 0x18u);

    y = RAM(unknown_00dd);
    RAM(unknown_008e) = m15_rom_read(m, 1u, (uint16_t)(0xF68Cu + y));
    RAM(tmp_8d) = m15_rom_read(m, 1u, (uint16_t)(0xF68Du + y));
    RAM(ent_field_0090) = m15_rom_read(m, 1u, (uint16_t)(0xF695u + y));
    RAM(unknown_008f) = m15_rom_read(m, 1u, (uint16_t)(0xF696u + y));

    for (x = 1u;; x--) {
        RAM(unknown_03d1 + x) = 0x00u;
        RAM(ent_x_hi + x) = m15_rom_read(m, 1u, (uint16_t)(0xF68Eu + y));
        RAM(ent_x + x) = m15_rom_read(m, 1u, (uint16_t)(0xF68Fu + y));
        RAM(ent_z_hi + x) = m15_rom_read(m, 1u, (uint16_t)(0xF690u + y));
        RAM(ent_z + x) = m15_rom_read(m, 1u, (uint16_t)(0xF691u + y));
        a = m15_rom_read(m, 1u, (uint16_t)(0xF692u + y));
        if ((a & 0x80u) == 0) {
            RAM(ent_y_hi + x) = a;
            RAM(ent_y + x) = m15_rom_read(m, 1u, (uint16_t)(0xF693u + y));
            RAM(ent_y_frac + x) = 0x00u;
        }
        RAM(tmp_84 + x) = m15_rom_read(m, 1u, (uint16_t)(0xF694u + y));
        RAM(ent_move_dir + x) = (uint8_t)(m15_rom_read(m, 1u, (uint16_t)(0xF697u + y)) & 0x80u);
        RAM(ent_flags_4a3 + x) = (uint8_t)((RAM(ent_flags_4a3 + x) & 0xDFu) | m15_rom_read(m, 1u, (uint16_t)(0xF699u + y)));
        if (x == 0)
            break;
    }
    a = m15_rom_read(m, 1u, (uint16_t)(0xF698u + y));
    RAM(zp_temp_1b) = a;
    RAM(tmp_34) = 0x00u;
    m->a = a; m->x = 0x00u; m->y = y; m->z = 1; m->n = 0;
    m15_delay_cycles(m, 220);
}

void b1_dispatch_b1_slot12_init_stage_entry(M6 *m)
{
    b1_init_stage_entry_camera_and_players_b1(m);
}
