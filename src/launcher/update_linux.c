/* Linux portable install. Called once from the main thread AFTER the worker, UI and SDL
 * have stopped. No generated shell, PID polling or copy over a running executable.
 * The verified archive was extracted into a private directory on the target filesystem.
 * Each exchange leaves the original at the corresponding staging path until restart. */
#define _GNU_SOURCE
#include "update_linux.h"
#include <errno.h>
#include <fcntl.h>
#include <ftw.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

enum {
    LN_NONE = 0,
    LN_DIR_CREATED,
    LN_EXCHANGED,
    LN_BACKED_UP,
    LN_BACKUP_INSTALLED,
    LN_NEW_INSTALLED
};

typedef struct Change {
    struct Change *next;
    char *incoming, *installed, *backup;
    int directory, exists, step;
} Change;

/* nftw has no context argument. This shutdown-only transaction is single-threaded. */
static Change *plan, **tail;
static const char *install_dir, *backup_dir;
static size_t prefix;

static int prepare(const char *path, const struct stat *sb, int type, struct FTW *info)
{
    struct stat old;
    const char *name;
    Change *c;
    if (type != FTW_D && (type != FTW_F || !S_ISREG(sb->st_mode)))
        return -1;
    if (!info->level)
        return type == FTW_D ? 0 : -1;
    name = path + prefix;
    c = calloc(1, sizeof *c);
    if (!c)
        return -1;
    *tail = c;
    tail = &c->next;
    c->directory = type == FTW_D;
    c->incoming = strdup(path);
    c->installed = malloc(strlen(install_dir) + strlen(name) + 2);
    c->backup = malloc(strlen(backup_dir) + strlen(name) + 2);
    if (!c->incoming || !c->installed || !c->backup)
        return -1;
    sprintf(c->installed, "%s/%s", install_dir, name);
    sprintf(c->backup, "%s/%s", backup_dir, name);
    c->exists = lstat(c->installed, &old) == 0;
    if (!c->exists)
        return errno == ENOENT ? 0 : -1;
    if (c->directory)
        return S_ISDIR(old.st_mode) ? 0 : -1;
    return S_ISREG(old.st_mode) ? 0 : -1;
}

static void free_changes(Change *c)
{
    while (c) {
        Change *next = c->next;
        free(c->incoming);
        free(c->installed);
        free(c->backup);
        free(c);
        c = next;
    }
}

static int apply_one(Change *c)
{
    if (c->directory) {
        if (c->exists)
            return 0;
        if (mkdir(c->installed, 0755) != 0)
            return -1;
        c->step = LN_DIR_CREATED;
        return 0;
    }
    if (c->exists) {
        if (renameat2(AT_FDCWD, c->incoming, AT_FDCWD, c->installed, RENAME_EXCHANGE) == 0) {
            c->step = LN_EXCHANGED;
            return 0;
        }
        /* Fallback for exFAT / FAT32 / FUSE handheld SD cards where RENAME_EXCHANGE is unsupported. */
        if (errno != EINVAL && errno != ENOSYS && errno != EOPNOTSUPP)
            return -1;
        if (rename(c->installed, c->backup) != 0)
            return -1;
        /* Old copy is now moved to backup; record immediately so fail: rollback always restores it. */
        c->step = LN_BACKED_UP;
        if (rename(c->incoming, c->installed) != 0)
            return -1;
        c->step = LN_BACKUP_INSTALLED;
        return 0;
    }
    if (renameat2(AT_FDCWD, c->incoming, AT_FDCWD, c->installed, RENAME_NOREPLACE) == 0) {
        c->step = LN_NEW_INSTALLED;
        return 0;
    }
    if (errno == EINVAL || errno == ENOSYS || errno == EOPNOTSUPP) {
        if (rename(c->incoming, c->installed) == 0) {
            c->step = LN_NEW_INSTALLED;
            return 0;
        }
    }
    return -1;
}

static int undo_one(const Change *c, int *staging_cleanup_warn)
{
    switch (c->step) {
    case LN_NONE:
        return 0;
    case LN_DIR_CREATED:
        return rmdir(c->installed);
    case LN_EXCHANGED:
        return renameat2(AT_FDCWD, c->incoming, AT_FDCWD, c->installed, RENAME_EXCHANGE);
    case LN_BACKED_UP:
        /* Destination is empty (promotion failed); restore the backed-up original directly. */
        return rename(c->backup, c->installed);
    case LN_BACKUP_INSTALLED: {
        int r_stage = rename(c->installed, c->incoming);
        int r_restore = rename(c->backup, c->installed);
        if (r_restore != 0)
            return -1; /* actual failure to restore the original file */
        if (r_stage != 0 && staging_cleanup_warn)
            *staging_cleanup_warn = 1; /* original restored cleanly; only moving incoming back to stage failed */
        return 0;
    }
    case LN_NEW_INSTALLED:
        if (renameat2(AT_FDCWD, c->installed, AT_FDCWD, c->incoming, RENAME_NOREPLACE) == 0)
            return 0;
        if (errno == EINVAL || errno == ENOSYS || errno == EOPNOTSUPP)
            return rename(c->installed, c->incoming);
        return -1;
    default:
        return -1;
    }
}

static int restart(const char *exe)
{
    pid_t pid = fork();
    if (pid < 0)
        return -1;
    if (pid == 0) {
        execl(exe, exe, (char *)NULL);
        _exit(127);
    }
    /* Catch exec failures, loader errors and immediate crashes. A normal close is fine. */
    for (int i = 0; i < 20; ++i) {
        int status;
        pid_t r;
        usleep(100000);
        do {
            r = waitpid(pid, &status, WNOHANG);
        } while (r < 0 && errno == EINTR);
        if (r != 0)
            return r == pid && WIFEXITED(status) && WEXITSTATUS(status) == 0 ? 0 : -1;
    }
    return 0;
}

static int discard(const char *path, const struct stat *sb, int type, struct FTW *info)
{
    (void)sb;
    (void)type;
    (void)info;
    return remove(path);
}

int update_linux_apply(const char *dir, const char *work)
{
    char payload[PATH_MAX], backup[PATH_MAX], player[PATH_MAX], launcher[PATH_MAX], target[PATH_MAX], log[PATH_MAX];
    const char *error = "Invalid package or incompatible install layout";
    Change *done = NULL;
    FILE *f;
    int rollback_failed = 0;
    struct stat st;
    /* Only operate in the private, direct-child staging folder created for this upgrade. */
    size_t n = strlen(dir);
    if (!n || dir[0] != '/' || strncmp(dir, work, n) ||
        strncmp(work + n, "/.btdd-upgrade-", sizeof "/.btdd-upgrade-" - 1) ||
        strchr(work + n + 1, '/') || lstat(work, &st) || !S_ISDIR(st.st_mode))
        return -1;
    if (snprintf(payload, sizeof payload, "%s/stage/PondToPavement", work) >= (int)sizeof payload ||
        snprintf(backup, sizeof backup, "%s/backup", work) >= (int)sizeof backup ||
        snprintf(player, sizeof player, "%s/btdd_play", payload) >= (int)sizeof player ||
        snprintf(launcher, sizeof launcher, "%s/PondToPavement", payload) >= (int)sizeof launcher ||
        snprintf(target, sizeof target, "%s/PondToPavement", dir) >= (int)sizeof target ||
        snprintf(log, sizeof log, "%s/apply_failed.log", work) >= (int)sizeof log)
        return -1;
    install_dir = dir;
    backup_dir = backup;
    prefix = strlen(payload) + 1;
    plan = NULL;
    tail = &plan;
    if (nftw(payload, prepare, 16, FTW_PHYS) != 0 ||
        lstat(launcher, &st) || !S_ISREG(st.st_mode) || !st.st_size ||
        lstat(player, &st) || !S_ISREG(st.st_mode) || !st.st_size)
        goto fail;
    if (mkdir(backup, 0700) != 0 && errno != EEXIST)
        goto fail;
    for (Change *c = plan; c; c = c->next) {
        if (c->directory && mkdir(c->backup, 0700) != 0 && errno != EEXIST)
            goto fail;
    }
    error = "Could not prepare executable permissions";
    if (chmod(launcher, 0755) || chmod(player, 0755) || access(launcher, X_OK) || access(player, X_OK))
        goto fail;
    {
        char runsh[PATH_MAX];
        if (snprintf(runsh, sizeof runsh, "%s/run-btdd.sh", payload) < (int)sizeof runsh &&
            lstat(runsh, &st) == 0 && S_ISREG(st.st_mode)) {
            if (chmod(runsh, 0755) != 0)
                goto fail;
        }
    }
    error = "Install failed while replacing files";
    while (plan) {
        Change *c = plan;
        plan = c->next;
        c->next = NULL;
        if (apply_one(c) != 0) {
            if (c->step != LN_NONE) {
                /* Partially mutated entry (e.g. LN_BACKED_UP): include in rollback! */
                c->next = done;
                done = c;
            } else {
                c->next = plan;
                plan = c;
            }
            goto fail;
        }
        c->next = done;
        done = c;
    }
    error = "Updated launcher failed to start";
    if (restart(target))
        goto fail;
    free_changes(done);
    if (nftw(work, discard, 16, FTW_DEPTH | FTW_PHYS))
        fprintf(stderr, "Update installed, could not clean %s\n", work);
    return 0;

fail: {
    char failed_info[PATH_MAX * 2 + 64];
    int staging_warn = 0;
    failed_info[0] = 0;
    for (Change *c = done; c; c = c->next) {
        if (undo_one(c, &staging_warn) != 0) {
            rollback_failed = 1;
            if (!failed_info[0]) {
                snprintf(failed_info, sizeof failed_info, "Failed to restore %s (backup: %s)", c->installed,
                         c->step == LN_BACKED_UP || c->step == LN_BACKUP_INSTALLED ? c->backup : c->incoming);
            }
        }
    }
    free_changes(done);
    free_changes(plan);
    f = fopen(log, "w");
    if (f) {
        fprintf(f, "%s\n%s\n", error,
                rollback_failed ? "Rollback incomplete, keep this folder for recovery"
                                : "Previous installation preserved");
        if (staging_warn && !rollback_failed)
            fprintf(f, "Note: staging copy cleanup was incomplete, but original files were restored.\n");
        if (failed_info[0])
            fprintf(f, "%s\n", failed_info);
        fclose(f);
    }
    fprintf(stderr, "%s. See %s\n", error, log);
    return -1;
}
}
