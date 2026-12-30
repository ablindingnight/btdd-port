# Engineering Lessons & Non-Negotiable Guardrails (`btdd-port`)

This document captures concrete failure modes uncovered during independent adversarial release audits (starting with `v0.4.1`) and our own follow-up sweeps. Every rule here exists because an earlier shortcut actually failed in production or testing. **Do not revert to the old patterns.**

---

## 1. ROM Policy & Provenance (Zero-Tolerance Gate)

- **Never embed even short (6–8 byte) ROM tables in source or binaries** — not even symbolically spelled as button macros (`PAD_B, PAD_A, ...`) that evaluate to a ROM table. Always read game tables from the verified user ROM at runtime via `rom_read(n->rom, bank, addr)` (keep only bank, CPU address, and length in code).
- **Audit compiled binaries AND compressed release archives**, not just tracked text files. `tools/release_audit.py` now checks `SHORT_ROM_TABLES` dynamically from the local ROM and recurses into `.zip` members. Never embed expected ROM bytes inside tests, fixtures, or reports.

## 2. Cycle-Exact Native Execution (`M15`)

- **Never bill static `est_cycles` sums as elapsed CPU time or admission bounds.** Static sums count untaken branches, miss page crossings, and cause subtle timing drift (e.g. `+58` cycles on 2P frame 9 shifting RNG `$002C` before any visible RAM error).
- **Admit native C routines ONLY through reviewed exact contracts (`src/game/m15_exact.c`)**:
  - Compute exact branch, carry, rollover, and indexed page-cross cycle & instruction counts **before** the C lift mutates RAM.
  - Preserve every observable 6502 exit contract: `A/X/Y`, `N/Z/C/V` flags (even flags unused by translated C callers can be read by the interpreter after return!), `cpu->instructions`, `cpu->last_op = 0x60`, RTS bus reads, and `nes_can_batch_ticks()`.
  - Never re-enable broad gameplay-window heuristics without exact timing + resumable interrupt/PPU boundaries.
- **Required gates for every `src/game/` change:**
  1. `m15_contracts` (direct per-entry randomized + edge-case comparison vs 6502 interpreter — `0` failures).
  2. `m15_lockstep` on **both** complete TAS movies (`83,576` 1P new-PPU + `59,351` 2P old-PPU) checking every RAM byte against FCEUX AND full normalized machine state + PPU framebuffer byte-for-byte against the interpreter (`0` diffs).
  3. Never treat "0 traps" or "sprites on screen" as proof of gameplay fidelity.

## 3. Updater, HTTP, Archives & Atomic File I/O

- **Never probe directory writability by opening/deleting a fixed filename** (like `.btdd_upgrade_test`). Always create a unique file exclusively (`CREATE_NEW` / `O_CREAT | O_EXCL`) and delete only the exact file you created.
- **Always write user state files atomically** (`config.c`, `state.c`, `app.c` `ini_write`): write to `<path>.tmp`, check `ferror()` + `fclose() == 0` WITHOUT short-circuiting `fclose(f)` on write error (always close `f` before `remove(tmp)` so the handle isn't leaked and Windows can delete `.tmp`), then `MoveFileExA(..., MOVEFILE_REPLACE_EXISTING)` / `rename()`.
- **Never use automatic HTTP redirects when enforcing a host allowlist** (`WINHTTP_OPTION_REDIRECT_POLICY_ALWAYS` allows HTTPS→HTTP downgrade and off-allowlist hosts). Disable auto-redirects (`REDIRECT_POLICY_NEVER`), enforce HTTPS-only + `http_url_allowed()` on every hop (max 5 hops, reject scheme-relative `//`), and fail closed on short reads (`Content-Length` mismatch) or buffer truncation.
- **Never parse JSON with substring scans (`strstr`)** — nested objects (`uploader.name`) break field-order assumptions and truncated payloads appear valid. Always use depth-aware direct-child parsing and validate balanced root/array closure.
- **Harden every archive and asset path (`unzip.c`, `hdpack.c`)**:
  - Reject leading `/`/`\`, drive colons `:`, `..`, `.`, empty segments `//`, control chars `< 0x20`, and Windows trailing dots/spaces.
  - Enforce both per-entry AND total expanded archive byte caps (`128 MiB`), overflow-safe offset math, CRC-32 verification, and `fclose() == 0` checks.
- **Updater apply scripts & concurrency:**
  - Keep Play and Apply mutually exclusive across **every** upgrade phase (`update_is_upgrading()` covers `mode == 1` even during `UPD_CHECKING` cached-tag fetches!).
  - Always handle `SDL_CreateThread() == NULL` by transitioning to a retryable error state AND ensuring `update_finished()` returns `1` when `u->done` is set even if `u->th == NULL`.
  - **Never use `cmd.exe` / `robocopy` batch scripts or delete existing executables before backing them up**: BOTH Linux ([`update_linux.c`](../src/launcher/update_linux.c)) and Windows portable ([`update_win.c`](../src/launcher/update_win.c)) run native post-shutdown transactional apply with mandatory backup creation before the first write, reverse-order rollback across every replaced & newly created file/dir, 2-second early-crash verification, explicit `apply_failed.log` diagnostics (never deleted on startup cleanup), and nonzero exit on any fault (`test_linux_apply.py` 9/9 + `test_win_apply.py` 14/14 in CI).
  - **Always verify directory-enumeration and stream loops terminated cleanly before closing handles:** In `update_win.c`, capture `GetLastError()` immediately after `FindNextFileW` returns `FALSE` and before `FindClose(h)`, failing unless `err == ERROR_NO_MORE_FILES` (and on POSIX, zero `errno` before `readdir()` and check `errno == 0` on `NULL`). Never mistake a mid-scan I/O error for end-of-directory and commit a partial plan.
  - Abort on PID-wait timeout; avoid GNU-only flags like `cp --remove-destination` on BusyBox/handheld Linux.

## 4. Netplay Compatibility, Determinism & Real-World Testing

- **Never format compatibility handshakes into truncating string buffers.** Hash the canonical sorted list of **all** enabled `MOD_LOGIC` `id=value` pairs + full 40-char ROM SHA-1 via streaming SHA-256 (`src/rom/sha256.h`), and tag the exact CPU dispatch revision (`m15-exact1-<count>` vs `interp`). Also size `NetSession.message` (`256` B) so incompatibility refusals aren't silently truncated.
- **Keep experimental/local gameplay mods (`wideplay`) offline-only** — disable them explicitly before `net_summary()` and `attach_engine_hooks()` in `net_start()`.
- **Keep cross-platform state layouts bit-identical:** Never put `long` or host-pointer fields inside serialized simulation structs (`Nes`, `Cpu`, `Ppu`, `Apu`); use fixed-width `uint8_t`/`uint16_t`/`uint32_t`/`int32_t` so Windows `x86_64`, Linux `x86_64`, and Linux `aarch64` produce the exact same `nes_state_fingerprint()` (`86439f3c`, `16,552` bytes) for both save states and online resyncs.
- **Loopback + synthetic loss tests validate the rollback engine, NOT real-world connectivity:** Before calling online play release-ready, exercise all three tiers:
  1. **Automated engine & discovery gates:** `discovery_test` (off-loop DNS/STUN/UPnP deadlines, 50-min lease renewal, error-725-only permanent fallback, late-map cleanup — runs in Windows & Linux CI), `tests/net/test_online_setup.py` (cross-separator sibling profiles, atomic `joincode.txt`, wrapped code paste, mode-specific 20s direct vs code guidance), `nettest` (simulated loss/jitter/duplication + `--start-stall` 12/12), `rejoin_test`, and paced full-movie `joincode_test --reference` (respecting the 200 pkt/s production limiter across all 83,576 1P + 59,351 2P frames).
  2. **Home LAN / Cross-Platform self-test (no outside network required):** Fresh-install host/join between Windows PC and a second machine (e.g., NucBox Batocera `linux-x86_64`) via direct LAN `IP:7845` AND join code, `Test my connection` (read-only UPnP + STUN probe), physical controllers on both sides, online `F6`/`F7` save-state transfer & sync, intentional pause/resync, and brief Wi-Fi/cable drop recovery.
  3. **Off-loop discovery & path contracts (`discovery.c`, `play_main.c`, `screens.c`):** Keep all socket I/O on the main thread while offloading blocking DNS and UPnP calls to bounded SDL workers with deadlines and cancellation on Leave; always locate the later of `\` or `/` when deriving sibling profile paths; never show reciprocal-code prompts to direct-address guests.

## 5. Controller, Handheld & Focus UX

- **Never trap a controller-only user inside keyboard capture or text edit.** Every capture/edit mode (launcher & in-game) must give `EAST`, `GUIDE`, and `START` first refusal to cancel cleanly without saving, stop text input, and consume the closing button; `SDL_EVENT_GAMEPAD_REMOVED` must also cancel capture/edit cleanly.
- **Never leak Hold-Start into NES pause, lose taps on stalls, or coalesce rapid taps:**
  - When `pad_hold_start_ms > 0`, buffer Start per pad: release before threshold emits 1 clean `PAD_START` frame; reaching threshold opens the menu with zero `PAD_START` emitted.
  - **Online buffered Start must use timestamped SDL button events (`online_start_edge`) + a session-owned pending counter (`net_queue_start` / `NetSession.pending_start`)** — never compare `net.have[]` before/after `net_tick()` (resync can advance `have[]` without writing a local slot, and a boolean flag coalesces rapid consecutive taps). Spend a queued tap ONLY inside `net_tick()`'s local input-slot write, separated by a committed Start-up frame (`!s->last_start`).
  - Enforce a per-pad **50 ms shoulder grace window** before engaging `L1` rewind or `R1` fast-forward so `L1+R1` never leaks a rewind frame and Pad 2 never interferes with Pad 1.
  - Require fresh button edges after menu transitions or pad disconnects.
- **Keep diagnostics & gameplay mappers unified:** Controller Check must honor `cfg.pad_layout` (Deck vs NES) identically to `read_pad()`, never rely on system-reserved `START + SELECT`, keep visible focus outlines on every primary button (including `PLAY!`), and use stick hysteresis (`±20000` enter / `±10000` release) + timed repeat (`350 ms` / `120 ms`).

## 6. Widescreen Precision & Pixel Ownership

- **Keep visual toggles 100% pure-visual:** Turning on `widescreen` (via `F10`, in-game menu, or launcher) must NEVER silently enable gameplay-mutating `wideplay`. Turning `widescreen` OFF must automatically disable and detach `wideplay`, and `attach_engine_hooks()` must enforce `wideplay` stays OFF whenever `widescreen` is off or online play is active.
- **Never infer sprite vs background pixel ownership by comparing palette indices, never conflate new-PPU sprite occupancy with sprite visibility, and keep display-only scanline scratch OUTSIDE `struct Ppu`:** `Ppu.fb` bit 7 marks first-8 sprite *occupancy* (needed by `nolimit` priority), while file-local `ppu_new_line_bg()` / `ppu_new_line_spr_vis()` populate `Screen.bg_idx` + `Screen.spr_mask` synchronously during `line_done` without changing `sizeof(Ppu)` or breaking `nes_state_fingerprint()` save-state compatibility (`86439f3c`, `16,552` bytes).
- **Verify Bank 6 special sprite drawers directly against 6502 execution** before enabling margin extensions (e.g., weapon remap `$26..$28 -> $AE..$B0`; omit unvalidated `spec == 0x1E` `$A2DE` table).
- **Match 6502 unsigned arithmetic bit-for-bit:** For screen shake (`$DF`), Bank 0 `@L8726` adds unsigned `(256 - $DF)` with carry into the high byte (`$DF=$FA` → `+6`, NEVER `-250`).
- **Lock horizontal margin scroll to the actual rendered PPU scroll** (`Screen.play_scroll_x` latched at scanline 120), never 1-frame-ahead RAM `$8D` alone.
- **Guard visual ghosts strictly:** Only spawn a left-exit glide ghost when a slot actually emptied (`t == 0`), was not dying (`!(st575 & 0x80)`), and was genuinely moving/scrolled left (`vx < 0 || cam_dx > 0`), preserving `etype` for alt-table entities.
- **Omit speculative margin draws** for any special Bank 6 drawer whose clip predicate is active (e.g. `spec $24` when `ent_timer_584 & 0x80`).

## 7. Automated Code Cleaners (`tools/m6/m6_clean.py`)

- **Treat anything outside explicitly recognized single-line straight-line C as a strict barrier:**
  - Track parenthesis depth across multi-line control headers (`if (x &&\n y)`) and mark both header continuations and unbraced bodies as barriers.
  - Always match whitespace-tolerant `m\s*->\s*` in field reads/writes and alias guards.
  - Reject `<<=` and `>>=` (alongside `=`, `++`, `--`, and non-pure calls) in `is_side_effect_free_rhs()`.
  - Invalidate tracked variable aliases on declaration RHS side effects (`uint8_t u = t++;`), strip parenthesized lvalues (`(t)++`, `++(t)`, `(m->a) = 5`), **never track any local whose address escapes (`&t`, `&(t)`)**, and clear all tracked aliases immediately on any pointer dereference or non-`RAM(...)` subscript write (`*p = 5`, `p[0] = 5`) or unmatched mutation operator.
- **Always run `python tools/m6/test_m6_clean.py` + `m15_contracts` + `m15_lockstep`** after touching any cleaner or exporter.

## 8. Build Hygiene, Metrics & Honest Test Gates

- **Never blanket-suppress warnings (`/w` or `-w`) on our own C code**, including all 8 `src/game/bank*.c` files. Isolate genuine third-party headers (`stb_impl.c`) into their own static target (`btdd_stb`) so `BTDD_WERROR=ON` logs stay clean with zero warnings and zero `D9025` overrides on project targets.
- **Keep published counts reconciled to exact denominators:** report exact carve headers (`1,284`), verified RAM symbols (`256` definitions across `253` distinct addresses), linked vs contract-dispatched M15 routines (`1,210/1,307` linked, per-bank missing C counts, `18` reviewed exact entries), and `src/header.s` separately from PRG `.incbin` (`0`).
- **Exercise live production configurations in tests** (e.g. `clamp_edges = 1` in `mods_test`, strict `--oracle` in `m15_test`, real loopback mismatch checks for netplay, and **never disable production controller arbitration in self-tests** — drive virtual hardware before event polling and verify both peers' committed input rings in buffered + raw modes, plus forced stall/resync checks via `nettest --start-stall`).

## 9. Release Packaging, Version Identity & Pre-Release Checklist

- **Always bump `VERSION` and rebuild EVERY release binary from the exact final committed SHA** before staging or tagging. Explicitly verify:
  1. PE `ProductVersion` on both `PondToPavement.exe` and `btdd_play.exe` matches `VERSION`.
  2. `PondToPavement --update-json` against the target tag reports `ours: <VERSION> / tag: v<VERSION> / newer: 0` (so users aren't immediately prompted to "upgrade" to the version they just installed!).
  3. `nes_state_size() == 16552` and `nes_state_fingerprint() == 0x86439f3c` (or intentionally documented & migrated if a future major version ever changes layout) — test loading an actual save file captured on the previous release.
  4. All CI matrix jobs (Windows MSVC/Clang, Linux GCC/Clang, Linux SDL3 `x86_64` & `aarch64`, macOS Clang, ROM audit) are **8 / 8 green** on the exact release commit.
  5. `tools/release_audit.py` is **CLEAN** on both the repo AND every staged/packed release folder & archive (`setup.exe`, `portable.zip`, `linux-x86_64.tar.gz`, `linux-aarch64.tar.gz`) with matching `SHA256SUMS.txt`.
  6. Physical hardware & packaging checks completed before flipping the release live: real Windows gamepad + audible audio + Inno Setup install/upgrade, Linux/Batocera run, LAN 2-player session, and portable updater smoke check.

## 10. In-Game Pixel Font, Launcher Navigation & Windows Logging

- **`pixfont` is strictly 7-bit printable ASCII (`32..126`):** never put UTF-8 punctuation (`·`, `—`, `‹`, `›`, etc.) inside in-game `video_set_card*`, `say()`, `overlay()`, or `netplay.c` strings—unknown bytes render as `??`. Always keep in-game overlays pure ASCII.
- **Never cover interactive game menus with `video_set_card_lines`:** the center card (`y = 76..160`) is only for non-interactive waits (e.g. online Player 2 waiting for the host or join-code display). Player 1 on the title screen needs a single top-edge `overlay()` sticker (`y = 4..14`) so the 1P/2P mode cursor stays visible.
- **Every horizontal control in `screens.c` must set `U.nav_x_used = 1`:** because unused `Left` hands pad focus to the left sidebar, any control consuming `it.dx` or `U.in->nav_x` (steppers, toggles, shader cards, sliders, handheld ergonomics buttons, numeric mod values, 2D button rows) must mark `U.nav_x_used = 1` and be covered by `--ui-test`.
- **Keep keyboard & pad text editing strictly separated and reversible:** only open the pad OSK when `U.in->pad != 0`, dismiss it if keyboard input resumes so keyboard `Enter` commits cleanly, and always restore the pre-edit buffer on `B` / `Esc` / gamepad unplug (`screens_cancel_edit`).
- **Windows GUI child logging (`SDL_Log`):** on Windows, SDL3's default log handler calls `AttachConsole(ATTACH_PARENT_PROCESS)` and silently drops redirected `stderr` when spawned from a GUI launcher with `CREATE_NO_WINDOW`. Writing once directly to `stderr` inside `session_log_output()` (instead of calling both `default_log_fn` and `fprintf(stderr)`) captures the full session log in `logs/run-*.log` without duplicating lines on console runs.

## 11. State Deserialization, Shared Wire Enums & Transactional Rollback (Rounds 5–7)

- **Always validate untrusted or loaded `Nes` state blobs (`nes_state_validate_blob`):** local `.state` loads and remote UDP transfers (`PK_STATE`, `PK_LOAD_CHUNK`) must check all internal indices (`nt_page < 2`, `oam_slot` in `0..1`, `oam_counts <= 64`, `line_active == 0`, `end_dot` in `{340, 341}`, `fine_x <= 7`, `prg_bank < 8`), APU invariants (`dmc_period` in `1..512`, `dmc_timer >= -10000`, `sum_n >= 0`, `noise_lfsr != 0`, finite floats, cycle window), and unconditionally adopt host `sample_rate`/`out_step` — without altering `sizeof(Nes)` or `nes_state_fingerprint()`.
- **Single source of truth for wire packet IDs:** define `enum NetPacketType` once in `src/net/netplay.h` and use those names in both `netplay.c` and `udp.c`. Never duplicate raw packet numbers across transport and protocol layers (prevents off-by-one filters like `1, 2, 8` dropping `PK_REJECT (3)` and `PK_PUNCH (9)`).
- **Explicit step state machines in file updaters (`update_win.c`, `update_linux.c`):** record every filesystem mutation step (`LN_BACKED_UP` -> `LN_BACKUP_INSTALLED`) and push onto `done` the instant an original file moves to backup so compound failures (`EIO` on both promotion and restore) always enter rollback and never falsely log `"Previous installation preserved"`. Distinguish restoration failure from staging-cleanup failure in logs (future `v0.4.3`/`v0.5.0` polish), and test fallback errnos (`EINVAL`, `ENOSYS`, `EOPNOTSUPP`) for exFAT/FAT32 handheld SD cards directly in CI (`test_linux_apply.py` 24/24).
- **Windows UTF-8 manifest parity:** keep `<activeCodePage>UTF-8</activeCodePage>` in `res/win/app.manifest` so CRT narrow file APIs match SDL3 UTF-8 on accented/CJK user profiles, and test non-ASCII paths (`Théo_日本語`).
- **CPU/APU reset & interrupt hygiene:** keep `apu.last_tick = apu.synth_cycle = cpu.cycles` synced on `nes_enable_apu()` (prevents multi-billion-cycle `F1` soft-reset freezes), update `c->p_before = c->p` in `interrupt()`, and guard `poll_interrupts()` with `CPU_IRQ_MASK`.
- **Cleaner regexes & archive audits:** strip `.`/`->` member accesses before standalone variable scans in `m6_clean.py` (`x>c` / `val>>shift`), bound-recursively unpack nested `.zip`/`.tar.gz` archives and fail closed on corrupt archives in `release_audit.py`, and **always auto-generate release handoff SHA-256 tables from `SHA256SUMS.txt`** via script rather than hand-copying digests.

## 12. Modal UI Isolation & Live Controller/Netplay Ergonomics

- **Modal click isolation & live `in.pad` sync:** `screens.c:item()` must disable `hot`/`clicked` while `a->edit != 0 || a->capture != 0` so clicking pad-OSK keys never activates controls underneath; cancel active edits on conflicting triggers (`HOST GAME`); update `in.pad` live on every keyboard/text/mouse/stick/unplug event instead of relying on a pre-loop latch.
- **Complete overlay & arbitration cleanup:** call `video_set_card(NULL, NULL, NULL)` in `net_stop()`, reset `pad_arb` inside `menu_closed()`, make `Back+Start` symmetric, give gamepad users an exit from `Redefine all keys` (`rb.active`), block local `P` pause during netplay, and keep `net_idle()` pumping `PK_HELLO` / `PK_STATE` / Guest keepalives / `PK_CHECK` while menus are open.
- **Two-reviewer discipline (Codex + Carbon read-only):** keep external reviewers strictly read-only in isolated workspaces while one session owns repo edits, and run both reviewers' exact reproducers (`fallback.py`, `mismatch.py`) as permanent CI regressions before tagging.

## 13. Post-`v0.4.2` M15 Scaling, Metadata Sync & Architecture Playbook

- **Metadata sync watch-out (`btdd-decomp` → `btdd-port`):** when re-exporting `btdd.meta` + `m15_ram.h`, `collect_ram_defines()` drops unused `unknown_XXXX` defines once `m6_clean.py` / `m15_export_game.py` replace them across `private/m6/*.c`. Always update `src/game/m15_exact.c`'s direct references to canonical names in the **same commit**.
- **Never derive `addr_to_ram_name` from `ram_defs` (Carbon `decomp_100_final_audit`):** `ram_defs` mixes canonical `src/ram.inc` names with historical `#define` aliases sorted alphabetically — building `addr_to_ram_name` from `ram_defs` silently overwrote `218 / 455` canonical RAM names in exported `src/game/bank*.c` with stale aliases (e.g., `$0010` → `lives_or_score`, `$0033` → `player1_direction`). Always build `addr_to_ram_name` directly from canonical `m6_test.ram_names()` while keeping `ram_defs` only for `m15_ram.h` compatibility `#define`s.
- **Jump-table scanner cap & SoA boundary hygiene:** keep `export_meta.py:find_jump_tables()` capped at `k < 256` (not `64`) so Bank 0 `$9A71` (92 entries) and Bank 3 `$8FF2` (84 entries) export untruncated, and remember `$03C2–$05B0` is 33 stride-15 entity arrays while `$05B1–$05C0` is 8 stride-2 2-player arrays (`player_*`, never `ent_*`).
- **Lock in `-Wuninitialized` / MSVC `C4700`–`C4701`:** now that all 8 banks compile clean of uninitialized reads, remove `-Wuninitialized`, `-Wmaybe-uninitialized`, and `4700`/`4701` from the generated `#pragma` block in `tools/m6/m15_export_game.py` so no future lift or cleaner pass can introduce one silently.
- **Scaling M15 from 18 contracts toward 100% native C without hand-writing 1,284 cases:**
  1. **CFG-generated leaf & DAG contracts:** walk basic blocks of the ~600–800 loop-free DAG and fixed-trip routines in `btdd-decomp` to emit symbolic C expressions for exact cycles, instructions, `(base_lo + idx) >> 8` page crosses, and live-out `N/Z/C/V` flags (zero ROM bytes embedded; `release_audit.py` CLEAN), gated automatically by `1,024+` randomized + boundary tests in `contracts.c` + full 1P/2P `m15_lockstep`.
  2. **Inline basic-block accounting for non-leaves:** for routines with nested calls, entity-slot loops (`update_all_entities`), or Bank 3 music bytecode loops, instrument basic blocks inline (`m->cycles += ...; m->insns += ...;`) and flush `apu_tick` / PPU budget slices at bus I/O or call boundaries instead of trying to predict cycles up front.
  3. **Stack- & cycle-exact `$FFCB` `far_call()`:** before admitting non-leaf cross-bank C→C routines, push/pop the real 5-byte `$FFCB` trampoline frame onto the 6502 stack (`cpu.s`) and bill exact trampoline cycles so `m15_get_s()`, NMI boundaries, and APU timing stay 100% transparent.
  4. **Close the remaining 97 non-`HAS_C` routines via `m15_blockers.py`:** focus on shared-tail `e_XXXX` entries and the 3 jump-table families — Bank 0 `$9A71` entity handlers, Bank 3 `$909A–$93D2` Dave Wise music VM opcodes, and Bank 6 `$80B6` special metasprite drawers.
- **Readable `zelda3`-style engine C without breaking save/RAM parity:**
  - Use **zero-copy typed views** (`ent_x_16(m, slot)`, `audio_ch(m, ch)`, 6-slot cutscene actors `$06DA–$0733`) directly over `m->ram` so FCEUX RAM dumps and save-state ABI stay untouched.
  - Decode the remaining **76.8% PRG data** with ROM-free C reader structs (`AnimOp`, `MetaspritePiece`, `LevelBlockStream`, `WiseTrackOp`) via `rom_read()` at runtime — unlocking Stage 2 true 16:9 reconstruction and Stage 6 `spec == 0x1E` margin sprites.
  - Centralize 16-bit entity-to-camera distance helpers for offline mods (`wideplay`, `softlockfix`) instead of fighting 8-bit `ent_pos_x` (`$0485,x`) wraparound; prefer stateless hooks over `MOD_AFTER` (`pending[]`) for online-safe mods (`mod_lives`, `mod_cheat_lives5`).
- **Sanitizer & tooling parity:** modernize `tools/check_all.py` to run all M15, updater, HD-pack, and netplay gates under `-DBTDD_WERROR=ON`; add a Linux CI job running unit/core tests under `-fsanitize=address,undefined` (ASan + UBSan) with `btdd_game`/`btdd_mods` linked into `nettest`; extend UTF-8 manifest/path parity to ALL Windows CLI & test binaries (`btdd_win_utf8_manifest`).

## 14. Pre-`v0.4.3` Hardening Lessons (Codex Independent Audit)

- **Strict `MOD_LOGIC` vs `MOD_DISPLAY` isolation:** NEVER read purely visual `MOD_DISPLAY` flags (like `MODS_DISPLAY_WIDESCREEN`, toggled locally or mid-session via `F10`) inside any `MOD_LOGIC` hook (`mod_softlockfix.c`). Online peers with different display settings share identical logic handshakes — any logic branch driven by a display flag causes immediate multiplayer desync (reproduced at Stage 3 frame `3,102`). Gate widened gameplay thresholds strictly on synchronized/offline `MOD_LOGIC` mods (`wideplay`), and enforce both directions in `tests/net/test_mixed_display.py`.
- **Strict POSIX.1-2008 C11 portability (`CMAKE_C_EXTENSIONS OFF`):** never call obsolete `usleep()` under `#define _POSIX_C_SOURCE 200809L`; always include `<time.h>` and use `nanosleep()` retrying on `EINTR`, and always check BOTH `fcntl(F_GETFL)` and `fcntl(F_SETFL)` results when enabling `O_NONBLOCK` polling.
- **Per-pixel OAM ownership in HD sprite compositing (`hdpack.c`):** build a full `owner[PPU_H][PPU_W]` map across ALL 64 sprites (matched and unreplaced, honoring behind-BG occlusion `0xFE`) in forward OAM `0..63` order before masking or drawing. Only erase a 1x pixel when the matched sprite owns it, and skip drawing a rear HD pixel wherever a higher-priority unreplaced sprite owns that pixel.
- **Zero stale RAM aliases in exported M15 C (`m15_export_game.py`):** canonicalizing `RAM(0xXXXX)` hex literals is not enough — legacy `private/m6/*.c` lifts already contain historical alias tokens (`player_1_input`, `ent_field_3c2`, `player1_direction`, etc.). Normalize all non-canonical RAM alias identifiers (skipping comments, strings, and local variable declarations) during export so `src/game/bank*.c` contain zero stale RAM aliases while `m15_ram.h` keeps compatibility defines for legacy inputs.
- **Inherited source lists and Windows Clang `RT_MANIFEST` (`CMakeLists.txt`):** filter `\\.(rc|manifest)$` directly inside `btdd_collect_sources()` (rather than at a single caller) so `btdd_jit`, `btdd_native`, `btdd_apu_check_jit`, and any future target never inherit duplicate `RT_MANIFEST` (ID 1) resources under Windows Clang / `lld-link`.
- **Behind-BG sprite OAM priority in HD Packs (`hdpack.c`):** never collapse hidden behind-BG sprites to a single sentinel (`0xFE`) in `owner[y][x]`; encode them with their OAM index (`0x80 | oam_slot`) so priority compares accurately in both directions (hidden OAM 0 blocks later HD OAM 1, while hidden OAM 1 never clips higher-priority foreground HD OAM 0 extensions).
- **Clean-tree packaging guards & CI caches (`package_linux.py`, `.gitignore`):** enforce `git status --porcelain` even under `--skip-build`, and ensure CI cache/staging directories (`.deps/`, `dist-linux/`) are listed in `.gitignore` so automated CI packaging runs pass the exact same clean-tree gate as local releases.
- **Immediate-mode UI edit commit vs. cancel (`screens.c`):** widgets drawn *before* an inline text field (sidebar tabs, `HOST GAME`, or an earlier text field like `EDIT_CODE` before `EDIT_ADDR`) receive mouse clicks first; keep `screens_commit_edit()` (desktop click-away, switching fields, and Enter — saving `cfg.net_join`) distinct from `screens_cancel_edit()` (Esc, pad B, and gamepad unplug).
- **Register-only offscreen AI hooks & CPU test isolation (`mod_softlockfix.c`, `mods_test.c`):** at Bank 0 `$BF02`, adjust `cpu->a` bit 7 (overwritten two instructions later by `lda #$01`) instead of mutating `ent_pos_x` or teleporting inside the visible 424px viewport; in isolated CPU tests, never struct-copy `Nes` (internal `cpu.ctx` pointers alias the source) and always step once after `nes_power()` to consume `CPU_INT_RESET`.
- **Dual-compiler & 4-package RC verification:** always verify BOTH MSVC `/W4 /WX` AND local Windows Clang (`-DBTDD_WERROR=ON`, including `btdd_jit`) before tagging, and inspect all 4 unpacked archives (`setup.exe`, `portable.zip`, `linux-x86_64.tar.gz`, `linux-aarch64.tar.gz`) for exact bumped `VERSION`, `0755` scripts, `activeCodePage` manifests, matching `SHA256SUMS.txt`, and `release_audit.py` CLEAN.

## 15. `v0.5.0` M15 Scaling & Zero-Copy Engine Guardrails (Carbon Pre-Phase-1 Review)

- **Old-PPU (`2P`) 85-cycle slice ceiling (`ppu.c`, `m15_exact.c`):** `PPU_MODEL_OLD` splits visible scanlines into `256, 6, 63, 16` dots (`~85.3, 2, 21, 5.3` CPU cycles), and `m15_plan()` only extends future visible-scanline budget on `PPU_MODEL_NEW`. Whole-routine contracts `> 85` cycles never fire during visible scanlines on 2P old PPU until inline slice flushing lands; prioritize `12–80`-cycle helpers in Phase 1 and always test `m15_lockstep` with `nes_enable_apu()` both enabled and disabled.
- **Single-span `RTS`-only CFG contracts (`m15_gen_contracts.py`):** because `m15_runtime.c` unconditionally pops a 2-byte return address, sets `cpu->last_op = 0x60`, and watches `[ri->start..ri->end]`, reject fall-through exits, tail-`JMP`s, and out-of-span branches in Phase 1.
- **Four 6502 cycle & live-flag rules for generated contracts:**
  1. Indexed **reads** (`abs,X|Y`, `(zp),Y`) add `+1` only on page cross; indexed **stores** (`STA abs,X|Y = 5`, `STA (zp),Y = 6`) and indexed **RMW** (`abs,X = 7`) always pay unconditionally.
  2. Taken `Bxx` pays `+2` when `((branch_pc + 2) ^ target_pc) & 0xFF00` is non-zero (`branch_pc + 2`, never `branch_pc`).
  3. `V` flag is preserved by `EOR/AND/ORA/LDA/LDX/LDY/CMP/INC/DEC` and shifts — any path executing `ADC`, `SBC`, `BIT`, or `CLV` makes `p->overflow` live-out.
  4. Forward or reject any intra-routine store/index modification read by a later branch or indexed page-cross (and verify every lifted C routine writes back `m->a`/`m->x`/`m->y` via `m15_contracts` — caught 3 missing `m->a` writebacks immediately in Phase 1A).
- **Exact `$FFCB` `far_call()` timing & stack footprint:** advance `cpu.cycles` to the exact timestamp of entry `sta $FFB3,y` (before `mapper_write()` triggers `ppu_line_update()`), across `$8000` (`jmp ($0013)` → `jmp slot`), and before the return `sta $FFB3,y`; verify `nes->ram[0x14] == 0x80u` before taking the `$8000 | slot` fast-path; and distinguish `jsr $FFCB` (5 stack bytes: `2 caller + 1 pha $13 + 2 jsr $8000`) from tail-call `jmp $FFCB` (3 stack bytes).
- **Cutscene actor RAM (`$06DA–$0733`) is 6-slot SoA, not AoS:** `bank6.s` indexes `(actor_field + 1),x` and `actor_field + 5` directly; model zero-copy C views as 6-element SoA (`field_base[slot]`, `0 <= slot < 6`).
