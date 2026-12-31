#!/usr/bin/env python3
"""check_all: every gate of the port in one command, one PASS/FAIL table at the end.

  python tools/check_all.py [--out DIR] [--jobs N] [--no-build] [--only NAME,NAME] [--skip NAME,NAME] [--list]

Builds with every compiler found (MSVC via Visual Studio's CMake, clang, MSYS2 gcc), then runs the gates in
parallel (--jobs, default 4, to leave cores free): RAM vs FCEUX on both TAS movies (2P old PPU with every
compiler, 1P new PPU), APU vs FCEUX's log, picture vs FCEUX's index dumps, save state and rewind round trips,
the M13 netplay tests (two rollback peers over a lossy simulated link, whole 2P movie; save states online: save +
load, transfer, cancel, timeout; join-code punch on localhost), the M7 mod tests (every other gate runs with mods compiled in but off; the native gate also checks a logic mod
gives the same run natively and interpreted),
the M11 launcher (every screen renders headless, first run ends ready, package audit), CPU/APU unit tests, M5 native lockstep (btdd_gen + zig cc), the M6 harness self-test (needs a passing private
candidate, see below), and release_audit. Exit code 0 only if nothing FAILed (SKIP and WARN do not fail).

Reference data is read from ..\\Gamefiles (never copied); outputs (ROM-derived dumps, generated C, the native
exe) go to --out, default ..\\Gamefiles\\Movies\\check_all. Tool paths can be overridden with the environment
variables VS_CMAKE, CMAKE, CLANG, GCC, ZIG, SH. The M6 self-test uses private/m6/sub_8624.c from this tree or
the file named by M6_CANDIDATE (private decompiles are never in git).
"""
import argparse
import concurrent.futures as cf
import os
import re
import shutil
import subprocess
import sys
import tempfile
import time

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BATTLE = os.path.dirname(REPO)
GAME = os.path.join(BATTLE, 'Gamefiles')
MOV = os.path.join(GAME, 'Movies')
ROM = os.path.join(GAME, 'Battletoads-Double Dragon (USA).nes')
M2P = os.path.join(MOV, 'tasvideos-4323M-2p.fm2')
M1P = os.path.join(MOV, 'tasvideos-2312S-1p.fm2')
REF2P = os.path.join(MOV, 'm1', 'fceux_2p.bin')
REF1P = os.path.join(MOV, 'm1', 'fceux_1p.bin')
APU_REF = os.path.join(MOV, 'musiclog', 'full', 'apu.csv')
SHOTS = {'2p': os.path.join(MOV, 'm2', '2p'), '1p': os.path.join(MOV, 'm2', '1p')}
TESTROMS = os.path.join(BATTLE, 'tools', 'testroms')
EXE = '.exe' if os.name == 'nt' else ''


def first_existing(*paths):
    for p in paths:
        if p and (os.path.isfile(p) or shutil.which(p)):
            return p
    return None


VS_CMAKE = first_existing(os.environ.get('VS_CMAKE'),
                          r'C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions'
                          r'\Microsoft\CMake\CMake\bin\cmake.exe')
CMAKE = first_existing(os.environ.get('CMAKE'), 'cmake', r'C:\Program Files\CMake\bin\cmake.exe', VS_CMAKE)
CLANG = first_existing(os.environ.get('CLANG'), r'C:\Program Files\LLVM\bin\clang.exe', 'clang')
GCC = first_existing(os.environ.get('GCC'), r'C:\msys64\ucrt64\bin\gcc.exe', 'gcc')
ZIG = first_existing(os.environ.get('ZIG'), 'zig')
SH = first_existing(os.environ.get('SH'), 'sh', r'C:\Program Files\Git\bin\sh.exe')

# build folder -> (label, configure args)
BUILDS = [
    ('msvc', 'build', 'Release'),
    ('clang', 'build-clang', ''),
    ('gcc', 'build-gcc', ''),
]


def run(cmd, timeout=3600, env=None, cwd=REPO):
    """-> (returncode, combined output)"""
    try:
        r = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True, timeout=timeout, env=env,
                           errors='replace')
        return r.returncode, r.stdout + r.stderr
    except subprocess.TimeoutExpired:
        return -1, 'timeout after %d s' % timeout
    except OSError as e:
        return -1, str(e)


def exe(build, name):
    label, folder, sub = build
    return os.path.join(REPO, folder, sub, name + EXE)


def ramdiff(ref, ours):
    code, out = run([sys.executable, os.path.join(REPO, 'tools', 'ramdiff.py'), ref, ours])
    line = out.strip().splitlines()[0] if out.strip() else 'no output'
    return ('PASS' if line.startswith('identical') else 'FAIL'), line


# ---------------- builds ----------------

def build_one(build):
    label, folder, sub = build
    env = dict(os.environ)
    if label == 'msvc':
        if os.name != 'nt' or not VS_CMAKE:
            return 'SKIP', 'Visual Studio CMake not found'
        conf = [VS_CMAKE, '-S', REPO, '-B', os.path.join(REPO, folder), '-DBTDD_WERROR=ON']
        bld = [VS_CMAKE, '--build', os.path.join(REPO, folder), '--config', 'Release', '--', '-m:4']
        bld_extra = [VS_CMAKE, '--build', os.path.join(REPO, folder), '--config', 'Release',
                     '--target', 'update_flow_test', '--', '-m:4']
    else:
        cc = CLANG if label == 'clang' else GCC
        if not cc or not CMAKE:
            return 'SKIP', '%s or cmake not found' % label
        env['PATH'] = os.path.dirname(cc) + os.pathsep + env.get('PATH', '')
        conf = [CMAKE, '-S', REPO, '-B', os.path.join(REPO, folder), '-G', 'Ninja',
                '-DCMAKE_C_COMPILER=' + cc.replace('\\', '/'), '-DCMAKE_BUILD_TYPE=Release', '-DBTDD_WERROR=ON']
        bld = [CMAKE, '--build', os.path.join(REPO, folder), '-j4']
        bld_extra = [CMAKE, '--build', os.path.join(REPO, folder), '--target', 'update_flow_test', '-j4']
    code, out = run(conf, env=env)
    if code != 0:
        return 'FAIL', 'configure failed: ' + out.strip().splitlines()[-1][:150]
    code, out = run(bld, env=env)
    if code != 0:
        errs = [l for l in out.splitlines() if 'error' in l.lower()]
        return 'FAIL', (errs[0] if errs else out.strip().splitlines()[-1])[:200]
    if os.path.isfile(exe(build, 'PondToPavement')):
        ec, eo = run(bld_extra, env=env)
        if ec != 0:
            errs = [l for l in eo.splitlines() if 'error' in l.lower()]
            return 'FAIL', 'update_flow_test: ' + (errs[0] if errs else eo.strip().splitlines()[-1])[:180]
        out += '\n' + eo
    warn = sorted({l.strip() for l in out.splitlines()
                   if re.search(r'warning', l, re.I) and '_deps' not in l and 'SDL' not in l
                   and re.search(r'\.(c|h)[(:]', l)})
    if warn:
        return 'WARN', '%d warning(s) in our code, first: %s' % (len(warn), warn[0][-160:])
    return 'PASS', 'all targets, no warnings in our code'


# ---------------- gates ----------------

def gate_ram(build, movie, ref, ppu, out):
    def g():
        dump = os.path.join(out, 'ram_%s_%s.bin' % (build[0], ppu))
        code, o = run([exe(build, 'btdd_headless'), ROM, '--movie', movie, '--ppu', ppu, '--dump-ram', dump,
                       '--dump-every', '1', '--quiet'])
        if code != 0:
            return 'FAIL', 'btdd_headless exit %d: %s' % (code, o.strip()[-150:])
        return ramdiff(ref, dump)
    return g


def gate_apu(build, out):
    def g():
        csv = os.path.join(out, 'apu_2p.csv')
        ram = os.path.join(out, 'ram_2p_apu.bin')
        code, o = run([exe(build, 'btdd_apu_check'), ROM, '--movie', M2P, '--csv', csv, '--dump-ram', ram])
        if code != 0:
            return 'FAIL', 'btdd_apu_check exit %d' % code
        code, o = run([sys.executable, os.path.join(REPO, 'tools', 'apudiff.py'), APU_REF, csv])
        line = o.strip().splitlines()[0] if o.strip() else 'no output'
        st, rline = ramdiff(REF2P, ram)
        ok = line.startswith('identical') and st == 'PASS'
        return ('PASS' if ok else 'FAIL'), 'apudiff ' + line + '; RAM with APU: ' + rline.split(':')[0]
    return g


def gate_shots(build, which, out):
    def g():
        ref = SHOTS[which]
        frames = sorted(int(m.group(1)) for f in os.listdir(ref) for m in [re.match(r'fceux_idx_(\d+)\.bin$', f)] if m)
        d = os.path.join(out, 'shots_' + which)
        os.makedirs(d, exist_ok=True)
        cmd = [exe(build, 'btdd_shot'), ROM, '--movie', M2P if which == '2p' else M1P, '--frames',
               ','.join(map(str, frames)), '--out', d]
        if which == '1p':
            cmd[4:4] = ['--ppu', 'new']
        code, o = run(cmd)
        if code != 0:
            return 'FAIL', 'btdd_shot exit %d' % code
        code, o = run([sys.executable, os.path.join(REPO, 'tools', 'shotdiff.py'), ref, d])
        same = o.count(': identical')
        return ('PASS' if code == 0 and same == len(frames) else 'FAIL'), '%d/%d frames identical' % (same, len(frames))
    return g


def gate_state(build, out):
    def g():
        st = os.path.join(out, 'state_2p_30000.state')
        dump = os.path.join(out, 'ram_2p_state.bin')
        h = exe(build, 'btdd_headless')
        code, o = run([h, ROM, '--movie', M2P, '--frames', '30000', '--save-state', '30000', st, '--quiet'])
        if code != 0:
            return 'FAIL', 'save run exit %d' % code
        code, o = run([h, ROM, '--movie', M2P, '--load-state', st, '--dump-ram', dump, '--dump-every', '1', '--quiet'])
        if code != 0:
            return 'FAIL', 'load run exit %d: %s' % (code, o.strip()[-120:])
        s, line = ramdiff(REF2P, dump)
        return s, 'saved at 30000, loaded, continued: ' + line
    return g


def gate_rewind(build, out):
    def g():
        dump = os.path.join(out, 'ram_2p_rewind.bin')
        code, o = run([exe(build, 'rewind_test'), ROM, M2P, '--at', '30000', '--back', '600', '--dump-ram', dump])
        if code != 0:
            return 'FAIL', (o.strip().splitlines() or ['exit %d' % code])[-1]
        s, line = ramdiff(REF2P, dump)
        return s, '600 frames back exact, audio identical; continued: ' + line
    return g


def gate_unit(build):
    def g():
        res = []
        nt = os.path.join(TESTROMS, 'nestest.nes')
        if os.path.isfile(nt):
            code, o = run([exe(build, 'nestest_check'), nt, os.path.join(TESTROMS, 'nestest.log')])
            ok = code == 0 and '00 00 = official tests passed' in o
            res.append(('nestest', ok))
        for t in ('cpu_call_test', 'apu_synth_test', 'audio_dsp_test', 'pace_test'):
            code, o = run([exe(build, t)])
            res.append((t, code == 0 and 'FAIL' not in o))
        play = exe(build, 'btdd_play')
        if os.path.isfile(play):
            code, o = run([play, '--selftest-host'], env=dict(os.environ, SDL_AUDIODRIVER='dummy'))
            res.append(('play_host', code == 0 and 'FAIL' not in o))
        bad = [n for n, ok in res if not ok]
        return ('FAIL' if bad else 'PASS'), ('failed: ' + ', '.join(bad)) if bad else ', '.join(n for n, _ in res)
    return g


def gate_native(build, out):
    def g():
        if not ZIG or not SH:
            return 'SKIP', 'zig or sh not found'
        gen = os.path.join(out, 'generated')
        os.makedirs(gen, exist_ok=True)
        code, o = run([exe(build, 'btdd_gen'), ROM, os.path.join(REPO, 'meta', 'btdd.meta'), gen])
        if code != 0:
            return 'FAIL', 'btdd_gen exit %d' % code
        env = dict(os.environ, GEN=gen, OUT=out)
        code, o = run([SH, 'recomp/build_native.sh'], env=env)
        if code != 0:
            return 'FAIL', 'build_native failed: ' + o.strip()[-150:]
        code, o = run([SH, 'recomp/lockstep.sh', 'both', out], env=dict(os.environ, EXE='btdd_native'))
        n = len(re.findall(r'^identical:', o, re.M))
        if n != 2:
            return 'FAIL', o.strip()[-200:]
        # M7: a logic mod (lives=7, wrap hook) must give the same run under native dispatch as in the interpreter
        a, b = os.path.join(out, 'mods_interp.bin'), os.path.join(out, 'mods_native.bin')
        for x, path in ((exe(build, 'btdd_headless'), a), (os.path.join(out, 'btdd_native' + EXE), b)):
            code, o = run([x, ROM, '--movie', M2P, '--mod', 'lives=7', '--dump-ram', path, '--dump-every', '1', '--quiet'])
            if code != 0:
                return 'FAIL', 'mod run exit %d: %s' % (code, o.strip()[-120:])
        s, line = ramdiff(a, b)
        return s, '2P and 1P RAM identical; with mod lives=7 native == interpreter: ' + line.split(':')[0]
    return g


def gate_joincode(build):
    """M13: join codes, then two real UDP sockets on 127.0.0.1 with fake public endpoints punch through to each other
    and play 1,500 frames of the 2P movie equal to the solo run."""
    def g():
        code, o = run([exe(build, 'joincode_test'), ROM, M2P])
        lines = o.strip().splitlines()
        if code != 0 or not lines or lines[-1] != 'PASS':
            bad = [x for x in lines if x.startswith('FAIL')]
            return 'FAIL', ((bad or lines or ['no output'])[0])[:200]
        return 'PASS', 'join code round trip; localhost punch past fake public endpoints, 1500 frames == solo run'
    return g


def gate_netpad(build):
    """Real UDP and virtual pads. Test both release-buffered and raw Start."""
    def g():
        play = exe(build, 'btdd_play')
        env = dict(os.environ, SDL_VIDEO_DRIVER='dummy', SDL_AUDIO_DRIVER='dummy',
                   SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy', SDL_RENDER_DRIVER='software')
        with tempfile.TemporaryDirectory(prefix='btdd-netpad-') as root, cf.ThreadPoolExecutor(2) as pool:
            for hold in (1500, 0):
                peers = []
                for side, args in (('host', ['--host-loopback', '7853', '--selftest-netpad']),
                                   ('guest', ['--join', '127.0.0.1:7853', '--selftest-netpad', 'late'])):
                    folder = os.path.join(root, side + str(hold))
                    os.mkdir(folder)
                    with open(os.path.join(folder, 'btdd.cfg'), 'w') as f:
                        f.write('scale = 1\nnet_stun =\npad_hold_start_ms = %d\n' % hold)
                    cmd = [play, '--no-audio', '--no-log', '--config-dir', folder, *args, ROM]
                    peers.append(pool.submit(run, cmd, timeout=40, env=env, cwd=folder))
                    if side == 'host':
                        time.sleep(0.4)
                for side, peer in zip(('host', 'guest'), peers):
                    rc, log = peer.result()
                    mode = 'release at 128' if hold else 'raw at 120-127'
                    if rc or 'FAIL' in log or log.count('ok  : online') != 5 or log.count('Start confirmed: ' + mode) != 2:
                        bad = [line for line in log.splitlines() if 'FAIL' in line or 'expected $' in line]
                        return 'FAIL', '%s hold=%d: %s' % (side, hold, (bad or [log[-160:]])[0])
        return 'PASS', 'startup and late pads, buffered and raw Start, rapid taps, both committed input rings'

    return g


def gate_rejoin(build):
    """M13: a stray sender and a joiner that vanishes must not lock the host: a new joiner (new port) retries with
    the same address and plays 600 frames equal to the solo run (tests/net/rejoin_test.c)."""
    def g():
        code, o = run([exe(build, 'rejoin_test'), ROM, M2P])
        lines = o.strip().splitlines()
        if code != 0 or not lines or lines[-1] != 'PASS':
            bad = [x for x in lines if x.startswith('FAIL')]
            return 'FAIL', ((bad or lines or ['no output'])[0])[:200]
        return 'PASS', 'stray sender, joiner gone without goodbye, retry from a new port: host waits again, 600 frames == solo'
    return g


def gate_netplay(build):
    """M13: two rollback peers over a simulated 100 ms / 20 ms jitter / 5 % loss link play the whole 2P movie; every
    confirmed frame on both peers must equal the solo run."""
    def g():
        code, o = run([exe(build, 'nettest'), ROM, M2P, '--ping', '100', '--jitter', '20', '--loss', '5'])
        lines = o.strip().splitlines()
        if code != 0 or not lines or lines[-1] != 'PASS':
            return 'FAIL', (lines[-1] if lines else 'no output')[:200]
        for delay in (0, 3):
            rc, stall = run([exe(build, 'nettest'), ROM, M2P, '--start-stall', '--frames', '1600',
                             '--delay', str(delay), '--ping', '100', '--jitter', '20', '--loss', '5'])
            if rc or not stall.rstrip().endswith('PASS'):
                return 'FAIL', 'Start stall/resync delay %d: %s' % (delay, stall[-180:])
        rb = re.findall(r'rollbacks (\d+)', o)
        return 'PASS', 'whole 2P movie, 100 ms + 20 ms jitter + 5 %% loss: both peers == solo run (rollbacks %s)' % \
            '/'.join(rb)
    return g


def netsave_play(build, out):
    """Two btdd_play windows on 127.0.0.1 playing the 2P movie (--selftest-netsave): the host saves slot 7, the guest
    loads it, the host loads its offline slot 8 (the guest receives it). Both RAM dumps must be identical."""
    src = exe(build, 'btdd_play')
    d = os.path.join(out, 'netsave')  # its own copy and btdd.cfg: no clash with the netpad gate, user settings untouched
    shutil.rmtree(d, ignore_errors=True)
    os.makedirs(d)
    shutil.copy2(src, d)
    for dll in [f for f in os.listdir(os.path.dirname(src)) if f.lower().endswith('.dll')]:
        shutil.copy2(os.path.join(os.path.dirname(src), dll), d)
    play = os.path.join(d, os.path.basename(src))
    cfg = os.path.join(d, 'btdd.cfg')
    dumps = [os.path.join(d, 'netsave_p%d.bin' % k) for k in (1, 2)]
    with open(cfg, 'w') as f:
        f.write('rom = %s\nvolume = 0.00\nscale = 1\nnet_port = 7854\nnet_stun =\n' % ROM)
    host = subprocess.Popen([play, '--host-loopback', '7854', '--movie', M2P, '--selftest-netsave', '--no-audio',
                             '--dump-ram', dumps[0]], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    time.sleep(2)
    guest = subprocess.Popen([play, '--join', '127.0.0.1:7854', '--movie', M2P, '--selftest-netsave', '--no-audio',
                              '--dump-ram', dumps[1]], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    try:
        oh, _ = host.communicate(timeout=240)
        og, _ = guest.communicate(timeout=60)
    except subprocess.TimeoutExpired:
        host.kill()
        guest.kill()
        return 'FAIL', 'btdd_play pair timed out'
    oks = [l for l in (oh + og).splitlines() if 'online save states' in l]
    if host.returncode or guest.returncode or len(oks) != 2 or any(not l.startswith('ok') for l in oks):
        bad = [l for l in (oh + og).splitlines() if 'FAIL' in l]
        return 'FAIL', 'btdd_play pair: ' + (bad[0] if bad else 'exit %s/%s' % (host.returncode, guest.returncode))[:180]
    a, b = (open(x, 'rb').read() for x in dumps)
    n = min(len(a), len(b))
    rec = 4 + 0x800
    if n < 2300 * rec or a[:n] != b[:n]:
        return 'FAIL', 'btdd_play pair: RAM dumps differ or short (%d / %d frames)' % (len(a) // rec, len(b) // rec)
    return 'PASS', 'btdd_play pair over UDP (save, load, transfer): %d frames, RAM equal' % (n // rec)


def gate_netsave(build, out):
    """M13 save states online (nettest): over 100 ms + 20 ms jitter + 5 % loss, (1) the guest saves slot 1 and later
    loads it, (2) the host loads an offline save the guest lacks (transferred), (3) the host cancels a load, (4) the
    transfer never arrives and the host's load times out. Every confirmed frame on both peers must equal the solo run
    with the same saves/loads applied (none for 3 and 4)."""
    link = ['--ping', '100', '--jitter', '20', '--loss', '5', '--frames', '30000']
    cases = [('save+load', ['--save-at', '12000', '--load-at', '18000']),
             ('transfer', ['--offline-slot', '5000', '--load-at', '15000', '--requester', 'host']),
             ('cancel', ['--offline-slot', '5000', '--cancel-load-at', '15000']),
             ('timeout', ['--offline-slot', '5000', '--load-at', '15000', '--block-chunks'])]

    def g():
        info = []
        for name, args in cases:
            code, o = run([exe(build, 'nettest'), ROM, M2P] + link + args)
            lines = o.strip().splitlines()
            if code != 0 or not lines or lines[-1] != 'PASS':
                bad = [x for x in lines if x.startswith('FAIL')]
                return 'FAIL', '%s: %s' % (name, ((bad or lines or ['no output'])[0])[:180])
            ev = re.findall(r'event \d+: (.*?) slot \d+ at frame (\d+)', o)
            info.append('%s: %s' % (name, ', '.join('%s @%s' % (k, f) for k, f in ev)))
        st, line = netsave_play(build, out)
        if st == 'FAIL':
            return st, line
        return 'PASS', '100 ms + jitter + 5 %% loss, both peers == solo; %s; %s' % ('; '.join(info), line)
    return g


def gate_jukebox(build):
    """M12 sound test: every song through the game's own sound driver (sandboxed machine, the player's ROM) must be
    audible, $00/$05 silent; the unused songs unlock after all game songs were played."""
    def g():
        code, o = run([exe(build, 'jukebox_test'), ROM])
        lines = o.strip().splitlines()
        if code != 0 or not lines or lines[-1] != 'PASS':
            bad = [x for x in lines if x.startswith('FAIL')]
            return 'FAIL', ((bad or lines or ['no output'])[0])[:200]
        sfx = re.search(r'SFX: (\d+ of \d+)', o)
        return 'PASS', '24 song IDs (22 audible, $00/$05 silent), SFX %s audible, unlock rule ok' % (
            sfx.group(1) if sfx else '?')
    return g


def gate_mods(build):
    def g():
        code, o = run([exe(build, 'mods_test'), ROM, M2P, M1P, '--frames', '20000'])
        fails = [l for l in o.splitlines() if l.startswith('FAIL:')]
        if code != 0:
            return 'FAIL', (fails[0] if fails else o.strip()[-150:])[:200]
        return 'PASS', 'lives (after/before/replace hooks), nolimit (RAM unchanged, sprites added) on both movies'
    return g


def gate_m6_repair():
    code, o = run([sys.executable, os.path.join(REPO, 'tools', 'm6', 'test_m6_repair.py')])
    last = o.strip().splitlines()[-1][:200] if o.strip() else 'no output'
    return ('SKIP' if last.startswith('SKIP') else 'PASS' if code == 0 else 'FAIL'), last


def gate_m6_split():
    code, o = run([sys.executable, os.path.join(REPO, 'tools', 'm6', 'test_m6_split.py')])
    last = o.strip().splitlines()[-1][:200] if o.strip() else 'no output'
    return ('SKIP' if last.startswith('SKIP') else 'PASS' if code == 0 else 'FAIL'), last


def gate_m6(out):
    def g():
        cand = os.environ.get('M6_CANDIDATE') or os.path.join(REPO, 'private', 'm6', 'sub_8624.c')
        if not os.path.isfile(cand):
            return 'SKIP', 'no private candidate (set M6_CANDIDATE to a passing sub_8624.c)'
        if not ZIG:
            return 'SKIP', 'zig not found'
        t = os.path.join(REPO, 'tools', 'm6', 'm6_test.py')
        code, o = run([sys.executable, t, '0:8624', cand, '--work', os.path.join(out, 'm6_good')])
        good = code == 0 and 'PASS' in o
        broken = os.path.join(out, 'm6_broken.c')
        src = open(cand, encoding='utf-8').read()
        mutated = src.replace('a ^= v2f;', 'a ^= v2f ^ 1;', 1)
        if mutated == src:  # generic mutation: flip the first hex constant
            mutated = re.sub(r'0x([0-9A-Fa-f]{2})\b', lambda m: '0x%02X' % (int(m.group(1), 16) ^ 1), src, 1)
        open(broken, 'w', encoding='utf-8').write(mutated)
        code2, o2 = run([sys.executable, t, '0:8624', broken, '--work', os.path.join(out, 'm6_broken')])
        caught = code2 == 1 and 'FAIL' in o2
        ok = good and caught
        return ('PASS' if ok else 'FAIL'), ('good candidate passes, mutated one fails' if ok else
                                           'good: %s / mutated: %s' % (o.strip()[-80:], o2.strip()[-80:]))
    return g


def gate_m6_lint():
    code, o = run([sys.executable, os.path.join(REPO, 'tools', 'm6', 'test_m6_lint.py')])
    return ('PASS' if code == 0 else 'FAIL'), (o.strip().splitlines()[-1][:200] if o.strip() else 'no output')


def gate_m6_lift():
    code, o = run([sys.executable, os.path.join(REPO, 'tools', 'm6', 'test_m6_lift.py')])
    return ('PASS' if code == 0 else 'FAIL'), (o.strip().splitlines()[-1][:200] if o.strip() else 'no output')


def gate_m6_clean():
    code, o = run([sys.executable, os.path.join(REPO, 'tools', 'm6', 'test_m6_clean.py')])
    return ('PASS' if code == 0 else 'FAIL'), (o.strip().splitlines()[-1][:200] if o.strip() else 'no output')


LAUNCHER_SCREENS = ['home', 'first-run', 'display', 'graphics', 'audio', 'controls', 'gameplay', 'mods', 'online',
                    'builds', 'logs', 'facts', 'about', 'simple', 'pad-check', 'in-game']


def launcher_rom_cases(d, launcher):
    """Bad ROMs made from the real one in the gate's own folder (ROM-derived: never in the repo); the launcher must
    name each problem. Returns '' or the first mismatch."""
    import zipfile
    rd = os.path.join(d, 'roms')
    os.makedirs(rd, exist_ok=True)
    rom = open(ROM, 'rb').read()
    cases = {'good.nes': (rom, 'ok'), 'noheader.nes': (rom[16:], 'no-header'), 'short.nes': (rom[:-4096], 'incomplete'),
             'extra.nes': (rom + bytes(512), 'extra-data'),
             'changed.nes': (rom[:1000] + bytes([rom[1000] ^ 1]) + rom[1001:], 'other-version'),
             'othergame.nes': (rom[:4] + bytes([8, 8]) + rom[6:], 'other-game'), 'text.nes': (b'hello', 'not-nes'),
             'empty.nes': (b'', 'empty')}
    for name, (data, _) in cases.items():
        open(os.path.join(rd, name), 'wb').write(data)
    with zipfile.ZipFile(os.path.join(rd, 'good.zip'), 'w', zipfile.ZIP_DEFLATED) as z:
        z.writestr('folder/game.nes', rom)
    with zipfile.ZipFile(os.path.join(rd, 'none.zip'), 'w') as z:
        z.writestr('readme.txt', 'no rom here')
    with zipfile.ZipFile(os.path.join(rd, 'two.zip'), 'w') as z:
        z.writestr('a.nes', rom)
        z.writestr('b.nes', rom)
    open(os.path.join(rd, 'broken.zip'), 'wb').write(b'PK broken')
    want = {k: v[1] for k, v in cases.items()}
    want.update({'good.zip': 'ok', 'none.zip': 'zip-empty', 'two.zip': 'zip-many', 'broken.zip': 'zip-bad',
                 'missing.nes': 'open'})
    for name, code in want.items():
        c, o = run([launcher, '--rom-check', os.path.join(rd, name)], timeout=60, cwd=d)
        m = re.search(r'rom-check: ([a-z-]+):', o)
        if c != 0 or not m or m.group(1) != code:
            return '%s: got %s, want %s' % (name, m.group(1) if m else o.strip()[-80:], code)
    # "look for it for me": a nested .nes and a .zip are found, a same-size fake and other files are not
    tree = os.path.join(rd, 'tree')
    for sub in ('a/b/c', 'zips', 'other'):
        os.makedirs(os.path.join(tree, sub), exist_ok=True)
    open(os.path.join(tree, 'a', 'b', 'c', 'mine.nes'), 'wb').write(rom)
    open(os.path.join(tree, 'a', 'fake.nes'), 'wb').write(bytes(len(rom)))
    open(os.path.join(tree, 'other', 'notes.txt'), 'w').write('x')
    with zipfile.ZipFile(os.path.join(tree, 'zips', 'backup.zip'), 'w', zipfile.ZIP_DEFLATED) as z:
        z.writestr('game.nes', rom)
    c, o = run([launcher, '--scan', tree], timeout=120, cwd=d)
    hits = sorted(os.path.basename(l.split(': ', 1)[1].strip()) for l in o.splitlines() if l.startswith('found: '))
    if c != 0 or hits != ['backup.zip', 'mine.nes']:
        return 'scan: found %s, want backup.zip + mine.nes' % hits
    # update check on canned release JSON (never the network): newer / same / older tag, and junk
    ours = open(os.path.join(REPO, 'VERSION'), encoding='utf-8').read().strip()
    for name, body, want in (('newer', '{"url": "x", "tag_name" : "v99.0.0", "name": "n"}', (0, '1')),
                             ('same', '{"tag_name":"v%s"}' % ours, (0, '0')),
                             ('older', '{"tag_name":"0.0.1"}', (0, '0')),
                             ('junk', '{"message": "API rate limit exceeded"}', (1, '0'))):
        f = os.path.join(rd, 'release-%s.json' % name)
        open(f, 'w').write(body)
        c, o = run([launcher, '--update-json', f], timeout=30, cwd=d)
        newer = ''.join(l.split(': ', 1)[1].strip() for l in o.splitlines() if l.startswith('newer: '))
        if (c, newer) != want or 'ours: %s' % ours not in o:
            return 'update check %s: exit %d, newer %r, want %r (launcher version from VERSION?)' % (name, c, newer, want)
    shutil.rmtree(rd, ignore_errors=True)
    return ''


def gate_launcher(build, out):
    """M11: the Pond to Pavement launcher, in its own folder (own btdd.cfg, so the player's settings are never
    touched): every screen renders headless (--ui-shot --demo) to a non-trivial PNG; the first-run checklist
    (--selftest: verify, compile when btdd_jit is there, self-check) ends ready on the 2P ROM; and release_audit finds
    no ROM content in the launcher package (exe + fonts), so no ROM-derived image can be embedded."""
    def g():
        src = exe(build, 'PondToPavement')
        if not os.path.isfile(src):
            return 'SKIP', 'PondToPavement not built (BTDD_SDL off?)'
        d = os.path.join(out, 'launcher')
        shutil.rmtree(d, ignore_errors=True)
        os.makedirs(os.path.join(d, 'shots'))
        bindir = os.path.dirname(src)
        for n in ('PondToPavement', 'btdd_play', 'btdd_headless', 'btdd_jit'):
            if os.path.isfile(exe(build, n)):
                shutil.copy2(exe(build, n), d)
        for dll in [f for f in os.listdir(bindir) if f.lower().endswith('.dll')]:
            shutil.copy2(os.path.join(bindir, dll), d)
        shutil.copytree(os.path.join(REPO, 'res', 'fonts'), os.path.join(d, 'fonts'))
        shutil.copytree(os.path.join(REPO, 'res', 'art'), os.path.join(d, 'art'))
        with open(os.path.join(d, 'btdd.cfg'), 'w') as f:
            f.write('rom = %s' % ROM + chr(10))
        launcher = os.path.join(d, 'PondToPavement' + EXE)
        for sc in LAUNCHER_SCREENS:
            png = os.path.join(d, 'shots', sc + '.png')
            code, o = run([launcher, '--ui-shot', sc, png, '--demo'], timeout=120, cwd=d)
            if code != 0 or not os.path.isfile(png) or os.path.getsize(png) < 20000:
                return 'FAIL', 'screen %s: exit %d, %s' % (sc, code, o.strip()[-120:])
        code, o = run([launcher, '--ui-test'], timeout=120, cwd=d)
        if code != 0 or 'PASS' not in o.splitlines():
            bad = [l for l in o.splitlines() if l.startswith('FAIL')]
            return 'FAIL', 'ui test: ' + ((bad or o.strip().splitlines() or ['no output'])[0])[:150]
        bad_rom = launcher_rom_cases(d, launcher)
        if bad_rom:
            return 'FAIL', 'rom check: ' + bad_rom
        code, o = run([launcher, '--selftest'], timeout=900, cwd=d)
        if code != 0:
            bad = [l for l in o.splitlines() if 'FAIL' in l or 'wait' in l]
            return 'FAIL', 'first run: ' + ((bad or o.strip().splitlines() or ['no output'])[0])[:150]
        steps = [l.split(':', 1)[1].split()[0] for l in o.splitlines() if l.startswith('step ')]
        pkg = os.path.join(d, 'package')
        os.makedirs(pkg)
        shutil.copy2(launcher, pkg)
        shutil.copytree(os.path.join(d, 'fonts'), os.path.join(pkg, 'fonts'))
        code, a = run([sys.executable, os.path.join(REPO, 'tools', 'release_audit.py'), pkg])
        if code != 0 or 'CLEAN' not in a:
            bad = [l for l in a.splitlines() if l.startswith('ROM CONTENT')]
            return 'FAIL', 'launcher package audit: ' + (bad[0] if bad else a.strip())[-150:]
        return 'PASS', '%d screens render; value controls step both ways; 13 ROM cases explained; ROM search finds .nes + .zip; update check (canned JSON); first run ready (%s); package audit clean' % (
            len(LAUNCHER_SCREENS), ' '.join(steps))
    return g


def gate_m15_contracts(build):
    def g():
        p = exe(build, 'm15_contracts')
        if not os.path.isfile(p):
            return 'SKIP', 'm15_contracts not built'
        code, o = run([p, ROM])
        line = (o.strip().splitlines() or ['exit %d' % code])[-1]
        return ('PASS' if code == 0 and '0 failures' in o else 'FAIL'), line[:180]
    return g


def gate_m15_test(build):
    def g():
        p = exe(build, 'm15_test')
        if not os.path.isfile(p):
            return 'SKIP', 'm15_test not built'
        code, o = run([p, ROM, M2P, '--frames', '7400'])
        lines = o.strip().splitlines()
        ok = code == 0 and any(l.strip() == 'm15_test: PASS' for l in lines)
        live = [l for l in lines if l.startswith('M15 live run')]
        return ('PASS' if ok else 'FAIL'), (live[-1] if live else (lines[-1] if lines else 'exit %d' % code))[:180]
    return g


def gate_m15_lockstep(build, movie, ref, ppu):
    def g():
        p = exe(build, 'm15_lockstep')
        if not os.path.isfile(p):
            return 'SKIP', 'm15_lockstep not built'
        code, o = run([p, ROM, movie, ref, ppu])
        line = (o.strip().splitlines() or ['exit %d' % code])[-1]
        return ('PASS' if code == 0 and line.startswith('PASS ') else 'FAIL'), line[:180]
    return g


def gate_simple_exe(build, name, expect_ok='PASS'):
    def g():
        p = exe(build, name)
        if not os.path.isfile(p):
            return 'SKIP', '%s not built' % name
        code, o = run([p])
        lines = o.strip().splitlines()
        ok = code == 0 and 'FAIL' not in o and (not expect_ok or expect_ok in o)
        return ('PASS' if ok else 'FAIL'), (lines[-1] if lines else 'exit %d' % code)[:180]
    return g


def gate_py_test(rel_path, extra_args=None, req_exe=None):
    def g():
        p = os.path.join(REPO, rel_path)
        if not os.path.isfile(p):
            return 'SKIP', '%s not found' % rel_path
        if req_exe and not os.path.isfile(req_exe):
            return 'SKIP', '%s not built' % os.path.basename(req_exe)
        code, o = run([sys.executable, p] + (list(extra_args) if extra_args else []))
        lines = o.strip().splitlines()
        return ('PASS' if code == 0 and 'FAIL' not in o else 'FAIL'), (lines[-1] if lines else 'exit %d' % code)[:180]
    return g


def gate_host_selftest(build):
    def g():
        p = exe(build, 'btdd_play')
        if not os.path.isfile(p):
            return 'SKIP', 'btdd_play not built'
        env = dict(os.environ, SDL_AUDIODRIVER='dummy', SDL_VIDEODRIVER='dummy', SDL_RENDER_DRIVER='software')
        code, o = run([p, '--selftest-host'], env=env)
        lines = o.strip().splitlines()
        ok = code == 0 and 'FAIL' not in o and 'PASS' in o
        return ('PASS' if ok else 'FAIL'), (lines[-1] if lines else 'exit %d' % code)[:180]
    return g


def gate_audit():
    code, o = run([sys.executable, os.path.join(REPO, 'tools', 'release_audit.py')])
    line = [l for l in o.splitlines() if l.startswith('release_audit')]
    line = line[-1] if line else o.strip()[-150:]
    return ('PASS' if code == 0 and 'CLEAN' in line else 'FAIL'), line


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--out', default=os.path.join(MOV, 'check_all'))
    ap.add_argument('--jobs', type=int, default=4)
    ap.add_argument('--no-build', action='store_true')
    ap.add_argument('--only', default='')
    ap.add_argument('--skip', default='')
    ap.add_argument('--list', action='store_true')
    a = ap.parse_args()
    out = os.path.abspath(a.out)
    os.makedirs(out, exist_ok=True)
    t0 = time.time()
    results = []

    def want(name):
        only = [x for x in a.only.split(',') if x]
        skip = [x for x in a.skip.split(',') if x]
        return (not only or any(name.startswith(o) for o in only)) and not any(name.startswith(s) for s in skip)

    built = {}
    for b in BUILDS:
        name = 'build-' + b[0]
        if a.list:
            print(name)
            continue
        if a.no_build or not want(name):
            built[b[0]] = os.path.isfile(exe(b, 'btdd_headless'))
            continue
        print('building with %s ...' % b[0], flush=True)
        s, d = build_one(b)
        results.append((name, s, d))
        built[b[0]] = s in ('PASS', 'WARN')
    if a.list:  # name every gate as if all builds existed
        built = {b[0]: True for b in BUILDS}
    main_build = next((b for b in BUILDS if built.get(b[0])), None)

    gates = []
    if main_build:
        m = main_build
        gates += [('ram-2p-old-' + m[0], gate_ram(m, M2P, REF2P, 'old', out)),
                  ('ram-1p-new-' + m[0], gate_ram(m, M1P, REF1P, 'new', out)),
                  ('apu-2p', gate_apu(m, out)),
                  ('shots-2p', gate_shots(m, '2p', out)),
                  ('shots-1p', gate_shots(m, '1p', out)),
                  ('state-2p', gate_state(m, out)),
                  ('rewind-2p', gate_rewind(m, out)),
                  ('mods-test', gate_mods(m)),
                  ('jukebox', gate_jukebox(m)),
                  ('netplay', gate_netplay(m)),
                  ('netsave', gate_netsave(m, out)),
                  ('rejoin', gate_rejoin(m)),
                  ('netpad', gate_netpad(m)),
                  ('joincode', gate_joincode(m)),
                  ('native-lockstep', gate_native(m, out)),
                  ('m15-contracts', gate_m15_contracts(m)),
                  ('m15-test', gate_m15_test(m)),
                  ('m15-lockstep-1p', gate_m15_lockstep(m, M1P, REF1P, 'new')),
                  ('m15-lockstep-2p', gate_m15_lockstep(m, M2P, REF2P, 'old')),
                  ('hdpack-test', gate_simple_exe(m, 'hdpack_test', 'PASS')),
                  ('audio-dsp-test', gate_simple_exe(m, 'audio_dsp_test', 'PASS')),
                  ('pace-test', gate_simple_exe(m, 'pace_test', 'PASS')),
                  ('host-selftest', gate_host_selftest(m)),
                  ('update-test', gate_simple_exe(m, 'update_test', 'PASS')),
                  ('update-flow', gate_simple_exe(m, 'update_flow_test', 'PASS')),
                  ('discovery-test', gate_simple_exe(m, 'discovery_test', '')),
                  ('recomplauncher', gate_py_test(os.path.join('tests', 'platform', 'test_recomplauncher.py'),
                                                  [exe(m, 'btdd_play'), exe(m, 'PondToPavement'), ROM],
                                                  req_exe=exe(m, 'btdd_play'))),
                  ('online-setup', gate_py_test(os.path.join('tests', 'net', 'test_online_setup.py'),
                                                [exe(m, 'btdd_play'), ROM], req_exe=exe(m, 'btdd_play'))),
                  ('mixed-display', gate_py_test(os.path.join('tests', 'net', 'test_mixed_display.py'),
                                                 [exe(m, 'btdd_play'), ROM, M2P], req_exe=exe(m, 'btdd_play'))),
                  ('launcher', gate_launcher(m, out)),
                  ('m6-selftest', gate_m6(out))]
        if os.name == 'nt':
            gates.append(('win-apply', gate_py_test(os.path.join('tests', 'update', 'test_win_apply.py'))))
        else:
            gates.append(('linux-apply', gate_py_test(os.path.join('tests', 'update', 'test_linux_apply.py'))))
        for b in BUILDS:
            if b is not m and built.get(b[0]):
                gates.append(('ram-2p-old-' + b[0], gate_ram(b, M2P, REF2P, 'old', out)))
        for b in BUILDS:
            if built.get(b[0]):
                gates.append(('unit-' + b[0], gate_unit(b)))
    gates.append(('m6-lint', gate_m6_lint))
    gates.append(('m6-lift', gate_m6_lift))
    gates.append(('m6-clean', gate_m6_clean))
    gates.append(('m6-repair', gate_m6_repair))
    gates.append(('m6-split', gate_m6_split))
    gates.append(('release-audit', gate_audit))
    if a.list:
        for n, _ in gates:
            print(n)
        return 0
    gates = [(n, f) for n, f in gates if want(n)]
    if not main_build:
        results.append(('builds', 'FAIL', 'no build has btdd_headless; nothing to run'))

    print('running %d gates, %d at a time (outputs in %s) ...' % (len(gates), a.jobs, out), flush=True)
    with cf.ThreadPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        futs = {pool.submit(f): n for n, f in gates}
        done = {}
        for fu in cf.as_completed(futs):
            n = futs[fu]
            try:
                done[n] = fu.result()
            except Exception as e:  # a gate crashing is a FAIL, not a crash of the whole run
                done[n] = ('FAIL', 'exception: %s' % e)
            print('  %-20s %s' % (n, done[n][0]), flush=True)
    results += [(n,) + done[n] for n, _ in gates]

    w = max(len(r[0]) for r in results)
    print('\n%-*s  %-6s %s' % (w, 'gate', 'result', 'detail'))
    print('-' * (w + 60))
    for n, s, d in results:
        print('%-*s  %-6s %s' % (w, n, s, d))
    fails = sum(1 for r in results if r[1] == 'FAIL')
    print('-' * (w + 60))
    print('%s: %d gates, %d FAIL, %d WARN, %d SKIP, %.0f s' % ('PASS' if not fails else 'FAIL', len(results), fails,
          sum(1 for r in results if r[1] == 'WARN'), sum(1 for r in results if r[1] == 'SKIP'), time.time() - t0))
    return 1 if fails else 0


if __name__ == '__main__':
    sys.exit(main())
