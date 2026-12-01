# M12: Sound test / jukebox (2026-12-01)

Esc -> **Extras** in the game (or **Sound test** on the launcher's Audio page, which starts the game with
`--jukebox`): every song and sound effect, played by the game's own sound driver.

## How it plays (src/platform/jukebox.c)
- A second machine, separate from the game being played, boots the player's ROM for 20 silent frames so the
  driver sets itself up. From then on only the driver runs there: bank 3 is mapped and its entry points are
  called the way the game calls them (song ID in $39 -> $8003; SFX ID in $3F -> $800C/$800F/$8012/$8015 per
  channel; $8006 once per 1/60 s). Its APU output goes to the sound device.
- Nothing about the songs is stored in this repository: names and the channels each SFX starts on (both observed
  in the 2P TAS) are the only data. The music comes from the player's ROM at run time.
- The game being played is never touched (its machine is paused while the Extras page is open), so it cannot
  change a run, a save state or an online game.

## The songs
24 song IDs ($00-$17). $00 is "stop". Five IDs are never requested by the game: $03, $0B, $11 and $14 are full
songs; $05 points every channel at an empty stream (silent). Names are from where the 2P TAS first plays each ID;
"cue" marks a short piece whose role is not certain yet.

## Unlock rule for the unused songs
At first the sound test offers the 18 songs the game plays. **Play each of them once in the sound test** (the
menu counts: "play all 18 songs first (12/18)") and the four audible unused songs join the list ("Unlocked: 4
songs the game never plays"). Fair (no skill or secret needed, the counter says how far you are) and local: the
played songs are a bit mask in btdd.cfg (`jukebox_heard`). $05 is left out (silent).

## Music while waiting online
Extras -> **Lobby music** (off by default; the launcher's toggle picks the title song): while the
game waits for player 2 to join, that song plays through the same sandboxed driver. Only you hear it; the game's
machine is not running yet and nothing is sent, so netplay is unaffected. It stops the moment player 2 joins.
Saved as `lobby_music` (song ID, 0 = off).

## Test
`jukebox_test ROM` (check_all gate `jukebox`): every song ID through the driver must be audible (loudness above a
floor over 4 s), $00 and $05 silent; counts audible SFX (125 of 127; two are too quiet or need the game's context);
checks the unlock rule (no unused song offered until all 18 were played, then exactly $03, $0B, $11, $14).
