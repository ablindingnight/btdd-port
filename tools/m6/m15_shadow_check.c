/* m15_shadow_check.c: Live 6502 differential shadow verifier + hot-interpreter profiler for M15.
 *
 * ROM-free developer diagnostic tool (reads the player's own ROM + FM2 movie at runtime):
 *   1. Shadow mode (--shadow): runs reference 6502 over N frames; on every LIVE_SAFE / GAMEPLAY_SAFE
 *      routine call (up to 400 samples/routine), clones Nes and compares native C vs 6502 cpu_call
 *      across all 2 KB RAM (excluding stack $0100-$01FF). Flags any Bank 0 RAM diff immediately!
 *   2. Profile mode (--profile): runs live M15 over active gameplay frames (default 900..1900) and
 *      ranks the TOP 25 remaining interpreted routines burning the most 6502 instructions, so every
 *      new M15 Wave targets the highest real-world CPU wins first!
 *
 * Build & run example (Clang):
 *   clang -O2 -I src -I src/game tools/m6/m15_shadow_check.c build-clang/btdd_game.lib build-clang/btdd_core.lib -o m15_shadow_check.exe
 *   ./m15_shadow_check.exe "../Gamefiles/Battletoads-Double Dragon (USA).nes" "../Gamefiles/Movies/tasvideos-4323M-2p.fm2" --both
 */
#include "game/m15.h"
#include "game/m15_api.h"
#include "nes/nes.h"
#include "rom/rom.h"
#include "runtime/cpu.h"
#include "runtime/fm2.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int g_eid[8][0x8000];
static int g_owner[8][0x8000];
static uint32_t g_checked[2560];
static uint32_t g_ram_diffs[2560];
static int g_first_diff_addr[2560];
static uint8_t g_first_diff_c[2560];
static uint8_t g_first_diff_cpu[2560];
static uint64_t g_prof_insns[2048];
static uint64_t g_prof_stage_insns[10][2048];
static uint64_t g_stage_frames[10];
static uint64_t g_stage_tot_insns[10];
static uint64_t g_stage_c_calls[10];
static uint64_t g_prof_other = 0;
static int g_prof_active = 0;
static int g_prof_cur_stage = 0;
static int g_prof_all_stages = 0;
static int g_b0_ram_diffs = 0;
static int g_total_ram_diffs = 0;
static int g_total_checked = 0;

/* Map internal level_load_step ($10) -> human Stage 1..7 (0 = title/cutscene/other) */
static int level_to_stage(uint8_t lv, uint8_t mode14)
{
    if (mode14 != 0x80u)
        return 0;
    switch (lv) {
    case 3: return 1;
    case 5: return 2;
    case 2: return 3;
    case 4: return 4;
    case 8: return 5;
    case 9: return 6;
    case 6: return 7;
    default: return 0;
    }
}

/* Pure hardware / VBlank / Sprite-0 / PCM timing loops that must stay cycle-timed on 6502 */
static int is_hw_timing_loop(uint8_t bank, uint16_t start)
{
    if (bank == 0 && (start == 0x80ADu || start == 0x8397u || start == 0x83FAu || start == 0x85CFu ||
                      start == 0x8609u || start == 0x8624u || start == 0xFDE0u || start == 0xFF63u ||
                      start == 0xFF84u || start == 0xFF8Fu || start == 0xFFCBu || start == 0xFFEBu))
        return 1;
    if (bank == 3 && (start == 0x89A6u || start == 0x89A9u || start == 0x8AFCu || start == 0x8AF5u ||
                      start == 0x8B8Du || start == 0x8BF3u || start == 0xCFA7u || start == 0xFFCBu))
        return 1;
    if (bank == 5 && (start == 0x80EAu || start == 0x812Au || start == 0xFFCBu))
        return 1;
    if (start == 0xFFCBu)
        return 1;
    return 0;
}

static void init_tables(void)
{
    int b, o, i;
    for (b = 0; b < 8; b++) {
        for (o = 0; o < 0x8000; o++) {
            g_eid[b][o] = -1;
            g_owner[b][o] = -1;
        }
    }
    for (i = 0; i < m15_rout_count && i < 2048; i++) {
        int bk = m15_routs[i].bank & 7;
        if (m15_routs[i].start >= 0x8000u) {
            g_eid[bk][m15_routs[i].start - 0x8000u] = i;
            for (uint32_t a = m15_routs[i].start; a <= m15_routs[i].end && a <= 0xFFFFu; a++)
                g_owner[bk][a - 0x8000u] = i;
        }
    }
    for (i = 0; i < m15_extra_hook_count && (2048 + i) < 2560; i++) {
        int bk = m15_extra_hooks[i].bank & 7;
        if (m15_extra_hooks[i].start >= 0x8000u && g_eid[bk][m15_extra_hooks[i].start - 0x8000u] < 0)
            g_eid[bk][m15_extra_hooks[i].start - 0x8000u] = 2048 + i;
    }
}

static const M15RoutInfo *get_shadow_ri(int eid)
{
    if (eid >= 2048)
        return &m15_extra_hooks[eid - 2048];
    return &m15_routs[eid];
}

static int shadow_hook(void *ctx, Cpu *cpu)
{
    Nes *nes = (Nes *)ctx;
    uint16_t pc = cpu->pc;
    int bank, eid;
    const M15RoutInfo *ri;
    static Nes c_copy, cpu_copy;

    if (pc < 0x8000u)
        return 0;
    bank = nes->prg_bank & 7;
    eid = g_eid[bank][pc - 0x8000u];
    if (eid < 0 || eid >= 2560)
        return 0;
    ri = get_shadow_ri(eid);
    if (!(ri->flags & M15_FLAG_HAS_C) || !ri->fn)
        return 0;
    if (!(ri->flags & (M15_FLAG_LIVE_SAFE | M15_FLAG_GAMEPLAY_SAFE)))
        return 0;
    if (g_checked[eid] >= 400)
        return 0;

    c_copy = *nes;
    c_copy.cpu.pc_hook = NULL;
    c_copy.cpu.pc_hook_map = NULL;
    c_copy.cpu.exec_hook = NULL;
    c_copy.cpu.ctx = &c_copy;
    {
        M6 m;
        memset(&m, 0, sizeof m);
        m.a = c_copy.cpu.a;
        m.x = c_copy.cpu.x;
        m.y = c_copy.cpu.y;
        m.c = (c_copy.cpu.p & CPU_C) ? 1u : 0u;
        m.z = (c_copy.cpu.p & CPU_Z) ? 1u : 0u;
        m.v = (c_copy.cpu.p & CPU_V) ? 1u : 0u;
        m.n = (c_copy.cpu.p & CPU_N) ? 1u : 0u;
        m.ram = c_copy.ram;
        m.ctx = &c_copy;
        ri->fn(&m);
        c_copy.cpu.a = m.a;
        c_copy.cpu.x = m.x;
        c_copy.cpu.y = m.y;
    }

    cpu_copy = *nes;
    cpu_copy.cpu.pc_hook = NULL;
    cpu_copy.cpu.pc_hook_map = NULL;
    cpu_copy.cpu.exec_hook = NULL;
    cpu_copy.cpu.ctx = &cpu_copy;
    if (cpu_call(&cpu_copy.cpu, pc, 200000) != 0)
        return 0;

    g_checked[eid]++;
    g_total_checked++;

    int first_ram = -1;
    for (int a = 0; a < 0x800; a++) {
        if (a >= 0x100 && a < 0x200)
            continue;
        if (c_copy.ram[a] != cpu_copy.ram[a]) {
            first_ram = a;
            break;
        }
    }
    if (first_ram >= 0) {
        if (g_ram_diffs[eid] == 0) {
            g_first_diff_addr[eid] = first_ram;
            g_first_diff_c[eid] = c_copy.ram[first_ram];
            g_first_diff_cpu[eid] = cpu_copy.ram[first_ram];
        }
        g_ram_diffs[eid]++;
        g_total_ram_diffs++;
        if (bank == 0)
            g_b0_ram_diffs++;
    }
    return 0;
}

static void prof_exec_hook(void *ctx, Cpu *cpu)
{
    Nes *nes = (Nes *)ctx;
    if (!g_prof_active)
        return;
    uint16_t pc = cpu->pc;
    if (pc >= 0x8000u) {
        int id = g_owner[nes->prg_bank & 7][pc - 0x8000u];
        if (id >= 0 && id < 2048) {
            g_prof_insns[id]++;
            if (g_prof_all_stages && g_prof_cur_stage >= 0 && g_prof_cur_stage < 10)
                g_prof_stage_insns[g_prof_cur_stage][id]++;
            return;
        }
    }
    g_prof_other++;
}

static const uint64_t *g_sort_arr = NULL;

static int cmp_prof(const void *pa, const void *pb)
{
    int a = *(const int *)pa;
    int b = *(const int *)pb;
    if (g_sort_arr[b] > g_sort_arr[a]) return 1;
    if (g_sort_arr[b] < g_sort_arr[a]) return -1;
    return 0;
}

int main(int argc, char **argv)
{
    static Rom rom;
    static Nes nes;
    static uint8_t hook_map[65536];
    static uint8_t prof_watch[65536];
    Fm2 mov;
    char hash[41], err[256];
    int do_shadow = 1, do_profile = 1;
    long shadow_frames = 15000;
    long prof_from = 900, prof_to = 1900;

    if (argc < 3) {
        printf("usage: m15_shadow_check ROM MOVIE.fm2 [--shadow-only|--profile-only] [--all-stages] [--from N] [--to M] [--frames N]\n");
        return 1;
    }
    for (int i = 3; i < argc; i++) {
        if (!strcmp(argv[i], "--shadow-only")) { do_shadow = 1; do_profile = 0; }
        else if (!strcmp(argv[i], "--profile-only")) { do_shadow = 0; do_profile = 1; }
        else if (!strcmp(argv[i], "--all-stages")) { g_prof_all_stages = 1; }
        else if (!strcmp(argv[i], "--from") && i + 1 < argc) prof_from = strtol(argv[++i], NULL, 10);
        else if (!strcmp(argv[i], "--to") && i + 1 < argc) prof_to = strtol(argv[++i], NULL, 10);
        else if (!strcmp(argv[i], "--frames") && i + 1 < argc) shadow_frames = strtol(argv[++i], NULL, 10);
    }
    if (rom_load(argv[1], &rom, hash) != ROM_OK) return 2;
    if (fm2_load(argv[2], &mov, err, sizeof err) != 0) return 3;
    init_tables();

    if (do_shadow) {
        long nf = shadow_frames < mov.count ? shadow_frames : mov.count;
        memset(hook_map, 0, sizeof hook_map);
        for (int i = 0; i < m15_rout_count; i++) {
            if ((m15_routs[i].flags & M15_FLAG_HAS_C) &&
                (m15_routs[i].flags & (M15_FLAG_LIVE_SAFE | M15_FLAG_GAMEPLAY_SAFE)) &&
                m15_routs[i].start >= 0x8000u)
                hook_map[m15_routs[i].start] = 1;
        }
        for (int i = 0; i < m15_extra_hook_count; i++) {
            if ((m15_extra_hooks[i].flags & M15_FLAG_HAS_C) &&
                (m15_extra_hooks[i].flags & (M15_FLAG_LIVE_SAFE | M15_FLAG_GAMEPLAY_SAFE)) &&
                m15_extra_hooks[i].start >= 0x8000u)
                hook_map[m15_extra_hooks[i].start] = 1;
        }
        nes_init(&nes, &rom);
        nes_power(&nes, PPU_MODEL_OLD);
        nes.cpu.pc_hook = shadow_hook;
        nes.cpu.pc_hook_map = hook_map;
        for (long f = 0; f < nf; f++) {
            if (mov.frames[f].cmd & FM2_CMD_POWER) {
                nes_power(&nes, PPU_MODEL_OLD);
                nes.cpu.pc_hook = shadow_hook;
                nes.cpu.pc_hook_map = hook_map;
            }
            nes_set_pads(&nes, mov.frames[f].pad[0], mov.frames[f].pad[1]);
            nes_run_frame(&nes);
        }
        int u_chk = 0, u_diff = 0;
        for (int i = 0; i < 2560; i++) {
            if (g_checked[i]) u_chk++;
            if (g_ram_diffs[i]) {
                u_diff++;
                const M15RoutInfo *ri = get_shadow_ri(i);
                printf("  DIFF b%d:$%04X %-42s %4u/%4u | first RAM[$%04X] C=%02X CPU=%02X\n",
                       ri->bank, ri->start, ri->name, g_ram_diffs[i], g_checked[i],
                       g_first_diff_addr[i], g_first_diff_c[i], g_first_diff_cpu[i]);
            }
        }
        printf("SHADOW (%ld frames): %d checks across %d routines | Bank 0 RAM diffs: %d | Total RAM diffs: %d (%d routines)\n",
               nf, g_total_checked, u_chk, g_b0_ram_diffs, g_total_ram_diffs, u_diff);
    }

    if (do_profile) {
        memset(g_prof_insns, 0, sizeof g_prof_insns);
        g_prof_other = 0;
        /* Watch all ROM addresses EXCEPT M15 hook starts so we don't block M15 from running! */
        memset(prof_watch, 0, sizeof prof_watch);
        for (int a = 0x8000; a <= 0xFFFF; a++)
            prof_watch[a] = 1;
        for (int i = 0; i < m15_rout_count; i++) {
            if ((m15_routs[i].flags & M15_FLAG_HAS_C) &&
                (m15_routs[i].flags & (M15_FLAG_LIVE_SAFE | M15_FLAG_GAMEPLAY_SAFE)) &&
                m15_routs[i].start >= 0x8000u)
                prof_watch[m15_routs[i].start] = 0;
        }
        for (int i = 0; i < m15_extra_hook_count; i++) {
            if ((m15_extra_hooks[i].flags & M15_FLAG_HAS_C) &&
                (m15_extra_hooks[i].flags & (M15_FLAG_LIVE_SAFE | M15_FLAG_GAMEPLAY_SAFE)) &&
                m15_extra_hooks[i].start >= 0x8000u)
                prof_watch[m15_extra_hooks[i].start] = 0;
        }
        m15_set_mode(1);
        m15_reset_stats();
        nes_init(&nes, &rom);
        nes_power(&nes, PPU_MODEL_OLD);
        m15_attach(&nes);
        nes.cpu.exec_hook = prof_exec_hook;
        nes.cpu.exec_watch = prof_watch;

        uint64_t ins0 = 0, c0 = 0, fc0 = 0;
        memset(g_prof_stage_insns, 0, sizeof g_prof_stage_insns);
        memset(g_stage_frames, 0, sizeof g_stage_frames);
        memset(g_stage_tot_insns, 0, sizeof g_stage_tot_insns);
        memset(g_stage_c_calls, 0, sizeof g_stage_c_calls);

        if (g_prof_all_stages) {
            /* Drive the reference 6502 through the entire TAS so every stage 1..7 stays 100% TAS-synced.
             * Once each stage has been in active play for 240 frames, clone Nes, attach M15, and
             * profile 800 frames of live M15 gameplay in that exact stage! */
            static Nes ref_nes, live_nes;
            int stage_seen[10] = {0};
            int stage_warm[10] = {0};
            uint64_t grand_insns = 0, grand_c = 0, grand_fc = 0;
            nes_init(&ref_nes, &rom);
            nes_power(&ref_nes, PPU_MODEL_OLD);

            for (long f = 0; f < mov.count; f++) {
                if (mov.frames[f].cmd & FM2_CMD_POWER)
                    nes_power(&ref_nes, PPU_MODEL_OLD);
                nes_set_pads(&ref_nes, mov.frames[f].pad[0], mov.frames[f].pad[1]);
                nes_run_frame(&ref_nes);

                int st = level_to_stage(ref_nes.ram[0x10], ref_nes.ram[0x14]);
                if (st >= 1 && st <= 7 && !stage_seen[st]) {
                    /* Require at least one live player entity ($03C2/$03C3) so we skip intermission/cutscenes */
                    if (ref_nes.ram[0x03C2] != 0 || ref_nes.ram[0x03C3] != 0)
                        stage_warm[st]++;
                    if (stage_warm[st] >= 240) {
                        stage_seen[st] = 1;
                        live_nes = ref_nes;
                        live_nes.cpu.ctx = &live_nes;
                        live_nes.ppu.cpu = &live_nes.cpu;
                        m15_set_mode(1);
                        m15_reset_stats();
                        m15_attach(&live_nes);
                        live_nes.cpu.exec_hook = prof_exec_hook;
                        live_nes.cpu.exec_watch = prof_watch;
                        g_prof_cur_stage = st;
                        g_prof_active = 1;
                        uint64_t si0 = live_nes.cpu.instructions;
                        long win = 800;
                        if (f + 1 + win > mov.count) win = mov.count - (f + 1);
                        for (long k = 0; k < win; k++) {
                            nes_set_pads(&live_nes, mov.frames[f + 1 + k].pad[0], mov.frames[f + 1 + k].pad[1]);
                            nes_run_frame(&live_nes);
                            if (level_to_stage(live_nes.ram[0x10], live_nes.ram[0x14]) != st)
                                break;
                            g_stage_frames[st]++;
                        }
                        g_prof_active = 0;
                        uint64_t sc = 0, sfc = 0;
                        m15_get_stats(&sc, &sfc);
                        g_stage_tot_insns[st] = live_nes.cpu.instructions - si0;
                        g_stage_c_calls[st] = sc;
                        grand_insns += g_stage_tot_insns[st];
                        grand_c += sc;
                        grand_fc += sfc;
                    }
                }
            }
            int idx[2048];
            int n = m15_rout_count < 2048 ? m15_rout_count : 2048;
            for (int i = 0; i < n; i++) idx[i] = i;
            g_sort_arr = g_prof_insns;
            qsort(idx, (size_t)n, sizeof idx[0], cmp_prof);

            printf("\n=== SYNCHRONIZED 7-STAGE LIVE M15 PROFILE (%llu interp insns, %llu C calls, %llu far_calls) ===\n",
                   (unsigned long long)grand_insns, (unsigned long long)grand_c, (unsigned long long)grand_fc);
            for (int st = 1; st <= 7; st++) {
                if (!g_stage_frames[st]) {
                    printf("  Stage %d: (not reached in movie)\n", st);
                    continue;
                }
                printf("  Stage %d: %4llu frames | %8llu interp insns (%5.0f/f) | %7llu C calls (%5.1f/f)\n",
                       st, (unsigned long long)g_stage_frames[st],
                       (unsigned long long)g_stage_tot_insns[st],
                       (double)g_stage_tot_insns[st] / (double)g_stage_frames[st],
                       (unsigned long long)g_stage_c_calls[st],
                       (double)g_stage_c_calls[st] / (double)g_stage_frames[st]);
                int sidx[2048];
                for (int i = 0; i < n; i++) sidx[i] = i;
                g_sort_arr = g_prof_stage_insns[st];
                qsort(sidx, (size_t)n, sizeof sidx[0], cmp_prof);
                int shown = 0;
                for (int k = 0; k < n && shown < 6; k++) {
                    int id = sidx[k];
                    if (g_prof_stage_insns[st][id] == 0) break;
                    const M15RoutInfo *ri = &m15_routs[id];
                    if (is_hw_timing_loop(ri->bank, ri->start)) continue;
                    double pct = 100.0 * (double)g_prof_stage_insns[st][id] / (double)g_stage_tot_insns[st];
                    const char *tag = (ri->flags & M15_FLAG_LIVE_SAFE) ? "LIVE"
                                    : (ri->flags & M15_FLAG_GAMEPLAY_SAFE) ? "GP  "
                                    : (ri->flags & M15_FLAG_HAS_C) ? "C_NO" : "6502";
                    printf("     #%d %5.2f%% (%7llu insns) [%s] b%d:$%04X %s\n",
                           ++shown, pct, (unsigned long long)g_prof_stage_insns[st][id],
                           tag, ri->bank, ri->start, ri->name);
                }
            }
            printf("\nTOP 25 NON-HARDWARE GAMEPLAY HOTSPOTS ACROSS ALL 7 STAGES:\n");
            int shown = 0;
            for (int k = 0; k < n && shown < 25; k++) {
                int i = idx[k];
                if (g_prof_insns[i] == 0) break;
                const M15RoutInfo *ri = &m15_routs[i];
                if (is_hw_timing_loop(ri->bank, ri->start)) continue;
                double pct = grand_insns ? (100.0 * (double)g_prof_insns[i] / (double)grand_insns) : 0.0;
                const char *tag = (ri->flags & M15_FLAG_LIVE_SAFE) ? "LIVE"
                                : (ri->flags & M15_FLAG_GAMEPLAY_SAFE) ? "GP  "
                                : (ri->flags & M15_FLAG_HAS_C) ? "C_NO" : "6502";
                printf("  %2d. %5.2f%% (%8llu insns) [%s] b%d:$%04X %s\n",
                       ++shown, pct, (unsigned long long)g_prof_insns[i], tag, ri->bank, ri->start, ri->name);
            }
        } else {
            long limit = prof_to < mov.count ? prof_to : mov.count;
            for (long f = 0; f < limit; f++) {
                if (mov.frames[f].cmd & FM2_CMD_POWER) {
                    nes_power(&nes, PPU_MODEL_OLD);
                    m15_attach(&nes);
                    nes.cpu.exec_hook = prof_exec_hook;
                    nes.cpu.exec_watch = prof_watch;
                }
                if (f == prof_from) {
                    ins0 = nes.cpu.instructions;
                    m15_get_stats(&c0, &fc0);
                    g_prof_active = 1;
                }
                nes_set_pads(&nes, mov.frames[f].pad[0], mov.frames[f].pad[1]);
                nes_run_frame(&nes);
            }
            g_prof_active = 0;
            uint64_t tot_ins = nes.cpu.instructions - ins0;
            uint64_t c1 = 0, fc1 = 0;
            m15_get_stats(&c1, &fc1);
            int idx[2048];
            int n = m15_rout_count < 2048 ? m15_rout_count : 2048;
            for (int i = 0; i < n; i++) idx[i] = i;
            g_sort_arr = g_prof_insns;
            qsort(idx, (size_t)n, sizeof idx[0], cmp_prof);

            printf("\nHOT INTERPRETED ROUTINES (f=%ld..%ld: %llu interp insns, %llu RAM/other, %llu C calls, %llu far_calls):\n",
                   prof_from, limit, (unsigned long long)tot_ins, (unsigned long long)g_prof_other,
                   (unsigned long long)(c1 - c0), (unsigned long long)(fc1 - fc0));
            for (int k = 0; k < 25 && k < n; k++) {
                int i = idx[k];
                if (g_prof_insns[i] == 0) break;
                const M15RoutInfo *ri = &m15_routs[i];
                double pct = tot_ins ? (100.0 * (double)g_prof_insns[i] / (double)tot_ins) : 0.0;
                const char *tag = (ri->flags & M15_FLAG_LIVE_SAFE) ? "LIVE"
                                : (ri->flags & M15_FLAG_GAMEPLAY_SAFE) ? "GP  "
                                : (ri->flags & M15_FLAG_HAS_C) ? "C_NO" : "6502";
                printf("  %2d. %5.2f%% (%7llu insns) [%s] b%d:$%04X %s\n",
                       k + 1, pct, (unsigned long long)g_prof_insns[i], tag, ri->bank, ri->start, ri->name);
            }
        }
    }

    fm2_free(&mov);
    return g_b0_ram_diffs ? 1 : 0;
}
