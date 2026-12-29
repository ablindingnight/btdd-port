"""m15_export_game.py: Export verified M6 + hardware-shell C routines into src/game/ (M15 source port).

Generates a clean, self-contained, ROM-free C11 static library (`btdd_game`) under src/game/:
  - src/game/m15.h         : Public API (m15_attach, m15_detach, m15_is_attached, m15_routine_count, m15_get_stats)
  - src/game/m15_api.h     : Internal M6/M15 runtime contract
  - src/game/m15_ram.h     : RAM address constants from meta/btdd.meta (zero ROM bytes)
  - src/game/bank0.c..7.c  : Bank-prefixed native C routines (b<N>_<name>) calling each other directly in C
  - src/game/m15_dispatch.c: [bank][addr] dispatch table + routine metadata
  - src/game/m15_runtime.c : Portable Nes bridge (native cross-bank far_call, M7 mod passthrough, multi-instance safe)

All graphics, music, text, and data tables remain read from the player's ROM at run time via bus_read() /
m15_rom_read(). After running this script, verify `python tools/release_audit.py` reports CLEAN.
"""
import argparse
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
OUT_DIR = os.path.join(REPO, 'src', 'game')

sys.path.insert(0, HERE)
import m6_pick  # noqa: E402
import m6_prompt  # noqa: E402
import m6_test  # noqa: E402

BASE_CYC = {
    'lda': {'imm': 2, 'zp': 3, 'zpx': 4, 'abs': 4, 'absx': 4, 'absy': 4, 'indx': 6, 'indy': 5},
    'ldx': {'imm': 2, 'zp': 3, 'zpy': 4, 'abs': 4, 'absy': 4},
    'ldy': {'imm': 2, 'zp': 3, 'zpx': 4, 'abs': 4, 'absx': 4},
    'sta': {'zp': 3, 'zpx': 4, 'abs': 4, 'absx': 5, 'absy': 5, 'indx': 6, 'indy': 6},
    'stx': {'zp': 3, 'zpy': 4, 'abs': 4},
    'sty': {'zp': 3, 'zpx': 4, 'abs': 4},
    'adc': {'imm': 2, 'zp': 3, 'zpx': 4, 'abs': 4, 'absx': 4, 'absy': 4, 'indx': 6, 'indy': 5},
    'sbc': {'imm': 2, 'zp': 3, 'zpx': 4, 'abs': 4, 'absx': 4, 'absy': 4, 'indx': 6, 'indy': 5},
    'and': {'imm': 2, 'zp': 3, 'zpx': 4, 'abs': 4, 'absx': 4, 'absy': 4, 'indx': 6, 'indy': 5},
    'ora': {'imm': 2, 'zp': 3, 'zpx': 4, 'abs': 4, 'absx': 4, 'absy': 4, 'indx': 6, 'indy': 5},
    'eor': {'imm': 2, 'zp': 3, 'zpx': 4, 'abs': 4, 'absx': 4, 'absy': 4, 'indx': 6, 'indy': 5},
    'cmp': {'imm': 2, 'zp': 3, 'zpx': 4, 'abs': 4, 'absx': 4, 'absy': 4, 'indx': 6, 'indy': 5},
    'cpx': {'imm': 2, 'zp': 3, 'abs': 4},
    'cpy': {'imm': 2, 'zp': 3, 'abs': 4},
    'bit': {'zp': 3, 'abs': 4},
    'inc': {'zp': 5, 'zpx': 6, 'abs': 6, 'absx': 7},
    'dec': {'zp': 5, 'zpx': 6, 'abs': 6, 'absx': 7},
    'asl': {'acc': 2, 'zp': 5, 'zpx': 6, 'abs': 6, 'absx': 7},
    'lsr': {'acc': 2, 'zp': 5, 'zpx': 6, 'abs': 6, 'absx': 7},
    'rol': {'acc': 2, 'zp': 5, 'zpx': 6, 'abs': 6, 'absx': 7},
    'ror': {'acc': 2, 'zp': 5, 'zpx': 6, 'abs': 6, 'absx': 7},
    'tax': {'imp': 2}, 'tay': {'imp': 2}, 'txa': {'imp': 2}, 'tya': {'imp': 2},
    'tsx': {'imp': 2}, 'txs': {'imp': 2},
    'inx': {'imp': 2}, 'iny': {'imp': 2}, 'dex': {'imp': 2}, 'dey': {'imp': 2},
    'clc': {'imp': 2}, 'sec': {'imp': 2}, 'cli': {'imp': 2}, 'sei': {'imp': 2},
    'clv': {'imp': 2}, 'cld': {'imp': 2}, 'sed': {'imp': 2}, 'nop': {'imp': 2},
    'pha': {'imp': 3}, 'php': {'imp': 3}, 'pla': {'imp': 4}, 'plp': {'imp': 4},
    'rts': {'imp': 6}, 'rti': {'imp': 6}, 'jsr': {'abs': 6}, 'jmp': {'abs': 3, 'ind': 5},
}


def compute_routine_cycles(rom_prg, bank, start, end):
    """Compute exact 6502 cycle count for straight-line routines (or decoded instruction sum otherwise)."""
    if not rom_prg:
        return min(60000, max(12, (end - start + 1) * 2))
    mem = rom_prg[bank * 0x8000:(bank + 1) * 0x8000]
    # Exact / worst-case cycle counts for cycle-instrumented & fixed-iteration loops
    CYC_OVERRIDES = {
        (0, 0x8609): 163,   # stir_random_seed (exact 4-iter fixed loop)
        (0, 0x8688): 4500,  # update_all_entities (15-slot entity loop; guarded in runtime)
        (0, 0x8B5F): 450,   # update_attack_id_and_timer_bits (instrumented)
        (0, 0x8DD2): 266,   # read_controllers (exact 266-cycle JOY1/JOY2 strobe & shift)
        (0, 0xEE43): 778,   # clear_entity_collision_buffer (instrumented)
        (2, 0xFD6C): 534,   # update_stage1_ship_entity_sprite_buffer (exact 16-iter fixed loop)
        (3, 0x8006): 1200,  # sub_8006 -> sound_driver_tick (instrumented)
        (3, 0x8CC8): 1200,  # sound_driver_tick (instrumented 4-ch Dave Wise engine)
        (3, 0xCFA7): 800,   # update_hud_score_and_lives_tiles (instrumented HUD tile updater)
        (4, 0xAF7C): 3852,  # build_stage4_chr_tile_buffer (instrumented CHR-RAM buffer builder)
        (5, 0x8012): 650,   # sub_8012 -> check_entity_floor_and_pit ($B886)
        (5, 0x9F08): 1701,  # prep_nametable_scroll_strip (instrumented nametable strip prep)
        (5, 0xA305): 256,   # sub_a305 (instrumented metatile row offset)
        (5, 0xB501): 781,   # update_stage1_floor_collision (instrumented floor/slope collision)
        (6, 0x80D9): 8500,  # render_all_entities_oam (guarded: runs when scanline <= 140)
        (6, 0x813D): 385,   # update_entity_sprite_buffer_and_decrement_timer (instrumented)
        (6, 0x8168): 1800,  # draw_entity_shadows (instrumented)
        (6, 0x81EB): 1031,  # hide_remaining_oam_sprites (instrumented)
        (6, 0x81F8): 1200,  # update_stage5_entity_metasprite_attributes (instrumented)
        (6, 0x82D1): 3000,  # draw_stage5_particle_sprites (instrumented Stage 5 particle loop)
        (6, 0xFD45): 1100,  # update_sprite_buffer_and_process_level_load_step (instrumented)
        (6, 0xFE19): 2569,  # reset_oam_buffer (exact 64-iter instrumented)
    }
    if (bank, start) in CYC_OVERRIDES:
        return CYC_OVERRIDES[(bank, start)]
    p = start
    total = 0
    straight = True
    while p <= end:
        d = m6_prompt.decode(mem, p)
        if not d:
            p += 1
            total += 2
            straight = False
            continue
        op, mode, sz, _ = d
        if mode == 'rel':
            total += 2
            straight = False
        else:
            total += BASE_CYC.get(op, {}).get(mode, 3)
            if op in ('jsr', 'jmp', 'rti', 'brk'):
                straight = False
        p += sz
    return min(60000, max(6, total))

RESERVED = {
    'routine', 'far_call', 'jump_to', 'm6_call', 'bus_read', 'bus_write',
    'm6_bus_read', 'm6_bus_write', 'm15_get_s', 'm15_rom_read', 'm15_delay_cycles',
    'm15_call_if_watched',
}


def write_if_changed(path, content):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    if os.path.isfile(path):
        old = open(path, encoding='utf-8', errors='replace').read()
        if old == content:
            return False
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write(content)
    return True


def strip_private_header(txt):
    """Replace the private-only M6 comment header with a clean source-port doc header."""
    m = re.match(r'^\s*/\*\s*([^:]+):\s*bank\s+(\d)\s+(\$[0-9A-F]{4}-\$[0-9A-F]{4})\.[^*]*\*/\s*', txt)
    if m:
        body = txt[m.end():].strip()
        return '/* %s (bank %s %s) */\n%s' % (m.group(1), m.group(2), m.group(3), body)
    return txt.strip()


def find_local_decls(txt):
    decl = set()
    for m_d in re.finditer(r'\b(?:u?int(?:8|16|32)_t|int|unsigned|char|bool|long)\s+([^;(){}\n]+)', txt):
        for part in m_d.group(1).split(','):
            m_id = re.match(r'^\s*\*?\s*([A-Za-z_]\w*)', part)
            if m_id:
                decl.add(m_id.group(1))
    return decl


def polls_ppustatus(txt):
    """True if the routine reads $2002 inside a loop or uses its return value in a branch."""
    if '0x2002' not in txt:
        return False
    for line in txt.splitlines():
        if '0x2002' in line:
            s = line.strip()
            # Plain latch reset `(void)bus_read(m, 0x2002);` or standalone `bus_read(m, 0x2002);` is NOT a poll
            if re.match(r'^(?:\(void\)\s*)?bus_read\s*\(\s*m\s*,\s*0x2002\s*\)\s*;$', s):
                continue
            return True
    return False


def has_hw_io(txt):
    if re.search(r'\b(?:bus_write|far_call|jump_to|m6_call)\s*\(', txt):
        return True
    for m_br in re.finditer(r'\bbus_read\s*\([^,)]*,\s*([^)]+)\)', txt):
        expr = m_br.group(1)
        if any(hw in expr for hw in ('0x200', '0x400', '0x401')):
            return True
    return False


def collect_ram_defines(extra_texts=()):
    """Return ordered list of (name, addr) from btdd-decomp/src/ram.inc + historical btdd.meta + unknown_XXXX."""
    m6_test.ram_lines()
    m6_test.historical_ram_names()
    defs = {}
    for nm, addr, _, _, _ in m6_test.ram_names():
        defs[nm] = addr
    meta = os.path.join(REPO, 'meta', 'btdd.meta')
    if os.path.isfile(meta):
        for nm, addr, _, _, _ in m6_test.ram_names(meta):
            defs.setdefault(nm, addr)
    for nm, addr in m6_test.historical_ram_names():
        defs.setdefault(nm, addr)
    for txt in extra_texts:
        for m_u in re.finditer(r'\b(unknown_([0-9a-fA-F]{4}))\b', txt):
            nm = m_u.group(1)
            addr = int(m_u.group(2), 16)
            if addr < 0x800:
                defs.setdefault(nm, addr)
    return sorted(defs.items(), key=lambda kv: (kv[1], kv[0]))


def export_all(out_dir=OUT_DIR):
    os.makedirs(out_dir, exist_ok=True)
    rom_prg = open(m6_test.ROM, 'rb').read()[16:] if os.path.isfile(m6_test.ROM) else None
    passing = m6_test.passing_keys()
    all_routs = m6_pick.routines()
    entries = m6_pick.entries()
    all_texts = []
    for r in all_routs:
        if (r['bank'], r['start']) in passing:
            p = m6_test.private_file(r['name'], r['bank'], start=r['start'])
            if p and os.path.isfile(p):
                all_texts.append(open(p, encoding='utf-8', errors='replace').read())
    ram_defs = collect_ram_defines(all_texts)
    ram_map = dict(ram_defs)
    ram_syms = set(ram_map.keys())

    # Discover optional hand-written hardware-shell modules in private/m6/shell/*.c
    shell_dir = os.path.join(m6_test.PRIVATE, 'shell')
    shell_files = []  # (path, bank, set_of_addrs, defined_syms, text)
    shell_by_key = {}
    extra_hooks = []  # (bank, addr, flag_str, sym, est_cycles)
    if os.path.isdir(shell_dir):
        for fn in sorted(os.listdir(shell_dir)):
            if not fn.endswith('.c'):
                continue
            sp = os.path.join(shell_dir, fn)
            stxt = open(sp, encoding='utf-8', errors='replace').read()
            m_sh = re.match(r'/\*\s*M15_SHELL:\s*bank\s+(\d+)\s*(?:(LIVE|GAMEPLAY)\b)?([$\s0-9A-Fa-f]*)\*/', stxt)
            if not m_sh:
                continue
            sbank = int(m_sh.group(1))
            sflag = m_sh.group(2) or ''
            saddrs = [int(x, 16) for x in re.findall(r'\$([0-9A-Fa-f]{4})', m_sh.group(3))]
            sdefs = set(re.findall(r'^\s*void\s+(b\d+_[A-Za-z_]\w*)\s*\(\s*M6\s*\*', stxt, re.M))
            shell_files.append((sp, sbank, set(saddrs), sdefs, stxt))
            for sa in saddrs:
                shell_by_key[(sbank, sa)] = (sp, sdefs, sflag)
            for m_hk in re.finditer(r'/\*\s*M15_HOOK:\s*bank\s+(\d+)\s+(LIVE|GAMEPLAY)\s+([^*/]+)\*/', stxt):
                hbank = int(m_hk.group(1))
                hmode = m_hk.group(2)
                for h_addr, h_sym, h_est in re.findall(r'\$([0-9A-Fa-f]{4})=(b\d+_[A-Za-z_]\w*)(?::(\d+))?', m_hk.group(3)):
                    extra_hooks.append((hbank, int(h_addr, 16), hmode, h_sym, int(h_est) if h_est else 120))

    # 1. Write src/game/m15.h
    m15_h = """/* M15 standalone native C game engine public API (Pond to Pavement).
 *
 * Compiles all 8 PRG banks of verified C routines directly into the game executable with zero ROM data
 * (graphics, music, text, and tables are read from the player's own ROM at run time). */
#ifndef BTDD_M15_H
#define BTDD_M15_H
#include "nes/nes.h"
#include <stdint.h>

/* Attach / detach the native M15 C engine on a Nes instance (safe across multiple Nes instances,
 * M8 save states/rewind, M7 mods, M10 HD packs, and M13 rollback netplay). */
void m15_attach(Nes *nes);
void m15_detach(Nes *nes);
int m15_is_attached(const Nes *nes);

/* Modes: 0 = reviewed pure paths only, 1 = all reviewed paths (default). Counts below describe linkage. */
void m15_set_mode(int mode);
/* Optional 64 KB watch map of addresses owned by active M7 logic mods (M15 defers C->C calls on non-zero entries). */
void m15_set_mod_watch(const uint8_t *pc_map);

/* Introspection / telemetry for launcher, tests, and HUD/logs. */
int m15_routine_count(void);
int m15_total_routines(void);
int m15_pure_count(void);
void m15_get_stats(uint64_t *c_calls, uint64_t *far_calls);
void m15_reset_stats(void);

#endif
"""
    write_if_changed(os.path.join(out_dir, 'm15.h'), m15_h)

    # 2. Write src/game/m15_api.h
    m15_api_h = """/* Internal M15 C game-engine routine contract (compatible with M6 lifted routines). */
#ifndef BTDD_M15_API_H
#define BTDD_M15_API_H
#include <stdbool.h>
#include <stdint.h>

typedef struct M6 {
    uint8_t a, x, y;
    uint8_t c, z, n, v;
    uint8_t *ram; /* 2 KB NES internal RAM ($0000-$07FF) */
    void *ctx;    /* host Nes* instance */
} M6;

#define RAM(addr) (m->ram[(addr) & 0x7FFu])

uint8_t bus_read(M6 *m, uint16_t addr);
void bus_write(M6 *m, uint16_t addr, uint8_t value);
void far_call(M6 *m, uint8_t bank_index, uint8_t slot);
void jump_to(M6 *m, uint16_t target);
void m6_call(M6 *m, uint16_t addr);
uint8_t m15_get_s(M6 *m);
uint8_t m15_rom_read(M6 *m, uint8_t bank, uint16_t addr);
void m15_delay_cycles(M6 *m, int cycles);
int m15_call_if_watched(M6 *m, uint16_t addr);

#define M15_FLAG_HAS_C         0x01u
#define M15_FLAG_PURE          0x02u
#define M15_FLAG_POLLS_2002    0x04u
#define M15_FLAG_SHELL         0x08u
#define M15_FLAG_LIVE_SAFE     0x10u
#define M15_FLAG_GAMEPLAY_SAFE 0x20u

typedef void (*M15Fn)(M6 *m);

typedef struct M15RoutInfo {
    uint8_t bank;
    uint16_t start;
    uint16_t end;
    uint8_t flags;
    uint16_t est_cycles;
    const char *name;
    M15Fn fn;
} M15RoutInfo;

extern const M15RoutInfo m15_routs[];
extern const int m15_rout_count;
extern const M15RoutInfo m15_extra_hooks[];
extern const int m15_extra_hook_count;

#endif
"""
    write_if_changed(os.path.join(out_dir, 'm15_api.h'), m15_api_h)

    # 3. Write src/game/m15_ram.h
    ram_lines = [
        '/* M15 RAM address constants (derived from meta/btdd.meta; contains no ROM data). */',
        '#ifndef BTDD_M15_RAM_H',
        '#define BTDD_M15_RAM_H',
        '',
    ]
    for nm, addr in ram_defs:
        ram_lines.append('#define %-40s 0x%04Xu' % (nm, addr))
    ram_lines += ['', '#endif', '']
    write_if_changed(os.path.join(out_dir, 'm15_ram.h'), '\n'.join(ram_lines))
    # Build canonical RAM address -> name directly from btdd.meta / src/ram.inc (never from
    # alphabetically-sorted ram_defs, where stale historical aliases would overwrite 200+ canonical names).
    addr_to_ram_name = {addr: nm for nm, addr, _, _, _ in m6_test.ram_names() if addr < 0x0800}
    # Map every historical RAM alias in m15_ram.h -> its canonical src/ram.inc name so exported C
    # contains zero stale RAM aliases while legacy private/m6/*.c lifts remain compatible on input.
    alias_to_canon = {
        nm: addr_to_ram_name[addr]
        for nm, addr in ram_defs
        if addr < 0x0800 and addr in addr_to_ram_name and nm != addr_to_ram_name[addr]
    }
    alias_tok_re = (
        re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|\b(' +
                   '|'.join(re.escape(k) for k in sorted(alias_to_canon, key=len, reverse=True)) +
                   r')\b', re.S)
        if alias_to_canon else None
    )

    def normalize_ram_aliases(code_txt, local_decls):
        if not alias_tok_re:
            return code_txt
        def _sub(m_tok):
            nm = m_tok.group(1)
            if not nm or nm in local_decls:
                return m_tok.group(0)
            canon = alias_to_canon[nm]
            if canon in local_decls:
                return m_tok.group(0)
            return canon
        return alias_tok_re.sub(_sub, code_txt)

    # Pre-pass: compute transitive LIVE_SAFE across all 8 banks so on_m15_hook never enters a C routine
    # that could spin inside cpu_call() waiting for a PPU scanline/VBlank/NMI.
    # A routine is locally live-safe iff:
    #   - it does not poll $2002,
    #   - it does not call jump_to() or m6_call() (which fall back to non-PPU-stepping cpu_call),
    #   - it does not call an undefined (non-C) intra-bank callee,
    #   - it does not call far_call() with dynamic (non-constant) args or to a non-live-safe target,
    #   - it does not busy-wait on an NMI counter (e.g. irq_frame_counter / game_timer loop).
    bank_addr_to_c = {}
    bank_name_to_addr = {}
    for bank in range(8):
        brouts = [r for r in all_routs if r['bank'] == bank]
        nm2a = {}
        a2c = {}
        for r in brouts:
            nm2a[r['name']] = r['start']
            if (bank, r['start']) in passing:
                p = m6_test.private_file(r['name'], bank, start=r['start'])
                if p and os.path.isfile(p):
                    a2c[r['start']] = (r['name'], p)
        for (b, a), nm in entries.items():
            if b == bank:
                nm2a.setdefault(nm, a)
        bank_name_to_addr[bank] = nm2a
        bank_addr_to_c[bank] = a2c

    # Collect extra helper symbols defined inside shell modules or M6 files (e.g. b6_e_811b, b0_e_8b94)
    bank_extra_defs = {b: {} for b in range(8)}  # bank -> {addr: sym}
    for _, sbank, _, sdefs, _ in shell_files:
        for sd in sdefs:
            m_ex = re.match(r'^b%d_(?:e|sub|loc|code)_([0-9a-fA-F]{4})$' % sbank, sd)
            if m_ex:
                ex_addr = int(m_ex.group(1), 16)
                if (sbank, ex_addr) not in shell_by_key:
                    bank_extra_defs[sbank][ex_addr] = sd
    for bank in range(8):
        for _, p in bank_addr_to_c[bank].values():
            ptxt = open(p, encoding='utf-8', errors='replace').read()
            for sd in re.findall(r'^\s*void\s+(b%d_[A-Za-z_]\w*)\s*\(\s*M6\s*\*' % bank, ptxt, re.M):
                m_ex = re.match(r'^b%d_(?:e|sub|loc|code)_([0-9a-fA-F]{4})$' % bank, sd)
                if m_ex:
                    bank_extra_defs[bank][int(m_ex.group(1), 16)] = sd

    live_safe = {}     # (bank, addr) -> bool (safe on any scanline, incl. title & pre-Sprite-0)
    gameplay_safe = {} # (bank, addr) -> bool (pure RAM/ROM incl. loops; safe post-Sprite-0 in gameplay)
    live_deps = {}     # (bank, addr) -> list of (bank, addr)
    for bank in range(8):
        brouts = [r for r in all_routs if r['bank'] == bank]
        a2c = bank_addr_to_c[bank]
        nm2a = bank_name_to_addr[bank]
        ex_defs = bank_extra_defs[bank]
        for r in brouts:
            key = (bank, r['start'])
            if key in shell_by_key:
                _, _, sflag = shell_by_key[key]
                # Bank 3 SFX channel queue ($800C/$800F/$8012/$8015) is pure straight-line RAM+ROM (LIVE_SAFE).
                # Bank 5 nametable prep (b5_sub_9f08) is cycle-instrumented pure RAM+ROM (GAMEPLAY_SAFE).
                # Bank 5 VRAM blitter ($80EA) and Bank 3 PCM drums are VBlank/APU-timed (not hooked in live play).
                is_sfx_q = (sflag == 'LIVE') or (bank == 3 and r['start'] in (0x800C, 0x800F, 0x8012, 0x8015))
                is_b3_music = (bank == 3 and r['start'] in (0x8006, 0x8CC8, 0x8CFB, 0x8D58, 0x8DBB, 0x8DDF, 0x8DE4, 0x8EC8, 0x8F55))
                is_nt_prep = (bank == 5 and r['start'] == 0x9F08)
                is_b5_floor = (bank == 5 and r['start'] in (0xB501, 0xB5EC, 0xB66E))
                # Only $80D9 (render_all_entities_oam) is a JSR-callable entry; $809D/$85D8/$8897/$889A/$894D
                # are internal JMP targets inside the OAM loop and must never be hooked via on_m15_hook!
                is_b6_oam = (bank == 6 and r['start'] == 0x80D9)
                live_safe[key] = is_sfx_q
                gameplay_safe[key] = is_sfx_q or (sflag == 'GAMEPLAY') or is_b3_music or is_nt_prep or is_b5_floor or is_b6_oam
                live_deps[key] = []
            elif r['start'] in a2c:
                rname, p = a2c[r['start']]
                txt = open(p, encoding='utf-8', errors='replace').read()
                txt_code = re.sub(r'//[^\n]*|/\*.*?\*/', ' ', txt, flags=re.S)
                # Never mark PPU-register/VBlank-timing, APU-PCM, dynamic jump_to/m6_call, or cycle-delay loops
                # (b0:$FFEB delay_xy, b6:$9A54 title palette fade) as live-safe or gameplay-safe.
                is_fixed_loop = (bank == 0 and r['start'] == 0x8609)
                has_var_loop = (not is_fixed_loop) and bool(re.search(r'\b(while|for|do)\b', txt_code))
                has_exact_delay = 'm15_delay_cycles(' in txt_code
                is_pure_delay = has_var_loop and ('RAM(' not in txt_code and 'bus_write(' not in txt_code and 'm->ram[' not in txt_code)
                # Bank 3 stream opcode handlers ($909A..$93D2) are JMP ($0040) targets inside $8CC8, not JSR routines
                # (except helper subroutines $910F, $9217, $925B which are JSR'd). Never hook JMP targets via on_m15_hook.
                is_b3_jmp_op = (bank == 3 and 0x909A <= r['start'] <= 0x93D2 and r['start'] not in (0x910F, 0x9217, 0x925B))
                # Bank 6 $80AD..$80CE, $869D, $87E3 are internal JMP targets of render_all_entities_oam ($80D9 -> $811B),
                # never standalone JSR/RTS routines; $FD45 uses RNG timing across VBlank.
                is_b6_internal_jmp = (bank == 6 and (0x80AD <= r['start'] <= 0x80CE or r['start'] in (0x869D, 0x87E3, 0xFD45)))
                is_exact_contract_loop = key in ((0, 0xFFEB), (6, 0x813D), (6, 0x81EB))
                is_delay_loop = is_pure_delay or is_b3_jmp_op or is_b6_internal_jmp or (bank == 6 and r['start'] == 0x9A54)
                # Check if any jump_to/m6_call targets something OTHER than a 1-byte RTS (0x60) or a compiled C routine/helper
                has_non_rts_jt = False
                deps = []
                for fn_jt, arg_jt in re.findall(r'\b(jump_to|m6_call)\s*\(\s*m\s*,\s*([^)]+)\)', txt_code):
                    arg_jt = arg_jt.strip()
                    if fn_jt == 'jump_to' and re.match(r'^0x[0-9a-fA-F]+$', arg_jt):
                        ta_jt = int(arg_jt, 16)
                        if rom_prg is not None and ta_jt >= 0x8000 and rom_prg[bank * 0x8000 + (ta_jt - 0x8000)] == 0x60:
                            continue
                        if ta_jt in a2c or (bank, ta_jt) in shell_by_key:
                            deps.append((bank, ta_jt))
                            continue
                        if ta_jt in ex_defs:
                            continue
                    has_non_rts_jt = True
                    break
                base_bad = (polls_ppustatus(txt_code) or is_delay_loop or has_non_rts_jt or
                            any(hw in txt_code for hw in ('0x2000', '0x2001', '0x2002', '0x2003', '0x2004', '0x2005', '0x2006', '0x2007',
                                                          '0x4014', '0x4011', '0x4016', '0x4017', '0xFFB', '0xFFC')))
                bad = base_bad or has_var_loop
                # Only allow variable-cycle loops in GAMEPLAY_SAFE when explicitly instrumented or covered by an exact contract
                gp_bad = base_bad or (has_var_loop and not has_exact_delay and not is_exact_contract_loop)
                # Resolve constant far_call(m, y, x) targets (e.g. `x = 0x12; y = 0x05; far_call(m, y, x)` or `m->y = ...`)
                if not gp_bad and 'far_call' in txt_code:
                    fc_calls = list(re.finditer(r'\bfar_call\s*\(\s*m\s*,\s*([^,)]+)\s*,\s*([^)]+)\)', txt_code))
                    for mf in fc_calls:
                        b_arg = mf.group(1).strip()
                        s_arg = mf.group(2).strip()
                        b_val = None
                        s_val = None
                        if re.match(r'^(?:0x[0-9a-fA-F]+|\d+)$', b_arg):
                            b_val = int(b_arg, 0)
                        elif re.match(r'^(?:m->)?[A-Za-z_]\w*$', b_arg):
                            m_as = list(re.finditer(r'(?<![A-Za-z0-9_])%s\s*=\s*(0x[0-9a-fA-F]+|\d+)\s*;' % re.escape(b_arg), txt_code[:mf.start()]))
                            if m_as:
                                b_val = int(m_as[-1].group(1), 0)
                        if re.match(r'^(?:0x[0-9a-fA-F]+|\d+)$', s_arg):
                            s_val = int(s_arg, 0)
                        elif re.match(r'^(?:m->)?[A-Za-z_]\w*$', s_arg):
                            m_as = list(re.finditer(r'(?<![A-Za-z0-9_])%s\s*=\s*(0x[0-9a-fA-F]+|\d+)\s*;' % re.escape(s_arg), txt_code[:mf.start()]))
                            if m_as:
                                s_val = int(m_as[-1].group(1), 0)
                        if b_val is None or s_val is None or b_val >= 0x18 or s_val >= 0x80:
                            bad = True
                            gp_bad = True
                            break
                        tb = b_val & 7
                        ta = 0x8000 | s_val
                        if ta not in bank_addr_to_c[tb] and (tb, ta) not in shell_by_key:
                            bad = True
                            gp_bad = True
                            break
                        deps.append((tb, ta))
                decls = find_local_decls(txt_code)
                for nm in re.findall(r'\b([A-Za-z_]\w*)\s*\(\s*m\s*\)', txt_code):
                    if nm in RESERVED or nm in ram_syms or nm in decls:
                        continue
                    ta = nm2a.get(nm)
                    if ta is None:
                        m_syn = re.match(r'^(?:code|sub|loc|unk|unknown|e)_([0-9a-fA-F]{4})$', nm)
                        if m_syn:
                            ta = int(m_syn.group(1), 16)
                    is_rts = (ta is not None and rom_prg is not None and ta >= 0x8000 and
                              rom_prg[bank * 0x8000 + (ta - 0x8000)] == 0x60)
                    if is_rts:
                        continue
                    if ta is not None and (ta in a2c or (bank, ta) in shell_by_key):
                        deps.append((bank, ta))
                    elif ta is not None and ta in ex_defs:
                        continue
                    else:
                        bad = True
                        gp_bad = True
                live_safe[key] = not bad
                gameplay_safe[key] = not gp_bad
                live_deps[key] = deps
            else:
                live_safe[key] = False
                gameplay_safe[key] = False
                live_deps[key] = []

    changed = True
    while changed:
        changed = False
        for key, ok in list(live_safe.items()):
            if ok:
                for dep in live_deps[key]:
                    if not live_safe.get(dep, False):
                        live_safe[key] = False
                        changed = True
                        break
        for key, ok in list(gameplay_safe.items()):
            if ok:
                for dep in live_deps[key]:
                    if not gameplay_safe.get(dep, False):
                        gameplay_safe[key] = False
                        changed = True
                        break

    # 4. Generate src/game/bank0.c .. src/game/bank7.c and collect dispatch rows
    dispatch_decls = []
    dispatch_rows = []
    total_c = 0
    total_pure = 0
    total_live = 0
    total_gp = 0

    for bank in range(8):
        brouts = [r for r in all_routs if r['bank'] == bank]
        name_to_addr = {}
        addr_to_c = {}
        for r in brouts:
            name_to_addr[r['name']] = r['start']
            if (bank, r['start']) in passing:
                p = m6_test.private_file(r['name'], bank, start=r['start'])
                if p and os.path.isfile(p):
                    addr_to_c[r['start']] = (r['name'], p)
        for (b, a), nm in entries.items():
            if b == bank:
                name_to_addr.setdefault(nm, a)

        # Compute transitive purity and transitive $2002-polling per bank (resolved by address so renames never drop pure!)
        local_pure = {}
        local_polls = {}
        local_callees = {}
        for r in brouts:
            if r['start'] not in addr_to_c:
                continue
            rname, p = addr_to_c[r['start']]
            txt = open(p, encoding='utf-8', errors='replace').read()
            txt_code = re.sub(r'//[^\n]*|/\*.*?\*/', ' ', txt, flags=re.S)
            local_pure[rname] = not has_hw_io(txt_code)
            local_polls[rname] = polls_ppustatus(txt_code)
            decls = find_local_decls(txt_code)
            c_used = []
            for nm in re.findall(r'\b([A-Za-z_]\w*)\s*\(\s*m\s*\)', txt_code):
                if nm in RESERVED or nm in ram_syms or nm in decls:
                    continue
                resolved = nm
                if nm not in local_pure:
                    ta = name_to_addr.get(nm)
                    if ta is None:
                        m_syn = re.match(r'^(?:code|sub|loc|unk|unknown|e)_([0-9a-fA-F]{4})$', nm)
                        if m_syn:
                            ta = int(m_syn.group(1), 16)
                    if ta is not None and ta in addr_to_c:
                        resolved = addr_to_c[ta][0]
                c_used.append(resolved)
            local_callees[rname] = c_used

        changed = True
        while changed:
            changed = False
            for rname in list(local_pure.keys()):
                if local_pure[rname]:
                    for cn in local_callees[rname]:
                        if not local_pure.get(cn, False):
                            local_pure[rname] = False
                            changed = True
                            break
                if not local_polls[rname]:
                    for cn in local_callees[rname]:
                        if local_polls.get(cn, False):
                            local_polls[rname] = True
                            changed = True
                            break

        # Collect all defined symbols & called symbols in this bank
        defined_syms = set()
        called_syms = {}  # raw_name -> addr
        rout_bodies = []  # (r, sym, raw_name, clean_body, callees_used, decls)

        for r in brouts:
            sym = 'b%d_%s' % (bank, r['name'])
            est_cyc = compute_routine_cycles(rom_prg, bank, r['start'], r['end'])
            if (bank, r['start']) in shell_by_key:
                _, sdefs, _ = shell_by_key[(bank, r['start'])]
                flags = 0x01 | 0x08
                if live_safe.get((bank, r['start']), False):
                    flags |= 0x10
                    total_live += 1
                if gameplay_safe.get((bank, r['start']), False):
                    flags |= 0x20
                    total_gp += 1
                total_c += 1
                # Rename-proof shell matching: prefer current btdd.meta name, fall back to legacy b<N>_(sub|loc)_<addr>
                shell_sym = None
                if sym in sdefs:
                    shell_sym = sym
                else:
                    for pref in ('sub', 'loc', 'code', 'e'):
                        cand = 'b%d_%s_%04x' % (bank, pref, r['start'])
                        if cand in sdefs:
                            shell_sym = cand
                            break
                if shell_sym is not None:
                    defined_syms.add(r['name'])
                    defined_syms.add(shell_sym[3:])
                    dispatch_decls.append('void %s(M6 *m);' % shell_sym)
                    dispatch_rows.append('    { %d, 0x%04Xu, 0x%04Xu, 0x%02Xu, %u, "%s", %s },' % (
                        bank, r['start'], r['end'], flags, est_cyc, r['name'], shell_sym))
                else:
                    dispatch_rows.append('    { %d, 0x%04Xu, 0x%04Xu, 0x%02Xu, %u, "%s", NULL },' % (
                        bank, r['start'], r['end'], flags, est_cyc, r['name']))
            elif r['start'] in addr_to_c:
                rname, p = addr_to_c[r['start']]
                defined_syms.add(rname)
                txt = open(p, encoding='utf-8', errors='replace').read()
                decls = find_local_decls(txt)
                callees_used = set()
                for nm in re.findall(r'\b([A-Za-z_]\w*)\s*\(\s*m\s*\)', txt):
                    if nm in RESERVED or nm in decls or nm in ram_syms:
                        continue
                    callees_used.add(nm)
                    if nm not in called_syms:
                        addr_n = name_to_addr.get(nm)
                        if addr_n is None:
                            m_syn = re.match(r'^(?:code|sub|loc|unk|unknown|e)_([0-9a-fA-F]{4})$', nm)
                            if m_syn:
                                addr_n = int(m_syn.group(1), 16)
                        if addr_n is not None:
                            called_syms[nm] = addr_n

                clean = strip_private_header(txt)
                # Rename `void routine(M6 *m)` -> `void b<N>_<name>(M6 *m)`
                clean = re.sub(r'\bvoid\s+routine\s*\(', 'void %s(' % sym, clean, count=1)
                # Allow M7 logic mods hooking directly-called Bank 0 routines (e.g. mod_wideplay) to intercept M15 C
                if bank == 0 and r['start'] in (0x9C89, 0x91BA, 0xA3F8, 0xA8C9, 0xBEAE, 0xD938, 0xDF41, 0xE5BB, 0xEFD8, 0xF07D, 0xF204, 0xF32D, 0xF5CE) and 'm15_call_if_watched' not in clean:
                    if r['start'] in (0x9C89, 0xBEAE, 0xDF41, 0xF204, 0xF32D, 0xF5CE):
                        clean = re.sub(r'(unsigned sum;\s*\n)', r'\1    if (m15_call_if_watched(m, 0x%04Xu))\n        return;\n' % r['start'], clean, count=1)
                    elif r['start'] in (0x91BA, 0xA8C9):
                        clean = re.sub(r'(\{\s*\n)', r'\1    if (m15_call_if_watched(m, 0x%04Xu))\n        return;\n' % r['start'], clean, count=1)
                    elif r['start'] in (0xD938, 0xF07D):
                        clean = re.sub(r'(uint8_t (?:val|v);\s*\n)', r'\1    if (m15_call_if_watched(m, 0x%04Xu))\n        return;\n' % r['start'], clean, count=1)
                    elif r['start'] in (0xA3F8, 0xE5BB, 0xEFD8):
                        clean = re.sub(r'(uint8_t a[^\n]*;\s*\n)', r'\1    if (m15_call_if_watched(m, 0x%04Xu))\n        return;\n' % r['start'], clean, count=1)
                # Normalize any legacy 1-arg bus_read(addr) -> bus_read(m, addr)
                clean = re.sub(r'\bbus_read\s*\(\s*(?!m\s*,)', 'bus_read(m, ', clean)
                # Replace constant jump_to(m, 0xXXXX) targeting a 1-byte RTS (0x60) or a compiled C routine/helper in this bank
                def _repl_const_jt(m_jt):
                    ta_jt = int(m_jt.group(1), 16)
                    if rom_prg is not None and ta_jt >= 0x8000 and rom_prg[bank * 0x8000 + (ta_jt - 0x8000)] == 0x60:
                        return '(void)m'
                    if ta_jt in addr_to_c:
                        tnm = addr_to_c[ta_jt][0]
                        called_syms.setdefault(tnm, ta_jt)
                        return 'b%d_%s(m)' % (bank, tnm)
                    if (bank, ta_jt) in shell_by_key:
                        for rr in brouts:
                            if rr['start'] == ta_jt:
                                called_syms.setdefault(rr['name'], ta_jt)
                                return 'b%d_%s(m)' % (bank, rr['name'])
                    if ta_jt in bank_extra_defs[bank]:
                        tsym = bank_extra_defs[bank][ta_jt]
                        called_syms.setdefault(tsym[3:], ta_jt)
                        return '%s(m)' % tsym
                    return m_jt.group(0)
                clean = re.sub(r'\bjump_to\s*\(\s*m\s*,\s*(0x[0-9a-fA-F]+)\s*\)', _repl_const_jt, clean)
                # Rewrite intra-bank callee calls `callee(m)` -> `b<N>_callee(m)`
                for cn in sorted(callees_used, key=len, reverse=True):
                    if cn in called_syms:
                        clean = re.sub(r'\b%s(?=\s*\(\s*m\s*\))' % re.escape(cn), 'b%d_%s' % (bank, cn), clean)
                # Normalize raw hex RAM(0xXXXXu) references and historical RAM aliases to canonical src/ram.inc names
                def _repl_ram_hex(m_rh):
                    ra = int(m_rh.group(1), 16)
                    rnm = addr_to_ram_name.get(ra)
                    if rnm and rnm not in decls:
                        return 'RAM(%s' % rnm
                    return m_rh.group(0)
                clean = re.sub(r'\bRAM\(0x([0-9a-fA-F]{1,4})u?\b', _repl_ram_hex, clean)
                clean = normalize_ram_aliases(clean, decls)
                # The final ADC's V survives DEX and RTS. Keep the live-out in the lift,
                # where both operands are still available. Fail closed on lift changes.
                if (bank, r['start']) == (0, 0x8609) and 'm->v' not in clean:
                    anchor = 'tmp = RAM(game_timer);\n        sum = (unsigned)a + tmp + c;'
                    pos = clean.rfind(anchor)
                    if pos < 0 or 'RAM((uint8_t)(rng_state + x)) = a;' not in clean[pos:]:
                        raise ValueError('Review b0:$8609 overflow flag before exporting M15')
                    pos += len(anchor)
                    clean = clean[:pos] + '\n        m->v = (uint8_t)((~(a ^ tmp) & (a ^ sum) & 0x80u) != 0);' + clean[pos:]
                # Check for any local variable colliding with a RAM macro name
                colliding = sorted(decls & ram_syms)
                rout_bodies.append((r, sym, rname, clean, colliding))

                flags = 0x01
                if local_pure.get(rname, False):
                    flags |= 0x02
                    total_pure += 1
                if local_polls.get(rname, False):
                    flags |= 0x04
                if live_safe.get((bank, r['start']), False):
                    flags |= 0x10
                    total_live += 1
                if gameplay_safe.get((bank, r['start']), False):
                    flags |= 0x20
                    total_gp += 1
                total_c += 1
                dispatch_decls.append('void %s(M6 *m);' % sym)
                dispatch_rows.append('    { %d, 0x%04Xu, 0x%04Xu, 0x%02Xu, %u, "%s", %s },' % (
                    bank, r['start'], r['end'], flags, est_cyc, rname, sym))
            else:
                dispatch_rows.append('    { %d, 0x%04Xu, 0x%04Xu, 0x00u, %u, "%s", NULL },' % (
                    bank, r['start'], r['end'], est_cyc, r['name']))

        # Build bank<N>.c
        blines = [
            '/* M15 Bank %d native C routines (generated from verified M6 C; contains no ROM data). */' % bank,
            '#include "m15_api.h"',
            '#include "m15_ram.h"',
            '',
            '#if defined(__clang__)',
            '#pragma clang diagnostic ignored "-Wunused-variable"',
            '#pragma clang diagnostic ignored "-Wunused-parameter"',
            '#pragma clang diagnostic ignored "-Wunused-label"',
            '#pragma clang diagnostic ignored "-Wunused-but-set-variable"',
            '#pragma clang diagnostic ignored "-Wsign-compare"',
            '#pragma clang diagnostic ignored "-Wbitwise-op-parentheses"',
            '#elif defined(__GNUC__)',
            '#pragma GCC diagnostic ignored "-Wunused-variable"',
            '#pragma GCC diagnostic ignored "-Wunused-parameter"',
            '#pragma GCC diagnostic ignored "-Wunused-label"',
            '#pragma GCC diagnostic ignored "-Wunused-but-set-variable"',
            '#pragma GCC diagnostic ignored "-Wsign-compare"',
            '#pragma GCC diagnostic ignored "-Wparentheses"',
            '#pragma GCC diagnostic ignored "-Wtype-limits"',
            '#elif defined(_MSC_VER)',
            '#pragma warning(disable: 4100 4101 4102 4189 4244 4245 4310 4702)',
            '#endif',
            '',
            '/* Forward declarations for all routines in bank %d */' % bank,
        ]
        all_bank_syms = sorted({('b%d_%s' % (bank, nm)) for nm in defined_syms} |
                               {('b%d_%s' % (bank, nm)) for nm in called_syms})
        for s in all_bank_syms:
            blines.append('void %s(M6 *m);' % s)
        blines.append('')

        # Fallback stubs for any called symbol in this bank not defined in C (or alias forwarding)
        addr_to_shell_sym = {}
        for r in brouts:
            if (bank, r['start']) in shell_by_key:
                _, sdefs, _ = shell_by_key[(bank, r['start'])]
                ssym = 'b%d_%s' % (bank, r['name'])
                if ssym in sdefs:
                    addr_to_shell_sym[r['start']] = ssym
                else:
                    for pref in ('sub', 'loc', 'code', 'e'):
                        cand = 'b%d_%s_%04x' % (bank, pref, r['start'])
                        if cand in sdefs:
                            addr_to_shell_sym[r['start']] = cand
                            break
        # Also scan shell modules in this bank for calls to b<N>_<name>(m) so legacy names (e.g. b0_sub_89ad)
        # automatically get forwarding aliases when btdd-decomp renames them!
        for _, sbank, _, sdefs, stxt in shell_files:
            if sbank != bank:
                continue
            for sd in sdefs:
                if sd.startswith('b%d_' % bank):
                    defined_syms.add(sd[3:])
            stxt_code = re.sub(r'//[^\n]*|/\*.*?\*/', ' ', stxt, flags=re.S)
            for m_sc in re.finditer(r'\bb%d_([A-Za-z_]\w*)\s*\(\s*m\s*\)' % bank, stxt_code):
                cnm = m_sc.group(1)
                if cnm in defined_syms or cnm in called_syms:
                    continue
                ta = name_to_addr.get(cnm)
                if ta is None:
                    m_syn = re.match(r'^(?:code|sub|loc|unk|unknown|e)_([0-9a-fA-F]{4})$', cnm)
                    if m_syn:
                        ta = int(m_syn.group(1), 16)
                if ta is not None:
                    called_syms[cnm] = ta
        for _, _, _, clean_body, _ in rout_bodies:
            for extra_def in re.findall(r'^\s*void\s+b%d_([A-Za-z_]\w*)\s*\(\s*M6\s*\*' % bank, clean_body, re.M):
                defined_syms.add(extra_def)
        # Refresh forward declarations to include any shell-discovered legacy aliases
        extra_decls = sorted({('b%d_%s' % (bank, nm)) for nm in called_syms} - set(all_bank_syms))
        if extra_decls:
            for s in extra_decls:
                blines.append('void %s(M6 *m);' % s)
            blines.append('')
        stub_count = 0
        for nm, ta in sorted(called_syms.items()):
            if nm not in defined_syms:
                if ta in addr_to_c:
                    target_sym = 'b%d_%s' % (bank, addr_to_c[ta][0])
                    blines.append('void b%d_%s(M6 *m) { %s(m); }' % (bank, nm, target_sym))
                elif ta in addr_to_shell_sym:
                    blines.append('void b%d_%s(M6 *m) { %s(m); }' % (bank, nm, addr_to_shell_sym[ta]))
                elif rom_prg is not None and ta >= 0x8000 and rom_prg[bank * 0x8000 + (ta - 0x8000)] == 0x60:
                    blines.append('void b%d_%s(M6 *m) { (void)m; }' % (bank, nm))
                else:
                    blines.append('void b%d_%s(M6 *m) { m6_call(m, 0x%04Xu); }' % (bank, nm, ta))
                stub_count += 1
        if stub_count:
            blines.append('')

        # Emit all M6 lifted routines for this bank
        for r, sym, rname, clean, colliding in rout_bodies:
            if colliding:
                for col in colliding:
                    blines.append('#undef %s' % col)
            blines.append(clean)
            if colliding:
                for col in colliding:
                    blines.append('#define %s 0x%04Xu' % (col, ram_map[col]))
            blines.append('')

        # Append any native C hardware-shell modules for this bank
        for sp, sbank, _, _, stxt in shell_files:
            if sbank != bank:
                continue
            # Strip #include "m6_api.h" and externs already in m15_api.h
            sbody = re.sub(r'^\s*#include\s+"m6_api\.h"\s*$', '', stxt, flags=re.M)
            sbody = re.sub(r'^\s*extern\s+(?:uint8_t|void)\s+m15_(?:get_s|rom_read|delay_cycles)\b[^;]*;\s*$', '', sbody, flags=re.M)
            sbody = re.sub(r'^\s*extern\s+void\s+b%d_[A-Za-z_]\w*\s*\([^)]*\);\s*$' % bank, '', sbody, flags=re.M)
            sbody = re.sub(r'\bRAM\(0x([0-9a-fA-F]{1,4})u?\b',
                           lambda m_rh: ('RAM(%s' % addr_to_ram_name[int(m_rh.group(1), 16)])
                           if int(m_rh.group(1), 16) in addr_to_ram_name else m_rh.group(0), sbody)
            shell_decls = set(re.findall(r'\b(?:uint8_t|uint16_t|int|unsigned|bool)\s+([A-Za-z_]\w*)\b', sbody))
            sbody = normalize_ram_aliases(sbody, shell_decls)
            blines.append('/* ---- Native C hardware shell (%s) ---- */' % os.path.basename(sp))
            blines.append(sbody.strip())
            blines.append('')

        write_if_changed(os.path.join(out_dir, 'bank%d.c' % bank), '\n'.join(blines))

    # 5. Write src/game/m15_dispatch.c
    extra_decls = []
    extra_rows = []
    seen_decl = set(dispatch_decls)
    for hbank, haddr, hmode, hsym, hest in extra_hooks:
        dline = 'void %s(M6 *m);' % hsym
        if dline not in seen_decl:
            extra_decls.append(dline)
            seen_decl.add(dline)
        hflags = 0x31 if hmode == 'LIVE' else 0x21
        extra_rows.append('    { %d, 0x%04Xu, 0x%04Xu, 0x%02Xu, %u, "%s", %s },' % (
            hbank, haddr, haddr, hflags, hest, hsym, hsym))
    if not extra_rows:
        extra_rows.append('    { 0, 0x0000u, 0x0000u, 0x00u, 0, "", NULL },')

    disp = [
        '/* M15 dispatch table across all 8 PRG banks (auto-generated by tools/m6/m15_export_game.py). */',
        '#include "m15_api.h"',
        '#include <stddef.h>',
        '',
    ] + dispatch_decls + extra_decls + [
        '',
        'const M15RoutInfo m15_routs[] = {',
    ] + dispatch_rows + [
        '};',
        'const int m15_rout_count = %d;' % len(dispatch_rows),
        '',
        'const M15RoutInfo m15_extra_hooks[] = {',
    ] + extra_rows + [
        '};',
        'const int m15_extra_hook_count = %d;' % len(extra_hooks),
        '',
    ]
    write_if_changed(os.path.join(out_dir, 'm15_dispatch.c'), '\n'.join(disp))

    print('Exported M15 src/game/: %d/%d routines in native C (%d live-safe, %d gameplay-safe, %d pure) across 8 banks' % (
        total_c, len(dispatch_rows), total_live, total_gp, total_pure))


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--out', default=OUT_DIR)
    a = ap.parse_args()
    export_all(a.out)


if __name__ == '__main__':
    main()
