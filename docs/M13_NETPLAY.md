# M13: online 2-player (rollback netplay), design (2026-11-24)

Goal: two people play the 2-player game over the internet (host = player 1, guest = player 2) with no input lag felt
locally, on our deterministic core.

## Choice: own rollback implementation in C, GGPO's design
| | GGPO SDK (github.com/pond3r/ggpo) | own implementation |
|---|---|---|
| licence | MIT (fine) | ours (MIT) |
| language / build | C++ with a C API; Visual Studio project, CMake port exists | C11, our CMake, all three compilers |
| platforms | Windows (Winsock, `timeGetTime`); Linux/macOS only in forks | portable core; sockets behind a small platform layer |
| network layer | its own UDP stack, built in | pluggable transport: real UDP or a simulated link (latency, jitter, loss) for tests |
| testing | sync-test mode (rollback every frame, no network) | in-process two-peer test over the simulated link, the whole 2P TAS as a gate |
| fit | callbacks (save/load/advance) map onto our core | our core already restores exactly (M8: 78 KB state, rewind and state gates) |
| size | ~10k lines to vendor and maintain | ~1k lines |
GGPO's model is the right one (exchange only inputs, predict the remote input, roll back and re-simulate when a
prediction was wrong, optional input delay); its code is not needed: our save/restore is exact and cheap, two
players is the only case, and a transport we can simulate deterministically gives a strong automated test. So the
port implements that model itself (credited to GGPO's design, no GGPO code).

## How a frame runs (`src/net/rollback.c`, no SDL, no sockets)
- Each peer runs the same core from power-on. Frame f uses pad 1 = host input, pad 2 = guest input.
- **Input delay** D (0-3 frames, default 1): the local input read now is for frame `now + D`. Each frame of delay
  hides one frame of network latency at the cost of one frame of input lag.
- **Send**: every frame, one packet with the local inputs of the last up to 32 unacknowledged frames (redundancy:
  a lost packet is covered by the next one) and the newest remote frame received (the ack).
- **Prediction**: a remote input not received yet is predicted as the last one received (repeat).
- **Save**: the machine state at the start of every frame goes into a ring (16 frames; `nes_state_capture`,
  ~0.05 ms each).
- **Rollback**: when a remote input arrives for a frame that already ran with a different prediction, the state of
  that frame is loaded and the frames up to now are re-simulated with the corrected inputs (at most 8 frames, about
  2-3 ms with the interpreter), then the current frame runs. Only the last re-simulated frame is drawn.
- **Stall**: if the local side is more than 8 frames ahead of the last confirmed remote input, it waits (no frame
  advances) instead of predicting further; the time-sync below keeps this rare.
- **Time sync**: both sides report their frame number; the side that is ahead skips one display frame every so often
  (GGPO's "frame advantage") so neither runs ahead permanently.
- **Audio**: only frames run for the first time produce sound; re-simulated frames are silent (their sound was
  already played with the predicted input; the difference is a few milliseconds of one channel at most).
- **Confirmed frames**: a frame is confirmed when both inputs are real (no prediction). Everything up to the last
  confirmed frame can never roll back again.

## Session check (handshake)
`HELLO` carries a protocol version and a SHA-1 over: ROM SHA-1, build version string, PPU model, CPU path
(interpreter or native), the enabled logic mods and cheats with their values, and the input delay setting is
agreed (host's value). Different hash: both sides show what differs (the HELLO also carries the readable summary)
and refuse. Display-only mods (widescreen, no flicker, shaders) may differ.

## Desync detection and resync
- Every 30 confirmed frames each side sends a CRC-32 of the RAM (and PPU/APU registers) after that frame.
- Mismatch: both sides show "desync at frame N", write both states to `..\Gamefiles\netplay\desync_<time>\`
  (local files only), and the host can offer **resync**: it sends its state of the last confirmed frame (the
  machine state: RAM, CHR-RAM, registers; no ROM data) in chunks; the guest loads it and both continue from there.
  Nothing is sent anywhere but the peer.

## Connection (only the host needs to be reachable; the guest never forwards a port)
The player starts router discovery and name resolution in parallel. Only the game thread touches
the session socket. The controller can leave or retry while DNS or miniupnpc is busy. The worker
slots are bounded and stale results are discarded. Shutdown waits for outstanding system calls.

1. **UPnP-IGD** (`src/platform/upnp.c`). Normal hosting requests a 3,600-second UDP lease.
   The player renews at 50 minutes and retries a failed renewal after 60 seconds. Only error 725
   (permanent leases required) permits a permanent request. Leave schedules removal. A late
   mapping is removed before starting another one. A failed deletion is logged. The offline
   connection check only probes the gateway.
2. **Join codes** (`src/net/joincode.c`, `src/platform/udp.c`, `src/platform/discovery.c`).
   Both players try the IPv4 endpoints in the other player's code. STUN defaults to Google
   and can try Cloudflare after 1.5 seconds. Polling stops on reply, connection or the 8-second
   deadline. Setting `net_stun =` disables STUN and still allows the host's UPnP attempt.
   If a public address arrives after a LAN-only code, use the latest card or the launcher's COPY
   button. A code guest with no connection after 20 seconds can share their card back to the host.
   Treat codes as private because they include addresses.
3. **Direct address**. For LAN, enter the host's local IPv4 and port. A hostname lookup has
   a 10-second player deadline. Direct guests have no return code. Check the address, port
   and host readiness if no one answers. Internet joins depend on both routers. Symmetric
   NAT, double NAT or CGNAT may require a shared VPN address.
4. **Relay** (plan only, not built): an optional small UDP relay (both connect out to it; it forwards packets
   between two session ids, sees only encrypted-or-not input packets, never stores them). Would be opt-in with a
   configurable address, since it is the only path that sends game traffic through a third machine.
- btdd_play settings menu: **Online 2-player** page: Host game, Join with code, Address + Join game, input delay,
  status line (connected / ping / rollbacks / desyncs), the join code with **Copy my join code**, Leave, Resync.

## Security basics
- Every packet: fixed magic and version, exact size checks against the type, frame numbers within a window of the
  current frame, input bytes as plain button bits; anything else is dropped and counted.
- Only the peer's address (fixed after the handshake) is accepted; other senders are ignored.
- Rate limit: more than 200 packets per second from the peer are dropped.
- The peer never sends code, file names or paths; a resync state is checked (size, format version, layout
  fingerprint, same ROM SHA-1) like a save state before it is loaded.

## Tests (no second PC needed)
- `nettest`: two peers in one process over the simulated link (latency, jitter, loss, duplication, reordering) play
  the 2P TAS inputs split between them (pad 1 on the host, pad 2 on the guest). Pass: on both peers, the RAM after
  every confirmed frame equals the solo run's RAM for that frame, for the whole movie, at e.g. 100 ms ping +
  jitter + 5 % loss; prints rollbacks and stalls. In `tools/check_all.py` as a gate.
- `joincode_test` (`tests/net/joincode_test.c`): join-code round trip and checksum rejection, then two real UDP
  sockets on 127.0.0.1 whose codes carry fake, unreachable public endpoints (TEST-NET addresses) and their real
  local ones; both paste each other's code and punch, must lock onto the working endpoint, finish the handshake and
  play 1,500 frames of the 2P TAS equal to the solo run. The default is the `joincode` gate in
  `tools/check_all.py`. For full movies run `joincode_test ROM MOVIE --ppu new --reference FCEUX.bin`
  for 1P and use `--ppu old` for 2P. With a reference the test requires a complete movie, power-on,
  both streams of sequential RAM records and exact EOF. Ticks target 6 ms to respect the production
  packet limit. A 15-second lack of confirmation fails the run with counters.
- With SDL enabled, run `discovery_test` for deterministic timing, lease and cancellation checks
  against simulated DNS and router services. Run `python tests/net/test_online_setup.py PLAYER ROM`
  for two simultaneous profile pairs and both delayed-host prompts on loopback. It needs ports
  19841–19843 on localhost and uses temporary profiles, silent output and virtual controllers.
- Two `btdd_play` instances on localhost (real UDP) for the handshake, menu and audio.

## How to play online (built 2026-11-24)
1. Both players use the same game ROM and the same btdd_play build, with the same mods/cheats on (display
   settings can differ).
2. The host (player 1): settings menu (Esc) -> **Online 2-player** -> **Host game**. The game restarts and waits.
   After a few seconds the status says whether UPnP opened the port, and the **join code** is copied to the
   clipboard (also shown in the menu, **Copy my join code**). Send it to player 2 (chat, text message).
   Command line: `btdd_play --host [port]`.
3. The guest (player 2): copy the host's code, then Esc -> Online 2-player -> **Join with code** (reads the
   clipboard). Command line: `btdd_play --join-code BT1-...`. If nothing connects within ~20 s, the guest's own
   code is on its clipboard: send it to the host, who picks **Paste player 2's code**.
   Without codes: **Address** (type the host's `IP:port`, Enter) -> **Join game**, or `btdd_play --join IP:port`.
   If neither works (strict NAT on both sides): forward UDP port 7845 on the host's router, or use Tailscale /
   ZeroTier and join the host's VPN address.
4. Each player plays with their own player 1 keys or pad. Input delay (default 1) can be raised to 2-3 on slow
   connections (fewer corrections, a little more lag). The window title shows ping and the last rollback size.
5. A different setting on either side is refused with both summaries shown. On a desync both sides save their
   state to `<settings folder>/netplay/` and the host gets **Resync** in the menu.

Not yet: the relay, a lobby (M11 launcher), spectators, pausing together. Rewind and fast forward stay off online.
Save states online: see the next section.

## Results
- `nettest`, whole 2P TAS (59,351 frames), both peers equal to the solo run on every confirmed frame: 100 ms ping +
  20 ms jitter + 5 % loss with input delay 0, 1 and 3; 200 ms + 60 ms jitter + 10 % loss + 5 % duplicates with
  delay 1 (stalls when 8 frames ahead, as designed). Rollbacks: about 5-7 thousand per peer at 100 ms (3 frames
  each on average with delay 1, ~1.2 with delay 3).
- Desync detection + resync: a guest-only difference injected at frame 2000 is reported by the checksums, the host
  resyncs at frame 2013, and both equal the solo run again from there.
- Real UDP on localhost: two `btdd_play` windows (host on 127.0.0.1, guest joining), the 2P TAS split between them:
  both sides' RAM after every confirmed frame equals FCEUX's for 3,000 frames; a guest with a different logic mod is
  refused; joining from the menu (typed address) connects.
- `tools/check_all.py` gate `netplay` (the 100 ms / 5 % loss run over the whole movie).
- Join code (`joincode_test`): both sides lock onto the working 127.0.0.1 endpoint past the unreachable fake
  public ones, 1,500 frames confirmed on both, 0 differ from the solo run (about 9 s). UPnP and STUN against a
  real router / STUN server were not exercised by the automated tests (they would change the router's port map and
  contact Google); they need a manual try on the players' machines.

## Save states online (2026-12-01, protocol 2)

Either player presses F6 (save) or F7 (load) on the current slot, as offline. Both games save, or load, the same
state at the same frame; nothing else in the rollback model changes.

### The idea: the host schedules, the input stream carries it
- The host is the only one that schedules. A guest key press is a **request** (slot, save/load/cancel, a request
  number); the host turns it into an **event** or refuses it (empty slot, another event still running).
- An event is (number, kind, slot, frame F, CRC-32 of the state). Every input packet carries a 20-byte control block
  with the host's current event (host) or the guest's current request and its progress on the host's event (guest).
  The block repeats in every packet, so a lost packet costs nothing and no separate acknowledgement is needed.
- The host picks F = (its next input frame) + 1. The guest cannot confirm frame F-1 without the host's input for
  F-1, and that input is only sent after the event exists, so it always arrives with (or after) the event: the
  guest learns of the event before it confirms the frame, however late the packets come. No guessing of a "far
  enough" future frame, no dependence on ping.
- "The state at frame F" means the machine state at the start of frame F, once frames < F are confirmed on that
  side: the rollback ring has it (or the live machine, if F is the current frame). Both sides therefore hold the
  same state; the CRC-32 of the blob proves it.

### Save
- Each side, when its confirmed frames reach F, writes the state: the host to its normal slot file
  (`states\<ROM SHA-1>\slotN.state`), the guest to `states\<ROM SHA-1>\online\slotN.state`, so a guest's own
  offline saves are never overwritten. The guest reports "saved, CRC x"; the host checks it equals its own.
- The game never pauses for a save. Messages: "Saving slot N..." then "Saved slot N (both players)"; a CRC
  mismatch or a failed write is reported and the game goes on.

### Load
- The host reads its slot N file (an offline save of the host works too) and announces the event with its CRC.
- The guest looks for a state with that CRC in its online copy of slot N. If it is missing or different, it asks
  for it: the host sends it in 1 KB chunks (2 per display frame, under the peer's packet rate limit, cycling until
  the guest has every chunk); the guest checks the size, the layout fingerprint and the CRC-32 of the whole blob,
  keeps it as its online copy of slot N, and is ready.
- Both sides stop at frame F ("Loading slot N... waiting for player 2", F7 again cancels) until:
  frames < F are confirmed and reported (so nothing before F can roll back any more), and the guest holds the state.
- **Two-phase commit, the host decides:** the guest reports "ready"; the host then loads and marks the event GO;
  the guest loads when it sees GO. Only the host can cancel, and only before GO: a cancel (either player's F7, or
  10 s without "ready") marks the event CANCEL and both sides simply continue the frames they were playing; the
  guest never loads or cancels on its own, so the two can never end up on different sides of the load.
- Loading = restore the blob, set the next frame to F, clear the pending rollback. Inputs already exchanged for
  frames >= F stay valid (they are just button presses, the same on both sides); frames the guest ran ahead past F
  are dropped. The RAM checksum every 30 frames keeps verifying both sides from F on.
- Messages: "Loading slot N... waiting for player 2", "receiving player 1's save (40 %)", "Loaded slot N",
  "Load cancelled (player 2 did not answer); the game goes on", "Player 1's slot N is empty".

### Other rules
- One event at a time: the host refuses a new one until the guest has acknowledged the end of the last (saved,
  loaded or cancelled). A request while busy gets "busy: a save or load is in progress".
- A dropped connection during a load ends the session as before (the 6 s timeout); nothing is half-loaded, because
  a side loads only at GO.
- The protocol number went to 2 (the control block); both players need this build, which the handshake checks.
- Rewind and fast forward stay off online.

### Tests (`nettest`, in `check_all` as `netsave`)
- `--save-at A --load-at B [--requester host|guest]`: one player saves slot 1 at frame A and later loads it at B
  over 100 ms + 20 ms jitter + 5 % loss. Pass: on both peers every confirmed frame equals the solo run, where the
  solo run captures the state at the save frame and restores it at the load frame (both frames as the session
  chose them), the save CRCs agree, and the guest needed no transfer.
- `--offline-slot S`: the host has a slot saved before the session (the solo run's state at frame S) that the guest
  lacks; the load transfers it and both continue equal to the solo run.
- `--cancel-load-at C` (the host cancels while waiting) and `--block-chunks` (the guest never receives the
  transfer, so the host times out after 10 s): the game goes on without a load and both equal the plain solo run.
- `btdd_play --selftest-netsave` (two windows on 127.0.0.1, real UDP, the 2P movie): the host saves slot 7, the
  guest loads it, the host loads its offline slot 8 (power-on state, transferred); both RAM dumps must be identical.
  Slots go to `states-selftest\`, never the player's own.

### Results (2026-12-01)
- 100 ms + 20 ms jitter + 5 % loss, 30,000 frames, both peers equal to the solo run on every confirmed frame:
  save at 12,006 + load at 18,005 (guest asked; the load stopped the game for 6-8 display frames, no transfer);
  host-requested the same; transfer of a host-only save (78 KB, about 1 s of pause); cancel; timeout (the link drops
  every transfer packet: cancelled after 10 s, both continue). 200 ms + 60 ms jitter + 10 % loss + 5 % duplicates:
  save + load, equal, 14-16 frames of pause.
- The save CRC-32 agreed on both peers every time: the blobs are byte-identical, not just the RAM.
- The whole-movie netplay run and the desync/resync run still pass unchanged.
- Two btdd_play windows over UDP: save, load and transfer, 2,400 frames with identical RAM.
