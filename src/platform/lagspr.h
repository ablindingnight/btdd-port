/* Display mod "lagfix": hides the sprite pieces the original game shows out of place on lag frames.
 *
 * Why it happens (docs/GAME_FACTS.md): the game builds its sprite table in RAM $0200-$02FF in bank 6 (loc_80d9 draws
 * every entity with sub_8c15, then loc_8168 / sub_81eb finish the table). When the frame's work runs long, the
 * NMI arrives while that build is still going, and the NMI's OAM DMA copies a half-rewritten table: for one frame
 * some sprites are this frame's and some last frame's.
 *
 * What this does: at every NMI it looks at where the main program was interrupted (the PC the CPU just pushed and
 * the PRG bank mapped). If that is inside the bank 6 sprite-table build, the table the PPU is about to receive is
 * torn, so the picture of the coming frame is composed (src/platform/screen.c) from the last complete table instead.
 * Otherwise the RAM table is complete and becomes the new "last complete table".
 *
 * Display only: it reads CPU/RAM state at the NMI and never writes it; the PPU still gets and evaluates the real
 * table (sprite-0 hit, overflow and timing unchanged), so RAM and netplay are identical with the option on or off.
 * Old (FCEUX old-PPU) model only: the new model draws sprites into its own picture, so there is nothing to swap. */
#ifndef BTDD_LAGSPR_H
#define BTDD_LAGSPR_H
#include "nes/nes.h"
#include "platform/screen.h"

/* Watches NMIs on nes (chains any vector hook already set). Call after nes_power / screen_attach; safe to call
 * again after a power cycle (it does not chain to itself). */
void lagspr_attach(Nes *nes, Screen *scr);
/* 1 if the bank / PC an NMI interrupted are inside the game's sprite-table build (exposed for tests). */
int lagspr_in_build(uint8_t bank, uint16_t pc);

#endif
