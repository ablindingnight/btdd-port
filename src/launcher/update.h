/* Opt-in "Check & Upgrade" (docs/LAUNCHER.md):
 *  - Check: GET https://api.github.com/repos/ablindingnight/btdd-port/releases/latest (once a day if enabled,
 *    or on demand via "CHECK NOW"). Reads tag_name + matching platform asset URL & SHA-256 digest.
 *  - Upgrade (ONLY when the player explicitly clicks "UPGRADE NOW"): downloads from official GitHub hosts,
 *    strictly verifies SHA-256, and cleanly hands off to the installer or portable updater before exiting. */
#ifndef BTDD_LAUNCHER_UPDATE_H
#define BTDD_LAUNCHER_UPDATE_H
#ifndef BTDD_UPDATE_NO_SDL
#include <SDL3/SDL.h>
#endif
#include <stddef.h>
#include <stdint.h>

#define UPDATE_HOST "api.github.com"
#define UPDATE_PATH "/repos/ablindingnight/btdd-port/releases/latest"
#define UPDATE_PAGE "https://github.com/ablindingnight/btdd-port/releases/latest"
#define UPDATE_AGENT "PondToPavement-launcher"

typedef enum UpdatePlatform {
    UPD_PLAT_NONE = 0,
    UPD_PLAT_WIN_SETUP,
    UPD_PLAT_WIN_PORTABLE,
    UPD_PLAT_LINUX_X86_64,
    UPD_PLAT_LINUX_AARCH64,
} UpdatePlatform;

typedef enum UpdatePhase {
    UPD_IDLE = 0,
    UPD_CHECKING, /* background/manual check only */
    UPD_FETCHING, /* explicit upgrade waiting for release metadata */
    UPD_DOWNLOADING,
    UPD_VERIFYING,
    UPD_APPLYING,
    UPD_READY_TO_QUIT,
    UPD_ERROR,
} UpdatePhase;

typedef struct UpdateRelease {
    char tag[32];
    char asset_name[128];
    char asset_url[512];
    char asset_sha256[65]; /* lowercase 64-hex, or "" if only in SHA256SUMS */
    uint64_t asset_size;
    char sums_url[512];    /* fallback SHA256SUMS*.txt URL */
} UpdateRelease;

#ifndef BTDD_UPDATE_NO_SDL
typedef struct Update {
    SDL_Thread *th;
    SDL_Mutex *lock;
    SDL_AtomicInt done;   /* 1 once a check thread finished */
    SDL_AtomicInt cancel; /* 1 to cancel an in-flight download */
    int phase;            /* UpdatePhase */
    int mode;             /* 0 = check, 1 = upgrade */
    int manual;           /* 1 if user clicked CHECK NOW */
    int check_ok;         /* 1 if last check reached GitHub */
    char tag[32];         /* latest release tag, "" on error */
    UpdateRelease rel;    /* parsed asset info for this platform */
    uint64_t bytes_done;
    uint64_t bytes_total;
    char status[160];     /* live status / error message */
    char exe_dir[512];    /* launcher directory (for platform detection & upgrade target) */
#if defined(__linux__) || defined(_WIN32)
    char pending_install[600]; /* published by upgrade worker, consumed only after joining it */
#endif
} Update;
#endif

/* Pure parsing & comparison helpers (unit-tested without network). */
int update_managed_externally(void); /* 1 when launched by RecompLauncher (RECOMPLAUNCHER=1): self-updates disabled */
int update_parse(const char *json, char *tag, size_t len);
int update_parse_release(const char *json, UpdatePlatform plat, UpdateRelease *out);
int update_parse_sha256sums(const char *txt, const char *filename, char hex[65]);
int update_blocks_play(int phase);
int update_newer(const char *theirs, const char *ours);
UpdatePlatform update_detect_platform(const char *exe_dir);

#ifndef BTDD_UPDATE_NO_SDL
/* Lifecycle & background operations. */
void update_init(Update *u, const char *exe_dir);
void update_start(Update *u, int manual);
int update_finished(Update *u);
int update_can_upgrade(const Update *u);
int update_start_upgrade(Update *u); /* returns 0 if started, -1 if unavailable */
void update_snapshot(Update *u, int *phase, uint64_t *done, uint64_t *total, char *status, size_t status_len);
void update_wait(Update *u);
#endif

#endif
