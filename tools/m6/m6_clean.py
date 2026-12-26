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
PURE_M_ASSIGN_RE = re.compile(r'^m->([cznvaxy])\s*=\s*(.+)$')
PURE_LOCAL_FLAG_RE = re.compile(r'^([cznv])\s*=\s*(.+)$')
LOCAL_FLAG_READ_RE = re.compile(r'(?<![.\w>])([cznv])\b')
SIMPLE_FROM_M_RE = re.compile(r'^([A-Za-z_]\w*)\s*=\s*m->([cznvaxy])$')
SIMPLE_TO_M_RE = re.compile(r'^m->([cznvaxy])\s*=\s*([A-Za-z_]\w*)$')
VAR_MOD_RE = re.compile(r'\b([A-Za-z_]\w*)\s*(?:[+\-*/%&|^]|<<|>>)?=(?!=)|\b([A-Za-z_]\w*)\s*(?:\+\+|--)|(?:\+\+|--)\s*([A-Za-z_]\w*)\b|&\s*([A-Za-z_]\w*)\b')
M_FIELD_READ_RE = re.compile(r'\bm->([cznvaxy])\b')
M_FIELD_WRITE_RE = re.compile(r'\bm->([cznvaxy])\s*(?:[+\-*/%&|^]|<<|>>)?=(?!=)|\bm->([cznvaxy])\s*(?:\+\+|--)|(?:\+\+|--)\s*m->([cznvaxy])\b')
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
    if '++' in rhs or '--' in rhs:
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


def eliminate_dead_m_stores(text):
    """Sound intra-block backward dead-store elimination for m->c/z/n/v/a/x/y."""
    # Bail out conservatively if m is aliased or address-taken
    if '&m->' in text or re.search(r'=\s*m\s*;', text):
        return text, 0, 0

    lines = text.splitlines(keepends=True)
    n = len(lines)

    # Pass 1 (forward): classify lines, track block comments and unbraced control headers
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

        stripped = code.strip()
        if not stripped:
            continue
        if prev_was_unbraced:
            is_branch_body[i] = True
            prev_was_unbraced = False
        if is_unbraced_ctrl_header(stripped):
            prev_was_unbraced = True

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
    killed = set()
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
            killed.clear()
            continue

        kept = []
        changed_line = False
        for stmt in reversed(stmts):
            if has_barrier_call(stmt):
                killed.clear()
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
    if '&m->' in text or re.search(r'=\s*m\s*;', text):
        return text, 0

    lines = text.splitlines(keepends=True)
    n = len(lines)

    # Forward pass: classify comments and unbraced control bodies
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
        stripped = code.strip()
        if not stripped:
            continue
        if prev_was_unbraced:
            is_branch_body[i] = True
            prev_was_unbraced = False
        if is_unbraced_ctrl_header(stripped):
            prev_was_unbraced = True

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
            for part in m_decl.group(1).split(','):
                part = part.strip()
                m_init = re.match(r'^([A-Za-z_]\w*)\s*=\s*m->([cznvaxy])$', part)
                if m_init:
                    var, fld = m_init.group(1), m_init.group(2)
                    for k in [k for k, v in same_as.items() if v == var]:
                        del same_as[k]
                    same_as[fld] = var
                else:
                    # Any other initializer invalidates that var
                    m_v = re.match(r'^([A-Za-z_]\w*)', part)
                    if m_v:
                        var = m_v.group(1)
                        for k in [k for k, v in same_as.items() if v == var]:
                            del same_as[k]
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
                same_as[fld] = var
                kept.append(stmt)
                continue

            m_from = SIMPLE_FROM_M_RE.match(stmt)
            if m_from:
                var, fld = m_from.group(1), m_from.group(2)
                for k in [k for k, v in same_as.items() if v == var]:
                    del same_as[k]
                same_as[fld] = var
                kept.append(stmt)
                continue

            # Generic statement: invalidate any modified m->field or local variable
            for m_fw in M_FIELD_WRITE_RE.finditer(stmt):
                fld = m_fw.group(1) or m_fw.group(2) or m_fw.group(3)
                same_as.pop(fld, None)
            # Strip `m->ident` before checking local variable writes so `m->a = ...` doesn't invalidate local `a`
            stmt_no_m = re.sub(r'\bm->[A-Za-z_]\w*', '', stmt)
            for m_vw in VAR_MOD_RE.finditer(stmt_no_m):
                var = m_vw.group(1) or m_vw.group(2) or m_vw.group(3) or m_vw.group(4)
                for k in [k for k, v in same_as.items() if v == var]:
                    del same_as[k]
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
    local_flags = {f for f in local_flags if not re.search(r'&\s*' + f + r'\b', text)}
    if not local_flags:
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
        stripped = code.strip()
        if not stripped:
            continue
        if prev_was_unbraced:
            is_branch_body[i] = True
            prev_was_unbraced = False
        if is_unbraced_ctrl_header(stripped):
            prev_was_unbraced = True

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
        in_block = False
        codes = []
        for raw in lines:
            c, in_block = strip_comments_line(raw.rstrip('\r\n'), in_block)
            codes.append(c)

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
                    m_p = re.match(r'^([A-Za-z_]\w*)(?:\s*=\s*(?:0|1|0u|1u))?$', p)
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
                if (m_w and not CONTROL_RE.search(c) and '{' not in c and '}' not in c
                        and is_side_effect_free_rhs(m_w.group(1))
                        and not standalone_re.search(m_w.group(1))):
                    # Also ensure previous non-empty code line isn't an unbraced control header
                    prev_idx = i - 1
                    while prev_idx >= 0 and not codes[prev_idx].strip():
                        prev_idx -= 1
                    if prev_idx >= 0 and is_unbraced_ctrl_header(codes[prev_idx].strip()):
                        is_dead = False
                        break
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


def clean_text(text, addr_to_name):
    t1, ram_syms = symbolize_ram(text, addr_to_name)
    t2, copybacks = eliminate_redundant_copybacks(t1)
    t3, dead_flags, dead_regs = eliminate_dead_m_stores(t2)
    t3b, dead_lflags = eliminate_dead_local_flags(t3)
    t4, dead_loc_w, dead_loc_d = prune_write_only_locals(t3b)
    # Collapse 3+ consecutive blank lines down to 2
    t4 = re.sub(r'\n{3,}', '\n\n', t4)
    return t4, {
        'ram_syms': ram_syms,
        'copybacks': copybacks,
        'dead_flags': dead_flags + dead_lflags,
        'dead_regs': dead_regs,
        'dead_loc_w': dead_loc_w,
        'dead_loc_d': dead_loc_d,
    }


def main():
    ap = argparse.ArgumentParser(description='Sound M6 dead-store & symbolic-RAM cleaner')
    ap.add_argument('files', nargs='*', help='Target .c files (default: all private/m6/*.c)')
    ap.add_argument('--apply', action='store_true', help='Write cleaned files in place')
    ap.add_argument('--dry-run', action='store_true', help='Report stats without writing')
    ap.add_argument('--show', type=int, default=10, help='Show top N most-improved files')
    args = ap.parse_args()

    if not args.apply and not args.dry_run:
        args.dry_run = True

    files = args.files or sorted(
        os.path.join(m6_test.PRIVATE, f)
        for f in os.listdir(m6_test.PRIVATE)
        if f.endswith('.c')
    )
    addr_to_name = load_ram_map()

    totals = {'files': 0, 'changed': 0, 'lines_before': 0, 'lines_after': 0,
              'ram_syms': 0, 'copybacks': 0, 'dead_flags': 0, 'dead_regs': 0,
              'dead_loc_w': 0, 'dead_loc_d': 0}
    per_file = []

    for path in files:
        if not os.path.isfile(path):
            continue
        orig = open(path, encoding='utf-8', errors='replace').read()
        cleaned, st = clean_text(orig, addr_to_name)
        totals['files'] += 1
        lb = orig.count('\n')
        la = cleaned.count('\n')
        totals['lines_before'] += lb
        totals['lines_after'] += la
        for k in ('ram_syms', 'copybacks', 'dead_flags', 'dead_regs', 'dead_loc_w', 'dead_loc_d'):
            totals[k] += st[k]
        if cleaned != orig:
            totals['changed'] += 1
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
