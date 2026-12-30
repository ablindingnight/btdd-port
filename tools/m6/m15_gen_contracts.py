#!/usr/bin/env python3
"""m15_gen_contracts.py: generate mathematically exact, ROM-free M15 leaf contracts.

Reads carved routine extents from src/game/m15_dispatch.c and decodes the local USA NES ROM
to emit pure metadata descriptors (bank, start, end, base cycles, instruction count, indexed-read
page-cross checks, and exact N/Z/C/V live-out rules) into src/game/m15_leaf_contracts.inc.

ZERO ROM data bytes or instruction streams are emitted (verified by tools/release_audit.py).

Enforces all Carbon & Codex v0.5.0 guardrails:
  1. Single-span, RTS-only exits (0x60 at ri->end; no earlier RTS, no branches/JMP/JSR/BRK/RTI).
  2. No stack ops (PHA/PLA/PHP/PLP/TXS/TSX), no I/D flag ops, no PPU/APU/mapper I/O.
  3. Reads vs. stores/RMW page-cross distinction: only indexed READS add +1 on page cross;
     indexed STORES (STA abs,X|Y = 5) and indexed RMW (abs,X = 7) always pay unconditionally.
  4. Intra-routine write-forwarding safety: rejects indexed reads whose index register (X or Y)
     was modified earlier in the routine (unless statically known constant).
  5. Exact N/Z/C/V live-out: never assumes the C lift preserved dead flags; tracks exact last
     writer of N/Z, C, and V across the entire straight-line block.
"""
import argparse
import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
DEFAULT_ROM = REPO.parent / "Gamefiles" / "Battletoads-Double Dragon (USA).nes"

# Already hand-written in src/game/m15_exact.c (do not duplicate)
HANDWRITTEN = {
    (0, 0x83EB), (0, 0x84A6), (0, 0x8550), (0, 0x8609), (0, 0x8624),
    (0, 0x8F6A), (0, 0xA702), (0, 0xEE2D), (0, 0xFFEB),
    (3, 0x8C4A), (3, 0x910F),
    (6, 0x813D), (6, 0x81EB), (6, 0x81F7), (6, 0x9A09), (6, 0x9A21),
    (6, 0xA0A3), (6, 0xE59A),
}

# Opcode table: op -> (mnemonic, mode, length, base_cycles, page_cross_reg_or_None)
# Modes: imp, imm, zp, zpx, zpy, abs, abx, aby, ind, izx, izy, rel
OPS = {
    # Loads
    0xA9: ("LDA", "imm", 2, 2, None), 0xA5: ("LDA", "zp",  2, 3, None),
    0xB5: ("LDA", "zpx", 2, 4, None), 0xAD: ("LDA", "abs", 3, 4, None),
    0xBD: ("LDA", "abx", 3, 4, "X"),  0xB9: ("LDA", "aby", 3, 4, "Y"),
    0xA2: ("LDX", "imm", 2, 2, None), 0xA6: ("LDX", "zp",  2, 3, None),
    0xB6: ("LDX", "zpy", 2, 4, None), 0xAE: ("LDX", "abs", 3, 4, None),
    0xBE: ("LDX", "aby", 3, 4, "Y"),
    0xA0: ("LDY", "imm", 2, 2, None), 0xA4: ("LDY", "zp",  2, 3, None),
    0xB4: ("LDY", "zpx", 2, 4, None), 0xAC: ("LDY", "abs", 3, 4, None),
    0xBC: ("LDY", "abx", 3, 4, "X"),
    # Stores (indexed stores ALWAYS pay 5 cycles, no page-cross bonus)
    0x85: ("STA", "zp",  2, 3, None), 0x95: ("STA", "zpx", 2, 4, None),
    0x8D: ("STA", "abs", 3, 4, None), 0x9D: ("STA", "abx", 3, 5, None),
    0x99: ("STA", "aby", 3, 5, None),
    0x86: ("STX", "zp",  2, 3, None), 0x96: ("STX", "zpy", 2, 4, None),
    0x8E: ("STX", "abs", 3, 4, None),
    0x84: ("STY", "zp",  2, 3, None), 0x94: ("STY", "zpx", 2, 4, None),
    0x8C: ("STY", "abs", 3, 4, None),
    # Transfers
    0xAA: ("TAX", "imp", 1, 2, None), 0xA8: ("TAY", "imp", 1, 2, None),
    0x8A: ("TXA", "imp", 1, 2, None), 0x98: ("TYA", "imp", 1, 2, None),
    # Inc/Dec (indexed RMW ALWAYS pays 7 cycles)
    0xE8: ("INX", "imp", 1, 2, None), 0xC8: ("INY", "imp", 1, 2, None),
    0xCA: ("DEX", "imp", 1, 2, None), 0x88: ("DEY", "imp", 1, 2, None),
    0xE6: ("INC", "zp",  2, 5, None), 0xF6: ("INC", "zpx", 2, 6, None),
    0xEE: ("INC", "abs", 3, 6, None), 0xFE: ("INC", "abx", 3, 7, None),
    0xC6: ("DEC", "zp",  2, 5, None), 0xD6: ("DEC", "zpx", 2, 6, None),
    0xCE: ("DEC", "abs", 3, 6, None), 0xDE: ("DEC", "abx", 3, 7, None),
    # Logic (touch N/Z only, never C/V)
    0x09: ("ORA", "imm", 2, 2, None), 0x05: ("ORA", "zp",  2, 3, None),
    0x15: ("ORA", "zpx", 2, 4, None), 0x0D: ("ORA", "abs", 3, 4, None),
    0x1D: ("ORA", "abx", 3, 4, "X"),  0x19: ("ORA", "aby", 3, 4, "Y"),
    0x29: ("AND", "imm", 2, 2, None), 0x25: ("AND", "zp",  2, 3, None),
    0x35: ("AND", "zpx", 2, 4, None), 0x2D: ("AND", "abs", 3, 4, None),
    0x3D: ("AND", "abx", 3, 4, "X"),  0x39: ("AND", "aby", 3, 4, "Y"),
    0x49: ("EOR", "imm", 2, 2, None), 0x45: ("EOR", "zp",  2, 3, None),
    0x55: ("EOR", "zpx", 2, 4, None), 0x4D: ("EOR", "abs", 3, 4, None),
    0x5D: ("EOR", "abx", 3, 4, "X"),  0x59: ("EOR", "aby", 3, 4, "Y"),
    # Shifts (touch N/Z and C; indexed RMW always 7 cycles)
    0x0A: ("ASL", "acc", 1, 2, None), 0x06: ("ASL", "zp",  2, 5, None),
    0x16: ("ASL", "zpx", 2, 6, None), 0x0E: ("ASL", "abs", 3, 6, None),
    0x1E: ("ASL", "abx", 3, 7, None),
    0x4A: ("LSR", "acc", 1, 2, None), 0x46: ("LSR", "zp",  2, 5, None),
    0x56: ("LSR", "zpx", 2, 6, None), 0x4E: ("LSR", "abs", 3, 6, None),
    0x5E: ("LSR", "abx", 3, 7, None),
    0x2A: ("ROL", "acc", 1, 2, None), 0x26: ("ROL", "zp",  2, 5, None),
    0x36: ("ROL", "zpx", 2, 6, None), 0x2E: ("ROL", "abs", 3, 6, None),
    0x3E: ("ROL", "abx", 3, 7, None),
    0x6A: ("ROR", "acc", 1, 2, None), 0x66: ("ROR", "zp",  2, 5, None),
    0x76: ("ROR", "zpx", 2, 6, None), 0x6E: ("ROR", "abs", 3, 6, None),
    0x7E: ("ROR", "abx", 3, 7, None),
    # Arithmetic (touch N/Z, C, V)
    0x69: ("ADC", "imm", 2, 2, None), 0x65: ("ADC", "zp",  2, 3, None),
    0x75: ("ADC", "zpx", 2, 4, None), 0x6D: ("ADC", "abs", 3, 4, None),
    0x7D: ("ADC", "abx", 3, 4, "X"),  0x79: ("ADC", "aby", 3, 4, "Y"),
    0xE9: ("SBC", "imm", 2, 2, None), 0xE5: ("SBC", "zp",  2, 3, None),
    0xF5: ("SBC", "zpx", 2, 4, None), 0xED: ("SBC", "abs", 3, 4, None),
    0xFD: ("SBC", "abx", 3, 4, "X"),  0xF9: ("SBC", "aby", 3, 4, "Y"),
    # Flags & control
    0x18: ("CLC", "imp", 1, 2, None), 0x38: ("SEC", "imp", 1, 2, None),
    0xB8: ("CLV", "imp", 1, 2, None), 0xEA: ("NOP", "imp", 1, 2, None),
    0x60: ("RTS", "imp", 1, 6, None),
}

WRITES_MEM = {"STA", "STX", "STY", "INC", "DEC", "ASL", "LSR", "ROL", "ROR"}


def analyze_straight_leaf(rom_prg, bank, start, end):
    off = bank * 0x8000
    pc = start
    base_cyc = 0
    insns = 0
    pg_checks = []  # list of (reg_char, base_lo)
    # Track whether X or Y is still its entry value or a known constant
    reg_state = {"X": ("entry", None), "Y": ("entry", None)}
    nz_src = "NZ_LIFT"
    nz_arg = 0  # RAM addr for NZ_RAM if needed
    c_state = "untouched"  # untouched, 0, 1, dynamic
    v_state = "untouched"  # untouched, 0, dynamic
    last_mn = None

    while pc <= end:
        op = rom_prg[off + (pc - 0x8000)]
        info = OPS.get(op)
        if not info:
            return None, f"unsupported_op_{op:02X}"
        mn, mode, ln, cyc, pg_reg = info
        last_mn = mn
        if pc + ln - 1 > end:
            return None, "overruns_end"
        if mn == "RTS" and pc != end:
            return None, "early_rts"

        arg = 0
        if ln == 2:
            arg = rom_prg[off + (pc - 0x8000) + 1]
        elif ln == 3:
            arg = rom_prg[off + (pc - 0x8000) + 1] | (rom_prg[off + (pc - 0x8000) + 2] << 8)
            if 0x2000 <= arg < 0x8000:
                return None, "mmio"
            if mn in WRITES_MEM and mode != "acc" and arg >= 0x8000:
                return None, "mapper_write"
            if mode in ("abx", "aby") and arg < 0x2000 and arg + 255 >= 0x2000:
                return None, "indexed_mmio_risk"

        # Page-cross check (only for indexed READS)
        if pg_reg is not None:
            st, val = reg_state[pg_reg]
            if st == "entry":
                pg_checks.append((pg_reg, arg & 0xFF))
            elif st == "const":
                if ((arg & 0xFF) + val) >= 256:
                    cyc += 1
            else:
                return None, f"mutated_index_{pg_reg}"

        base_cyc += cyc
        insns += 1

        # Update index register tracking
        if mn == "LDX":
            reg_state["X"] = ("const", arg) if mode == "imm" else ("unknown", None)
        elif mn in ("TAX", "INX", "DEX"):
            if mn == "INX" and reg_state["X"][0] == "const":
                reg_state["X"] = ("const", (reg_state["X"][1] + 1) & 0xFF)
            elif mn == "DEX" and reg_state["X"][0] == "const":
                reg_state["X"] = ("const", (reg_state["X"][1] - 1) & 0xFF)
            else:
                reg_state["X"] = ("unknown", None)
        elif mn == "LDY":
            reg_state["Y"] = ("const", arg) if mode == "imm" else ("unknown", None)
        elif mn in ("TAY", "INY", "DEY"):
            if mn == "INY" and reg_state["Y"][0] == "const":
                reg_state["Y"] = ("const", (reg_state["Y"][1] + 1) & 0xFF)
            elif mn == "DEY" and reg_state["Y"][0] == "const":
                reg_state["Y"] = ("const", (reg_state["Y"][1] - 1) & 0xFF)
            else:
                reg_state["Y"] = ("unknown", None)

        # Update N/Z tracking
        if mn in ("LDA", "ORA", "AND", "EOR", "ADC", "SBC", "TXA", "TYA") or (mn in ("ASL", "LSR", "ROL", "ROR") and mode == "acc"):
            nz_src, nz_arg = "NZ_A", 0
        elif mn in ("LDX", "TAX", "INX", "DEX"):
            nz_src, nz_arg = "NZ_X", 0
        elif mn in ("LDY", "TAY", "INY", "DEY"):
            nz_src, nz_arg = "NZ_Y", 0
        elif mn in ("INC", "DEC", "ASL", "LSR", "ROL", "ROR") and mode != "acc":
            if mode == "zp":
                nz_src, nz_arg = "NZ_RAM", arg
            elif mode == "abs" and arg < 0x0800:
                nz_src, nz_arg = "NZ_RAM", arg
            elif mode == "zpx" and reg_state["X"][0] == "const":
                nz_src, nz_arg = "NZ_RAM", (arg + reg_state["X"][1]) & 0xFF
            elif mode == "abx" and arg < 0x0800 and reg_state["X"][0] == "entry":
                nz_src, nz_arg = "NZ_RAM_X", arg
            elif mode == "zpx" and reg_state["X"][0] == "entry":
                nz_src, nz_arg = "NZ_ZP_X", arg
            else:
                nz_src, nz_arg = "NZ_UNKNOWN", 0

        # Update C tracking
        if mn == "CLC":
            c_state = "0"
        elif mn == "SEC":
            c_state = "1"
        elif mn in ("ADC", "SBC", "ASL", "LSR", "ROL", "ROR"):
            c_state = "dynamic"

        # Update V tracking
        if mn == "CLV":
            v_state = "0"
        elif mn in ("ADC", "SBC"):
            v_state = "dynamic"

        pc += ln

    if last_mn != "RTS":
        return None, "fallthrough"
    if nz_src == "NZ_UNKNOWN":
        return None, "nz_unknown"
    if c_state == "dynamic":
        return None, "c_dynamic"
    if v_state == "dynamic":
        return None, "v_dynamic"
    if len(pg_checks) > 4:
        return None, "too_many_pg"

    c_val = -1 if c_state == "untouched" else int(c_state)
    v_val = -1 if v_state == "untouched" else int(v_state)
    return {
        "bank": bank, "start": start, "end": end,
        "cycles": base_cyc, "insns": insns,
        "pg": pg_checks, "nz_src": nz_src, "nz_arg": nz_arg,
        "carry": c_val, "overflow": v_val,
    }, "ok"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--rom", type=Path, default=DEFAULT_ROM)
    ap.add_argument("--write", type=Path, default=None, help="Output .inc path")
    args = ap.parse_args()

    rom_prg = args.rom.read_bytes()[16:]
    disp = (REPO / "src" / "game" / "m15_dispatch.c").read_text(encoding="utf-8")
    linked = []
    for m in re.finditer(r'\{\s*(\d+),\s*0x([0-9A-Fa-f]+)u,\s*0x([0-9A-Fa-f]+)u,\s*0x([0-9A-Fa-f]+)u,\s*(\d+),\s*"([^"]+)",\s*(\w+|NULL)\s*\}', disp):
        b, st, en, fl, est, name, fn = int(m.group(1)), int(m.group(2), 16), int(m.group(3), 16), int(m.group(4), 16), int(m.group(5)), m.group(6), m.group(7)
        if fn != "NULL" and (b, st) not in HANDWRITTEN:
            linked.append((b, st, en, name))

    admitted = []
    reasons = {}
    for b, st, en, name in linked:
        rec, why = analyze_straight_leaf(rom_prg, b, st, en)
        if rec:
            rec["name"] = name
            admitted.append(rec)
        else:
            reasons[why] = reasons.get(why, 0) + 1

    print(f"Admitted Tier 1A straight-line leaf contracts: {len(admitted)}")
    by_bank = {}
    for r in admitted:
        by_bank[r["bank"]] = by_bank.get(r["bank"], 0) + 1
    print("  by bank:", dict(sorted(by_bank.items())))
    print("  top rejection reasons (straight/other):", sorted(reasons.items(), key=lambda kv: -kv[1])[:12])
    for r in admitted:
        pg_s = ",".join(f"{reg}:{lo:02X}" for reg, lo in r["pg"]) or "-"
        print(f"  b{r['bank']}:${r['start']:04X}-${r['end']:04X} cyc={r['cycles']:3d} ins={r['insns']:2d} pg={pg_s:14s} nz={r['nz_src']:8s}({r['nz_arg']:04X}) c={r['carry']:2d} v={r['overflow']:2d} {r['name']}")

    if args.write:
        lines = [
            "/* Auto-generated by tools/m6/m15_gen_contracts.py -- DO NOT EDIT BY HAND.",
            " * Pure metadata descriptors (bank, span, cycle/insn counts, page-cross base_lo, flag rules).",
            " * Contains ZERO ROM data bytes; every entry is verified by m15_contracts + 1P/2P m15_lockstep. */",
        ]
        for r in admitted:
            pg_entries = []
            for idx in range(4):
                if idx < len(r["pg"]):
                    reg, lo = r["pg"][idx]
                    pg_entries.append(f"{{{1 if reg == 'X' else 2}, 0x{lo:02X}u}}")
                else:
                    pg_entries.append("{0, 0}")
            pg_init = ", ".join(pg_entries)
            lines.append(
                f"    {{ ENTRY({r['bank']}, 0x{r['start']:04X}u), 0x{r['end']:04X}u, "
                f"{r['cycles']}u, {r['insns']}u, {r['nz_src']}, 0x{r['nz_arg']:04X}u, "
                f"{r['carry']}, {r['overflow']}, {len(r['pg'])}u, {{{pg_init}}} }}, /* {r['name']} */"
            )
        args.write.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
        print(f"Wrote {len(admitted)} entries to {args.write}")


if __name__ == "__main__":
    main()
