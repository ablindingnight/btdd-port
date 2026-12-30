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
    (0, 0x83EB), (0, 0x84A6), (0, 0x8550), (0, 0x8609), (0, 0x8624),
    (0, 0x8F6A), (0, 0xA702), (0, 0xEE2D), (0, 0xFFEB),
    (3, 0x8C4A), (3, 0x910F),
    (6, 0x813D), (6, 0x81EB), (6, 0x81F7), (6, 0x9A09), (6, 0x9A21),
    (6, 0xA0A3), (6, 0xE59A),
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


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--rom", type=Path, default=DEFAULT_ROM)
    ap.add_argument("--write-leaf", type=Path, default=None)
    ap.add_argument("--write-dag", type=Path, default=None)
    args = ap.parse_args()

    rom_prg = args.rom.read_bytes()[16:]
    disp = (REPO / "src" / "game" / "m15_dispatch.c").read_text(encoding="utf-8")
    linked = []
    for m in re.finditer(r'\{\s*(\d+),\s*0x([0-9A-Fa-f]+)u,\s*0x([0-9A-Fa-f]+)u,\s*0x([0-9A-Fa-f]+)u,\s*(\d+),\s*"([^"]+)",\s*(\w+|NULL)\s*\}', disp):
        b, st, en, fl, est, name, fn = int(m.group(1)), int(m.group(2), 16), int(m.group(3), 16), int(m.group(4), 16), int(m.group(5)), m.group(6), m.group(7)
        if fn != "NULL" and (b, st) not in HANDWRITTEN:
            linked.append((b, st, en, name))

    leaves = []
    dags = []
    reasons = {}
    for b, st, en, name in linked:
        dec, why = decode_span(rom_prg, b, st, en)
        if not dec:
            reasons[why] = reasons.get(why, 0) + 1
            continue
        insns, targets = dec
        simple = analyze_simple_leaf(insns, targets, b, st, en)
        if simple:
            simple["name"] = name
            leaves.append(simple)
        else:
            dags.append((b, st, en, name, insns, targets))

    print(f"Tier 1A simple straight-line leaves: {len(leaves)}")
    print(f"Tier 1B DAG & full-flag leaves:      {len(dags)}")
    print(f"Total auto-generated contracts:      {len(leaves) + len(dags)} (+ 18 hand-written = {len(leaves) + len(dags) + 18})")
    by_bank = {}
    for b, *_ in dags:
        by_bank[b] = by_bank.get(b, 0) + 1
    print("  Tier 1B by bank:", dict(sorted(by_bank.items())))
    print("  Top rejections:", sorted(reasons.items(), key=lambda kv: -kv[1])[:10])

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


if __name__ == "__main__":
    main()
