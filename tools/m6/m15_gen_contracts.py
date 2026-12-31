#!/usr/bin/env python3
"""m15_gen_contracts.py: generate mathematically exact, ROM-free M15 leaf & DAG contracts.

Reads carved routine extents from src/game/m15_dispatch.c and decodes the local USA NES ROM
to emit:
  1. src/game/m15_leaf_contracts.inc -- compact table descriptors for simple straight-line leaves
  2. src/game/m15_dag_contracts.inc  -- exact symbolic C timing & live-out evaluators for remaining
     straight-line leaves (C/V/mutated-index) and acyclic forward-branch leaf DAGs.

ZERO ROM data bytes are embedded (ROM reads call rom_read() at runtime; verified by release_audit.py).

Enforces all Carbon & Codex v0.5.0 guardrails:
  1. Single-span, RTS-only exits (0x60 at ri->end; every Bxx/JMP target strictly forward & in-span).
  2. No JSR/BRK/RTI/indirect-JMP, no stack ops (PHA/PLA/PHP/PLP/TXS/TSX), no I/D flag ops, no MMIO/mapper writes.
  3. Exact 6502 page-cross rules: indexed READS pay +1 only on page cross; indexed STORES (STA abs,X|Y=5,
     STA (zp),Y=6) and indexed RMW (abs,X=7) pay unconditionally; taken Bxx pays +2 on ((pc+2)^tgt)&0xFF00.
  4. Exact N/Z/C/V live-out (including BIT / N=1 && Z=1 via NZ_EXACT) and intra-routine write forwarding
     via a bounded local write-log (zero mutation of n->ram during m15_plan).
"""
import argparse
import re
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
DEFAULT_ROM = REPO.parent / "Gamefiles" / "Battletoads-Double Dragon (USA).nes"

HANDWRITTEN = {
    (0, 0x83EB), (0, 0x84A6), (0, 0x8550), (0, 0x8624),
    (0, 0x8F6A), (0, 0xA702), (0, 0xEE2D), (0, 0xFFEB),
    (3, 0x8C4A), (3, 0x910F),
    (6, 0x813D), (6, 0x81EB), (6, 0x81F7), (6, 0x9A09), (6, 0x9A21),
    (6, 0xA0A3), (6, 0xE59A),
}

# Dynamic mid-routine jump targets reached via JMP ($xxxx) (e.g. b3:$899A sets $0013 to $89A9..$89AC).
EXTRA_CONTS = {
    (3, 0x89A9): (0x89AA, 0x89AB, 0x89AC),
}

# Full legal 6502 leaf opcode table: op -> (mnemonic, mode, length, base_cycles, page_cross_kind)
# page_cross_kind: None, "X", "Y", "IZY"
OPS = {
    # Loads
    0xA9: ("LDA", "imm", 2, 2, None), 0xA5: ("LDA", "zp",  2, 3, None),
    0xB5: ("LDA", "zpx", 2, 4, None), 0xAD: ("LDA", "abs", 3, 4, None),
    0xBD: ("LDA", "abx", 3, 4, "X"),  0xB9: ("LDA", "aby", 3, 4, "Y"),
    0xB1: ("LDA", "izy", 2, 5, "IZY"),
    0xA2: ("LDX", "imm", 2, 2, None), 0xA6: ("LDX", "zp",  2, 3, None),
    0xB6: ("LDX", "zpy", 2, 4, None), 0xAE: ("LDX", "abs", 3, 4, None),
    0xBE: ("LDX", "aby", 3, 4, "Y"),
    0xA0: ("LDY", "imm", 2, 2, None), 0xA4: ("LDY", "zp",  2, 3, None),
    0xB4: ("LDY", "zpx", 2, 4, None), 0xAC: ("LDY", "abs", 3, 4, None),
    0xBC: ("LDY", "abx", 3, 4, "X"),
    # Stores (unconditional extra cycle on indexed/indirect)
    0x85: ("STA", "zp",  2, 3, None), 0x95: ("STA", "zpx", 2, 4, None),
    0x8D: ("STA", "abs", 3, 4, None), 0x9D: ("STA", "abx", 3, 5, None),
    0x99: ("STA", "aby", 3, 5, None), 0x91: ("STA", "izy", 2, 6, None),
    0x86: ("STX", "zp",  2, 3, None), 0x96: ("STX", "zpy", 2, 4, None),
    0x8E: ("STX", "abs", 3, 4, None),
    0x84: ("STY", "zp",  2, 3, None), 0x94: ("STY", "zpx", 2, 4, None),
    0x8C: ("STY", "abs", 3, 4, None),
    # Transfers
    0xAA: ("TAX", "imp", 1, 2, None), 0xA8: ("TAY", "imp", 1, 2, None),
    0x8A: ("TXA", "imp", 1, 2, None), 0x98: ("TYA", "imp", 1, 2, None),
    # Inc/Dec (indexed RMW unconditional 7 cycles)
    0xE8: ("INX", "imp", 1, 2, None), 0xC8: ("INY", "imp", 1, 2, None),
    0xCA: ("DEX", "imp", 1, 2, None), 0x88: ("DEY", "imp", 1, 2, None),
    0xE6: ("INC", "zp",  2, 5, None), 0xF6: ("INC", "zpx", 2, 6, None),
    0xEE: ("INC", "abs", 3, 6, None), 0xFE: ("INC", "abx", 3, 7, None),
    0xC6: ("DEC", "zp",  2, 5, None), 0xD6: ("DEC", "zpx", 2, 6, None),
    0xCE: ("DEC", "abs", 3, 6, None), 0xDE: ("DEC", "abx", 3, 7, None),
    # Logic & BIT
    0x09: ("ORA", "imm", 2, 2, None), 0x05: ("ORA", "zp",  2, 3, None),
    0x15: ("ORA", "zpx", 2, 4, None), 0x0D: ("ORA", "abs", 3, 4, None),
    0x1D: ("ORA", "abx", 3, 4, "X"),  0x19: ("ORA", "aby", 3, 4, "Y"),
    0x11: ("ORA", "izy", 2, 5, "IZY"),
    0x29: ("AND", "imm", 2, 2, None), 0x25: ("AND", "zp",  2, 3, None),
    0x35: ("AND", "zpx", 2, 4, None), 0x2D: ("AND", "abs", 3, 4, None),
    0x3D: ("AND", "abx", 3, 4, "X"),  0x39: ("AND", "aby", 3, 4, "Y"),
    0x31: ("AND", "izy", 2, 5, "IZY"),
    0x49: ("EOR", "imm", 2, 2, None), 0x45: ("EOR", "zp",  2, 3, None),
    0x55: ("EOR", "zpx", 2, 4, None), 0x4D: ("EOR", "abs", 3, 4, None),
    0x5D: ("EOR", "abx", 3, 4, "X"),  0x59: ("EOR", "aby", 3, 4, "Y"),
    0x51: ("EOR", "izy", 2, 5, "IZY"),
    0x24: ("BIT", "zp",  2, 3, None), 0x2C: ("BIT", "abs", 3, 4, None),
    # Shifts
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
    # Arithmetic & Compares
    0x69: ("ADC", "imm", 2, 2, None), 0x65: ("ADC", "zp",  2, 3, None),
    0x75: ("ADC", "zpx", 2, 4, None), 0x6D: ("ADC", "abs", 3, 4, None),
    0x7D: ("ADC", "abx", 3, 4, "X"),  0x79: ("ADC", "aby", 3, 4, "Y"),
    0x71: ("ADC", "izy", 2, 5, "IZY"),
    0xE9: ("SBC", "imm", 2, 2, None), 0xE5: ("SBC", "zp",  2, 3, None),
    0xF5: ("SBC", "zpx", 2, 4, None), 0xED: ("SBC", "abs", 3, 4, None),
    0xFD: ("SBC", "abx", 3, 4, "X"),  0xF9: ("SBC", "aby", 3, 4, "Y"),
    0xF1: ("SBC", "izy", 2, 5, "IZY"),
    0xC9: ("CMP", "imm", 2, 2, None), 0xC5: ("CMP", "zp",  2, 3, None),
    0xD5: ("CMP", "zpx", 2, 4, None), 0xCD: ("CMP", "abs", 3, 4, None),
    0xDD: ("CMP", "abx", 3, 4, "X"),  0xD9: ("CMP", "aby", 3, 4, "Y"),
    0xD1: ("CMP", "izy", 2, 5, "IZY"),
    0xE0: ("CPX", "imm", 2, 2, None), 0xE4: ("CPX", "zp",  2, 3, None),
    0xEC: ("CPX", "abs", 3, 4, None),
    0xC0: ("CPY", "imm", 2, 2, None), 0xC4: ("CPY", "zp",  2, 3, None),
    0xCC: ("CPY", "abs", 3, 4, None),
    # Flags, branches, jumps, control
    0x18: ("CLC", "imp", 1, 2, None), 0x38: ("SEC", "imp", 1, 2, None),
    0xB8: ("CLV", "imp", 1, 2, None), 0xEA: ("NOP", "imp", 1, 2, None),
    0x60: ("RTS", "imp", 1, 6, None), 0x4C: ("JMP", "abs", 3, 3, None),
    0x10: ("BPL", "rel", 2, 2, None), 0x30: ("BMI", "rel", 2, 2, None),
    0x50: ("BVC", "rel", 2, 2, None), 0x70: ("BVS", "rel", 2, 2, None),
    0x90: ("BCC", "rel", 2, 2, None), 0xB0: ("BCS", "rel", 2, 2, None),
    0xD0: ("BNE", "rel", 2, 2, None), 0xF0: ("BEQ", "rel", 2, 2, None),
}

WRITES_MEM = {"STA", "STX", "STY", "INC", "DEC", "ASL", "LSR", "ROL", "ROR"}
BRANCH_COND = {
    "BPL": "!s.n", "BMI": "s.n", "BVC": "!s.v", "BVS": "s.v",
    "BCC": "!s.c", "BCS": "s.c", "BNE": "!s.z", "BEQ": "s.z",
}

INLINE_EXTRA_OPS = {
    0x08: ("PHP", "imp", 1, 3, None),
    0x28: ("PLP", "imp", 1, 4, None),
    0x40: ("RTI", "imp", 1, 6, None),
    0x48: ("PHA", "imp", 1, 3, None),
    0x58: ("CLI", "imp", 1, 2, None),
    0x68: ("PLA", "imp", 1, 4, None),
    0x6C: ("JMP", "ind", 3, 5, None),
    0x78: ("SEI", "imp", 1, 2, None),
    0x9A: ("TXS", "imp", 1, 2, None),
    0xBA: ("TSX", "imp", 1, 2, None),
    0xD8: ("CLD", "imp", 1, 2, None),
    0xF8: ("SED", "imp", 1, 2, None),
    0x20: ("JSR", "abs", 3, 6, None),
    0x01: ("ORA", "izx", 2, 6, None),
    0x21: ("AND", "izx", 2, 6, None),
    0x41: ("EOR", "izx", 2, 6, None),
    0x61: ("ADC", "izx", 2, 6, None),
    0x81: ("STA", "izx", 2, 6, None),
    0xA1: ("LDA", "izx", 2, 6, None),
    0xC1: ("CMP", "izx", 2, 6, None),
    0xE1: ("SBC", "izx", 2, 6, None),
}
INLINE_OPS = {**OPS, **INLINE_EXTRA_OPS}


def decode_span(rom_prg, bank, start, end):
    """Decode [start..end] into a list of instructions, validating single-span acyclic RTS-only DAG."""
    off = bank * 0x8000
    pc = start
    insns = []
    addrs = set()
    while pc <= end:
        op = rom_prg[off + (pc - 0x8000)]
        info = OPS.get(op)
        if not info:
            return None, f"op_{op:02X}"
        mn, mode, ln, cyc, pg = info
        if pc + ln - 1 > end:
            return None, "overrun"
        arg = 0
        if ln == 2:
            arg = rom_prg[off + (pc - 0x8000) + 1]
        elif ln == 3:
            arg = rom_prg[off + (pc - 0x8000) + 1] | (rom_prg[off + (pc - 0x8000) + 2] << 8)
        addrs.add(pc)
        insns.append((pc, op, mn, mode, ln, cyc, pg, arg))
        pc += ln

    if not insns or insns[-1][2] != "RTS":
        return None, "fallthrough"

    # Validate every branch/JMP stays strictly forward & lands on a decoded instruction in [start..end]
    targets = set()
    writes = 0
    for pc, op, mn, mode, ln, cyc, pg, arg in insns:
        if mode == "rel":
            rel = arg - 256 if arg >= 128 else arg
            tgt = pc + 2 + rel
            if tgt <= pc or tgt < start or tgt > end or tgt not in addrs:
                return None, "back_or_ext_branch"
            targets.add(tgt)
        elif mn == "JMP":
            if arg <= pc or arg < start or arg > end or arg not in addrs:
                return None, "back_or_ext_jmp"
            targets.add(arg)
        elif ln == 3:
            if 0x2000 <= arg < 0x8000:
                return None, "mmio"
            if mn in WRITES_MEM and mode != "acc" and arg >= 0x8000:
                return None, "mapper_write"
            if mode in ("abx", "aby") and arg < 0x2000 and arg + 255 >= 0x2000:
                return None, "indexed_mmio_risk"
        if mn in WRITES_MEM and mode != "acc":
            writes += 1

    if writes > 16:
        return None, "too_many_writes"
    return (insns, targets), "ok"


def analyze_simple_leaf(insns, targets, bank, start, end):
    """Tier 1A: ultra-fast descriptor table for zero-branch, no-IZY, static-C/V straight-line leaves."""
    if targets:
        return None
    base_cyc = 0
    pg_checks = []
    reg_state = {"X": ("entry", None), "Y": ("entry", None)}
    nz_src, c_state, v_state = "NZ_LIFT", "untouched", "untouched"

    for idx, (pc, op, mn, mode, ln, cyc, pg, arg) in enumerate(insns):
        if mode == "izy" or mn in ("BIT", "CMP", "CPX", "CPY", "JMP") or mode == "rel":
            return None
        if mn == "RTS" and idx != len(insns) - 1:
            return None
        if pg is not None:
            st, val = reg_state[pg]
            if st == "entry":
                pg_checks.append((pg, arg & 0xFF))
            elif st == "const":
                if ((arg & 0xFF) + val) >= 256:
                    cyc += 1
            else:
                return None
        base_cyc += cyc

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

        if mn in ("LDA", "ORA", "AND", "EOR", "ADC", "SBC", "TXA", "TYA") or (mn in ("ASL", "LSR", "ROL", "ROR") and mode == "acc"):
            nz_src = "NZ_A"
        elif mn in ("LDX", "TAX", "INX", "DEX"):
            nz_src = "NZ_X"
        elif mn in ("LDY", "TAY", "INY", "DEY"):
            nz_src = "NZ_Y"
        elif mn in ("INC", "DEC", "ASL", "LSR", "ROL", "ROR") and mode != "acc":
            return None

        if mn == "CLC":
            c_state = "0"
        elif mn == "SEC":
            c_state = "1"
        elif mn in ("ADC", "SBC", "ASL", "LSR", "ROL", "ROR"):
            c_state = "dynamic"

        if mn == "CLV":
            v_state = "0"
        elif mn in ("ADC", "SBC"):
            v_state = "dynamic"

    if c_state == "dynamic" or v_state == "dynamic" or len(pg_checks) > 4:
        return None
    return {
        "bank": bank, "start": start, "end": end,
        "cycles": base_cyc, "insns": len(insns),
        "pg": pg_checks, "nz_src": nz_src, "nz_arg": 0,
        "carry": -1 if c_state == "untouched" else int(c_state),
        "overflow": -1 if v_state == "untouched" else int(v_state),
    }


def emit_dag_fn(bank, start, end, name, insns, targets):
    """Tier 1B: emit a standalone static exact timing + flag evaluator for an acyclic leaf DAG."""
    lines = [f"static void dag_b{bank}_{start:04X}(const Nes *n, M15Path *p) /* {name} (${start:04X}-${end:04X}) */", "{"]
    lines.append("    M15Sim s;")
    lines.append("    sim_init(&s, n);")
    pfx = f"L_{bank}_{start:04X}_"

    def ea_expr(mode, arg, is_write=False):
        if mode == "zp":
            return f"0x{arg:02X}u", None
        if mode == "zpx":
            return f"((uint16_t)(uint8_t)(0x{arg:02X}u + s.x))", None
        if mode == "zpy":
            return f"((uint16_t)(uint8_t)(0x{arg:02X}u + s.y))", None
        if mode == "abs":
            return f"0x{arg:04X}u", None
        if mode == "abx":
            return f"((uint16_t)(0x{arg:04X}u + s.x))", f"(((0x{arg & 0xFF:02X}u + s.x) >> 8))"
        if mode == "aby":
            return f"((uint16_t)(0x{arg:04X}u + s.y))", f"(((0x{arg & 0xFF:02X}u + s.y) >> 8))"
        if mode == "izy":
            return f"sim_izy(n, {bank}u, &s, 0x{arg:02X}u, {1 if is_write else 0}, &ea, &pg)", "pg"
        raise ValueError(mode)

    for pc, op, mn, mode, ln, cyc, pg, arg in insns:
        if pc in targets:
            lines.append(f"    {pfx}{pc:04X}:")
        if mn == "RTS":
            lines.append("    s.cyc += 6u; s.ins += 1u; sim_finish(&s, p); return;")
            continue
        if mn == "JMP":
            lines.append(f"        s.cyc += 3u; s.ins += 1u; goto {pfx}{arg:04X};")
            continue
        if mode == "rel":
            rel = arg - 256 if arg >= 128 else arg
            tgt = pc + 2 + rel
            taken_cyc = 4 if (((pc + 2) ^ tgt) & 0xFF00) else 3
            lines.append(f"        s.ins += 1u; if ({BRANCH_COND[mn]}) {{ s.cyc += {taken_cyc}u; goto {pfx}{tgt:04X}; }} s.cyc += 2u;")
            continue
        if mn == "NOP":
            lines.append("        s.cyc += 2u; s.ins += 1u;")
            continue
        if mn == "CLC":
            lines.append("        s.c = 0; s.cyc += 2u; s.ins += 1u;")
            continue
        if mn == "SEC":
            lines.append("        s.c = 1; s.cyc += 2u; s.ins += 1u;")
            continue
        if mn == "CLV":
            lines.append("        s.v = 0; s.cyc += 2u; s.ins += 1u;")
            continue
        if mn == "TAX":
            lines.append("        s.x = s.a; sim_nz(&s, s.x); s.cyc += 2u; s.ins += 1u;")
            continue
        if mn == "TAY":
            lines.append("        s.y = s.a; sim_nz(&s, s.y); s.cyc += 2u; s.ins += 1u;")
            continue
        if mn == "TXA":
            lines.append("        s.a = s.x; sim_nz(&s, s.a); s.cyc += 2u; s.ins += 1u;")
            continue
        if mn == "TYA":
            lines.append("        s.a = s.y; sim_nz(&s, s.a); s.cyc += 2u; s.ins += 1u;")
            continue
        if mn == "INX":
            lines.append("        s.x = (uint8_t)(s.x + 1u); sim_nz(&s, s.x); s.cyc += 2u; s.ins += 1u;")
            continue
        if mn == "INY":
            lines.append("        s.y = (uint8_t)(s.y + 1u); sim_nz(&s, s.y); s.cyc += 2u; s.ins += 1u;")
            continue
        if mn == "DEX":
            lines.append("        s.x = (uint8_t)(s.x - 1u); sim_nz(&s, s.x); s.cyc += 2u; s.ins += 1u;")
            continue
        if mn == "DEY":
            lines.append("        s.y = (uint8_t)(s.y - 1u); sim_nz(&s, s.y); s.cyc += 2u; s.ins += 1u;")
            continue
        if mode == "acc":
            if mn == "ASL":
                lines.append("        s.c = s.a >> 7; s.a = (uint8_t)(s.a << 1); sim_nz(&s, s.a); s.cyc += 2u; s.ins += 1u;")
            elif mn == "LSR":
                lines.append("        s.c = s.a & 1u; s.a >>= 1; sim_nz(&s, s.a); s.cyc += 2u; s.ins += 1u;")
            elif mn == "ROL":
                lines.append("        { uint8_t oc = s.c; s.c = s.a >> 7; s.a = (uint8_t)((s.a << 1) | oc); sim_nz(&s, s.a); } s.cyc += 2u; s.ins += 1u;")
            elif mn == "ROR":
                lines.append("        { uint8_t oc = s.c; s.c = s.a & 1u; s.a = (uint8_t)((s.a >> 1) | (oc << 7)); sim_nz(&s, s.a); } s.cyc += 2u; s.ins += 1u;")
            continue

        # Memory or immediate operand
        is_store = mn in ("STA", "STX", "STY")
        is_rmw = mn in ("INC", "DEC", "ASL", "LSR", "ROL", "ROR")
        if mode == "imm":
            val_code = f"0x{arg:02X}u"
            cyc_code = f"{cyc}u"
            pre = ""
        elif mode == "izy":
            pre = f"uint16_t ea = 0; unsigned pg = 0; if (!sim_izy(n, {bank}u, &s, 0x{arg:02X}u, {1 if is_store else 0}, &ea, &pg)) return; "
            ea_code = "ea"
            val_code = f"sim_rd(n, {bank}u, &s, ea)"
            cyc_code = f"{cyc}u + pg" if pg is not None else f"{cyc}u"
        else:
            ea_code, pg_expr = ea_expr(mode, arg, is_store)
            pre = ""
            val_code = f"sim_rd(n, {bank}u, &s, {ea_code})"
            cyc_code = f"{cyc}u + {pg_expr}" if (pg is not None and pg_expr) else f"{cyc}u"

        if is_store:
            reg = {"STA": "s.a", "STX": "s.x", "STY": "s.y"}[mn]
            lines.append(f"        {{ {pre}sim_wr(&s, {ea_code}, {reg}); s.cyc += {cyc_code}; s.ins += 1u; }}")
        elif is_rmw:
            if mn == "INC":
                op_c = "v = (uint8_t)(v + 1u); sim_nz(&s, v);"
            elif mn == "DEC":
                op_c = "v = (uint8_t)(v - 1u); sim_nz(&s, v);"
            elif mn == "ASL":
                op_c = "s.c = v >> 7; v = (uint8_t)(v << 1); sim_nz(&s, v);"
            elif mn == "LSR":
                op_c = "s.c = v & 1u; v >>= 1; sim_nz(&s, v);"
            elif mn == "ROL":
                op_c = "uint8_t oc = s.c; s.c = v >> 7; v = (uint8_t)((v << 1) | oc); sim_nz(&s, v);"
            elif mn == "ROR":
                op_c = "uint8_t oc = s.c; s.c = v & 1u; v = (uint8_t)((v >> 1) | (oc << 7)); sim_nz(&s, v);"
            lines.append(f"        {{ uint16_t a_ = {ea_code}; uint8_t v = sim_rd(n, {bank}u, &s, a_); {op_c} sim_wr(&s, a_, v); s.cyc += {cyc_code}; s.ins += 1u; }}")
        elif mn == "LDA":
            lines.append(f"        {{ {pre}s.a = {val_code}; sim_nz(&s, s.a); s.cyc += {cyc_code}; s.ins += 1u; }}")
        elif mn == "LDX":
            lines.append(f"        {{ {pre}s.x = {val_code}; sim_nz(&s, s.x); s.cyc += {cyc_code}; s.ins += 1u; }}")
        elif mn == "LDY":
            lines.append(f"        {{ {pre}s.y = {val_code}; sim_nz(&s, s.y); s.cyc += {cyc_code}; s.ins += 1u; }}")
        elif mn == "ORA":
            lines.append(f"        {{ {pre}s.a |= {val_code}; sim_nz(&s, s.a); s.cyc += {cyc_code}; s.ins += 1u; }}")
        elif mn == "AND":
            lines.append(f"        {{ {pre}s.a &= {val_code}; sim_nz(&s, s.a); s.cyc += {cyc_code}; s.ins += 1u; }}")
        elif mn == "EOR":
            lines.append(f"        {{ {pre}s.a ^= {val_code}; sim_nz(&s, s.a); s.cyc += {cyc_code}; s.ins += 1u; }}")
        elif mn == "BIT":
            lines.append(f"        {{ uint8_t v = {val_code}; s.z = (s.a & v) == 0; s.n = v >> 7; s.v = (v >> 6) & 1u; s.cyc += {cyc_code}; s.ins += 1u; }}")
        elif mn == "ADC":
            lines.append(f"        {{ {pre}sim_adc(&s, {val_code}); s.cyc += {cyc_code}; s.ins += 1u; }}")
        elif mn == "SBC":
            lines.append(f"        {{ {pre}sim_adc(&s, (uint8_t)(({val_code}) ^ 0xFFu)); s.cyc += {cyc_code}; s.ins += 1u; }}")
        elif mn == "CMP":
            lines.append(f"        {{ {pre}sim_cmp(&s, s.a, {val_code}); s.cyc += {cyc_code}; s.ins += 1u; }}")
        elif mn == "CPX":
            lines.append(f"        {{ sim_cmp(&s, s.x, {val_code}); s.cyc += {cyc_code}; s.ins += 1u; }}")
        elif mn == "CPY":
            lines.append(f"        {{ sim_cmp(&s, s.y, {val_code}); s.cyc += {cyc_code}; s.ins += 1u; }}")

    lines.append("}")
    return "\n".join(lines)


SAFE_MMIO_WR = {0x2000, 0x2001, 0x2003, 0x2004, 0x2005, 0x2006, 0x2007,
                0x4000, 0x4001, 0x4002, 0x4003, 0x4004, 0x4005, 0x4006, 0x4007,
                0x4008, 0x400A, 0x400B, 0x400C, 0x400D, 0x400E, 0x400F, 0x4010,
                0x4011, 0x4012, 0x4013, 0x4014, 0x4015, 0x4016, 0x4017}
SAFE_MMIO_RD = {0x2002, 0x2007, 0x4016, 0x4017}


def is_safe_mmio_access(mn, mode, arg):
    """True if an absolute/indexed MMIO access can be executed cycle-exactly in single-slice inline mode."""
    if mode not in ("abs", "abx", "aby"):
        return False
    is_store = mn in ("STA", "STX", "STY")
    if is_store:
        if mode == "abs":
            return arg in SAFE_MMIO_WR
        # Indexed APU/PPU writes (e.g., STA $4000..$4003,X in Bank 3 audio driver):
        # allow only when base is in $4000..$400F (no $4014 DMA risk when X < 16; runtime guards X).
        return 0x4000 <= arg <= 0x400F
    if mn in ("LDA", "LDX", "LDY", "ORA", "AND", "EOR", "ADC", "SBC", "CMP", "CPX", "CPY", "BIT"):
        if mode == "abs":
            return arg in SAFE_MMIO_RD
        # Indexed read from $7Fxx,X|Y crossing into ROM $80xx (e.g., b7:$801B LDA $7FDD,X):
        # dummy read at $7Fxx is open-bus side-effect-free; runtime defers if ea < $8000.
        return 0x7F00 <= arg < 0x8000
    return False


def decode_inline_span(rom_prg, bank, start, end, flags=0):
    """Tier 2B: decode reachable CFG inside [start..end] allowing loops, PHA/PLA/TXS/TSX,
    internal & external JSR (with post-JSR continuation entries), clean external/fallthrough exits,
    and safe single-slice MMIO (no $2002 polling, no $4014 DMA, no mapper writes)."""
    off = bank * 0x8000
    extra_entries = [ec for ec in EXTRA_CONTS.get((bank, start), ()) if start < ec <= end]
    # Many carved routines place a shared early-exit RTS (1B) or tail-JMP (3B) at `start`
    # immediately before the real entry point at `start + ln` (e.g., b3:$8B8D -> $8B90,
    # b4:$B618 -> $B619, b5:$B856 -> $B857). Detect and seed that alternate entry too.
    alt_entry = None
    op0 = rom_prg[off + (start - 0x8000)]
    if op0 in (0x60, 0x40) and start + 1 <= end:
        alt_entry = start + 1
    elif op0 == 0x4C and start + 3 <= end:
        alt_entry = start + 3
    if alt_entry is not None and alt_entry not in extra_entries:
        extra_entries.append(alt_entry)

    def run_bfs(seed_list):
        dec = {}
        w = list(seed_list)
        mm = False
        while w:
            pc = w.pop()
            if pc in dec or pc < start or pc > end:
                continue
            op = rom_prg[off + (pc - 0x8000)]
            info = INLINE_OPS.get(op)
            if not info:
                return None, False, f"op_{op:02X}"
            mn, mode, ln, cyc, pg = info
            if pc + ln - 1 > end:
                return None, False, "overrun"
            arg = 0
            if ln == 2:
                arg = rom_prg[off + (pc - 0x8000) + 1]
            elif ln == 3:
                arg = rom_prg[off + (pc - 0x8000) + 1] | (rom_prg[off + (pc - 0x8000) + 2] << 8)
            if mn == "JSR":
                if start <= arg <= end:
                    w.append(arg)
                if pc + 3 <= end:
                    w.append(pc + 3)
            elif mn == "JMP":
                if mode == "ind":
                    if 0x2000 <= arg < 0x8000:
                        return None, False, "mmio"
                elif start <= arg <= end:
                    w.append(arg)
            elif mode == "rel":
                rel = arg - 256 if arg >= 128 else arg
                tgt = pc + 2 + rel
                if start <= tgt <= end:
                    w.append(tgt)
                if pc + 2 <= end:
                    w.append(pc + 2)
            elif mn not in ("RTS", "RTI"):
                if ln == 3:
                    if 0x2000 <= arg < 0x8000:
                        if not is_safe_mmio_access(mn, mode, arg):
                            return None, False, "mmio"
                        if not (mode in ("abx", "aby") and 0x7F00 <= arg < 0x8000):
                            mm = True
                    elif mn in WRITES_MEM and mode != "acc" and arg >= 0x8000:
                        if mn not in ("STA", "STX", "STY") or mode not in ("abs", "abx", "aby"):
                            return None, False, "mapper_rmw"
                        mm = True
                    elif mode in ("abx", "aby") and arg < 0x2000 and arg + 255 >= 0x2000:
                        return None, False, "indexed_mmio_risk"
                if pc + ln <= end:
                    w.append(pc + ln)
            dec[pc] = (pc, op, mn, mode, ln, cyc, pg, arg)
        return dec, mm, "ok"

    decoded, has_mmio, err_why = run_bfs([start] + extra_entries)
    if decoded is None and extra_entries:
        # If alt_entry after RTS/JMP turned out to be inline data, fall back to start only.
        extra_entries = [ec for ec in EXTRA_CONTS.get((bank, start), ()) if start < ec <= end]
        decoded, has_mmio, err_why = run_bfs([start] + extra_entries)
    if decoded is None:
        return None, err_why

    if not decoded:
        return None, "empty"

    # Validate that every internal target lands on a decoded instruction boundary and detect
    # targets / internal & external JSR return sites / back-edges.
    insns = [decoded[k] for k in sorted(decoded)]
    targets = set()
    int_jsr_rets = set()
    ext_jsr_rets = set()
    has_loop = False
    for pc, op, mn, mode, ln, cyc, pg, arg in insns:
        if mn == "JSR":
            if start <= arg <= end:
                if arg not in decoded:
                    return None, "bad_int_jsr"
                targets.add(arg)
                has_loop = True  # yield-check before internal JSR breaks cycles
                if pc + 3 <= end:
                    if (pc + 3) not in decoded:
                        return None, "bad_jsr_ret"
                    int_jsr_rets.add(pc + 3)
                    targets.add(pc + 3)
            else:
                if pc + 3 <= end:
                    if (pc + 3) not in decoded:
                        return None, "bad_ext_jsr_ret"
                    ext_jsr_rets.add(pc + 3)
                    targets.add(pc + 3)
        elif mn == "JMP" and mode == "abs":
            if start <= arg <= end:
                if arg not in decoded:
                    return None, "bad_int_jmp"
                targets.add(arg)
                if arg <= pc:
                    has_loop = True
        elif mn == "CLI":
            if pc + 1 <= end:
                if (pc + 1) not in decoded:
                    return None, "bad_cli_ret"
                ext_jsr_rets.add(pc + 1)
                targets.add(pc + 1)
        elif ln == 3 and (
            (mn in ("STA", "STX", "STY") and (arg >= 0x8000 or (mode == "abs" and arg == 0x4014))) or
            (0x2000 <= arg < 0x4000)
        ):
            # PPU ($2000-$3FFF), OAM DMA ($4014), and mapper writes ($8000+) may yield right
            # BEFORE executing (for PPU_MODEL_NEW dot sync) or right AFTER (mapper/$4014).
            if pc != start:
                ext_jsr_rets.add(pc)
                targets.add(pc)
            if mn in ("STA", "STX", "STY") and (arg >= 0x8000 or (mode == "abs" and arg == 0x4014)):
                if pc + 3 <= end:
                    if (pc + 3) not in decoded:
                        return None, "bad_map_ret"
                    ext_jsr_rets.add(pc + 3)
                    targets.add(pc + 3)
        elif mode == "rel":
            rel = arg - 256 if arg >= 128 else arg
            tgt = pc + 2 + rel
            if start <= tgt <= end:
                if tgt not in decoded:
                    return None, "bad_int_br"
                targets.add(tgt)
                if tgt <= pc:
                    has_loop = True

    # Compute exact per-PC dp[pc] with automatic mid-routine yield checkpoints (CHK_LIMIT = 10c)
    # so even 300+ cycle routines stay strictly within tight slices on PPU_MODEL_OLD without ever
    # crossing a scanline boundary.
    CHK_LIMIT = 10
    chk_pcs = set()
    dp = {}
    for pc, op, mn, mode, ln, cyc, pg, arg in reversed(insns):
        wc = cyc + (1 if pg is not None else 0)
        if mn == "RTS":
            dp[pc] = 6
        elif mn == "RTI":
            dp[pc] = 6
        elif mn == "CLI":
            dp[pc] = 2
        elif ln == 3 and mn in ("STA", "STX", "STY") and (arg >= 0x8000 or (mode == "abs" and arg == 0x4014)):
            dp[pc] = cyc  # mapper write / OAM DMA always yields immediately after flushing cycles
        elif mn == "JSR":
            dp[pc] = 6  # yields before jumping into internal/external callee
        elif mn == "JMP":
            if mode == "ind":
                dp[pc] = 5
            elif start <= arg <= end and arg > pc:
                child = dp.get(arg, 0)
                if 3 + child > CHK_LIMIT and arg in decoded:
                    chk_pcs.add(arg)
                    dp[pc] = 3
                else:
                    dp[pc] = 3 + child
            else:
                dp[pc] = 3  # external exit or back-edge yield check
        elif mode == "rel":
            rel = arg - 256 if arg >= 128 else arg
            tgt = pc + 2 + rel
            nxt_pc = pc + 2
            fall = dp.get(nxt_pc, 0) if nxt_pc <= end else 0
            if 2 + fall > CHK_LIMIT and nxt_pc in decoded:
                chk_pcs.add(nxt_pc)
                fall = 0
            taken = (4 if (((pc + 2) ^ tgt) & 0xFF00) else 3)
            if start <= tgt <= end and tgt > pc:
                t_dp = dp.get(tgt, 0)
                if taken + t_dp > CHK_LIMIT and tgt in decoded:
                    chk_pcs.add(tgt)
                    t_dp = 0
                dp[pc] = max(2 + fall, taken + t_dp)
            else:
                dp[pc] = max(2 + fall, taken)  # external exit or back-edge yield check
        else:
            nxt_pc = pc + ln
            nxt = dp.get(nxt_pc, 0) if nxt_pc <= end else 0
            if wc + nxt > CHK_LIMIT and nxt_pc in decoded:
                chk_pcs.add(nxt_pc)
                nxt = 0
            dp[pc] = wc + nxt

    # Expose checkpoint PCs and dynamic JMP(ind) mid-routine targets as continuation entries.
    chk_pcs.discard(start)
    for cpc in chk_pcs:
        ext_jsr_rets.add(cpc)
        targets.add(cpc)
    for ec in extra_entries:
        if ec in decoded:
            ext_jsr_rets.add(ec)
            targets.add(ec)

    # If a routine has BOTH internal and external JSRs, also expose internal JSR return
    # sites as continuation entries so returning after an external JSR inside an internal
    # sub seamlessly re-enters the caller natively.
    cont_entries = set(ext_jsr_rets)
    if ext_jsr_rets and int_jsr_rets:
        cont_entries |= int_jsr_rets

    headroom = 6 if int_jsr_rets else 0
    max_step_cyc = max(dp.values()) + headroom
    entry_step_cyc = dp[start] + headroom
    cont_steps = {c: dp[c] + headroom for c in cont_entries}
    if max_step_cyc > 65000:
        return None, "huge_step"
    return (insns, targets, sorted(int_jsr_rets), sorted(cont_entries), sorted(chk_pcs), has_loop, has_mmio, max_step_cyc, entry_step_cyc, cont_steps), "ok"


def emit_inline_fn(bank, start, end, name, insns, targets, int_jsr_rets, cont_entries, chk_pcs, has_loop):
    """Tier 2B: emit an inline-timed exact native C routine executing directly on Nes*."""
    lines = [f"static int inl_b{bank}_{start:04X}(Nes *n, unsigned limit_cyc, uint16_t entry_pc) /* {name} (${start:04X}-${end:04X}) */", "{"]
    lines.append("    M15Inl s;")
    lines.append("    inl_init(&s, n);")
    if int_jsr_rets:
        lines.append("    unsigned int_depth = 0;")
    if not has_loop and not chk_pcs:
        lines.append("    (void)limit_cyc;")
    chk_set = set(chk_pcs)
    pfx = f"I_{bank}_{start:04X}_"
    if cont_entries:
        cases = " ".join(f"case 0x{c:04X}u: goto {pfx}{c:04X};" for c in cont_entries)
        lines.append(f"    switch (entry_pc) {{ case 0x{start:04X}u: break; {cases} default: return 0; }}")
    else:
        lines.append("    (void)entry_pc;")

    def ea_expr(mode, arg):
        if mode == "zp":
            return f"0x{arg:02X}u", None
        if mode == "zpx":
            return f"((uint16_t)(uint8_t)(0x{arg:02X}u + s.x))", None
        if mode == "zpy":
            return f"((uint16_t)(uint8_t)(0x{arg:02X}u + s.y))", None
        if mode == "abs":
            return f"0x{arg:04X}u", None
        if mode == "abx":
            return f"((uint16_t)(0x{arg:04X}u + s.x))", f"(((0x{arg & 0xFF:02X}u + s.x) >> 8))"
        if mode == "aby":
            return f"((uint16_t)(0x{arg:04X}u + s.y))", f"(((0x{arg & 0xFF:02X}u + s.y) >> 8))"
        raise ValueError(mode)

    # Prune instructions unreachable from {start} | cont_entries | int_jsr_rets (e.g. after
    # a yielding JSR/mapper_write whose continuation was filtered because it's another entry).
    by_pc = {x[0]: x for x in insns}
    live = set()
    stack = [start] + list(cont_entries) + list(int_jsr_rets)
    while stack:
        p0 = stack.pop()
        if p0 in live or p0 not in by_pc:
            continue
        live.add(p0)
        pc, op, mn, mode, ln, cyc, pg, arg = by_pc[p0]
        if mn == "JSR":
            if start <= arg <= end and arg in by_pc:
                stack.append(arg)
        elif mn == "JMP":
            if mode == "abs" and start <= arg <= end and arg in by_pc:
                stack.append(arg)
        elif mode == "rel":
            rel = arg - 256 if arg >= 128 else arg
            tgt = (pc + 2 + rel) & 0xFFFF
            if start <= tgt <= end and tgt in by_pc:
                stack.append(tgt)
            if (pc + 2) in by_pc:
                stack.append(pc + 2)
        elif mn in ("RTS", "RTI", "CLI") or (ln == 3 and mn in ("STA", "STX", "STY") and (arg >= 0x8000 or (mode == "abs" and arg == 0x4014))):
            pass
        else:
            if (pc + ln) in by_pc:
                stack.append(pc + ln)
    insns = [x for x in insns if x[0] in live]
    addr_set = {x[0] for x in insns}
    # Only emit labels that are actually jumped to by an internal branch/JMP/JSR,
    # an active switch(entry_pc) continuation, or a discontiguous fallthrough.
    used_targets = set(cont_entries) | set(int_jsr_rets)
    for idx, (pc, op, mn, mode, ln, cyc, pg, arg) in enumerate(insns):
        if mn == "JSR" and start <= arg <= end and arg in addr_set:
            used_targets.add(arg)
        elif mn == "JMP" and mode == "abs" and start <= arg <= end and arg in addr_set:
            used_targets.add(arg)
        elif mode == "rel":
            rel = arg - 256 if arg >= 128 else arg
            tgt = (pc + 2 + rel) & 0xFFFF
            if start <= tgt <= end and tgt in addr_set:
                used_targets.add(tgt)
        if idx + 1 < len(insns) and insns[idx + 1][0] != pc + ln:
            nxt = (pc + ln) & 0xFFFF
            if nxt in addr_set and mn not in ("RTS", "RTI", "JMP", "CLI") and not (ln == 3 and mn in ("STA", "STX", "STY") and (arg >= 0x8000 or (mode == "abs" and arg == 0x4014))):
                used_targets.add(nxt)

    for idx, (pc, op, mn, mode, ln, cyc, pg, arg) in enumerate(insns):
        if pc in used_targets:
            lines.append(f"    {pfx}{pc:04X}:")
        if pc in chk_set:
            lines.append(f"        if (s.ins && s.cyc + s.flushed >= limit_cyc) {{ inl_yield(n, &s, 0x{pc:04X}u); return 1; }}")
        fallthrough_exit = (pc + ln > end) and mn not in ("RTS", "RTI", "JMP", "CLI")
        next_pc = (pc + ln) & 0xFFFF

        if mn == "RTI":
            lines.append("        s.cyc += 6u; s.ins += 1u; inl_rti(n, &s); return 1;")
            continue

        if mn == "CLI":
            lines.append(f"        inl_begin(&s, 0x58u); s.fl_rest &= (uint8_t)~CPU_I; s.bus = 0x58u; s.cyc += 2u; s.ins += 1u; inl_yield(n, &s, 0x{next_pc:04X}u); return 1;")
            continue

        if mn == "RTS":
            if int_jsr_rets:
                lines.append("        if (int_depth > 0u) {")
                lines.append("            inl_begin(&s, 0x60u);")
                lines.append("            uint8_t lo = n->ram[0x100u | (uint8_t)(++s.s)];")
                lines.append("            uint8_t hi = n->ram[0x100u | (uint8_t)(++s.s)];")
                lines.append("            uint16_t ret = (uint16_t)((((uint16_t)hi << 8) | lo) + 1u);")
                lines.append("            s.bus = hi; s.cyc += 6u; s.ins += 1u; --int_depth;")
                lines.append("            if (s.cyc + s.flushed >= limit_cyc) { inl_yield(n, &s, ret); return 1; }")
                cases = " ".join(f"case 0x{r:04X}u: goto {pfx}{r:04X};" for r in int_jsr_rets)
                lines.append(f"            switch (ret) {{ {cases} default: inl_yield(n, &s, ret); return 1; }}")
                lines.append("        }")
            lines.append("        s.cyc += 6u; s.ins += 1u; inl_rts(n, &s); return 1;")
            continue

        if mn == "JSR":
            ret_m1 = (pc + 2) & 0xFFFF
            if start <= arg <= end and arg in addr_set:
                lines.append(f"        if (int_depth >= 8u || s.cyc + s.flushed >= limit_cyc) {{ if (!s.ins) return 0; inl_yield(n, &s, 0x{pc:04X}u); return 1; }}")
                lines.append(f"        inl_begin(&s, 0x20u); n->ram[0x100u | s.s--] = 0x{(ret_m1 >> 8):02X}u; n->ram[0x100u | s.s--] = 0x{(ret_m1 & 0xFF):02X}u;")
                lines.append(f"        s.bus = 0x{(arg >> 8):02X}u; s.cyc += 6u; s.ins += 1u; ++int_depth; goto {pfx}{arg:04X};")
            else:
                lines.append(f"        inl_begin(&s, 0x20u); n->ram[0x100u | s.s--] = 0x{(ret_m1 >> 8):02X}u; n->ram[0x100u | s.s--] = 0x{(ret_m1 & 0xFF):02X}u;")
                lines.append(f"        s.bus = 0x{(arg >> 8):02X}u; s.cyc += 6u; s.ins += 1u; inl_yield(n, &s, 0x{arg:04X}u); return 1;")
            continue

        if mn == "JMP":
            if mode == "ind":
                hi_arg = ((arg + 1) & 0x00FF) | (arg & 0xFF00)
                lines.append(f"        {{ inl_begin(&s, 0x6Cu); uint8_t lo_ = inl_rd(n, {bank}u, 0x{arg:04X}u); uint8_t hi_ = inl_rd(n, {bank}u, 0x{hi_arg:04X}u); uint16_t tgt_ = (uint16_t)(lo_ | ((uint16_t)hi_ << 8)); s.bus = hi_; s.cyc += 5u; s.ins += 1u; inl_yield(n, &s, tgt_); return 1; }}")
            elif start <= arg <= end and arg in addr_set:
                if arg <= pc:
                    lines.append(f"        inl_begin(&s, 0x4Cu); s.bus = 0x{(arg >> 8):02X}u; s.cyc += 3u; s.ins += 1u; if (s.cyc + s.flushed >= limit_cyc) {{ inl_yield(n, &s, 0x{arg:04X}u); return 1; }} goto {pfx}{arg:04X};")
                else:
                    lines.append(f"        inl_begin(&s, 0x4Cu); s.bus = 0x{(arg >> 8):02X}u; s.cyc += 3u; s.ins += 1u; goto {pfx}{arg:04X};")
            else:
                lines.append(f"        inl_begin(&s, 0x4Cu); s.bus = 0x{(arg >> 8):02X}u; s.cyc += 3u; s.ins += 1u; inl_yield(n, &s, 0x{arg:04X}u); return 1;")
            continue

        if mode == "rel":
            rel = arg - 256 if arg >= 128 else arg
            tgt = (pc + 2 + rel) & 0xFFFF
            taken_cyc = 4 if (((pc + 2) ^ tgt) & 0xFF00) else 3
            pen = taken_cyc - 2
            if start <= tgt <= end and tgt in addr_set:
                if tgt <= pc:
                    lines.append(f"        inl_begin(&s, 0x{op:02X}u); s.ins += 1u; if ({BRANCH_COND[mn]}) {{ s.bus = 0x{arg:02X}u; s.cyc += {taken_cyc}u; s.tail_pen = {pen}u; if (s.cyc + s.flushed >= limit_cyc) {{ inl_yield(n, &s, 0x{tgt:04X}u); return 1; }} goto {pfx}{tgt:04X}; }} s.bus = 0x{op:02X}u; s.cyc += 2u;")
                else:
                    lines.append(f"        inl_begin(&s, 0x{op:02X}u); s.ins += 1u; if ({BRANCH_COND[mn]}) {{ s.bus = 0x{arg:02X}u; s.cyc += {taken_cyc}u; s.tail_pen = {pen}u; goto {pfx}{tgt:04X}; }} s.bus = 0x{op:02X}u; s.cyc += 2u;")
            else:
                lines.append(f"        inl_begin(&s, 0x{op:02X}u); s.ins += 1u; if ({BRANCH_COND[mn]}) {{ s.bus = 0x{arg:02X}u; s.cyc += {taken_cyc}u; s.tail_pen = {pen}u; inl_yield(n, &s, 0x{tgt:04X}u); return 1; }} s.bus = 0x{op:02X}u; s.cyc += 2u;")
            if fallthrough_exit:
                lines.append(f"        inl_yield(n, &s, 0x{(pc + 2) & 0xFFFF:04X}u); return 1;")
            continue

        # Simple implied / accumulator / stack ops
        emitted = None
        if mn == "NOP":
            emitted = f"inl_begin(&s, 0x{op:02X}u); s.bus = 0x{op:02X}u; s.cyc += 2u; s.ins += 1u;"
        elif mn == "CLC":
            emitted = f"inl_begin(&s, 0x{op:02X}u); s.c = 0; s.bus = 0x{op:02X}u; s.cyc += 2u; s.ins += 1u;"
        elif mn == "SEC":
            emitted = f"inl_begin(&s, 0x{op:02X}u); s.c = 1; s.bus = 0x{op:02X}u; s.cyc += 2u; s.ins += 1u;"
        elif mn == "CLV":
            emitted = f"inl_begin(&s, 0x{op:02X}u); s.v = 0; s.bus = 0x{op:02X}u; s.cyc += 2u; s.ins += 1u;"
        elif mn == "SEI":
            emitted = f"inl_begin(&s, 0x{op:02X}u); s.fl_rest |= CPU_I; s.bus = 0x{op:02X}u; s.cyc += 2u; s.ins += 1u;"
        elif mn == "CLD":
            emitted = f"inl_begin(&s, 0x{op:02X}u); s.fl_rest &= (uint8_t)~CPU_D; s.bus = 0x{op:02X}u; s.cyc += 2u; s.ins += 1u;"
        elif mn == "SED":
            emitted = f"inl_begin(&s, 0x{op:02X}u); s.fl_rest |= CPU_D; s.bus = 0x{op:02X}u; s.cyc += 2u; s.ins += 1u;"
        elif mn == "PHP":
            emitted = f"{{ inl_begin(&s, 0x{op:02X}u); uint8_t v_ = (uint8_t)(inl_pack_p(&s) | CPU_U | CPU_B); n->ram[0x100u | s.s--] = v_; s.bus = v_; s.cyc += 3u; s.ins += 1u; }}"
        elif mn == "PLP":
            emitted = f"{{ inl_begin(&s, 0x{op:02X}u); uint8_t v_ = n->ram[0x100u | (uint8_t)(++s.s)]; s.c = v_ & 1u; s.z = (v_ >> 1) & 1u; s.v = (v_ >> 6) & 1u; s.n = v_ >> 7; s.fl_rest = v_ & 0x3Cu; s.bus = v_; s.cyc += 4u; s.ins += 1u; }}"
        elif mn == "TAX":
            emitted = f"inl_begin(&s, 0x{op:02X}u); s.x = s.a; inl_nz(&s, s.x); s.bus = 0x{op:02X}u; s.cyc += 2u; s.ins += 1u;"
        elif mn == "TAY":
            emitted = f"inl_begin(&s, 0x{op:02X}u); s.y = s.a; inl_nz(&s, s.y); s.bus = 0x{op:02X}u; s.cyc += 2u; s.ins += 1u;"
        elif mn == "TXA":
            emitted = f"inl_begin(&s, 0x{op:02X}u); s.a = s.x; inl_nz(&s, s.a); s.bus = 0x{op:02X}u; s.cyc += 2u; s.ins += 1u;"
        elif mn == "TYA":
            emitted = f"inl_begin(&s, 0x{op:02X}u); s.a = s.y; inl_nz(&s, s.a); s.bus = 0x{op:02X}u; s.cyc += 2u; s.ins += 1u;"
        elif mn == "INX":
            emitted = f"inl_begin(&s, 0x{op:02X}u); s.x = (uint8_t)(s.x + 1u); inl_nz(&s, s.x); s.bus = 0x{op:02X}u; s.cyc += 2u; s.ins += 1u;"
        elif mn == "INY":
            emitted = f"inl_begin(&s, 0x{op:02X}u); s.y = (uint8_t)(s.y + 1u); inl_nz(&s, s.y); s.bus = 0x{op:02X}u; s.cyc += 2u; s.ins += 1u;"
        elif mn == "DEX":
            emitted = f"inl_begin(&s, 0x{op:02X}u); s.x = (uint8_t)(s.x - 1u); inl_nz(&s, s.x); s.bus = 0x{op:02X}u; s.cyc += 2u; s.ins += 1u;"
        elif mn == "DEY":
            emitted = f"inl_begin(&s, 0x{op:02X}u); s.y = (uint8_t)(s.y - 1u); inl_nz(&s, s.y); s.bus = 0x{op:02X}u; s.cyc += 2u; s.ins += 1u;"
        elif mn == "PHA":
            emitted = f"inl_begin(&s, 0x{op:02X}u); n->ram[0x100u | s.s--] = s.a; s.bus = s.a; s.cyc += 3u; s.ins += 1u;"
        elif mn == "PLA":
            emitted = f"inl_begin(&s, 0x{op:02X}u); s.a = n->ram[0x100u | (uint8_t)(++s.s)]; inl_nz(&s, s.a); s.bus = s.a; s.cyc += 4u; s.ins += 1u;"
        elif mn == "TXS":
            emitted = f"inl_begin(&s, 0x{op:02X}u); s.s = s.x; s.bus = 0x{op:02X}u; s.cyc += 2u; s.ins += 1u;"
        elif mn == "TSX":
            emitted = f"inl_begin(&s, 0x{op:02X}u); s.x = s.s; inl_nz(&s, s.x); s.bus = 0x{op:02X}u; s.cyc += 2u; s.ins += 1u;"
        elif mode == "acc":
            if mn == "ASL":
                emitted = f"inl_begin(&s, 0x{op:02X}u); s.c = s.a >> 7; s.a = (uint8_t)(s.a << 1); inl_nz(&s, s.a); s.bus = 0x{op:02X}u; s.cyc += 2u; s.ins += 1u;"
            elif mn == "LSR":
                emitted = f"inl_begin(&s, 0x{op:02X}u); s.c = s.a & 1u; s.a >>= 1; inl_nz(&s, s.a); s.bus = 0x{op:02X}u; s.cyc += 2u; s.ins += 1u;"
            elif mn == "ROL":
                emitted = f"{{ inl_begin(&s, 0x{op:02X}u); uint8_t oc = s.c; s.c = s.a >> 7; s.a = (uint8_t)((s.a << 1) | oc); inl_nz(&s, s.a); s.bus = 0x{op:02X}u; }} s.cyc += 2u; s.ins += 1u;"
            elif mn == "ROR":
                emitted = f"{{ inl_begin(&s, 0x{op:02X}u); uint8_t oc = s.c; s.c = s.a & 1u; s.a = (uint8_t)((s.a >> 1) | (oc << 7)); inl_nz(&s, s.a); s.bus = 0x{op:02X}u; }} s.cyc += 2u; s.ins += 1u;"

        if emitted is not None:
            lines.append(f"        {emitted}")
        else:
            is_store = mn in ("STA", "STX", "STY")
            is_rmw = mn in ("INC", "DEC", "ASL", "LSR", "ROL", "ROR")
            is_mmio = (ln == 3 and 0x2000 <= arg < 0x8000 and not (not is_store and mode in ("abx", "aby") and 0x7F00 <= arg < 0x8000))
            is_7f_rom_rd = (ln == 3 and not is_store and mode in ("abx", "aby") and 0x7F00 <= arg < 0x8000)
            is_mapper_wr = (ln == 3 and is_store and (arg >= 0x8000 or (mode == "abs" and arg == 0x4014)))
            needs_ppu_sync = is_mapper_wr or (is_mmio and arg < 0x4000)
            sync_chk = f"if (inl_need_ppu_sync(n, &s)) {{ if (!s.ins) return 0; inl_yield(n, &s, 0x{pc:04X}u); return 1; }} " if needs_ppu_sync else ""
            if is_mapper_wr:
                ea_code, _ = ea_expr(mode, arg)
                reg = {"STA": "s.a", "STX": "s.x", "STY": "s.y"}[mn]
                if mode in ("abx", "aby"):
                    lines.append(f"        {{ {sync_chk}uint16_t ea_ = {ea_code}; inl_begin(&s, 0x{op:02X}u); (void)inl_mmio_wr_idx(n, &s, 0x{arg:04X}u, ea_, {reg}, {cyc}u); s.ins += 1u; inl_yield(n, &s, 0x{next_pc:04X}u); return 1; }}")
                else:
                    lines.append(f"        {{ {sync_chk}inl_begin(&s, 0x{op:02X}u); (void)inl_mmio_wr(n, &s, 0x{arg:04X}u, {reg}, {cyc}u); s.ins += 1u; inl_yield(n, &s, 0x{next_pc:04X}u); return 1; }}")
                continue
            elif is_mmio:
                ea_code, _ = ea_expr(mode, arg)
                if is_store:
                    reg = {"STA": "s.a", "STX": "s.x", "STY": "s.y"}[mn]
                    if mode in ("abx", "aby"):
                        lines.append(f"        {{ {sync_chk}uint16_t ea_ = {ea_code}; if (ea_ == 0x4014u || ea_ >= 0x4020u) {{ if (!s.ins) return 0; inl_yield(n, &s, 0x{pc:04X}u); return 1; }} inl_begin(&s, 0x{op:02X}u); int y_ = inl_mmio_wr_idx(n, &s, 0x{arg:04X}u, ea_, {reg}, {cyc}u); s.ins += 1u; if (y_) {{ inl_yield(n, &s, 0x{next_pc:04X}u); return 1; }} }}")
                    else:
                        lines.append(f"        {{ {sync_chk}inl_begin(&s, 0x{op:02X}u); int y_ = inl_mmio_wr(n, &s, 0x{arg:04X}u, {reg}, {cyc}u); s.ins += 1u; if (y_) {{ inl_yield(n, &s, 0x{next_pc:04X}u); return 1; }} }}")
                else:
                    rd_expr = f"inl_mmio_rd(n, &s, 0x{arg:04X}u, {cyc}u, 0x{(arg >> 8):02X}u)"
                    irq_chk = f"if (n->cpu.irq) {{ inl_yield(n, &s, 0x{next_pc:04X}u); return 1; }}"
                    if mn == "LDA":
                        lines.append(f"        {{ {sync_chk}inl_begin(&s, 0x{op:02X}u); s.a = {rd_expr}; inl_nz(&s, s.a); s.ins += 1u; {irq_chk} }}")
                    elif mn == "LDX":
                        lines.append(f"        {{ {sync_chk}inl_begin(&s, 0x{op:02X}u); s.x = {rd_expr}; inl_nz(&s, s.x); s.ins += 1u; {irq_chk} }}")
                    elif mn == "LDY":
                        lines.append(f"        {{ {sync_chk}inl_begin(&s, 0x{op:02X}u); s.y = {rd_expr}; inl_nz(&s, s.y); s.ins += 1u; {irq_chk} }}")
                    elif mn == "ORA":
                        lines.append(f"        {{ {sync_chk}inl_begin(&s, 0x{op:02X}u); s.a |= {rd_expr}; inl_nz(&s, s.a); s.ins += 1u; {irq_chk} }}")
                    elif mn == "AND":
                        lines.append(f"        {{ {sync_chk}inl_begin(&s, 0x{op:02X}u); s.a &= {rd_expr}; inl_nz(&s, s.a); s.ins += 1u; {irq_chk} }}")
                    elif mn == "EOR":
                        lines.append(f"        {{ {sync_chk}inl_begin(&s, 0x{op:02X}u); s.a ^= {rd_expr}; inl_nz(&s, s.a); s.ins += 1u; {irq_chk} }}")
                    elif mn == "BIT":
                        lines.append(f"        {{ {sync_chk}inl_begin(&s, 0x{op:02X}u); uint8_t v = {rd_expr}; s.z = (s.a & v) == 0; s.n = v >> 7; s.v = (v >> 6) & 1u; s.ins += 1u; {irq_chk} }}")
                    elif mn == "ADC":
                        lines.append(f"        {{ {sync_chk}inl_begin(&s, 0x{op:02X}u); inl_adc(&s, {rd_expr}); s.ins += 1u; {irq_chk} }}")
                    elif mn == "SBC":
                        lines.append(f"        {{ {sync_chk}inl_begin(&s, 0x{op:02X}u); inl_adc(&s, (uint8_t)(({rd_expr}) ^ 0xFFu)); s.ins += 1u; {irq_chk} }}")
                    elif mn == "CMP":
                        lines.append(f"        {{ {sync_chk}inl_begin(&s, 0x{op:02X}u); inl_cmp(&s, s.a, {rd_expr}); s.ins += 1u; {irq_chk} }}")
                    elif mn == "CPX":
                        lines.append(f"        {{ {sync_chk}inl_begin(&s, 0x{op:02X}u); inl_cmp(&s, s.x, {rd_expr}); s.ins += 1u; {irq_chk} }}")
                    elif mn == "CPY":
                        lines.append(f"        {{ {sync_chk}inl_begin(&s, 0x{op:02X}u); inl_cmp(&s, s.y, {rd_expr}); s.ins += 1u; {irq_chk} }}")
            else:
                if mode == "imm":
                    pre = ""
                    val_code = f"0x{arg:02X}u"
                    cyc_code = f"{cyc}u"
                    pen_code = ""
                elif mode == "izy":
                    pre = f"uint16_t ea = 0; unsigned pg = 0; if (!inl_izy_addr(n, &s, 0x{arg:02X}u, {1 if is_store else 0}, &ea, &pg)) {{ if (!s.ins) return 0; inl_yield(n, &s, 0x{pc:04X}u); return 1; }} "
                    ea_code = "ea"
                    val_code = f"inl_rd(n, {bank}u, ea)"
                    cyc_code = f"{cyc}u + pg" if pg is not None else f"{cyc}u"
                    pen_code = " s.tail_pen = (uint8_t)pg;" if pg is not None else ""
                elif mode == "izx":
                    pre = f"uint16_t ea = 0; if (!inl_izx_addr(n, &s, 0x{arg:02X}u, {1 if is_store else 0}, &ea)) {{ if (!s.ins) return 0; inl_yield(n, &s, 0x{pc:04X}u); return 1; }} "
                    ea_code = "ea"
                    val_code = f"inl_rd(n, {bank}u, ea)"
                    cyc_code = f"{cyc}u"
                    pen_code = ""
                elif is_7f_rom_rd:
                    ea_code, _ = ea_expr(mode, arg)
                    pre = f"uint16_t ea_ = {ea_code}; if (ea_ < 0x8000u) {{ if (!s.ins) return 0; inl_yield(n, &s, 0x{pc:04X}u); return 1; }} "
                    val_code = f"rom_read(n->rom, {bank}u, ea_)"
                    cyc_code = f"{cyc + 1}u"
                    pen_code = " s.tail_pen = 1u;"
                else:
                    ea_code, pg_expr = ea_expr(mode, arg)
                    pre = ""
                    val_code = f"inl_rd(n, {bank}u, {ea_code})"
                    cyc_code = f"{cyc}u + {pg_expr}" if (pg is not None and pg_expr) else f"{cyc}u"
                    pen_code = f" s.tail_pen = (uint8_t){pg_expr};" if (pg is not None and pg_expr) else ""

                if is_store:
                    reg = {"STA": "s.a", "STX": "s.x", "STY": "s.y"}[mn]
                    lines.append(f"        {{ {pre}inl_begin(&s, 0x{op:02X}u); n->ram[({ea_code}) & 0x7FFu] = {reg}; s.bus = {reg}; s.cyc += {cyc_code}; s.ins += 1u; }}")
                elif is_rmw:
                    if mn == "INC":
                        op_c = "v = (uint8_t)(v + 1u); inl_nz(&s, v);"
                    elif mn == "DEC":
                        op_c = "v = (uint8_t)(v - 1u); inl_nz(&s, v);"
                    elif mn == "ASL":
                        op_c = "s.c = v >> 7; v = (uint8_t)(v << 1); inl_nz(&s, v);"
                    elif mn == "LSR":
                        op_c = "s.c = v & 1u; v >>= 1; inl_nz(&s, v);"
                    elif mn == "ROL":
                        op_c = "uint8_t oc = s.c; s.c = v >> 7; v = (uint8_t)((v << 1) | oc); inl_nz(&s, v);"
                    elif mn == "ROR":
                        op_c = "uint8_t oc = s.c; s.c = v & 1u; v = (uint8_t)((v >> 1) | (oc << 7)); inl_nz(&s, v);"
                    lines.append(f"        {{ inl_begin(&s, 0x{op:02X}u); uint16_t a_ = ({ea_code}) & 0x7FFu; uint8_t v = n->ram[a_]; {op_c} n->ram[a_] = v; s.bus = v; s.cyc += {cyc_code}; s.ins += 1u; }}")
                elif mn == "LDA":
                    lines.append(f"        {{ {pre}inl_begin(&s, 0x{op:02X}u); s.a = {val_code}; s.bus = s.a; inl_nz(&s, s.a); s.cyc += {cyc_code};{pen_code} s.ins += 1u; }}")
                elif mn == "LDX":
                    lines.append(f"        {{ {pre}inl_begin(&s, 0x{op:02X}u); s.x = {val_code}; s.bus = s.x; inl_nz(&s, s.x); s.cyc += {cyc_code};{pen_code} s.ins += 1u; }}")
                elif mn == "LDY":
                    lines.append(f"        {{ {pre}inl_begin(&s, 0x{op:02X}u); s.y = {val_code}; s.bus = s.y; inl_nz(&s, s.y); s.cyc += {cyc_code};{pen_code} s.ins += 1u; }}")
                elif mn == "ORA":
                    lines.append(f"        {{ {pre}inl_begin(&s, 0x{op:02X}u); uint8_t v_ = {val_code}; s.bus = v_; s.a |= v_; inl_nz(&s, s.a); s.cyc += {cyc_code};{pen_code} s.ins += 1u; }}")
                elif mn == "AND":
                    lines.append(f"        {{ {pre}inl_begin(&s, 0x{op:02X}u); uint8_t v_ = {val_code}; s.bus = v_; s.a &= v_; inl_nz(&s, s.a); s.cyc += {cyc_code};{pen_code} s.ins += 1u; }}")
                elif mn == "EOR":
                    lines.append(f"        {{ {pre}inl_begin(&s, 0x{op:02X}u); uint8_t v_ = {val_code}; s.bus = v_; s.a ^= v_; inl_nz(&s, s.a); s.cyc += {cyc_code};{pen_code} s.ins += 1u; }}")
                elif mn == "BIT":
                    lines.append(f"        {{ inl_begin(&s, 0x{op:02X}u); uint8_t v = {val_code}; s.bus = v; s.z = (s.a & v) == 0; s.n = v >> 7; s.v = (v >> 6) & 1u; s.cyc += {cyc_code}; s.ins += 1u; }}")
                elif mn == "ADC":
                    lines.append(f"        {{ {pre}inl_begin(&s, 0x{op:02X}u); uint8_t v_ = {val_code}; s.bus = v_; inl_adc(&s, v_); s.cyc += {cyc_code};{pen_code} s.ins += 1u; }}")
                elif mn == "SBC":
                    lines.append(f"        {{ {pre}inl_begin(&s, 0x{op:02X}u); uint8_t v_ = {val_code}; s.bus = v_; inl_adc(&s, (uint8_t)(v_ ^ 0xFFu)); s.cyc += {cyc_code};{pen_code} s.ins += 1u; }}")
                elif mn == "CMP":
                    lines.append(f"        {{ {pre}inl_begin(&s, 0x{op:02X}u); uint8_t v_ = {val_code}; s.bus = v_; inl_cmp(&s, s.a, v_); s.cyc += {cyc_code};{pen_code} s.ins += 1u; }}")
                elif mn == "CPX":
                    lines.append(f"        {{ inl_begin(&s, 0x{op:02X}u); uint8_t v_ = {val_code}; s.bus = v_; inl_cmp(&s, s.x, v_); s.cyc += {cyc_code}; s.ins += 1u; }}")
                elif mn == "CPY":
                    lines.append(f"        {{ inl_begin(&s, 0x{op:02X}u); uint8_t v_ = {val_code}; s.bus = v_; inl_cmp(&s, s.y, v_); s.cyc += {cyc_code}; s.ins += 1u; }}")

        if fallthrough_exit:
            lines.append(f"        inl_yield(n, &s, 0x{next_pc:04X}u); return 1;")
        elif idx + 1 < len(insns) and insns[idx + 1][0] != pc + ln:
            # Discontiguous decoded block (unreachable gap skipped by BFS): jump to next sequential address!
            if next_pc in addr_set:
                lines.append(f"        goto {pfx}{next_pc:04X};")
            else:
                lines.append(f"        inl_yield(n, &s, 0x{next_pc:04X}u); return 1;")

    lines.append("}")
    return "\n".join(lines)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--rom", type=Path, default=DEFAULT_ROM)
    ap.add_argument("--write-leaf", type=Path, default=None)
    ap.add_argument("--write-dag", type=Path, default=None)
    ap.add_argument("--write-inline", type=Path, default=None)
    args = ap.parse_args()

    rom_prg = args.rom.read_bytes()[16:]
    disp = (REPO / "src" / "game" / "m15_dispatch.c").read_text(encoding="utf-8")
    linked = []
    all_starts = set()
    for m in re.finditer(r'\{\s*(\d+),\s*0x([0-9A-Fa-f]+)u,\s*0x([0-9A-Fa-f]+)u,\s*0x([0-9A-Fa-f]+)u,\s*(\d+),\s*"([^"]+)",\s*(\w+|NULL)\s*\}', disp):
        b, st, en, fl, est, name, fn = int(m.group(1)), int(m.group(2), 16), int(m.group(3), 16), int(m.group(4), 16), int(m.group(5)), m.group(6), m.group(7)
        all_starts.add((b, st))
        if (b, st) not in HANDWRITTEN:
            linked.append((b, st, en, fl, name, fn != "NULL"))

    leaves = []
    dags = []
    inlines = []
    reasons = {}
    for b, st, en, fl, name, has_c in linked:
        if has_c:
            dec, why = decode_span(rom_prg, b, st, en)
            if dec:
                insns, targets = dec
                simple = analyze_simple_leaf(insns, targets, b, st, en)
                if simple:
                    simple["name"] = name
                    leaves.append(simple)
                else:
                    dags.append((b, st, en, name, insns, targets))
                continue
        idec, iwhy = decode_inline_span(rom_prg, b, st, en, fl)
        if idec:
            insns, targets, int_jsr_rets, cont_entries, chk_pcs, has_loop, has_mmio, max_step_cyc, entry_step_cyc, cont_steps = idec
            cont_entries = [c for c in cont_entries if (b, c) not in all_starts and c not in (0xFFCB, 0xFFDF)]
            inlines.append((b, st, en, fl, name, insns, targets, int_jsr_rets, cont_entries, chk_pcs, has_loop, has_mmio, max_step_cyc, entry_step_cyc, cont_steps))
        else:
            reasons[iwhy] = reasons.get(iwhy, 0) + 1

    total_conts = sum(len(r[8]) for r in inlines)
    mmio_cnt = sum(1 for r in inlines if r[11])
    max_step_all = max((r[12] for r in inlines), default=0)
    print(f"Tier 1A simple straight-line leaves: {len(leaves)}")
    print(f"Tier 1B DAG & full-flag leaves:      {len(dags)}")
    print(f"Tier 2B inline exact routs:          {len(inlines)} ({mmio_cnt} single-slice MMIO, {total_conts} continuations, max_step_cyc<={max_step_all})")
    print(f"Total auto-generated contracts:      {len(leaves) + len(dags) + len(inlines)} (+ {len(HANDWRITTEN)} hand-written = {len(leaves) + len(dags) + len(inlines) + len(HANDWRITTEN)})")
    by_bank = {}
    for b, *_ in inlines:
        by_bank[b] = by_bank.get(b, 0) + 1
    print("  Tier 2B by bank:", dict(sorted(by_bank.items())))
    print("  Remaining rejections:", sorted(reasons.items(), key=lambda kv: -kv[1])[:10])

    if args.write_leaf:
        out = [
            "/* Auto-generated by tools/m6/m15_gen_contracts.py -- DO NOT EDIT BY HAND.",
            " * Pure metadata descriptors (bank, span, cycle/insn counts, page-cross base_lo, flag rules).",
            " * Contains ZERO ROM data bytes; every entry is verified by m15_contracts + 1P/2P m15_lockstep. */",
        ]
        for r in leaves:
            pg_entries = []
            for idx in range(4):
                if idx < len(r["pg"]):
                    reg, lo = r["pg"][idx]
                    pg_entries.append(f"{{{1 if reg == 'X' else 2}, 0x{lo:02X}u}}")
                else:
                    pg_entries.append("{0, 0}")
            out.append(
                f"    {{ ENTRY({r['bank']}, 0x{r['start']:04X}u), 0x{r['end']:04X}u, "
                f"{r['cycles']}u, {r['insns']}u, {r['nz_src']}, 0x{r['nz_arg']:04X}u, "
                f"{r['carry']}, {r['overflow']}, {len(r['pg'])}u, {{{', '.join(pg_entries)}}} }}, /* {r['name']} */"
            )
        args.write_leaf.write_text("\n".join(out) + "\n", encoding="utf-8", newline="\n")
        print(f"Wrote {len(leaves)} Tier 1A entries to {args.write_leaf}")

    if args.write_dag:
        reg_lines = [
            "/* Auto-generated by tools/m6/m15_gen_contracts.py -- DO NOT EDIT BY HAND.",
            " * Single-span, RTS-only acyclic leaf DAG contracts (zero ROM data bytes; runtime rom_read).",
            " * Verified by m15_contracts (1024+ inputs/entry) + full 1P/2P m15_lockstep. */",
            "#ifdef M15_DAG_FUNCS",
        ]
        for b, st, en, name, insns, targets in dags:
            reg_lines.append(emit_dag_fn(b, st, en, name, insns, targets))
        reg_lines.append("#elif defined(M15_DAG_TABLE)")
        for b, st, en, name, *_ in dags:
            reg_lines.append(f"    {{ ENTRY({b}, 0x{st:04X}u), 0x{en:04X}u, dag_b{b}_{st:04X} }}, /* {name} */")
        reg_lines.append("#endif")
        args.write_dag.write_text("\n".join(reg_lines) + "\n", encoding="utf-8", newline="\n")
        print(f"Wrote {len(dags)} Tier 1B DAG entries to {args.write_dag}")

    if args.write_inline:
        inlines.sort(key=lambda r: (r[0], r[1]))
        conts = []
        seen_cont = set()
        for b, st, en, fl, name, insns, targets, int_jsr_rets, cont_entries, chk_pcs, has_loop, has_mmio, max_step_cyc, entry_step_cyc, cont_steps in inlines:
            is_pure = 1 if (fl & 0x02) else 0
            for cpc in cont_entries:
                if (b, cpc) not in seen_cont:
                    seen_cont.add((b, cpc))
                    conts.append((b, cpc, st, en, max_step_cyc, cont_steps[cpc], is_pure, 1 if has_mmio else 0, name))
        conts.sort(key=lambda r: (r[0], r[1]))
        inl_lines = [
            "/* Auto-generated by tools/m6/m15_gen_contracts.py -- DO NOT EDIT BY HAND.",
            " * Tier 2B inline-timed exact routines (loops, stack, JSR + continuations, tail exits, single-slice MMIO).",
            " * Contains ZERO ROM data bytes (runtime rom_read); verified by m15_contracts + 1P/2P m15_lockstep. */",
            "#ifdef M15_INLINE_FUNCS",
        ]
        for b, st, en, fl, name, insns, targets, int_jsr_rets, cont_entries, chk_pcs, has_loop, has_mmio, max_step_cyc, entry_step_cyc, cont_steps in inlines:
            inl_lines.append(emit_inline_fn(b, st, en, name, insns, targets, int_jsr_rets, cont_entries, chk_pcs, has_loop))
        inl_lines.append("#elif defined(M15_INLINE_TABLE)")
        for b, st, en, fl, name, insns, targets, int_jsr_rets, cont_entries, chk_pcs, has_loop, has_mmio, max_step_cyc, entry_step_cyc, cont_steps in inlines:
            inl_lines.append(f"    {{ ENTRY({b}, 0x{st:04X}u), 0x{en:04X}u, {max_step_cyc}u, {entry_step_cyc}u, {1 if has_mmio else 0}u, inl_b{b}_{st:04X} }}, /* {name} */")
        inl_lines.append("#elif defined(M15_CONT_TABLE)")
        for b, cpc, st, en, max_step_cyc, entry_step_cyc, is_pure, is_mmio, name in conts:
            inl_lines.append(f"    {{ ENTRY({b}, 0x{cpc:04X}u), 0x{st:04X}u, 0x{en:04X}u, {max_step_cyc}u, {entry_step_cyc}u, {is_pure}u, {is_mmio}u, inl_b{b}_{st:04X} }}, /* {name} +${cpc - st:X} */")
        inl_lines.append("#endif")
        args.write_inline.write_text("\n".join(inl_lines) + "\n", encoding="utf-8", newline="\n")
        print(f"Wrote {len(inlines)} Tier 2B inline entries + {len(conts)} continuation entries to {args.write_inline}")


if __name__ == "__main__":
    main()
