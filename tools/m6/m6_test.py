"""m6_test.py: differential test of one candidate C routine against the original 6502 code.

  python tools/m6/m6_test.py BANK:ADDR candidate.c [--outputs a,x,c] [--corpus DIR ...] [--work DIR]

Compiles tools/m6/m6_harness.c + the candidate (+ the reference interpreter) with zig cc (CC overrides), then runs
it over the routine's corpus files (default: both movies under ..\\Gamefiles\\Movies\\m6\\corpus). Prints the
harness's last line: "PASS n/n ..." or one compact "FAIL state ..." line. Exit code: 0 pass, 1 mismatch,
2 setup problem, 3 the candidate does not compile (the compiler's first errors are printed).
m6_names_N.h (RAM names from decomp HEAD, older btdd.meta names as aliases) is written per compile unit.
"""
import argparse
import hashlib
import os
import re
import subprocess
import sys
import threading

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
M6 = os.path.join(REPO, '..', 'Gamefiles', 'Movies', 'm6')
ROM = os.path.join(REPO, '..', 'Gamefiles', 'Battletoads-Double Dragon (USA).nes')
CC = os.environ.get('CC', 'zig cc').split()
TIMEOUT = 120  # seconds for one harness run (normal runs take a few seconds)


_RAM_CACHE = {}
_LOCK = threading.Lock()
_BASE_CACHE = {}


def _base_objs():
    """Precompile m6_harness.c + runtime/cpu.c + rom/rom.c + rom/sha1.c once per compiler + source mtime."""
    src = os.path.join(REPO, 'src')
    sources = [
        ('m6_harness', os.path.join(HERE, 'm6_harness.c')),
        ('cpu', os.path.join(src, 'runtime', 'cpu.c')),
        ('rom', os.path.join(src, 'rom', 'rom.c')),
        ('sha1', os.path.join(src, 'rom', 'sha1.c')),
    ]
    headers = [
        os.path.join(HERE, 'm6_api.h'),
        os.path.join(HERE, 'm6_corpus.h'),
        os.path.join(src, 'runtime', 'cpu.h'),
        os.path.join(src, 'rom', 'rom.h'),
        os.path.join(src, 'rom', 'sha1.h'),
    ]
    h = hashlib.sha256((' '.join(CC) + '\n').encode())
    for p in [s for _, s in sources] + headers:
        try:
            st = os.stat(p)
            h.update(('%s:%d:%d\n' % (p, st.st_size, st.st_mtime_ns)).encode())
        except OSError:
            pass
    key = h.hexdigest()[:16]
    with _LOCK:
        if key in _BASE_CACHE:
            return _BASE_CACHE[key]
        obj_dir = os.path.join(M6, 'work', '_base_objs', key)
        os.makedirs(obj_dir, exist_ok=True)
        objs = []
        for stem, s_path in sources:
            obj = os.path.join(obj_dir, stem + '.o')
            if not os.path.isfile(obj):
                tmp = os.path.join(obj_dir, '%s.%d.%d.o' % (stem, os.getpid(), threading.get_ident()))
                cmd = CC + ['-O1', '-std=c11', '-w', '-D_CRT_SECURE_NO_WARNINGS',
                            '-I' + src, '-I' + HERE, '-c', s_path, '-o', tmp]
                r = subprocess.run(cmd, capture_output=True, text=True)
                if r.returncode != 0:
                    try:
                        os.remove(tmp)
                    except OSError:
                        pass
                    return None
                try:
                    os.replace(tmp, obj)
                except OSError:
                    if not os.path.isfile(obj):
                        raise
                    try:
                        os.remove(tmp)
                    except OSError:
                        pass
            objs.append(obj)
        _BASE_CACHE[key] = objs
        return objs


def ram_lines(meta=None):
    """btdd.meta-syntax ram records. Default: built from the decomp's current HEAD (src/ram.inc and
    docs/RAM_PROPOSALS.md, read through git show) with the meta exporter's own build_ram, so names graded after
    the meta export reach the prompts; falls back to meta/btdd.meta (M6_META_NAMES=1 forces it)."""
    if meta is None and not os.environ.get('M6_META_NAMES'):
        with _LOCK:
            if 'head' not in _RAM_CACHE:
                try:
                    sys.path.insert(0, os.path.join(REPO, 'tools'))
                    import export_meta
                    dec = os.path.join(REPO, '..', 'btdd-decomp')
                    _RAM_CACHE['head'] = export_meta.build_ram(export_meta.git_show(dec, 'HEAD', 'src/ram.inc'),
                                                               export_meta.git_show(dec, 'HEAD', 'docs/RAM_PROPOSALS.md'))
                except (SystemExit, OSError, ImportError):
                    _RAM_CACHE['head'] = None
            cached = _RAM_CACHE['head']
        if cached:
            return cached
    meta = meta or os.path.join(REPO, 'meta', 'btdd.meta')
    with _LOCK:
        if meta not in _RAM_CACHE:
            _RAM_CACHE[meta] = [l for l in open(meta, encoding='utf-8') if l.startswith('ram ')]
        return _RAM_CACHE[meta]


def ram_names(meta=None):
    """-> [(name, addr, size, kind, naming)] unique names (first wins), skipping aliases."""
    out, seen = [], set()
    for line in ram_lines(meta):
        f = line.split()
        if not f or f[0] != 'ram':
            continue
        name = f[3]
        kv = dict(x.split('=', 1) for x in f[4:] if '=' in x)
        if name in seen or not re.match(r'^[A-Za-z_]\w*$', name):  # aliases (ptr_xx_hi) and io names included
            continue
        seen.add(name)
        out.append((name, int(f[1][1:], 16), int(f[2]), kv.get('kind'), kv.get('naming')))
    return out


def historical_ram_names():
    """Older RAM names from git history of meta/btdd.meta (most recent first), so passing C written before a
    RAM rename continues to compile without modifying old files."""
    with _LOCK:
        if 'hist' in _RAM_CACHE:
            return _RAM_CACHE['hist']
        out = []
        seen = set()
        try:
            diff = subprocess.check_output(['git', '-C', REPO, 'diff', '-U0', 'HEAD', '--', 'meta/btdd.meta'],
                                           text=True, errors='replace', stderr=subprocess.DEVNULL)
            log = diff + '\n' + subprocess.check_output(['git', '-C', REPO, 'log', '-p', '-U0', 'meta/btdd.meta'],
                                          text=True, errors='replace', stderr=subprocess.DEVNULL)
            for line in log.splitlines():
                if not line or line[0] not in ('-', '+') or line.startswith(('---', '+++')):
                    continue
                s = line[1:].strip()
                if not s.startswith('ram '):
                    continue
                f = s.split()
                if len(f) >= 4 and f[1].startswith('$'):
                    name = f[3]
                    if name not in seen and re.match(r'^[A-Za-z_]\w*$', name):
                        seen.add(name)
                        out.append((name, int(f[1][1:], 16)))
        except (OSError, subprocess.CalledProcessError, ValueError):
            pass
        _RAM_CACHE['hist'] = out
        return out


def write_names(path, exclude=(), extra_text=''):
    lines = ['/* RAM names from meta/btdd.meta (addresses only). naming=proposed names are unreviewed hints. */',
             '#ifndef M6_NAMES_H', '#define M6_NAMES_H']
    names = ram_names()
    for name, addr, size, kind, naming in names:
        if name in exclude:  # a local of the same name in the code being built: the #define would break it
            continue
        lines.append('#define %-24s 0x%04X /* %s, %d byte(s), %s */' % (name, addr, kind, size, naming))
    have = {n for n, a, size, kind, naming in names}
    meta = os.path.join(REPO, 'meta', 'btdd.meta')
    if not os.environ.get('M6_META_NAMES') and os.path.isfile(meta):  # older names (passing C may use them)
        for name, addr, size, kind, naming in ram_names(meta):
            if name not in have and name not in exclude:
                have.add(name)
                lines.append('#define %-24s 0x%04X /* older name (btdd.meta) */' % (name, addr))
    for name, addr in historical_ram_names():
        if name not in have and name not in exclude:
            have.add(name)
            lines.append('#define %-24s 0x%04X /* historical name (git meta) */' % (name, addr))
    if extra_text:
        for m_u in re.finditer(r'\b(unknown_([0-9a-fA-F]{4}))\b', extra_text):
            name = m_u.group(1)
            addr = int(m_u.group(2), 16)
            if addr < 0x800 and name not in have and name not in exclude:
                have.add(name)
                lines.append('#define %-24s 0x%04X /* fallback unknown address */' % (name, addr))
    lines.append('#endif')
    with open(path, 'w', newline='\n') as f:
        f.write('\n'.join(lines) + '\n')


_CALLERS = {}


def base_files(bank, addr, limit=6):
    """Corpus files whose RAM images seed synthesized states for a routine without a corpus: its callers' first
    (same bank: jsr, jmp, branch, run-on), then the routines nearest to it in the bank."""
    import m6_pick
    with _LOCK:
        if not _CALLERS:
            raw = open(ROM, 'rb').read()[16:]
            for r in m6_pick.routines():
                ok, kind, targets, why = m6_pick.classify(raw[r['bank'] * 0x8000:(r['bank'] + 1) * 0x8000], r)
                for nm, ad, how in (targets if ok else []):
                    _CALLERS.setdefault((r['bank'], ad), []).append(r['start'])
            _CALLERS[None] = True
    out = []
    for c in _CALLERS.get((bank, addr), []):
        out += corpus_files(bank, c)
    if len(out) < limit:
        near = sorted((abs(r['start'] - addr), r['start']) for r in m6_pick.routines() if r['bank'] == bank)
        for d, a in near:
            if len(out) >= limit:
                break
            for f in corpus_files(bank, a):
                if f not in out:
                    out.append(f)
    return out[:limit]


def corpus_dirs():
    """Every corpus source: one folder per movie or snapshot set under Gamefiles/Movies/m6/corpus."""
    base = os.path.join(M6, 'corpus')
    return sorted(os.path.join(base, d) for d in os.listdir(base) if os.path.isdir(os.path.join(base, d)))


def corpus_files(bank, addr, dirs=None):
    out = []
    for d in dirs or corpus_dirs():
        p = os.path.join(d, 'b%d_%04x.m6c' % (bank, addr))
        if os.path.isfile(p) and os.path.getsize(p) > 12:  # 12 = header only: the routine never ran in that movie
            out.append(p)
    return out


PRIVATE = os.path.join(REPO, 'private', 'm6')


def _header_key(path):
    """(bank, start) from a passing file's header line, or None."""
    try:
        m = re.match(r'/\* \S+: bank (\d) \$([0-9A-F]{4})', open(path, encoding='utf-8').readline())
    except OSError:
        return None
    return (int(m.group(1)), int(m.group(2), 16)) if m else None


_KEY_TO_PRIVATE_CACHE = None


def _key_to_private():
    global _KEY_TO_PRIVATE_CACHE
    if _KEY_TO_PRIVATE_CACHE is None:
        m = {}
        if os.path.isdir(PRIVATE):
            for f in sorted(os.listdir(PRIVATE)):
                if not f.endswith('.c'):
                    continue
                p = os.path.join(PRIVATE, f)
                k = _header_key(p)
                if k and k not in m:
                    m[k] = p
        _KEY_TO_PRIVATE_CACHE = m
    return _KEY_TO_PRIVATE_CACHE


def private_file(name, bank, for_write=False, start=None):
    """The passing C of routine `name` in `bank`. Names repeat across banks (32 of them), so the file is
    name.c, or name_b<bank>.c when name.c belongs to another bank; the header line says which bank.
    When `start` is given, also falls back to matching by (bank, start) header so renaming routines in
    btdd-decomp never orphans existing passing C files."""
    for p in (os.path.join(PRIVATE, name + '.c'), os.path.join(PRIVATE, '%s_b%d.c' % (name, bank))):
        if os.path.isfile(p) and (_header_key(p) or (bank,))[0] == bank:
            return p
    if start is not None and not for_write:
        p = _key_to_private().get((bank, start))
        if p and os.path.isfile(p):
            return p
    if for_write:
        p = os.path.join(PRIVATE, name + '.c')
        return p if not os.path.isfile(p) else os.path.join(PRIVATE, '%s_b%d.c' % (name, bank))
    return None


def passing_keys():
    """{(bank, start)} of every routine with passing C."""
    if not os.path.isdir(PRIVATE):
        return set()
    return {k for k in (_header_key(os.path.join(PRIVATE, f)) for f in os.listdir(PRIVATE) if f.endswith('.c')) if k}


def callee_sources(callees, work, bank=None, candidate=None):
    """One C file per callee: its passing C from private/m6 renamed to the callee's name, or a stub that runs the
    original code through m6_call. Plus m6_callees.h with the prototypes (included into every unit)."""
    files, protos = [], []
    callees = list(dict.fromkeys(callees))  # a callee reached by JSR and by a tail jump is one function
    if bank is not None:  # passing callee C calls its own callees: add them too (transitively)
        import m6_pick
        by_name = {r['name']: r['start'] for r in m6_pick.routines() if r['bank'] == bank}
        by_name.update({n: a for (b, a), n in m6_pick.entries().items() if b == bank})
        seen = {n for n, a in callees}
        i = -1 if candidate else 0  # -1: the candidate itself (older passing C may call e.g. sub_ffcb by name)
        while i < len(callees):
            mine = candidate if i < 0 else private_file(callees[i][0], bank)
            if mine and os.path.isfile(mine):
                for n in re.findall(r'\b([A-Za-z_]\w*)\s*\(\s*m\s*\)', open(mine, encoding='utf-8').read()):
                    if n in seen:
                        continue
                    addr_n = by_name.get(n)
                    if addr_n is None:
                        m_syn = re.match(r'^(?:code|sub|loc|unk|unknown|e)_([0-9a-fA-F]{4})$', n)
                        if m_syn:
                            addr_n = int(m_syn.group(1), 16)
                    if addr_n is not None:
                        seen.add(n)
                        callees.append((n, addr_n))
            i += 1
    for name, addr in callees:
        protos.append('void %s(M6 *m); /* $%04X */' % (name, addr))
        path = os.path.join(work, 'callee_%s.c' % name)
        mine = private_file(name, bank) if bank is not None else os.path.join(PRIVATE, name + '.c')
        with open(path, 'w', newline='\n') as f:
            if mine and os.path.isfile(mine):
                f.write('#define routine %s\n#include "%s"\n#undef routine\n' % (name, mine.replace('\\', '/')))
            else:
                f.write('void %s(M6 *m) { m6_call(m, 0x%04X); }\n' % (name, addr))
        files.append(path)
    with open(os.path.join(work, 'm6_callees.h'), 'w', newline='\n') as f:
        f.write('\n'.join(protos) + '\n')
    return files


def build(candidate, work, callees=None, bank=None):
    os.makedirs(work, exist_ok=True)
    extra = callee_sources(callees or [], work, bank, candidate)
    units = []
    for i, unit in enumerate([candidate] + extra):  # each unit gets its own names header: a local in one
        text = open(unit, encoding='utf-8', errors='replace').read()  # must not drop a #define another needs
        for inc in re.findall(r'#include "([^"]+)"', text):
            if os.path.isfile(inc):
                text += open(inc, encoding='utf-8', errors='replace').read()
        decl = set()
        for m_d in re.finditer(r'\b(?:u?int(?:8|16|32)_t|int|unsigned|char|bool|long)\s+([^;(){}\n]+)', text):
            for part in m_d.group(1).split(','):
                m_id = re.match(r'^\s*\*?\s*([A-Za-z_]\w*)', part)
                if m_id:
                    decl.add(m_id.group(1))
        write_names(os.path.join(work, 'm6_names_%d.h' % i), decl, text)
        wrap = os.path.join(work, 'unit_%d.c' % i)
        with open(wrap, 'w', newline='\n') as f:
            f.write('#include "m6_names_%d.h"\n#include "%s"\n' % (i, os.path.abspath(unit).replace('\\', '/')))
        units.append(wrap)
    exe = os.path.join(work, 'm6_harness.exe')
    src = os.path.join(REPO, 'src')
    objs = _base_objs()
    if objs:
        cmd = CC + ['-O1', '-std=c11', '-w', '-D_CRT_SECURE_NO_WARNINGS', '-I' + src, '-I' + HERE, '-I' + work,
                    '-include', 'm6_api.h', '-include', 'm6_callees.h'] + units + objs + ['-o', exe]
    else:
        cmd = CC + ['-O1', '-std=c11', '-w', '-D_CRT_SECURE_NO_WARNINGS', '-I' + src, '-I' + HERE, '-I' + work,
                    '-include', 'm6_api.h', '-include', 'm6_callees.h',
                    os.path.join(HERE, 'm6_harness.c')] + units + [
                    os.path.join(src, 'runtime', 'cpu.c'), os.path.join(src, 'rom', 'rom.c'),
                    os.path.join(src, 'rom', 'sha1.c'), '-o', exe]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        errs = [l for l in (r.stderr + r.stdout).splitlines() if 'error' in l][:5]
        return None, '\n'.join(errs) or (r.stderr + r.stdout)[-800:]
    return exe, ''


def run_test(bank, addr, candidate, outputs='-', dirs=None, work=None, fuzz=2000, show=None, callees=None,
             random_only=False):
    """-> (code, message). code 0 pass, 1 mismatch, 2 setup, 3 compile error.
    random_only: a routine with no corpus anywhere is tested on random entry states only (>= 200 must finish);
    the message then starts with 'RANDOM-ONLY'."""
    dirs = dirs or corpus_dirs()
    work = work or os.path.join(M6, 'work')
    files = corpus_files(bank, addr, dirs)
    if not files and not random_only:
        return 2, 'no corpus for bank %d $%04X' % (bank, addr)
    if 'm6_call' in open(candidate, encoding='utf-8', errors='replace').read():
        return 3, 'COMPILE ERROR: the routine must not use m6_call (that runs the original code); call callees by name'
    exe, err = build(candidate, work, callees, bank)
    if not exe:
        return 3, 'COMPILE ERROR: ' + err
    env = dict(os.environ, M6_FUZZ=str(max(fuzz, 2000) if not files else fuzz), M6_SHOW=','.join('%04X' % x for x in (show or [])), M6_TRACE='1')
    out_path = os.path.join(work, 'harness_out.txt')
    with open(out_path, 'w') as out:
        if not files:
            env['M6_RANDOM_ONLY'] = '1'
            if not os.environ.get('M6_NO_BASE'):
                env['M6_BASE'] = ';'.join(base_files(bank, addr))
        p = subprocess.Popen([exe, ROM, str(bank), '%04X' % addr, outputs or '-'] + files, stdout=out,
                             stderr=subprocess.STDOUT, text=True, env=env)
        try:
            rc = p.wait(timeout=TIMEOUT)
        except subprocess.TimeoutExpired:
            p.kill()
            p.wait()
            rc = None
    lines = [l for l in open(out_path, errors='replace').read().splitlines() if l.strip()]
    if rc is None:
        last = next((l[2:] for l in reversed(lines) if l.startswith('@ ')), 'an unknown state')
        return 1, ('FAIL %s: the function did not return within %d s (endless loop? e.g. an 8-bit counter '
                   'compared with >= 0)' % (last, TIMEOUT))
    lines = [l for l in lines if not l.startswith('@ ')]
    msg = lines[0] if lines and lines[0].startswith('FAIL') else (lines[-1] if lines else '(no output)')
    if msg.startswith('FAIL'):  # the repair detail right after it: every RAM difference, registers at exit
        msg += ''.join('\n' + l for l in lines[1:2] if l.startswith('DETAIL '))
    return rc, msg


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('routine', help='BANK:ADDR, e.g. 0:8624')
    ap.add_argument('candidate')
    ap.add_argument('--outputs', default='-')
    ap.add_argument('--corpus', action='append')
    ap.add_argument('--work')
    ap.add_argument('--fuzz', type=int, default=2000, help='random entry states after the corpus (0 = none)')
    a = ap.parse_args()
    b, ad = a.routine.split(':')
    code, msg = run_test(int(b), int(ad, 16), a.candidate, a.outputs, a.corpus, a.work, a.fuzz)
    print(msg)
    sys.exit(code)


if __name__ == '__main__':
    main()
