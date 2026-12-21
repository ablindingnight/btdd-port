"""m6_engine_check.py: M15 readiness check — verifies every passing private/m6/*.c routine compiles cleanly as a
bank-scoped function (b<bank>_<name>) and reports link coverage per bank toward the standalone M15 C engine.

  python tools/m6/m6_engine_check.py [--bank N] [--compile]
"""
import argparse
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import m6_pick  # noqa: E402
import m6_prompt  # noqa: E402
import m6_test  # noqa: E402


def check_bank(bank, do_compile=False):
    routs = [r for r in m6_pick.routines() if r['bank'] == bank]
    passing = m6_test.passing_keys()
    classifiable = []
    passed = []
    missing = []
    for r in routs:
        ok, kind, targets, why = m6_pick.classify(m6_prompt.rom_bank(bank), r)
        if not ok:
            continue
        classifiable.append((r, kind, targets))
        if (bank, r['start']) in passing:
            passed.append((r, kind, targets))
        else:
            missing.append((r, kind, targets))

    # Count how many passing routines have ALL their same-bank callees also passing
    passed_addrs = {r['start'] for r, _, _ in passed}
    self_contained = 0
    for r, kind, targets in passed:
        callees = [a for _, a, how in targets if how in ('call', 'tail')]
        if all(a in passed_addrs for a in callees):
            self_contained += 1

    compile_status = 'not run'
    if do_compile and passed:
        work = os.path.join(m6_test.M6, 'work', 'm15_check', 'bank%d' % bank)
        os.makedirs(work, exist_ok=True)
        # Build one header declaring every routine & entry in this bank (plus synthetic code_XXXX used)
        all_names = {}
        for r in routs:
            all_names[r['name']] = r['start']
        for (b, a), nm in m6_pick.entries().items():
            if b == bank:
                all_names.setdefault(nm, a)
        units = []
        extra_decls = set()
        for idx, (r, _, _) in enumerate(passed):
            p = m6_test.private_file(r['name'], bank)
            if not p:
                continue
            txt = open(p, encoding='utf-8', errors='replace').read()
            for nm in re.findall(r'\b([A-Za-z_]\w*)\s*\(\s*m\s*\)', txt):
                if nm not in all_names and nm not in ('routine', 'far_call', 'jump_to', 'm6_call'):
                    extra_decls.add(nm)
            decl = set()
            for m_d in re.finditer(r'\b(?:u?int(?:8|16|32)_t|int|unsigned|char|bool|long)\s+([^;(){}\n]+)', txt):
                for part in m_d.group(1).split(','):
                    m_id = re.match(r'^\s*\*?\s*([A-Za-z_]\w*)', part)
                    if m_id:
                        decl.add(m_id.group(1))
            nh = os.path.join(work, 'names_%d.h' % idx)
            m6_test.write_names(nh, decl, txt)
            u = os.path.join(work, 'u_%d.c' % idx)
            with open(u, 'w', encoding='utf-8', newline='\n') as f:
                f.write('#include "names_%d.h"\n#define routine %s\n#include "%s"\n#undef routine\n' % (
                    idx, r['name'], os.path.abspath(p).replace('\\', '/')))
            units.append(u)
        protos = ['void %s(M6 *m);' % nm for nm in sorted(set(all_names) | extra_decls)]
        ph = os.path.join(work, 'bank_protos.h')
        with open(ph, 'w', encoding='utf-8', newline='\n') as f:
            f.write('\n'.join(protos) + '\n')
        # Compile every unit to .o in one clang invocation (checks zero syntax/type/name errors across the whole bank)
        src = os.path.join(REPO, 'src')
        ok_cnt = 0
        err_list = []
        for u in units:
            obj = u[:-2] + '.o'
            cmd = m6_test.CC + ['-O1', '-std=c11', '-w', '-D_CRT_SECURE_NO_WARNINGS',
                                '-I' + src, '-I' + HERE, '-I' + work,
                                '-include', 'm6_api.h', '-include', 'bank_protos.h',
                                '-c', u, '-o', obj]
            res = subprocess.run(cmd, capture_output=True, text=True)
            if res.returncode == 0:
                ok_cnt += 1
            else:
                first_err = next((l for l in (res.stderr + res.stdout).splitlines() if 'error' in l), res.stderr[:120])
                err_list.append((os.path.basename(u), first_err))
        compile_status = '%d/%d compiled clean' % (ok_cnt, len(units))
        if err_list:
            compile_status += ' (%d errors, first: %s)' % (len(err_list), err_list[0][1][:100])

    print('bank %d: %4d / %4d passing (%5.1f%%), %4d self-contained | compile: %s' % (
        bank, len(passed), len(classifiable), 100.0 * len(passed) / max(len(classifiable), 1),
        self_contained, compile_status), flush=True)
    return len(passed), len(classifiable)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--bank', type=int, help='check only one bank (0-7)')
    ap.add_argument('--compile', action='store_true', help='compile every passing routine in the bank into .o files')
    a = ap.parse_args()
    m6_test.ram_lines()
    m6_test.historical_ram_names()
    banks = [a.bank] if a.bank is not None else list(range(8))
    tot_p = tot_c = 0
    for b in banks:
        p, c = check_bank(b, do_compile=a.compile)
        tot_p += p
        tot_c += c
    print('\nTotal M15 readiness: %d / %d (%.1f%%)' % (tot_p, tot_c, 100.0 * tot_p / max(tot_c, 1)))


if __name__ == '__main__':
    main()
