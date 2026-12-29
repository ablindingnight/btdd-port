/* Mod "lives": start with N lives instead of 3 (stateless logic mod).
 *
 * The game gives a player their starting lives in Bank 6 set_start_lives ($9888-$989B, called with
 * Y = player 0/1 when a player starts or continues; $9898 executes `sta player_lives,y`, followed by
 * `rts` at $989B). Hooking $989B with MOD_BEFORE overrides player_lives,y right before return with
 * zero mid-subroutine pending[] state (100% rollback/rewind safe). */
#include "mods.h"

#define PLAYER_LIVES 0x0011 /* player_lives (meta/btdd.meta), one byte per player */

static void set_lives(Nes *nes, Cpu *cpu, int value)
{
    nes->ram[PLAYER_LIVES + (cpu->y & 1)] = (uint8_t)value;
}

static const ModHook hooks[] = {
    {6, 0x989B, MOD_BEFORE, set_lives, 0},
};

const ModDef mod_lives = {
    "lives",
    "Starting lives",
    "start (and continue) with N lives instead of 3 (1-9)",
    MOD_LOGIC,
    5, 1, 9,
    hooks,
    (int)(sizeof hooks / sizeof hooks[0]),
};
