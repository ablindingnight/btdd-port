"""Silent, loopback-only setup regression. Usage: test_online_setup.py PLAYER ROM"""
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import time


def check(condition, message):
    if not condition:
        raise RuntimeError(message)


def run(player, rom, root):
    env = dict(os.environ, SDL_VIDEO_DRIVER="dummy", SDL_VIDEODRIVER="dummy",
               SDL_AUDIO_DRIVER="dummy", SDL_AUDIODRIVER="dummy", SDL_RENDER_DRIVER="software")
    sessions = []

    def start(name, *args, raw=False, ppu=None):
        d = root / name
        d.mkdir()
        ppu_line = f"ppu = {ppu}\n" if ppu else ""
        (d / "btdd.cfg").write_text("net_stun = \nscale = 1\nfilter = nearest\n"
                                    f"{ppu_line}"
                                    f"pad_hold_start_ms = {0 if raw else 1500}\n", encoding="ascii")
        with (d / "log").open("wb") as log:
            proc = subprocess.Popen([player, "--no-audio", "--no-log", "--config-dir", str(d),
                                     *args, "--selftest-netpad", rom], cwd=d, env=env,
                                    stdout=log, stderr=subprocess.STDOUT)
        sessions.append(proc)
        return proc, d

    def wait_for(test, seconds, label):
        end = time.monotonic() + seconds
        while time.monotonic() < end:
            if test():
                return
            time.sleep(.05)
        raise RuntimeError(label)

    def finish(pair):
        for proc, d in pair:
            check(proc.wait(timeout=30) == 0, f"{d.name} exited with {proc.returncode}")
            log = (d / "log").read_text(errors="replace")
            check("netpad P1 Start confirmed" in log and "netpad P2 Start confirmed" in log,
                  f"{d.name} missing confirmed inputs")
            check(not (d / "netplay/joincode.txt").exists(), f"{d.name} code survived exit")

    def code(host):
        path = host[1] / "netplay/joincode.txt"
        wait_for(path.exists, 15, "host code missing from its own settings folder")
        return path.read_text(encoding="ascii").strip()

    def log_has(guest, message):
        return message in (guest[1] / "log").read_text(errors="replace")

    try:
        # Two sibling Windows overrides used to collide in the parent.
        a = start("host A", "--host-loopback", "19841")
        b = start("host B", "--host-loopback", "19842", raw=True)
        ca, cb = code(a), code(b)
        check(ca.startswith("BT1-") and cb.startswith("BT1-") and ca != cb, "incorrect host codes")
        check(not (root / "netplay/joincode.txt").exists(), "shared parent code")
        wrapped = ca[:15] + " \r\n" + ca[16:]
        ga = start("guest A", "--net-loopback", "--join-code", wrapped)
        gb = start("guest B", "--net-loopback", "--join-code", cb, raw=True)
        finish([a, b, ga, gb])
        print("PASS sibling profiles, wrapped code, buffered/raw Start, code cleanup", flush=True)

        # Start both guests first. Keep STUN off and reuse the same loopback host port.
        direct = start("address", "--join", "localhost:19843")
        coded = start("code", "--net-loopback", "--join-code", ca)
        wait_for(lambda: log_has(direct, "No answer from localhost:19843"), 35, "missing address hint")
        wait_for(lambda: log_has(coded, "Send your code below"), 10, "missing reciprocal code hint")
        check(not log_has(direct, "code below"), "direct join incorrectly asked for a code")
        dh = start("direct host", "--host-loopback", "19843")
        ch = start("code host", "--host-loopback", "19841")
        finish([direct, coded, dh, ch])
        print("PASS direct and code help at 20 s, both late hosts connected", flush=True)

        # Codex Round-6 P2 / Carbon P1: both direct and join-code guests must receive prompt PPU mismatch refusal.
        mh_dir = start("mismatch direct host", "--host-loopback", "19844", ppu="old")
        mh_cod = start("mismatch code host", "--host-loopback", "19845", ppu="old")
        mc = code(mh_cod)
        mg_dir = start("mismatch direct guest", "--join", "127.0.0.1:19844", ppu="new")
        mg_cod = start("mismatch code guest", "--net-loopback", "--join-code", mc, ppu="new")
        want_msg = "Cannot play together: different PPU setting"
        wait_for(lambda: log_has(mg_dir, want_msg), 12, "direct guest missed PPU mismatch refusal")
        wait_for(lambda: log_has(mg_cod, want_msg), 12, "code guest missed PPU mismatch refusal")
        check(not log_has(mg_cod, "Send your code below"), "code guest showed timeout advice after PPU refusal")
        for proc, _ in (mh_dir, mh_cod, mg_dir, mg_cod):
            if proc.poll() is None:
                proc.terminate()
                proc.wait(timeout=10)
        print("PASS direct and join-code PPU mismatch refusal", flush=True)
    finally:
        for proc in sessions:
            if proc.poll() is None:
                proc.terminate()
                proc.wait(timeout=10)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(prefix="online setup ") as tmp:
        run(Path(sys.argv[1]).resolve(), Path(sys.argv[2]).resolve(), Path(tmp))
