/* ROM-free runtime data-format readers for Battletoads & Double Dragon (USA, NES).
 *
 * Implements the 5 binary formats documented in btdd-decomp/docs/DATA_FORMATS.md:
 *   1. BtddLevelMap       — Bank 5 level map, 4x4 metatile blocksets, attributes & Stage 2 $9E71 remap
 *   2. BtddMetaspriteIter — Bank 6 metasprite record & piece decoder (+ Stage 6 $A2DE pillar priority)
 *   3. BtddAnimOp         — Bank 0 entity animation bytecode VM decoder ($D282 / $D2C6)
 *   4. BtddWiseOp         — Bank 3 Dave Wise song/SFX pointer tables & SFX stream decoder
 *   5. BtddRleChr         — Banks 1/4/5/7 two-escape RLE CHR-RAM tile decompressor
 *
 * Strictly ROM-free: embeds ZERO copyrighted ROM data bytes; every byte is read dynamically from the
 * user's verified ROM image via rom_read() (or live RAM when L.map < $0800 on Stage 4). */
#ifndef BTDD_FORMATS_H
#define BTDD_FORMATS_H

#include "rom/rom.h"
#include <stdint.h>
#include <stddef.h>

/* ---- 1. Bank 5 Level Maps, 4x4 Metatiles & Stage 2 ($10 == 5) Screen Remapping ---- */

#define BTDD_B5_BLOCKS_LO     0xA4A1u
#define BTDD_B5_BLOCKS_HI     0xA4AEu
#define BTDD_B5_ATTR_LO       0xA4BBu
#define BTDD_B5_ATTR_HI       0xA4C8u
#define BTDD_B5_MAP_LO        0xA4D5u
#define BTDD_B5_MAP_HI        0xA4E2u
#define BTDD_B5_STAGE2_SEQ    0x9E71u
#define BTDD_STAGE2_SCREENS   111u /* $9E71..$9EDF */

typedef struct BtddLevelMap {
    int ok;
    uint16_t map_addr;    /* Bank 5 ROM address (>= $8000) or Stage 4 RAM buffer (< $0800) */
    uint16_t blocks_addr; /* Bank 5 ROM address (16 bytes/metatile, 4x4 tiles) */
    uint16_t attr_addr;   /* Bank 5 ROM address (1 byte/metatile, NES 2-bit quadrants) */
    int cols;
    int rows;
} BtddLevelMap;

static inline uint8_t btdd_b5_or_ram(const Rom *rom, const uint8_t *ram, uint16_t addr)
{
    if (addr < 0x0800u)
        return ram ? ram[addr] : 0u;
    if (addr >= 0x8000u)
        return rom_read(rom, 5, addr);
    return 0u;
}

static inline BtddLevelMap btdd_level_map_open(const Rom *rom, const uint8_t *ram)
{
    BtddLevelMap m = {0, 0, 0, 0, 0, 0};
    int idx = ram[0x0010u];
    if (ram[0x00EAu] && !(ram[0x00EAu] & 0x80u))
        idx = ram[0x00EAu] + 9;
    if (idx < 0 || idx > 12)
        return m;
    m.map_addr = (uint16_t)(rom_read(rom, 5, (uint16_t)(BTDD_B5_MAP_LO + idx)) |
                            ((uint16_t)rom_read(rom, 5, (uint16_t)(BTDD_B5_MAP_HI + idx)) << 8));
    m.blocks_addr = (uint16_t)(ram[0x00BCu] | ((uint16_t)ram[0x00BDu] << 8));
    m.attr_addr = (uint16_t)(ram[0x00BAu] | ((uint16_t)ram[0x00BBu] << 8));
    m.cols = ram[0x00BEu];
    if (!m.cols || m.blocks_addr < 0x8000u || m.attr_addr < 0x8000u)
        return m;
    if (m.map_addr < 0x0800u)
        m.rows = (0x0680 - (int)m.map_addr) / m.cols;
    else if (m.map_addr >= 0x8000u && m.blocks_addr > m.map_addr)
        m.rows = ((int)m.blocks_addr - (int)m.map_addr) / m.cols;
    m.ok = m.rows > 0;
    return m;
}

static inline int btdd_level_map_block(const Rom *rom, const uint8_t *ram, const BtddLevelMap *m, int bc, int br)
{
    if (!m->ok || bc < 0 || br < 0 || bc >= m->cols || br >= m->rows)
        return -1;
    return (int)btdd_b5_or_ram(rom, ram, (uint16_t)(m->map_addr + br * m->cols + bc));
}

static inline uint8_t btdd_level_map_tile(const Rom *rom, const uint8_t *ram, const BtddLevelMap *m, int block,
                                          int sub_tx, int sub_ty)
{
    return btdd_b5_or_ram(rom, ram, (uint16_t)(m->blocks_addr + (block << 4) + ((sub_ty & 3) << 2) + (sub_tx & 3)));
}

static inline uint8_t btdd_level_map_attr(const Rom *rom, const uint8_t *ram, const BtddLevelMap *m, int block)
{
    return btdd_b5_or_ram(rom, ram, (uint16_t)(m->attr_addr + block));
}

/* Stage 2 ($10 == 5) screen-sequence byte at Bank 5 $9E71[scr]:
 *   low nibble  = remapped 256px map screen index (0..7 inside the 64-col x 6-row map at $A52F)
 *   high nibble = horizontal strip vertical anchor ($90 / $B0 / $F0 -> strip top = (e & $F0) + camy - 96) */
static inline int btdd_stage2_screen_entry(const Rom *rom, int screen_idx)
{
    if (screen_idx < 0 || (unsigned)screen_idx >= BTDD_STAGE2_SCREENS)
        return -1;
    return (int)rom_read(rom, 5, (uint16_t)(BTDD_B5_STAGE2_SEQ + (unsigned)screen_idx));
}

static inline int btdd_stage2_strip_coords(const Rom *rom, int wx, int strip_y, int camy, int *out_mx, int *out_my)
{
    int e;
    if (wx < 0 || strip_y < 0 || strip_y >= 96)
        return 0;
    e = btdd_stage2_screen_entry(rom, wx >> 8);
    if (e < 0)
        return 0;
    *out_mx = ((e & 0x0F) << 8) | (wx & 0xFF);
    *out_my = ((e & 0xF0) + camy - 96) + strip_y;
    return *out_my >= 0;
}

/* ---- 2. Bank 6 Metasprite Records & Stage 6 Red-Hall Pillar Priority ---- */

#define BTDD_B6_SPECIAL_ENT   0x8041u
#define BTDD_B6_REC_LO_PLAYER 0xBFE1u
#define BTDD_B6_REC_HI_PLAYER 0xC192u
#define BTDD_B6_REC_LO_ENEMY  0xC093u
#define BTDD_B6_REC_HI_ENEMY  0xC244u
#define BTDD_B6_REC_LO_ALT    0xC2F6u
#define BTDD_B6_REC_HI_ALT    0xC319u
#define BTDD_B6_REC_MAX_PLAYER 0xB2u
#define BTDD_B6_REC_MAX_ENEMY  0xFFu
#define BTDD_B6_REC_MAX_ALT    0x23u
#define BTDD_B6_ST6_PILLARS   0xA360u /* 11 x 3-byte records {x_hi, x_lo, width} ($A360..$A380) */

typedef enum BtddMetaspriteTable {
    BTDD_MSPR_PLAYER = 0,
    BTDD_MSPR_ENEMY = 1,
    BTDD_MSPR_ALT = 2
} BtddMetaspriteTable;

typedef struct BtddMetaspritePiece {
    uint8_t tile;
    int x;        /* final screen X (relative to anchor ox) */
    int y;        /* final screen Y (OAM Y + 1) */
    uint8_t attr; /* resolved OAM attribute byte */
} BtddMetaspritePiece;

typedef struct BtddMetaspriteIter {
    const Rom *rom;
    uint16_t cur;
    int remaining;
    int ax, ay;
    int flip;
    uint8_t flags;
    uint8_t base_attr;
    uint8_t seq_tile;
    int is_player_seq;
    uint8_t origin_dx;
    int8_t origin_dy;
} BtddMetaspriteIter;

static inline uint16_t btdd_metasprite_record_addr(const Rom *rom, BtddMetaspriteTable tbl, uint8_t id)
{
    uint16_t lo_tbl, hi_tbl;
    unsigned limit;
    if (tbl == BTDD_MSPR_ALT) {
        lo_tbl = BTDD_B6_REC_LO_ALT;
        hi_tbl = BTDD_B6_REC_HI_ALT;
        limit = BTDD_B6_REC_MAX_ALT;
    } else if (tbl == BTDD_MSPR_PLAYER) {
        lo_tbl = BTDD_B6_REC_LO_PLAYER;
        hi_tbl = BTDD_B6_REC_HI_PLAYER;
        limit = BTDD_B6_REC_MAX_PLAYER;
    } else {
        lo_tbl = BTDD_B6_REC_LO_ENEMY;
        hi_tbl = BTDD_B6_REC_HI_ENEMY;
        limit = BTDD_B6_REC_MAX_ENEMY;
    }
    if (id >= limit)
        return 0u;
    return (uint16_t)(rom_read(rom, 6, (uint16_t)(lo_tbl + id)) |
                      ((uint16_t)rom_read(rom, 6, (uint16_t)(hi_tbl + id)) << 8));
}

static inline int btdd_metasprite_open(BtddMetaspriteIter *it, const Rom *rom, uint16_t rec, int slot, int ox, int sy,
                                       uint8_t flags_in)
{
    uint8_t hdr, base;
    it->rom = rom;
    it->remaining = 0;
    it->cur = 0;
    it->is_player_seq = 0;
    it->seq_tile = 0;
    if (rec < 0x8000u || rec > 0xFFFBu)
        return 0;
    it->flags = (uint8_t)(flags_in & 0x63u);
    it->flip = (it->flags & 0x40u) != 0;
    it->origin_dx = rom_read(rom, 6, rec);
    it->origin_dy = (int8_t)rom_read(rom, 6, (uint16_t)(rec + 1u));
    base = rom_read(rom, 6, (uint16_t)(rec + 2u));
    it->ax = it->flip ? (ox + (int)it->origin_dx - 7) : (ox - (int)it->origin_dx);
    it->ay = sy + (int)it->origin_dy;
    it->base_attr = (uint8_t)(base ^ it->flags);
    it->cur = (uint16_t)(rec + 3u);
    hdr = rom_read(rom, 6, it->cur++);
    if (!hdr)
        return 0;
    if (hdr & 0x80u) {
        it->remaining = (int)(hdr & 0x7Fu);
        if (it->cur < 0x8000u)
            return 0;
        it->seq_tile = rom_read(rom, 6, it->cur++);
        if (it->seq_tile < 3u) {
            it->is_player_seq = 1;
            if (slot == 1)
                it->seq_tile |= 0x10u;
        }
    } else {
        it->remaining = (int)hdr;
    }
    return it->remaining > 0;
}

static inline int btdd_metasprite_next(BtddMetaspriteIter *it, BtddMetaspritePiece *out)
{
    int dx, dy;
    if (it->remaining <= 0 || it->cur < 0x8000u || it->cur > 0xFFFCu)
        return 0;
    if (it->seq_tile) {
        out->tile = it->seq_tile;
        it->seq_tile = (uint8_t)(it->seq_tile + 1u);
    } else {
        out->tile = rom_read(it->rom, 6, it->cur++);
    }
    dx = (int)rom_read(it->rom, 6, it->cur++);
    dy = (int)rom_read(it->rom, 6, it->cur++);
    out->attr = (it->base_attr & 0x80u) ? (uint8_t)(rom_read(it->rom, 6, it->cur++) ^ it->flags) : it->base_attr;
    out->x = it->flip ? (it->ax - dx) : (it->ax + dx);
    out->y = it->ay - dy + 1;
    it->remaining--;
    return 1;
}

/* Bank 6 $A2DE (update_stage6_red_hall_sprite_buffer): returns 1 if a sprite tile at world X `tile_wx`
 * for an entity at ground Y `ent_y` falls behind one of the Stage 6 red-hall foreground pillars ($A360). */
static inline int btdd_stage6_red_hall_pillar_behind(const Rom *rom, uint8_t ent_y, int tile_wx)
{
    unsigned off;
    if (ent_y >= 0xD4u)
        return 0;
    /* Exact 6502 arithmetic at $A2E3..$A2EE: cmp #$D4 (C=0); sbc #$30 -> ent_y - $31; bit 7 picks start $0F vs $00 */
    off = (((uint8_t)(ent_y - 0x31u) & 0x80u) != 0) ? 0x0Fu : 0x00u;
    for (; off < 0x21u; off += 3u) {
        int px = ((int)rom_read(rom, 6, (uint16_t)(BTDD_B6_ST6_PILLARS + off)) << 8) |
                 (int)rom_read(rom, 6, (uint16_t)(BTDD_B6_ST6_PILLARS + off + 1u));
        int pw = (int)rom_read(rom, 6, (uint16_t)(BTDD_B6_ST6_PILLARS + off + 2u));
        if (tile_wx >= px && tile_wx < px + pw)
            return 1;
    }
    return 0;
}

/* ---- 3. Bank 0 Entity Animation Script Bytecode ($D282 / $D2C6) ---- */

#define BTDD_B0_ANIM_CMD_TBL 0xD2C6u /* 31 .addr entries ($E0..$FE) */

typedef enum BtddAnimKind {
    BTDD_ANIM_END = 0,
    BTDD_ANIM_FRAME = 1,
    BTDD_ANIM_CMD = 2,
    BTDD_ANIM_INVALID = 3
} BtddAnimKind;

typedef struct BtddAnimOp {
    BtddAnimKind kind;
    uint8_t raw;
    uint8_t cmd_index; /* 0..30 when kind == BTDD_ANIM_CMD */
    uint16_t handler;  /* Bank 0 handler address from $D2C6 when kind == BTDD_ANIM_CMD */
} BtddAnimOp;

static inline BtddAnimOp btdd_anim_decode_op(const Rom *rom, uint8_t op)
{
    BtddAnimOp a = {BTDD_ANIM_INVALID, op, 0, 0};
    if (op == 0x00u) {
        a.kind = BTDD_ANIM_END;
    } else if (op <= 0xDFu) {
        a.kind = BTDD_ANIM_FRAME;
    } else if (op <= 0xFEu) {
        uint16_t ptr_addr;
        a.kind = BTDD_ANIM_CMD;
        a.cmd_index = (uint8_t)(op & 0x1Fu);
        ptr_addr = (uint16_t)(BTDD_B0_ANIM_CMD_TBL + (unsigned)a.cmd_index * 2u);
        a.handler = (uint16_t)(rom_read(rom, 0, ptr_addr) | ((uint16_t)rom_read(rom, 0, (uint16_t)(ptr_addr + 1u)) << 8));
    }
    return a;
}

/* ---- 4. Bank 3 Dave Wise Audio Song/SFX Tables & SFX Stream Decoder ---- */

#define BTDD_B3_MUSIC_OP_TBL  0x8FF2u /* 84 .addr entries */
#define BTDD_B3_SFX_PTR_TBL   0x944Du /* 127 interleaved 2-byte LE pointers */
#define BTDD_B3_SONG_PTR_BASE 0x9DA1u /* 24 songs x 4 channels x 2 bytes LE */

typedef enum BtddWiseSfxKind {
    BTDD_WISE_SFX_END = 0,
    BTDD_WISE_SFX_OPCODE = 1,
    BTDD_WISE_SFX_HW_WRITE = 2
} BtddWiseSfxKind;

typedef struct BtddWiseSfxOp {
    BtddWiseSfxKind kind;
    uint8_t raw;
    uint8_t vol_nibble; /* bits 7:4 -> $4000,x when HW_WRITE */
    uint8_t period_hi;  /* bits 2:0 -> $4003,x when HW_WRITE */
    uint8_t opcode_idx; /* $01..$0F when OPCODE */
    uint16_t handler;   /* Bank 3 handler from $8FF2 when OPCODE */
} BtddWiseSfxOp;

static inline uint16_t btdd_wise_song_ch_ptr(const Rom *rom, unsigned song_id, unsigned ch)
{
    uint16_t a;
    if (song_id >= 24u || ch >= 4u)
        return 0u;
    a = (uint16_t)(BTDD_B3_SONG_PTR_BASE + (song_id * 4u + ch) * 2u);
    return (uint16_t)(rom_read(rom, 3, a) | ((uint16_t)rom_read(rom, 3, (uint16_t)(a + 1u)) << 8));
}

static inline uint16_t btdd_wise_sfx_ptr(const Rom *rom, unsigned sfx_id)
{
    uint16_t a;
    if (sfx_id >= 127u)
        return 0u;
    a = (uint16_t)(BTDD_B3_SFX_PTR_TBL + sfx_id * 2u);
    return (uint16_t)(rom_read(rom, 3, a) | ((uint16_t)rom_read(rom, 3, (uint16_t)(a + 1u)) << 8));
}

static inline BtddWiseSfxOp btdd_wise_decode_sfx_byte(const Rom *rom, uint8_t b)
{
    BtddWiseSfxOp op = {BTDD_WISE_SFX_END, b, 0, 0, 0, 0};
    if (b == 0x00u) {
        op.kind = BTDD_WISE_SFX_END;
    } else if (b < 0x10u) {
        uint16_t a = (uint16_t)(BTDD_B3_MUSIC_OP_TBL + (unsigned)b * 2u);
        op.kind = BTDD_WISE_SFX_OPCODE;
        op.opcode_idx = b;
        op.handler = (uint16_t)(rom_read(rom, 3, a) | ((uint16_t)rom_read(rom, 3, (uint16_t)(a + 1u)) << 8));
    } else {
        op.kind = BTDD_WISE_SFX_HW_WRITE;
        op.vol_nibble = (uint8_t)(b >> 4);
        op.period_hi = (uint8_t)(b & 0x07u);
    }
    return op;
}

/* ---- 5. Banks 1/4/5/7 Two-Escape RLE CHR Decompressor ---- */

typedef struct BtddRleChr {
    const Rom *rom;
    int bank;
    uint16_t addr;
    uint8_t esc_zero;
    uint8_t esc_ff;
    int run_rem;
    uint8_t run_val;
    int bytes_left;
} BtddRleChr;

static inline void btdd_rle_chr_init(BtddRleChr *st, const Rom *rom, int bank, uint16_t addr, int tile_count)
{
    st->rom = rom;
    st->bank = bank;
    st->esc_zero = rom_read(rom, bank, addr);
    st->esc_ff = rom_read(rom, bank, (uint16_t)(addr + 1u));
    st->addr = (uint16_t)(addr + 2u);
    st->run_rem = 0;
    st->run_val = 0;
    st->bytes_left = tile_count > 0 ? tile_count * 16 : 0;
}

static inline int btdd_rle_chr_next_byte(BtddRleChr *st, uint8_t *out)
{
    uint8_t b;
    if (st->bytes_left <= 0)
        return 0;
    if (st->run_rem > 0) {
        *out = st->run_val;
        st->run_rem--;
        st->bytes_left--;
        return 1;
    }
    b = rom_read(st->rom, st->bank, st->addr++);
    if (b == st->esc_zero || b == st->esc_ff) {
        uint8_t n = rom_read(st->rom, st->bank, st->addr++);
        st->run_val = (b == st->esc_ff) ? 0xFFu : 0x00u;
        st->run_rem = (n == 0u ? 256 : (int)n) - 1;
        *out = st->run_val;
        st->bytes_left--;
        return 1;
    }
    *out = b;
    st->bytes_left--;
    return 1;
}

#endif
