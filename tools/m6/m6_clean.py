"""m6_clean.py: Sound intra-block dead-store eliminator and symbolic RAM normalizer for M6 C routines.

  python tools/m6/m6_clean.py --dry-run [--show N] [FILE ...]
  python tools/m6/m6_clean.py --apply [FILE ...]

Performs two 100%-sound, behavior-preserving cleanups on private/m6/*.c:
  1. Symbolic RAM normalization: upgrades raw `RAM(0xXXXX ...)` and `RAM(unknown_XXXX ...)`
     to canonical `btdd-decomp/src/ram.inc` (or `meta/btdd.meta`) symbol names, skipping any
     symbol that would shadow a local variable declared in the file.
  2. Intra-block backward dead-store elimination: deletes pure, side-effect-free assignments
     to `m->c`, `m->z`, `m->n`, `m->v`, `m->a`, `m->x`, `m->y` that are unconditionally
     overwritten later in the same straight-line basic block before any read, branch, label,
     return, or non-bus call. Every exit/call/branch state is bit-for-bit preserved.
  3. Write-only dead local cleanup: if removing dead flag stores leaves a local temporary
     (e.g. `cmp_res`) written only by pure side-effect-free assignments and never read,
     removes those dead assignments and its unused declaration so `-Wall -Wextra -Werror`
     stays warning-free.

Contains zero ROM data. Always re-verify with m15_export_game.py + full 1P/2P shadow parity.
"""
import argparse
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import m6_test  # noqa: E402

C_KEYWORDS = {
    'auto', 'break', 'case', 'char', 'const', 'continue', 'default', 'do', 'double',
    'else', 'enum', 'extern', 'float', 'for', 'goto', 'if', 'inline', 'int', 'long',
    'register', 'restrict', 'return', 'short', 'signed', 'sizeof', 'static', 'struct',
    'switch', 'typedef', 'union', 'unsigned', 'void', 'volatile', 'while', '_Bool',
    'bool', 'true', 'false', 'NULL', 'm',
}

# Calls that do NOT read or write m->a/x/y/c/z/n/v (only m->ram or m->ctx)
PURE_BUS_CALLS = {'RAM', 'bus_read', 'bus_write', 'm15_rom_read', 'm15_get_s', 'm15_delay_cycles'}

# Calls allowed inside the RHS of a deletable pure assignment (zero side effects)
SIDE_EFFECT_FREE_CALLS = {'RAM'}

CONTROL_RE = re.compile(
    r'\b(?:if|else|while|for|do|switch|case|default|goto|return|break|continue)\b'
)
LABEL_RE = re.compile(r'^\s*[A-Za-z_]\w*\s*:(?!:)')
PURE_M_ASSIGN_RE = re.compile(r'^m\s*->\s*([cznvaxy])\s*=\s*(.+)$')
PURE_LOCAL_FLAG_RE = re.compile(r'^([cznv])\s*=\s*(.+)$')
LOCAL_FLAG_READ_RE = re.compile(r'(?<![.\w>])([cznv])\b')
SIMPLE_FROM_M_RE = re.compile(r'^([A-Za-z_]\w*)\s*=\s*m\s*->\s*([cznvaxy])$')
SIMPLE_TO_M_RE = re.compile(r'^m\s*->\s*([cznvaxy])\s*=\s*([A-Za-z_]\w*)$')
VAR_MOD_RE = re.compile(r'\b([A-Za-z_]\w*)\s*(?:[+\-*/%&|^]|<<|>>)?=(?!=)|\b([A-Za-z_]\w*)\s*(?:\+\+|--)|(?:\+\+|--)\s*([A-Za-z_]\w*)\b|&\s*([A-Za-z_]\w*)\b')
M_FIELD_READ_RE = re.compile(r'\bm\s*->\s*([cznvaxy])\b')
M_FIELD_WRITE_RE = re.compile(r'\bm\s*->\s*([cznvaxy])\s*(?:[+\-*/%&|^]|<<|>>)?=(?!=)|\bm\s*->\s*([cznvaxy])\s*(?:\+\+|--)|(?:\+\+|--)\s*m\s*->\s*([cznvaxy])\b')
M_ALIAS_RE = re.compile(r'&\s*\(?\s*m\s*(?:->|\))|=\s*\(?\s*m\s*\)?\s*[;,]')
PAREN_LVAL_RE = re.compile(r'\(\s*([A-Za-z_]\w*(?:\s*->\s*[A-Za-z_]\w*)?)\s*\)')
UNMATCHED_MUT_RE = re.compile(r'\+\+|--|<<=|>>=|(?<![=!<>])=(?!=)')


def _strip_paren_lvalues(expr):
    """Iteratively unwrap parenthesized identifiers and `m->field` accesses: `((t))++` -> `t++`."""
    cur = expr
    while True:
        nxt = PAREN_LVAL_RE.sub(r'\1', cur)
        if nxt == cur:
            return cur
        cur = nxt


def _invalidate_same_as_for_expr(expr, same_as):
    """Conservatively invalidate tracked `m->field` / local aliases modified in `expr`.
    Handles parenthesized lvalues (`(t)++`, `++(t)`, `(m->a) = 5`), clears `same_as` on any
    indirect/pointer-dereference or subscript write (`*p = 5`, `p[0] = 5`), and clears `same_as`
    completely if any mutation operator remains unmatched."""
    norm = _strip_paren_lvalues(expr)
    # Any pointer dereference or non-RAM subscript write can alias an arbitrary local variable.
    norm_no_ram_lhs = re.sub(r'^\s*RAM\s*\([^()]*\)\s*(?:[+\-*/%&|^]|<<|>>)?=(?!=)', '', norm)
    if re.search(r'(?:^|[;,(=\s])\*\s*[^;]*(?:[+\-*/%&|^]?=|<<=|>>=|\+\+|--)', norm_no_ram_lhs):
        same_as.clear()
        return
    if re.search(r'\]\s*(?:[+\-*/%&|^]?=|<<=|>>=|\+\+|--)', norm_no_ram_lhs):
        same_as.clear()
        return
    for m_fw in M_FIELD_WRITE_RE.finditer(norm):
        fld = m_fw.group(1) or m_fw.group(2) or m_fw.group(3)
        same_as.pop(fld, None)
    norm_no_m = re.sub(r'\bm\s*->\s*[A-Za-z_]\w*', '', norm)
    for m_vw in VAR_MOD_RE.finditer(norm_no_m):
        var = m_vw.group(1) or m_vw.group(2) or m_vw.group(3) or m_vw.group(4)
        for k in [k for k, v in same_as.items() if v == var]:
            del same_as[k]
    # Remove recognized simple mutations; if any mutation operator still remains (e.g. complex lvalue),
    # conservatively clear all tracked aliases!
    rem = M_FIELD_WRITE_RE.sub('', norm)
    rem_no_m = re.sub(r'\bm\s*->\s*[A-Za-z_]\w*', '', rem)
    rem_clean = VAR_MOD_RE.sub('', rem_no_m)
    rem_clean = re.sub(r'^\s*RAM\s*\([^()]*\)\s*(?:[+\-*/%&|^]|<<|>>)?=(?!=)', '', rem_clean)
    if UNMATCHED_MUT_RE.search(rem_clean):
        same_as.clear()
CALL_RE = re.compile(r'\b([A-Za-z_]\w*)\s*\(')
RAM_ARG_HEX_RE = re.compile(r'\bRAM\s*\(\s*0x([0-9A-Fa-f]+)u?\b')
RAM_ARG_UNK_RE = re.compile(r'\bRAM\s*\(\s*unknown_([0-9A-Fa-f]{4})\b')
SINGLE_DECL_RE = re.compile(
    r'^(\s*)(?:(?:const|unsigned|signed)\s+)*(?:u?int(?:8|16|32)_t|int|unsigned|char|bool|long)\s+'
    r'([A-Za-z_]\w*)\s*;\s*$'
)
MULTI_DECL_RE = re.compile(
    r'^(\s*(?:(?:const|unsigned|signed)\s+)*(?:u?int(?:8|16|32)_t|int|unsigned|char|bool|long)\s+)'
    r'([^;{}()\n]+)(\s*;\s*)$'
)


def load_ram_map():
    """Return {addr: canonical_name} for all named <0x800 RAM symbols (excluding unknown_XXXX)."""
    addr_to_name = {}
    for nm, addr, _sz, _kind, _naming in m6_test.ram_names():
        if addr < 0x800 and nm.isidentifier() and nm not in C_KEYWORDS and not nm.startswith('unknown_'):
            addr_to_name.setdefault(addr, nm)
    return addr_to_name


def find_local_decls(text):
    """Collect local variable / parameter identifiers declared in a C file."""
    decls = set()
    for m_d in re.finditer(
        r'\b(?:u?int(?:8|16|32)_t|int|unsigned|char|bool|long)\s+([^;(){}\n]+)', text
    ):
        for part in m_d.group(1).split(','):
            m_id = re.match(r'^\s*\*?\s*([A-Za-z_]\w*)', part)
            if m_id:
                decls.add(m_id.group(1))
    return decls


def strip_comments_line(line, in_block):
    """Return (code_only, new_in_block) for a single line, replacing comments/strings safely."""
    out = []
    i = 0
    n = len(line)
    in_str = None
    while i < n:
        ch = line[i]
        if in_block:
            if ch == '*' and i + 1 < n and line[i + 1] == '/':
                in_block = False
                i += 2
            else:
                i += 1
        elif in_str:
            out.append(ch)
            if ch == '\\' and i + 1 < n:
                out.append(line[i + 1])
                i += 2
            elif ch == in_str:
                in_str = None
                i += 1
            else:
                i += 1
        else:
            if ch == '/' and i + 1 < n and line[i + 1] == '/':
                break
            if ch == '/' and i + 1 < n and line[i + 1] == '*':
                in_block = True
                i += 2
            elif ch in ('"', "'"):
                in_str = ch
                out.append(ch)
                i += 1
            else:
                out.append(ch)
                i += 1
    return ''.join(out), in_block


def is_side_effect_free_rhs(rhs):
    """True iff C expression rhs has no assignments, inc/dec, or side-effecting calls."""
    if '++' in rhs or '--' in rhs or '<<=' in rhs or '>>=' in rhs:
        return False
    # Reject assignment operators (=, +=, -=, etc.) while allowing ==, !=, <=, >=
    if re.search(r'(?<![=!<>])=(?!=)', rhs):
        return False
    for m_c in CALL_RE.finditer(rhs):
        if m_c.group(1) not in SIDE_EFFECT_FREE_CALLS:
            return False
    return True


def has_barrier_call(stmt):
    """True iff stmt calls any function that may inspect or modify m->a/x/y/c/z/n/v."""
    for m_c in CALL_RE.finditer(stmt):
        if m_c.group(1) not in PURE_BUS_CALLS:
            return True
    return False


def split_top_level_stmts(code):
    """Split a simple single-line sequence of `;`-terminated statements outside parens.
    Returns None if unbalanced parens, trailing non-whitespace after last `;`, or empty."""
    stmts = []
    depth = 0
    start = 0
    for i, ch in enumerate(code):
        if ch == '(':
            depth += 1
        elif ch == ')':
            depth -= 1
            if depth < 0:
                return None
        elif ch == ';' and depth == 0:
            part = code[start:i].strip()
            if not part:
                return None
            stmts.append(part)
            start = i + 1
    if depth != 0:
        return None
    if code[start:].strip():
        return None
    return stmts if stmts else None


def symbolize_ram(text, addr_to_name):
    """Upgrade RAM(0xXXXX...) and RAM(unknown_XXXX...) outside comments/strings."""
    locals_ = find_local_decls(text)
    count = 0
    lines = text.splitlines(keepends=True)
    out = []
    in_block = False

    def repl_code(seg):
        nonlocal count

        def sub_hex(m):
            nonlocal count
            val = int(m.group(1), 16)
            nm = addr_to_name.get(val)
            if nm and nm not in locals_:
                count += 1
                return 'RAM(' + nm
            return m.group(0)

        def sub_unk(m):
            nonlocal count
            val = int(m.group(1), 16)
            nm = addr_to_name.get(val)
            if nm and nm not in locals_:
                count += 1
                return 'RAM(' + nm
            return m.group(0)

        seg = RAM_ARG_HEX_RE.sub(sub_hex, seg)
        seg = RAM_ARG_UNK_RE.sub(sub_unk, seg)
        return seg

    for line in lines:
        # Preserve comments verbatim by splitting code vs comment segments on the line
        res = []
        i = 0
        n = len(line)
        seg_start = 0
        while i < n:
            if in_block:
                end = line.find('*/', i)
                if end == -1:
                    res.append(line[i:])
                    i = n
                else:
                    res.append(line[i:end + 2])
                    i = end + 2
                    seg_start = i
                    in_block = False
            else:
                if line[i:i + 2] == '//':
                    res.append(repl_code(line[seg_start:i]))
                    res.append(line[i:])
                    i = n
                    seg_start = n
                elif line[i:i + 2] == '/*':
                    res.append(repl_code(line[seg_start:i]))
                    end = line.find('*/', i + 2)
                    if end == -1:
                        res.append(line[i:])
                        i = n
                        seg_start = n
                        in_block = True
                    else:
                        res.append(line[i:end + 2])
                        i = end + 2
                        seg_start = i
                else:
                    i += 1
        if seg_start < n and not in_block:
            res.append(repl_code(line[seg_start:]))
        out.append(''.join(res))
    return ''.join(out), count


def is_unbraced_ctrl_header(code_stripped):
    """True if a stripped code line is an unbraced control header like `if (...)` or `else`."""
    if not code_stripped:
        return False
    if code_stripped.endswith('{') or code_stripped.endswith(';'):
        return False
    return bool(re.match(r'^(?:if|else|while|for|do)\b', code_stripped))


def _classify_lines(lines):
    """Classify every line for comments, multi-line control headers, and unbraced control bodies.
    Multi-line `if (x &&\n y)` headers keep paren depth until the closing `)` and mark both every
    header continuation line AND the immediately following unbraced body line as barriers."""
    n = len(lines)
    codes = []
    line_has_comment = []
    is_barrier_line = [False] * n
    in_block = False
    prev_was_unbraced = False
    ctrl_paren_depth = 0
    in_ctrl_hdr = False
    stmt_paren_depth = 0

    for i, raw in enumerate(lines):
        code, next_block = strip_comments_line(raw.rstrip('\r\n'), in_block)
        had_comment = (in_block or next_block or '//' in raw or '/*' in raw)
        in_block = next_block
        codes.append(code)
        line_has_comment.append(had_comment)

        stripped = code.strip()
        if not stripped:
            continue

        if in_ctrl_hdr:
            is_barrier_line[i] = True
            ctrl_paren_depth += stripped.count('(') - stripped.count(')')
            if ctrl_paren_depth <= 0:
                ctrl_paren_depth = 0
                in_ctrl_hdr = False
                if not stripped.endswith('{') and not stripped.endswith(';'):
                    prev_was_unbraced = True
            continue

        if prev_was_unbraced:
            is_barrier_line[i] = True
            prev_was_unbraced = False

        if stmt_paren_depth > 0:
            is_barrier_line[i] = True
            stmt_paren_depth += stripped.count('(') - stripped.count(')')
            if stmt_paren_depth < 0:
                stmt_paren_depth = 0
            continue

        if is_unbraced_ctrl_header(stripped):
            is_barrier_line[i] = True
            d = stripped.count('(') - stripped.count(')')
            if d > 0:
                in_ctrl_hdr = True
                ctrl_paren_depth = d
            else:
                prev_was_unbraced = True
            continue

        # Any other line with unbalanced parens or missing terminator (`;`, `{`, `}`, `:`) starts a multi-line stmt
        d = stripped.count('(') - stripped.count(')')
        if d > 0:
            is_barrier_line[i] = True
            stmt_paren_depth = d
        elif not stripped.startswith('#') and not stripped.endswith((';', '{', '}', ':')):
            is_barrier_line[i] = True
            prev_was_unbraced = True

    return codes, line_has_comment, is_barrier_line


HEADER_KEY_RE = re.compile(r'/\*\s*([A-Za-z_]\w*)\s*:\s*bank\s+(\d+)\s+\$([0-9A-Fa-f]{4})')
SINGLE_CALL_RE = re.compile(r'^([A-Za-z_]\w*)\s*\(\s*m\s*\)$')


def _bank_has_v_reader(mem):
    """True iff any decoded instruction in this 32KB bank is bvc (0x50), bvs (0x70), or php (0x08)."""
    # Conservative raw byte scan: even stricter than decoded scan — if the opcode byte never occurs
    # in code (or we check decoded routines), we know with 100% certainty V cannot be read.
    import m6_pick, m6_prompt
    for r in m6_pick.routines():
        a = r['start']
        while a <= r['end']:
            d = m6_prompt.decode(mem, a)
            if d is None:
                break
            if d[0] in ('bvc', 'bvs', 'php'):
                return True
            a += d[2]
    return False


def _callee_flag_reads_6502(banks, bank, start, bank_reads_v=None, budget=2500):
    """Conservative 6502 live-in flag set (subset of {'c','z','n','v'}) at (bank, start).
    Follows intra-bank branches/jumps/calls AND constant cross-bank far_call ($FFCB) trampolines
    (ldx #slot; ldy #bank; jsr/jmp $FFCB). Any budget/indirect/unknown exit conservatively marks
    still-pending flags as READ (excluding 'v' if no bank reachable reads 'v'); only a clean
    return (rts) or overwrite removes a pending flag."""
    import m6_prompt
    FLAGS = frozenset('cznv')
    live = set()
    # work item: (bank, pc, pending, rets, imm_x, imm_y)
    work = [(bank, start, FLAGS, (), None, None)]
    seen = set()
    steps = 0

    def conservative_leak(cur_b, pend):
        if bank_reads_v is not None and not bank_reads_v.get(cur_b, True):
            return pend - frozenset('v')
        return pend

    while work:
        cur_b, pc, pending, rets, imm_x, imm_y = work.pop()
        while pending:
            steps += 1
            if steps > budget or (cur_b, pc, pending, rets) in seen:
                if steps > budget:
                    live |= conservative_leak(cur_b, pending)
                break
            seen.add((cur_b, pc, pending, rets))
            mem = banks[cur_b]
            e = m6_prompt.decode(mem, pc)
            if e is None:
                live |= conservative_leak(cur_b, pending)
                break
            mn, mode, n, v = e
            rd, wr = m6_prompt._uses(mn, mode)
            if mn == 'php':
                live |= pending
                break
            live |= (rd & FLAGS) & pending
            pending = pending - (rd & FLAGS) - (wr & FLAGS)
            if mn == 'ldx':
                imm_x = v if mode == 'imm' else None
            elif mn in ('tax', 'inx', 'dex', 'tsx'):
                imm_x = None
            if mn == 'ldy':
                imm_y = v if mode == 'imm' else None
            elif mn in ('tay', 'iny', 'dey'):
                imm_y = None
            if mn in ('rti', 'brk') or (mn == 'jmp' and mode == 'ind'):
                live |= conservative_leak(cur_b, pending)
                break
            if mn == 'rts':
                if not rets:
                    break  # clean return
                (cur_b, pc), rets = rets[-1], rets[:-1]
                imm_x = imm_y = None
                continue
            if mn == 'jsr':
                if v == 0xFFCB and imm_x is not None and imm_y is not None and imm_x < 0x80 and imm_y < 8 and len(rets) <= 4:
                    pending = pending - frozenset('zn')
                    rets = rets + ((cur_b, (pc + 3) & 0xFFFF),)
                    cur_b, pc = imm_y, 0x8000 + imm_x
                    imm_x = imm_y = None
                    continue
                if v == 0xFFCB and imm_y is not None and imm_y < 8:
                    # Unknown slot in known bank `imm_y`: $FFCB overwrites z,n; only leak c (and v if bank reads v)
                    pending = pending - frozenset('zn')
                    live |= conservative_leak(imm_y, pending)
                    break
                if v < 0x8000 or v >= 0xFF70 or len(rets) > 4:
                    live |= conservative_leak(cur_b, pending)
                    break
                rets, pc = rets + ((cur_b, (pc + 3) & 0xFFFF),), v
                imm_x = imm_y = None
                continue
            if mn == 'jmp':
                if v == 0xFFCB and imm_x is not None and imm_y is not None and imm_x < 0x80 and imm_y < 8:
                    pending = pending - frozenset('zn')
                    cur_b, pc = imm_y, 0x8000 + imm_x
                    imm_x = imm_y = None
                    continue
                if v == 0xFFCB and imm_y is not None and imm_y < 8:
                    pending = pending - frozenset('zn')
                    live |= conservative_leak(imm_y, pending)
                    break
                if v < 0x8000 or v >= 0xFF70:
                    live |= conservative_leak(cur_b, pending)
                    break
                pc = v
                continue
            if mode == 'rel':
                work.append((cur_b, v, pending, rets, imm_x, imm_y))
            pc = (pc + n) & 0xFFFF
    return live


def build_callee_flag_reads_from_map(text_map):
    """Compute conservative transitive set of m->c/z/n/v flags each M6 C routine (and mid-routine
    entry point e_XXXX) may read. Uses exact 6502 live-in analysis when local ROM is present,
    falling back to pure C-source fixed-point propagation otherwise."""
    import m6_pick, m6_prompt  # local ROM-free metadata loader
    out = {}

    if os.path.isfile(m6_test.ROM):
        raw = open(m6_test.ROM, 'rb').read()[16:]
        banks = [raw[b * 0x8000:(b + 1) * 0x8000] for b in range(8)]
        # Check per-bank whether any routine ever reads V without an immediately preceding BIT
        bank_reads_v = {b: False for b in range(8)}
        for r in m6_pick.routines():
            b = r['bank']
            mem = banks[b]
            a = r['start']
            prev_mn = ''
            while a <= r['end']:
                d = m6_prompt.decode(mem, a)
                if d is None:
                    break
                if (d[0] in ('bvc', 'bvs') and prev_mn != 'bit') or d[0] == 'php':
                    bank_reads_v[b] = True
                    break
                prev_mn = d[0]
                a += d[2]
        cache = {}

        def get_6502(bank, addr):
            k = (bank, addr)
            if k not in cache:
                cache[k] = _callee_flag_reads_6502(banks, bank, addr, bank_reads_v=bank_reads_v)
            return cache[k]

        # Seed from all routines in btdd.meta
        for r in m6_pick.routines():
            b, a, nm = r['bank'], r['start'], r['name']
            fl = get_6502(b, a)
            out[(b, nm)] = fl
            for pref in ('sub', 'loc', 'code', 'e', 'unk', 'unknown'):
                out[(b, '%s_%04x' % (pref, a))] = fl

        # Also resolve every callee identifier mentioned in code (strip comments first!)
        for path, txt in text_map.items():
            mh = HEADER_KEY_RE.search(txt[:240])
            if not mh:
                continue
            b = int(mh.group(2))
            in_blk = False
            clines = []
            for raw_l in txt.splitlines():
                c_l, in_blk = strip_comments_line(raw_l, in_blk)
                clines.append(c_l)
            code_only = '\n'.join(clines)
            for mc in CALL_RE.finditer(code_only):
                cnm = mc.group(1)
                if (b, cnm) in out or cnm in PURE_BUS_CALLS or cnm in C_KEYWORDS or cnm == 'routine':
                    continue
                if cnm in ('far_call', 'jump_to', 'm6_call'):
                    continue
                m_syn = re.match(r'^(?:sub|loc|code|e|unk|unknown)_([0-9A-Fa-f]{4})$', cnm)
                if m_syn:
                    addr = int(m_syn.group(1), 16)
                    if addr >= 0x8000:
                        out[(b, cnm)] = get_6502(b, addr)
        return out

    entries = {}  # (bank, addr) -> {'name': str, 'direct': set, 'callees': set, 'opaque': bool}
    by_name = {}  # (bank, name) -> (bank, addr)

    for path, txt in text_map.items():
        mh = HEADER_KEY_RE.search(txt[:240])
        if not mh:
            continue
        rname, bank, addr = mh.group(1), int(mh.group(2)), int(mh.group(3), 16)
        key = (bank, addr)
        # Strip comments
        lines = txt.splitlines()
        in_blk = False
        code_lines = []
        for raw in lines:
            c, in_blk = strip_comments_line(raw, in_blk)
            code_lines.append(c)
        code = '\n'.join(code_lines)

        direct = set()
        for f in 'cznv':
            for mm in re.finditer(r'\bm\s*->\s*' + f + r'\b', code):
                after = code[mm.end():].lstrip()
                if not (after.startswith('=') and not after.startswith('==')):
                    direct.add(f)
                    break

        callees = set()
        opaque = False
        if M_ALIAS_RE.search(code):
            opaque = True
        for mc in CALL_RE.finditer(code):
            nm = mc.group(1)
            if nm in PURE_BUS_CALLS or nm == 'routine' or nm in C_KEYWORDS:
                continue
            if nm in ('far_call', 'jump_to', 'm6_call'):
                opaque = True
            else:
                callees.add(nm)

        entries[key] = {'name': rname, 'direct': direct, 'callees': callees, 'opaque': opaque}
        by_name[(bank, rname)] = key
        stem = os.path.splitext(os.path.basename(path))[0]
        by_name[(bank, stem)] = key
        for pref in ('sub', 'loc', 'code', 'e'):
            by_name[(bank, '%s_%04x' % (pref, addr))] = key

    for r in m6_pick.routines():
        rk = (r['bank'], r['start'])
        if rk in entries:
            by_name[(r['bank'], r['name'])] = rk

    may_read = {}
    for key, info in entries.items():
        may_read[key] = set('cznv') if info['opaque'] else set(info['direct'])

    changed = True
    while changed:
        changed = False
        for key, info in entries.items():
            bank = key[0]
            cur = may_read[key]
            if len(cur) == 4:
                continue
            for cnm in info['callees']:
                ckey = by_name.get((bank, cnm))
                if ckey is None:
                    cur.update('cznv')
                    changed = True
                    break
                before = len(cur)
                cur.update(may_read[ckey])
                if len(cur) != before:
                    changed = True

    for (bank, nm), key in by_name.items():
        out[(bank, nm)] = may_read[key]
    return out


def eliminate_dead_m_stores(text, bank=None, callee_reads=None, dead_exit_flags=None):
    """Sound intra-block + whole-function dead-store elimination for m->c/z/n/v/a/x/y."""
    # Bail out conservatively if m is aliased or address-taken
    if M_ALIAS_RE.search(text):
        return text, 0, 0

    dead_exit = set(dead_exit_flags) if dead_exit_flags else set()

    lines = text.splitlines(keepends=True)
    n = len(lines)

    # Pass 1 (forward): classify lines, block comments, multi-line headers, and unbraced control bodies
    codes, line_has_comment, is_branch_body = _classify_lines(lines)

    # Whole-function dead m->f flags: if f is dead on exit, never read anywhere in body, and
    # no call in this function can read m->f, then EVERY pure `m->f = ...` in the function is dead!
    fn_dead_flags = set()
    if dead_exit and bank is not None and callee_reads is not None:
        full_code = '\n'.join(codes)
        # Check calls in full_code
        any_call_reads = set()
        for mc in CALL_RE.finditer(full_code):
            nm = mc.group(1)
            if nm in PURE_BUS_CALLS or nm == 'routine' or nm in C_KEYWORDS:
                continue
            cr = callee_reads.get((bank, nm))
            if cr is None:
                any_call_reads.update('cznv')
                break
            any_call_reads.update(cr)
        for f in dead_exit:
            if f in any_call_reads:
                continue
            # Also ensure body itself never reads m->f on an RHS
            body_reads = False
            for mm in re.finditer(r'\bm\s*->\s*' + f + r'\b', full_code):
                after = full_code[mm.end():].lstrip()
                if not (after.startswith('=') and not after.startswith('==')):
                    body_reads = True
                    break
            if not body_reads:
                fn_dead_flags.add(f)

    # Build per-line candidate statement lists (only simple single-line straight-line code)
    parsed = [None] * n  # None => barrier (untouched); list[str] => simple stmts on this line
    for i in range(n):
        c = codes[i].strip()
        if not c:
            continue  # blank or comment-only: transparent (not a barrier!)
        if is_branch_body[i]:
            continue  # treated as barrier below
        if line_has_comment[i]:
            # Only allow trailing `//` or `/* ... */` AFTER the final semicolon
            raw_no_nl = lines[i].rstrip('\r\n')
            if '/*' in raw_no_nl and '*/' not in raw_no_nl:
                continue
        if (c.startswith('#') or '{' in c or '}' in c or '"' in c or "'" in c
                or CONTROL_RE.search(c) or LABEL_RE.match(c)):
            continue
        stmts = split_top_level_stmts(c)
        if stmts is not None:
            parsed[i] = stmts

    # Pass 2 (backward): track killed set of {'c','z','n','v','a','x','y'}
    killed = set(fn_dead_flags)
    dead_flags = 0
    dead_regs = 0
    new_lines = list(lines)

    for i in range(n - 1, -1, -1):
        c = codes[i].strip()
        if not c:
            # Blank or pure comment line: does not affect liveness
            continue
        stmts = parsed[i]
        if stmts is None:
            # Barrier (control flow, braces, labels, multi-line stmt, branch body, etc.)
            killed = set(fn_dead_flags)
            if c == 'return;' and not is_branch_body[i]:
                killed.update(dead_exit)
            continue

        kept = []
        changed_line = False
        for stmt in reversed(stmts):
            if has_barrier_call(stmt):
                # Check if this is a single known in-bank call `callee(m)`
                mc = SINGLE_CALL_RE.match(stmt)
                if mc and bank is not None and callee_reads is not None and (bank, mc.group(1)) in callee_reads:
                    cr = callee_reads[(bank, mc.group(1))]
                    # Conservative on registers; only revive flags that callee may actually read!
                    for r in ('a', 'x', 'y'):
                        killed.discard(r)
                    for r in cr:
                        killed.discard(r)
                    killed.update(fn_dead_flags)
                else:
                    killed = set(fn_dead_flags)
                kept.append(stmt)
                continue

            m_asgn = PURE_M_ASSIGN_RE.match(stmt)
            if m_asgn:
                fld, rhs = m_asgn.group(1), m_asgn.group(2).strip()
                if is_side_effect_free_rhs(rhs):
                    if fld in killed:
                        # Provably dead store!
                        changed_line = True
                        if fld in 'cznv':
                            dead_flags += 1
                        else:
                            dead_regs += 1
                        continue
                    # Live store: kills earlier writes to fld, unless rhs also reads fld
                    kept.append(stmt)
                    killed.add(fld)
                    for r in M_FIELD_READ_RE.findall(rhs):
                        killed.discard(r)
                    continue

            # Non-pure statement (e.g. RAM(...) = ..., tmp = ..., m->a |= ..., bus_read/write):
            # kills nothing, revives any m->field it reads
            for r in M_FIELD_READ_RE.findall(stmt):
                killed.discard(r)
            kept.append(stmt)

        if changed_line:
            kept.reverse()
            raw = lines[i]
            eol = '\r\n' if raw.endswith('\r\n') else ('\n' if raw.endswith('\n') else '')
            indent = re.match(r'^(\s*)', raw).group(1)
            if not kept:
                # Entire line was dead stores; drop it
                new_lines[i] = ''
            else:
                # Preserve any trailing comment after the last `;` on the original line
                tail_comment = ''
                if line_has_comment[i]:
                    last_semi = raw.rfind(';')
                    if last_semi != -1:
                        after = raw[last_semi + 1:].rstrip('\r\n')
                        if after.strip().startswith(('//', '/*')):
                            tail_comment = after
                new_lines[i] = indent + '; '.join(kept) + ';' + tail_comment + eol

    return ''.join(new_lines), dead_flags, dead_regs


def eliminate_redundant_copybacks(text):
    """Sound intra-block elimination of no-op `m->f = v;` when `m->f` already equals `v`."""
    if M_ALIAS_RE.search(text):
        return text, 0

    lines = text.splitlines(keepends=True)
    n = len(lines)

    # Forward pass: classify comments, multi-line headers, and unbraced control bodies
    codes, line_has_comment, is_branch_body = _classify_lines(lines)

    # Never track any local variable whose address escapes anywhere in the function (`&t`, `&(t)`)
    escaped_vars = set()
    full_norm = _strip_paren_lvalues('\n'.join(codes))
    for m_esc in re.finditer(r'(?<![&\w])&\s*([A-Za-z_]\w*)\b', full_norm):
        escaped_vars.add(m_esc.group(1))

    same_as = {}  # m-field -> local variable name currently holding identical value
    removed = 0
    new_lines = list(lines)

    for i in range(n):
        c = codes[i].strip()
        if not c:
            continue
        if (is_branch_body[i] or c.startswith('#') or '{' in c or '}' in c
                or '"' in c or "'" in c or CONTROL_RE.search(c) or LABEL_RE.match(c)):
            same_as.clear()
            continue

        # Check simple local declaration lines with `v = m->f` initializers (e.g. `uint8_t x = m->x, ...;`)
        m_decl = re.match(
            r'^(?:(?:const|unsigned|signed)\s+)*(?:u?int(?:8|16|32)_t|int|unsigned|char|bool|long)\s+([^;()]+);$',
            c
        )
        if m_decl:
            decl_body = m_decl.group(1)
            if has_barrier_call(decl_body):
                same_as.clear()
                continue
            for part in decl_body.split(','):
                part = part.strip()
                m_init = re.match(r'^([A-Za-z_]\w*)\s*=\s*m\s*->\s*([cznvaxy])$', part)
                if m_init:
                    var, fld = m_init.group(1), m_init.group(2)
                    for k in [k for k, v in same_as.items() if v == var]:
                        del same_as[k]
                    if var not in escaped_vars:
                        same_as[fld] = var
                else:
                    # Any other initializer invalidates both LHS var AND any side effects on its RHS
                    m_v = re.match(r'^([A-Za-z_]\w*)(?:\s*=\s*(.+))?$', part)
                    if m_v:
                        var, rhs = m_v.group(1), m_v.group(2)
                        for k in [k for k, v in same_as.items() if v == var]:
                            del same_as[k]
                        if rhs:
                            _invalidate_same_as_for_expr(rhs, same_as)
                    else:
                        same_as.clear()
                        break
            continue

        stmts = split_top_level_stmts(c)
        if stmts is None:
            same_as.clear()
            continue

        kept = []
        changed_line = False
        for stmt in stmts:
            if has_barrier_call(stmt):
                same_as.clear()
                kept.append(stmt)
                continue

            m_to = SIMPLE_TO_M_RE.match(stmt)
            if m_to:
                fld, var = m_to.group(1), m_to.group(2)
                if same_as.get(fld) == var:
                    # m->fld already holds var!
                    changed_line = True
                    removed += 1
                    continue
                if var not in escaped_vars:
                    same_as[fld] = var
                else:
                    same_as.pop(fld, None)
                kept.append(stmt)
                continue

            m_from = SIMPLE_FROM_M_RE.match(stmt)
            if m_from:
                var, fld = m_from.group(1), m_from.group(2)
                for k in [k for k, v in same_as.items() if v == var]:
                    del same_as[k]
                if var not in escaped_vars:
                    same_as[fld] = var
                kept.append(stmt)
                continue

            # Generic statement: invalidate any modified m->field or local variable (incl. parenthesized lvalues)
            _invalidate_same_as_for_expr(stmt, same_as)
            kept.append(stmt)

        if changed_line:
            raw = lines[i]
            eol = '\r\n' if raw.endswith('\r\n') else ('\n' if raw.endswith('\n') else '')
            indent = re.match(r'^(\s*)', raw).group(1)
            if not kept:
                new_lines[i] = ''
            else:
                tail_comment = ''
                if line_has_comment[i]:
                    last_semi = raw.rfind(';')
                    if last_semi != -1:
                        after = raw[last_semi + 1:].rstrip('\r\n')
                        if after.strip().startswith(('//', '/*')):
                            tail_comment = after
                new_lines[i] = indent + '; '.join(kept) + ';' + tail_comment + eol

    return ''.join(new_lines), removed


def eliminate_dead_local_flags(text):
    """Sound intra-block backward dead-store elimination for local flag variables c/z/n/v."""
    # Find declared local flag variables in {'c','z','n','v'} (skip if address-taken)
    local_flags = set()
    for m_d in re.finditer(
        r'\b(?:u?int(?:8|16|32)_t|int|unsigned|char|bool)\s+([^;(){}\n]+);', text
    ):
        for part in m_d.group(1).split(','):
            m_id = re.match(r'^\s*([cznv])\b', part)
            if m_id:
                local_flags.add(m_id.group(1))
    local_flags = {f for f in local_flags if not re.search(r'&\s*\(*\s*' + f + r'\b', text)}
    if not local_flags:
        return text, 0

    lines = text.splitlines(keepends=True)
    n = len(lines)

    codes, line_has_comment, is_branch_body = _classify_lines(lines)

    parsed = [None] * n
    for i in range(n):
        c = codes[i].strip()
        if not c or is_branch_body[i]:
            continue
        if line_has_comment[i]:
            raw_no_nl = lines[i].rstrip('\r\n')
            if '/*' in raw_no_nl and '*/' not in raw_no_nl:
                continue
        if (c.startswith('#') or '{' in c or '}' in c or '"' in c or "'" in c
                or CONTROL_RE.search(c) or LABEL_RE.match(c)):
            continue
        stmts = split_top_level_stmts(c)
        if stmts is not None:
            parsed[i] = stmts

    killed = set()
    dead_flags = 0
    new_lines = list(lines)

    for i in range(n - 1, -1, -1):
        c = codes[i].strip()
        if not c:
            continue
        stmts = parsed[i]
        if stmts is None:
            # Bare `return;` kills all local flag variables going out of scope (unless inside unbraced ctrl)
            if c == 'return;' and not is_branch_body[i]:
                killed = set(local_flags)
            else:
                killed.clear()
            continue

        kept = []
        changed_line = False
        for stmt in reversed(stmts):
            m_asgn = PURE_LOCAL_FLAG_RE.match(stmt)
            if m_asgn:
                fld, rhs = m_asgn.group(1), m_asgn.group(2).strip()
                if fld in local_flags and is_side_effect_free_rhs(rhs):
                    if fld in killed:
                        changed_line = True
                        dead_flags += 1
                        continue
                    kept.append(stmt)
                    killed.add(fld)
                    for r in LOCAL_FLAG_READ_RE.findall(rhs):
                        killed.discard(r)
                    continue

            # Any other statement revives every local flag identifier it references
            for r in LOCAL_FLAG_READ_RE.findall(stmt):
                killed.discard(r)
            kept.append(stmt)

        if changed_line:
            kept.reverse()
            raw = lines[i]
            eol = '\r\n' if raw.endswith('\r\n') else ('\n' if raw.endswith('\n') else '')
            indent = re.match(r'^(\s*)', raw).group(1)
            if not kept:
                new_lines[i] = ''
            else:
                tail_comment = ''
                if line_has_comment[i]:
                    last_semi = raw.rfind(';')
                    if last_semi != -1:
                        after = raw[last_semi + 1:].rstrip('\r\n')
                        if after.strip().startswith(('//', '/*')):
                            tail_comment = after
                new_lines[i] = indent + '; '.join(kept) + ';' + tail_comment + eol

    return ''.join(new_lines), dead_flags


def prune_write_only_locals(text):
    """Remove local variables that became write-only (never read) after dead-flag elimination."""
    removed_assigns = 0
    removed_decls = 0

    for _ in range(3):
        lines = text.splitlines(keepends=True)
        codes, _line_has_comment, is_barrier_line = _classify_lines(lines)

        # Find simple local declarations inside function body (skip header/signature line)
        decl_vars = {}  # name -> list of (line_idx, is_single)
        for i, c in enumerate(codes):
            m_s = SINGLE_DECL_RE.match(c)
            if m_s:
                nm = m_s.group(2)
                if nm not in C_KEYWORDS:
                    decl_vars.setdefault(nm, []).append((i, True))
                continue
            m_m = MULTI_DECL_RE.match(c)
            if m_m and ',' in m_m.group(2):
                parts = [p.strip() for p in m_m.group(2).split(',')]
                for p in parts:
                    m_p = re.match(r'^([A-Za-z_]\w*)(?:\s*=\s*(?:0|1|0u|1u|m->[cznvaxy]))?$', p)
                    if m_p and m_p.group(1) not in C_KEYWORDS:
                        decl_vars.setdefault(m_p.group(1), []).append((i, False))

        if not decl_vars:
            break

        # Check every occurrence of each candidate variable across all non-decl lines
        dead_vars = set()
        pure_write_lines = {}  # var -> set of line indices where it's purely assigned

        for var, dlocs in decl_vars.items():
            if len(dlocs) != 1:
                continue  # shadowed or multiple decls: leave alone
            decl_line = dlocs[0][0]
            var_re = re.compile(r'\b' + re.escape(var) + r'\b')
            pure_lhs_re = re.compile(r'^\s*' + re.escape(var) + r'\s*=\s*([^;]+);\s*$')
            is_dead = True
            wlines = set()
            for i, c in enumerate(codes):
                if i == decl_line or not c.strip():
                    continue
                if not var_re.search(c):
                    continue
                # Must NOT be preceded by `.` or `->` (only check standalone identifier uses)
                standalone_re = re.compile(r'(?<![.\w>])' + re.escape(var) + r'\b')
                if not standalone_re.search(c):
                    continue
                # Check if this entire line is a single pure assignment `var = <rhs>;`
                m_w = pure_lhs_re.match(c)
                if (m_w and not is_barrier_line[i] and not CONTROL_RE.search(c)
                        and '{' not in c and '}' not in c
                        and is_side_effect_free_rhs(m_w.group(1))
                        and not standalone_re.search(m_w.group(1))):
                    wlines.add(i)
                else:
                    is_dead = False
                    break
            if is_dead:
                dead_vars.add(var)
                pure_write_lines[var] = wlines

        if not dead_vars:
            break

        drop_lines = set()
        for var in dead_vars:
            for li in pure_write_lines[var]:
                drop_lines.add(li)
                removed_assigns += 1

        new_lines = list(lines)
        for li in drop_lines:
            new_lines[li] = ''

        # Remove dead vars from their declarations
        by_decl_line = {}
        for var in dead_vars:
            dline, is_single = decl_vars[var][0]
            by_decl_line.setdefault(dline, []).append((var, is_single))

        for dline, items in by_decl_line.items():
            if len(items) == 1 and items[0][1]:
                new_lines[dline] = ''
                removed_decls += 1
            else:
                dead_on_line = {v for v, _ in items}
                raw = new_lines[dline]
                eol = '\r\n' if raw.endswith('\r\n') else ('\n' if raw.endswith('\n') else '')
                m_m = MULTI_DECL_RE.match(codes[dline])
                if m_m:
                    parts = [p.strip() for p in m_m.group(2).split(',')]
                    kept = [p for p in parts if re.match(r'^([A-Za-z_]\w*)', p).group(1) not in dead_on_line]
                    removed_decls += len(parts) - len(kept)
                    if not kept:
                        new_lines[dline] = ''
                    else:
                        new_lines[dline] = m_m.group(1) + ', '.join(kept) + m_m.group(3) + eol

        text = ''.join(new_lines)

    return text, removed_assigns, removed_decls


def eliminate_dead_flag_passthroughs(text, bank=None, callee_reads=None, dead_exit_flags=None):
    """Sound whole-function elimination of disconnected dead flag cycles (e.g. `v = m->v; ... m->v = v;`
    where neither the function, any callee, nor any caller ever observes `f` or `m->f`)."""
    if not dead_exit_flags or bank is None or callee_reads is None:
        return text, 0
    if M_ALIAS_RE.search(text):
        return text, 0

    lines = text.splitlines(keepends=True)
    n = len(lines)
    codes = []
    in_block = False
    line_has_comment = []
    is_branch_body = [False] * n
    prev_was_unbraced = False
    for i, raw in enumerate(lines):
        code, next_block = strip_comments_line(raw.rstrip('\r\n'), in_block)
        had_comment = (in_block or next_block or '//' in raw or '/*' in raw)
        in_block = next_block
        codes.append(code)
        line_has_comment.append(had_comment)
        s = code.strip()
        if not s:
            continue
        if prev_was_unbraced:
            is_branch_body[i] = True
            prev_was_unbraced = False
        if is_unbraced_ctrl_header(s):
            prev_was_unbraced = True

    full_code = '\n'.join(codes)

    # Check what flags callees may read
    any_call_reads = set()
    for mc in CALL_RE.finditer(full_code):
        nm = mc.group(1)
        if nm in PURE_BUS_CALLS or nm == 'routine' or nm in C_KEYWORDS:
            continue
        cr = callee_reads.get((bank, nm))
        if cr is None:
            any_call_reads.update('cznv')
            break
        any_call_reads.update(cr)

    # Candidate flags: dead on exit AND not read by any callee in this routine
    cand_flags = [f for f in ('v', 'n', 'z', 'c') if f in dead_exit_flags and f not in any_call_reads]
    if not cand_flags:
        return text, 0

    # Verify each candidate flag forms a 100% disconnected component (only pure writes to f / m->f,
    # and the only reads of f are `m->f = f` and the only reads of m->f are `f = m->f` or decl init `f = m->f`).
    dead_component = set()
    for f in cand_flags:
        if re.search(r'&\s*' + f + r'\b', full_code):
            continue
        f_re = re.compile(r'(?<![.\w>])' + f + r'\b')
        mf_re = re.compile(r'\bm->' + f + r'\b')
        ok = True
        for i, c in enumerate(codes):
            cs = c.strip()
            if not cs:
                continue
            if not f_re.search(cs) and not mf_re.search(cs):
                continue
            # Allow declaration line if `f` only appears as `f`, `f = 0`, `f = 1`, or `f = m->f`
            m_decl = MULTI_DECL_RE.match(cs) or SINGLE_DECL_RE.match(cs)
            if m_decl and not cs.startswith('return'):
                # Verify every part mentioning f or m->f is a pure decl of f
                m_m = MULTI_DECL_RE.match(cs)
                if m_m:
                    parts = [p.strip() for p in m_m.group(2).split(',')]
                    for p in parts:
                        if f_re.search(p) or mf_re.search(p):
                            if not re.match(r'^' + f + r'(?:\s*=\s*(?:0|1|0u|1u|m->' + f + r'))?$', p):
                                ok = False
                                break
                    if not ok:
                        break
                    continue
                if SINGLE_DECL_RE.match(cs):
                    continue
            # Otherwise must be a simple straight-line statement list (not branch body/ctrl)
            if is_branch_body[i] or CONTROL_RE.search(cs) or '{' in cs or '}' in cs or LABEL_RE.match(cs):
                ok = False
                break
            stmts = split_top_level_stmts(cs)
            if stmts is None:
                ok = False
                break
            for stmt in stmts:
                if not f_re.search(stmt) and not mf_re.search(stmt):
                    continue
                # Allowed: `m->f = <pure_rhs>` (rhs may read f, not other non-pure calls)
                mm_w = re.match(r'^m->' + f + r'\s*=\s*(.+)$', stmt)
                if mm_w and is_side_effect_free_rhs(mm_w.group(1)):
                    continue
                # Allowed: `f = <pure_rhs>` (rhs may be `m->f` or pure expr not reading f)
                ml_w = re.match(r'^' + f + r'\s*=\s*(.+)$', stmt)
                if ml_w and is_side_effect_free_rhs(ml_w.group(1)):
                    continue
                ok = False
                break
            if not ok:
                break
        if ok:
            dead_component.add(f)

    if not dead_component:
        return text, 0

    removed = 0
    new_lines = list(lines)
    for i in range(n):
        cs = codes[i].strip()
        if not cs or is_branch_body[i] or CONTROL_RE.search(cs) or '{' in cs or '}' in cs or LABEL_RE.match(cs):
            continue
        if MULTI_DECL_RE.match(cs) or SINGLE_DECL_RE.match(cs):
            continue
        stmts = split_top_level_stmts(cs)
        if stmts is None:
            continue
        kept = []
        changed = False
        for stmt in stmts:
            drop = False
            for f in dead_component:
                if re.match(r'^(?:m->)?' + f + r'\s*=\s*(.+)$', stmt):
                    drop = True
                    removed += 1
                    changed = True
                    break
            if not drop:
                kept.append(stmt)
        if changed:
            raw = lines[i]
            eol = '\r\n' if raw.endswith('\r\n') else ('\n' if raw.endswith('\n') else '')
            indent = re.match(r'^(\s*)', raw).group(1)
            if not kept:
                new_lines[i] = ''
            else:
                tail_comment = ''
                if line_has_comment[i]:
                    last_semi = raw.rfind(';')
                    if last_semi != -1:
                        after = raw[last_semi + 1:].rstrip('\r\n')
                        if after.strip().startswith(('//', '/*')):
                            tail_comment = after
                new_lines[i] = indent + '; '.join(kept) + ';' + tail_comment + eol

    return ''.join(new_lines), removed


def clean_text(text, addr_to_name, bank=None, callee_reads=None, dead_exit_flags=None):
    t1, ram_syms = symbolize_ram(text, addr_to_name)
    t2, copybacks = eliminate_redundant_copybacks(t1)
    t3, dead_flags, dead_regs = eliminate_dead_m_stores(
        t2, bank=bank, callee_reads=callee_reads, dead_exit_flags=dead_exit_flags
    )
    t3a, dead_pt = eliminate_dead_flag_passthroughs(
        t3, bank=bank, callee_reads=callee_reads, dead_exit_flags=dead_exit_flags
    )
    t3b, dead_lflags = eliminate_dead_local_flags(t3a)
    t4, dead_loc_w, dead_loc_d = prune_write_only_locals(t3b)
    # Collapse 3+ consecutive blank lines down to 2
    t4 = re.sub(r'\n{3,}', '\n\n', t4)
    return t4, {
        'ram_syms': ram_syms,
        'copybacks': copybacks,
        'dead_flags': dead_flags + dead_lflags + dead_pt,
        'dead_regs': dead_regs,
        'dead_loc_w': dead_loc_w,
        'dead_loc_d': dead_loc_d,
    }


def load_dead_exit_flags(files):
    """If the local ROM is present, compute dead exit flags (flags in 'cznv' NOT read by any caller)
    using m6_prompt.caller_outputs(). Also includes Bank 0 $9A71 entity handlers whose caller
    ($8688 update_all_entities) immediately overwrites X/A/Z/N/C and never reads V."""
    if not os.path.isfile(m6_test.ROM):
        return {}
    import m6_prompt  # local optional import (never embeds ROM data)
    raw = open(m6_test.ROM, 'rb').read()[16:]
    b0 = raw[0:0x8000]
    # Collect Bank 0 $9A71 entity handler addresses + Bank 6 $80B6 special-entity OAM handlers
    ent_handlers = set()
    for t in range(1, 128):
        off = (0x9A71 - 0x8000) + t * 2
        if off + 1 < 0x8000:
            tgt = b0[off] | (b0[off + 1] << 8)
            if tgt >= 0x8000:
                ent_handlers.add((0, tgt))
    b6 = raw[6 * 0x8000:7 * 0x8000]
    for s in range(0, 0x30, 3):
        off = (0x80B6 - 0x8000) + s
        if off + 2 < 0x8000 and b6[off] == 0x4C:
            tgt = b6[off + 1] | (b6[off + 2] << 8)
            if tgt >= 0x8000:
                ent_handlers.add((6, tgt))
    out = {}
    for path in files:
        if not os.path.isfile(path):
            continue
        txt = open(path, encoding='utf-8', errors='replace').read(240)
        mh = HEADER_KEY_RE.search(txt)
        if not mh:
            continue
        bank, addr = int(mh.group(2)), int(mh.group(3), 16)
        mem = raw[bank * 0x8000:(bank + 1) * 0x8000]
        outs, sites = m6_prompt.caller_outputs(bank, addr, mem)
        if sites > 0:
            out[(bank, addr)] = {f for f in 'cznv' if f not in outs}
        elif (bank, addr) in ent_handlers:
            out[(bank, addr)] = set('cznv')
    return out


def main():
    ap = argparse.ArgumentParser(description='Sound M6 dead-store & symbolic-RAM cleaner')
    ap.add_argument('files', nargs='*', help='Target .c files (default: all private/m6/*.c)')
    ap.add_argument('--apply', action='store_true', help='Write cleaned files in place')
    ap.add_argument('--dry-run', action='store_true', help='Report stats without writing')
    ap.add_argument('--show', type=int, default=10, help='Show top N most-improved files')
    ap.add_argument('--passes', type=int, default=3, help='Fixed-point passes for inter-procedural flag cleanup')
    args = ap.parse_args()

    if not args.apply and not args.dry_run:
        args.dry_run = True

    all_private = sorted(
        os.path.join(m6_test.PRIVATE, f)
        for f in os.listdir(m6_test.PRIVATE)
        if f.endswith('.c')
    )
    files = args.files or all_private
    addr_to_name = load_ram_map()
    dead_exits = load_dead_exit_flags(all_private)

    # Keep current text in memory so multi-pass --dry-run and --apply behave identically
    cur_text = {}
    orig_text = {}
    for path in all_private:
        if os.path.isfile(path):
            t = open(path, encoding='utf-8', errors='replace').read()
            cur_text[path] = t
            orig_text[path] = t

    totals = {'files': len(files), 'changed': 0, 'lines_before': 0, 'lines_after': 0,
              'ram_syms': 0, 'copybacks': 0, 'dead_flags': 0, 'dead_regs': 0,
              'dead_loc_w': 0, 'dead_loc_d': 0}
    per_stats = {p: {'ram_syms': 0, 'copybacks': 0, 'dead_flags': 0, 'dead_regs': 0,
                     'dead_loc_w': 0, 'dead_loc_d': 0} for p in files}

    for _pass in range(max(1, args.passes)):
        # Recompute callee flag-reads from current in-memory text
        callee_reads = build_callee_flag_reads_from_map(cur_text)
        pass_changes = 0
        for path in files:
            if path not in cur_text:
                continue
            txt = cur_text[path]
            mh = HEADER_KEY_RE.search(txt[:240])
            bank = int(mh.group(2)) if mh else None
            addr = int(mh.group(3), 16) if mh else None
            dexit = dead_exits.get((bank, addr)) if (bank is not None and addr is not None) else None
            cleaned, st = clean_text(txt, addr_to_name, bank=bank, callee_reads=callee_reads, dead_exit_flags=dexit)
            if cleaned != txt:
                cur_text[path] = cleaned
                pass_changes += 1
                for k in ('ram_syms', 'copybacks', 'dead_flags', 'dead_regs', 'dead_loc_w', 'dead_loc_d'):
                    per_stats[path][k] += st[k]
                    totals[k] += st[k]
        if pass_changes == 0:
            break

    per_file = []
    for path in files:
        if path not in cur_text:
            continue
        orig = orig_text[path]
        cleaned = cur_text[path]
        lb = orig.count('\n')
        la = cleaned.count('\n')
        totals['lines_before'] += lb
        totals['lines_after'] += la
        if cleaned != orig:
            totals['changed'] += 1
            st = per_stats[path]
            gain = st['dead_flags'] + st['dead_regs'] + st['copybacks'] + st['ram_syms'] + st['dead_loc_w']
            per_file.append((gain, lb - la, os.path.basename(path), st))
            if args.apply:
                with open(path, 'w', encoding='utf-8', newline='\n') as f:
                    f.write(cleaned)

    mode = 'APPLIED' if args.apply else 'DRY-RUN'
    print(f'm6_clean [{mode}]: {totals["changed"]}/{totals["files"]} files changed '
          f'(lines {totals["lines_before"]} -> {totals["lines_after"]}, '
          f'-{totals["lines_before"] - totals["lines_after"]} lines)')
    print(f'  ram_syms={totals["ram_syms"]}  copybacks={totals["copybacks"]}  '
          f'dead_flags={totals["dead_flags"]}  dead_regs={totals["dead_regs"]}  '
          f'dead_loc_writes={totals["dead_loc_w"]}  dead_loc_decls={totals["dead_loc_d"]}')

    per_file.sort(key=lambda x: -x[0])
    if args.show > 0 and per_file:
        print(f'Top {min(args.show, len(per_file))} cleaned files:')
        for gain, dlines, name, st in per_file[:args.show]:
            print(f'  {name:52s}  -{dlines:3d}L  ram={st["ram_syms"]:2d}  '
                  f'cb={st["copybacks"]:2d}  flags={st["dead_flags"]:3d}  '
                  f'regs={st["dead_regs"]:2d}  loc={st["dead_loc_w"]:2d}')


if __name__ == '__main__':
    main()
