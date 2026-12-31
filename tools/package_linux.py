#!/usr/bin/env python3
"""package_linux.py: stage and package the portable Linux release archive (.tar.gz).

  python3 tools/package_linux.py [--build-dir DIR] [--out DIR] [--arch ARCH] [--suffix S] [--skip-build]

1. Unless --skip-build is passed, configures and builds Release (SDL3 static, M15 native C11 engine compiled in,
   BTDD_LIBTCC=OFF, BTDD_RELEASE_PATHS=ON) into --build-dir.
2. Stages PondToPavement/ containing: PondToPavement, btdd_play, run-btdd.sh, meta/btdd.meta, fonts/ + OFL
   licences, art/, LICENSE.txt, How to play.txt, Play online.txt, and BATOCERA_AND_HANDHELDS.md.
   Never includes ROMs, Gamefiles/, private/, generated/, or user caches.
3. Audits the staged folder with tools/release_audit.py (fails if not CLEAN).
4. Creates OUT/PondToPavement-linux-<arch>-<date><suffix>.tar.gz and SHA256SUMS-linux-<arch>-<date><suffix>.txt.
"""
import argparse
import datetime
import glob
import hashlib
import os
import platform
import re
import shutil
import stat
import subprocess
import sys
import tarfile

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXES = ['PondToPavement', 'btdd_play']

RUN_SCRIPT = """#!/usr/bin/env bash
# Portable launcher wrapper for Linux desktop, Steam Deck, and Batocera.
set -euo pipefail
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
if [ "${1:-}" = "--play" ]; then
    shift
    exec "$HERE/btdd_play" "$@"
fi
exec "$HERE/PondToPavement" "$@"
"""


def run(cmd, **kw):
    print('>', ' '.join(cmd))
    return subprocess.run(cmd, **kw)


def build(build_dir):
    cfg = ['cmake', '-S', REPO, '-B', build_dir, '-DCMAKE_BUILD_TYPE=Release',
           '-DBTDD_SDL=ON', '-DBTDD_LIBTCC=OFF', '-DBTDD_RELEASE_PATHS=ON', '-DBTDD_WERROR=ON']
    if shutil.which('ninja'):
        cfg += ['-G', 'Ninja']
    if run(cfg).returncode:
        sys.exit('configure failed')
    if run(['cmake', '--build', build_dir, '--target', 'btdd_launcher', 'btdd_play', '--parallel']).returncode:
        sys.exit('build failed')
    return build_dir


def copytree(src, dst, pattern=None):
    for root, _, files in os.walk(src):
        for f in files:
            if pattern and not re.search(pattern, f):
                continue
            s = os.path.join(root, f)
            d = os.path.join(dst, os.path.relpath(s, src))
            os.makedirs(os.path.dirname(d), exist_ok=True)
            shutil.copy2(s, d)


def stage(bin_dir, dest):
    if os.path.exists(dest):
        shutil.rmtree(dest)
    os.makedirs(dest)
    for e in EXES:
        src = os.path.join(bin_dir, e)
        if not os.path.isfile(src):
            sys.exit(f'missing binary: {src}')
        dst = os.path.join(dest, e)
        shutil.copy2(src, dst)
        os.chmod(dst, os.stat(dst).st_mode | stat.S_IXUSR | stat.S_IXGRP | stat.S_IXOTH)
    sh_path = os.path.join(dest, 'run-btdd.sh')
    with open(sh_path, 'w', encoding='utf-8', newline='\n') as f:
        f.write(RUN_SCRIPT)
    os.chmod(sh_path, 0o755)
    lic = os.path.join(dest, 'licenses')
    os.makedirs(lic)
    shutil.copy2(os.path.join(REPO, 'LICENSE'), os.path.join(dest, 'LICENSE.txt'))
    os.makedirs(os.path.join(dest, 'meta'))
    shutil.copy2(os.path.join(REPO, 'meta', 'btdd.meta'), os.path.join(dest, 'meta', 'btdd.meta'))
    copytree(os.path.join(REPO, 'res', 'fonts'), os.path.join(dest, 'fonts'))
    copytree(os.path.join(REPO, 'res', 'art'), os.path.join(dest, 'art'))
    for f in glob.glob(os.path.join(dest, 'fonts', 'OFL-*.txt')):
        shutil.copy2(f, lic)
    shutil.copy2(os.path.join(REPO, 'docs', 'HOW_TO_PLAY.txt'), os.path.join(dest, 'How to play.txt'))
    shutil.copy2(os.path.join(REPO, 'docs', 'PLAY_ONLINE.md'), os.path.join(dest, 'Play online.txt'))
    shutil.copy2(os.path.join(REPO, 'recomplauncher.json'), os.path.join(dest, 'recomplauncher.json'))
    guide = os.path.join(REPO, 'docs', 'BATOCERA_AND_HANDHELDS.md')
    if os.path.isfile(guide):
        shutil.copy2(guide, os.path.join(dest, 'BATOCERA_AND_HANDHELDS.md'))


def audit(folder):
    r = run([sys.executable, os.path.join(REPO, 'tools', 'release_audit.py'), folder], capture_output=True, text=True)
    line = (r.stdout.strip().splitlines() or ['?'])[-1]
    print('  audit:', line)
    return r.returncode == 0 and 'CLEAN' in line


def sha256_of(path):
    h = hashlib.sha256()
    with open(path, 'rb') as f:
        for chunk in iter(lambda: f.read(1 << 16), b''):
            h.update(chunk)
    return h.hexdigest()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--build-dir', default=os.path.join(REPO, 'build-linux'))
    ap.add_argument('--out', default=os.path.join(os.path.dirname(REPO), 'release'))
    ap.add_argument('--arch', default=platform.machine() or 'x86_64')
    ap.add_argument('--suffix', default='')
    ap.add_argument('--skip-build', action='store_true')
    ap.add_argument('--no-audit', action='store_true', help='skip ROM-based release_audit.py (for ROM-free CI)')
    ap.add_argument('--allow-dirty', action='store_true', help='allow packaging from a dirty git working tree')
    a = ap.parse_args()
    if not a.allow_dirty:
        gs = subprocess.run(['git', 'status', '--porcelain'], cwd=REPO, capture_output=True, text=True)
        if gs.returncode != 0:
            print('ERROR: git status failed (rc=%d); pass --allow-dirty only for non-release builds' % gs.returncode)
            return 2
        if gs.stdout.strip():
            print('ERROR: git working tree is dirty; commit/stash changes or pass --allow-dirty:')
            print(gs.stdout.strip())
            return 2

    date = datetime.date.today().strftime('%Y%m%d')
    bin_dir = a.build_dir if a.skip_build else build(a.build_dir)
    out = os.path.abspath(a.out)
    os.makedirs(out, exist_ok=True)
    dest = os.path.join(out, f'stage-linux-{a.arch}-{date}', 'PondToPavement')
    stage(bin_dir, dest)
    print('staged:', dest)
    if not a.no_audit:
        if not audit(dest):
            sys.exit('PACKAGE CHECKS FAILED (audit)')

    tar_name = f'PondToPavement-linux-{a.arch}-{date}{a.suffix}.tar.gz'
    tar_path = os.path.join(out, tar_name)
    if os.path.exists(tar_path):
        os.remove(tar_path)
    with tarfile.open(tar_path, 'w:gz', compresslevel=9) as tf:
        tf.add(dest, arcname='PondToPavement')
    print(f'archive: {tar_path} ({os.path.getsize(tar_path) / 1e6:.1f} MB)')

    sums_path = os.path.join(out, f'SHA256SUMS-linux-{a.arch}-{date}{a.suffix}.txt')
    with open(sums_path, 'w', encoding='utf-8', newline='\n') as sf:
        sf.write(f'{sha256_of(tar_path)}  {tar_name}\n')
    print('checksums:', sums_path)
    print('PACKAGE OK')
    return 0


if __name__ == '__main__':
    sys.exit(main())
