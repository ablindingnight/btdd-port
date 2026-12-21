"""m6_m15_proto.py: Build and run the linked M15 standalone C engine prototype.

Compiles every passing private/m6/*.c routine across all 8 banks as bank-scoped functions (b<N>_<name>)
that call each other directly in C, generates fallback 6502 stubs for not-yet-decompiled callees, links
everything with m15_proto_runner.c + btdd_core into private/m6/work/m15_proto/m15_proto.exe, and runs:
  - --link-only : verify full 8-bank compile + link (zero duplicate/missing symbols)
  - --2p / --1p : measure live gameplay instruction/call coverage and shadow-verify direct C->C execution

  python tools/m6/m6_m15_proto.py [--link-only] [--2p] [--1p] [--frames N] [--shadow 3] [--jobs 8]
"""
import argparse
import concurrent.futures as cf
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
BATTLE = os.path.dirname(REPO)
MOV = os.path.join(BATTLE, 'Gamefiles', 'Movies')
M2P = os.path.join(MOV, 'tasvideos-4323M-2p.fm2')
M1P = os.path.join(MOV, 'tasvideos-2312S-1p.fm2')
REF2P = os.path.join(MOV, 'm1', 'fceux_2p.bin')
REF1P = os.path.join(MOV, 'm1', 'fceux_1p.bin')

sys.path.insert(0, HERE)
import m6_pick  # noqa: E402
import m6_prompt  # noqa: E402
import m6_test  # noqa: E402

RESERVED = {'routine', 'far_call', 'jump_to', 'm6_call', 'bus_read', 'bus_write', 'm6_bus_read', 'm6_bus_write'}

CORE_SRCS = [
    'src/rom/rom.c',
    'src/rom/sha1.c',
    'src/runtime/cpu.c',
    'src/runtime/fm2.c',
    'src/nes/ppu.c',
    'src/nes/ppu_new.c',
    'src/nes/apu.c',
    'src/nes/nes.c',
    'src/nes/state.c',
]


def need_rebuild(out_path, deps):
    if not os.path.isfile(out_path):
        return True
    om = os.path.getmtime(out_path)
    return any(os.path.isfile(d) and os.path.getmtime(d) > om for d in deps)


def write_if_changed(path, content):
    if os.path.isfile(path):
        old = open(path, encoding='utf-8', errors='replace').read()
        if old == content:
            return False
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write(content)
    return True


def build_proto(jobs=8, rebuild=False):
    work = os.path.join(m6_test.M6, 'work', 'm15_proto')
    os.makedirs(work, exist_ok=True)
    m6_test.ram_lines()
    m6_test.historical_ram_names()
    ram_syms = {n for n, _, _, _, _ in m6_test.ram_names()} | set(m6_test.historical_ram_names())
    passing = m6_test.passing_keys()
    all_routs = m6_pick.routines()
    entries = m6_pick.entries()

    # Optional native C hardware-shell overrides in private/m6/shell/*.c (gitignored, never shipped).
    # Each file declares covered routines on line 1: /* M15_SHELL: bank N $ADDR1 [$ADDR2 ...] */
    # and defines void b<N>_<name>(M6 *m) for each callable entry (or NULL if internal-only label).
    shell_dir = os.path.join(m6_test.PRIVATE, 'shell')
    shell_files = []  # list of (path, bank, set_of_addrs, defined_syms)
    shell_by_key = {}  # (bank, addr) -> (path, has_fn)
    if os.path.isdir(shell_dir):
        for fn in sorted(os.listdir(shell_dir)):
            if not fn.endswith('.c'):
                continue
            sp = os.path.join(shell_dir, fn)
            stxt = open(sp, encoding='utf-8', errors='replace').read()
            m_sh = re.match(r'/\*\s*M15_SHELL:\s*bank\s+(\d+)\s+([$\s0-9A-Fa-f]+)\*/', stxt)
            if not m_sh:
                continue
            sbank = int(m_sh.group(1))
            saddrs = [int(x, 16) for x in re.findall(r'\$([0-9A-Fa-f]{4})', m_sh.group(2))]
            sdefs = set(re.findall(r'^\s*void\s+(b\d+_[A-Za-z_]\w*)\s*\(\s*M6\s*\*', stxt, re.M))
            shell_files.append((sp, sbank, set(saddrs), sdefs))
            for sa in saddrs:
                shell_by_key[(sbank, sa)] = (sp, sdefs)

    # Collect per-bank name -> addr maps and compile tasks
    compile_jobs = []  # (src_c, obj_o, extra_includes, deps)
    all_objs = []
    dispatch_decls = []
    dispatch_rows = []
    src_dir = os.path.join(REPO, 'src')

    for bank in range(8):
        bdir = os.path.join(work, 'bank%d' % bank)
        os.makedirs(bdir, exist_ok=True)
        brouts = [r for r in all_routs if r['bank'] == bank]

        # Build name -> addr map for this bank
        name_to_addr = {}
        addr_to_c_name = {}
        for r in brouts:
            name_to_addr[r['name']] = r['start']
            if (bank, r['start']) in passing:
                p = m6_test.private_file(r['name'], bank)
                if p and os.path.isfile(p):
                    addr_to_c_name[r['start']] = (r['name'], p)
        for (b, a), nm in entries.items():
            if b == bank:
                name_to_addr.setdefault(nm, a)

        defined_syms = set()
        called_syms = {}  # sym -> addr
        # Determine transitive purity per routine in this bank (no bus_write, far_call, jump_to, m6_call,
        # no hardware read < $8000, and every callee is also pure C in this bank)
        local_pure = {}
        local_callees = {}
        for r in brouts:
            if r['start'] not in addr_to_c_name:
                continue
            rname, p = addr_to_c_name[r['start']]
            txt = open(p, encoding='utf-8', errors='replace').read()
            has_hw_io = bool(re.search(r'\b(?:bus_write|far_call|jump_to|m6_call)\s*\(', txt))
            # Reject literal hardware register reads (< $8000: PPU/APU/JOY), while allowing ROM table reads (ptr),y
            if not has_hw_io:
                for m_br in re.finditer(r'\bbus_read\s*\([^,)]*,\s*([^)]+)\)', txt):
                    expr = m_br.group(1)
                    if any(hw in expr for hw in ('0x200', '0x400', '0x401')):
                        has_hw_io = True
                        break
            c_used = []
            for nm in re.findall(r'\b([A-Za-z_]\w*)\s*\(\s*m\s*\)', txt):
                if nm in RESERVED or nm in ram_syms:
                    continue
                c_used.append(nm)
            local_pure[rname] = not has_hw_io
            local_callees[rname] = c_used
        # Fixed-point propagation: a routine is pure iff locally pure and every callee is pure
        changed = True
        while changed:
            changed = False
            for rname, is_p in list(local_pure.items()):
                if not is_p:
                    continue
                for cn in local_callees[rname]:
                    if not local_pure.get(cn, False):
                        local_pure[rname] = False
                        changed = True
                        break

        for idx, r in enumerate(brouts):
            has_c = r['start'] in addr_to_c_name
            sym = 'b%d_%s' % (bank, r['name'])
            if has_c:
                rname, p = addr_to_c_name[r['start']]
                defined_syms.add(rname)
                dispatch_decls.append('void %s(M6 *m);' % sym)
                dispatch_rows.append('    { %d, 0x%04X, 0x%04X, 1, %d, "%s", %s },' % (
                    bank, r['start'], r['end'], 1 if local_pure.get(rname, False) else 0, rname, sym))

                txt = open(p, encoding='utf-8', errors='replace').read()
                decl = set()
                for m_d in re.finditer(r'\b(?:u?int(?:8|16|32)_t|int|unsigned|char|bool|long)\s+([^;(){}\n]+)', txt):
                    for part in m_d.group(1).split(','):
                        m_id = re.match(r'^\s*\*?\s*([A-Za-z_]\w*)', part)
                        if m_id:
                            decl.add(m_id.group(1))

                callees_used = set()
                for nm in re.findall(r'\b([A-Za-z_]\w*)\s*\(\s*m\s*\)', txt):
                    if nm in RESERVED or nm in decl or nm in ram_syms:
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

                nh = os.path.join(bdir, 'names_%d.h' % idx)
                nh_tmp = nh + '.tmp'
                m6_test.write_names(nh_tmp, decl, txt)
                nh_txt = open(nh_tmp, encoding='utf-8', errors='replace').read()
                os.remove(nh_tmp)
                write_if_changed(nh, nh_txt)
                u_lines = ['#include "names_%d.h"' % idx]
                for nm in sorted(callees_used):
                    if nm in called_syms:
                        u_lines.append('void b%d_%s(M6 *m);' % (bank, nm))
                        u_lines.append('#define %s b%d_%s' % (nm, bank, nm))
                u_lines.append('#define routine %s' % sym)
                u_lines.append('#include "%s"' % os.path.abspath(p).replace('\\', '/'))
                u_lines.append('#undef routine')
                u_path = os.path.join(bdir, 'u_%d.c' % idx)
                write_if_changed(u_path, '\n'.join(u_lines) + '\n')
                obj = u_path[:-2] + '.o'
                all_objs.append(obj)
                if rebuild or need_rebuild(obj, [u_path, nh, p, os.path.join(HERE, 'm6_api.h')]):
                    compile_jobs.append((u_path, obj, ['-I' + bdir, '-include', 'm6_api.h'], True))
            elif (bank, r['start']) in shell_by_key:
                _, sdefs = shell_by_key[(bank, r['start'])]
                if sym in sdefs:
                    defined_syms.add(r['name'])
                    dispatch_decls.append('void %s(M6 *m);' % sym)
                    dispatch_rows.append('    { %d, 0x%04X, 0x%04X, 1, 0, "%s", %s },' % (
                        bank, r['start'], r['end'], r['name'], sym))
                else:
                    dispatch_rows.append('    { %d, 0x%04X, 0x%04X, 1, 0, "%s", NULL },' % (
                        bank, r['start'], r['end'], r['name']))
            else:
                dispatch_rows.append('    { %d, 0x%04X, 0x%04X, 0, 0, "%s", NULL },' % (
                    bank, r['start'], r['end'], r['name']))

        # Generate stubs for callees called in this bank that aren't defined in C
        stub_lines = ['#include "m6_api.h"']
        for nm, ta in sorted(called_syms.items()):
            if nm not in defined_syms:
                # If another routine at the exact same address IS defined in C (alias), forward directly!
                if ta in addr_to_c_name:
                    target_sym = 'b%d_%s' % (bank, addr_to_c_name[ta][0])
                    stub_lines.append('void %s(M6 *m);' % target_sym)
                    stub_lines.append('void b%d_%s(M6 *m) { %s(m); }' % (bank, nm, target_sym))
                else:
                    stub_lines.append('void b%d_%s(M6 *m) { m6_call(m, 0x%04X); }' % (bank, nm, ta))
        stub_c = os.path.join(bdir, 'stubs.c')
        write_if_changed(stub_c, '\n'.join(stub_lines) + '\n')
        stub_o = stub_c[:-2] + '.o'
        all_objs.append(stub_o)
        if rebuild or need_rebuild(stub_o, [stub_c, os.path.join(HERE, 'm6_api.h')]):
            compile_jobs.append((stub_c, stub_o, [], True))

    # Generate m15_dispatch.c
    disp_lines = [
        '#include "m6_api.h"',
        '#include <stddef.h>',
        'typedef void (*M15Fn)(M6 *m);',
        'typedef struct M15RoutInfo { uint8_t bank; uint16_t start; uint16_t end; uint8_t has_c; uint8_t is_pure; const char *name; M15Fn fn; } M15RoutInfo;',
    ] + dispatch_decls + [
        'const M15RoutInfo m15_routs[] = {',
    ] + dispatch_rows + [
        '};',
        'const int m15_rout_count = %d;' % len(dispatch_rows),
    ]
    disp_c = os.path.join(work, 'm15_dispatch.c')
    write_if_changed(disp_c, '\n'.join(disp_lines) + '\n')
    disp_o = disp_c[:-2] + '.o'
    all_objs.append(disp_o)
    if rebuild or need_rebuild(disp_o, [disp_c]):
        compile_jobs.append((disp_c, disp_o, [], True))

    # Compile optional native C hardware-shell files (private/m6/shell/*.c)
    for si, (sp, _, _, _) in enumerate(shell_files):
        so = os.path.join(work, 'shell_%d_%s.o' % (si, os.path.basename(sp)[:-2]))
        all_objs.append(so)
        if rebuild or need_rebuild(so, [sp, os.path.join(HERE, 'm6_api.h')]):
            compile_jobs.append((sp, so, [], False))

    # Compile btdd_core + m15_proto_runner.c
    runner_c = os.path.join(HERE, 'm15_proto_runner.c')
    runner_o = os.path.join(work, 'm15_proto_runner.o')
    all_objs.append(runner_o)
    if rebuild or need_rebuild(runner_o, [runner_c, os.path.join(HERE, 'm6_api.h')]):
        compile_jobs.append((runner_c, runner_o, [], False))

    for rel in CORE_SRCS:
        sc = os.path.join(REPO, rel)
        so = os.path.join(work, 'core_' + os.path.basename(rel)[:-2] + '.o')
        all_objs.append(so)
        if rebuild or need_rebuild(so, [sc]):
            compile_jobs.append((sc, so, [], False))

    if compile_jobs:
        print('Compiling %d object(s) with %d worker(s)...' % (len(compile_jobs), jobs), flush=True)

        def do_comp(job):
            sc, obj, extra, quiet = job
            cmd = m6_test.CC + ['-O2', '-std=c11', '-D_CRT_SECURE_NO_WARNINGS',
                                '-I' + src_dir, '-I' + HERE] + (['-w'] if quiet else ['-Wall', '-Wextra']) + extra + [
                                '-c', sc, '-o', obj]
            r = subprocess.run(cmd, capture_output=True, text=True)
            if r.returncode != 0:
                return sc, (r.stderr + r.stdout)[:400]
            return sc, ''

        errs = []
        with cf.ThreadPoolExecutor(max_workers=max(1, jobs)) as ex:
            for sc, err in ex.map(do_comp, compile_jobs):
                if err:
                    errs.append((sc, err))
        if errs:
            print('COMPILE FAILED (%d errors):' % len(errs), flush=True)
            for sc, err in errs[:10]:
                print('  %s:\n    %s' % (sc, err), flush=True)
            sys.exit(1)

    exe = os.path.join(work, 'm15_proto' + ('.exe' if os.name == 'nt' else ''))
    if rebuild or compile_jobs or not os.path.isfile(exe):
        # Use a response file so the link command never hits Windows 32KB cmdline limits
        rsp = os.path.join(work, 'objs.rsp')
        with open(rsp, 'w', encoding='utf-8', newline='\n') as f:
            for o in all_objs:
                f.write('"%s"\n' % o.replace('\\', '/'))
        print('Linking %d object(s) into %s...' % (len(all_objs), exe), flush=True)
        cmd = m6_test.CC + ['-O2', '@' + rsp, '-o', exe]
        if os.name != 'nt':
            cmd.append('-lm')
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode != 0:
            print('LINK FAILED:\n' + (r.stderr + r.stdout)[:2000], flush=True)
            sys.exit(1)
    return exe


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--link-only', action='store_true')
    ap.add_argument('--2p', dest='run_2p', action='store_true')
    ap.add_argument('--1p', dest='run_1p', action='store_true')
    ap.add_argument('--frames', type=int, default=0, help='limit frames (0 = full movie)')
    ap.add_argument('--shadow', type=int, default=0, help='shadow-verify up to K calls per routine')
    ap.add_argument('--shadow-strict', action='store_true', help='also verify A/X/Y regs in shadow mode')
    ap.add_argument('--live-pure', action='store_true', help='execute pure M6 C routines live during TAS + compare RAM vs FCEUX')
    ap.add_argument('--live-all', action='store_true', help='execute all linked M6 C routines live during TAS + compare RAM vs FCEUX')
    ap.add_argument('--sync-cycles', action='store_true', help='charge exact 6502 cycle count in --live mode for FCEUX TAS lockstep')
    ap.add_argument('--jobs', type=int, default=min(8, os.cpu_count() or 4))
    ap.add_argument('--rebuild', action='store_true')
    a = ap.parse_args()

    exe = build_proto(jobs=a.jobs, rebuild=a.rebuild)
    if a.link_only or (not a.run_2p and not a.run_1p):
        r = subprocess.run([exe, '--link-check'])
        sys.exit(r.returncode)

    rc = 0
    for flag, mov, ref, new_ppu in [(a.run_2p, M2P, REF2P, False), (a.run_1p, M1P, REF1P, True)]:
        if not flag:
            continue
        cmd = [exe, m6_test.ROM, mov]
        if new_ppu:
            cmd.append('--new-ppu')
        if a.frames:
            cmd += ['--frames', str(a.frames)]
        if a.shadow:
            cmd += ['--shadow', str(a.shadow)]
        if a.shadow_strict:
            cmd.append('--shadow-strict')
        if a.live_pure:
            cmd.append('--live-pure')
        elif a.live_all:
            cmd.append('--live-all')
        if a.sync_cycles:
            cmd.append('--sync-cycles')
        if (a.live_pure or a.live_all) and os.path.isfile(ref):
            cmd += ['--ref', ref]
        r = subprocess.run(cmd)
        if r.returncode != 0:
            rc = r.returncode
    sys.exit(rc)


if __name__ == '__main__':
    main()
