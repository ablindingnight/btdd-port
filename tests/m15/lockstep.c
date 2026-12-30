/* Offline M15 gate. FCEUX provides the RAM oracle. A second machine with the
 * interpreter provides register, time, hardware and framebuffer coverage.
 * No movie or reference data is linked into the game. */
#include "game/m15.h"
#include "nes/state.h"
#include "runtime/fm2.h"
#include <stdio.h>
#include <string.h>

static Nes live, control;
static Rom rom;
static uint8_t state_a[sizeof(Nes)], state_b[sizeof(Nes)];

#define APU_LOG_MAX 4096
typedef struct ApuEv {
    uint64_t cycle;
    uint16_t addr;
    uint8_t val;
} ApuEv;

typedef struct ApuLog {
    ApuEv ev[APU_LOG_MAX];
    size_t count;
    int overflow;
    uint64_t total_writes;
    uint64_t pcm_writes;
} ApuLog;

static ApuLog apu_live, apu_ctrl;

static void on_apu_write(void *user, uint64_t cycle, uint16_t addr, uint8_t val)
{
    ApuLog *log = user;
    log->total_writes++;
    if (addr == 0x4011u)
        log->pcm_writes++;
    if (log->count < APU_LOG_MAX) {
        log->ev[log->count].cycle = cycle;
        log->ev[log->count].addr = addr;
        log->ev[log->count].val = val;
        log->count++;
    } else {
        log->overflow = 1;
    }
}

static int check_ram(FILE *f, long frame)
{
    uint8_t record[4 + sizeof live.ram];
    if (fread(record, 1, sizeof record, f) != sizeof record) {
        fprintf(stderr, "short reference at frame %ld\n", frame);
        return 1;
    }
    for (int j = 0; j < 4; ++j)
        if (record[j] != (uint8_t)((unsigned long)frame >> (8 * j))) {
            fprintf(stderr, "bad reference frame ID at %ld\n", frame);
            return 1;
        }
    if (memcmp(live.ram, record + 4, sizeof live.ram)) {
        for (unsigned j = 0; j < sizeof live.ram; ++j)
            if (live.ram[j] != record[4 + j]) {
                fprintf(stderr, "frame %ld RAM $%04X M15 %02X FCEUX %02X\n",
                        frame, j, live.ram[j], record[4 + j]);
                break;
            }
        return 1;
    }
    return 0;
}

static void step(Nes *n, const Fm2Frame *input, PpuModel model)
{
    if (input->cmd & FM2_CMD_POWER) {
        nes_power(n, model);
        if (n == &live)
            m15_attach(n);
    } else if (input->cmd & FM2_CMD_RESET) {
        cpu_reset(&n->cpu);
    }
    nes_set_pads(n, input->pad[0], input->pad[1]);
    nes_run_frame(n);
}

static int compare(FILE *f, const Fm2 *movie, PpuModel model)
{
    uint64_t calls = 0, far_calls = 0, last = 0;
    long active = 0;
    nes_init(&live, &rom);
    nes_init(&control, &rom);
    nes_power(&live, model);
    nes_power(&control, model);
    nes_enable_apu(&live, 48000);
    nes_enable_apu(&control, 48000);
    memset(&apu_live, 0, sizeof apu_live);
    memset(&apu_ctrl, 0, sizeof apu_ctrl);
    live.apu_hook = on_apu_write;
    live.apu_user = &apu_live;
    control.apu_hook = on_apu_write;
    control.apu_user = &apu_ctrl;
    m15_reset_stats();
    m15_attach(&live);
    if (check_ram(f, 0))
        return 1;
    for (long i = 0; i < movie->count; ++i) {
        apu_live.count = apu_ctrl.count = 0;
        apu_live.overflow = apu_ctrl.overflow = 0;
        step(&live, &movie->frames[i], model);
        step(&control, &movie->frames[i], model);
        if (check_ram(f, i + 1))
            return 1;
        if (apu_live.overflow || apu_ctrl.overflow || apu_live.count != apu_ctrl.count) {
            fprintf(stderr, "frame %ld APU write count mismatch: M15=%zu ref=%zu (ovf=%d/%d)\n",
                    i + 1, apu_live.count, apu_ctrl.count, apu_live.overflow, apu_ctrl.overflow);
            return 1;
        }
        for (size_t e = 0; e < apu_live.count; ++e) {
            if (apu_live.ev[e].cycle != apu_ctrl.ev[e].cycle ||
                apu_live.ev[e].addr != apu_ctrl.ev[e].addr ||
                apu_live.ev[e].val != apu_ctrl.ev[e].val) {
                fprintf(stderr, "frame %ld APU write #%zu mismatch: M15 (%llu,$%04X,$%02X) vs ref (%llu,$%04X,$%02X)\n",
                        i + 1, e,
                        (unsigned long long)apu_live.ev[e].cycle, apu_live.ev[e].addr, apu_live.ev[e].val,
                        (unsigned long long)apu_ctrl.ev[e].cycle, apu_ctrl.ev[e].addr, apu_ctrl.ev[e].val);
                return 1;
            }
        }
        if (!m15_is_attached(&live) || live.cpu.jammed || live.stats.unofficial_ops) {
            fprintf(stderr, "hook detached or trap at frame %ld\n", i + 1);
            return 1;
        }
        nes_state_capture(&live, state_a);
        nes_state_capture(&control, state_b);
        if (memcmp(state_a, state_b, nes_state_size())) {
            size_t k = 0;
            while (k < nes_state_size() && state_a[k] == state_b[k])
                ++k;
            fprintf(stderr, "frame %ld state offset %zu PC %04X/%04X cycles %llu/%llu\n",
                    i + 1, k, live.cpu.pc, control.cpu.pc, (unsigned long long)live.cpu.cycles,
                    (unsigned long long)control.cpu.cycles);
            return 1;
        }
        if (memcmp(live.ppu.fb, control.ppu.fb, sizeof live.ppu.fb)) {
            fprintf(stderr, "frame %ld framebuffer mismatch\n", i + 1);
            return 1;
        }
        m15_get_stats(&calls, &far_calls);
        active += calls != last;
        last = calls;
    }
    if (fgetc(f) != EOF || ferror(f) || !calls || !active) {
        fprintf(stderr, "reference length/read failure or no native calls\n");
        return 1;
    }
    printf("PASS %s PPU, %ld frames + power-on, %llu native calls in %ld frames, "
           "%llu far calls, %llu cycles, %llu APU writes (%llu PCM $4011), zero RAM/state/FB/APU differences\n",
           model == PPU_MODEL_NEW ? "new" : "old", movie->count, (unsigned long long)calls, active,
           (unsigned long long)far_calls, (unsigned long long)live.cpu.cycles,
           (unsigned long long)apu_live.total_writes, (unsigned long long)apu_live.pcm_writes);
    return 0;
}

int main(int argc, char **argv)
{
    Fm2 movie = {0};
    char hash[41], err[256];
    FILE *f;
    int rc;
    if (argc != 5 || (strcmp(argv[4], "new") && strcmp(argv[4], "old"))) {
        fprintf(stderr, "usage: m15_lockstep ROM MOVIE.fm2 FCEUX.bin old|new\n");
        return 2;
    }
    if (rom_load(argv[1], &rom, hash) != ROM_OK || fm2_load(argv[2], &movie, err, sizeof err)) {
        fprintf(stderr, "could not load supported ROM and movie\n");
        return 2;
    }
    f = fopen(argv[3], "rb");
    if (!f) {
        perror(argv[3]);
        fm2_free(&movie);
        return 2;
    }
    rc = compare(f, &movie, !strcmp(argv[4], "new") ? PPU_MODEL_NEW : PPU_MODEL_OLD);
    fclose(f);
    fm2_free(&movie);
    return rc;
}
