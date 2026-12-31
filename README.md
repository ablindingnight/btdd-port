# Pond to Pavement (`btdd-port`)

[![CI](https://github.com/ablindingnight/btdd-port/actions/workflows/ci.yml/badge.svg)](https://github.com/ablindingnight/btdd-port/actions/workflows/ci.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)

<a href="https://recomplauncher.com/game/btdd-port"><picture><source media="(prefers-color-scheme: dark)" srcset="https://recomplauncher.com/assets/press/launcher/badge-light.svg"><img alt="Get it on RecompLauncher" src="https://recomplauncher.com/assets/press/launcher/badge-dark.svg" height="48"></picture></a>

A native PC port of ***Battletoads & Double Dragon: The Ultimate Team*** (USA, NES, 1993) — **playable start to finish across all 7 stages** (1-player and 2-player local or online co-op), powered by our standalone **M15 C11 game engine** (`src/game/`) built directly from our companion byte-identical disassembly ([`btdd-decomp`](https://github.com/ablindingnight/btdd-decomp)).

> **ROM Policy:** This repository contains **zero** copyrighted Nintendo, Rare, or Tradewest ROM data. Graphics, music, text, and level tables are read at run time from your own legally backed-up USA `.nes` cartridge (see [`docs/ROM_POLICY.md`](docs/ROM_POLICY.md) and [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md)).

![Pond to Pavement launcher](docs/images/launcher-home.png)

---

## Quick Start (Windows & Linux / Handhelds)

1. **Supply your own ROM** of *Battletoads & Double Dragon* (USA, NES), backed up from a cartridge you own. The launcher verifies the file automatically and tells you in plain English if it's the wrong region or a bad dump.
2. **Download** the latest release from the [Releases](https://github.com/ablindingnight/btdd-port/releases) page:
   - **Windows Installer**: `PondToPavement-setup-<date>.exe` (no admin rights required)
   - **Windows Portable ZIP**: `PondToPavement-portable-<date>.zip` (unzip and run anywhere)
   - **Linux `x86_64` (`GLIBC_2.34`)**: `PondToPavement-linux-x86_64-<ver>.tar.gz` (Steam Deck, Batocera, Bazzite, Ubuntu 22.04+, Debian 12+)
   - **Linux `aarch64` (`GLIBC_2.34`)**: `PondToPavement-linux-aarch64-<ver>.tar.gz` (ARM64 handhelds, Batocera ARM64, PortMaster, ROCKNIX, ArkOS, Raspberry Pi 4 & 5)
3. **Launch `PondToPavement`** (`PondToPavement.exe` on Windows, `./PondToPavement` on Linux — or pass `--rom /path/to/rom.nes`), drag your `.nes` (or `.zip`) onto the window, pick it with the file picker, or use the opt-in **"Look for it for me"** scanner.
4. Let first-run verification finish (under a second), then hit **PLAY!**

<details>
<summary><strong>Windows says "Windows protected your PC"?</strong></summary>

Our downloads aren't code-signed yet, so Windows SmartScreen warns on first launch. Click **More info** → **Run anyway**. Everything published in Releases is built directly from this repository and verified ROM-free by [`tools/release_audit.py`](tools/release_audit.py).

</details>

![First run: building the game from your ROM](docs/images/launcher-first-run.png)

---

## Highlights & Features

- **Cycle-Exact M15 Native C11 Engine (`src/game/`)**: Active by default (`m15-exact4`) with **0 RAM, 0 machine-state, 0 PPU-framebuffer, and 0 cycle-stamped APU/DAC write mismatches** across both complete TAS runs (**83,576** 1P frames / `98.34%` native cycles / `2.70M` APU writes + **59,351** 2P frames / `75.75%` native cycles / `985k` APU writes, backed by `m15_contracts` [443,605 direct input checks across all `1,312/1,312` routines] and `m15_lockstep`). **1,312 / 1,312** ROM routines (**100.00%**) plus the self-modifying `$0782` RAM CHR streamer, **10,133** exact yield continuations (`max_step_cyc <= 16`), and exact split `$FFCB`/`$FFDF` trampolines run natively in C (pass `--no-m15` to force pure interpreter).
- **Pure-Visual 16:9 Widescreen (`F10`, opt-in) + Experimental Playable Widescreen (`wideplay`)**: Balanced centered `424×240` edge-clamped viewport with seamless margin sprites (including Stage 6 `spec == 0x1E` behind-pillar priority), Stage 2 true 16:9 dynamic corridor/tunnel reconstruction, entity shadows, exact `spr_mask` seam repair, and outer-edge HUD — zero RAM mutations in visual mode. Turning 16:9 off also disables playable width; older configs require one fresh opt-in in the UI (`mod_wideplay = explicit`). Optional `wideplay` (offline-only) extends horizontal walk bounds in Stages 1, 5 (+3 sub-areas), 6, and 7.
- **Mesen-HD-Compatible Custom Sprite Packs**: Drop any `1x–4x` CHR-RAM pack folder (`hires.txt` + PNG sheets) into `hdpacks/` and toggle it live in **Graphics → Sprite pack**, or generate starter sheets with `btdd_shot --dump-hdpack`.
- **Modern Display, High-Refresh Pacing & CRT Shaders (Direct3D 12 + Vulkan SPIR-V)**: Sharp pixels, CRT, CRT + Composite NTSC, MMPX, and xBR presets with curvature, scanlines, aperture grille mask, aspect ratio (`8:7`, `4:3`, square, stretch), and overscan crop — running natively on both Windows (D3D12) and Linux / Steam Deck / Batocera (Vulkan SPIR-V), with automatic SDL3 2D fallback on older GPUs. Includes **High-Refresh-Rate Display Pacing** (`Auto`, `60 Hz`, `Match display`, `Unlocked (VRR)`) and optional **Smooth motion** temporal blending for 90 Hz OLED Steam Deck and 120/144 Hz desktop displays while keeping core NES physics locked at authentic 60.0988 Hz.
- **Sprite Enhancements & Optional Bug Fixes**: **No sprite flicker (`F8`)** (removes the NES 8-sprites-per-line limit), **Lag sprite fix** (hides torn sprites on late game frames), and **Off-screen enemy softlock fix** (opt-in `Gameplay → Bug Fixes` toggle that prevents the original 1993 cartridge's Stage 1 off-screen runaway enemy wave softlock).
- **Audio Authenticity, Optional Host DSP & Quality of Life**: 10 save state slots (`F6`/`F7` + `0–9`), up to 10 minutes of instant **Rewind** (`Backspace`), **Fast-Forward** (`Tab`), selectable **Audio tone** (`Authentic NES`, `Warm TV`, `Crisp`), optional host-only **Band-limited Audio DSP** (`14.5 kHz` Butterworth LP + DC blocker + soft-knee limiter + click-free `1.33 ms` recovery fades & gentle online rate correction, strictly outside deterministic emulation), auto-pause on minimize, built-in **Sound Test** (using the game's own Bank 3 driver), the game's original cheat codes as clean switches, a **"Did You Know?"** launcher screen featuring verified 1993 Rare discoveries straight from our disassembly, and portable `--config-dir` / `BTDD_CONFIG_DIR` / `BTDD_ROM` support for Batocera, Steam Deck & handhelds.
- **Online 2-Player Rollback Netplay**: Peer-to-peer rollback netcode with one-click join codes (UPnP + STUN hole-punching, no manual port forwarding needed) and synchronized online save states.

> Full player guides: [`docs/HOW_TO_PLAY.txt`](docs/HOW_TO_PLAY.txt) · [`docs/PLAY_ONLINE.md`](docs/PLAY_ONLINE.md) · [`docs/BATOCERA_AND_HANDHELDS.md`](docs/BATOCERA_AND_HANDHELDS.md)

---

## Controls & Hotkeys

Gamepads work automatically for Player 1 and Player 2 (press **Guide** or **Back + Start** to open the in-game menu). Every key can be rebound in the launcher or via **`Esc` → Controls**.

### Default Keyboard Controls

| Action | Player 1 | Player 2 |
|---|---|---|
| **Move** | Arrow Keys | `W` / `A` / `S` / `D` |
| **A (Jump)** | `X` | `H` |
| **B (Attack)** | `Z` | `G` |
| **Start** | `Enter` | `Y` |
| **Select** | `Right Shift` | `T` |

### In-Game Hotkeys

| Key | Action |
|---|---|
| `Esc` | Open / close the in-game settings menu *(Quit is inside)* |
| `P` | Pause / resume |
| `F11` / `Alt+Enter` | Toggle fullscreen |
| `F2` | Cycle aspect ratio (`8:7`, `4:3`, square, stretch) |
| `F3` | Cycle GPU shader preset *(or SDL filter)* |
| `F4` | Toggle scanlines *(SDL renderer)* |
| `F5` | Rebind all keys interactively |
| `F6` / `F7` | Save / load state (`0–9` or `Shift+F6`/`F7` picks slot) |
| `Backspace` *(hold)* | Rewind gameplay |
| `Tab` *(hold)* | Fast-forward |
| `F8` | Toggle **No sprite flicker** |
| `F9` | Toggle **Starting lives** mod |
| `F10` | Toggle **Native 16:9 Widescreen** |
| `F12` | Save a PNG screenshot |
| `F1` / `Ctrl+F1` | Soft reset / power cycle |

### Settings & Logs

- **Settings file**: `%APPDATA%\btdd\btdd.cfg` *(created on first run; also read next to the `.exe` in portable mode)*
- **Session log**: `%APPDATA%\btdd\btdd.log` *(written automatically with startup config, active mods, M15 stats, and audio/frame diagnostics; pass `--no-log` to disable)*

---

## Screenshots

| Graphics | Online Play |
| :---: | :---: |
| ![Graphics settings](docs/images/launcher-graphics.png) | ![Online play](docs/images/launcher-online.png) |
| **Controls** | **Gameplay, Save States & Cheats** |
| ![Controls settings](docs/images/launcher-controls.png) | ![Gameplay settings](docs/images/launcher-gameplay.png) |
| **Controller Check** | **In-Game Menu** |
| ![Controller check](docs/images/launcher-pad-check.png) | ![In-game menu](docs/images/launcher-in-game.png) |

*Screenshots show only our original launcher and menus; no copyrighted game imagery is stored in this repository.*

---

## Engine & Decomp Status

| Metric | Current Status |
|---|---|
| **Companion Disassembly ([`btdd-decomp`](https://github.com/ablindingnight/btdd-decomp))** | **100.00% COMPLETE (`10/10` strict audit gates PASS)** (`262,144 / 262,144` PRG bytes, `0` `.incbin`, `2,425` named labels with `0` generic placeholders, `462/462` strict 1:1 RAM symbols, `9/9` symbolic jump tables, full `DATA_FORMATS.md`, byte-identical `MATCH`) |
| **M15 Native C11 Engine (`src/game/`)** | **1,312 / 1,312** exact native ROM routines (**100.00%**) + native `$0782` RAM CHR streamer + **10,133** exact continuations (`max_step_cyc <= 16`) + exact split `$FFCB`/`$FFDF` (`m15-exact4`, zero-copy `btdd_views.h`, ROM-free `btdd_formats.h`); **98.34%** 1P & **75.75%** 2P native CPU cycles with **0** RAM, machine-state, framebuffer, or cycle-stamped APU/DAC write diffs across full 1P & 2P TAS runs |
| **Cross-Platform CI & Releases** | **9-job CI** — Windows (MSVC `/W4 /WX` + Clang `-Werror`), Linux (GCC + Clang + Clang ASan/UBSan), macOS (Clang), ROM-policy guard, and native SDL3 Linux `x86_64` & `aarch64` (`GLIBC_2.34`) release packages |
| **TAS & Hardware Verification** | **`m15_lockstep` PASS** on 100% of 1P (`83,576`f, `2,703,836` APU writes) & 2P (`59,351`f, `984,854` APU writes) against FCEUX + interpreter (**0 RAM/state/FB/APU diffs**), **`m15_contracts` 443,605/443,605 PASS** (`1,312/1,312` entries), `mods_test` **56/56 PASS**, `hdpack_test` **27/27 PASS**, `audio_dsp_test` **10/10 PASS**, `pace_test` **7/7 PASS**, `btdd_play --selftest-host` **17/17 PASS**, `update_test` **31/31 PASS**, `update_flow_test` **PASS**, `test_recomplauncher` **21/21 PASS**, `test_linux_apply` **24/24 PASS** (`x86_64` + `aarch64`), `test_win_apply` **15/15 PASS**, `PondToPavement --ui-test` **45/45 PASS**, and live Batocera Linux (`x86_64`) Vulkan CRT/MMPX/16:9 verification (**59.8 FPS, 0 lag, 0 audio drops**) |

---

## For Developers

### Workspace Layout (Sibling Folders, Outside Git)

- `btdd-decomp\` — Byte-identical `ca65` disassembly (labels, code/data split, RAM names): the port's source of truth.
- `Gamefiles\` — Your local ROMs, Mesen 2, save states, CDL logs, and TAS movies *(never committed)*.
- `tools\` — Local reference tools (`cc65`, FCEUX, Ghidra, test ROMs).

Start with [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md) and [`docs/ROADMAP.md`](docs/ROADMAP.md). Contributors and AI agents: read [`AGENTS.md`](AGENTS.md).

### Building from Source

All C11 code builds with **zero warnings** under MSVC (`/W4 /WX`), Clang, and GCC (`-Wall -Wextra -Werror`). SDL3 is fetched automatically by CMake (`-DBTDD_SDL=OFF` builds the headless/core targets without downloading SDL3).

**MSVC (Visual Studio):**
```powershell
cmake -S . -B build
cmake --build build --config Release
```

**Clang / GCC (Ninja):**
```powershell
cmake -S . -B build-clang -G Ninja -DCMAKE_C_COMPILER=clang -DCMAKE_BUILD_TYPE=Release
cmake --build build-clang

cmake -S . -B build-gcc -G Ninja -DCMAKE_C_COMPILER=gcc -DCMAKE_BUILD_TYPE=Release
cmake --build build-gcc
```

**Launch directly from CLI:**
```powershell
.\build\Release\PondToPavement.exe
.\build\Release\btdd_play.exe "..\Gamefiles\Battletoads-Double Dragon (USA).nes"
```

**Run all local build & verification gates:**
```powershell
python tools/check_all.py            # full suite (--list, --only, --skip, --no-build)
```

<details>
<summary><strong>Toolchain versions & Windows install commands</strong></summary>

| Tool | Tested Version | Notes |
|---|---|---|
| **MSVC (`cl`)** | 19.51+ | Visual Studio Community (C++ workload + bundled CMake) |
| **LLVM / Clang** | 23.1+ | `winget install --id LLVM.LLVM -e` |
| **GCC (MSYS2 UCRT64)** | 16.2+ | `winget install --id MSYS2.MSYS2 -e` → `pacman -S mingw-w64-ucrt-x86_64-gcc` |
| **CMake / Ninja** | 4.3+ / 1.13+ | `winget install --id Kitware.CMake -e` · `winget install --id Ninja-build.Ninja -e` |
| **SDL3** | `release-3.4.20` | Fetched automatically via CMake `FetchContent` |

</details>

<details>
<summary><strong>Reference interpreter, TAS parity & CI details</strong></summary>

- **CI (`.github/workflows/ci.yml`)**: Runs 9 ROM-free jobs (Windows MSVC + Clang, Linux GCC + Clang + Clang ASan/UBSan, Linux SDL3 `x86_64` + `aarch64` packaging, macOS Clang, and tracked-file ROM-policy guard) executing `m15_test`, `hdpack_test`, `apu_synth_test`, `audio_dsp_test`, `pace_test`, `cpu_call_test`, `update_test`, `update_flow_test`, `discovery_test`, `test_win_apply.py`, `test_linux_apply.py`, `btdd_play --selftest-host`, and `PondToPavement --ui-test`.
- **Local ROM Audit**: [`tools/release_audit.py`](tools/release_audit.py) runs automatically on every `git commit` (pre-commit hook) and inside [`tools/package.py`](tools/package.py).
- **Reference TAS & CPU Checks**:
  ```powershell
  .\build\Release\btdd_headless.exe "..\Gamefiles\Battletoads-Double Dragon (USA).nes" --movie ..\Gamefiles\Movies\tasvideos-4323M-2p.fm2 --dump-ram ..\Gamefiles\Movies\m1\interp_2p.bin --dump-every 1
  python tools\ramdiff.py ..\Gamefiles\Movies\m1\fceux_2p.bin ..\Gamefiles\Movies\m1\interp_2p.bin --names ..\btdd-decomp\src\ram.inc
  .\build\Release\nestest_check.exe ..\tools\testroms\nestest.nes ..\tools\testroms\nestest.log
  ```
  Add `--ppu new` for the 1P TAS (FCEUX new-PPU timing). Details: [`docs/M1_INTERPRETER.md`](docs/M1_INTERPRETER.md).

</details>

### Repository Map

```text
btdd-port/
  src/
    game/         M15 standalone native C11 game engine (bank0.c–bank7.c, runtime, dispatch)
    nes/          NES hardware layer (PPU old/new, APU, AxROM mapper, save states)
    runtime/      6502 fallback/reference CPU interpreter & FM2 movie reader
    rom/          ROM loader, SHA-1 verification, bank access
    platform/     SDL3/D3D12 video, shaders, audio, input, widescreen, HD packs, in-game menu, sound test
    launcher/     Pond to Pavement GUI launcher, first-run wizard, controller check
    mods/         Picture & gameplay mods (widescreen, no flicker, lag fix, lives, cheats)
    net/          M13 rollback netplay & join-code codec
    cov/          Coverage & snapshot analysis helpers (dev tools)
  meta/           ROM-free symbol & routine metadata synced from btdd-decomp
  tests/          Unit & verification suites (m15, mods, hdpack, apu, cpu, net, state, jukebox)
  tools/          Packaging, release audit, M15 exporter/blockers, check_all, shot/HD-pack dumper
  docs/           Architecture, ROM policy, hardware notes, player & netplay guides
```

---

## Legal

Our code, launcher artwork, and documentation are licensed under the **MIT License** ([`LICENSE`](LICENSE)); third-party libraries and notices are listed in [`third_party/README.md`](third_party/README.md). This license covers this repository only and grants no rights to *Battletoads & Double Dragon* or any related game, ROM, name, or trademark, which remain the property of their respective owners. Players must supply their own legally obtained ROM.
