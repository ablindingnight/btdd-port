/* M15 standalone native C game engine runtime bridge (see m15.h / m15_api.h).
 *
 * Bridges compiled bank0.c..bank7.c routines directly onto a live Nes machine (PPU, APU, controllers,
 * AxROM bank switching, and runtime ROM data reads). Multi-instance safe (all state lives inside Nes,
 * zero hidden mutable game state), M7-mod safe (defers to cpu->exec_hook on watched mod addresses),
 * and M8/M13 save-state/rewind/netplay compatible. */
#include "m15.h"
#include "m15_api.h"
#include "rom/rom.h"
#include "runtime/cpu.h"
#include <stddef.h>
#include <string.h>

static int g_tables_ready = 0;
static int g_m15_mode = 1; /* 0 = pure C only, 1 = all non-polling C routines (default live play) */
static M15Fn g_dispatch[8][0x8000];
static int16_t g_entry_id[8][0x8000];
static uint8_t g_hook_map_pure[65536];
static uint8_t g_hook_map_all[65536];
static int g_c_count = 0;
static int g_pure_count = 0;
static uint64_t g_stat_c_calls = 0;
static uint64_t g_stat_far_calls = 0;
static const uint8_t *g_mod_watch_map = NULL;
static uint8_t g_entry_watched[2048];
static int g_entry_watch_ready = 0;

static void rebuild_entry_watch(void)
{
    int i, total = m15_rout_count + m15_extra_hook_count;
    memset(g_entry_watched, 0, sizeof g_entry_watched);
    if (!g_mod_watch_map) {
        g_entry_watch_ready = 1;
        return;
    }
    if (total > (int)(sizeof g_entry_watched))
        total = (int)(sizeof g_entry_watched);
    for (i = 0; i < total; i++) {
        const M15RoutInfo *ri = (i < m15_rout_count) ? &m15_routs[i] : &m15_extra_hooks[i - m15_rout_count];
        uint32_t a, end = ri->end >= ri->start ? (uint32_t)ri->end : (uint32_t)ri->start;
        if (ri->start < 0x8000u)
            continue;
        for (a = ri->start; a <= end; a++) {
            if (g_mod_watch_map[a]) {
                g_entry_watched[i] = 1;
                break;
            }
        }
    }
    g_entry_watch_ready = 1;
}

static inline const M15RoutInfo *get_rout_info(int eid)
{
    if (eid < m15_rout_count)
        return &m15_routs[eid];
    return &m15_extra_hooks[eid - m15_rout_count];
}

static void init_tables(void)
{
    int i, b, off;
    if (g_tables_ready)
        return;
    memset(g_dispatch, 0, sizeof g_dispatch);
    memset(g_hook_map_pure, 0, sizeof g_hook_map_pure);
    memset(g_hook_map_all, 0, sizeof g_hook_map_all);
    for (b = 0; b < 8; b++)
        for (off = 0; off < 0x8000; off++)
            g_entry_id[b][off] = -1;

    g_c_count = 0;
    g_pure_count = 0;
    for (i = 0; i < m15_rout_count; i++) {
        const M15RoutInfo *ri = &m15_routs[i];
        int b_i = ri->bank & 7;
        if (ri->flags & M15_FLAG_HAS_C) {
            g_c_count++;
            if (ri->flags & M15_FLAG_PURE)
                g_pure_count++;
        }
        if (ri->start >= 0x8000u) {
            g_entry_id[b_i][ri->start - 0x8000u] = (int16_t)i;
            if ((ri->flags & M15_FLAG_HAS_C) && ri->fn) {
                g_dispatch[b_i][ri->start - 0x8000u] = ri->fn;
                if (ri->flags & M15_FLAG_PURE)
                    g_hook_map_pure[ri->start] = 1;
                if (ri->flags & (M15_FLAG_LIVE_SAFE | M15_FLAG_GAMEPLAY_SAFE))
                    g_hook_map_all[ri->start] = 1;
            }
        }
    }
    for (i = 0; i < m15_extra_hook_count; i++) {
        const M15RoutInfo *ri = &m15_extra_hooks[i];
        int b_i = ri->bank & 7;
        if (ri->start >= 0x8000u && (ri->flags & M15_FLAG_HAS_C) && ri->fn &&
            g_entry_id[b_i][ri->start - 0x8000u] < 0) {
            g_entry_id[b_i][ri->start - 0x8000u] = (int16_t)(m15_rout_count + i);
            g_dispatch[b_i][ri->start - 0x8000u] = ri->fn;
            if (ri->flags & (M15_FLAG_LIVE_SAFE | M15_FLAG_GAMEPLAY_SAFE))
                g_hook_map_all[ri->start] = 1;
        }
    }
    g_tables_ready = 1;
}

static inline void sync_to_cpu(const M6 *m, Cpu *c)
{
    c->a = m->a;
    c->x = m->x;
    c->y = m->y;
    c->p = (uint8_t)((c->p & 0x3Cu) | (m->c ? CPU_C : 0) | (m->z ? CPU_Z : 0) |
                     (m->v ? CPU_V : 0) | (m->n ? CPU_N : 0));
    c->p_before = c->p;
}

static inline void sync_from_cpu(M6 *m, const Cpu *c)
{
    m->a = c->a;
    m->x = c->x;
    m->y = c->y;
    m->c = (c->p & CPU_C) ? 1u : 0u;
    m->z = (c->p & CPU_Z) ? 1u : 0u;
    m->v = (c->p & CPU_V) ? 1u : 0u;
    m->n = (c->p & CPU_N) ? 1u : 0u;
}

/* ---- M15 internal runtime contract (called by bank0.c..bank7.c) ---- */

uint8_t bus_read(M6 *m, uint16_t addr)
{
    Nes *nes = (Nes *)m->ctx;
    return cpu_bus_read(&nes->cpu, addr);
}

void bus_write(M6 *m, uint16_t addr, uint8_t value)
{
    Nes *nes = (Nes *)m->ctx;
    cpu_bus_write(&nes->cpu, addr, value);
}

uint8_t m15_get_s(M6 *m)
{
    Nes *nes = (Nes *)m->ctx;
    return nes->cpu.s;
}

uint8_t m15_rom_read(M6 *m, uint8_t bank, uint16_t addr)
{
    Nes *nes = (Nes *)m->ctx;
    return rom_read(nes->rom, bank & 7, addr);
}

void m15_delay_cycles(M6 *m, int cycles)
{
    Nes *nes = (Nes *)m->ctx;
    if (cycles > 0)
        cpu_add_cycles(&nes->cpu, cycles);
}

static inline int is_mod_watched(const Cpu *c, uint16_t addr)
{
    if (c->exec_hook && c->exec_watch[addr])
        return 1;
    if (g_mod_watch_map && g_mod_watch_map[addr])
        return 1;
    return 0;
}

static inline int is_entry_mod_watched(const Cpu *c, int eid, uint16_t addr)
{
    if (is_mod_watched(c, addr))
        return 1;
    if (g_mod_watch_map && eid >= 0 && eid < (int)(sizeof g_entry_watched)) {
        if (!g_entry_watch_ready)
            rebuild_entry_watch();
        if (g_entry_watched[eid])
            return 1;
    }
    return 0;
}

static int g_m15_aborted;

int m15_call_if_watched(M6 *m, uint16_t addr)
{
    Nes *nes = (Nes *)m->ctx;
    Cpu *c = &nes->cpu;
    CpuCallResult r;
    int eid = (addr >= 0x8000u) ? g_entry_id[nes->prg_bank & 7][addr - 0x8000u] : -1;
    if (!is_entry_mod_watched(c, eid, addr))
        return 0;
    sync_to_cpu(m, c);
    r = cpu_call(c, addr, 2000000);
    if (r != CPU_CALL_RETURNED)
        g_m15_aborted = 1;
    sync_from_cpu(m, c);
    return 1;
}

void m6_call(M6 *m, uint16_t addr)
{
    Nes *nes = (Nes *)m->ctx;
    Cpu *c = &nes->cpu;
    CpuCallResult r;
    if (addr >= 0x8000u) {
        int bank = nes->prg_bank & 7;
        int eid = g_entry_id[bank][addr - 0x8000u];
        if (eid >= 0) {
            const M15RoutInfo *ri = get_rout_info(eid);
            if ((ri->flags & M15_FLAG_HAS_C) && ri->fn &&
                (ri->flags & (M15_FLAG_LIVE_SAFE | M15_FLAG_GAMEPLAY_SAFE)) &&
                !(ri->flags & M15_FLAG_POLLS_2002) &&
                !is_entry_mod_watched(c, eid, addr)) {
                g_stat_c_calls++;
                ri->fn(m);
                return;
            }
        }
    }
    /* Fallback to 6502 interpreter for C_NO / non-C targets while keeping pc_hook_map active
     * so safe callees inside C_NO entity handlers still execute natively in C! */
    sync_to_cpu(m, c);
    r = cpu_call(c, addr, 2000000);
    if (r != CPU_CALL_RETURNED)
        g_m15_aborted = 1;
    sync_from_cpu(m, c);
}

void jump_to(M6 *m, uint16_t target)
{
    m6_call(m, target);
}

void far_call(M6 *m, uint8_t bank_index, uint8_t slot)
{
    Nes *nes = (Nes *)m->ctx;
    int caller_bank = nes->prg_bank & 7;
    uint8_t bank_byte = rom_read(nes->rom, caller_bank, (uint16_t)(0xFFB3u + bank_index));
    int target_bank = bank_byte & 7;
    uint16_t target_pc = (uint16_t)(0x8000u | (unsigned)slot);
    int eid = (slot < 0x80u) ? g_entry_id[target_bank][target_pc - 0x8000u] : -1;
    M15Fn fn = (eid >= 0) ? g_dispatch[target_bank][target_pc - 0x8000u] : NULL;

    /* Native C->C cross-bank trampoline ($FFCB + $8000) when target is in C and safe to run directly */
    if (fn && bank_index < 0x18u && rom_read(nes->rom, caller_bank, 0xFFCB) == 0xA9u &&
        (get_rout_info(eid)->flags & (M15_FLAG_LIVE_SAFE | M15_FLAG_GAMEPLAY_SAFE)) &&
        !(get_rout_info(eid)->flags & M15_FLAG_POLLS_2002) &&
        !is_entry_mod_watched(&nes->cpu, eid, target_pc)) {
        uint8_t saved_13 = nes->ram[0x13];
        uint8_t saved_34 = (uint8_t)caller_bank;
        nes->ram[0x34] = saved_34;
        nes->ram[0x13] = slot;
        cpu_bus_write(&nes->cpu, (uint16_t)(0xFFB3u + bank_index), bank_byte);
        m->a = bank_byte;
        m->x = slot;
        m->y = bank_index;
        m->z = (bank_byte == 0);
        m->n = (bank_byte >> 7) & 1u;
        g_stat_far_calls++;
        fn(m);
        {
            uint8_t ret_idx = nes->ram[0x34];
            uint8_t ret_byte = rom_read(nes->rom, nes->prg_bank & 7, (uint16_t)(0xFFB3u + ret_idx));
            nes->ram[0x13] = saved_13;
            cpu_bus_write(&nes->cpu, (uint16_t)(0xFFB3u + ret_idx), ret_byte);
            m->a = ret_byte;
            m->y = ret_idx;
            m->z = (ret_byte == 0);
            m->n = (ret_byte >> 7) & 1u;
        }
        return;
    }

    m->x = slot;
    m->y = bank_index;
    m6_call(m, 0xFFCB);
}

/* ---- Live Nes PC-hook dispatcher ---- */

static int on_m15_hook(void *ctx, Cpu *cpu)
{
    Nes *nes = (Nes *)ctx;
    uint16_t pc = cpu->pc;
    int bank, eid;
    const M15RoutInfo *ri;
    M6 m;
    uint64_t cyc_before;
    uint8_t lo, hi;

    if (pc < 0x8000u)
        return 0;
    /* Defer to M7 mod hooks (e.g. starting lives, cheats) on watched addresses */
    if (cpu->exec_hook && cpu->exec_watch[pc])
        return 0;
    bank = nes->prg_bank & 7;
    eid = g_entry_id[bank][pc - 0x8000u];
    if (eid < 0)
        return 0;
    if (is_entry_mod_watched(cpu, eid, pc))
        return 0;
    ri = get_rout_info(eid);
    if (!(ri->flags & M15_FLAG_HAS_C) || !ri->fn)
        return 0;
    if (g_m15_mode == 0 && !(ri->flags & M15_FLAG_PURE))
        return 0;
    if (g_m15_mode != 0 && !(ri->flags & (M15_FLAG_LIVE_SAFE | M15_FLAG_GAMEPLAY_SAFE)))
        return 0;

    /* Guard b0:$8688 update_all_entities: defer to 6502 whenever any active slot holds a stage-transition
     * boss type ($33/$3C/$3D/$4A/$4F/$5A) or a player is dead/dying/0-lives (Game Over / stage clear needs PPU). */
    if (bank == 0 && pc == 0x8688u) {
        if ((nes->ram[0x03C2u] != 0 && (nes->ram[0x0011u] == 0 || (nes->ram[0x0011u] & 0x80u) || (nes->ram[0x0575u] & 0x80u))) ||
            (nes->ram[0x03C3u] != 0 && (nes->ram[0x0012u] == 0 || (nes->ram[0x0012u] & 0x80u) || (nes->ram[0x0576u] & 0x80u))))
            return 0;
        for (int s = 2; s < 15; s++) {
            uint8_t t = nes->ram[0x03C2u + s];
            if ((t == 0x33u && nes->ram[0x0584u + s] >= 0xF0u) ||
                t == 0x3Cu || t == 0x3Du || t == 0x4Au || t == 0x4Fu || t == 0x5Au)
                return 0;
        }
    }

    int est = ri->est_cycles ? (int)ri->est_cycles : 12;
    int in_gp_window = (nes->ppu.model == PPU_MODEL_OLD && nes->ram[0x14] == 0x80 &&
                        (nes->ppu.status & 0x40) && nes->ppu.scanline >= 32 && nes->ppu.scanline < 195);
    /* Stage 2 ($10 == 5) puts its Sprite-0 scroll split near scanline 155 ($855F), AFTER nametable
     * prep ($9F08), CHR sprite staging ($FD6C), and OAM rendering ($80D9) on scanlines 44..125. */
    int in_s2_pre_split = (nes->ppu.model == PPU_MODEL_OLD && nes->ram[0x10] == 5 &&
                           nes->ram[0x14] == 0x80 && !(nes->ppu.status & 0x40) &&
                           nes->ppu.scanline >= 32 && nes->ppu.scanline < 120);
    if ((ri->flags & M15_FLAG_LIVE_SAFE) && (int32_t)(est * CPU_CYCLE_UNITS) <= cpu->budget) {
        /* Straight-line routine fits inside the current scanline budget: safe anywhere (title, HUD, New PPU). */
    } else if ((ri->flags & (M15_FLAG_LIVE_SAFE | M15_FLAG_GAMEPLAY_SAFE)) && in_gp_window) {
        /* Safe post-Sprite-0 active gameplay window (scanlines 32..194, well before VBlank). */
        int32_t max_units = (int32_t)(215 - nes->ppu.scanline) * (341 * 16);
        if ((int32_t)(est * CPU_CYCLE_UNITS) > max_units)
            return 0;
    } else if ((ri->flags & (M15_FLAG_LIVE_SAFE | M15_FLAG_GAMEPLAY_SAFE)) && in_s2_pre_split) {
        /* Safe Stage 2 pre-Sprite-0 window (must finish well before scanline ~155 scroll split). */
        int32_t max_units = (int32_t)(138 - nes->ppu.scanline) * (341 * 16);
        if ((int32_t)(est * CPU_CYCLE_UNITS) > max_units)
            return 0;
    } else {
        return 0;
    }

    sync_from_cpu(&m, cpu);
    m.ram = nes->ram;
    m.ctx = nes;
    cyc_before = cpu->cycles;
    g_m15_aborted = 0;
    g_stat_c_calls++;
    ri->fn(&m);
    sync_to_cpu(&m, cpu);

    /* If a nested interpreter fallback unwound the stack, jammed, or hit its instruction limit,
     * propagate that abnormal state directly instead of popping over the caller's stack frame. */
    if (g_m15_aborted) {
        g_m15_aborted = 0;
        return 1;
    }

    /* Simulate RTS: pop return address from 6502 stack and advance PC by 1 */
    lo = nes->ram[0x100u + (++cpu->s)];
    hi = nes->ram[0x100u + (++cpu->s)];
    cpu->pc = (uint16_t)((((uint16_t)hi << 8) | lo) + 1u);

    /* If routine did not already charge explicit delay cycles, charge its static baseline estimate */
    if (cpu->cycles == cyc_before)
        cpu_add_cycles(cpu, est);
    return 1;
}

/* ---- Public M15 API ---- */

void m15_attach(Nes *nes)
{
    init_tables();
    if (!nes)
        return;
    nes->cpu.pc_hook_map = (g_m15_mode == 0) ? g_hook_map_pure : g_hook_map_all;
    nes->cpu.pc_hook = on_m15_hook;
}

void m15_detach(Nes *nes)
{
    if (!nes)
        return;
    if (nes->cpu.pc_hook == on_m15_hook) {
        nes->cpu.pc_hook = NULL;
        nes->cpu.pc_hook_map = NULL;
    }
}

int m15_is_attached(const Nes *nes)
{
    return nes && nes->cpu.pc_hook == on_m15_hook;
}

void m15_set_mode(int mode)
{
    g_m15_mode = mode ? 1 : 0;
}

void m15_set_mod_watch(const uint8_t *pc_map)
{
    g_mod_watch_map = pc_map;
    g_entry_watch_ready = 0;
    if (g_tables_ready)
        rebuild_entry_watch();
}

int m15_routine_count(void)
{
    init_tables();
    return g_c_count;
}

int m15_total_routines(void)
{
    init_tables();
    return m15_rout_count;
}

int m15_pure_count(void)
{
    init_tables();
    return g_pure_count;
}

void m15_get_stats(uint64_t *c_calls, uint64_t *far_calls)
{
    if (c_calls)
        *c_calls = g_stat_c_calls;
    if (far_calls)
        *far_calls = g_stat_far_calls;
}

void m15_reset_stats(void)
{
    g_stat_c_calls = 0;
    g_stat_far_calls = 0;
}
