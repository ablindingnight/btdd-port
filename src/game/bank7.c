/* M15 Bank 7 native C routines (generated from verified M6 C; contains no ROM data). */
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

/* Forward declarations for all routines in bank 7 */
void b7_clear_stage7_vram_with_zero(M6 *m);
void b7_copy_ptr06_to_ppudata(M6 *m);
void b7_decode_rle_chr_tiles_b7(M6 *m);
void b7_dispatch_b7_slot03_load_chr_set(M6 *m);
void b7_dispatch_b7_slot06_load_chr_set(M6 *m);
void b7_dispatch_b7_slot09_load_chr_set(M6 *m);
void b7_dispatch_b7_slot0c_load_chr_set(M6 *m);
void b7_dispatch_b7_slot0f_load_chr_set(M6 *m);
void b7_dispatch_b7_slot12_load_chr_set(M6 *m);
void b7_dispatch_b7_slot15_install_ram_blit(M6 *m);
void b7_e_80e4(M6 *m);
void b7_finish_chr_upload_clear_flag_b7(M6 *m);
void b7_init_sprite0_oam_and_install_ram_chr_copy(M6 *m);
void b7_load_chr_tile_set_from_table_b7(M6 *m);
void b7_load_subroutine_pointer_from_table(M6 *m);
void b7_loc_80e2(M6 *m);
void b7_sub_801b(M6 *m);
void b7_sub_80dd(M6 *m);
void b7_sub_8164(M6 *m);
void b7_sub_81e3(M6 *m);
void b7_sub_823c(M6 *m);
void b7_update_vram_tiles(M6 *m);
void b7_upload_1bpp_chr_tile_both_planes_b7(M6 *m);
void b7_upload_1bpp_chr_tile_plane0_b7(M6 *m);
void b7_upload_inverted_chr_tiles_8246(M6 *m);
void b7_upload_raw_chr_tile_16b_b7(M6 *m);
void b7_upload_stage7_chr_plane_pair(M6 *m);
void b7_vram_update_tiles(M6 *m);

void b7_e_80e4(M6 *m) { m6_call(m, 0x80E4u); }
void b7_loc_80e2(M6 *m) { b7_load_chr_tile_set_from_table_b7(m); }
void b7_sub_801b(M6 *m) { b7_init_sprite0_oam_and_install_ram_chr_copy(m); }
void b7_sub_80dd(M6 *m) { b7_finish_chr_upload_clear_flag_b7(m); }
void b7_sub_8164(M6 *m) { b7_decode_rle_chr_tiles_b7(m); }
void b7_sub_81e3(M6 *m) { b7_upload_raw_chr_tile_16b_b7(m); }
void b7_sub_823c(M6 *m) { b7_copy_ptr06_to_ppudata(m); }

/* sub_8003 (bank 7 $8003-$8005) */
void b7_dispatch_b7_slot03_load_chr_set(M6 *m) {
    b7_loc_80e2(m);
    return;
}

/* sub_8006 (bank 7 $8006-$8008) */
void b7_dispatch_b7_slot06_load_chr_set(M6 *m)
{
    b7_loc_80e2(m);
}

/* sub_8009 (bank 7 $8009-$800B) */
void b7_dispatch_b7_slot09_load_chr_set(M6 *m)
{
    b7_loc_80e2(m);
}

/* sub_800c (bank 7 $800C-$800E) */
void b7_dispatch_b7_slot0c_load_chr_set(M6 *m)
{
    b7_loc_80e2(m);
}

/* sub_800f (bank 7 $800F-$8011) */
void b7_dispatch_b7_slot0f_load_chr_set(M6 *m)
{
    b7_loc_80e2(m);
}

/* sub_8012 (bank 7 $8012-$8014) */
void b7_dispatch_b7_slot12_load_chr_set(M6 *m) {
    // Delegate to the actual implementation at $80E2
    b7_loc_80e2(m);
    return;
}

/* sub_8015 (bank 7 $8015-$8017) */
void b7_dispatch_b7_slot15_install_ram_blit(M6 *m) {
    // Tail jump to sub_801b
    b7_sub_801b(m);
    return;
}

/* update_vram_tiles (bank 7 $8018-$801A) */
void b7_update_vram_tiles(M6 *m) {
    // Direct tail call to the VRAM tile update routine.
    b7_vram_update_tiles(m);
    return;
}

/* sub_801b (bank 7 $801B-$804E) */
void b7_init_sprite0_oam_and_install_ram_chr_copy(M6 *m)
{
    uint8_t a, x, y;
    x = 0x07;
    a = RAM(level_load_step);
    if (a != 0x07) {
        x = 0x0B;
        if (a == 0x02)
            goto L_8031;
        x = 0x0F;
        if (a == 0x05)
            goto L_8031;
        x = 0x03;
    }
L_8031:
    y = 0x03;
    do {
        if (((0x4F + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8000 | ((0x4F + x) & 0xFF)));
        a = bus_read(m, (uint16_t)(0x804F + x));
        RAM(oam_buffer + y) = a;
        x--;
        y--;
    } while ((y & 0x80) == 0);
    RAM(ptr_a3) = 0x10;
    x = 0x82;
    do {
        if (((0xDD + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x7F00 | ((0xDD + x) & 0xFF)));
        a = bus_read(m, (uint16_t)(0x7FDD + x));
        RAM(unknown_0700 + x) = a;
        x++;
    } while (x != 0);
    RAM(unknown_00a2) = x;
    m->a = a; m->x = x; m->y = y;
}

/* sub_80dd (bank 7 $80DD-$80E1) */
void b7_finish_chr_upload_clear_flag_b7(M6 *m) {
    // Set accumulator to zero and store it in tmp_00
    m->a = 0;
    RAM(tmp_00) = m->a;
}

/* loc_80e2 (bank 7 $80E2-$814D) */
void b7_load_chr_tile_set_from_table_b7(M6 *m)
{
    uint8_t a, x, y, c = 0, v = 0, tmp;
    uint16_t ea;
    unsigned sum;
    x = RAM(zp_temp_1b);
    RAM(tmp_00) = 0x01;
    (void)bus_read(m, 0x2002);
    if (((0x5B + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8200 | ((0x5B + x) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x825B + x));
    RAM(ptr_01) = a;
    if (((0x5C + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8200 | ((0x5C + x) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x825C + x));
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
L_810C:
    y = 0x00;
    ea = (uint16_t)((RAM(ptr_01) | ((uint16_t)RAM(ptr_01_hi) << 8)) + y);
    if ((ea >> 8) != RAM(ptr_01_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(ptr_01_hi) << 8) | (ea & 0xFF)));
    a = bus_read(m, ea);
    if (a == 0) {
        m->a = a; m->x = x; m->y = y;
        b7_sub_80dd(m);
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
        b7_sub_8164(m);
        return;
    }
L_8135:
    if (RAM(tmp_05) == 0)
        goto L_810C;
    bus_write(m, 0x2006, RAM(ptr_03 + 1));
    bus_write(m, 0x2006, RAM(ptr_03));
    a = RAM(stage_counter);
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    if (c) {
        m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
        b7_load_subroutine_pointer_from_table(m);
        return;
    }
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b7_load_subroutine_pointer_from_table(m);
    x = m->x; y = m->y; v = m->v;
    goto L_8135;
}

/* load_subroutine_pointer_from_table (bank 7 $814E-$815B) */
void b7_load_subroutine_pointer_from_table(M6 *m)
{
    uint8_t a = m->a, x, z = 0, n = 0;
    uint16_t ea;
    x = a;
    if (((0x5C + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8100 | ((0x5C + x) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x815C + x));
    RAM(ptr_26) = a;
    if (((0x5D + x) & 0x100) != 0) (void)bus_read(m, (uint16_t)(0x8100 | ((0x5D + x) & 0xFF)));
    a = bus_read(m, (uint16_t)(0x815D + x));
    z = (a == 0);
    n = (a >> 7) & 1;
    RAM(ptr_26_hi) = a;
    ea = (uint16_t)(RAM(ptr_26) | ((uint16_t)RAM(ptr_26_hi) << 8));
    m->a = a; m->x = x; m->z = z; m->n = n;
    jump_to(m, ea);
}

/* sub_8164 (bank 7 $8164-$81E2) */
void b7_decode_rle_chr_tiles_b7(M6 *m)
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
                    goto L_81C7;
                tmp = RAM(ptr_21_hi);
                c = (a >= tmp);
                z = (a == tmp);
                if (z)
                    goto L_81C3;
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
        jump_to(m, 0x810C);
        return;
L_81C3:
        x = 0xFF;
        if (x != 0)
            goto L_81C9;
L_81C7:
        x = 0x00;
L_81C9:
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
                    jump_to(m, 0x810C);
                    return;
                }
            }
            tmp = (uint8_t)(RAM(tmp_05) - 1);
            RAM(tmp_05) = tmp;
            z = (tmp == 0);
        } while (!z);
    } while (z);
    m->a = a; m->x = x; m->y = y; m->c = c; m->v = v;
    b7_sub_81e3(m);
}

/* sub_81e3 (bank 7 $81E3-$81EE) */
void b7_upload_raw_chr_tile_16b_b7(M6 *m)
{
    uint8_t a, x, y, z = 0, n = 0;
    y = 0x00;
    x = 0x10;
    m->x = x; m->y = y;
    b7_sub_823c(m);
    x = m->x; y = m->y;
    a = 0x10;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->z = z; m->n = n;
    jump_to(m, 0x8221);
}

/* sub_81ef (bank 7 $81EF-$81FF) */
void b7_upload_1bpp_chr_tile_plane0_b7(M6 *m)
{
    uint8_t a, x, y, z = 0, n = 0;
    y = 0x00;
    x = 0x08;
    m->x = x; m->y = y;
    b7_sub_823c(m);
    y = m->y;
    x = 0x08;
    m->x = x;
    b7_clear_stage7_vram_with_zero(m);
    x = m->x;
    a = 0x08;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->z = z; m->n = n;
    jump_to(m, 0x8221);
}

/* sub_8200 (bank 7 $8200-$8210) */
void b7_upload_stage7_chr_plane_pair(M6 *m)
{
    uint8_t a, x, y, z = 0, n = 0;
    y = 0x00;
    x = 0x08;
    m->x = x;
    b7_clear_stage7_vram_with_zero(m);
    x = 0x08;
    m->x = x; m->y = y;
    b7_sub_823c(m);
    x = m->x; y = m->y;
    a = 0x08;
    z = (a == 0);
    n = (a >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->z = z; m->n = n;
    jump_to(m, 0x8221);
}

/* sub_8211 (bank 7 $8211-$823B) */
void b7_upload_1bpp_chr_tile_both_planes_b7(M6 *m)
{
    uint8_t a, x, y, c = 0, tmp;
    unsigned sum;
    y = 0x00;
    x = 0x08;
    m->x = x; m->y = y;
    b7_sub_823c(m);
    y = 0x00;
    x = 0x08;
    m->x = x; m->y = y;
    b7_sub_823c(m);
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

/* sub_823c (bank 7 $823C-$8245) */
void b7_copy_ptr06_to_ppudata(M6 *m)
{
    uint8_t a, x = m->x, y = m->y;
    uint16_t ea;
    do {
        ea = (uint16_t)((RAM(ptr_06) | ((uint16_t)RAM(pointer_pair_06_hi) << 8)) + y);
        if ((ea >> 8) != RAM(pointer_pair_06_hi)) (void)bus_read(m, (uint16_t)(((uint16_t)RAM(pointer_pair_06_hi) << 8) | (ea & 0xFF)));
        a = bus_read(m, ea);
        bus_write(m, 0x2007, a);
        y++;
        x--;
    } while (x != 0);
    m->a = a; m->x = x; m->y = y;
}

/* clear_stage7_vram_with_zero (bank 7 $8252-$825A) */
void b7_clear_stage7_vram_with_zero(M6 *m) {
    m->a = 0;
    uint8_t count = m->x;
    do {
        bus_write(m, 0x2007, m->a);
        count--;
    } while (count != 0);
    m->x = 0;
}

/* vram_update_tiles (bank 7 $EC4C-$ED19) */
void b7_vram_update_tiles(M6 *m)
{
    uint8_t a, x, y = m->y, c = 0, z = 0, n = 0, v = 0, tmp;
    uint16_t ea;
    unsigned sum;
    a = RAM(zp_temp_1b);
    tmp = 0x03;
    c = (a >= tmp);
    a = 0x21;
    tmp = 0x00;
    sum = (unsigned)a + tmp + c;
    v = ((~(a ^ tmp) & (a ^ sum)) & 0x80) != 0;
    a = (uint8_t)sum;
    c = (a >> 7) & 1;
    a = (uint8_t)(a << 1);
    x = a;
    z = (x == 0);
    n = (x >> 7) & 1;
    m->a = a; m->x = x; m->y = y; m->c = c; m->z = z; m->n = n; m->v = v;
    b7_e_80e4(m);
    y = RAM(zp_temp_1b);
    a = bus_read(m, (uint16_t)(0xED1A + y));
    RAM(ptr_1f) = a;
    a = bus_read(m, (uint16_t)(0xED1F + y));
    RAM(ptr_1f_hi) = a;
    RAM(ptr_26_hi) = 0x00;
    RAM(ptr_26) = 0x20;
    x = 0x80;
    a = 0x02;
    RAM(ent_flags_4b2) = x;
    RAM(unknown_04b3) = a;
    a = 0x38;
    RAM(zp_temp_1b) = a;
    RAM(tmp_1c) = a;
    y = 0x00;
    RAM(tmp_1e) = y;
    y--;
    do {
        do {
            y++;
            ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
            a = bus_read(m, ea);
            if (a != 0) {
                RAM(zp_cur_atk_id) = a;
                a = 0x01;
                tmp = RAM(zp_cur_atk_id);
                c = (tmp >> 7) & 1;
                tmp = (uint8_t)(tmp << 1);
                RAM(zp_cur_atk_id) = tmp;
                tmp = (uint8_t)((a << 1) | c);
                a = tmp;
                tmp = RAM(zp_cur_atk_id);
                c = (tmp >> 7) & 1;
                tmp = (uint8_t)(tmp << 1);
                RAM(zp_cur_atk_id) = tmp;
                tmp = (uint8_t)((a << 1) | c);
                a = tmp;
                tmp = RAM(zp_cur_atk_id);
                c = (tmp >> 7) & 1;
                tmp = (uint8_t)(tmp << 1);
                RAM(zp_cur_atk_id) = tmp;
                tmp = (uint8_t)((a << 1) | c);
                a = tmp;
                tmp = RAM(zp_cur_atk_id);
                c = (tmp >> 7) & 1;
                tmp = (uint8_t)(tmp << 1);
                RAM(zp_cur_atk_id) = tmp;
                tmp = (uint8_t)((a << 1) | c);
                a = tmp;
                bus_write(m, 0x2006, a);
                bus_write(m, 0x2006, RAM(zp_cur_atk_id));
                (void)bus_read(m, 0x2007);
                x = 0x0F;
                do {
                    a = bus_read(m, 0x2007);
                    RAM(unknown_0100 + x) = a;
                    x--;
                } while ((x & 0x80) == 0);
                x = 0x0F;
                bus_write(m, 0x2006, RAM(ptr_26_hi));
                a = RAM(ptr_26);
                bus_write(m, 0x2006, a);
                a = (uint8_t)(a + 0x10);
                z = (a == 0);
                RAM(ptr_26) = a;
                if (z)
                    RAM(ptr_26_hi)++;
                do {
                    bus_write(m, 0x2007, RAM(unknown_0100 + x));
                    x--;
                } while ((x & 0x80) == 0);
                x = RAM(tmp_1e);
                a = RAM(zp_temp_1b);
                a = (uint8_t)(a << 1);
                a = (uint8_t)(a << 1);
                c = (a >> 7) & 1;
                a = (uint8_t)(a << 1);
                a |= RAM(tmp_1c);
                tmp = (uint8_t)((a >> 1) | (c << 7));
                a = tmp;
                RAM(ent_state_flag + 3 + x) = a;
                x++;
                RAM(tmp_1e) = x;
                RAM(ent_flags_4b2)++;
            }
            a = RAM(zp_temp_1b);
            a = (uint8_t)(a - 0x08);
            a &= 0x38;
            RAM(zp_temp_1b) = a;
        } while (a != 0x38);
        a = RAM(tmp_1c);
        a = (uint8_t)(a - 0x08);
        n = (a >> 7) & 1;
        RAM(tmp_1c) = a;
    } while (!n);
    y++;
    z = (y == 0);
    RAM(tmp_1c) = y;
    if (!z)
        goto L_ED0D;
L_ECF9:
    tmp = RAM(zp_temp_1b);
    tmp >>= 1;
    RAM(zp_temp_1b) = tmp;
    tmp = RAM(zp_temp_1b);
    tmp >>= 1;
    RAM(zp_temp_1b) = tmp;
    a = RAM(zp_temp_1b);
L_ECFF:
    a &= 0x03;
    a |= RAM(unknown_04b3 + x);
    RAM(unknown_04b3 + x) = a;
    x--;
    if (x == 0) {
        m->a = a; m->x = x; m->y = y;
        return;
    }
    y--;
    if (y != 0)
        goto L_ECF9;
L_ED0D:
    y = RAM(tmp_1c);
    RAM(tmp_1c)++;
    ea = (uint16_t)((RAM(ptr_1f) | ((uint16_t)RAM(ptr_1f_hi) << 8)) + y);
    a = bus_read(m, ea);
    RAM(zp_temp_1b) = a;
    y = 0x04;
    if (y != 0)
        goto L_ECFF;
    m->a = a; m->x = x; m->y = y;
}

/* ---- Native C hardware shell (b7_wave14.c) ---- */
/* M15_SHELL: bank 7 GAMEPLAY $8246 */
/* Wave 14: Completes 100% of real non-vector Bank 7 code in native C11:
 *   - $8246 upload_inverted_chr_tiles_8246 (inverted CHR-RAM tile uploader) */

void b7_upload_inverted_chr_tiles_8246(M6 *m)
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
