/* "Look for it for me": an opt-in search of the player's common folders for their ROM (first-run screen).
 * Matches by SHA-1 only (the supported USA dump, as .nes or inside a .zip); never downloads or links anything.
 * Runs on its own thread; the screen polls it. */
#ifndef BTDD_LAUNCHER_ROMSCAN_H
#define BTDD_LAUNCHER_ROMSCAN_H
#include <SDL3/SDL.h>

#define ROMSCAN_MAX 4

typedef struct RomScan {
    SDL_AtomicInt state;   /* 0 idle, 1 running, 2 done */
    SDL_AtomicInt checked; /* files looked at so far */
    SDL_AtomicInt cancel;  /* non-zero: stop scan promptly */
    SDL_Mutex *lock;
    char found[ROMSCAN_MAX][1024];
    int n_found;
    char folder[256];      /* the folder being searched now (shown while running) */
    SDL_Thread *thread;
    const char *const *roots; /* tests: search only these folders (NULL = the player's common folders) */
} RomScan;

void romscan_start(RomScan *s);
void romscan_cancel(RomScan *s);
void romscan_wait(RomScan *s);
void romscan_quit(RomScan *s);
/* copies the results; returns the state */
int romscan_get(RomScan *s, char found[ROMSCAN_MAX][1024], int *n, char *folder, size_t flen, int *checked);

#endif
