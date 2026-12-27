/* M15 standalone native C game engine test (ROM-free in CI; optional live ROM + TAS verification locally). */
#include "game/m15.h"
#include "nes/nes.h"
#include "rom/rom.h"
#include "runtime/fm2.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int fails = 0;

static void check(int cond, const char *msg)
{
    if (cond) {
        printf("ok  : %s\n", msg);
    } else {
        printf("FAIL: %s\n", msg);
        fails++;
    }
}

int main(int argc, char **argv)
{
    Nes nes;
    int rc = m15_routine_count();
    int tot = m15_total_routines();
    int pure = m15_pure_count();

    printf("M15 native C engine: %d / %d routines linked (%d pure) across 8 banks\n", rc, tot, pure);
    check(tot >= 1200, "all 8 PRG banks registered in M15 dispatch table");
    check(rc >= 1185, "at least 1185 routines compiled into native C");
    check(pure >= 280, "at least 280 transitively pure C routines");

    memset(&nes, 0, sizeof nes);
    check(!m15_is_attached(&nes), "m15_is_attached is false before attach");
    m15_attach(&nes);
    check(m15_is_attached(&nes), "m15_attach installs native C hook");
    m15_detach(&nes);
    check(!m15_is_attached(&nes), "m15_detach clears native C hook");

    if (argc >= 3) {
        const char *rom_path = argv[1];
        const char *mov_path = argv[2];
        long max_frames = 0;
        int new_ppu = 0, mode = 1, i;
        static Rom rom;
        Fm2 movie;
        char hash[41], err[256];
        uint64_t c_calls = 0, far_calls = 0;
        int nonzero_oam_frames = 0;
        int oracle = 0;

        for (i = 3; i < argc; i++) {
            if (!strcmp(argv[i], "--frames") && i + 1 < argc)
                max_frames = strtol(argv[++i], NULL, 10);
            else if (!strcmp(argv[i], "--new-ppu"))
                new_ppu = 1;
            else if (!strcmp(argv[i], "--pure"))
                mode = 0;
            else if (!strcmp(argv[i], "--oracle"))
                oracle = 1;
        }
        check(rom_load(rom_path, &rom, hash) == ROM_OK, "load ROM");
        check(fm2_load(mov_path, &movie, err, sizeof err) == 0, "load FM2 movie");
        if (fails)
            return 1;

        static Nes ref_nes;
        m15_set_mode(mode);
        m15_reset_stats();
        nes_init(&nes, &rom);
        nes_power(&nes, (new_ppu || movie.new_ppu) ? PPU_MODEL_NEW : PPU_MODEL_OLD);
        m15_attach(&nes);
        nes_init(&ref_nes, &rom);
        nes_power(&ref_nes, (new_ppu || movie.new_ppu) ? PPU_MODEL_NEW : PPU_MODEL_OLD);

        long nframes = movie.count;
        if (max_frames > 0 && max_frames < nframes)
            nframes = max_frames;

        long ram_diff_frames = 0, first_diff = -1;
        for (long f = 0; f < nframes; f++) {
            if (movie.frames[f].cmd & FM2_CMD_POWER) {
                nes_power(&nes, (new_ppu || movie.new_ppu) ? PPU_MODEL_NEW : PPU_MODEL_OLD);
                m15_attach(&nes);
                nes_power(&ref_nes, (new_ppu || movie.new_ppu) ? PPU_MODEL_NEW : PPU_MODEL_OLD);
            } else if (movie.frames[f].cmd & FM2_CMD_RESET) {
                cpu_reset(&nes.cpu);
                cpu_reset(&ref_nes.cpu);
            }
            nes_set_pads(&nes, movie.frames[f].pad[0], movie.frames[f].pad[1]);
            nes_run_frame(&nes);
            nes_set_pads(&ref_nes, movie.frames[f].pad[0], movie.frames[f].pad[1]);
            nes_run_frame(&ref_nes);
            if (memcmp(nes.ram, ref_nes.ram, sizeof nes.ram) != 0) {
                if (first_diff < 0)
                    first_diff = f + 1;
                ram_diff_frames++;
            }
            if (nes.ppu.oam[0] < 0xF0 || nes.ppu.oam[4] < 0xF0)
                nonzero_oam_frames++;
        }

        m15_get_stats(&c_calls, &far_calls);
        printf("M15 live run (%ld frames, mode=%d): %llu native C calls, %llu native far_calls, "
               "%llu interpreter insns, %d active-OAM frames, %llu traps, m15_level=$%02X ref_level=$%02X, "
               "oracle_ram_diffs=%ld (first_frame=%ld)\n",
               nframes, mode, (unsigned long long)c_calls, (unsigned long long)far_calls,
               (unsigned long long)nes.cpu.instructions, nonzero_oam_frames,
               (unsigned long long)nes.stats.unofficial_ops, nes.ram[0x10], ref_nes.ram[0x10],
               ram_diff_frames, first_diff);
        check(nes.stats.unofficial_ops == 0 && !nes.cpu.jammed, "zero CPU traps or jams under native M15 C");
        check(ref_nes.stats.unofficial_ops == 0 && !ref_nes.cpu.jammed, "zero CPU traps or jams under reference interpreter");
        check(c_calls > 10000, "executed >10,000 live native C routine calls");
        check(nonzero_oam_frames > 0, "PPU OAM sprites active under native M15 C");
        if (oracle)
            check(ram_diff_frames == 0, "strict --oracle: M15 RAM matches reference interpreter on every frame");
        fm2_free(&movie);
    }

    printf("m15_test: %s\n", fails ? "FAIL" : "PASS");
    return fails ? 1 : 0;
}
