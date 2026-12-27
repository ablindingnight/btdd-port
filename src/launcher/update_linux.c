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

typedef struct Change {
    struct Change *next;
    char *incoming, *installed, *backup;
    int directory, exists, used_backup;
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

static int change_one(Change *c, int undo)
{
    if (c->directory) {
        if (c->exists)
            return 0;
        return undo ? rmdir(c->installed) : mkdir(c->installed, 0755);
    }
    if (c->exists) {
        if (!undo) {
            if (renameat2(AT_FDCWD, c->incoming, AT_FDCWD, c->installed, RENAME_EXCHANGE) == 0)
                return 0;
            /* Fallback for exFAT / FAT32 / FUSE handheld SD cards where RENAME_EXCHANGE is unsupported. */
            if (errno != EINVAL && errno != ENOSYS && errno != EOPNOTSUPP)
                return -1;
            if (rename(c->installed, c->backup) != 0)
                return -1;
            if (rename(c->incoming, c->installed) != 0) {
                (void)rename(c->backup, c->installed);
                return -1;
            }
            c->used_backup = 1;
            return 0;
        }
        if (c->used_backup) {
            int r1 = rename(c->installed, c->incoming);
            int r2 = rename(c->backup, c->installed);
            return (r1 == 0 && r2 == 0) ? 0 : -1;
        }
        return renameat2(AT_FDCWD, c->incoming, AT_FDCWD, c->installed, RENAME_EXCHANGE);
    }
    if (renameat2(AT_FDCWD, undo ? c->installed : c->incoming, AT_FDCWD,
                  undo ? c->incoming : c->installed, RENAME_NOREPLACE) == 0)
        return 0;
    if (errno == EINVAL || errno == ENOSYS || errno == EOPNOTSUPP)
        return rename(undo ? c->installed : c->incoming, undo ? c->incoming : c->installed);
    return -1;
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
    error = "Install failed (filesystem must support atomic rename exchange)";
    while (plan) {
        Change *c = plan;
        if (change_one(c, 0))
            goto fail;
        plan = c->next;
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

fail:
    for (Change *c = done; c; c = c->next)
        if (change_one(c, 1))
            rollback_failed = 1;
    free_changes(done);
    free_changes(plan);
    f = fopen(log, "w");
    if (f) {
        fprintf(f, "%s\n%s\n", error,
                rollback_failed ? "Rollback incomplete, keep this folder for recovery"
                                : "Previous installation preserved");
        fclose(f);
    }
    fprintf(stderr, "%s. See %s\n", error, log);
    return -1;
}
