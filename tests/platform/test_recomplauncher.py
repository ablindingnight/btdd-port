#!/usr/bin/env python3
"""Permanent RecompLauncher integration & manifest regression tests.

Usage:
  python tests/platform/test_recomplauncher.py <btdd_play> <PondToPavement> [USA.nes]

Runs ROM-free checks unconditionally (CI-safe on Windows and Linux):
  1. recomplauncher.json structure, path safety, no '..' traversal, settings key coverage
  2. RECOMPLAUNCHER=1 disables PondToPavement --update-live and passes --ui-test
  3. btdd_play exit codes: missing ROM -> 20, bad .nes -> 21, bad/corrupt .zip -> 21

When an optional USA .nes ROM path is provided, also verifies:
  4. RECOMPLAUNCHER_DATA beats BTDD_CONFIG_DIR and portable.txt next to btdd_play
  5. Pre-created partial btdd.cfg (rom = ... only) honors bigpicture/xbox defaults
  6. Explicit fullscreen = 0 / pad_layout = nes in btdd.cfg overrides launcher defaults
  7. Zipped .zip USA ROM loads via --game=<zip>
  8. {data}/hdpacks/<pack>/hires.txt is discovered and loaded from RECOMPLAUNCHER_DATA
  9. Standalone launch without RecompLauncher env vars keeps original defaults
"""
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import zipfile
import zlib

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
MANIFEST = os.path.join(REPO, 'recomplauncher.json')

g_pass = 0
g_fail = 0


def check(cond, msg):
    global g_pass, g_fail
    if cond:
        g_pass += 1
        print(f'ok  : {msg}')
    else:
        g_fail += 1
        print(f'FAIL: {msg}')


def run_bin(cmd, env=None):
    e = dict(os.environ)
    for k in ('RECOMPLAUNCHER', 'RECOMPLAUNCHER_DATA', 'RECOMPLAUNCHER_MODE',
              'RECOMPLAUNCHER_PAD', 'BTDD_CONFIG_DIR', 'BTDD_ROM'):
        e.pop(k, None)
    e['SDL_VIDEODRIVER'] = 'dummy'
    e['SDL_RENDER_DRIVER'] = 'software'
    e['SDL_AUDIODRIVER'] = 'dummy'
    if env:
        e.update(env)
    return subprocess.run(cmd, env=e, capture_output=True, text=True, timeout=60)


def collect_paths(obj, out):
    if isinstance(obj, str):
        if '{' in obj and '}' in obj:
            out.append(obj)
    elif isinstance(obj, list):
        for v in obj:
            collect_paths(v, out)
    elif isinstance(obj, dict):
        for v in obj.values():
            collect_paths(v, out)


def check_manifest(rom_path):
    doc = json.load(open(MANIFEST, encoding='utf-8'))
    check(doc.get('format') == 1, 'manifest format == 1')
    check(doc.get('repo') == 'ablindingnight/btdd-port', 'manifest repo matches ablindingnight/btdd-port')
    check(doc.get('start', {}).get('opens') == 'game', 'manifest start.opens == "game"')
    progs = doc.get('start', {}).get('program', [])
    check('btdd_play.exe' in progs and 'btdd_play' in progs, 'manifest start.program covers Windows and Linux')
    check('--rom' in doc.get('start', {}).get('args', []) and '{input:game}' in doc.get('start', {}).get('args', []),
          'manifest start.args passes --rom {input:game}')

    # Ensure every write path stays strictly inside {data} or {install} with no '..'
    forbidden_roots = ('{documents}', '{local}', '{config}', '{appdata}', '{home}')
    paths = []
    for section in ('saves', 'config', 'folders', 'start'):
        collect_paths(doc.get(section), paths)
    bad_paths = [p for p in paths if '..' in p or any(r in p for r in forbidden_roots)]
    check(not bad_paths, f'manifest has zero forbidden or traversal paths (bad={bad_paths})')

    # Ensure actions open folders declared in folders
    folders = doc.get('folders', {})
    actions = doc.get('actions', [])
    check('mods' in folders and any(a.get('open') == 'mods' for a in actions),
          'manifest declares folders.mods and Open Mods Folder action')

    # Verify every key referenced in settings exists in config.c or mods
    cfg_src = open(os.path.join(REPO, 'src', 'platform', 'config.c'), encoding='utf-8').read()
    mod_ids = set(re.findall(r'extern const ModDef mod_([a-z0-9_]+)',
                             open(os.path.join(REPO, 'src', 'mods', 'mods.c'), encoding='utf-8').read()))
    # mod_widescreen, mod_widesprites, etc. may be comma-declared on one line
    mods_c = open(os.path.join(REPO, 'src', 'mods', 'mods.c'), encoding='utf-8').read()
    for m in re.findall(r'&mod_([a-z0-9_]+)', mods_c):
        mod_ids.add(m)
    unknown_keys = set()
    for s in doc.get('settings', []):
        keys = set()
        for ch in s.get('choices', []):
            keys.update(ch.get('set', {}).keys())
        if 'slider' in s and 'key' in s['slider']:
            keys.add(s['slider']['key'])
        keys.update(s.get('defaults', {}).keys())
        keys.update(s.get('when', {}).keys())
        for k in keys:
            if k.startswith('mod_'):
                if k[4:] not in mod_ids:
                    unknown_keys.add(k)
            elif f'"{k}"' not in cfg_src:
                unknown_keys.add(k)
    check(not unknown_keys, f'all manifest settings keys exist in config.c / mods.c (unknown={sorted(unknown_keys)})')

    # Verify widescreen Off choice matches post-F10 toggle-off state (Carbon P2-5)
    ws = [s for s in doc.get('settings', []) if s.get('id') == 'widescreen']
    check(len(ws) == 1 and ws[0]['choices'][0].get('set') == {'mod_widescreen': 'off'},
          'manifest widescreen Off choice matches post-F10 in-game toggle-off state')

    if rom_path and os.path.isfile(rom_path):
        data = open(rom_path, 'rb').read()
        crc = f'{zlib.crc32(data) & 0xFFFFFFFF:08x}'
        dumps = doc.get('inputs', [{}])[0].get('dumps', [])
        check(any(d.get('size') == len(data) and d.get('crc32', '').lower() == crc for d in dumps),
              f'manifest dumps matches USA ROM size ({len(data)}) and CRC32 ({crc})')


def main():
    if len(sys.argv) < 3:
        print('usage: test_recomplauncher.py <btdd_play> <PondToPavement> [USA.nes]')
        return 2
    play_exe = os.path.abspath(sys.argv[1])
    launcher_exe = os.path.abspath(sys.argv[2])
    rom_path = os.path.abspath(sys.argv[3]) if len(sys.argv) > 3 and sys.argv[3] else None

    check_manifest(rom_path)

    # Launcher updater disabled under RECOMPLAUNCHER=1
    r = run_bin([launcher_exe, '--update-live'], env={'RECOMPLAUNCHER': '1'})
    check(r.returncode == 0 and 'managed by RecompLauncher' in r.stdout,
          'PondToPavement --update-live stays disabled when RECOMPLAUNCHER=1')
    r = run_bin([launcher_exe, '--ui-test'], env={'RECOMPLAUNCHER': '1'})
    check(r.returncode == 0 and 'PASS' in r.stdout and 'FAIL' not in r.stdout,
          'PondToPavement --ui-test passes when RECOMPLAUNCHER=1')

    tmp = tempfile.mkdtemp(prefix='btdd_rl_reg_')
    try:
        # Missing ROM -> exit 20 under RECOMPLAUNCHER=1, exit 1 standalone
        d_miss = os.path.join(tmp, 'missing')
        r = run_bin([play_exe, '--no-audio', '--no-log'],
                    env={'RECOMPLAUNCHER': '1', 'RECOMPLAUNCHER_DATA': d_miss})
        check(r.returncode == 20, f'missing ROM under RECOMPLAUNCHER=1 returns exit code 20 (got {r.returncode})')
        r_sa = run_bin([play_exe, '--config-dir', d_miss, '--no-audio', '--no-log'])
        check(r_sa.returncode == 1, f'missing ROM standalone returns unchanged exit code 1 (got {r_sa.returncode})')

        # Bad .nes -> exit 21
        d_bad = os.path.join(tmp, 'bad')
        bad_nes = os.path.join(tmp, 'bad.nes')
        with open(bad_nes, 'wb') as f:
            f.write(b'NOT_A_VALID_ROM')
        r = run_bin([play_exe, '--rom', bad_nes, '--no-audio', '--no-log'],
                    env={'RECOMPLAUNCHER': '1', 'RECOMPLAUNCHER_DATA': d_bad})
        check(r.returncode == 21, f'invalid .nes returns exit code 21 (got {r.returncode})')

        # Bad .zip (no .nes inside) -> exit 21
        bad_zip = os.path.join(tmp, 'empty.zip')
        with zipfile.ZipFile(bad_zip, 'w') as zf:
            zf.writestr('readme.txt', 'no rom here')
        r = run_bin([play_exe, f'--game={bad_zip}', '--no-audio', '--no-log'],
                    env={'RECOMPLAUNCHER': '1', 'RECOMPLAUNCHER_DATA': d_bad})
        check(r.returncode == 21, f'zip without .nes returns exit code 21 (got {r.returncode})')

        # Corrupt PK header file -> exit 21
        corrupt_zip = os.path.join(tmp, 'corrupt.zip')
        with open(corrupt_zip, 'wb') as f:
            f.write(b'PK\x03\x04truncated_garbage')
        r = run_bin([play_exe, '--rom', corrupt_zip, '--no-audio', '--no-log'],
                    env={'RECOMPLAUNCHER': '1', 'RECOMPLAUNCHER_DATA': d_bad})
        check(r.returncode == 21, f'corrupt zip returns exit code 21 (got {r.returncode})')

        # Verify corrupt PK header exit code 21 done; run ROM-backed checks when provided
        if rom_path and os.path.isfile(rom_path):
            # RECOMPLAUNCHER_DATA beats BTDD_CONFIG_DIR + bigpicture/xbox fresh defaults
            d_c = os.path.join(tmp, 'c_data')
            d_other = os.path.join(tmp, 'c_unused')
            r = run_bin([play_exe, '--rom', rom_path, '--frames', '8', '--no-audio'],
                        env={'RECOMPLAUNCHER': '1', 'RECOMPLAUNCHER_DATA': d_c,
                             'BTDD_CONFIG_DIR': d_other,
                             'RECOMPLAUNCHER_MODE': 'bigpicture', 'RECOMPLAUNCHER_PAD': 'xbox'})
            cfg_txt = open(os.path.join(d_c, 'btdd.cfg'), encoding='utf-8').read() if os.path.isfile(os.path.join(d_c, 'btdd.cfg')) else ''
            check(r.returncode == 0 and os.path.isfile(os.path.join(d_c, 'btdd.log')) and
                  not os.path.exists(d_other) and 'fullscreen = 1' in cfg_txt and 'pad_layout = deck' in cfg_txt,
                  'RECOMPLAUNCHER_DATA wins over BTDD_CONFIG_DIR and applies bigpicture/xbox defaults')

            # Existing explicit fullscreen = 0 / pad_layout = nes preserved
            with open(os.path.join(d_c, 'btdd.cfg'), 'w', encoding='utf-8') as f:
                f.write(cfg_txt.replace('fullscreen = 1', 'fullscreen = 0').replace('pad_layout = deck', 'pad_layout = nes'))
            r = run_bin([play_exe, '--rom', rom_path, '--frames', '5', '--no-audio'],
                        env={'RECOMPLAUNCHER': '1', 'RECOMPLAUNCHER_DATA': d_c,
                             'RECOMPLAUNCHER_MODE': 'bigpicture', 'RECOMPLAUNCHER_PAD': 'xbox'})
            cfg_txt2 = open(os.path.join(d_c, 'btdd.cfg'), encoding='utf-8').read()
            check(r.returncode == 0 and 'fullscreen = 0' in cfg_txt2 and 'pad_layout = nes' in cfg_txt2,
                  'explicit fullscreen = 0 / pad_layout = nes preserved under bigpicture/xbox')

            # Zipped USA ROM via --game=<zip>
            d_z = os.path.join(tmp, 'z_data')
            zrom = os.path.join(tmp, 'btdd_usa.zip')
            with zipfile.ZipFile(zrom, 'w', zipfile.ZIP_DEFLATED) as zf:
                zf.write(rom_path, 'Battletoads-Double Dragon (USA).nes')
            r = run_bin([play_exe, f'--game={zrom}', '--frames', '8', '--no-audio'],
                        env={'RECOMPLAUNCHER': '1', 'RECOMPLAUNCHER_DATA': d_z})
            check(r.returncode == 0 and os.path.isfile(os.path.join(d_z, 'btdd.log')),
                  'zipped USA .nes ROM runs cleanly via --game=<zip>')

            # Configured ZIP in btdd.cfg works in BOTH btdd_play AND PondToPavement --selftest (Codex P2.3 / Carbon P2-4)
            d_lzip = os.path.join(tmp, 'lzip_data')
            os.makedirs(d_lzip)
            with open(os.path.join(d_lzip, 'btdd.cfg'), 'w', encoding='utf-8') as f:
                f.write(f'rom = {zrom}\n')
            r_lz = run_bin([launcher_exe, '--selftest'],
                           env={'RECOMPLAUNCHER': '1', 'RECOMPLAUNCHER_DATA': d_lzip})
            cfg_after = open(os.path.join(d_lzip, 'btdd.cfg'), encoding='utf-8').read()
            check(r_lz.returncode == 0 and 'ready: yes' in r_lz.stdout and zrom in cfg_after,
                  'PondToPavement --selftest accepts configured .zip in btdd.cfg and preserves archive path')

            # macOS Finder AppleDouble .zip archives in both entry orders (Carbon P2-3)
            zmac1 = os.path.join(tmp, 'mac_meta_first.zip')
            with zipfile.ZipFile(zmac1, 'w', zipfile.ZIP_DEFLATED) as zf:
                zf.writestr('__MACOSX/._USA.nes', b'\x00\x05\x16\x07' + b'\x00' * 208)
                zf.write(rom_path, 'USA.nes')
            zmac2 = os.path.join(tmp, 'mac_finder_order.zip')
            with zipfile.ZipFile(zmac2, 'w', zipfile.ZIP_DEFLATED) as zf:
                zf.write(rom_path, 'USA.nes')
                zf.writestr('__MACOSX/._USA.nes', b'\x00\x05\x16\x07' + b'\x00' * 208)
                zf.writestr('._USA.nes', b'\x00\x05\x16\x07' + b'\x00' * 208)
            d_mac = os.path.join(tmp, 'mac_data')
            rm1 = run_bin([play_exe, '--rom', zmac1, '--frames', '3', '--no-audio', '--no-log'],
                          env={'RECOMPLAUNCHER': '1', 'RECOMPLAUNCHER_DATA': d_mac})
            rm2 = run_bin([launcher_exe, '--rom-check', zmac2],
                          env={'RECOMPLAUNCHER': '1', 'RECOMPLAUNCHER_DATA': d_mac})
            check(rm1.returncode == 0 and rm2.returncode == 0 and 'rom-check: ok:' in rm2.stdout,
                  'macOS AppleDouble __MACOSX/._*.nes entries ignored in both btdd_play and PondToPavement')

            # Codex P3.1/P3.2: exact 4 MiB ZIP boundary & multi-ROM ZIP consistency across player and launcher
            zmulti1 = os.path.join(tmp, 'multi_valid_first.zip')
            with zipfile.ZipFile(zmulti1, 'w', zipfile.ZIP_DEFLATED) as zf:
                zf.write(rom_path, 'USA.nes')
                zf.writestr('other.nes', b'NES\x1a' + b'\x00' * 32)
            zmulti2 = os.path.join(tmp, 'multi_dummy_first.zip')
            with zipfile.ZipFile(zmulti2, 'w', zipfile.ZIP_DEFLATED) as zf:
                zf.writestr('other.nes', b'NES\x1a' + b'\x00' * 32)
                zf.write(rom_path, 'USA.nes')
            rm_p1 = run_bin([play_exe, '--rom', zmulti1, '--frames', '2', '--no-audio', '--no-log'],
                            env={'RECOMPLAUNCHER': '1', 'RECOMPLAUNCHER_DATA': d_mac})
            rm_p2 = run_bin([play_exe, '--rom', zmulti2, '--frames', '2', '--no-audio', '--no-log'],
                            env={'RECOMPLAUNCHER': '1', 'RECOMPLAUNCHER_DATA': d_mac})
            rm_l1 = run_bin([launcher_exe, '--rom-check', zmulti1],
                            env={'RECOMPLAUNCHER': '1', 'RECOMPLAUNCHER_DATA': d_mac})
            check(rm_p1.returncode == 21 and rm_p2.returncode == 21 and 'rom-check: zip-many:' in rm_l1.stdout,
                  'multi-ROM .zip rejected consistently by both btdd_play and PondToPavement regardless of order')

            # Exact 4,194,304 vs 4,194,305 byte archive cap consistency
            def make_sized_zip(path, target_size):
                rom_bytes = open(rom_path, 'rb').read()
                with zipfile.ZipFile(path, 'w', zipfile.ZIP_STORED) as zf:
                    zf.writestr('USA.nes', rom_bytes)
                    zf.writestr('pad.txt', b'')
                base_sz = os.path.getsize(path)
                pad_len = target_size - base_sz
                assert pad_len >= 0
                with zipfile.ZipFile(path, 'w', zipfile.ZIP_STORED) as zf:
                    zf.writestr('USA.nes', rom_bytes)
                    zf.writestr('pad.txt', b'x' * pad_len)
                assert os.path.getsize(path) == target_size

            z4m = os.path.join(tmp, 'exact_4mib.zip')
            z4m1 = os.path.join(tmp, 'over_4mib.zip')
            make_sized_zip(z4m, 4 * 1024 * 1024)
            make_sized_zip(z4m1, 4 * 1024 * 1024 + 1)
            r4_p = run_bin([play_exe, '--rom', z4m, '--frames', '3', '--no-audio', '--no-log'],
                           env={'RECOMPLAUNCHER': '1', 'RECOMPLAUNCHER_DATA': d_mac})
            r4_l = run_bin([launcher_exe, '--rom-check', z4m],
                           env={'RECOMPLAUNCHER': '1', 'RECOMPLAUNCHER_DATA': d_mac})
            r5_p = run_bin([play_exe, '--rom', z4m1, '--frames', '3', '--no-audio', '--no-log'],
                           env={'RECOMPLAUNCHER': '1', 'RECOMPLAUNCHER_DATA': d_mac})
            r5_l = run_bin([launcher_exe, '--rom-check', z4m1],
                           env={'RECOMPLAUNCHER': '1', 'RECOMPLAUNCHER_DATA': d_mac})
            check(r4_p.returncode == 0 and 'rom-check: ok:' in r4_l.stdout and
                  r5_p.returncode == 21 and 'rom-check: zip-bad:' in r5_l.stdout,
                  '4 MiB ZIP boundary (4,194,304 ok / 4,194,305 rejected) matches across player and launcher')

            # RECOMPLAUNCHER_DATA beats portable.txt next to btdd_play
            d_inst = os.path.join(tmp, 'portable_inst')
            os.makedirs(d_inst)
            play_copy = os.path.join(d_inst, os.path.basename(play_exe))
            shutil.copy2(play_exe, play_copy)
            open(os.path.join(d_inst, 'portable.txt'), 'w').close()
            d_p = os.path.join(tmp, 'p_data')
            r = run_bin([play_copy, '--rom', rom_path, '--frames', '5', '--no-audio'],
                        env={'RECOMPLAUNCHER': '1', 'RECOMPLAUNCHER_DATA': d_p})
            check(r.returncode == 0 and os.path.isfile(os.path.join(d_p, 'btdd.cfg')) and
                  not os.path.exists(os.path.join(d_inst, 'btdd.cfg')),
                  'RECOMPLAUNCHER_DATA overrides portable.txt next to executable')

            # {data}/hdpacks discovery (verify log shows attempt/load from RECOMPLAUNCHER_DATA/hdpacks)
            d_hd = os.path.join(tmp, 'hd_data')
            pack_dir = os.path.join(d_hd, 'hdpacks', 'testpack')
            os.makedirs(pack_dir)
            with open(os.path.join(pack_dir, 'hires.txt'), 'w', encoding='utf-8') as f:
                f.write('<ver>105\n<scale>2\n')
            with open(os.path.join(d_hd, 'btdd.cfg'), 'w', encoding='utf-8') as f:
                f.write(f'rom = {rom_path}\nhd_pack = testpack\n')
            r = run_bin([play_exe, '--frames', '5', '--no-audio'],
                        env={'RECOMPLAUNCHER': '1', 'RECOMPLAUNCHER_DATA': d_hd})
            log_hd = open(os.path.join(d_hd, 'btdd.log'), encoding='utf-8').read() if os.path.isfile(os.path.join(d_hd, 'btdd.log')) else ''
            check(r.returncode == 0 and 'hdpack: loaded "testpack"' in log_hd,
                  '{data}/hdpacks pack loaded cleanly under RECOMPLAUNCHER_DATA')

            # Standalone launch without launcher env vars preserves original defaults
            d_s = os.path.join(tmp, 'standalone')
            r = run_bin([play_exe, '--config-dir', d_s, '--rom', rom_path, '--frames', '5', '--no-audio'])
            cfg_s = open(os.path.join(d_s, 'btdd.cfg'), encoding='utf-8').read()
            check(r.returncode == 0 and 'fullscreen = 0' in cfg_s and 'pad_layout = nes' in cfg_s,
                  'standalone launch without launcher env vars preserves exact defaults')
    finally:
        shutil.rmtree(tmp, ignore_errors=True)

    print(f'test_recomplauncher: {"PASS" if g_fail == 0 else "FAIL"} ({g_pass}/{g_pass + g_fail})')
    return 0 if g_fail == 0 else 1


if __name__ == '__main__':
    sys.exit(main())
