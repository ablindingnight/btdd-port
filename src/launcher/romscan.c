#include "romscan.h"
#include "romcheck.h"
#include "rom/rom.h"
#include <stdio.h>
#include <string.h>

#define ENUM_GO_ON ((SDL_EnumerationResult)0) /* SDL: keep enumerating */
#define MAX_DEPTH 5
#define MAX_FILES 80000
#define MAX_MS 25000

typedef struct Walk {
    RomScan *s;
    int depth;
    Uint64 t0;
} Walk;

static int stop_now(Walk *w)
{
    return SDL_GetAtomicInt(&w->s->cancel) != 0 || w->s->n_found >= ROMSCAN_MAX ||
           SDL_GetAtomicInt(&w->s->checked) > MAX_FILES || SDL_GetTicks() - w->t0 > MAX_MS;
}

static int ends_with(const char *n, const char *ext)
{
    size_t a = strlen(n), b = strlen(ext);
    return a > b && !SDL_strcasecmp(n + a - b, ext);
}

static void found(RomScan *s, const char *path)
{
    int i;
    SDL_LockMutex(s->lock);
    for (i = 0; i < s->n_found; i++)
        if (!SDL_strcasecmp(s->found[i], path))
            break;
    if (i == s->n_found && s->n_found < ROMSCAN_MAX)
        snprintf(s->found[s->n_found++], sizeof s->found[0], "%s", path);
    SDL_UnlockMutex(s->lock);
}

static SDL_EnumerationResult SDLCALL visit(void *ud, const char *dir, const char *name)
{
    Walk *w = (Walk *)ud;
    char p[1400];
    SDL_PathInfo pi;
    if (stop_now(w))
        return SDL_ENUM_SUCCESS;
    if (name[0] == '.' || !SDL_strcasecmp(name, "AppData") || !SDL_strcasecmp(name, "node_modules") ||
        !SDL_strcasecmp(name, "$Recycle.Bin"))
        return ENUM_GO_ON;
    snprintf(p, sizeof p, "%s%s", dir, name);
    if (!SDL_GetPathInfo(p, &pi))
        return ENUM_GO_ON;
    SDL_AddAtomicInt(&w->s->checked, 1);
    if (pi.type == SDL_PATHTYPE_DIRECTORY) {
        if (w->depth < MAX_DEPTH) {
            w->depth++;
            SDL_EnumerateDirectory(p, visit, w);
            w->depth--;
        }
    } else if (pi.type == SDL_PATHTYPE_FILE) {
        /* only files that can be the game: the exact .nes size, or a small .zip; then the SHA-1 decides */
        if ((ends_with(name, ".nes") && pi.size == ROM_FILE_BYTES) || (ends_with(name, ".zip") && pi.size < 4u << 20))
            if (romcheck_file(p, NULL, 0, NULL, 0) == RC_OK)
                found(w->s, p);
    }
    return ENUM_GO_ON;
}

static int SDLCALL scan_thread(void *ud)
{
    RomScan *s = (RomScan *)ud;
#ifdef _WIN32
    static const char *const sub[] = {"Downloads", "Desktop", "Documents", "OneDrive\\Desktop", "OneDrive\\Documents",
                                      "Games", "ROMs", "roms", "Emulation", "Emulators", NULL};
    static const char *const drives[] = {"C:\\ROMs", "C:\\Games", "C:\\Emulation", "C:\\Emulators",
                                         "C:\\RetroArch-Win64\\roms", NULL};
#else
    static const char *const sub[] = {"Downloads", "Desktop", "Documents", "Games", "ROMs", "roms", "Emulation",
                                      "Emulation/roms/nes", "Emulators", NULL};
    static const char *const drives[] = {"/userdata/roms/nes", "/userdata/roms/ports",
                                         "/run/media/mmcblk0p1/Emulation/roms/nes", NULL};
#endif
    char roots[24][600];
    int n = 0, i;
    Walk w;
    if (s->roots) {
        for (i = 0; s->roots[i] && n < 24; i++)
            snprintf(roots[n++], sizeof roots[0], "%s", s->roots[i]);
    } else {
        const char *home = SDL_getenv("USERPROFILE");
        if (!home)
            home = SDL_getenv("HOME");
        for (i = 0; home && sub[i] && n < 24; i++)
#ifdef _WIN32
            snprintf(roots[n++], sizeof roots[0], "%s\\%s", home, sub[i]);
#else
            snprintf(roots[n++], sizeof roots[0], "%s/%s", home, sub[i]);
#endif
        for (i = 0; drives[i] && n < 24; i++)
            snprintf(roots[n++], sizeof roots[0], "%s", drives[i]);
    }
    w.s = s;
    w.depth = 0;
    w.t0 = SDL_GetTicks();
    for (i = 0; i < n && !stop_now(&w); i++) {
        SDL_PathInfo pi;
        if (!SDL_GetPathInfo(roots[i], &pi) || pi.type != SDL_PATHTYPE_DIRECTORY)
            continue;
        SDL_LockMutex(s->lock);
        snprintf(s->folder, sizeof s->folder, "%s", roots[i]);
        SDL_UnlockMutex(s->lock);
        SDL_EnumerateDirectory(roots[i], visit, &w);
    }
    SDL_SetAtomicInt(&s->state, 2);
    return 0;
}

void romscan_start(RomScan *s)
{
    if (SDL_GetAtomicInt(&s->state) == 1)
        return;
    romscan_wait(s);
    if (!s->lock)
        s->lock = SDL_CreateMutex();
    s->n_found = 0;
    s->folder[0] = 0;
    SDL_SetAtomicInt(&s->checked, 0);
    SDL_SetAtomicInt(&s->cancel, 0);
    SDL_SetAtomicInt(&s->state, 1);
    s->thread = SDL_CreateThread(scan_thread, "rom scan", s);
    if (!s->thread)
        SDL_SetAtomicInt(&s->state, 2);
}

void romscan_cancel(RomScan *s)
{
    SDL_SetAtomicInt(&s->cancel, 1);
}

void romscan_wait(RomScan *s)
{
    if (s->thread) {
        SDL_WaitThread(s->thread, NULL);
        s->thread = NULL;
    }
}

void romscan_quit(RomScan *s)
{
    romscan_cancel(s);
    romscan_wait(s);
    if (s->lock) {
        SDL_DestroyMutex(s->lock);
        s->lock = NULL;
    }
}

int romscan_get(RomScan *s, char out[ROMSCAN_MAX][1024], int *n, char *folder, size_t flen, int *checked)
{
    int i, st = SDL_GetAtomicInt(&s->state);
    if (!s->lock) {
        *n = 0;
        return st;
    }
    SDL_LockMutex(s->lock);
    *n = s->n_found;
    for (i = 0; i < s->n_found; i++)
        memcpy(out[i], s->found[i], sizeof out[0]);
    if (folder)
        snprintf(folder, flen, "%s", s->folder);
    SDL_UnlockMutex(s->lock);
    if (checked)
        *checked = SDL_GetAtomicInt(&s->checked);
    return st;
}
