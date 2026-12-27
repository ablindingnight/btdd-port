/* Machine state (see state.h). */
#include "state.h"
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

static const char MAGIC[8] = {'B', 'T', 'D', 'D', 'S', 'T', 'A', 'T'};

uint32_t nes_state_fingerprint(void)
{
    uint32_t h = 2166136261u;
    size_t v[] = {sizeof(Nes), sizeof(Cpu), sizeof(Ppu), sizeof(Apu), offsetof(Nes, cpu), offsetof(Nes, ppu),
                  offsetof(Nes, ram), offsetof(Nes, prg_bank), offsetof(Nes, pad), offsetof(Nes, apu_regs),
                  offsetof(Nes, stats), offsetof(Nes, watch), offsetof(Nes, apu), offsetof(Nes, apu_on),
                  offsetof(Cpu, budget), offsetof(Cpu, cycles), offsetof(Cpu, tick_hook), offsetof(Cpu, pc_hook), offsetof(Ppu, chr),
                  offsetof(Ppu, oam), offsetof(Ppu, fb), offsetof(Ppu, line_sprites), offsetof(Ppu, sc),
                  offsetof(Ppu, oams), offsetof(Ppu, line_done), offsetof(Apu, step_timer),
                  offsetof(Apu, synth_cycle), offsetof(Apu, hp1_prev_in), offsetof(Apu, host)};
    size_t i;
    for (i = 0; i < sizeof v / sizeof v[0]; i++)
        h = (h ^ (uint32_t)v[i]) * 16777619u;
    return h;
}

void nes_state_clear_host(Nes *n)
{
    n->rom = NULL;
    n->cpu.ctx = NULL;
    n->cpu.read = NULL;
    n->cpu.write = NULL;
    n->cpu.trap = NULL;
    n->cpu.exec_hook = NULL;
    n->cpu.exec_watch = NULL;
    n->cpu.insn_hook = NULL;
    n->cpu.vector_hook = NULL;
    n->cpu.tick_hook = NULL;
    n->cpu.pc_hook_map = NULL;
    n->cpu.pc_hook = NULL;
    n->ppu.cpu = NULL;
    n->ppu.line_done = NULL;
    n->ppu.line_done_user = NULL;
    memset(n->ppu.fb, 0, sizeof n->ppu.fb);
    n->apu_hook = NULL;
    n->apu_user = NULL;
    n->watch_hook = NULL;
    n->user = NULL;
    memset(n->watch, 0, sizeof n->watch);
    n->log_traps = 0;
    memset(&n->apu.host, 0, sizeof n->apu.host);
    n->apu.out = NULL;
    n->apu.out_cap = 0;
    n->apu.out_len = 0;
    n->apu.samples_dropped = 0;
}

void nes_state_adopt_host(Nes *n, const Nes *host)
{
    n->rom = host->rom;
    n->cpu.ctx = host->cpu.ctx;
    n->cpu.read = host->cpu.read;
    n->cpu.write = host->cpu.write;
    n->cpu.trap = host->cpu.trap;
    n->cpu.exec_hook = host->cpu.exec_hook;
    n->cpu.exec_watch = host->cpu.exec_watch;
    n->cpu.insn_hook = host->cpu.insn_hook;
    n->cpu.vector_hook = host->cpu.vector_hook;
    n->cpu.tick_hook = host->cpu.tick_hook;
    n->cpu.pc_hook_map = host->cpu.pc_hook_map;
    n->cpu.pc_hook = host->cpu.pc_hook;
    n->ppu.cpu = host->ppu.cpu;
    n->ppu.line_done = host->ppu.line_done;
    n->ppu.line_done_user = host->ppu.line_done_user;
    memcpy(n->ppu.fb, host->ppu.fb, sizeof n->ppu.fb);
    n->apu_hook = host->apu_hook;
    n->apu_user = host->apu_user;
    n->watch_hook = host->watch_hook;
    n->user = host->user;
    memcpy(n->watch, host->watch, sizeof n->watch);
    n->log_traps = host->log_traps;
    if (!n->apu_on || !host->apu_on) {
        n->apu = host->apu; /* nothing to carry over (or nowhere to put it) */
        if (host->apu_on) {
            n->apu.last_tick = n->cpu.cycles;
            n->apu.synth_cycle = n->cpu.cycles;
        }
    } else {
        n->apu.host = host->apu.host;
        n->apu.out = host->apu.out;
        n->apu.out_cap = host->apu.out_cap;
        n->apu.out_len = host->apu.out_len;
        n->apu.samples_dropped = host->apu.samples_dropped;
        /* Always adopt the host's output sample rate and step so a loaded state cannot inject <=0 or NaN. */
        n->apu.sample_rate = host->apu.sample_rate;
        n->apu.out_step = host->apu.out_step;
        n->apu.hp1_k = host->apu.hp1_k;
        n->apu.hp2_k = host->apu.hp2_k;
        n->apu.lp_k = host->apu.lp_k;
    }
    n->apu_on = host->apu_on;
}

#define STATE_FB_OFF (offsetof(Nes, ppu) + offsetof(Ppu, fb))
#define STATE_FB_LEN sizeof(((Ppu *)0)->fb)
#define STATE_BYTES (sizeof(Nes) - STATE_FB_LEN)

size_t nes_state_size(void)
{
    return STATE_BYTES;
}

const uint8_t *nes_state_ram(const uint8_t *blob)
{
    size_t off = offsetof(Nes, ram);
    return blob + (off > STATE_FB_OFF ? off - STATE_FB_LEN : off);
}

static void pack_state(const Nes *t, uint8_t *blob)
{
    const uint8_t *p = (const uint8_t *)t;
    memcpy(blob, p, STATE_FB_OFF);
    memcpy(blob + STATE_FB_OFF, p + STATE_FB_OFF + STATE_FB_LEN, sizeof(Nes) - (STATE_FB_OFF + STATE_FB_LEN));
}

static void unpack_state(const uint8_t *blob, Nes *t)
{
    uint8_t *p = (uint8_t *)t;
    memcpy(p, blob, STATE_FB_OFF);
    memset(p + STATE_FB_OFF, 0, STATE_FB_LEN);
    memcpy(p + STATE_FB_OFF + STATE_FB_LEN, blob + STATE_FB_OFF, sizeof(Nes) - (STATE_FB_OFF + STATE_FB_LEN));
}

void nes_state_capture(const Nes *nes, uint8_t *blob)
{
    static Nes t; /* blob need not be aligned for Nes */
    memcpy(&t, nes, sizeof t);
    nes_state_clear_host(&t);
    pack_state(&t, blob);
}

int nes_state_validate_blob(const uint8_t *blob)
{
    static Nes t;
    const Ppu *p;
    const Apu *a;
    int i;
    if (!blob)
        return NES_STATE_FORMAT;
    unpack_state(blob, &t);
    if (t.prg_bank >= 8)
        return NES_STATE_FORMAT;
    p = &t.ppu;
    if (p->model != PPU_MODEL_OLD && p->model != PPU_MODEL_NEW)
        return NES_STATE_FORMAT;
    if (p->nt_page >= 2 || p->fine_x > 7)
        return NES_STATE_FORMAT;
    if (p->line_active != 0 || p->line_sprite_count < 0 || p->line_sprite_count > 8)
        return NES_STATE_FORMAT;
    if (p->line_base < 0 || p->line_base > (PPU_H + 1) * PPU_W || p->line_pos < 0 ||
        p->line_pos > (PPU_H + 2) * PPU_W)
        return NES_STATE_FORMAT;
    if ((p->oam_slot != 0 && p->oam_slot != 1) || p->oam_counts[0] < 0 || p->oam_counts[0] > 64 ||
        p->oam_counts[1] < 0 || p->oam_counts[1] > 64)
        return NES_STATE_FORMAT;
    if (p->end_dot != 340 && p->end_dot != 341)
        return NES_STATE_FORMAT;
    if (p->dot < 0 || p->dot > p->end_dot || p->sl < -1 || p->sl > 262)
        return NES_STATE_FORMAT;
    if (p->sc.fh > 7 || p->sc.fv > 7 || p->sc.vt > 31 || p->sc.ht > 31 || p->sc.v > 1 || p->sc.h > 1 ||
        p->sc.lfv > 7 || p->sc.lvt > 31 || p->sc.lht > 31 || p->sc.lv > 1 || p->sc.lh > 1)
        return NES_STATE_FORMAT;
    if (t.apu_on != 0 && t.apu_on != 1)
        return NES_STATE_FORMAT;
    if (t.apu_on) {
        a = &t.apu;
        if (a->dmc_period <= 0 || a->dmc_period > 512 || a->dmc_timer < -10000 || a->sum_n < 0 || a->noise_lfsr == 0)
            return NES_STATE_FORMAT;
        if (a->pulse_pos[0] >= 8 || a->pulse_pos[1] >= 8 || a->tri_pos >= 32 || a->dmc_level >= 128 || a->step > 3)
            return NES_STATE_FORMAT;
        for (i = 0; i < 3; i++)
            if (a->env[i].speed > 15 || a->env[i].decay > 15)
                return NES_STATE_FORMAT;
        if (!isfinite(a->out_step) || a->out_step <= 0.0 || !isfinite(a->out_acc) || !isfinite(a->sum) ||
            !isfinite(a->hp1_prev_in) || !isfinite(a->hp1_prev_out) || !isfinite(a->hp2_prev_in) ||
            !isfinite(a->hp2_prev_out) || !isfinite(a->lp_prev))
            return NES_STATE_FORMAT;
        if (a->last_tick > t.cpu.cycles + 64 || t.cpu.cycles > a->last_tick + 60000 ||
            a->synth_cycle > t.cpu.cycles + 64 || t.cpu.cycles > a->synth_cycle + 60000)
            return NES_STATE_FORMAT;
    }
    return NES_STATE_OK;
}

void nes_state_restore(Nes *nes, const uint8_t *blob)
{
    static Nes t; /* not reentrant; the emulator is single-threaded */
    unpack_state(blob, &t);
    nes_state_adopt_host(&t, nes);
    memcpy(nes, &t, sizeof t);
}

static void put32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}

static uint32_t get32(const uint8_t *p)
{
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

int nes_state_save(const Nes *nes, uint64_t frame, const char *rom_sha1, const char *path)
{
    static uint8_t blob[STATE_BYTES];
    nes_state_capture(nes, blob);
    return nes_state_save_blob(blob, frame, rom_sha1, path);
}

int nes_state_save_blob(const uint8_t *data, uint64_t frame, const char *rom_sha1, const char *path)
{
    static Nes t;
    uint8_t hdr[NES_STATE_HEADER] = {0};
    char tmp[1100];
    FILE *f;
    int ok;
    unpack_state(data, &t);
    memcpy(hdr, MAGIC, 8);
    put32(hdr + 8, NES_STATE_VERSION);
    put32(hdr + 12, (uint32_t)STATE_BYTES);
    put32(hdr + 16, nes_state_fingerprint());
    put32(hdr + 24, (uint32_t)frame);
    put32(hdr + 28, (uint32_t)(frame >> 32));
    hdr[32] = (uint8_t)t.ppu.model;
    hdr[33] = (uint8_t)t.apu_on;
    if (rom_sha1)
        memcpy(hdr + 40, rom_sha1, strlen(rom_sha1) < 40 ? strlen(rom_sha1) : 40);
    /* write to a temporary name first so a failed save never destroys the previous one */
    if (strlen(path) > sizeof tmp - 5)
        return NES_STATE_IO;
    snprintf(tmp, sizeof tmp, "%s.tmp", path);
    f = fopen(tmp, "wb");
    if (!f)
        return NES_STATE_IO;
    ok = fwrite(hdr, 1, sizeof hdr, f) == sizeof hdr && fwrite(data, 1, STATE_BYTES, f) == STATE_BYTES;
    if (fclose(f) != 0 || !ok) {
        remove(tmp);
        return NES_STATE_IO;
    }
#ifdef _WIN32
    if (!MoveFileExA(tmp, path, MOVEFILE_REPLACE_EXISTING)) {
        remove(tmp);
        return NES_STATE_IO;
    }
    return NES_STATE_OK;
#else
    if (rename(tmp, path) != 0) {
        remove(tmp);
        return NES_STATE_IO;
    }
    return NES_STATE_OK;
#endif
}

int nes_state_load(Nes *nes, uint64_t *frame, const char *rom_sha1, const char *path)
{
    static uint8_t blob[STATE_BYTES];
    int r = nes_state_read_blob(blob, frame, rom_sha1, path);
    if (r == NES_STATE_OK)
        nes_state_restore(nes, blob);
    return r;
}

int nes_state_read_blob(uint8_t *out, uint64_t *frame, const char *rom_sha1, const char *path)
{
    static uint8_t blob[STATE_BYTES];
    uint8_t hdr[NES_STATE_HEADER];
    FILE *f = fopen(path, "rb");
    int ok;
    if (!f)
        return NES_STATE_IO;
    ok = fread(hdr, 1, sizeof hdr, f) == sizeof hdr;
    if (ok && (memcmp(hdr, MAGIC, 8) || get32(hdr + 8) != NES_STATE_VERSION ||
               get32(hdr + 12) != (uint32_t)STATE_BYTES || get32(hdr + 16) != nes_state_fingerprint())) {
        fclose(f);
        return NES_STATE_FORMAT;
    }
    if (ok && rom_sha1 && strncmp((const char *)hdr + 40, rom_sha1, 40) != 0) {
        fclose(f);
        return NES_STATE_OTHER_ROM;
    }
    ok = ok && fread(blob, 1, STATE_BYTES, f) == STATE_BYTES;
    fclose(f);
    if (!ok || nes_state_validate_blob(blob) != NES_STATE_OK)
        return NES_STATE_FORMAT;
    memcpy(out, blob, STATE_BYTES);
    if (frame)
        *frame = (uint64_t)get32(hdr + 24) | (uint64_t)get32(hdr + 28) << 32;
    return NES_STATE_OK;
}

const char *nes_state_error(int code)
{
    switch (code) {
    case NES_STATE_OK: return "ok";
    case NES_STATE_IO: return "cannot read or write the file";
    case NES_STATE_FORMAT: return "not a state of this version/build";
    case NES_STATE_OTHER_ROM: return "state of another ROM";
    default: return "error";
    }
}
