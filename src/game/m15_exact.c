/* A lifted routine can preserve game logic but omit flags, branches and bus
 * timing. Admit only reviewed paths with no nested calls, I/O, stack scratch,
 * polling or changes to I/D. The lift still computes all game RAM and A/X/Y.
 * Never use est_cycles as elapsed time or as an admission bound. */
#include "m15_exact.h"
#include "m15_ram.h"

#define ENTRY(b, addr) (((unsigned)(b) << 16) | (addr))

typedef struct {
    unsigned key, end, cycles, instructions;
    int nz_source;
    uint16_t nz_arg;
    int carry, overflow;
    unsigned pg_count;
    struct { uint8_t reg, base_lo; } pg[4]; /* reg: 1=X, 2=Y */
} M15LeafDesc;

static const M15LeafDesc generated_leaves[] = {
#include "m15_leaf_contracts.inc"
};

typedef struct {
    uint8_t a, x, y, c, z, n, v;
    unsigned cyc, ins;
    uint16_t wa[16];
    uint8_t wv[16];
    unsigned wn;
} M15Sim;

static void sim_init(M15Sim *s, const Nes *n)
{
    s->a = n->cpu.a;
    s->x = n->cpu.x;
    s->y = n->cpu.y;
    s->c = (n->cpu.p & CPU_C) != 0;
    s->z = (n->cpu.p & CPU_Z) != 0;
    s->n = (n->cpu.p & CPU_N) != 0;
    s->v = (n->cpu.p & CPU_V) != 0;
    s->cyc = 0;
    s->ins = 0;
    s->wn = 0;
}

/* Guard against MSVC 14.52 /O2 known-bits miscompile folding (((x & 0x80) >> 1) == 0) to 1. */
#if defined(_MSC_VER)
__declspec(noinline)
#endif
static void sim_nz(M15Sim *s, uint8_t v)
{
    s->z = v == 0;
    s->n = v >> 7;
}

static uint8_t sim_rd(const Nes *n, uint8_t bank, const M15Sim *s, uint16_t addr)
{
    if (addr < 0x2000u) {
        uint16_t a = addr & 0x07FFu;
        for (unsigned i = s->wn; i > 0; --i)
            if (s->wa[i - 1] == a)
                return s->wv[i - 1];
        return n->ram[a];
    }
    return rom_read(n->rom, bank, addr);
}

static void sim_wr(M15Sim *s, uint16_t addr, uint8_t v)
{
    uint16_t a = addr & 0x07FFu;
    for (unsigned i = 0; i < s->wn; ++i) {
        if (s->wa[i] == a) {
            s->wv[i] = v;
            return;
        }
    }
    if (s->wn < 16u) {
        s->wa[s->wn] = a;
        s->wv[s->wn] = v;
        s->wn++;
    }
}

static int sim_izy(const Nes *n, uint8_t bank, const M15Sim *s, uint8_t zp, int is_write,
                   uint16_t *out_ea, unsigned *out_pg)
{
    uint8_t lo = sim_rd(n, bank, s, zp);
    uint8_t hi = sim_rd(n, bank, s, (uint8_t)(zp + 1u));
    unsigned sum = (unsigned)lo + s->y;
    uint16_t ea = (uint16_t)(((unsigned)hi << 8) + sum);
    if (ea >= 0x2000u && ea < 0x8000u)
        return 0; /* MMIO: defer to interpreter */
    if (is_write && ea >= 0x8000u)
        return 0; /* mapper write: defer to interpreter */
    *out_ea = ea;
    *out_pg = sum >> 8;
    return 1;
}

static void sim_adc(M15Sim *s, uint8_t v)
{
    unsigned sum = (unsigned)s->a + v + s->c;
    s->v = (~(s->a ^ v) & (s->a ^ sum) & 0x80u) != 0;
    s->c = sum > 0xFFu;
    s->a = (uint8_t)sum;
    sim_nz(s, s->a);
}

static void sim_cmp(M15Sim *s, uint8_t lhs, uint8_t rhs)
{
    unsigned diff = (unsigned)lhs - rhs;
    s->c = lhs >= rhs;
    sim_nz(s, (uint8_t)diff);
}

static void sim_finish(const M15Sim *s, M15Path *p)
{
    p->cycles = s->cyc;
    p->instructions = s->ins;
    p->nz_source = NZ_EXACT;
    p->nz_value = (uint8_t)((s->n << 1) | s->z);
    p->carry = s->c;
    p->overflow = s->v;
}

typedef void (*M15DagFn)(const Nes *n, M15Path *p);

typedef struct {
    unsigned key, end;
    M15DagFn fn;
} M15DagDesc;

#define M15_DAG_FUNCS
#include "m15_dag_contracts.inc"
#undef M15_DAG_FUNCS

static const M15DagDesc generated_dags[] = {
#define M15_DAG_TABLE
#include "m15_dag_contracts.inc"
#undef M15_DAG_TABLE
};

static const M15DagDesc *find_dag(const M15RoutInfo *ri)
{
    unsigned key = ENTRY(ri->bank, ri->start);
    for (unsigned i = 0; i < sizeof generated_dags / sizeof generated_dags[0]; ++i)
        if (generated_dags[i].key == key)
            return generated_dags[i].end == ri->end ? &generated_dags[i] : NULL;
    return NULL;
}

/* ---- Tier 2B-1: inline-timed exact pure RAM/ROM routines (loops, stack, internal JSR, tail exits) ---- */

typedef struct M15Inl {
    uint8_t a, x, y, s;
    uint8_t c, z, v, n, fl_rest;
    uint8_t bus, last_op, p_before, tail_pen;
    unsigned cyc, flushed, ins;
} M15Inl;

static inline uint8_t inl_pack_p(const M15Inl *s)
{
    return (uint8_t)(s->fl_rest | (s->c ? CPU_C : 0) | (s->z ? CPU_Z : 0) |
                     (s->v ? CPU_V : 0) | (s->n ? CPU_N : 0));
}

static inline void inl_begin(M15Inl *s, uint8_t op)
{
    s->p_before = inl_pack_p(s);
    s->last_op = op;
    s->tail_pen = 0;
}

static void inl_init(M15Inl *s, const Nes *n)
{
    s->a = n->cpu.a;
    s->x = n->cpu.x;
    s->y = n->cpu.y;
    s->s = n->cpu.s;
    s->c = (n->cpu.p & CPU_C) != 0;
    s->z = (n->cpu.p & CPU_Z) != 0;
    s->v = (n->cpu.p & CPU_V) != 0;
    s->n = (n->cpu.p & CPU_N) != 0;
    s->fl_rest = (uint8_t)(n->cpu.p & 0x3Cu);
    s->bus = n->cpu.bus;
    s->last_op = n->cpu.last_op;
    s->p_before = n->cpu.p_before;
    s->tail_pen = 0;
    s->cyc = 0;
    s->flushed = 0;
    s->ins = 0;
}

#if defined(_MSC_VER)
__declspec(noinline)
#endif
static void inl_nz(M15Inl *s, uint8_t val)
{
    s->z = val == 0;
    s->n = val >> 7;
}

static void inl_adc(M15Inl *s, uint8_t v)
{
    unsigned sum = (unsigned)s->a + v + s->c;
    s->v = (~(s->a ^ v) & (s->a ^ sum) & 0x80u) != 0;
    s->c = sum > 0xFFu;
    s->a = (uint8_t)sum;
    inl_nz(s, s->a);
}

static void inl_cmp(M15Inl *s, uint8_t reg, uint8_t v)
{
    s->c = reg >= v;
    inl_nz(s, (uint8_t)(reg - v));
}

static inline uint8_t inl_rd(const Nes *n, uint8_t bank, uint16_t addr)
{
    return addr < 0x2000u ? n->ram[addr & 0x7FFu] : rom_read(n->rom, bank, addr);
}

static int inl_izy_addr(const Nes *n, const M15Inl *s, uint8_t zp, int is_store,
                        uint16_t *ea_out, unsigned *pg_out)
{
    uint16_t lo = n->ram[zp];
    uint16_t hi = n->ram[(uint8_t)(zp + 1u)];
    uint16_t base = (uint16_t)(lo | (hi << 8));
    uint16_t ea = (uint16_t)(base + s->y);
    unsigned pg = ((base & 0xFF00u) != (ea & 0xFF00u)) ? 1u : 0u;
    if ((base & 0xFF00u) >= 0x2000u && (base & 0xFF00u) < 0x8000u)
        return 0;
    if (is_store ? (ea >= 0x2000u) : (ea >= 0x2000u && ea < 0x8000u))
        return 0;
    *ea_out = ea;
    *pg_out = pg;
    return 1;
}

static int inl_izx_addr(const Nes *n, const M15Inl *s, uint8_t zp, int is_store, uint16_t *ea_out)
{
    uint8_t ptr = (uint8_t)(zp + s->x);
    uint16_t lo = n->ram[ptr];
    uint16_t hi = n->ram[(uint8_t)(ptr + 1u)];
    uint16_t ea = (uint16_t)(lo | (hi << 8));
    if (is_store ? (ea >= 0x2000u) : (ea >= 0x2000u && ea < 0x8000u))
        return 0;
    *ea_out = ea;
    return 1;
}

static inline int inl_need_ppu_sync(const Nes *n, const M15Inl *s)
{
    return n->ppu.model == PPU_MODEL_NEW && n->ppu.sl < 241 &&
           n->cpu.budget <= (int32_t)(s->cyc * CPU_CYCLE_UNITS);
}

static uint8_t inl_mmio_rd(Nes *n, M15Inl *s, uint16_t addr, unsigned insn_cyc, uint8_t hi_bus)
{
    Cpu *c = &n->cpu;
    unsigned d = s->cyc + insn_cyc;
    uint8_t v;
    s->flushed += d;
    s->cyc = 0;
    cpu_add_cycles(c, (int)d);
    if (c->tick_hook)
        c->tick_hook(n, c);
    c->bus = hi_bus;
    v = cpu_bus_read(c, addr);
    s->bus = c->bus;
    return v;
}

static int inl_mmio_wr(Nes *n, M15Inl *s, uint16_t addr, uint8_t val, unsigned insn_cyc)
{
    Cpu *c = &n->cpu;
    unsigned d = s->cyc + insn_cyc;
    s->flushed += d;
    s->cyc = 0;
    cpu_add_cycles(c, (int)d);
    if (c->tick_hook)
        c->tick_hook(n, c);
    c->bus = (uint8_t)(addr >> 8);
    cpu_bus_write(c, addr, val);
    s->bus = c->bus;
    return (c->irq != 0) || ((addr == 0x4015u || addr == 0x4017u) && n->apu_on);
}

static int inl_mmio_wr_idx(Nes *n, M15Inl *s, uint16_t base, uint16_t ea, uint8_t val, unsigned insn_cyc)
{
    Cpu *c = &n->cpu;
    unsigned d = s->cyc + insn_cyc;
    s->flushed += d;
    s->cyc = 0;
    cpu_add_cycles(c, (int)d);
    if (c->tick_hook)
        c->tick_hook(n, c);
    c->bus = (uint8_t)(base >> 8);
    (void)cpu_bus_read(c, (uint16_t)((ea & 0x00FFu) | (base & 0xFF00u)));
    cpu_bus_write(c, ea, val);
    s->bus = c->bus;
    return (c->irq != 0) || ((ea == 0x4015u || ea == 0x4017u) && n->apu_on);
}

static void inl_commit_regs(Nes *n, const M15Inl *s)
{
    Cpu *c = &n->cpu;
    c->a = s->a;
    c->x = s->x;
    c->y = s->y;
    c->s = s->s;
    c->p = inl_pack_p(s);
    c->p_before = s->p_before;
    c->bus = s->bus;
    c->last_op = s->last_op;
    if (s->cyc) {
        unsigned pre = s->cyc - s->tail_pen;
        if (pre)
            cpu_add_cycles(c, (int)pre);
        if (c->tick_hook)
            c->tick_hook(n, c);
        if (s->tail_pen)
            cpu_add_cycles(c, (int)s->tail_pen);
    }
    c->instructions += s->ins;
}

static void inl_yield(Nes *n, const M15Inl *s, uint16_t next_pc)
{
    inl_commit_regs(n, s);
    n->cpu.pc = next_pc;
}

static void inl_rts(Nes *n, M15Inl *s)
{
    Cpu *c = &n->cpu;
    uint8_t lo, hi;
    inl_begin(s, 0x60u);
    inl_commit_regs(n, s);
    lo = cpu_bus_read(c, (uint16_t)(0x100u | ++c->s));
    hi = cpu_bus_read(c, (uint16_t)(0x100u | ++c->s));
    c->pc = (uint16_t)((((uint16_t)hi << 8) | lo) + 1u);
}

static void inl_rti(Nes *n, M15Inl *s)
{
    Cpu *c = &n->cpu;
    uint8_t p_, lo, hi;
    inl_begin(s, 0x40u);
    inl_commit_regs(n, s);
    p_ = cpu_bus_read(c, (uint16_t)(0x100u | ++c->s));
    c->p = p_;
    c->p_before = p_;
    lo = cpu_bus_read(c, (uint16_t)(0x100u | ++c->s));
    hi = cpu_bus_read(c, (uint16_t)(0x100u | ++c->s));
    c->pc = (uint16_t)(((uint16_t)hi << 8) | lo);
}

typedef int (*M15InlineFn)(Nes *n, unsigned limit_cyc, uint16_t entry_pc);

typedef struct M15InlineDesc {
    unsigned key;
    uint16_t end;
    uint16_t max_step_cyc;
    uint16_t entry_step_cyc;
    uint8_t is_mmio;
    M15InlineFn fn;
} M15InlineDesc;

typedef struct M15ContDesc {
    unsigned key;
    uint16_t span_start;
    uint16_t span_end;
    uint16_t max_step_cyc;
    uint16_t entry_step_cyc;
    uint8_t is_pure;
    uint8_t is_mmio;
    M15InlineFn fn;
} M15ContDesc;

#define M15_INLINE_FUNCS
#include "m15_inline_contracts.inc"
#undef M15_INLINE_FUNCS

static const M15InlineDesc generated_inlines[] = {
#define M15_INLINE_TABLE
#include "m15_inline_contracts.inc"
#undef M15_INLINE_TABLE
};

static const M15ContDesc generated_conts[] = {
#define M15_CONT_TABLE
#include "m15_inline_contracts.inc"
#undef M15_CONT_TABLE
};

static const M15InlineDesc *find_inline(const M15RoutInfo *ri)
{
    unsigned key = ENTRY(ri->bank, ri->start);
    unsigned lo = 0, hi = (unsigned)(sizeof generated_inlines / sizeof generated_inlines[0]);
    while (lo < hi) {
        unsigned mid = lo + (hi - lo) / 2u;
        if (generated_inlines[mid].key < key)
            lo = mid + 1u;
        else if (generated_inlines[mid].key > key)
            hi = mid;
        else
            return generated_inlines[mid].end == ri->end ? &generated_inlines[mid] : NULL;
    }
    return NULL;
}

static const M15ContDesc *find_cont(uint8_t bank, uint16_t pc)
{
    unsigned key = ENTRY(bank, pc);
    unsigned lo = 0, hi = (unsigned)(sizeof generated_conts / sizeof generated_conts[0]);
    while (lo < hi) {
        unsigned mid = lo + (hi - lo) / 2u;
        if (generated_conts[mid].key < key)
            lo = mid + 1u;
        else if (generated_conts[mid].key > key)
            hi = mid;
        else
            return &generated_conts[mid];
    }
    return NULL;
}

static unsigned m15_inline_avail_cyc(const Nes *n, int is_mmio)
{
    int32_t eff_budget = n->cpu.budget;
    unsigned ppu_cyc, apu_cyc;
    (void)is_mmio;
    if (eff_budget <= 0)
        return 0;
    /* PPU_MODEL_OLD inline routines stay strictly within the current CPU slice so variable-length
     * inline execution can never cross a scanline boundary into FIX_PIXEL (dots 265..271).
     * PPU_MODEL_NEW extends across visible lines (sl 1..239) with exact per-PPU-op dot sync via
     * inl_need_ppu_sync(), and across VBlank strictly after dot 20 NMI check (sl 241 dot>=21..260)
     * strictly before status clear at (sl 260, dot 340). */
    if (n->ppu.model == PPU_MODEL_NEW && !n->ppu.dead_frames) {
        /* ppu_new.c increments p->dot modulo 341 BEFORE cpu_run(1) and increments p->sl AFTER
         * the 341st dot (i = 340), so dot == 0 during the final dot of every scanline means 341. */
        int eff_dot = n->ppu.dot == 0 ? 341 : n->ppu.dot;
        if (n->ppu.sl >= 1 && n->ppu.sl < 240) {
            int rem_dots = (239 - n->ppu.sl) * 341 + (340 - eff_dot);
            if (rem_dots > 0)
                eff_budget += rem_dots * 16;
        } else if (n->ppu.sl >= 241 && n->ppu.sl <= 260 &&
                   (n->ppu.sl > 241 || eff_dot >= 21)) {
            int rem_dots = (260 - n->ppu.sl) * 341 + (338 - eff_dot);
            if (rem_dots > 0)
                eff_budget += rem_dots * 16;
        }
    }
    ppu_cyc = (unsigned)(eff_budget / CPU_CYCLE_UNITS);
    apu_cyc = nes_batch_tick_limit(n);
    return ppu_cyc < apu_cyc ? ppu_cyc : apu_cyc;
}

int m15_has_inline(const M15RoutInfo *ri)
{
    return find_inline(ri) != NULL;
}

int m15_exec_inline(Nes *n, const M15RoutInfo *ri)
{
    const M15InlineDesc *d = find_inline(ri);
    unsigned avail_cyc;
    if (!d)
        return 0;
    avail_cyc = m15_inline_avail_cyc(n, d->is_mmio);
    if (avail_cyc < d->entry_step_cyc)
        return 0;
    return d->fn(n, avail_cyc > d->max_step_cyc ? avail_cyc - d->max_step_cyc : 0u, ri->start);
}

void m15_register_cont_hooks(uint8_t *hook_pure, uint8_t *hook_all)
{
    for (unsigned i = 0; i < sizeof generated_conts / sizeof generated_conts[0]; ++i) {
        uint16_t pc = (uint16_t)(generated_conts[i].key & 0xFFFFu);
        hook_all[pc] = 1;
        if (generated_conts[i].is_pure)
            hook_pure[pc] = 1;
    }
    /* Register entry and per-pair continuation PCs for the $0782-$07FF RAM CHR streamer. */
    hook_all[0x0782u] = 1;
    hook_all[0x0787u] = 1;
    for (unsigned k = 0; k < 16u; ++k)
        hook_all[0x0795u + k * 6u] = 1;
    hook_all[0x07F5u] = 1;
    hook_all[0x07FAu] = 1;
    hook_all[0x07FFu] = 1;
}

int m15_exec_ram_streamer(Nes *n, uint16_t pc, const uint8_t *mod_watch_map)
{
    const uint8_t *r = n->ram;
    uint16_t addrs[16];
    unsigned avail_cyc, k;
    uint8_t bank;
    M15Inl s;

    if (pc < 0x0782u || pc > 0x07FFu)
        return 0;
    if (n->cpu.exec_hook || mod_watch_map) {
        for (unsigned a = 0x0782u; a <= 0x07FFu; ++a)
            if ((n->cpu.exec_hook && n->cpu.exec_watch[a]) || (mod_watch_map && mod_watch_map[a]))
                return 0;
    }
    /* Validate 6502 opcode skeleton in live RAM (zero embedded ROM bytes). */
    if (r[0x0782] != 0xA9u || r[0x0784] != 0x8Du || r[0x0786] < 0x80u ||
        r[0x0787] != 0xA5u || r[0x0789] != 0x8Du || r[0x078A] != 0x06u || r[0x078B] != 0x20u ||
        r[0x078C] != 0xA5u || r[0x078E] != 0x8Du || r[0x078F] != 0x06u || r[0x0790] != 0x20u ||
        r[0x0791] != 0xA9u || r[0x0793] != 0x18u || r[0x0794] != 0xAAu ||
        r[0x07F5] != 0x69u || r[0x07F7] != 0xAAu || r[0x07F8] != 0xD0u || r[0x07F9] != 0x9Bu ||
        r[0x07FA] != 0xA9u || r[0x07FC] != 0x8Du || r[0x07FE] < 0x80u || r[0x07FF] != 0x60u)
        return 0;
    for (k = 0; k < 16u; ++k) {
        unsigned b = 0x0795u + k * 6u;
        uint16_t ea;
        if (r[b] != 0xBCu || r[b + 3u] != 0x8Cu || r[b + 4u] != 0x07u || r[b + 5u] != 0x20u)
            return 0;
        ea = (uint16_t)(r[b + 1u] | ((uint16_t)r[b + 2u] << 8));
        if (ea >= 0x1F00u && ea < 0x8000u)
            return 0;
        addrs[k] = ea;
    }

    /* Common admission check for ALL streamer entry/continuation PCs ($0782..$07FF):
     * On PPU_MODEL_NEW visible lines (sl < 241), active rendering must defer and forced-blank
     * writes must stay strictly within the current single-slice budget so draw_tile() /
     * fetch_sprites() never observe early pal[0], nt_page, or chr[] mutations. */
    if (n->ppu.model == PPU_MODEL_NEW && !n->ppu.dead_frames && n->ppu.sl < 241) {
        unsigned ppu_cyc, apu_cyc;
        if ((n->ppu.mask & 0x18u) || n->cpu.budget <= 0)
            return 0;
        ppu_cyc = (unsigned)(n->cpu.budget / CPU_CYCLE_UNITS);
        apu_cyc = nes_batch_tick_limit(n);
        avail_cyc = ppu_cyc < apu_cyc ? ppu_cyc : apu_cyc;
    } else {
        avail_cyc = m15_inline_avail_cyc(n, 1);
    }
    inl_init(&s, n);
    bank = (uint8_t)(n->prg_bank & 7);

    if (pc == 0x0782u) {
        uint16_t map_in = (uint16_t)(r[0x0785] | ((uint16_t)r[0x0786] << 8));
        if (avail_cyc < 6u)
            return 0;
        inl_begin(&s, 0xA9u); s.a = r[0x0783]; s.bus = s.a; inl_nz(&s, s.a); s.cyc += 2u; s.ins += 1u;
        inl_begin(&s, 0x8Du); (void)inl_mmio_wr(n, &s, map_in, s.a, 4u); s.ins += 1u;
        inl_yield(n, &s, 0x0787u);
        return 1;
    }
    if (pc == 0x0787u) {
        if (avail_cyc < 20u)
            return 0;
        inl_begin(&s, 0xA5u); s.a = r[r[0x0788]]; s.bus = s.a; inl_nz(&s, s.a); s.cyc += 3u; s.ins += 1u;
        inl_begin(&s, 0x8Du); (void)inl_mmio_wr(n, &s, 0x2006u, s.a, 4u); s.ins += 1u;
        inl_begin(&s, 0xA5u); s.a = r[r[0x078D]]; s.bus = s.a; inl_nz(&s, s.a); s.cyc += 3u; s.ins += 1u;
        inl_begin(&s, 0x8Du); (void)inl_mmio_wr(n, &s, 0x2006u, s.a, 4u); s.ins += 1u;
        inl_begin(&s, 0xA9u); s.a = r[0x0792]; s.bus = s.a; inl_nz(&s, s.a); s.cyc += 2u; s.ins += 1u;
        inl_begin(&s, 0x18u); s.c = 0; s.bus = 0x18u; s.cyc += 2u; s.ins += 1u;
        inl_begin(&s, 0xAAu); s.x = s.a; inl_nz(&s, s.x); s.bus = 0xAAu; s.cyc += 2u; s.ins += 1u;
        if (n->cpu.irq || s.cyc + s.flushed + 9u > avail_cyc) {
            inl_yield(n, &s, 0x0795u);
            return 1;
        }
        k = 0;
        goto stream_loop;
    }
    if (pc >= 0x0795u && pc < 0x07F5u && ((pc - 0x0795u) % 6u) == 0u) {
        if (avail_cyc < 9u)
            return 0;
        k = (unsigned)(pc - 0x0795u) / 6u;
stream_loop:
        for (; k < 16u; ++k) {
            uint16_t base_a = addrs[k];
            uint16_t ea = (uint16_t)(base_a + s.x);
            unsigned pg = ((unsigned)(base_a & 0xFFu) + s.x) >> 8;
            if (s.cyc + s.flushed + 9u > avail_cyc) {
                inl_yield(n, &s, (uint16_t)(0x0795u + k * 6u));
                return 1;
            }
            inl_begin(&s, 0xBCu);
            s.y = inl_rd(n, bank, ea);
            s.bus = s.y;
            inl_nz(&s, s.y);
            s.cyc += 4u + pg;
            s.ins += 1u;
            inl_begin(&s, 0x8Cu);
            (void)inl_mmio_wr(n, &s, 0x2007u, s.y, 4u);
            s.ins += 1u;
            if (n->cpu.irq) {
                inl_yield(n, &s, (uint16_t)(0x0795u + (k + 1u) * 6u));
                return 1;
            }
        }
        if (s.cyc + s.flushed + 7u > avail_cyc) {
            inl_yield(n, &s, 0x07F5u);
            return 1;
        }
        goto step_f5;
    }
    if (pc == 0x07F5u) {
        if (avail_cyc < 7u)
            return 0;
step_f5:
        inl_begin(&s, 0x69u); inl_adc(&s, r[0x07F6]); s.bus = r[0x07F6]; s.cyc += 2u; s.ins += 1u;
        inl_begin(&s, 0xAAu); s.x = s.a; inl_nz(&s, s.x); s.bus = 0xAAu; s.cyc += 2u; s.ins += 1u;
        inl_begin(&s, 0xD0u); s.ins += 1u;
        if (!s.z) {
            s.bus = 0x9Bu;
            s.cyc += 3u;
            s.tail_pen = 1u;
            if (s.cyc + s.flushed + 9u <= avail_cyc) {
                k = 0;
                goto stream_loop;
            }
            inl_yield(n, &s, 0x0795u);
            return 1;
        }
        s.bus = 0xD0u;
        s.cyc += 2u;
        if (s.cyc + s.flushed + 6u > avail_cyc) {
            inl_yield(n, &s, 0x07FAu);
            return 1;
        }
        goto step_fa;
    }
    if (pc == 0x07FAu) {
        if (avail_cyc < 6u)
            return 0;
step_fa: {
            uint16_t map_out = (uint16_t)(r[0x07FD] | ((uint16_t)r[0x07FE] << 8));
            inl_begin(&s, 0xA9u); s.a = r[0x07FB]; s.bus = s.a; inl_nz(&s, s.a); s.cyc += 2u; s.ins += 1u;
            inl_begin(&s, 0x8Du); (void)inl_mmio_wr(n, &s, map_out, s.a, 4u); s.ins += 1u;
            inl_yield(n, &s, 0x07FFu);
            return 1;
        }
    }
    if (pc == 0x07FFu) {
        if (avail_cyc < 6u)
            return 0;
        s.cyc += 6u; s.ins += 1u; inl_rts(n, &s);
        return 1;
    }
    return 0;
}

int m15_exec_cont(Nes *n, uint16_t pc, int pure_only, const uint8_t *mod_watch_map)
{
    const M15ContDesc *d = find_cont((uint8_t)(n->prg_bank & 7), pc);
    unsigned avail_cyc;
    if (!d || (pure_only && !d->is_pure))
        return 0;
    if (n->cpu.exec_hook || mod_watch_map) {
        for (unsigned a = d->span_start; a <= d->span_end; ++a)
            if ((n->cpu.exec_hook && n->cpu.exec_watch[a]) || (mod_watch_map && mod_watch_map[a]))
                return 0;
    }
    avail_cyc = m15_inline_avail_cyc(n, d->is_mmio);
    if (avail_cyc < d->entry_step_cyc)
        return 0;
    return d->fn(n, avail_cyc > d->max_step_cyc ? avail_cyc - d->max_step_cyc : 0u, pc);
}

static const M15LeafDesc *find_leaf(const M15RoutInfo *ri)
{
    unsigned key = ENTRY(ri->bank, ri->start);
    for (unsigned i = 0; i < sizeof generated_leaves / sizeof generated_leaves[0]; ++i)
        if (generated_leaves[i].key == key)
            return generated_leaves[i].end == ri->end ? &generated_leaves[i] : NULL;
    return NULL;
}

int m15_has_contract(const M15RoutInfo *ri)
{
    /* Check the extent as well as the bank, including after re-export. */
    static const struct { unsigned key, end; } reviewed[] = {
        {ENTRY(0, 0x83EB), 0x83F9}, {ENTRY(0, 0x84A6), 0x84BF},
        {ENTRY(0, 0x8550), 0x855E},
        {ENTRY(0, 0x8624), 0x8637}, {ENTRY(0, 0x8F6A), 0x9039},
        {ENTRY(0, 0xA702), 0xA705}, {ENTRY(0, 0xEE2D), 0xEE42},
        {ENTRY(0, 0xFFEB), 0xFFF1}, {ENTRY(3, 0x8C4A), 0x8C5D},
        {ENTRY(3, 0x910F), 0x911F}, {ENTRY(6, 0x813D), 0x8167},
        {ENTRY(6, 0x81EB), 0x81F6}, {ENTRY(6, 0x81F7), 0x81F7},
        {ENTRY(6, 0x9A09), 0x9A20}, {ENTRY(6, 0x9A21), 0x9A53},
        {ENTRY(6, 0xA0A3), 0xA0B6}, {ENTRY(6, 0xE59A), 0xE5A0}
    };
    for (unsigned i = 0; i < sizeof reviewed / sizeof reviewed[0]; ++i)
        if (reviewed[i].key == ENTRY(ri->bank, ri->start))
            return reviewed[i].end == ri->end;
    return find_leaf(ri) != NULL || find_dag(ri) != NULL;
}

static void cost(M15Path *p, unsigned cycles, unsigned instructions)
{
    p->cycles = cycles;
    p->instructions = instructions;
}

static void timing(const Nes *n, const M15RoutInfo *ri, M15Path *p)
{
    const uint8_t *r = n->ram;
    unsigned x = n->cpu.x;
    p->carry = p->overflow = -1;
    p->nz_source = NZ_A;
    p->nz_value = 0;
    cost(p, 0, 0);
    switch (ENTRY(ri->bank, ri->start)) {
    case ENTRY(0, 0x83EB): { /* each low-byte wrap replaces a taken BNE with fall-through */
        unsigned i = 0;
        while (i < 3 && r[irq_frame_counter + i] == 255)
            ++i;
        p->nz_source = NZ_VALUE;
        p->nz_value = i == 3 ? 255 : (uint8_t)(r[irq_frame_counter + i] + 1);
        if (i == 3)
            cost(p, 32, 8); /* DEC high byte on overflow */
        else
            cost(p, 14 + 7 * i, 3 + 2 * i);
        break;
    }
    case ENTRY(0, 0x84A6):
        if (r[game_timer] & 3)
            cost(p, 14, 4);
        else if (!r[bg_palette_fade_level]) {
            p->carry = 1; /* CMP #0 */
            cost(p, 21, 7);
        } else {
            p->carry = r[bg_palette_fade_level] >= 0x10;
            p->overflow = r[bg_palette_fade_level] >= 0x80 && r[bg_palette_fade_level] < 0x90;
            cost(p, 37, 14);
        }
        break;
    case ENTRY(0, 0x8550):
        if (r[level_load_step] == 4)
            cost(p, 25, 8);
        else {
            p->nz_source = NZ_VALUE;
            p->nz_value = (uint8_t)(r[level_load_step] - 4);
            cost(p, 14, 4);
        }
        break;
    case ENTRY(0, 0x8624):
    case ENTRY(3, 0x8C4A):
    case ENTRY(6, 0xA0A3): {
        /* The final EOR preserves SBC overflow. Use the pre-rotation byte
         * before the lift overwrites it. */
        unsigned v = r[rng_seed_2], sub = r[rng_seed_3];
        unsigned carry = ((r[rng_state] ^ sub) + v + (n->cpu.p & CPU_C)) >> 8;
        unsigned lhs = (v << 1) | carry;
        unsigned diff = lhs - sub - (1u - (v >> 7));
        p->overflow = ((lhs ^ sub) & (lhs ^ diff) & 128) != 0;
        cost(p, 35, 11);
        break;
    }
    case ENTRY(0, 0x8F6A):
        if ((r[ent_speed + x] & 0xF0u) == 0) {
            /* Zero-speed early exit: lda ent_speed,x (4+pg) + and #$F0 (2) + beq $8F67 (3) + rts (6) */
            p->nz_source = NZ_VALUE;
            p->nz_value = 0;
            cost(p, 15 + (((ent_speed & 255) + x) >> 8), 4);
        }
        break;
    case ENTRY(0, 0xA702):
        p->nz_source = NZ_LIFT; /* store leaves flags untouched */
        cost(p, 11, 2);
        break;
    case ENTRY(0, 0xEE2D): {
        unsigned speed = r[ent_speed + x];
        if (speed != 255) { /* otherwise jumps to a separate movement routine */
            unsigned val = n->cpu.a;
            unsigned carry = (speed + val) >> 8;
            p->overflow = (~(speed ^ val) & (speed ^ (speed + val)) & 128) != 0;
            cost(p, 29 - carry + (((ent_speed & 255) + x) >> 8), 9 - carry);
        }
        break;
    }
    case ENTRY(0, 0xFFEB): {
        /* Exact closed-form for dex; bne @; dey; bne @; rts (same page $FF). */
        unsigned x0 = x ? x : 256u;
        unsigned y0 = n->cpu.y ? (unsigned)n->cpu.y : 256u;
        unsigned nx = x0 + (y0 - 1u) * 256u;
        p->nz_source = NZ_VALUE;
        p->nz_value = 0;
        cost(p, 5u * nx + 4u * y0 + 5u, 2u * nx + 2u * y0 + 1u);
        break;
    }
    case ENTRY(3, 0x910F): {
        unsigned page = ((music_pitch_bend & 255) + x) >> 8;
        if (r[music_pitch_bend + x] & 128)
            cost(p, 28 + page + (((music_ch_vol & 255) + x) >> 8), 7);
        else
            cost(p, 18 + page, 4);
        break;
    }
    case ENTRY(6, 0x813D): {
        unsigned cnt = r[tmp_94] & 0x0Fu;
        p->nz_source = NZ_VALUE;
        p->nz_value = 0; /* every exit ends on beq taken or bne not taken -> Z=1, N=0 */
        if (!cnt) {
            cost(p, 14, 4);
        } else {
            unsigned y1 = (r[tmp_1c] + 1u) & 0xFFu;
            unsigned pg1 = ((player_char_id & 255u) + y1) >> 8;
            unsigned y2 = r[player_char_id + y1];
            unsigned pg2 = (0x38u + y2) >> 8;
            unsigned y3 = r[tmp_95];
            unsigned pg3 = (0x02u + y3) >> 8;
            unsigned cyc = 40u + pg1 + pg2 + pg3;
            unsigned ins = 14u;
            unsigned y = y3;
            for (;;) {
                if (cnt == 1u) {
                    cyc += 19u;
                    ins += 4u;
                    break;
                }
                cnt--;
                y = (y + 4u) & 0xFFu;
                if (y == 0u) {
                    cyc += 28u;
                    ins += 9u;
                    break;
                }
                cyc += 23u;
                ins += 8u;
            }
            cost(p, cyc, ins);
        }
        break;
    }
    case ENTRY(6, 0x81EB): {
        if ((x & 3u) == 0u) {
            unsigned iters = x ? ((256u - x) >> 2) : 64u;
            p->nz_source = NZ_VALUE;
            p->nz_value = 0; /* exits on 4x inx wrapping X to 0 */
            cost(p, 7u + iters * 16u, 2u + iters * 6u);
        }
        break;
    }
    case ENTRY(6, 0x81F7):
        p->nz_source = NZ_LIFT; /* bare rts */
        cost(p, 6, 1);
        break;
    case ENTRY(6, 0x9A09):
        if (r[cutscene_active_flag])
            cost(p, 13, 3);
        else
            cost(p, 36, 10);
        break;
    case ENTRY(6, 0x9A21): {
        unsigned timer = r[screen_fade_timer];
        if (!timer)
            cost(p, 22, 5);
        else if (timer > 1) {
            p->nz_source = NZ_VALUE;
            p->nz_value = (uint8_t)(timer - 1); /* DEC, not A */
            cost(p, 30, 7);
        } else {
            unsigned a = r[screen_fade_step], b = r[screen_fade_level];
            p->carry = a + b > 255;
            p->overflow = (~(a ^ b) & (a ^ (a + b)) & 128) != 0;
            if ((a + b) & 0x30)
                cost(p, 54, 15);
            else
                cost(p, 69, 20);
        }
        if (r[cutscene_timer_lo] == 255)
            cost(p, p->cycles + 5, p->instructions + 1);
        break;
    }
    case ENTRY(6, 0xE59A):
        cost(p, 14, 4);
        break;
    default: {
        const M15LeafDesc *d = find_leaf(ri);
        if (d) {
            unsigned cyc = d->cycles;
            for (unsigned i = 0; i < d->pg_count; ++i) {
                unsigned idx = d->pg[i].reg == 1u ? x : (unsigned)n->cpu.y;
                cyc += ((unsigned)d->pg[i].base_lo + idx) >> 8;
            }
            p->nz_source = d->nz_source;
            p->carry = d->carry;
            p->overflow = d->overflow;
            cost(p, cyc, d->instructions);
        } else {
            const M15DagDesc *g = find_dag(ri);
            if (g)
                g->fn(n, p);
        }
        break;
    }
    }
}

int m15_plan_cost(const Nes *n, const M15RoutInfo *ri, M15Path *path)
{
    if (!m15_has_contract(ri))
        return 0;
    timing(n, ri, path);
    return path->cycles != 0;
}

int m15_plan(const Nes *n, const M15RoutInfo *ri, M15Path *path)
{
    int32_t budget = n->cpu.budget;
    if (budget <= 0 || !m15_plan_cost(n, ri, path))
        return 0;
    /* The dot scheduler often grants small slices. During visible lines the PPU
     * never reads CPU RAM and cannot assert NMI. Count complete future visible
     * lines before the frame boundary; overshoot is carried by cpu_run. On the
     * old PPU, begin_line() calls refresh_line() with fix_pending == 0, so we
     * skip scanline 0 (odd-frame 340-dot quirk / frame-1 VBlank) and avoid
     * landing inside the 4-dot FIX_PIXEL (268..271) window on a future line. */
    if (n->ppu.model == PPU_MODEL_NEW && n->ppu.sl >= 1 && n->ppu.sl < 240) {
        budget += (240 - n->ppu.sl) * 341 * 16;
    } else if (n->ppu.model == PPU_MODEL_OLD && !n->ppu.dead_frames &&
               n->ppu.scanline >= 1 && n->ppu.scanline < 239) {
        int32_t multi = budget + (238 - n->ppu.scanline) * 341 * 16;
        if ((int64_t)path->cycles * CPU_CYCLE_UNITS > budget &&
            (int64_t)path->cycles * CPU_CYCLE_UNITS <= multi) {
            int64_t now_after = (int64_t)(n->cpu.cycles + path->cycles) * CPU_CYCLE_UNITS;
            int64_t off = (now_after - n->ppu.line_start) % (341 * 16);
            int landing_px;
            if (off < 0)
                off += 341 * 16;
            landing_px = (int)(off / 16);
            if (landing_px < 260 || landing_px >= 276)
                budget = multi;
        }
    }
    return path->cycles * CPU_CYCLE_UNITS <= (unsigned)budget &&
           nes_can_batch_ticks(n, path->cycles);
}

void m15_live_out(M6 *m, const M15Path *path)
{
    if (path->nz_source == NZ_EXACT) {
        m->n = (path->nz_value >> 1) & 1u;
        m->z = path->nz_value & 1u;
    } else if (path->nz_source != NZ_LIFT) {
        uint8_t value = path->nz_source == NZ_A ? m->a
                      : path->nz_source == NZ_X ? m->x
                      : path->nz_source == NZ_Y ? m->y
                      : path->nz_value;
        m->z = value == 0;
        m->n = value >> 7;
    }
    if (path->carry >= 0)
        m->c = (uint8_t)path->carry;
    if (path->overflow >= 0)
        m->v = (uint8_t)path->overflow;
}
