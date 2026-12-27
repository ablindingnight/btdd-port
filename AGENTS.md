# Rules for agents (read first)

- Before starting work, read `docs/ENGINEERING_LESSONS.md` (permanent lessons & non-negotiable guardrails from our independent release audits — do not revert to old methods!) and `docs/GAME_FACTS.md` (verified game facts). Check `..\STATUS.md` if present.

- This repo is the PC port. The decomp at `..\btdd-decomp` is READ-ONLY from here: never edit, commit, or run its
  loop or build from this repo. Its read-only fact tools may be run anytime (`python tools/facts.py`,
  `ramfacts.py`, `tablefacts.py`, `show.py`, `progress.py`, `cdlfrontier.py --dry`-style counts); prefer reading
  files through `git -C ..\btdd-decomp show HEAD:<path>` so the running loop's edits don't race.
- **ROM Policy (ZERO TOLERANCE):** ROM is `..\Gamefiles\Battletoads-Double Dragon (USA).nes`. Never copy it, dump banks into this folder, or commit ANY ROM-derived bytes — including short 6–8 byte tables (cheat sequences, lookup tables, strings) even spelled symbolically as macros (`docs/ROM_POLICY.md`). Always read tables from the user's verified ROM at runtime via `rom_read()`. `private/`, `generated/`, and `assets/` are strictly untracked.
- The pre-commit hook (`tools/pre-commit-hook.sh`, installed in `.git/hooks`) runs `tools/release_audit.py`:
  it checks ROM byte runs, targeted short ROM tables, hex-spelled bytes, ROM strings, `.zip` members, and forbidden dirs. Never bypass it (`--no-verify` is forbidden). Always run `python tools/release_audit.py <folder>` on any staged release folder and compiled binaries too.
- Never hand-edit `generated/`; change `recomp/` and regenerate.
- **M15 Exact-Contract Gate:** Any change to `src/game/`, `src/nes/`, or `tools/m6/` is done ONLY when:
  1. `m15_contracts` passes with 0 failures across all reviewed entries,
  2. `m15_lockstep` passes with **0 RAM, 0 state, and 0 framebuffer mismatches** on both complete TAS movies (`83,576` 1P new-PPU + `59,351` 2P old-PPU), and
  3. `python tools/m6/test_m6_clean.py` passes (if touching `tools/m6/`).
  Never reintroduce static `est_cycles` billing or broad gameplay-window heuristics.
- **Zero-Warning Build Gate:** Build with `-DBTDD_WERROR=ON` (MSVC `/W4 /WX`, Clang/GCC `-Wall -Wextra -Werror`) with **zero** `/w` / `-w` suppression on project targets (including all 8 `src/game/bank*.c` files). Keep C portable (C11, no MSVC-only extensions outside `src/platform`).
- **Local Windows Testing Etiquette:** Always pass `--no-audio` and `SDL_VIDEODRIVER=dummy` / `SDL_AUDIODRIVER=dummy` for automated runs, and invoke binaries via Python `subprocess.run([...])` (never PowerShell `Start-Process -ArgumentList` with spaced ROM paths).
- FCEUX and Mesen may be opened anytime without asking (user, 2026-11-23); close their windows when done.
  The headless core (`btdd_headless`) and `m15_lockstep` are preferred: they match FCEUX RAM on every frame of both TAS movies.
