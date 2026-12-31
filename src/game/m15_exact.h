/* Internal contract for atomic RAM-only leaves. No changes to the save-state layout. */
#ifndef BTDD_M15_EXACT_H
#define BTDD_M15_EXACT_H
#include "m15_api.h"
#include "nes/nes.h"

typedef struct M15Path {
    unsigned cycles, instructions; /* including RTS */
    enum { NZ_LIFT, NZ_A, NZ_X, NZ_Y, NZ_VALUE, NZ_EXACT } nz_source;
    uint8_t nz_value; /* for NZ_EXACT: bit 1 = N, bit 0 = Z */
    int carry, overflow; /* -1 = use the lift's flag */
} M15Path;

int m15_has_contract(const M15RoutInfo *ri);
int m15_has_inline(const M15RoutInfo *ri);
int m15_plan_cost(const Nes *n, const M15RoutInfo *ri, M15Path *path);
int m15_plan(const Nes *n, const M15RoutInfo *ri, M15Path *path);
int m15_exec_inline(Nes *n, const M15RoutInfo *ri);
void m15_register_cont_hooks(uint8_t *hook_pure, uint8_t *hook_all);
int m15_exec_cont(Nes *n, uint16_t pc, int pure_only, const uint8_t *mod_watch_map);
int m15_exec_ram_streamer(Nes *n, uint16_t pc, const uint8_t *mod_watch_map);
void m15_live_out(M6 *m, const M15Path *path);
#endif
