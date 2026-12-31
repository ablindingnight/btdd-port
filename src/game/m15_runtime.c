/* M15 standalone native C game engine runtime bridge (see m15.h / m15_api.h).
 *
 * Bridges compiled bank0.c..bank7.c routines directly onto a live Nes machine (PPU, APU, controllers,
 * AxROM bank switching, and runtime ROM data reads). Multi-instance safe (all state lives inside Nes,
 * zero hidden mutable game state), M7-mod safe (defers to cpu->exec_hook on watched mod addresses),
 * and M8/M13 save-state/rewind/netplay compatible. */
#include "m15.h"
#include "m15_api.h"
#include "m15_exact.h"
#include "rom/rom.h"
#include "runtime/cpu.h"
#include <stddef.h>
#include <string.h>

static int g_tables_ready = 0;
static int g_m15_mode = 1; /* 0 = reviewed pure paths, 1 = all reviewed paths */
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
                if (m15_has_contract(ri)) {
                    if (ri->flags & M15_FLAG_PURE)
                        g_hook_map_pure[ri->start] = 1;
                    if (ri->flags & (M15_FLAG_LIVE_SAFE | M15_FLAG_GAMEPLAY_SAFE))
                        g_hook_map_all[ri->start] = 1;
                } else if (m15_has_inline(ri)) {
                    if (ri->flags & M15_FLAG_PURE)
                        g_hook_map_pure[ri->start] = 1;
                    g_hook_map_all[ri->start] = 1;
                }
            } else if (m15_has_inline(ri)) {
                if (ri->flags & M15_FLAG_PURE)
                    g_hook_map_pure[ri->start] = 1;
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
            if (m15_has_contract(ri) && (ri->flags & (M15_FLAG_LIVE_SAFE | M15_FLAG_GAMEPLAY_SAFE)))
                g_hook_map_all[ri->start] = 1;
        }
    }
    /* Register post-JSR continuation points for Tier 2B inline call trees. */
    m15_register_cont_hooks(g_hook_map_pure, g_hook_map_all);
    g_tables_ready = 1;
    /* Enable $FFCB entry and $FFDF epilogue far_call_trampoline hooks so every
     * cross-bank call executes natively with exact stack and cycle timing. */
    g_hook_map_pure[0xFFCB] = 1;
    g_hook_map_all[0xFFCB] = 1;
    g_hook_map_pure[0xFFDF] = 1;
    g_hook_map_all[0xFFDF] = 1;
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
    /* Route through cpu_call(0xFFCB) so jsr $FFCB always pushes the exact
     * 2-byte caller return address and immediately hits try_far_call_trampoline()
     * via pc_hook when the cross-bank target has an exact contract. */
    m->x = slot;
    m->y = bank_index;
    m6_call(m, 0xFFCB);
}

/* ---- Exact $FFCB far_call_trampoline native execution ---- */

static int try_far_call_entry_only(Nes *nes, Cpu *cpu, uint8_t bank_index, uint8_t slot,
                                   uint8_t caller_shadow, uint8_t bank_byte, uint16_t target_pc)
{
    uint8_t old_13;
    if (cpu->budget < (int32_t)(39u * CPU_CYCLE_UNITS) || !nes_can_batch_ticks(nes, 39u))
        return 0;
    if (cpu->exec_hook || g_mod_watch_map) {
        for (unsigned a = 0xFFCB; a <= 0xFFDE; ++a)
            if (is_mod_watched(cpu, (uint16_t)a))
                return 0;
        for (unsigned a = 0x8000; a <= 0x8002; ++a)
            if (is_mod_watched(cpu, (uint16_t)a))
                return 0;
        for (unsigned a = (unsigned)(0x8000u + slot); a <= (unsigned)(0x8002u + slot); ++a)
            if (is_mod_watched(cpu, (uint16_t)a))
                return 0;
    }
    old_13 = nes->ram[0x13];
    nes->ram[0x34] = caller_shadow;
    nes->ram[0x100u | cpu->s--] = old_13;
    nes->ram[0x13] = slot;
    cpu_add_cycles(cpu, 25);
    if (cpu->tick_hook)
        cpu->tick_hook(nes, cpu);
    cpu_bus_write(cpu, (uint16_t)(0xFFB3u + bank_index), bank_byte);
    nes->ram[0x100u | cpu->s--] = 0xFFu;
    nes->ram[0x100u | cpu->s--] = 0xDEu;
    cpu_add_cycles(cpu, 14);
    if (cpu->tick_hook)
        cpu->tick_hook(nes, cpu);
    cpu->a = bank_byte;
    cpu->p = (uint8_t)((cpu->p & ~(CPU_N | CPU_Z)) | (bank_byte == 0 ? CPU_Z : 0) | (bank_byte & CPU_N));
    cpu->p_before = cpu->p;
    cpu->pc = target_pc;
    cpu->last_op = 0x4C;
    cpu->bus = (uint8_t)(target_pc >> 8);
    cpu->instructions += 11u;
    g_stat_far_calls++;
    return 1;
}

static int try_far_call_return(Nes *nes, Cpu *cpu)
{
    uint8_t bank = (uint8_t)(nes->prg_bank & 7);
    uint8_t ret_idx = nes->ram[0x34];
    uint8_t ret_byte, lo, hi;

    if (cpu->budget < (int32_t)(25u * CPU_CYCLE_UNITS) || ret_idx >= 0x18u ||
        !nes_can_batch_ticks(nes, 25u))
        return 0;
    if (rom_read(nes->rom, bank, 0xFFDF) != 0xA4u ||
        rom_read(nes->rom, bank, 0xFFE1) != 0x68u ||
        rom_read(nes->rom, bank, 0xFFE2) != 0x85u ||
        rom_read(nes->rom, bank, 0xFFE4) != 0xB9u ||
        rom_read(nes->rom, bank, 0xFFE7) != 0x99u ||
        rom_read(nes->rom, bank, 0xFFEA) != 0x60u)
        return 0;
    if (cpu->exec_hook || g_mod_watch_map) {
        for (unsigned a = 0xFFDF; a <= 0xFFEA; ++a)
            if (is_mod_watched(cpu, (uint16_t)a))
                return 0;
    }
    nes->ram[0x13] = nes->ram[0x100u | (uint8_t)(++cpu->s)];
    ret_byte = rom_read(nes->rom, bank, (uint16_t)(0xFFB3u + ret_idx));
    cpu_add_cycles(cpu, 19);
    if (cpu->tick_hook)
        cpu->tick_hook(nes, cpu);
    cpu_bus_write(cpu, (uint16_t)(0xFFB3u + ret_idx), ret_byte);
    cpu_add_cycles(cpu, 6);
    if (cpu->tick_hook)
        cpu->tick_hook(nes, cpu);
    lo = cpu_bus_read(cpu, (uint16_t)(0x100u | ++cpu->s));
    hi = cpu_bus_read(cpu, (uint16_t)(0x100u | ++cpu->s));
    cpu->pc = (uint16_t)((((uint16_t)hi << 8) | lo) + 1u);
    cpu->last_op = 0x60;
    cpu->a = ret_byte;
    cpu->y = ret_idx;
    cpu->p = (uint8_t)((cpu->p & ~(CPU_N | CPU_Z)) | (ret_byte == 0 ? CPU_Z : 0) | (ret_byte & CPU_N));
    cpu->p_before = cpu->p;
    cpu->instructions += 6u;
    return 1;
}

static int try_far_call_trampoline(Nes *nes, Cpu *cpu)
{
    uint8_t bank_index = cpu->y;
    uint8_t slot = cpu->x;
    uint8_t caller_bank = (uint8_t)(nes->prg_bank & 7);
    uint8_t caller_shadow, bank_byte, target_bank;
    uint16_t target_pc;
    int eid;
    const M15RoutInfo *ri;
    uint8_t old_34, old_13, old_stk[3], old_a, old_p, old_s;
    M15Path path;
    unsigned total_cyc;
    M6 m;
    uint8_t ret_idx, ret_byte, lo, hi;

    if (cpu->budget <= 0 || bank_index >= 0x18u || slot < 3u || slot > 0xFDu ||
        nes->ram[0x14] != 0x80u)
        return 0;
    if (rom_read(nes->rom, caller_bank, 0xFFCB) != 0xA9u ||
        rom_read(nes->rom, caller_bank, 0xFFCD) != 0x09u ||
        rom_read(nes->rom, caller_bank, 0xFFDC) != 0x20u ||
        rom_read(nes->rom, caller_bank, 0xFFEA) != 0x60u)
        return 0;
    caller_shadow = (uint8_t)(rom_read(nes->rom, caller_bank, 0xFFCC) |
                              rom_read(nes->rom, caller_bank, 0xFFCE));
    if (caller_shadow >= 0x18u)
        return 0;
    bank_byte = rom_read(nes->rom, caller_bank, (uint16_t)(0xFFB3u + bank_index));
    target_bank = bank_byte & 7u;
    if (rom_read(nes->rom, target_bank, 0x8000) != 0x6Cu ||
        rom_read(nes->rom, target_bank, 0x8001) != 0x13u ||
        rom_read(nes->rom, target_bank, 0x8002) != 0x00u ||
        rom_read(nes->rom, target_bank, (uint16_t)(0x8000u + slot)) != 0x4Cu)
        return 0;
    target_pc = (uint16_t)(rom_read(nes->rom, target_bank, (uint16_t)(0x8001u + slot)) |
                           ((uint16_t)rom_read(nes->rom, target_bank, (uint16_t)(0x8002u + slot)) << 8));
    if (target_pc < 0x8000u)
        return 0;
    eid = g_entry_id[target_bank][target_pc - 0x8000u];
    ri = (eid >= 0) ? get_rout_info(eid) : NULL;
    if (!ri || !(ri->flags & M15_FLAG_HAS_C) || !ri->fn || !m15_has_contract(ri) ||
        (g_m15_mode == 0 && !(ri->flags & M15_FLAG_PURE)) ||
        (g_m15_mode != 0 && !(ri->flags & (M15_FLAG_LIVE_SAFE | M15_FLAG_GAMEPLAY_SAFE))) ||
        is_entry_mod_watched(cpu, eid, target_pc))
        return try_far_call_entry_only(nes, cpu, bank_index, slot, caller_shadow, bank_byte, target_pc);
    if (cpu->exec_hook || g_mod_watch_map) {
        for (unsigned a = 0xFFCB; a <= 0xFFEA; ++a)
            if (is_mod_watched(cpu, (uint16_t)a))
                return 0;
        for (unsigned a = 0x8000; a <= 0x8002; ++a)
            if (is_mod_watched(cpu, (uint16_t)a))
                return 0;
        for (unsigned a = (unsigned)(0x8000u + slot); a <= (unsigned)(0x8002u + slot); ++a)
            if (is_mod_watched(cpu, (uint16_t)a))
                return 0;
        for (unsigned a = target_pc; a <= ri->end; ++a)
            if (is_mod_watched(cpu, (uint16_t)a))
                return 0;
    }

    /* Evaluate the callee contract against the exact post-prologue state. */
    old_34 = nes->ram[0x34];
    old_13 = nes->ram[0x13];
    old_a = cpu->a;
    old_p = cpu->p;
    old_s = cpu->s;
    old_stk[0] = nes->ram[0x100u | old_s];
    old_stk[1] = nes->ram[0x100u | (uint8_t)(old_s - 1u)];
    old_stk[2] = nes->ram[0x100u | (uint8_t)(old_s - 2u)];

    nes->ram[0x34] = caller_shadow;
    nes->ram[0x13] = slot;
    nes->ram[0x100u | old_s] = old_13;
    nes->ram[0x100u | (uint8_t)(old_s - 1u)] = 0xFFu;
    nes->ram[0x100u | (uint8_t)(old_s - 2u)] = 0xDEu;
    cpu->s = (uint8_t)(old_s - 3u);
    cpu->a = bank_byte;
    cpu->p = (uint8_t)((old_p & ~(CPU_N | CPU_Z)) | (bank_byte == 0 ? CPU_Z : 0) | (bank_byte & CPU_N));
    nes->prg_bank = target_bank;

    if (!m15_plan_cost(nes, ri, &path)) {
        nes->ram[0x34] = old_34;
        nes->ram[0x13] = old_13;
        nes->ram[0x100u | old_s] = old_stk[0];
        nes->ram[0x100u | (uint8_t)(old_s - 1u)] = old_stk[1];
        nes->ram[0x100u | (uint8_t)(old_s - 2u)] = old_stk[2];
        cpu->a = old_a;
        cpu->p = old_p;
        cpu->s = old_s;
        nes->prg_bank = caller_bank;
        return try_far_call_entry_only(nes, cpu, bank_index, slot, caller_shadow, bank_byte, target_pc);
    }

    /* Require the entire trampoline + callee to fit the current CPU slice and
     * APU quarter-frame bound so both mid-line sta $FFB3,y writes are dot-exact. */
    total_cyc = 39u + path.cycles + 25u;
    if ((uint64_t)total_cyc * CPU_CYCLE_UNITS > (uint64_t)cpu->budget ||
        !nes_can_batch_ticks(nes, total_cyc)) {
        nes->ram[0x34] = old_34;
        nes->ram[0x13] = old_13;
        nes->ram[0x100u | old_s] = old_stk[0];
        nes->ram[0x100u | (uint8_t)(old_s - 1u)] = old_stk[1];
        nes->ram[0x100u | (uint8_t)(old_s - 2u)] = old_stk[2];
        cpu->a = old_a;
        cpu->p = old_p;
        cpu->s = old_s;
        nes->prg_bank = caller_bank;
        return try_far_call_entry_only(nes, cpu, bank_index, slot, caller_shadow, bank_byte, target_pc);
    }

    /* Exact entry sta $FFB3,y timestamp (+25 cycles from $FFCB entry). */
    nes->prg_bank = caller_bank;
    cpu_add_cycles(cpu, 25);
    if (cpu->tick_hook)
        cpu->tick_hook(nes, cpu);
    cpu_bus_write(cpu, (uint16_t)(0xFFB3u + bank_index), bank_byte);

    /* jsr $8000 (6c) + jmp ($0013) (5c) + jmp target (3c) = +14 cycles. */
    cpu_add_cycles(cpu, 14);
    if (cpu->tick_hook)
        cpu->tick_hook(nes, cpu);

    /* Execute native callee. */
    sync_from_cpu(&m, cpu);
    m.ram = nes->ram;
    m.ctx = nes;
    g_m15_aborted = 0;
    ri->fn(&m);
    m15_live_out(&m, &path);
    sync_to_cpu(&m, cpu);
    if (g_m15_aborted) {
        g_m15_aborted = 0;
        return 1;
    }

    /* Callee RTS pops $FFDE and advances cycles. */
    cpu->s = (uint8_t)(cpu->s + 2u);
    cpu_add_cycles(cpu, path.cycles);
    if (cpu->tick_hook)
        cpu->tick_hook(nes, cpu);

    /* Return epilogue: ldy $34 (3) + pla (4) + sta $13 (3) + lda $FFB3,y (4) + sta $FFB3,y (5) = +19c. */
    ret_idx = nes->ram[0x34];
    nes->ram[0x13] = nes->ram[0x100u | (uint8_t)(++cpu->s)];
    ret_byte = rom_read(nes->rom, nes->prg_bank & 7, (uint16_t)(0xFFB3u + ret_idx));
    cpu_add_cycles(cpu, 19);
    if (cpu->tick_hook)
        cpu->tick_hook(nes, cpu);
    cpu_bus_write(cpu, (uint16_t)(0xFFB3u + ret_idx), ret_byte);

    /* Final $FFEA RTS (+6c): pops caller return address (works identically for jsr $FFCB and jmp $FFCB). */
    cpu_add_cycles(cpu, 6);
    if (cpu->tick_hook)
        cpu->tick_hook(nes, cpu);
    lo = cpu_bus_read(cpu, (uint16_t)(0x100u | ++cpu->s));
    hi = cpu_bus_read(cpu, (uint16_t)(0x100u | ++cpu->s));
    cpu->pc = (uint16_t)((((uint16_t)hi << 8) | lo) + 1u);
    cpu->last_op = 0x60;
    cpu->a = ret_byte;
    cpu->y = ret_idx;
    cpu->p = (uint8_t)((cpu->p & ~(CPU_N | CPU_Z)) | (ret_byte == 0 ? CPU_Z : 0) | (ret_byte & CPU_N));
    cpu->p_before = cpu->p;
    cpu->instructions += 11u + path.instructions + 6u;
    g_stat_far_calls++;
    g_stat_c_calls++;
    return 1;
}

/* ---- Live Nes PC-hook dispatcher ---- */

static int on_m15_hook(void *ctx, Cpu *cpu)
{
    Nes *nes = (Nes *)ctx;
    uint16_t pc = cpu->pc;
    int bank, eid;
    const M15RoutInfo *ri;
    M6 m;
    M15Path path;
    uint8_t lo, hi;

    if (cpu->insn_hook || nes->watch_hook || cpu->jammed || cpu->irq)
        return 0;
    if (pc < 0x8000u) {
        if (g_m15_mode != 0 && pc >= 0x0782u && pc <= 0x07FFu &&
            m15_exec_ram_streamer(nes, pc, g_mod_watch_map)) {
            g_stat_c_calls++;
            return 1;
        }
        return 0;
    }
    if (pc == 0xFFCB)
        return try_far_call_trampoline(nes, cpu);
    if (pc == 0xFFDF)
        return try_far_call_return(nes, cpu);
    bank = nes->prg_bank & 7;
    eid = g_entry_id[bank][pc - 0x8000u];
    if (eid < 0) {
        if (m15_exec_cont(nes, pc, g_m15_mode == 0, g_mod_watch_map)) {
            g_stat_c_calls++;
            return 1;
        }
        return 0;
    }
    if (is_entry_mod_watched(cpu, eid, pc))
        return 0;
    ri = get_rout_info(eid);
    if (g_m15_mode == 0 && !(ri->flags & M15_FLAG_PURE))
        return 0;

    if (!m15_has_contract(ri)) {
        if (!m15_has_inline(ri))
            return 0;
        if (cpu->exec_hook || g_mod_watch_map) {
            for (unsigned addr = pc; addr <= ri->end; ++addr)
                if (is_mod_watched(cpu, (uint16_t)addr))
                    return 0;
        }
        if (m15_exec_inline(nes, ri)) {
            g_stat_c_calls++;
            return 1;
        }
        return 0;
    }

    if (!(ri->flags & M15_FLAG_HAS_C) || !ri->fn)
        return 0;
    if (g_m15_mode != 0 && !(ri->flags & (M15_FLAG_LIVE_SAFE | M15_FLAG_GAMEPLAY_SAFE)))
        return 0;

    /* Whole-path replacement is valid only for a reviewed input domain. All
     * other paths run normally and can still call reviewed native children. */
    if (!m15_plan(nes, ri, &path))
        return 0;
    if (cpu->exec_hook || g_mod_watch_map) {
        for (unsigned addr = pc; addr <= ri->end; ++addr)
            if (is_mod_watched(cpu, (uint16_t)addr))
                return 0;
    }

    sync_from_cpu(&m, cpu);
    m.ram = nes->ram;
    m.ctx = nes;
    g_m15_aborted = 0;
    ri->fn(&m);
    m15_live_out(&m, &path);
    sync_to_cpu(&m, cpu);

    if (g_m15_aborted) {
        g_m15_aborted = 0;
        return 1;
    }

    /* RTS ends each admitted path. Its two reads leave the high byte on the bus. */
    cpu_add_cycles(cpu, path.cycles);
    if (cpu->tick_hook)
        cpu->tick_hook(nes, cpu);
    lo = cpu_bus_read(cpu, (uint16_t)(0x100u | ++cpu->s));
    hi = cpu_bus_read(cpu, (uint16_t)(0x100u | ++cpu->s));
    cpu->pc = (uint16_t)((((uint16_t)hi << 8) | lo) + 1u);
    cpu->last_op = 0x60;
    cpu->instructions += path.instructions;
    g_stat_c_calls++;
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
