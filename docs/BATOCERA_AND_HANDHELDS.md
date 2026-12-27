# Batocera, Steam Deck, Linux & External Launchers Guide

Pond to Pavement (`btdd-port`) is designed to run cleanly across Windows desktops, Linux, Steam Deck / handheld PCs, Batocera / PortMaster setups, and community launchers such as **Quiver Launcher** and **Decomp Buddy**.

---

## Command-Line & Environment Options

Both `btdd_play` (the game executable) and `PondToPavement` (the launcher) support self-contained configuration paths and direct ROM launch:

| Flag / Variable | Effect |
|---|---|
| `--config-dir <dir>` | Store `btdd.cfg`, `btdd.log`, `states/`, and `logs/` inside `<dir>` (created automatically if missing). Takes highest priority and is forwarded from the launcher to `btdd_play`. |
| `BTDD_CONFIG_DIR=<dir>` | Environment variable equivalent of `--config-dir <dir>`. |
| `--rom <path>` or positional `[ROM]` | Path to your legally dumped USA `.nes` cartridge (`.nes` or `.zip`). |
| `BTDD_ROM=<path>` | Fallback ROM path if none is given on the command line or in `btdd.cfg`. |
| `portable.txt` (next to exe) | Drop an empty `portable.txt` (or an existing `btdd.cfg`) next to the executable to keep all settings, logs, and save states inside the app folder. |
| `--fullscreen` | Launch directly into fullscreen (ideal for Batocera, Steam Big Picture, and handhelds). |
| `--mod <id>[=N]` | Override mods from the command line (e.g. `--mod widescreen=1 --mod nolimit=1 --mod softlockfix=1`). |

---

## Batocera / Linux Handhelds (Example Launch Script)

```sh
#!/bin/sh
export BTDD_CONFIG_DIR="/userdata/saves/ports/btdd"
exec /userdata/roms/ports/btdd/btdd_play \
  "/userdata/roms/ports/btdd/Battletoads-Double Dragon (USA).nes" \
  --fullscreen \
  --mod nolimit=1 \
  --mod softlockfix=1
```

### Gamepad-First Controls (Zero Keyboard Needed)
- **Player 1 / Player 2**: First two connected SDL gamepads bind automatically (D-pad / Left Stick = Move, Back = Select, Start = Start).
- **Face Button Layout** (`pad_layout = nes | deck`, configurable in **Controls**):
  - **NES (`nes`, default)**: East = A (Jump), South = B (Attack)
  - **Xbox / Steam Deck (`deck`)**: South = A (Jump), West = B (Attack)
- **In-Game Menu (Every Handheld & Retro Pad)**:
  - **Hold Start (1.5s)** — works on *every* controller (even 2-button pads) and never collides with Batocera's `Select+Start` emulator-exit hotkey! Configurable (`Off / 1.0s / 1.5s / 2.0s` via `pad_hold_start_ms`).
  - **L1 + R1** (when `pad_handheld_shortcuts = 1`), **Guide**, or **Back + Start** also open the in-game menu immediately.
  - Both **D-Pad** and **Left Analog Stick** navigate the entire in-game menu (save/load states, widescreen, shaders, softlock fix, sound test, controls, and **Quit**).
- **Handheld Shoulder Shortcuts** (`pad_handheld_shortcuts = 1`, default ON in local play):
  - **Hold L1**: Rewind gameplay
  - **Hold R1**: Fast-Forward gameplay
  - **L1 + R1**: Open In-Game Menu
- **Launcher Gamepad Navigation**: D-Pad / Left Stick moves focus, South (`A`) confirms, East (`B`) goes Home, West (`X`) or Left on a button/field jumps straight to the left sidebar (which includes every tab plus **QUIT**), `L1`/`R1` switches tabs, **Select + Start** exits the launcher cleanly back to Batocera / Steam Deck Game Mode, and pressing `A` on the Online IP or BT1 join-code field opens a built-in pad-friendly on-screen keypad (no keyboard required).
- **Third-Party Controllers on Batocera**: If a third-party pad (e.g., certain PowerA Xbox-style USB controllers) sends the wrong buttons inside EmulationStation or the launcher, map it once in Batocera first: **Start → Controller & Bluetooth settings → Controller mapping**.
- **16:9 / 16:10 Handheld Displays**: Enable **Native 16:9 Widescreen** (`--mod widescreen=1` or **Hold Start → Display → Widescreen 16:9**) for full-width gameplay on Steam Deck, ROG Ally, Odin, and similar handhelds.

---

## Quiver Launcher, Steam Deck & Decomp Buddy Notes

- **Consistent Release Assets**: Every GitHub Release ships only:
  - `PondToPavement-setup-<date>.exe` (Windows installer, no admin rights required)
  - `PondToPavement-portable-<date>.zip` (Windows portable ZIP)
  - `PondToPavement-linux-x86_64-<date>.tar.gz` (portable Linux x86_64 archive — built on Ubuntu 22.04, requires only `libc.so.6` + `libm.so.6` / `GLIBC_2.34` for Steam Deck, Batocera x86_64, Ubuntu 22.04+, Bazzite, Debian 12+, Fedora, and Arch)
  - `PondToPavement-linux-aarch64-<date>.tar.gz` (native Linux ARM64 handheld archive — built on `ubuntu-22.04-arm` for Batocera ARM64, PortMaster, ROCKNIX, ArkOS, Raspberry Pi 4/5, and ARM Linux handhelds)
  - `SHA256SUMS-<date>.txt` (verified checksums)
- **Vulkan SPIR-V GPU Shaders on Linux**: All 9 shader presets (`sharp`, `crt`, `crt-composite`, `smooth`, `smooth-crt`, `mmpx`, `xbr`, curvature, scanlines, aperture grille) run natively on Vulkan via embedded SPIR-V shaders (with automatic SDL3 2D fallback if Vulkan is unavailable).
- **Zero Runtime Compiler / Zero Third-Party DLLs**: Legacy TinyCC (`libtcc.dll`) is retired from release packages — the M15 C11 engine is compiled directly into `btdd_play` and `PondToPavement`.
- **ROM Policy**: All release archives are verified 100% ROM-free via `tools/release_audit.py`.
