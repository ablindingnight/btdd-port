/* Opt-in "new version available" check (docs/LAUNCHER.md): at most once a day, one GET of the latest GitHub release;
 * only its tag is read. Nothing is ever downloaded or installed; errors and no network mean silence. */
#ifndef BTDD_LAUNCHER_UPDATE_H
#define BTDD_LAUNCHER_UPDATE_H
#include <SDL3/SDL.h>
#include <stddef.h>

#define UPDATE_HOST "api.github.com"
#define UPDATE_PATH "/repos/ablindingnight/btdd-port/releases/latest"
#define UPDATE_PAGE "https://github.com/ablindingnight/btdd-port/releases/latest"
#define UPDATE_AGENT "PondToPavement-launcher"

typedef struct Update {
    SDL_Thread *th;
    SDL_AtomicInt done; /* 1 once the thread has finished (result in tag) */
    char tag[32];       /* the latest release's tag, "" on any error */
} Update;

int update_parse(const char *json, char *tag, size_t len); /* tag_name of a release JSON; 0 = found */
int update_newer(const char *theirs, const char *ours);    /* 1 if version theirs > ours ("v0.2.0" > "0.1.0") */
void update_start(Update *u);                              /* background GET; no-op while one runs */
int update_finished(Update *u);                            /* 1 once, when the result is in u->tag */
void update_wait(Update *u);

#endif
