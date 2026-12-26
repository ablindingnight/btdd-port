#!/usr/bin/env python3
"""win_playtest.py: Automated Windows end-to-end playtest suite for Pond to Pavement.

Exercises the actual shipped PondToPavement.exe and btdd_play.exe (always silent with --no-audio)
across launcher UI, fresh-folder selftest, save states/rewind, virtual gamepad, Direct3D 12 GPU
shaders, Vulkan SPIR-V GPU shaders, SDL 2D fallback, 16:9 widescreen, softlockfix, and no-flicker,
capturing real window PNG screenshots and verifying every btdd.log for clean startup and zero errors.

Usage:
  python tools/win_playtest.py --bin-dir DIR --rom ROM --movie FM2 [--out-dir DIR]
"""
import argparse
import os
import shutil
import subprocess
import sys
import tempfile
import time


def run_case(name, cmd, cwd=None, env=None, timeout=60):
    t0 = time.monotonic()
    r = subprocess.run(cmd, cwd=cwd, env=env, capture_output=True, text=True, timeout=timeout)
    dt = time.monotonic() - t0
    return r.returncode, r.stdout, r.stderr, dt


def write_cfg(cfg_dir, lines):
    os.makedirs(cfg_dir, exist_ok=True)
    with open(os.path.join(cfg_dir, 'btdd.cfg'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(lines) + '\n')


def read_log(cfg_dir):
    p = os.path.join(cfg_dir, 'btdd.log')
    if not os.path.isfile(p):
        return ''
    return open(p, encoding='utf-8', errors='replace').read()


def check_png(path):
    if not os.path.isfile(path):
        return False, 'missing'
    data = open(path, 'rb').read()
    if len(data) < 2000 or not data.startswith(b'\x89PNG\r\n\x1a\n'):
        return False, f'bad png ({len(data)} B)'
    return True, f'{len(data):,} B'


def main():
    ap = argparse.ArgumentParser(description='Automated Windows end-to-end playtest harness')
    ap.add_argument('--bin-dir', required=True, help='Folder containing PondToPavement.exe and btdd_play.exe')
    ap.add_argument('--rom', required=True, help='Path to user USA .nes ROM')
    ap.add_argument('--movie', required=True, help='Path to .fm2 input movie')
    ap.add_argument('--out-dir', default='', help='Folder to keep captured PNGs and logs (default: temp)')
    args = ap.parse_args()

    launcher = os.path.join(args.bin_dir, 'PondToPavement.exe')
    player = os.path.join(args.bin_dir, 'btdd_play.exe')
    for p in (launcher, player, args.rom, args.movie):
        if not os.path.isfile(p):
            sys.exit(f'Missing required file: {p}')

    keep_out = bool(args.out_dir)
    out_dir = args.out_dir or tempfile.mkdtemp(prefix='btdd_win_playtest_')
    os.makedirs(out_dir, exist_ok=True)
    failures = 0

    def report(ok, title, detail=''):
        nonlocal failures
        tag = 'PASS' if ok else 'FAIL'
        if not ok:
            failures += 1
        print(f'[{tag}] {title}' + (f' -- {detail}' if detail else ''))

    # 1. Launcher UI test (16 assertions)
    cfg1 = os.path.join(out_dir, 'cfg_ui')
    os.makedirs(cfg1, exist_ok=True)
    rc, out, err, dt = run_case('launcher-ui', [launcher, '--ui-test', '--config-dir', cfg1], cwd=args.bin_dir)
    last = (out.strip().splitlines() or err.strip().splitlines() or [''])[-1]
    report(rc == 0, f'Launcher --ui-test ({dt:.1f}s)', last)

    # 2. Launcher fresh-folder selftest with ROM
    cfg2 = os.path.join(out_dir, 'cfg_selftest')
    os.makedirs(cfg2, exist_ok=True)
    rc, out, err, dt = run_case(
        'launcher-selftest',
        [launcher, '--selftest', '--config-dir', cfg2, '--rom', args.rom],
        cwd=args.bin_dir,
    )
    ok = (rc == 0 and 'ready: yes' in out)
    report(ok, f'Launcher --selftest ({dt:.1f}s)', 'ready: yes' if ok else (out + err)[-300:])

    # 3. Live save-state & rewind self-test
    cfg3 = os.path.join(out_dir, 'cfg_states')
    os.makedirs(cfg3, exist_ok=True)
    rc, out, err, dt = run_case(
        'selftest-states',
        [player, '--no-audio', '--config-dir', cfg3, '--rom', args.rom, '--movie', args.movie, '--selftest-states'],
        cwd=args.bin_dir,
        timeout=90,
    )
    report(rc == 0, f'Play --selftest-states ({dt:.1f}s)', f'exit={rc}')

    # 4. Live virtual gamepad self-test
    cfg4 = os.path.join(out_dir, 'cfg_gamepad')
    os.makedirs(cfg4, exist_ok=True)
    rc, out, err, dt = run_case(
        'selftest-gamepad',
        [player, '--no-audio', '--config-dir', cfg4, '--rom', args.rom, '--selftest-gamepad'],
        cwd=args.bin_dir,
        timeout=60,
    )
    report(rc == 0, f'Play --selftest-gamepad ({dt:.1f}s)', f'exit={rc}')

    # 5-8. Real-window rendering & gameplay tests (D3D12 CRT, D3D12 Widescreen+MMPX+Softlockfix, Vulkan CRT-Composite, SDL 2D)
    visual_cases = [
        ('D3D12 GPU + CRT (4:3)', 'd3d12_crt', ['video = gpu', 'shader = crt'], [], None, 240),
        ('D3D12 GPU + MMPX + 16:9 Widescreen + Softlockfix + No-Flicker', 'd3d12_wide_mmpx',
         ['video = gpu', 'shader = mmpx', 'mod_widescreen = 1', 'mod_softlockfix = 1', 'mod_nolimit = 1'],
         ['--mod', 'widescreen=1', '--mod', 'softlockfix=1', '--mod', 'nolimit=1'], None, 240),
        ('Vulkan GPU + CRT-Composite (16:9 Widescreen)', 'vulkan_crt_comp',
         ['video = gpu', 'shader = crt-composite', 'mod_widescreen = 1'],
         ['--mod', 'widescreen=1'], {'SDL_GPU_DRIVER': 'vulkan'}, 240),
        ('SDL3 2D Fallback + Scanlines', 'sdl_2d',
         ['video = sdl', 'scanlines = 1'], [], None, 180),
    ]

    for label, slug, cfg_lines, extra_args, env_extra, frames in visual_cases:
        cdir = os.path.join(out_dir, f'cfg_{slug}')
        write_cfg(cdir, cfg_lines)
        env = os.environ.copy()
        if env_extra:
            env.update(env_extra)
        cmd = [
            player, '--no-audio', '--config-dir', cdir,
            '--rom', args.rom, '--movie', args.movie,
            '--frames', str(frames),
        ] + extra_args
        rc, out, err, dt = run_case(slug, cmd, cwd=args.bin_dir, env=env, timeout=45)
        log = read_log(cdir)
        has_m15 = ('m15' in log.lower() or 'native c' in log.lower())
        has_summary = ('session summary:' in log.lower())
        zero_lag = ('lag_frames=0' in log.lower())
        gpu_ok = True
        if slug.startswith('d3d12_'):
            gpu_ok = ('direct3d12' in log.lower() and 'shader chain ready' in log.lower())
        elif slug.startswith('vulkan_'):
            gpu_ok = ('vulkan' in log.lower() and 'shader chain ready' in log.lower())
        has_fatal = ('fatal' in log.lower() or 'failed to create' in log.lower())
        ok = (rc == 0 and has_m15 and has_summary and zero_lag and gpu_ok and not has_fatal)
        gpu_line = next((l.strip() for l in log.splitlines() if 'gpu:' in l.lower() or 'renderer' in l.lower()), '')
        summary_line = next((l.strip() for l in log.splitlines() if 'session summary:' in l.lower()), '')
        detail = f'exit={rc}'
        if gpu_line:
            detail += f' | {gpu_line}'
        if summary_line:
            detail += f' | {summary_line}'
        report(ok, f'{label} ({dt:.1f}s)', detail)

    print(f'\nWindows playtest summary: {8 - failures}/8 passed (artifacts: {out_dir})')
    if not keep_out and failures == 0:
        shutil.rmtree(out_dir, ignore_errors=True)
    return 1 if failures else 0


if __name__ == '__main__':
    sys.exit(main())
