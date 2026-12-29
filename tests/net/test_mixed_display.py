#!/usr/bin/env python3
"""Mixed-display multiplayer regression (Codex Pre-0.4.3 P1):
Two real UDP loopback peers with identical logic mods (`softlockfix`) and DIFFERENT local
display settings (`widescreen` on one peer only) must stay 100% synchronized past Stage 3
frame 3,102+ in BOTH directions (host narrow / guest wide AND host wide / guest narrow).

Usage: python tests/net/test_mixed_display.py PLAYER ROM 2P.fm2
"""
import os
import subprocess
import sys
import tempfile
import time
from pathlib import Path


def run_pair(player, rom, movie, port, host_wide, guest_wide):
    label = f"host={'wide' if host_wide else 'narrow'} vs guest={'wide' if guest_wide else 'narrow'}"
    with tempfile.TemporaryDirectory(prefix="btdd-mixed-display-") as td:
        root = Path(td)
        peers = []

        def start(name, opts):
            d = root / name
            d.mkdir()
            (d / "btdd.cfg").write_text(
                "net_stun = \nscale = 1\nfilter = nearest\nmod_widescreen = off\n",
                encoding="ascii",
            )
            env = dict(
                os.environ,
                SDL_VIDEO_DRIVER="dummy",
                SDL_VIDEODRIVER="dummy",
                SDL_AUDIO_DRIVER="dummy",
                SDL_AUDIODRIVER="dummy",
                SDL_RENDER_DRIVER="software",
                LOCALAPPDATA=str(d),
                APPDATA=str(d),
                BTDD_CONFIG_DIR=str(d),
                BTDD_CACHE_DIR=str(d),
            )
            args = [
                str(player),
                "--no-log",
                "--no-audio",
                "--config-dir",
                str(d),
                "--movie",
                str(movie),
                "--ppu",
                "old",
                "--m15",
                "--dump-ram",
                str(d / "ram.bin"),
                "--mod",
                "softlockfix",
                "--frames",
                "3650",
                *opts,
                str(rom),
            ]
            with open(d / "log", "wb") as f:
                peers.append(subprocess.Popen(args, env=env, cwd=d, stdout=f, stderr=subprocess.STDOUT))

        try:
            h_opts = ["--host-loopback", str(port)] + (["--mod", "widescreen"] if host_wide else [])
            g_opts = ["--join", f"127.0.0.1:{port}"] + (["--mod", "widescreen"] if guest_wide else [])
            start("host", h_opts)
            time.sleep(0.5)
            start("guest", g_opts)
            end = time.monotonic() + 120
            while time.monotonic() < end:
                logs = [(root / n / "log").read_text(errors="replace") for n in ("host", "guest")]
                if any("DESYNC at frame" in s for s in logs) or peers[0].poll() is not None:
                    time.sleep(0.4)
                    break
                if any("Cannot play together:" in s for s in logs):
                    print(f"FAIL ({label}): peer unexpectedly refused display-only difference")
                    return False
                time.sleep(0.2)
        finally:
            for p in peers:
                if p.poll() is None:
                    p.terminate()
                p.wait(timeout=10)

        logs = [(root / n / "log").read_text(errors="replace") for n in ("host", "guest")]
        if any("DESYNC" in s for s in logs):
            for n, s in zip(("host", "guest"), logs):
                for ln in s.splitlines():
                    if ln.startswith(("DESYNC", "mods:", "connected:")):
                        print(f"  {n}: {ln}")
            print(f"FAIL ({label}): DESYNC reported")
            return False

        a = (root / "host" / "ram.bin").read_bytes()
        b = (root / "guest" / "ram.bin").read_bytes()
        total = min(len(a), len(b)) // 2052
        for j in range(total):
            k = j * 2052
            if a[k : k + 2052] != b[k : k + 2052]:
                fr = int.from_bytes(a[k : k + 4], "little")
                diffs = [hex(i) for i in range(2048) if a[k + 4 + i] != b[k + 4 + i]][:8]
                print(f"FAIL ({label}): RAM diverged at record {j + 1} frame {fr} addrs={diffs}")
                return False
        if total < 3450:
            print(f"FAIL ({label}): inconclusive run ({total} < 3450 records)")
            return False
        print(f"ok  : {label} ({total} confirmed frames identical, 0 DESYNC)")
        return True


def main():
    if len(sys.argv) < 4:
        print("Usage: test_mixed_display.py PLAYER ROM 2P.fm2")
        return 2
    player, rom, movie = [Path(x).resolve(strict=True) for x in sys.argv[1:4]]
    ok = run_pair(player, rom, movie, 19876, host_wide=False, guest_wide=True)
    ok = run_pair(player, rom, movie, 19877, host_wide=True, guest_wide=False) and ok
    print("PASS: mixed-display netplay parity (both directions)" if ok else "FAIL: mixed-display netplay parity")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
