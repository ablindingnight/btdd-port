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
        n.ram[0x1B] &= 0x0Fu; /* valid spawn-table index when Y == $FF */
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

static int guards(void)
{
    Cpu *c = &n.cpu;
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
        if (!m15_has_contract(&m15_routs[k]))
            continue;
        ++entries;
        for (unsigned i = 0; i < 1024; ++i) {
            int result = run(&m15_routs[k], i);
            if (result < 0) {
                ++failures;
                break;
            }
            calls += result;
        }
    }
    failures += guards();
    printf("%d entries, %d native comparisons, %d failures\n", entries, calls, failures);
    return failures || !entries || !calls;
}
