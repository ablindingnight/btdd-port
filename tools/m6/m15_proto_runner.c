/* M15 standalone C engine link & live TAS shadow-verification prototype.
 *
 * Linked by tools/m6/m6_m15_proto.py with all bank-prefixed passing M6 C routines (b<N>_<name>),
 * fallback 6502 stubs for not-yet-decompiled callees, m15_dispatch.c, and btdd_core.
 *
 * Modes:
 *   m15_proto --link-check
 *   m15_proto ROM MOVIE [--new-ppu] [--frames N] [--shadow K] [--shadow-strict]
 *
 * In TAS mode, runs the reference NES machine over MOVIE and:
 *   1. Measures exact dynamic ROM instruction coverage and routine-call coverage of the linked M6 C.
 *   2. Optionally (--shadow K) runs our fully linked M15 C functions (calling each other directly in C,
 *      not through per-callee stubs!) in lockstep against the 6502 on up to K live gameplay calls per
 *      routine, checking all 2 KB RAM (above S) and every hardware read/write in exact order.
 *   3. Prints the top un-decompiled routines actually executed during gameplay.
 */
#include "m6_api.h"
#include "nes/nes.h"
#include "rom/rom.h"
#include "runtime/cpu.h"
#include "runtime/fm2.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef void (*M15Fn)(M6 *m);

typedef struct M15RoutInfo {
    uint8_t bank;
    uint16_t start;
    uint16_t end;
    uint8_t has_c;
    const char *name;
    M15Fn fn;
} M15RoutInfo;

extern const M15RoutInfo m15_routs[];
extern const int m15_rout_count;

/* Fast lookup tables built at startup from m15_routs[] */
static M15Fn g_dispatch[8][0x8000];
static int16_t g_entry_id[8][0x8000]; /* routine index at exact start address, or -1 */
static int16_t g_owner_id[8][0x8000]; /* routine index covering PC, or -1 */
static uint8_t g_in_c[8][0x8000];     /* 1 if PC falls inside a passing M6 C routine */

static Rom g_rom;

/* ---- Sandboxed M6 runtime (same bus/stack contract as m6_harness.c) ---- */
#define M15_MAX_ACC 8192

typedef struct M15Acc {
    uint16_t addr;
    uint8_t value;
    uint8_t kind; /* 1 = read, 2 = write */
} M15Acc;

typedef struct M15Box {
    uint8_t ram[2048];
    int bank;
    int recording; /* 1 = original (records hardware), 0 = candidate (replays reads & checks writes) */
    M15Acc *acc;
    int n_acc;
    int pos;
    int failed;
    uint8_t entry_s;
    uint8_t entry_p;
    int call_depth;
    char err[256];
} M15Box;

static uint8_t box_read(M15Box *b, uint16_t addr)
{
    if (addr < 0x2000)
        return b->ram[addr & 0x7FF];
    if (addr >= 0x8000)
        return rom_read(&g_rom, b->bank, addr);
    if (b->recording) {
        uint8_t v = 0; /* deterministic open/hw reply during shadow probe */
        if (b->n_acc >= M15_MAX_ACC) {
            b->failed = 1;
            snprintf(b->err, sizeof b->err, "too many hardware accesses");
            return 0;
        }
        b->acc[b->n_acc].addr = addr;
        b->acc[b->n_acc].value = v;
        b->acc[b->n_acc].kind = 1;
        b->n_acc++;
        return v;
    }
    if (b->pos >= b->n_acc) {
        if (!b->failed)
            snprintf(b->err, sizeof b->err, "extra read $%04X", addr);
        b->failed = 1;
        return 0;
    }
    if (b->acc[b->pos].kind != 1 || b->acc[b->pos].addr != addr) {
        if (!b->failed)
            snprintf(b->err, sizeof b->err, "read $%04X vs expected %s $%04X",
                     addr, b->acc[b->pos].kind == 1 ? "read" : "write", b->acc[b->pos].addr);
        b->failed = 1;
        return 0;
    }
    return b->acc[b->pos++].value;
}

static void box_write(M15Box *b, uint16_t addr, uint8_t value)
{
    if (addr < 0x2000) {
        b->ram[addr & 0x7FF] = value;
        return;
    }
    if (addr >= 0x8000)
        b->bank = value & 7;
    if (b->recording) {
        if (b->n_acc >= M15_MAX_ACC) {
            b->failed = 1;
            snprintf(b->err, sizeof b->err, "too many hardware accesses");
            return;
        }
        b->acc[b->n_acc].addr = addr;
        b->acc[b->n_acc].value = value;
        b->acc[b->n_acc].kind = 2;
        b->n_acc++;
        return;
    }
    if (b->pos >= b->n_acc) {
        if (!b->failed)
            snprintf(b->err, sizeof b->err, "extra write $%04X=$%02X", addr, value);
        b->failed = 1;
        return;
    }
    if (b->acc[b->pos].kind != 2 || b->acc[b->pos].addr != addr) {
        if (!b->failed)
            snprintf(b->err, sizeof b->err, "write $%04X=$%02X vs expected %s $%04X",
                     addr, value, b->acc[b->pos].kind == 1 ? "read" : "write", b->acc[b->pos].addr);
        b->failed = 1;
        return;
    }
    if (b->acc[b->pos].value != value) {
        if (!b->failed)
            snprintf(b->err, sizeof b->err, "write $%04X=$%02X expected $%02X",
                     addr, value, b->acc[b->pos].value);
        b->failed = 1;
    }
    b->pos++;
}

static uint8_t box_cpu_rd(void *ctx, uint16_t addr) { return box_read(ctx, addr); }
static void box_cpu_wr(void *ctx, uint16_t addr, uint8_t val) { box_write(ctx, addr, val); }

uint8_t bus_read(M6 *m, uint16_t addr) { return box_read(m->ctx, addr); }
void bus_write(M6 *m, uint16_t addr, uint8_t value) { box_write(m->ctx, addr, value); }

static void run_at(M6 *m, uint16_t addr, uint8_t s)
{
    M15Box *b = m->ctx;
    Cpu c;
    long steps;
    cpu_init(&c, b, box_cpu_rd, box_cpu_wr, NULL);
    c.a = m->a;
    c.x = m->x;
    c.y = m->y;
    c.s = s;
    c.p = c.p_before = (uint8_t)((b->entry_p & 0x3C) | (m->c ? 1 : 0) | (m->z ? 2 : 0) |
                                 (m->v ? 0x40 : 0) | (m->n ? 0x80 : 0));
    c.pc = addr;
    b->call_depth++;
    for (steps = 0; steps < 200000; steps++) {
        uint8_t op = c.pc >= 0x8000 ? rom_read(&g_rom, b->bank, c.pc) : b->ram[c.pc & 0x7FF];
        if (op == 0x60 && c.s == s)
            break;
        cpu_step(&c);
        if (c.jammed || b->failed)
            break;
    }
    if (steps >= 200000)
        b->failed = 1;
    b->call_depth--;
    m->a = c.a;
    m->x = c.x;
    m->y = c.y;
    m->c = c.p & 1;
    m->z = (c.p >> 1) & 1;
    m->v = (c.p >> 6) & 1;
    m->n = (c.p >> 7) & 1;
}

void m6_call(M6 *m, uint16_t addr)
{
    M15Box *b = m->ctx;
    run_at(m, addr, (uint8_t)(b->entry_s - 2 - 2 * b->call_depth));
}

void jump_to(M6 *m, uint16_t target)
{
    M15Box *b = m->ctx;
    run_at(m, target, (uint8_t)(b->entry_s - 2 * b->call_depth));
}

void far_call(M6 *m, uint8_t bank_index, uint8_t slot)
{
    m->x = slot;
    m->y = bank_index;
    m6_call(m, 0xFFCB);
}

/* ---- Live TAS coverage & shadow checker ---- */
static uint64_t g_total_rom_insns = 0;
static uint64_t g_c_rom_insns = 0;
static uint64_t g_total_calls = 0;
static uint64_t g_c_calls = 0;
static uint64_t *g_rout_calls = NULL;
static uint64_t *g_rout_insns = NULL;
static int *g_shadow_tried = NULL;
static int *g_shadow_passed = NULL;
static int *g_shadow_failed = NULL;
static char (*g_shadow_err)[256] = NULL;

static int g_shadow_limit = 0;
static int g_shadow_strict = 0;
static uint64_t g_shadow_total_pass = 0;
static uint64_t g_shadow_total_fail = 0;
static uint64_t g_shadow_total_skip = 0;

static M15Acc g_acc_buf[M15_MAX_ACC];

static void shadow_verify(const Nes *nes, int rid)
{
    const M15RoutInfo *ri = &m15_routs[rid];
    M15Box exp_box, got_box;
    Cpu cpu;
    M6 m;
    long steps;
    int i, hw_read_seen = 0;

    memset(&exp_box, 0, sizeof exp_box);
    memcpy(exp_box.ram, nes->ram, 2048);
    exp_box.bank = nes->prg_bank;
    exp_box.recording = 1;
    exp_box.acc = g_acc_buf;
    exp_box.entry_s = nes->cpu.s;
    exp_box.entry_p = nes->cpu.p;

    cpu_init(&cpu, &exp_box, box_cpu_rd, box_cpu_wr, NULL);
    cpu.a = nes->cpu.a;
    cpu.x = nes->cpu.x;
    cpu.y = nes->cpu.y;
    cpu.s = nes->cpu.s;
    cpu.p = cpu.p_before = nes->cpu.p;
    cpu.pc = ri->start;

    for (steps = 0; steps < 200000; steps++) {
        uint8_t op = cpu.pc >= 0x8000 ? rom_read(&g_rom, exp_box.bank, cpu.pc) : exp_box.ram[cpu.pc & 0x7FF];
        if (op == 0x60 && cpu.s == nes->cpu.s)
            break;
        cpu_step(&cpu);
        if (cpu.jammed || exp_box.failed) {
            g_shadow_total_skip++;
            return;
        }
    }
    if (steps >= 200000) {
        g_shadow_total_skip++;
        return;
    }
    /* Skip routines that read PPU/APU/joypad in this synthetic snapshot if hardware read value matters
     * (e.g. $2002 wait loops), though normal $2007 writes/reads still work cleanly. */
    for (i = 0; i < exp_box.n_acc; i++)
        if (g_acc_buf[i].kind == 1 && g_acc_buf[i].addr < 0x8000)
            hw_read_seen = 1;
    (void)hw_read_seen;

    memset(&got_box, 0, sizeof got_box);
    memcpy(got_box.ram, nes->ram, 2048);
    got_box.bank = nes->prg_bank;
    got_box.recording = 0;
    got_box.acc = g_acc_buf;
    got_box.n_acc = exp_box.n_acc;
    got_box.entry_s = nes->cpu.s;
    got_box.entry_p = nes->cpu.p;

    m.a = nes->cpu.a;
    m.x = nes->cpu.x;
    m.y = nes->cpu.y;
    m.c = nes->cpu.p & 1;
    m.z = (nes->cpu.p >> 1) & 1;
    m.n = (nes->cpu.p >> 7) & 1;
    m.v = (nes->cpu.p >> 6) & 1;
    m.ram = got_box.ram;
    m.ctx = &got_box;

    ri->fn(&m);

    g_shadow_tried[rid]++;
    if (got_box.failed) {
        g_shadow_failed[rid]++;
        g_shadow_total_fail++;
        if (!g_shadow_err[rid][0])
            snprintf(g_shadow_err[rid], 256, "hw: %s", got_box.err);
        return;
    }
    if (got_box.pos != got_box.n_acc) {
        g_shadow_failed[rid]++;
        g_shadow_total_fail++;
        if (!g_shadow_err[rid][0])
            snprintf(g_shadow_err[rid], 256, "missing hw access (%d/%d matched, next %s $%04X)",
                     got_box.pos, got_box.n_acc,
                     g_acc_buf[got_box.pos].kind == 1 ? "read" : "write", g_acc_buf[got_box.pos].addr);
        return;
    }
    /* Compare all RAM except free stack area $0100..$0100+entry_s */
    for (i = 0; i < 2048; i++) {
        if (i >= 0x100 && i <= 0x100 + (int)nes->cpu.s)
            continue;
        if (exp_box.ram[i] != got_box.ram[i]) {
            g_shadow_failed[rid]++;
            g_shadow_total_fail++;
            if (!g_shadow_err[rid][0])
                snprintf(g_shadow_err[rid], 256, "RAM $%04X expected $%02X got $%02X",
                         i, exp_box.ram[i], got_box.ram[i]);
            return;
        }
    }
    if (g_shadow_strict) {
        if (m.a != cpu.a || m.x != cpu.x || m.y != cpu.y) {
            g_shadow_failed[rid]++;
            g_shadow_total_fail++;
            if (!g_shadow_err[rid][0])
                snprintf(g_shadow_err[rid], 256, "regs exp A=%02X X=%02X Y=%02X got A=%02X X=%02X Y=%02X",
                         cpu.a, cpu.x, cpu.y, m.a, m.x, m.y);
            return;
        }
    }
    g_shadow_passed[rid]++;
    g_shadow_total_pass++;
}

static void on_insn(void *ctx, Cpu *cpu)
{
    Nes *nes = (Nes *)ctx;
    uint16_t pc = cpu->pc;
    int bank, off, oid, eid;
    if (pc < 0x8000)
        return;
    bank = nes->prg_bank & 7;
    off = pc - 0x8000;
    g_total_rom_insns++;
    if (g_in_c[bank][off])
        g_c_rom_insns++;
    oid = g_owner_id[bank][off];
    if (oid >= 0)
        g_rout_insns[oid]++;
    eid = g_entry_id[bank][off];
    if (eid >= 0) {
        g_total_calls++;
        g_rout_calls[eid]++;
        if (m15_routs[eid].has_c) {
            g_c_calls++;
            if (g_shadow_limit > 0 && g_shadow_tried[eid] < g_shadow_limit)
                shadow_verify(nes, eid);
        }
    }
}

static void init_tables(void)
{
    int i, b, off;
    memset(g_dispatch, 0, sizeof g_dispatch);
    memset(g_in_c, 0, sizeof g_in_c);
    for (b = 0; b < 8; b++) {
        for (off = 0; off < 0x8000; off++) {
            g_entry_id[b][off] = -1;
            g_owner_id[b][off] = -1;
        }
    }
    for (i = 0; i < m15_rout_count; i++) {
        const M15RoutInfo *ri = &m15_routs[i];
        int b_i = ri->bank & 7;
        uint32_t a;
        if (ri->start >= 0x8000) {
            g_entry_id[b_i][ri->start - 0x8000] = (int16_t)i;
            if (ri->has_c && ri->fn)
                g_dispatch[b_i][ri->start - 0x8000] = ri->fn;
            for (a = ri->start; a <= ri->end && a <= 0xFFFF; a++) {
                if (g_owner_id[b_i][a - 0x8000] < 0 || ri->has_c)
                    g_owner_id[b_i][a - 0x8000] = (int16_t)i;
                if (ri->has_c)
                    g_in_c[b_i][a - 0x8000] = 1;
            }
        }
    }
}

typedef struct RankRow {
    int rid;
    uint64_t insns;
    uint64_t calls;
} RankRow;

static int cmp_rank_desc(const void *a, const void *b)
{
    const RankRow *ra = a, *rb = b;
    if (rb->insns != ra->insns)
        return rb->insns > ra->insns ? 1 : -1;
    if (rb->calls != ra->calls)
        return rb->calls > ra->calls ? 1 : -1;
    return ra->rid - rb->rid;
}

int main(int argc, char **argv)
{
    int i, link_only = 0, new_ppu = 0;
    long max_frames = 0;
    const char *rom_path = NULL, *movie_path = NULL;
    int c_by_bank[8] = {0}, tot_by_bank[8] = {0};

    init_tables();
    for (i = 0; i < m15_rout_count; i++) {
        tot_by_bank[m15_routs[i].bank & 7]++;
        if (m15_routs[i].has_c)
            c_by_bank[m15_routs[i].bank & 7]++;
    }

    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--link-check") == 0)
            link_only = 1;
        else if (strcmp(argv[i], "--new-ppu") == 0)
            new_ppu = 1;
        else if (strcmp(argv[i], "--shadow-strict") == 0)
            g_shadow_strict = 1;
        else if (strcmp(argv[i], "--frames") == 0 && i + 1 < argc)
            max_frames = strtol(argv[++i], NULL, 10);
        else if (strcmp(argv[i], "--shadow") == 0 && i + 1 < argc)
            g_shadow_limit = atoi(argv[++i]);
        else if (!rom_path)
            rom_path = argv[i];
        else if (!movie_path)
            movie_path = argv[i];
    }

    int tot_c = 0;
    for (i = 0; i < 8; i++)
        tot_c += c_by_bank[i];
    printf("M15 linked prototype: %d/%d routines linked in native C across 8 banks\n", tot_c, m15_rout_count);
    for (i = 0; i < 8; i++)
        printf("  bank %d: %3d / %3d in C\n", i, c_by_bank[i], tot_by_bank[i]);
    if (link_only || !rom_path || !movie_path)
        return 0;

    char sha1[41], err[256];
    RomResult rr = rom_load(rom_path, &g_rom, sha1);
    if (rr != ROM_OK) {
        fprintf(stderr, "rom_load: %s\n", rom_result_text(rr));
        return 2;
    }
    Fm2 movie;
    if (fm2_load(movie_path, &movie, err, sizeof err) != 0) {
        fprintf(stderr, "fm2_load: %s\n", err);
        return 2;
    }

    g_rout_calls = calloc((size_t)m15_rout_count, sizeof(uint64_t));
    g_rout_insns = calloc((size_t)m15_rout_count, sizeof(uint64_t));
    g_shadow_tried = calloc((size_t)m15_rout_count, sizeof(int));
    g_shadow_passed = calloc((size_t)m15_rout_count, sizeof(int));
    g_shadow_failed = calloc((size_t)m15_rout_count, sizeof(int));
    g_shadow_err = calloc((size_t)m15_rout_count, 256);

    Nes nes;
    nes_init(&nes, &g_rom);
    nes_power(&nes, (new_ppu || movie.new_ppu) ? PPU_MODEL_NEW : PPU_MODEL_OLD);
    nes.cpu.insn_hook = on_insn;

    long nframes = movie.count;
    if (max_frames > 0 && max_frames < nframes)
        nframes = max_frames;

    for (long f = 0; f < nframes; f++) {
        if (movie.frames[f].cmd & FM2_CMD_POWER)
            nes_power(&nes, (new_ppu || movie.new_ppu) ? PPU_MODEL_NEW : PPU_MODEL_OLD);
        else if (movie.frames[f].cmd & FM2_CMD_RESET)
            cpu_reset(&nes.cpu);
        nes_set_pads(&nes, movie.frames[f].pad[0], movie.frames[f].pad[1]);
        nes_run_frame(&nes);
    }

    int hit_c = 0, hit_noc = 0;
    for (i = 0; i < m15_rout_count; i++) {
        if (g_rout_calls[i] > 0 || g_rout_insns[i] > 0) {
            if (m15_routs[i].has_c)
                hit_c++;
            else
                hit_noc++;
        }
    }

    printf("\n=== TAS Coverage (%ld frames, %s) ===\n", nframes, movie_path);
    printf("  ROM instructions: %llu / %llu in M6 C (%.2f%%)\n",
           (unsigned long long)g_c_rom_insns, (unsigned long long)g_total_rom_insns,
           100.0 * (double)g_c_rom_insns / (g_total_rom_insns ? (double)g_total_rom_insns : 1.0));
    printf("  Routine calls:    %llu / %llu in M6 C (%.2f%%)\n",
           (unsigned long long)g_c_calls, (unsigned long long)g_total_calls,
           100.0 * (double)g_c_calls / (g_total_calls ? (double)g_total_calls : 1.0));
    printf("  Distinct routines executed: %d in M6 C, %d not yet in M6 C (%.1f%%)\n",
           hit_c, hit_noc, 100.0 * (double)hit_c / ((hit_c + hit_noc) ? (double)(hit_c + hit_noc) : 1.0));

    if (g_shadow_limit > 0) {
        int routs_ok = 0, routs_bad = 0;
        for (i = 0; i < m15_rout_count; i++) {
            if (g_shadow_failed[i] > 0)
                routs_bad++;
            else if (g_shadow_passed[i] > 0)
                routs_ok++;
        }
        printf("\n=== Linked M15 Shadow Verification (up to %d calls/routine, direct C->C calls) ===\n",
               g_shadow_limit);
        printf("  Calls:    %llu PASS, %llu FAIL, %llu skipped (non-returning/timeout)\n",
               (unsigned long long)g_shadow_total_pass, (unsigned long long)g_shadow_total_fail,
               (unsigned long long)g_shadow_total_skip);
        printf("  Routines: %d PASS, %d FAIL\n", routs_ok, routs_bad);
        if (routs_bad > 0) {
            printf("  Failing linked routines:\n");
            for (i = 0; i < m15_rout_count; i++) {
                if (g_shadow_failed[i] > 0) {
                    printf("    b%d:%04X %-36s (%d fail / %d pass): %s\n",
                           m15_routs[i].bank, m15_routs[i].start, m15_routs[i].name,
                           g_shadow_failed[i], g_shadow_passed[i], g_shadow_err[i]);
                }
            }
        }
    }

    RankRow *rows = malloc((size_t)m15_rout_count * sizeof(RankRow));
    int nrow = 0;
    for (i = 0; i < m15_rout_count; i++) {
        if (!m15_routs[i].has_c && (g_rout_insns[i] > 0 || g_rout_calls[i] > 0)) {
            rows[nrow].rid = i;
            rows[nrow].insns = g_rout_insns[i];
            rows[nrow].calls = g_rout_calls[i];
            nrow++;
        }
    }
    qsort(rows, (size_t)nrow, sizeof(RankRow), cmp_rank_desc);
    printf("\n=== Top Un-decompiled Routines Executed in Gameplay (%d total) ===\n", nrow);
    for (i = 0; i < nrow && i < 30; i++) {
        const M15RoutInfo *ri = &m15_routs[rows[i].rid];
        printf("  %2d. b%d:%04X %-34s %10llu insns (%5.2f%%)  %8llu calls\n",
               i + 1, ri->bank, ri->start, ri->name,
               (unsigned long long)rows[i].insns,
               100.0 * (double)rows[i].insns / (g_total_rom_insns ? (double)g_total_rom_insns : 1.0),
               (unsigned long long)rows[i].calls);
    }

    free(rows);
    free(g_rout_calls);
    free(g_rout_insns);
    free(g_shadow_tried);
    free(g_shadow_passed);
    free(g_shadow_failed);
    free(g_shadow_err);
    fm2_free(&movie);
    return g_shadow_total_fail > 0 ? 1 : 0;
}
