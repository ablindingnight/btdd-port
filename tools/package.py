#!/usr/bin/env python3
"""package.py: build the Windows release installer and portable zip (MSVC).

  python tools/package.py [--out DIR] [--skip-build] [--rom ROM] [--no-test]

1. Builds Release with Visual Studio's CMake into build-pkg: static CRT (/MT, no VC++ redistributable), SDL static,
   with the M15 native C11 game engine compiled directly into PondToPavement.exe and btdd_play.exe (no runtime
   compiler, no libtcc.dll, no third-party DLLs).
2. Stages PondToPavement/ in OUT/stage-<date>: PondToPavement.exe, btdd_play.exe, meta/btdd.meta, fonts + OFL
   licences, art, LICENSE, "How to play.txt", "Play online.txt". Never the ROM, Gamefiles, private/, generated/ or caches.
3. Checks: tools/release_audit.py on the staged folder; the exes import only Windows system DLLs.
4. Builds the per-user installer OUT/PondToPavement-setup-<date>.exe with Inno Setup (installer/PondToPavement.iss;
   ISCC from the ISCC environment variable, the per-user Programs folder or Program Files; skipped with a note
   if absent or with --no-installer) and test-installs it silently into a temporary folder (no shortcuts), checks the files, then uninstalls it.
5. Zips to OUT/PondToPavement-portable-<date>.zip, writes SHA256SUMS.txt, audits the zip's files again (extracted to a
   fresh folder) and, with --rom, runs "PondToPavement --selftest --rom ROM" from that folder with settings kept inside it.
OUT defaults to ..\\..\\release (C:\\Users\\...\\Battle\\release), outside the repo.
"""
import argparse
import datetime
import glob
import hashlib
import os
import re
import shutil
import subprocess
import sys
import tempfile
import zipfile

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BATTLE = os.path.dirname(REPO)
def find_vs():
    vsw = r'C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe'
    if os.path.isfile(vsw):
        r = subprocess.run([vsw, '-latest', '-requires', 'Microsoft.VisualStudio.Component.VC.Tools.x86.x64',
                            '-property', 'installationPath'], capture_output=True, text=True)
        p = r.stdout.strip()
        if p and os.path.isdir(p):
            return p
    return r'C:\Program Files\Microsoft Visual Studio\18\Community'


VS = find_vs()
VS_CMAKE = os.path.join(VS, r'Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe')
if not os.path.isfile(VS_CMAKE):
    VS_CMAKE = shutil.which('cmake') or VS_CMAKE
EXES = ['PondToPavement.exe', 'btdd_play.exe']
SYSTEM_DLLS = {'kernel32.dll', 'user32.dll', 'gdi32.dll', 'advapi32.dll', 'shell32.dll', 'ole32.dll', 'oleaut32.dll',
               'imm32.dll', 'version.dll', 'winmm.dll', 'setupapi.dll', 'ws2_32.dll', 'iphlpapi.dll', 'cfgmgr32.dll',
               'hid.dll', 'dxgi.dll', 'd3d11.dll', 'd3d12.dll', 'dwmapi.dll', 'uxtheme.dll', 'shlwapi.dll',
               'comdlg32.dll', 'winhttp.dll', 'msvcrt.dll', 'bcrypt.dll', 'crypt32.dll', 'combase.dll', 'ntdll.dll', 'opengl32.dll',
               'dinput8.dll', 'xinput1_4.dll', 'mfplat.dll', 'mf.dll', 'mfreadwrite.dll', 'avrt.dll', 'powrprof.dll',
               'userenv.dll', 'secur32.dll', 'rpcrt4.dll', 'sechost.dll', 'wininet.dll', 'normaliz.dll',
               'wtsapi32.dll', 'mmdevapi.dll', 'propsys.dll', 'dbghelp.dll', 'psapi.dll'}


def run(cmd, **kw):
    print('>', ' '.join(cmd))
    return subprocess.run(cmd, **kw)


def build():
    b = os.path.join(REPO, 'build-pkg')
    cfg = [VS_CMAKE, '-S', REPO, '-B', b, '-DBTDD_LIBTCC=OFF', '-DBTDD_RELEASE_PATHS=ON',
           '-DBTDD_WERROR=ON', '-DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded']
    if run(cfg, stdout=subprocess.DEVNULL).returncode:
        sys.exit('configure failed')
    targets = ['btdd_launcher', 'btdd_play']
    r = run([VS_CMAKE, '--build', b, '--config', 'Release', '--target'] + targets + ['--', '-m:4', '-nodeReuse:false'],
            capture_output=True, text=True)
    if r.returncode:
        print(r.stdout[-4000:])
        sys.exit('build failed')
    return os.path.join(b, 'Release')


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
        shutil.copy2(os.path.join(bin_dir, e), dest)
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


def audit(folder):
    r = run([sys.executable, os.path.join(REPO, 'tools', 'release_audit.py'), folder], capture_output=True, text=True)
    line = (r.stdout.strip().splitlines() or ['?'])[-1]
    print('  audit:', line)
    return r.returncode == 0 and 'CLEAN' in line


def dumpbin():
    m = sorted(glob.glob(os.path.join(VS, r'VC\Tools\MSVC\*\bin\Hostx64\x64\dumpbin.exe')))
    return m[-1] if m else None


def deps_ok(folder):
    db = dumpbin()
    if not db:
        print('  dependencies: dumpbin not found, not checked')
        return True
    ok = True
    for e in EXES:
        out = subprocess.run([db, '/nologo', '/dependents', os.path.join(folder, e)], capture_output=True,
                             text=True).stdout
        dlls = sorted({l.strip().lower() for l in out.splitlines()
                       if l.strip().lower().endswith('.dll') and not l.strip().lower().startswith('dump of file')})
        bad = [d for d in dlls if d not in SYSTEM_DLLS and not d.startswith('api-ms-win-')]
        print('  %-20s imports %s%s' % (e, ', '.join(dlls), ('  NOT SYSTEM: ' + ', '.join(bad)) if bad else ''))
        ok &= not bad
    return ok


def selftest(folder, rom):
    env = dict(os.environ)
    env['BTDD_CACHE_DIR'] = os.path.join(folder, '_test_cache')
    env['LOCALAPPDATA'] = os.path.join(folder, '_test_localappdata')
    os.makedirs(env['BTDD_CACHE_DIR'], exist_ok=True)
    os.makedirs(env['LOCALAPPDATA'], exist_ok=True)
    open(os.path.join(folder, 'btdd.cfg'), 'w').close()  # settings stay in the test folder (not the user's)
    r = subprocess.run([os.path.join(folder, 'PondToPavement.exe'), '--selftest', '--rom', rom], capture_output=True,
                       text=True, env=env, cwd=folder, timeout=900)
    for l in (r.stdout + r.stderr).strip().splitlines():
        print('  ' + l)
    return r.returncode == 0 and 'ready: yes' in r.stdout


def find_iscc():
    for p in (os.environ.get('ISCC'), os.path.join(os.environ.get('LOCALAPPDATA', ''), 'Programs', 'Inno Setup 6', 'ISCC.exe'),
              r'C:\Program Files (x86)\Inno Setup 6\ISCC.exe', r'C:\Program Files\Inno Setup 6\ISCC.exe'):
        if p and os.path.isfile(p):
            return p
    return None


def app_version():
    """The one version number (VERSION at the repo root): the launcher's LAUNCHER_VERSION and the installer's AppVersion."""
    return open(os.path.join(REPO, 'VERSION'), encoding='utf-8').read().strip()


def installer(dest, out, name, version, test):
    """Inno Setup per-user installer of the staged folder; with test, a silent install into a temp folder (no
    shortcuts) whose files must match the stage, then a silent uninstall. Returns True if fine or skipped."""
    iscc = find_iscc()
    if not iscc:
        print('  installer: SKIPPED (Inno Setup 6 not found; set ISCC)')
        return True
    iss = os.path.join(REPO, 'installer', 'PondToPavement.iss')
    r = run([iscc, '/Q', '/DStageDir=' + dest, '/DAppVersion=' + version, '/O' + out, '/F' + name, iss],
            capture_output=True, text=True)
    exe = os.path.join(out, name + '.exe')
    if r.returncode or not os.path.isfile(exe):
        print('  installer: FAILED', (r.stdout + r.stderr).strip()[-300:])
        return False
    print('installer: %s (%.1f MB)' % (exe, os.path.getsize(exe) / 1e6))
    if not test:
        return True
    t = tempfile.mkdtemp(prefix='btdd_setup_test_')
    target = os.path.join(t, 'Pond to Pavement')
    r = run([exe, '/VERYSILENT', '/SUPPRESSMSGBOXES', '/NORESTART', '/CURRENTUSER', '/NOICONS', '/TASKS=',
             '/DIR=' + target], capture_output=True, text=True, timeout=300)
    want = sorted(os.path.relpath(os.path.join(rt, f), dest) for rt, _, fs in os.walk(dest) for f in fs)
    got = sorted(os.path.relpath(os.path.join(rt, f), target) for rt, _, fs in os.walk(target) for f in fs
                 if not f.startswith('unins'))
    ok = r.returncode == 0 and want == got
    print('  installer test: %s (%d files installed%s)' % ('ok' if ok else 'FAILED', len(got),
                                                         '' if want == got else ', differ from the stage'))
    unins = os.path.join(target, 'unins000.exe')
    if os.path.isfile(unins):
        run([unins, '/VERYSILENT', '/SUPPRESSMSGBOXES', '/NORESTART'], timeout=300)
        for _ in range(20):  # the uninstaller finishes in a copy of itself
            if not os.path.exists(os.path.join(target, 'PondToPavement.exe')):
                break
            import time
            time.sleep(0.5)
        gone = not os.path.exists(os.path.join(target, 'PondToPavement.exe'))
        print('  uninstall test:', 'ok' if gone else 'FAILED (files left)')
        ok &= gone
    shutil.rmtree(t, ignore_errors=True)
    return ok


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', default=os.path.join(BATTLE, 'release'))
    ap.add_argument('--suffix', default='', help='added after the date, e.g. b for a second build that day')
    ap.add_argument('--skip-build', action='store_true')
    ap.add_argument('--rom')
    ap.add_argument('--no-test', action='store_true')
    ap.add_argument('--no-installer', action='store_true')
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
    bin_dir = os.path.join(REPO, 'build-pkg', 'Release') if a.skip_build else build()
    a.out = os.path.abspath(a.out)  # Inno Setup resolves relative paths from the .iss folder
    os.makedirs(a.out, exist_ok=True)
    dest = os.path.join(a.out, 'stage-' + date, 'PondToPavement')
    stage(bin_dir, dest)
    ok = True
    print('staged:', dest)
    ok &= audit(dest)
    ok &= deps_ok(dest)
    zpath = os.path.join(a.out, 'PondToPavement-portable-%s%s.zip' % (date, a.suffix))
    if os.path.exists(zpath):
        os.remove(zpath)
    with zipfile.ZipFile(zpath, 'w', zipfile.ZIP_DEFLATED, compresslevel=9) as z:
        for root, _, files in os.walk(dest):
            for f in files:
                p = os.path.join(root, f)
                z.write(p, os.path.join('PondToPavement', os.path.relpath(p, dest)))
    print('zip: %s (%.1f MB)' % (zpath, os.path.getsize(zpath) / 1e6))
    if not a.no_test:
        t = tempfile.mkdtemp(prefix='btdd_pkg_test_')
        with zipfile.ZipFile(zpath) as z:
            z.extractall(t)
        folder = os.path.join(t, 'PondToPavement')
        print('zip contents:')
        ok &= audit(folder)
        if a.rom:
            print('selftest from a fresh folder:')
            ok &= selftest(folder, a.rom)
        shutil.rmtree(t, ignore_errors=True)
    if not a.no_installer:
        ok &= installer(dest, a.out, 'PondToPavement-setup-%s%s' % (date, a.suffix), app_version(), not a.no_test)
    # Write SHA256SUMS.txt for the generated release artifacts
    artifacts = [zpath]
    setup_exe = os.path.join(a.out, 'PondToPavement-setup-%s%s.exe' % (date, a.suffix))
    if not a.no_installer and os.path.isfile(setup_exe):
        artifacts.append(setup_exe)
    sums_path = os.path.join(a.out, 'SHA256SUMS-%s%s.txt' % (date, a.suffix))
    with open(sums_path, 'w', encoding='utf-8') as sf:
        for p in artifacts:
            h = hashlib.sha256()
            with open(p, 'rb') as fp:
                for chunk in iter(lambda: fp.read(1 << 16), b''):
                    h.update(chunk)
            sf.write('%s  %s\n' % (h.hexdigest(), os.path.basename(p)))
    print('checksums:', sums_path)
    print('PACKAGE OK' if ok else 'PACKAGE CHECKS FAILED')
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
