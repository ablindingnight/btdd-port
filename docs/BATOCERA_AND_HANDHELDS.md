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
| `--mod <id>[=N]` | Override mods from the command line (e.g. `--mod widescreen=1 --mod noflicker=1 --mod softlockfix=1`). |

---

## Batocera / Linux Handhelds (Example Launch Script)

```sh
#!/bin/sh
export BTDD_CONFIG_DIR="/userdata/saves/ports/btdd"
exec /userdata/roms/ports/btdd/btdd_play \
  "/userdata/roms/ports/btdd/Battletoads-Double Dragon (USA).nes" \
  --fullscreen \
  --mod noflicker=1 \
  --mod softlockfix=1
```

### Gamepad-First Controls (Zero Keyboard Needed)
- **Player 1 / Player 2**: First two connected SDL gamepads bind automatically (D-pad / Left Stick = Move, East = A, South = B, Back = Select, Start = Start).
- **In-Game Menu**: Press **Guide** or **Back + Start** to open the in-game settings menu (save/load states, widescreen, shaders, softlock fix, sound test, and **Quit**).
- **16:9 / 16:10 Handheld Displays**: Enable **Native 16:9 Widescreen** (`--mod widescreen=1` or **Esc → Mods**) for full-width gameplay on Steam Deck, ROG Ally, Odin, and similar handhelds.

---

## Quiver Launcher & Decomp Buddy Notes

- **Consistent Release Assets**: Every GitHub Release ships only:
  - `PondToPavement-setup-<date>.exe` (Windows installer, no admin rights required)
  - `PondToPavement-portable-<date>.zip` (Windows portable ZIP)
  - `SHA256SUMS-<date>.txt` (verified checksums)
- **ROM Policy**: All release archives are verified 100% ROM-free via `tools/release_audit.py`.
- **Upcoming `v0.4.0` Roadmap**: Official Linux `x86_64` / `aarch64` SDL3 release archives and retirement of the legacy TinyCC (`libtcc.dll`) runtime compiler once M15 covers the final Bank 0 boot/NMI shell — further improving antivirus / VirusTotal cleanliness for community launchers.
