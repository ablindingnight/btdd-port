/* M15 standalone native C game engine public API (Pond to Pavement).
 *
 * Compiles all 8 PRG banks of verified C routines directly into the game executable with zero ROM data
 * (graphics, music, text, and tables are read from the player's own ROM at run time). */
#ifndef BTDD_M15_H
#define BTDD_M15_H
#include "nes/nes.h"
#include <stdint.h>

/* Attach / detach the native M15 C engine on a Nes instance (safe across multiple Nes instances,
 * M8 save states/rewind, M7 mods, M10 HD packs, and M13 rollback netplay). */
void m15_attach(Nes *nes);
void m15_detach(Nes *nes);
int m15_is_attached(const Nes *nes);

/* Modes: 0 = pure/RAM-only C routines (safe exact timing), 1 = all non-polling C routines (default live play). */
void m15_set_mode(int mode);
/* Optional 64 KB watch map of addresses owned by active M7 logic mods (M15 defers C->C calls on non-zero entries). */
void m15_set_mod_watch(const uint8_t *pc_map);

/* Introspection / telemetry for launcher, tests, and HUD/logs. */
int m15_routine_count(void);
int m15_total_routines(void);
int m15_pure_count(void);
void m15_get_stats(uint64_t *c_calls, uint64_t *far_calls);
void m15_reset_stats(void);

#endif
