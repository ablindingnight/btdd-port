/* Local test with a user-supplied ROM. Exercise branch exits, indexed page
 * crossings, stack wrap and flag live-outs, including paths rare in movies. */
#include "game/m15.h"
#include "game/m15_exact.h"
#include "nes/state.h"
#include <stdio.h>
#include <string.h>

static Nes n, ref;
static Rom rom;
static uint8_t watch[65536];
static uint32_t seed = 1;

static uint8_t next_byte(void)
{
    seed = seed * 1664525u + 1013904223u;
    return (uint8_t)(seed >> 24);
}

static int run(const M15RoutInfo *ri, unsigned i)
{
    Cpu *c = &n.cpu;
    unsigned steps = 0;
    uint8_t sp;
    for (unsigned j = 0; j < sizeof n.ram; ++j)
        n.ram[j] = next_byte();
    n.prg_bank = ri->bank;
    c->pc = ri->start;
    c->cycles = c->instructions = 0;
    c->budget = 200 * CPU_CYCLE_UNITS;
    c->irq = 0;
    c->p = next_byte();
    c->a = next_byte();
    c->x = (uint8_t)i;
    c->y = next_byte();
    sp = c->s = (uint8_t)(i >> 2);
    if (i & 1) n.ram[0x18] = n.ram[0x6C5] = 255;
    if (i & 2) n.ram[0x19] = 255;
    if (i & 4) n.ram[0x1A] = 255;
    if (i & 8) n.ram[0x10] = 4;
    if (i & 16) n.ram[0xBF] = n.ram[0x6A4] = 0;
    if (i & 32) n.ram[0x6A5] = (uint8_t)((i >> 6) & 1);
    if (ri->start == 0xEE2D)
        n.ram[0x566 + c->x] = (uint8_t)(i >> 2);
    if (ri->start == 0x8F6A)
        n.ram[0x566 + c->x] = (i & 1) ? (uint8_t)(next_byte() & 0x0Fu) : next_byte();
    if (ri->start == 0xFFEB) {
        c->x = (uint8_t)(1u + (i % 38u));
        c->y = (i % 64u == 0u) ? 2u : 1u; /* 1008 short in-budget cases + 16 over-budget deferrals */
    }
    if (ri->start == 0x81EB) {
        c->budget = 1100 * CPU_CYCLE_UNITS; /* exercise all 64 aligned OAM counts up to 1031 cycles */
        c->x = (i % 64u == 63u) ? (uint8_t)((i & 3u) | 1u) : (uint8_t)((i & 0x3Fu) << 2);
    }
    if (ri->start == 0x813D) {
        c->budget = 450 * CPU_CYCLE_UNITS; /* up to 15 OAM palette writes (~385 cycles) */
        if (i & 1) n.ram[0x94] &= 0xF0u;
        if (i & 2) n.ram[0x95] = (uint8_t)(0xF0u + ((i >> 2) & 0x0Fu));
    }
    if ((ri->bank == 3 && (ri->start == 0x9217 || ri->start == 0x925B)) ||
        (ri->bank == 3 && ri->start == 0xD73F) ||
        (ri->bank == 5 && ri->start == 0xB151)) {
        uint8_t zp = (ri->start == 0x9217 || ri->start == 0x925B) ? 0x3Du
                   : (ri->start == 0xB151) ? 0x21u : 0x1Fu;
        /* 63/64 valid ROM/RAM pointers (incl. page crosses); 1/64 deliberate MMIO deferral */
        n.ram[zp + 1u] = (i % 64u == 0u) ? 0x20u : (uint8_t)(0x80u | (n.ram[zp + 1u] & 0x3Eu));
    }
    if (ri->bank == 3 && ri->start == 0xD73F)
        n.ram[0x1B] = (uint8_t)(1u + (n.ram[0x1B] % 15u)); /* valid non-zero spawn-table index when Y == $FF */
    if (ri->bank == 6 && ri->start == 0x9FF1) {
        uint8_t y0 = n.ram[0x06D9];
        n.ram[(0x0728u + y0) & 0x7FFu] &= 7u; /* valid cutscene anim table index */
    }

    ref = n;
    ref.cpu.ctx = &ref;
    ref.ppu.cpu = &ref.cpu;
    if (!c->pc_hook_map[c->pc] || !c->pc_hook(&n, c)) {
        if (ri->start == 0xEE2D && n.ram[0x566 + c->x] == 255)
            return 0;
        if (ri->start == 0x8F6A && (n.ram[0x566 + c->x] & 0xF0u) != 0)
            return 0;
        if (ri->start == 0xFFEB && c->y > 1u)
            return 0;
        if (ri->start == 0x81EB && (c->x & 3u) != 0)
            return 0;
        if ((ri->bank == 3 && (ri->start == 0x9217 || ri->start == 0x925B || ri->start == 0xD73F)) ||
            (ri->bank == 5 && ri->start == 0xB151) ||
            (ri->bank == 6 && ri->start == 0x9FF1)) {
            if (i % 64u == 0u)
                return 0; /* expected MMIO deferral */
        }
        fprintf(stderr, "unexpected fallback b%u:%04X case %u\n", ri->bank, ri->start, i);
        return -1;
    }
    do {
        cpu_step(&ref.cpu);
        ++steps;
    } while (steps < 600 && (ref.cpu.last_op != 0x60 || ref.cpu.s != (uint8_t)(sp + 2)));
    if (memcmp(&ref.cpu, c, offsetof(Cpu, ctx)) || memcmp(ref.ram, n.ram, sizeof n.ram)) {
        int rdiff = -1;
        for (int j = 0; j < (int)sizeof n.ram; ++j)
            if (ref.ram[j] != n.ram[j]) { rdiff = j; break; }
        fprintf(stderr, "b%u:%04X case %u cyc %llu/%llu ins %llu/%u A %02X/%02X X %02X/%02X Y %02X/%02X P %02X/%02X ramdiff=%d\n",
                ri->bank, ri->start, i, (unsigned long long)c->cycles, (unsigned long long)ref.cpu.cycles,
                (unsigned long long)c->instructions, steps, c->a, ref.cpu.a, c->x, ref.cpu.x,
                c->y, ref.cpu.y, c->p, ref.cpu.p, rdiff);
        return -1;
    }
    return 1;
}

static int run_inline(const M15RoutInfo *ri, unsigned i)
{
    Cpu *c = &n.cpu;
    nes_power(&n, PPU_MODEL_OLD);
    m15_attach(&n);
    for (unsigned j = 0; j < sizeof n.ram; ++j)
        n.ram[j] = next_byte();
    n.pad[0] = next_byte();
    n.pad[1] = next_byte();
    n.prg_bank = ri->bank;
    c->pc = ri->start;
    c->cycles = c->instructions = 0;
    c->budget = 800 * CPU_CYCLE_UNITS;
    c->irq = 0;
    c->p = next_byte();
    c->a = next_byte();
    c->x = (uint8_t)i;
    c->y = next_byte();
    c->s = (uint8_t)(i >> 1);
    /* Bias common zero-page pointers ($1F/$21/$3D) toward valid ROM/RAM pages 7/8 of the time
     * so (zp),Y routines exercise deep loops, while still testing 1/8 random MMIO deferrals. */
    if ((i & 7u) != 0) {
        static const uint8_t zps[] = { 0x1Fu, 0x21u, 0x3Du };
        for (unsigned k = 0; k < sizeof zps; ++k) {
            uint8_t hi = n.ram[zps[k] + 1u];
            if (hi >= 0x20u && hi < 0x80u)
                n.ram[zps[k] + 1u] = (uint8_t)(0x80u | (hi & 0x3Eu));
        }
    }

    ref = n;
    ref.cpu.ctx = &ref;
    ref.ppu.cpu = &ref.cpu;
    if (!c->pc_hook_map[c->pc] || !c->pc_hook(&n, c))
        return 0; /* deferred cleanly before instruction 0 (e.g. MMIO or budget < max_step_cyc) */

    for (uint64_t k = 0; k < c->instructions; ++k)
        cpu_step(&ref.cpu);

    if (c->pc != ref.cpu.pc || c->a != ref.cpu.a || c->x != ref.cpu.x ||
        c->y != ref.cpu.y || c->s != ref.cpu.s || c->p != ref.cpu.p ||
        c->p_before != ref.cpu.p_before || c->bus != ref.cpu.bus ||
        c->last_op != ref.cpu.last_op ||
        c->cycles != ref.cpu.cycles || c->budget != ref.cpu.budget ||
        c->instructions != ref.cpu.instructions ||
        memcmp(ref.ram, n.ram, sizeof n.ram) ||
        memcmp(ref.apu_regs, n.apu_regs, sizeof n.apu_regs) ||
        memcmp(ref.pad_bit, n.pad_bit, sizeof n.pad_bit) ||
        ref.strobe != n.strobe ||
        ref.ppu.ctrl != n.ppu.ctrl || ref.ppu.mask != n.ppu.mask ||
        ref.ppu.v != n.ppu.v || ref.ppu.t != n.ppu.t ||
        ref.ppu.fine_x != n.ppu.fine_x || ref.ppu.latch != n.ppu.latch ||
        ref.ppu.oam_addr != n.ppu.oam_addr ||
        ref.ppu.status != n.ppu.status || ref.ppu.toggle != n.ppu.toggle ||
        ref.ppu.read_buf != n.ppu.read_buf ||
        memcmp(ref.ppu.oam, n.ppu.oam, sizeof n.ppu.oam) ||
        ref.prg_bank != n.prg_bank || ref.ppu.nt_page != n.ppu.nt_page ||
        ref.stats.mapper_writes != n.stats.mapper_writes ||
        ref.stats.bus_conflicts != n.stats.bus_conflicts) {
        int rdiff = -1;
        for (int j = 0; j < (int)sizeof n.ram; ++j)
            if (ref.ram[j] != n.ram[j]) { rdiff = j; break; }
        fprintf(stderr, "INLINE b%u:%04X case %u pc %04X/%04X cyc %llu/%llu ins %llu "
                "A %02X/%02X X %02X/%02X Y %02X/%02X S %02X/%02X P %02X/%02X pb %02X/%02X "
                "bus %02X/%02X op %02X/%02X ramdiff=%d\n",
                ri->bank, ri->start, i, c->pc, ref.cpu.pc,
                (unsigned long long)c->cycles, (unsigned long long)ref.cpu.cycles,
                (unsigned long long)c->instructions,
                c->a, ref.cpu.a, c->x, ref.cpu.x, c->y, ref.cpu.y,
                c->s, ref.cpu.s, c->p, ref.cpu.p, c->p_before, ref.cpu.p_before,
                c->bus, ref.cpu.bus, c->last_op, ref.cpu.last_op, rdiff);
        return -1;
    }
    return 1;
}

static int far_call_tests(int *calls_out)
{
    /* Exercise exact $FFCB far_call_trampoline across bank 0/2 contracted jump-table
     * targets: both direct $FFCB entry (3-byte stack / jmp $FFCB tail-call shape)
     * and cpu_call(0xFFCB) (5-byte stack / jsr $FFCB shape), plus nametable bit 4
     * (bank_index 0x10..0x17) and safety deferrals (ram[0x14] != 0x80, y >= 0x18). */
    static const struct { uint8_t caller_bank, target_bank, slot; } cases[] = {
        { 1, 0, 0x03 }, { 3, 0, 0x15 }, { 6, 0, 0x2D },
        { 0, 2, 0x1B }, { 5, 2, 0x24 }, { 0, 2, 0x1B }
    };
    for (unsigned ci = 0; ci < sizeof cases / sizeof cases[0]; ++ci) {
        for (unsigned iter = 0; iter < 64; ++iter) {
            Cpu *c = &n.cpu;
            uint8_t sp;
            unsigned steps = 0;
            uint8_t bank_idx = (uint8_t)(cases[ci].target_bank | ((iter & 1u) ? 0x10u : 0u));
            int use_jsr_shape = (ci == 5) || ((iter & 2u) != 0);

            nes_power(&n, PPU_MODEL_OLD);
            m15_attach(&n);
            for (unsigned j = 0; j < sizeof n.ram; ++j)
                n.ram[j] = next_byte();
            n.ram[0x14] = 0x80u;
            n.prg_bank = cases[ci].caller_bank;
            c->pc = 0xFFCB;
            c->cycles = 1000;
            c->instructions = 0;
            c->budget = 300 * CPU_CYCLE_UNITS;
            c->irq = 0;
            c->p = next_byte();
            c->a = next_byte();
            c->x = cases[ci].slot;
            c->y = bank_idx;
            sp = c->s = (uint8_t)(0x40u + iter);
            if (use_jsr_shape) {
                /* Simulate caller's JSR $FFCB return address on stack (5 bytes total during callee). */
                n.ram[0x100u | sp] = 0x91u;
                n.ram[0x100u | (uint8_t)(sp - 1u)] = 0x23u;
                c->s = (uint8_t)(sp - 2u);
            }
            sp = c->s;

            ref = n;
            ref.cpu.ctx = &ref;
            ref.ppu.cpu = &ref.cpu;
            if (!c->pc_hook_map[0xFFCB] || !c->pc_hook(&n, c)) {
                fprintf(stderr, "far_call unexpected fallback ci=%u iter=%u\n", ci, iter);
                return 1;
            }
            do {
                cpu_step(&ref.cpu);
                ++steps;
            } while (steps < 400 && (ref.cpu.last_op != 0x60 || ref.cpu.s != (uint8_t)(sp + 2u)));
            if (memcmp(&ref.cpu, c, offsetof(Cpu, ctx)) ||
                memcmp(ref.ram, n.ram, sizeof n.ram) ||
                ref.prg_bank != n.prg_bank ||
                ref.ppu.nt_page != n.ppu.nt_page ||
                ref.stats.mapper_writes != n.stats.mapper_writes) {
                fprintf(stderr, "far_call mismatch ci=%u iter=%u cyc %llu/%llu ins %llu/%u "
                        "A %02X/%02X X %02X/%02X Y %02X/%02X P %02X/%02X S %02X/%02X bank %d/%d nt %d/%d\n",
                        ci, iter, (unsigned long long)c->cycles, (unsigned long long)ref.cpu.cycles,
                        (unsigned long long)c->instructions, steps,
                        c->a, ref.cpu.a, c->x, ref.cpu.x, c->y, ref.cpu.y,
                        c->p, ref.cpu.p, c->s, ref.cpu.s,
                        n.prg_bank, ref.prg_bank, n.ppu.nt_page, ref.ppu.nt_page);
                return 1;
            }
            (*calls_out)++;
        }
    }
    /* Exercise split $FFCB entry (39c) + $FFDF return (25c) directly on non-Phase-1 targets. */
    for (unsigned iter = 0; iter < 64; ++iter) {
        Cpu *c = &n.cpu;
        nes_power(&n, PPU_MODEL_OLD);
        m15_attach(&n);
        for (unsigned j = 0; j < sizeof n.ram; ++j)
            n.ram[j] = next_byte();
        n.ram[0x14] = 0x80u;
        n.prg_bank = (uint8_t)(iter & 7u);
        c->pc = 0xFFCB;
        c->cycles = 500;
        c->instructions = 0;
        c->budget = 100 * CPU_CYCLE_UNITS;
        c->irq = 0;
        c->p = next_byte();
        c->a = next_byte();
        c->x = 0x03u; /* bank 6 slot $03 -> $80D9 (Tier 2B inline call tree) */
        c->y = (uint8_t)(6u | ((iter & 1u) ? 0x10u : 0u));
        c->s = (uint8_t)(0x80u + iter);
        ref = n;
        ref.cpu.ctx = &ref;
        ref.ppu.cpu = &ref.cpu;
        if (!c->pc_hook_map[0xFFCB] || !c->pc_hook(&n, c)) {
            fprintf(stderr, "split $FFCB unexpected fallback iter=%u\n", iter);
            return 1;
        }
        for (unsigned k = 0; k < 11u; ++k)
            cpu_step(&ref.cpu);
        if (memcmp(&ref.cpu, c, offsetof(Cpu, ctx)) || memcmp(ref.ram, n.ram, sizeof n.ram) ||
            ref.prg_bank != n.prg_bank || ref.ppu.nt_page != n.ppu.nt_page ||
            ref.stats.mapper_writes != n.stats.mapper_writes) {
            fprintf(stderr, "split $FFCB entry mismatch iter=%u\n", iter);
            return 1;
        }
        /* Now simulate callee RTS returning to $FFDF and verify $FFDF epilogue (25c, 6 insns). */
        c->s = (uint8_t)(c->s + 2u);
        c->pc = 0xFFDF;
        c->budget = 100 * CPU_CYCLE_UNITS;
        ref = n;
        ref.cpu.ctx = &ref;
        ref.ppu.cpu = &ref.cpu;
        if (!c->pc_hook_map[0xFFDF] || !c->pc_hook(&n, c)) {
            fprintf(stderr, "split $FFDF unexpected fallback iter=%u\n", iter);
            return 1;
        }
        for (unsigned k = 0; k < 6u; ++k)
            cpu_step(&ref.cpu);
        if (memcmp(&ref.cpu, c, offsetof(Cpu, ctx)) || memcmp(ref.ram, n.ram, sizeof n.ram) ||
            ref.prg_bank != n.prg_bank || ref.ppu.nt_page != n.ppu.nt_page ||
            ref.stats.mapper_writes != n.stats.mapper_writes) {
            fprintf(stderr, "split $FFDF return mismatch iter=%u\n", iter);
            return 1;
        }
        (*calls_out) += 2;
    }
    /* Negative deferral guards for $FFCB/$FFDF: ram[0x14] != 0x80, bank_index >= 0x18, insufficient budget. */
    nes_power(&n, PPU_MODEL_OLD);
    m15_attach(&n);
    n.prg_bank = 0;
    n.cpu.pc = 0xFFCB;
    n.cpu.x = 0x1B;
    n.cpu.y = 2;
    n.cpu.budget = 300 * CPU_CYCLE_UNITS;
    n.cpu.irq = 0;
    n.ram[0x14] = 0x81u;
    if (n.cpu.pc_hook(&n, &n.cpu)) return 1;
    n.ram[0x14] = 0x80u;
    n.cpu.y = 0x18u;
    if (n.cpu.pc_hook(&n, &n.cpu)) return 1;
    n.cpu.y = 2;
    n.cpu.budget = 30 * CPU_CYCLE_UNITS;
    if (n.cpu.pc_hook(&n, &n.cpu)) return 1;
    n.cpu.pc = 0xFFDF;
    n.cpu.budget = 20 * CPU_CYCLE_UNITS;
    n.ram[0x34] = 0;
    if (n.cpu.pc_hook(&n, &n.cpu)) return 1;
    return 0;
}

/* Codex P1-1 regression: VBlank PPUCTRL ($2000) write inside an MMIO continuation ($9616)
 * raises CPU_INT_NMI2 and MUST yield at $961B so poll_interrupts promotes NMI2 -> NMI,
 * executes LDX #$30 ($961B..$961D), and vectors to NMI ($FDE0) before LDY #$03 / JSR $FFCB
 * (sampling PC=$FE05 at the end of the 120-dot run). */
static int mmio_nmi_tests(int *calls_out)
{
    for (int model = 0; model < 2; ++model) {
        for (int apu = 0; apu < 2; ++apu) {
            for (int mode = 0; mode < 3; ++mode) {
                int vb = (mode != 1), enabled = (mode == 2);
                nes_init(&n, &rom);
                nes_power(&n, model ? PPU_MODEL_NEW : PPU_MODEL_OLD);
                if (apu)
                    nes_enable_apu(&n, 48000);
                n.cpu.irq = 0;
                n.cpu.pc = 0x9616u;
                n.cpu.s = 0xF0u;
                n.cpu.budget = 0;
                n.cpu.cycles = 0;
                n.ppu.dead_frames = 0;
                n.ppu.ctrl = enabled ? 0x80u : 0x00u;
                n.ppu.status = vb ? 0x80u : 0x00u;
                n.prg_bank = 0;
                ref = n;
                ref.cpu.ctx = &ref;
                ref.ppu.cpu = &ref.cpu;
                if (apu)
                    nes_enable_apu(&ref, 48000);
                m15_attach(&n);
                cpu_run(&n.cpu, 120);
                cpu_run(&ref.cpu, 120);
                if (n.cpu.pc != ref.cpu.pc || n.cpu.s != ref.cpu.s || n.cpu.a != ref.cpu.a ||
                    n.cpu.x != ref.cpu.x || n.cpu.y != ref.cpu.y || n.cpu.p != ref.cpu.p ||
                    n.cpu.p_before != ref.cpu.p_before || n.cpu.bus != ref.cpu.bus ||
                    n.cpu.last_op != ref.cpu.last_op || n.cpu.irq != ref.cpu.irq ||
                    n.cpu.cycles != ref.cpu.cycles || n.cpu.instructions != ref.cpu.instructions ||
                    memcmp(n.ram, ref.ram, sizeof n.ram)) {
                    fprintf(stderr, "MMIO_NMI m=%d apu=%d mode=%d pc %04X/%04X sp %02X/%02X irq %u/%u cyc %llu/%llu\n",
                            model, apu, mode, n.cpu.pc, ref.cpu.pc, n.cpu.s, ref.cpu.s,
                            n.cpu.irq, ref.cpu.irq, (unsigned long long)n.cpu.cycles,
                            (unsigned long long)ref.cpu.cycles);
                    return 1;
                }
                ++*calls_out;
            }
        }
    }
    return 0;
}

/* Codex P1-2 regression: PPU_MODEL_OLD must NEVER extend variable-length inline routines across
 * scanline boundaries (preventing FIX_PIXEL / sprite-0 lookahead landing bugs at dots 265..271),
 * and m15_plan() on whole-routine contracts must reject landings inside dots 260..275. */
static int old_ppu_fix_pixel_tests(int *calls_out)
{
    const M15RoutInfo *ri_leaf = NULL;
    for (int k = 0; k < m15_rout_count; ++k) {
        if (m15_routs[k].bank == 0 && m15_routs[k].start == 0x83EBu) {
            ri_leaf = &m15_routs[k];
            break;
        }
    }
    if (!ri_leaf)
        return 1;
    /* 1. Inline routine (b1:$F569, max_step_cyc > 1) on old PPU scanline 12 with 1-dot budget MUST defer. */
    nes_init(&n, &rom);
    nes_power(&n, PPU_MODEL_OLD);
    m15_attach(&n);
    n.prg_bank = 1;
    n.cpu.pc = 0xF569u;
    n.cpu.s = 0xF0u;
    n.cpu.x = 0;
    n.cpu.y = 1;
    n.cpu.irq = 0;
    n.cpu.budget = 16;
    n.ppu.scanline = 12;
    n.ppu.dead_frames = 0;
    if (n.cpu.pc_hook(&n, &n.cpu)) {
        fprintf(stderr, "FIX_PIXEL: old-PPU inline routine crossed scanline boundary with budget=16\n");
        return 1;
    }
    ++*calls_out;
    /* 2. Whole-routine m15_plan() must reject old-PPU future landings in dots 260..275 and admit 250 / 280. */
    nes_init(&n, &rom);
    nes_power(&n, PPU_MODEL_OLD);
    n.prg_bank = 0;
    n.cpu.pc = 0x83EBu;
    n.cpu.cycles = 1000;
    n.cpu.budget = 16;
    n.cpu.irq = 0;
    n.ppu.scanline = 12;
    n.ppu.dead_frames = 0;
    n.ram[0x0080] = 0; /* 14-cycle path for b0:$83EB */
    for (int dot = 250; dot <= 285; ++dot) {
        M15Path path;
        int want = (dot < 260 || dot >= 276);
        int got;
        n.ppu.line_start = (int64_t)(1000 + 14) * CPU_CYCLE_UNITS - (int64_t)dot * 16;
        got = m15_plan(&n, ri_leaf, &path);
        if (got != want) {
            fprintf(stderr, "FIX_PIXEL: m15_plan dot=%d got=%d want=%d\n", dot, got, want);
            return 1;
        }
        ++*calls_out;
    }
    return 0;
}

/* Wave 1 adversarial checks: JMP (ind), RTI raw-P + immediate IRQ polling, PHP/PLP raw bits,
 * and STA (zp,X) zero-page wrap + MMIO deferral. */
static int wave1_opcode_tests(int *calls_out)
{
    /* 1. RTI (b0:$FDDF and b1:$FFAE) with raw P (including B/U/I/D combinations) & stack wrap. */
    static const struct { uint8_t bank; uint16_t pc; } rti_cases[] = {
        { 0, 0xFDDFu }, { 1, 0xFFAEu }, { 6, 0xFFAEu }
    };
    for (unsigned ci = 0; ci < sizeof rti_cases / sizeof rti_cases[0]; ++ci) {
        for (unsigned iter = 0; iter < 64; ++iter) {
            nes_init(&n, &rom);
            nes_power(&n, PPU_MODEL_OLD);
            m15_attach(&n);
            for (unsigned j = 0; j < sizeof n.ram; ++j)
                n.ram[j] = next_byte();
            n.prg_bank = rti_cases[ci].bank;
            n.cpu.pc = rti_cases[ci].pc;
            n.cpu.s = (uint8_t)(0xFCu + (iter & 7u)); /* exercises stack wrap $FF -> $00 */
            n.cpu.p = (uint8_t)(iter * 37u);
            n.cpu.a = next_byte();
            n.cpu.x = next_byte();
            n.cpu.y = next_byte();
            n.cpu.irq = 0;
            n.cpu.budget = 200 * CPU_CYCLE_UNITS;
            ref = n;
            ref.cpu.ctx = &ref;
            ref.ppu.cpu = &ref.cpu;
            if (!n.cpu.pc_hook_map[n.cpu.pc] || !n.cpu.pc_hook(&n, &n.cpu)) {
                fprintf(stderr, "WAVE1 RTI fallback b%u:%04X iter=%u\n",
                        rti_cases[ci].bank, rti_cases[ci].pc, iter);
                return 1;
            }
            for (uint64_t k = 0; k < n.cpu.instructions; ++k)
                cpu_step(&ref.cpu);
            if (memcmp(&ref.cpu, &n.cpu, offsetof(Cpu, ctx)) || memcmp(ref.ram, n.ram, sizeof n.ram)) {
                fprintf(stderr, "WAVE1 RTI mismatch b%u:%04X iter=%u pc %04X/%04X p %02X/%02X pb %02X/%02X\n",
                        rti_cases[ci].bank, rti_cases[ci].pc, iter,
                        n.cpu.pc, ref.cpu.pc, n.cpu.p, ref.cpu.p, n.cpu.p_before, ref.cpu.p_before);
                return 1;
            }
            ++*calls_out;
        }
    }
    /* 2. JMP ($0013) at b0:$8000 (bank_entry_dispatch) and b0:$8774 (dispatch_entity_type_handler). */
    static const struct { uint8_t bank; uint16_t pc; } jmp_cases[] = {
        { 0, 0x8000u }, { 3, 0x8000u }, { 0, 0x8774u }, { 3, 0x89A6u }
    };
    for (unsigned ci = 0; ci < sizeof jmp_cases / sizeof jmp_cases[0]; ++ci) {
        for (unsigned iter = 0; iter < 64; ++iter) {
            nes_init(&n, &rom);
            nes_power(&n, PPU_MODEL_OLD);
            m15_attach(&n);
            for (unsigned j = 0; j < sizeof n.ram; ++j)
                n.ram[j] = next_byte();
            n.prg_bank = jmp_cases[ci].bank;
            n.cpu.pc = jmp_cases[ci].pc;
            n.cpu.irq = 0;
            n.cpu.budget = 200 * CPU_CYCLE_UNITS;
            ref = n;
            ref.cpu.ctx = &ref;
            ref.ppu.cpu = &ref.cpu;
            if (!n.cpu.pc_hook_map[n.cpu.pc] || !n.cpu.pc_hook(&n, &n.cpu)) {
                fprintf(stderr, "WAVE1 JMP(ind) fallback b%u:%04X iter=%u\n",
                        jmp_cases[ci].bank, jmp_cases[ci].pc, iter);
                return 1;
            }
            for (uint64_t k = 0; k < n.cpu.instructions; ++k)
                cpu_step(&ref.cpu);
            if (memcmp(&ref.cpu, &n.cpu, offsetof(Cpu, ctx)) || memcmp(ref.ram, n.ram, sizeof n.ram)) {
                fprintf(stderr, "WAVE1 JMP(ind) mismatch b%u:%04X iter=%u pc %04X/%04X bus %02X/%02X\n",
                        jmp_cases[ci].bank, jmp_cases[ci].pc, iter,
                        n.cpu.pc, ref.cpu.pc, n.cpu.bus, ref.cpu.bus);
                return 1;
            }
            ++*calls_out;
        }
    }
    /* 3. STA (zp,X) continuation b3:$B56D (LDX #$00; STA ($26,X)): exercise valid RAM and MMIO
     *    deferral when effective address >= $2000; assert both positive and defer paths actually ran. */
    {
        int izx_ran = 0, izx_def = 0;
        for (unsigned iter = 0; iter < 64; ++iter) {
            nes_init(&n, &rom);
            nes_power(&n, PPU_MODEL_OLD);
            m15_attach(&n);
            for (unsigned j = 0; j < sizeof n.ram; ++j)
                n.ram[j] = next_byte();
            n.prg_bank = 3;
            n.cpu.pc = 0xB56Du;
            n.cpu.s = 0xE0u;
            n.cpu.x = next_byte();
            n.cpu.y = next_byte();
            n.cpu.a = next_byte();
            n.cpu.p = next_byte();
            n.cpu.irq = 0;
            n.cpu.budget = 14 * CPU_CYCLE_UNITS; /* covers LDX #$00 + STA ($26,X) + yield cleanly */
            /* Odd iters point ($26/$27) to MMIO ($2007) -> must yield/defer before write;
             * even iters point to RAM ($0000..$07FF) -> must execute STA ($26,X) natively. */
            n.ram[0x26] = (iter & 1u) ? 0x07u : (uint8_t)(iter * 7u);
            n.ram[0x27] = (iter & 1u) ? 0x20u : (uint8_t)(iter & 7u);
            ref = n;
            ref.cpu.ctx = &ref;
            ref.ppu.cpu = &ref.cpu;
            if (!n.cpu.pc_hook_map[n.cpu.pc] || !n.cpu.pc_hook(&n, &n.cpu)) {
                fprintf(stderr, "WAVE1 STA(zp,X) unexpected defer at b3:B56D iter=%u\n", iter);
                return 1;
            }
            for (uint64_t k = 0; k < n.cpu.instructions; ++k)
                cpu_step(&ref.cpu);
            if (memcmp(&ref.cpu, &n.cpu, offsetof(Cpu, ctx)) || memcmp(ref.ram, n.ram, sizeof n.ram)) {
                fprintf(stderr, "WAVE1 STA(zp,X) mismatch b3:B56D iter=%u pc %04X/%04X\n",
                        iter, n.cpu.pc, ref.cpu.pc);
                return 1;
            }
            if (iter & 1u) {
                if (n.cpu.pc != 0xB56Fu) {
                    fprintf(stderr, "WAVE1 STA(zp,X) did not yield at $B56F for MMIO iter=%u (pc=%04X)\n",
                            iter, n.cpu.pc);
                    return 1;
                }
                izx_def++;
            } else {
                if (n.cpu.pc <= 0xB56Fu) {
                    fprintf(stderr, "WAVE1 STA(zp,X) did not execute past $B56F for RAM iter=%u (pc=%04X)\n",
                            iter, n.cpu.pc);
                    return 1;
                }
                izx_ran++;
            }
            ++*calls_out;
        }
        if (izx_ran != 32 || izx_def != 32) {
            fprintf(stderr, "WAVE1 STA(zp,X) count check failed (ran=%d def=%d)\n", izx_ran, izx_def);
            return 1;
        }
    }
    return 0;
}

/* Wave 2 adversarial checks: single-slice mapper_write (direct & indexed, bank switch,
 * same-bank mirroring flip continuation, and $FFxx+Y wraparound into RAM) on both PPU models. */
static int wave2_mapper_tests(int *calls_out)
{
    static const struct { uint8_t bank; uint16_t pc; } map_cases[] = {
        { 0, 0xFF6Eu }, { 0, 0xFF78u }, { 0, 0xFF98u }, { 1, 0xFF98u },
        { 2, 0xFF80u }, { 3, 0xFF78u }, { 6, 0x9059u }, { 6, 0xF995u }
    };
    for (int model = 0; model < 2; ++model) {
        for (unsigned ci = 0; ci < sizeof map_cases / sizeof map_cases[0]; ++ci) {
            for (unsigned iter = 0; iter < 32; ++iter) {
                nes_init(&n, &rom);
                nes_power(&n, model ? PPU_MODEL_NEW : PPU_MODEL_OLD);
                m15_attach(&n);
                for (unsigned j = 0; j < sizeof n.ram; ++j)
                    n.ram[j] = next_byte();
                n.prg_bank = map_cases[ci].bank;
                n.cpu.pc = map_cases[ci].pc;
                n.cpu.s = (uint8_t)(0x80u + iter);
                n.cpu.a = (uint8_t)(iter & 0x1Fu);
                n.cpu.x = next_byte();
                /* Test valid bank indices (0..$17) AND wraparound Y ($4D..$60) for STA $FFB3,Y! */
                n.cpu.y = (iter & 3u) == 3u ? (uint8_t)(0x4Du + (iter & 0x1Fu)) : (uint8_t)(iter % 0x18u);
                n.cpu.p = next_byte();
                n.cpu.irq = 0;
                n.cpu.budget = 250 * CPU_CYCLE_UNITS;
                n.ppu.dead_frames = 0;
                n.ppu.scanline = 40;
                n.ppu.sl = 40;
                ref = n;
                ref.cpu.ctx = &ref;
                ref.ppu.cpu = &ref.cpu;
                if (!n.cpu.pc_hook_map[n.cpu.pc] || !n.cpu.pc_hook(&n, &n.cpu)) {
                    fprintf(stderr, "WAVE2 MAP fallback m=%d b%u:%04X iter=%u\n",
                            model, map_cases[ci].bank, map_cases[ci].pc, iter);
                    return 1;
                }
                for (uint64_t k = 0; k < n.cpu.instructions; ++k)
                    cpu_step(&ref.cpu);
                if (memcmp(&ref.cpu, &n.cpu, offsetof(Cpu, ctx)) ||
                    memcmp(ref.ram, n.ram, sizeof n.ram) ||
                    ref.prg_bank != n.prg_bank ||
                    ref.ppu.nt_page != n.ppu.nt_page ||
                    ref.stats.mapper_writes != n.stats.mapper_writes ||
                    ref.stats.bus_conflicts != n.stats.bus_conflicts) {
                    fprintf(stderr, "WAVE2 MAP mismatch m=%d b%u:%04X iter=%u bank %d/%d nt %d/%d pc %04X/%04X\n",
                            model, map_cases[ci].bank, map_cases[ci].pc, iter,
                            n.prg_bank, ref.prg_bank, n.ppu.nt_page, ref.ppu.nt_page,
                            n.cpu.pc, ref.cpu.pc);
                    return 1;
                }
                ++*calls_out;
            }
        }
    }
    return 0;
}

/* Wave 3 adversarial checks: $4014 OAM DMA, $2002 PPUSTATUS polling, $2007 PPUDATA reads,
 * b7:$801B $7FDD,X ROM-crossing copy, and $0782-$07FF self-modifying RAM CHR streamer
 * (positive full-stream parity + corrupted-opcode / MMIO-addr / mod-watch negative controls). */
static int wave3_mmio_and_ram_streamer_tests(int *calls_out)
{
    /* 1. Direct $4014 OAM DMA continuation PCs (b0:$FDF0, b0:$FE0F, b4:$C5FA) across RAM pages
     *    ($00..$07) AND open-bus pages ($41, $50, $7F) with stale incoming cpu.bus, both PPUs & APU on/off. */
    {
        static const struct { uint8_t bank; uint16_t pc; } dma_sites[] = {
            { 0, 0xFDF0u }, { 0, 0xFE0Fu }, { 4, 0xC5FAu }
        };
        static const uint8_t dma_pages[] = { 0x00u, 0x02u, 0x07u, 0x41u, 0x50u, 0x7Fu };
        int dma_ran = 0;
        for (int model = 0; model < 2; ++model) {
            for (int apu = 0; apu < 2; ++apu) {
                for (unsigned si = 0; si < sizeof dma_sites / sizeof dma_sites[0]; ++si) {
                    for (unsigned pi = 0; pi < sizeof dma_pages / sizeof dma_pages[0]; ++pi) {
                        nes_init(&n, &rom);
                        nes_power(&n, model ? PPU_MODEL_NEW : PPU_MODEL_OLD);
                        if (apu)
                            nes_enable_apu(&n, 48000);
                        for (unsigned j = 0; j < sizeof n.ram; ++j)
                            n.ram[j] = next_byte();
                        n.prg_bank = dma_sites[si].bank;
                        n.cpu.pc = dma_sites[si].pc;
                        n.cpu.s = 0xE0u;
                        n.cpu.a = dma_pages[pi];
                        n.cpu.x = next_byte();
                        n.cpu.y = dma_pages[pi];
                        n.cpu.p = next_byte();
                        n.cpu.bus = 0xABu; /* stale incoming bus must become $40 before STA/STY $4014 */
                        n.cpu.irq = 0;
                        n.cpu.cycles = 100 + pi;
                        n.cpu.budget = 600 * CPU_CYCLE_UNITS;
                        n.ppu.dead_frames = 0;
                        ref = n;
                        ref.cpu.ctx = &ref;
                        ref.ppu.cpu = &ref.cpu;
                        if (apu) {
                            nes_enable_apu(&ref, 48000);
                            ref.apu = n.apu;
                            ref.apu.host.ctx = &ref;
                        }
                        m15_attach(&n);
                        if (!n.cpu.pc_hook_map[n.cpu.pc] || !n.cpu.pc_hook(&n, &n.cpu)) {
                            fprintf(stderr, "WAVE3 OAM DMA fallback m=%d apu=%d b%u:%04X page=%02X\n",
                                    model, apu, dma_sites[si].bank, dma_sites[si].pc, dma_pages[pi]);
                            return 1;
                        }
                        for (uint64_t k = 0; k < n.cpu.instructions; ++k)
                            cpu_step(&ref.cpu);
                        if (memcmp(&ref.cpu, &n.cpu, offsetof(Cpu, ctx)) ||
                            memcmp(ref.ppu.oam, n.ppu.oam, sizeof n.ppu.oam) ||
                            ref.ppu.oam_addr != n.ppu.oam_addr) {
                            fprintf(stderr, "WAVE3 OAM DMA mismatch m=%d apu=%d b%u:%04X page=%02X oam0=%02X/%02X\n",
                                    model, apu, dma_sites[si].bank, dma_sites[si].pc, dma_pages[pi],
                                    n.ppu.oam[0], ref.ppu.oam[0]);
                            return 1;
                        }
                        dma_ran++;
                        ++*calls_out;
                    }
                }
            }
        }
        if (dma_ran != 72) {
            fprintf(stderr, "WAVE3 OAM DMA expected 72 direct executions, got %d\n", dma_ran);
            return 1;
        }
    }
    /* 2. b7:$801B ($7FDD,X copy into $0782..$07FF) + full $0782 RAM CHR streamer execution
     * across varying slice sizes (small slices force per-pair continuations!). */
    for (int model = 0; model < 2; ++model) {
        for (unsigned iter = 0; iter < 16; ++iter) {
            nes_init(&n, &rom);
            nes_power(&n, model ? PPU_MODEL_NEW : PPU_MODEL_OLD);
            for (unsigned j = 0; j < sizeof n.ram; ++j)
                n.ram[j] = next_byte();
            /* Install $0782..$07FF via b7:$801B natively and compare against interpreter! */
            n.prg_bank = 7;
            n.cpu.pc = 0x801Bu;
            n.cpu.s = 0xE0u;
            n.ram[0x100u | 0xE1u] = 0xFFu;
            n.ram[0x100u | 0xE2u] = 0x8Fu;
            n.cpu.irq = 0;
            n.cpu.budget = 2500 * CPU_CYCLE_UNITS;
            ref = n;
            ref.cpu.ctx = &ref;
            ref.ppu.cpu = &ref.cpu;
            m15_attach(&n);
            if (!n.cpu.pc_hook_map[0x801Bu] || !n.cpu.pc_hook(&n, &n.cpu)) {
                fprintf(stderr, "WAVE3 b7:$801B fallback m=%d iter=%u\n", model, iter);
                return 1;
            }
            for (uint64_t k = 0; k < n.cpu.instructions; ++k)
                cpu_step(&ref.cpu);
            if (memcmp(&ref.cpu, &n.cpu, offsetof(Cpu, ctx)) || memcmp(ref.ram, n.ram, sizeof n.ram)) {
                fprintf(stderr, "WAVE3 b7:$801B mismatch m=%d iter=%u\n", model, iter);
                return 1;
            }
            ++*calls_out;

            /* Patch the 16 LDY abs,X addresses with live Bank 2 ROM addresses and run $0782 to RTS! */
            for (unsigned k = 0; k < 16u; ++k) {
                uint16_t addr = (uint16_t)(0x8100u + ((iter * 131u + k * 257u) & 0x7DF0u));
                n.ram[0x0796u + k * 6u] = (uint8_t)(addr & 0xFFu);
                n.ram[0x0797u + k * 6u] = (uint8_t)(addr >> 8);
            }
            n.ram[0xA2] = (uint8_t)(iter & 0x1Fu); /* CHR destination hi ($0000..$1FFF) */
            n.ram[0xA3] = 0x00u;
            n.prg_bank = 0;
            n.cpu.pc = 0x0782u;
            n.cpu.s = 0xE0u;
            n.ram[0x100u | 0xE1u] = 0x1Cu;
            n.ram[0x100u | 0xE2u] = 0x81u;
            n.cpu.irq = 0;
            n.cpu.cycles = 0;
            n.cpu.instructions = 0;
            n.cpu.budget = 0;
            n.ppu.mask = 0; /* VBlank/forced-blank CHR upload */
            n.ppu.dead_frames = 0;
            n.ppu.sl = 260; /* stay strictly single-slice at VBlank end so return PC doesn't batch past slice */
            n.ppu.dot = 340;
            ref = n;
            ref.cpu.ctx = &ref;
            ref.ppu.cpu = &ref.cpu;
            ref.cpu.pc_hook = NULL;
            ref.cpu.pc_hook_map = NULL;
            /* Run in tight slices (60 dots = 20 CPU cycles -> forces per-pair continuations!) */
            int dots = (iter & 1u) ? 60 : 9000;
            unsigned guard = 0;
            while (n.cpu.s != 0xE2u && guard++ < 500u) {
                cpu_run(&n.cpu, dots);
                cpu_run(&ref.cpu, dots);
                if (memcmp(&ref.cpu, &n.cpu, offsetof(Cpu, ctx)) ||
                    memcmp(ref.ram, n.ram, sizeof n.ram) ||
                    memcmp(ref.ppu.chr, n.ppu.chr, sizeof n.ppu.chr) ||
                    ref.prg_bank != n.prg_bank || ref.ppu.nt_page != n.ppu.nt_page ||
                    ref.ppu.v != n.ppu.v || ref.ppu.toggle != n.ppu.toggle) {
                    fprintf(stderr, "WAVE3 $0782 mismatch m=%d iter=%u step=%u pc %04X/%04X cyc %llu/%llu\n",
                            model, iter, guard, n.cpu.pc, ref.cpu.pc,
                            (unsigned long long)n.cpu.cycles, (unsigned long long)ref.cpu.cycles);
                    return 1;
                }
            }
            if (n.cpu.s != 0xE2u) {
                fprintf(stderr, "WAVE3 $0782 did not reach RTS (pc=%04X s=%02X)\n", n.cpu.pc, n.cpu.s);
                return 1;
            }
            ++*calls_out;
        }
    }
    /* 3. Negative controls for $0782 RAM streamer: corrupted opcode, MMIO target, mod watch. */
    nes_init(&n, &rom);
    nes_power(&n, PPU_MODEL_OLD);
    m15_attach(&n);
    n.prg_bank = 7;
    n.cpu.pc = 0x801Bu;
    n.cpu.budget = 2500 * CPU_CYCLE_UNITS;
    n.cpu.irq = 0;
    if (!n.cpu.pc_hook(&n, &n.cpu)) return 1;
    n.cpu.pc = 0x0782u;
    n.cpu.budget = 500 * CPU_CYCLE_UNITS;
    n.ram[0x0782] = 0xEAu; /* corrupt opcode -> MUST defer */
    if (n.cpu.pc_hook(&n, &n.cpu)) return 1;
    n.ram[0x0782] = 0xA9u;
    n.ram[0x0797] = 0x20u; /* MMIO target $20xx -> MUST defer */
    if (n.cpu.pc_hook(&n, &n.cpu)) return 1;
    n.ram[0x0797] = 0x80u;
    watch[0x0795] = 1;
    m15_set_mod_watch(watch);
    if (n.cpu.pc_hook(&n, &n.cpu)) return 1;
    m15_set_mod_watch(NULL);
    watch[0x0795] = 0;
    /* 4. PPU_MODEL_NEW visible-line guards on ALL $0782..$07FF entry/continuation PCs:
     *    - Active rendering (mask=0x18, sl=120, dot=100): every PC including $07F5 and $07FA MUST defer.
     *    - Forced blank (mask=0x00, sl=10, dot=1): 1-dot slice MUST NOT multi-scanline batch $0787 or $07F5. */
    {
        static const uint16_t spcs[] = { 0x0782u, 0x0787u, 0x0795u, 0x07F5u, 0x07FAu, 0x07FFu };
        for (unsigned pi = 0; pi < sizeof spcs / sizeof spcs[0]; ++pi) {
            nes_init(&n, &rom);
            nes_power(&n, PPU_MODEL_NEW);
            m15_attach(&n);
            n.prg_bank = 7; n.cpu.pc = 0x801Bu; n.cpu.s = 0xE0u; n.cpu.irq = 0;
            n.cpu.budget = 2500 * CPU_CYCLE_UNITS;
            if (!n.cpu.pc_hook(&n, &n.cpu)) return 1;
            for (unsigned k = 0; k < 16u; ++k) {
                n.ram[0x0796u + k * 6u] = (uint8_t)(k * 8u);
                n.ram[0x0797u + k * 6u] = 0x80u;
            }
            n.ppu.dead_frames = 0; n.ppu.sl = 120; n.ppu.dot = 100; n.ppu.mask = 0x18u; n.ppu.v = 0;
            n.cpu.pc = spcs[pi]; n.cpu.a = 0; n.cpu.p = 0; n.cpu.cycles = 0; n.cpu.instructions = 0;
            n.cpu.budget = 0;
            ref = n; ref.cpu.ctx = &ref; ref.ppu.cpu = &ref.cpu;
            ref.cpu.pc_hook = NULL; ref.cpu.pc_hook_map = NULL;
            cpu_run(&n.cpu, 1);
            cpu_run(&ref.cpu, 1);
            if (n.cpu.pc != ref.cpu.pc || n.cpu.cycles != ref.cpu.cycles ||
                n.ppu.v != ref.ppu.v || n.ppu.nt_page != ref.ppu.nt_page) {
                fprintf(stderr, "WAVE3 $0782 active-render mismatch pc=%04X got %04X/%llu want %04X/%llu\n",
                        spcs[pi], n.cpu.pc, (unsigned long long)n.cpu.cycles,
                        ref.cpu.pc, (unsigned long long)ref.cpu.cycles);
                return 1;
            }
            ++*calls_out;
        }
        /* Forced blank (mask=0x00, sl=10, dot=1): 1-dot slice at $0787 (writing $3F00) and $07F5 */
        static const uint16_t fb_pcs[] = { 0x0787u, 0x07F5u };
        for (unsigned pi = 0; pi < 2u; ++pi) {
            nes_init(&n, &rom);
            nes_power(&n, PPU_MODEL_NEW);
            m15_attach(&n);
            n.prg_bank = 7; n.cpu.pc = 0x801Bu; n.cpu.s = 0xE0u; n.cpu.irq = 0;
            n.cpu.budget = 2500 * CPU_CYCLE_UNITS;
            if (!n.cpu.pc_hook(&n, &n.cpu)) return 1;
            for (unsigned k = 0; k < 16u; ++k) {
                n.ram[0x0796u + k * 6u] = (uint8_t)(k * 8u);
                n.ram[0x0797u + k * 6u] = 0x80u;
            }
            n.ram[n.ram[0x0788]] = 0x3Fu;
            n.ram[n.ram[0x078D]] = 0x00u;
            n.ppu.dead_frames = 0; n.ppu.sl = 10; n.ppu.dot = 1; n.ppu.mask = 0x00u; n.ppu.pal[0] = 0x0Fu;
            n.cpu.pc = fb_pcs[pi]; n.cpu.a = 0; n.cpu.p = 0; n.cpu.cycles = 0; n.cpu.instructions = 0;
            n.cpu.budget = 0;
            ref = n; ref.cpu.ctx = &ref; ref.ppu.cpu = &ref.cpu;
            ref.cpu.pc_hook = NULL; ref.cpu.pc_hook_map = NULL;
            cpu_run(&n.cpu, 1);
            cpu_run(&ref.cpu, 1);
            if (n.cpu.pc != ref.cpu.pc || n.cpu.cycles != ref.cpu.cycles || n.ppu.pal[0] != ref.ppu.pal[0]) {
                fprintf(stderr, "WAVE3 $0782 forced-blank mismatch pc=%04X got %04X/%llu want %04X/%llu\n",
                        fb_pcs[pi], n.cpu.pc, (unsigned long long)n.cpu.cycles,
                        ref.cpu.pc, (unsigned long long)ref.cpu.cycles);
                return 1;
            }
            ++*calls_out;
        }
    }
    return 0;
}

/* Wave 4 adversarial checks: PPU_MODEL_NEW VBlank deadline boundaries (sl=241 dot=20 vs 21,
 * sl=260 dot=335..340 & dot=0 wraparound), visible-line per-PPU-op sync yields (b3:$89A9 $2002),
 * and PPU_MODEL_OLD strict single-slice checkpoint yields (never crossing scanlines). */
static int wave4_checkpoint_and_sync_tests(int *calls_out)
{
    /* 1. VBlank & visible-line deadline boundaries on PPU_MODEL_NEW (incl. dot==0 wrap at final dot):
     *    - sl=241 dot=20 (BEFORE NMI check at dot 20 end): MUST NOT extend across VBlank!
     *    - sl=241 dot=21 & dot=0 (341st dot, AFTER NMI check): safely extends across VBlank!
     *    - sl=260 dot=338..340 & dot=0 (341st dot, right before status=0 clear): MUST NOT extend!
     *    - sl=239 dot=0 (341st dot of last visible line): MUST NOT extend! */
    static const struct { int sl, dot, want_hit; } vb_cases[] = {
        { 241, 19, 0 }, { 241, 20, 0 }, { 241, 21, 1 }, { 241, 0, 1 },
        { 242, 0, 1 }, { 260, 250, 1 }, { 260, 338, 0 }, { 260, 340, 0 }, { 260, 0, 0 },
        { 239, 0, 0 }, { 0, 100, 0 }, { 240, 100, 0 }
    };
    for (unsigned i = 0; i < sizeof vb_cases / sizeof vb_cases[0]; ++i) {
        nes_init(&n, &rom);
        nes_power(&n, PPU_MODEL_NEW);
        m15_attach(&n);
        n.prg_bank = 1;
        n.cpu.pc = 0xF569u; /* inline routine with max_step_cyc <= 24 */
        n.cpu.s = 0xE0u;
        n.cpu.x = 0;
        n.cpu.y = 1;
        n.cpu.irq = 0;
        n.cpu.budget = 16; /* 1 dot */
        n.ppu.dead_frames = 0;
        n.ppu.sl = vb_cases[i].sl;
        n.ppu.dot = vb_cases[i].dot;
        int got = n.cpu.pc_hook(&n, &n.cpu);
        if (got != vb_cases[i].want_hit) {
            fprintf(stderr, "WAVE4 VB boundary sl=%d dot=%d got=%d want=%d\n",
                    vb_cases[i].sl, vb_cases[i].dot, got, vb_cases[i].want_hit);
            return 1;
        }
        ++*calls_out;
    }
    /* 1b. Carbon [P1-1] exact sl=260 final-dot wrap (dot 340->0, status=0 clear, then 180 dots sl=0): */
    {
        nes_init(&n, &rom);
        nes_power(&n, PPU_MODEL_NEW);
        n.ppu.dead_frames = 0;
        n.ppu.sl = 260;
        n.ppu.dot = 340;
        n.ppu.status = 0xC0u;
        n.prg_bank = 3;
        n.cpu.pc = 0x89A9u;
        n.cpu.s = 0xE0u;
        n.ram[0x100u | 0xE1u] = 0x00u;
        n.ram[0x100u | 0xE2u] = 0x90u;
        n.ram[0x03B3] = 8u;
        n.ram[0x03B2] = 0u;
        n.ram[0x03B1] = 0x80u;
        n.cpu.irq = 0;
        n.cpu.budget = 0;
        ref = n;
        ref.cpu.ctx = &ref;
        ref.ppu.cpu = &ref.cpu;
        m15_attach(&n);
        n.ppu.dot = (n.ppu.dot + 1) % 341;
        ref.ppu.dot = (ref.ppu.dot + 1) % 341;
        cpu_run(&n.cpu, 1);
        cpu_run(&ref.cpu, 1);
        n.ppu.sl = 0; n.ppu.status = 0;
        ref.ppu.sl = 0; ref.ppu.status = 0;
        for (int d = 0; d < 180; ++d) {
            n.ppu.dot = (n.ppu.dot + 1) % 341;
            ref.ppu.dot = (ref.ppu.dot + 1) % 341;
            cpu_run(&n.cpu, 1);
            cpu_run(&ref.cpu, 1);
        }
        if (memcmp(&ref.cpu, &n.cpu, offsetof(Cpu, ctx)) ||
            memcmp(ref.ram, n.ram, sizeof n.ram) ||
            ref.ppu.status != n.ppu.status) {
            fprintf(stderr, "WAVE4 sl=260 dot=0 wrap mismatch pc %04X/%04X cyc %llu/%llu\n",
                    n.cpu.pc, ref.cpu.pc, (unsigned long long)n.cpu.cycles,
                    (unsigned long long)ref.cpu.cycles);
            return 1;
        }
        ++*calls_out;
    }
    /* 2. PPU_MODEL_NEW visible-line per-PPU-op sync: run b3:$89A9 with pcm_irq_timer==0
     *    (hits STA $4011 + DEX/BNE loop + AND $2002!) dot-by-dot via cpu_run(1). */
    for (unsigned delay = 1; delay <= 8; ++delay) {
        nes_init(&n, &rom);
        nes_power(&n, PPU_MODEL_NEW);
        nes_enable_apu(&n, 48000);
        n.prg_bank = 3;
        n.cpu.pc = 0x89A9u;
        n.cpu.s = 0xE0u;
        n.ram[0x100u | 0xE1u] = 0x00u;
        n.ram[0x100u | 0xE2u] = 0x90u;
        n.cpu.a = (uint8_t)(delay * 29u);
        n.cpu.irq = 0;
        n.cpu.budget = 0;
        n.ram[0x03B3] = (uint8_t)delay; /* pcm_sample_delay */
        n.ram[0x03B2] = 0;              /* pcm_irq_timer == 0 -> forces AND $2002 path! */
        n.ram[0x03B1] = 0x80u;          /* pcm_vblank_flag */
        n.ppu.dead_frames = 0;
        n.ppu.sl = 50;
        n.ppu.dot = 10;
        n.ppu.status = (delay & 1u) ? 0x80u : 0x00u;
        ref = n;
        ref.cpu.ctx = &ref;
        ref.ppu.cpu = &ref.cpu;
        ref.apu.host.ctx = &ref;
        m15_attach(&n);
        for (unsigned step = 0; step < 5000u && (n.cpu.pc != 0x9001u || ref.cpu.pc != 0x9001u); ++step) {
            n.ppu.dot = (n.ppu.dot + 1) % 341;
            ref.ppu.dot = (ref.ppu.dot + 1) % 341;
            cpu_run(&n.cpu, 1);
            cpu_run(&ref.cpu, 1);
        }
        if (n.cpu.pc != 0x9001u ||
            memcmp(&ref.cpu, &n.cpu, offsetof(Cpu, ctx)) ||
            memcmp(ref.ram, n.ram, sizeof n.ram) ||
            memcmp(ref.apu_regs, n.apu_regs, sizeof n.apu_regs) ||
            ref.apu.last_tick != n.apu.last_tick ||
            ref.apu.step_timer != n.apu.step_timer ||
            ref.ppu.status != n.ppu.status || ref.ppu.ctrl != n.ppu.ctrl) {
            fprintf(stderr, "WAVE4 b3:89A9 sync mismatch delay=%u pc %04X/%04X cyc %llu/%llu\n",
                    delay, n.cpu.pc, ref.cpu.pc, (unsigned long long)n.cpu.cycles,
                    (unsigned long long)ref.cpu.cycles);
            return 1;
        }
        ++*calls_out;
    }
    return 0;
}

static int guards(void)
{
    Cpu *c = &n.cpu;
    nes_init(&n, &rom);
    nes_power(&n, PPU_MODEL_OLD);
    m15_attach(&n);
    c->pc = 0x83EB;
    n.prg_bank = 0;
    c->budget = 1;
    if (c->pc_hook(&n, c)) return 1;
    c->budget = 200 * CPU_CYCLE_UNITS;
    c->irq = CPU_INT_NMI;
    if (c->pc_hook(&n, c)) return 1;
    c->irq = 0;
    watch[0x83F9] = 1;
    m15_set_mod_watch(watch);
    if (c->pc_hook(&n, c)) return 1;
    m15_set_mod_watch(NULL);
    nes_enable_apu(&n, 48000);
    n.apu.step_timer = 1;
    if (c->pc_hook(&n, c)) return 1;
    n.apu.step_timer = 100000;
    n.apu.dmc_remaining = 1;
    if (c->pc_hook(&n, c)) return 1;
    n.apu.dmc_remaining = 0;
    return !c->pc_hook(&n, c);
}

int main(int argc, char **argv)
{
    char hash[41];
    int entries = 0, failures = 0, calls = 0;
    if (argc != 2 || rom_load(argv[1], &rom, hash) != ROM_OK) {
        fprintf(stderr, "usage: m15_contracts ROM\n");
        return 2;
    }
    nes_init(&n, &rom);
    nes_power(&n, PPU_MODEL_OLD);
    m15_attach(&n);
    for (int k = 0; k < m15_rout_count; ++k) {
        if (m15_has_contract(&m15_routs[k])) {
            ++entries;
            for (unsigned i = 0; i < 1024; ++i) {
                int result = run(&m15_routs[k], i);
                if (result < 0) {
                    ++failures;
                    break;
                }
                calls += result;
            }
        } else if (m15_has_inline(&m15_routs[k])) {
            ++entries;
            for (unsigned i = 0; i < 256; ++i) {
                int result = run_inline(&m15_routs[k], i);
                if (result < 0) {
                    ++failures;
                    break;
                }
                calls += result;
            }
        }
    }
    failures += far_call_tests(&calls);
    failures += mmio_nmi_tests(&calls);
    failures += old_ppu_fix_pixel_tests(&calls);
    failures += wave1_opcode_tests(&calls);
    failures += wave2_mapper_tests(&calls);
    failures += wave3_mmio_and_ram_streamer_tests(&calls);
    failures += wave4_checkpoint_and_sync_tests(&calls);
    failures += guards();
    printf("%d entries, %d native comparisons, %d failures\n", entries, calls, failures);
    return failures || !entries || !calls;
}
