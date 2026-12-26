/* Internal M15 C game-engine routine contract (compatible with M6 lifted routines). */
#ifndef BTDD_M15_API_H
#define BTDD_M15_API_H
#include <stdbool.h>
#include <stdint.h>

typedef struct M6 {
    uint8_t a, x, y;
    uint8_t c, z, n, v;
    uint8_t *ram; /* 2 KB NES internal RAM ($0000-$07FF) */
    void *ctx;    /* host Nes* instance */
} M6;

#define RAM(addr) (m->ram[(addr) & 0x7FFu])

uint8_t bus_read(M6 *m, uint16_t addr);
void bus_write(M6 *m, uint16_t addr, uint8_t value);
void far_call(M6 *m, uint8_t bank_index, uint8_t slot);
void jump_to(M6 *m, uint16_t target);
void m6_call(M6 *m, uint16_t addr);
uint8_t m15_get_s(M6 *m);
uint8_t m15_rom_read(M6 *m, uint8_t bank, uint16_t addr);
void m15_delay_cycles(M6 *m, int cycles);
int m15_call_if_watched(M6 *m, uint16_t addr);

#define M15_FLAG_HAS_C         0x01u
#define M15_FLAG_PURE          0x02u
#define M15_FLAG_POLLS_2002    0x04u
#define M15_FLAG_SHELL         0x08u
#define M15_FLAG_LIVE_SAFE     0x10u
#define M15_FLAG_GAMEPLAY_SAFE 0x20u

typedef void (*M15Fn)(M6 *m);

typedef struct M15RoutInfo {
    uint8_t bank;
    uint16_t start;
    uint16_t end;
    uint8_t flags;
    uint16_t est_cycles;
    const char *name;
    M15Fn fn;
} M15RoutInfo;

extern const M15RoutInfo m15_routs[];
extern const int m15_rout_count;
extern const M15RoutInfo m15_extra_hooks[];
extern const int m15_extra_hook_count;

#endif
