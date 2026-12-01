/* Mod "lagfix": fix the sprite flicker of lag frames (display mod). When the game's frame work runs long, the NMI
 * copies the sprite table while the game is still rewriting it, and for one frame pieces of sprites show in the
 * wrong place (the original game does this too). With this mod those frames are drawn from the last complete
 * sprite table (src/platform/lagspr.h, screen.c). Emulation is untouched: the PPU still gets the real table, so
 * RAM, timing and netplay are the same with the mod on or off. Off by default (accuracy). */
#include "mods.h"

const ModDef mod_lagfix = {
    "lagfix",
    "Fix sprite flicker on lag frames",
    "on frames where the game was late, show the last complete sprite positions; picture only, game logic untouched",
    MOD_DISPLAY,
    0, 0, 0,
    NULL,
    0,
};
