/* Transactional Windows portable installer. Runs on the main thread AFTER the upgrade worker
 * has joined, SDL has shut down, and no child game process is active.
 *
 * Uses native UTF-16 Win32 APIs (MoveFileExW / CreateDirectoryW / CreateProcessW) with zero
 * cmd.exe, zero batch escaping, and zero robocopy. Because Windows permits same-volume renames
 * of running executables, every replaced file (including PondToPavement.exe and btdd_play.exe)
 * is first moved into `<work>\backup\` before its replacement is moved into place; any failure
 * (locked file, unavailable backup, partial asset error, or failed 2-second startup check)
 * reverses every completed step in reverse order and exits nonzero while preserving `<work>`. */
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "update_win.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    STEP_NONE = 0,
    STEP_DIR_CREATED = 1,
    STEP_BACKED_UP = 2,
    STEP_INSTALLED = 3
};

typedef struct WinChange {
    struct WinChange *next;
    wchar_t *incoming;
    wchar_t *installed;
    wchar_t *backup;
    int is_dir;
    int exists;
    int step;
} WinChange;

static int default_move_file(const wchar_t *src, const wchar_t *dst)
{
    return MoveFileExW(src, dst, 0) != 0;
}

static int default_create_dir(const wchar_t *path)
{
    return CreateDirectoryW(path, NULL) != 0;
}

static int default_remove_dir(const wchar_t *path)
{
    return RemoveDirectoryW(path) != 0;
}

static int default_launch_and_check(const wchar_t *exe, const wchar_t *dir)
{
    STARTUPINFOW si;
    PROCESS_INFORMATION pi;
    DWORD wr, code = 1;
    wchar_t *cmd;
    size_t clen = wcslen(exe) + 3;
    memset(&si, 0, sizeof si);
    memset(&pi, 0, sizeof pi);
    si.cb = sizeof si;
    cmd = (wchar_t *)malloc(clen * sizeof(wchar_t));
    if (!cmd)
        return -1;
    _snwprintf_s(cmd, clen, _TRUNCATE, L"\"%s\"", exe);
    if (!CreateProcessW(exe, cmd, NULL, NULL, FALSE, 0, NULL, dir, &si, &pi)) {
        free(cmd);
        return -1;
    }
    free(cmd);
    /* Catch loader errors and immediate crashes within 2 seconds; clean exit 0 is also OK. */
    wr = WaitForSingleObject(pi.hProcess, 2000);
    if (wr == WAIT_TIMEOUT) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
        return 0;
    }
    if (wr == WAIT_OBJECT_0 && GetExitCodeProcess(pi.hProcess, &code) && code == 0) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
        return 0;
    }
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return -1;
}

static int utf8_to_wide(const char *s, wchar_t *out, int cap)
{
    int n;
    if (!s || !s[0] || !out || cap <= 1)
        return 0;
    n = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s, -1, out, cap);
    if (n <= 0 || n >= cap)
        return 0;
    /* Normalize forward slashes to backslashes for consistent Win32 prefix checks. */
    for (int i = 0; out[i]; i++)
        if (out[i] == L'/')
            out[i] = L'\\';
    while (n > 2 && out[n - 2] == L'\\' && !(n == 4 && out[1] == L':')) {
        out[n - 2] = 0;
        n--;
    }
    return 1;
}

static wchar_t *join_w(const wchar_t *a, const wchar_t *b)
{
    size_t la = wcslen(a), lb = wcslen(b);
    wchar_t *p = (wchar_t *)malloc((la + lb + 2) * sizeof(wchar_t));
    if (!p)
        return NULL;
    memcpy(p, a, la * sizeof(wchar_t));
    p[la] = L'\\';
    memcpy(p + la + 1, b, (lb + 1) * sizeof(wchar_t));
    return p;
}

static int is_reparse(DWORD attr)
{
    return attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_REPARSE_POINT) != 0;
}

static int is_nonempty_regular(const wchar_t *path)
{
    WIN32_FILE_ATTRIBUTE_DATA data;
    if (!GetFileAttributesExW(path, GetFileExInfoStandard, &data))
        return 0;
    if ((data.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) != 0)
        return 0;
    return data.nFileSizeHigh != 0 || data.nFileSizeLow != 0;
}

static void free_changes(WinChange *c)
{
    while (c) {
        WinChange *next = c->next;
        free(c->incoming);
        free(c->installed);
        free(c->backup);
        free(c);
        c = next;
    }
}

static int walk_payload(const wchar_t *pay_root, const wchar_t *dst_root, const wchar_t *bak_root,
                        const wchar_t *rel, WinChange ***tail, int depth)
{
    wchar_t *dir_in = rel[0] ? join_w(pay_root, rel) : _wcsdup(pay_root);
    wchar_t *pat;
    WIN32_FIND_DATAW fd;
    HANDLE h;

    if (!dir_in || depth > 16) {
        free(dir_in);
        return -1;
    }
    pat = join_w(dir_in, L"*");
    free(dir_in);
    if (!pat)
        return -1;

    h = FindFirstFileW(pat, &fd);
    free(pat);
    if (h == INVALID_HANDLE_VALUE)
        return -1;

    do {
        wchar_t *child_rel;
        WinChange *c;
        DWORD old_attr;
        if (!wcscmp(fd.cFileName, L".") || !wcscmp(fd.cFileName, L".."))
            continue;
        if (is_reparse(fd.dwFileAttributes)) {
            FindClose(h);
            return -1;
        }
        child_rel = rel[0] ? join_w(rel, fd.cFileName) : _wcsdup(fd.cFileName);
        if (!child_rel) {
            FindClose(h);
            return -1;
        }
        c = (WinChange *)calloc(1, sizeof *c);
        if (!c) {
            free(child_rel);
            FindClose(h);
            return -1;
        }
        c->is_dir = (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        c->incoming = join_w(pay_root, child_rel);
        c->installed = join_w(dst_root, child_rel);
        c->backup = join_w(bak_root, child_rel);
        if (!c->incoming || !c->installed || !c->backup) {
            free(child_rel);
            free_changes(c);
            FindClose(h);
            return -1;
        }
        old_attr = GetFileAttributesW(c->installed);
        if (old_attr == INVALID_FILE_ATTRIBUTES) {
            DWORD err = GetLastError();
            if (err != ERROR_FILE_NOT_FOUND && err != ERROR_PATH_NOT_FOUND) {
                free(child_rel);
                free_changes(c);
                FindClose(h);
                return -1;
            }
            c->exists = 0;
        } else {
            if (is_reparse(old_attr)) {
                free(child_rel);
                free_changes(c);
                FindClose(h);
                return -1;
            }
            if (c->is_dir != ((old_attr & FILE_ATTRIBUTE_DIRECTORY) != 0)) {
                free(child_rel);
                free_changes(c);
                FindClose(h);
                return -1;
            }
            c->exists = 1;
        }
        **tail = c;
        *tail = &c->next;

        if (c->is_dir) {
            int rc = walk_payload(pay_root, dst_root, bak_root, child_rel, tail, depth + 1);
            free(child_rel);
            if (rc != 0) {
                FindClose(h);
                return -1;
            }
        } else {
            free(child_rel);
        }
    } while (FindNextFileW(h, &fd));

    /* An interrupted scan is a partial plan. Abort before moving any files. */
    if (GetLastError() != ERROR_NO_MORE_FILES) {
        FindClose(h);
        return -1;
    }
    FindClose(h);
    return 0;
}

static void remove_tree_best_effort(const wchar_t *root, int depth)
{
    wchar_t *pat;
    WIN32_FIND_DATAW fd;
    HANDLE h;
    if (!root || depth > 16)
        return;
    pat = join_w(root, L"*");
    if (!pat)
        return;
    h = FindFirstFileW(pat, &fd);
    free(pat);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            wchar_t *child;
            if (!wcscmp(fd.cFileName, L".") || !wcscmp(fd.cFileName, L".."))
                continue;
            child = join_w(root, fd.cFileName);
            if (!child)
                continue;
            if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && !is_reparse(fd.dwFileAttributes)) {
                remove_tree_best_effort(child, depth + 1);
                RemoveDirectoryW(child);
            } else {
                SetFileAttributesW(child, FILE_ATTRIBUTE_NORMAL);
                DeleteFileW(child);
            }
            free(child);
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
    RemoveDirectoryW(root);
}

static void write_marker(const wchar_t *path, const char *text)
{
    FILE *f = _wfopen(path, L"wb");
    if (f) {
        if (text && text[0])
            fputs(text, f);
        fclose(f);
    }
}

int update_win_apply_ops(const char *dir_utf8, const char *work_utf8, const UpdateWinOps *ops_in)
{
    UpdateWinOps ops;
    wchar_t dir[1024], work[1024];
    wchar_t *payload = NULL, *backup = NULL, *launcher_in = NULL, *player_in = NULL;
    wchar_t *target = NULL, *log_path = NULL, *ok_marker = NULL;
    const char *error = "Invalid package or incompatible install layout";
    WinChange *plan = NULL, **tail = &plan, *done = NULL;
    int rollback_failed = 0;
    DWORD work_attr;
    size_t dlen;

    ops.move_file = (ops_in && ops_in->move_file) ? ops_in->move_file : default_move_file;
    ops.create_dir = (ops_in && ops_in->create_dir) ? ops_in->create_dir : default_create_dir;
    ops.remove_dir = (ops_in && ops_in->remove_dir) ? ops_in->remove_dir : default_remove_dir;
    ops.launch_and_check =
        (ops_in && ops_in->launch_and_check) ? ops_in->launch_and_check : default_launch_and_check;

    if (!utf8_to_wide(dir_utf8, dir, (int)(sizeof dir / sizeof dir[0])) ||
        !utf8_to_wide(work_utf8, work, (int)(sizeof work / sizeof work[0])))
        return -1;

    /* Restrict operations strictly to a direct `.btdd-upgrade-*` child directory of `dir`. */
    dlen = wcslen(dir);
    if (!dlen || _wcsnicmp(dir, work, dlen) != 0 ||
        wcsncmp(work + dlen, L"\\.btdd-upgrade-", 15) != 0 ||
        wcschr(work + dlen + 1, L'\\') != NULL)
        return -1;

    work_attr = GetFileAttributesW(work);
    if (work_attr == INVALID_FILE_ATTRIBUTES || !(work_attr & FILE_ATTRIBUTE_DIRECTORY) || is_reparse(work_attr))
        return -1;

    payload = join_w(work, L"stage\\PondToPavement");
    backup = join_w(work, L"backup");
    target = join_w(dir, L"PondToPavement.exe");
    log_path = join_w(work, L"apply_failed.log");
    ok_marker = join_w(work, L".btdd_cleanup_ok");
    if (!payload || !backup || !target || !log_path || !ok_marker)
        goto fail;

    launcher_in = join_w(payload, L"PondToPavement.exe");
    player_in = join_w(payload, L"btdd_play.exe");
    if (!launcher_in || !player_in)
        goto fail;

    /* Validate executables & plan all file operations BEFORE modifying anything in `dir`. */
    if (!is_nonempty_regular(launcher_in) || !is_nonempty_regular(player_in) ||
        walk_payload(payload, dir, backup, L"", &tail, 0) != 0)
        goto fail;

    /* Backup directory creation is mandatory: abort before the first write if unavailable. */
    error = "Could not create mandatory backup directory";
    if (!ops.create_dir(backup))
        goto fail;
    for (WinChange *c = plan; c; c = c->next) {
        if (c->is_dir && !ops.create_dir(c->backup))
            goto fail;
    }

    /* Execute transactional move-to-backup then move-new-into-place for every entry. */
    error = "Install failed (locked file or write error)";
    while (plan) {
        WinChange *c = plan;
        plan = c->next;
        c->next = NULL;
        if (c->is_dir) {
            if (!c->exists) {
                if (!ops.create_dir(c->installed)) {
                    c->next = plan;
                    plan = c;
                    goto fail;
                }
                c->step = STEP_DIR_CREATED;
            }
            c->next = done;
            done = c;
        } else if (c->exists) {
            if (!ops.move_file(c->installed, c->backup)) {
                c->next = plan;
                plan = c;
                goto fail;
            }
            c->step = STEP_BACKED_UP;
            c->next = done;
            done = c;
            if (!ops.move_file(c->incoming, c->installed))
                goto fail;
            c->step = STEP_INSTALLED;
        } else {
            if (!ops.move_file(c->incoming, c->installed)) {
                c->next = plan;
                plan = c;
                goto fail;
            }
            c->step = STEP_INSTALLED;
            c->next = done;
            done = c;
        }
    }

    /* Verify the updated launcher starts cleanly before declaring success. */
    error = "Updated launcher failed to start";
    if (ops.launch_and_check(target, dir) != 0)
        goto fail;

    /* Success: mark `<work>` safe for startup cleanup and remove everything not currently locked. */
    write_marker(ok_marker, "ok\n");
    free_changes(done);
    remove_tree_best_effort(payload, 0);
    remove_tree_best_effort(backup, 0);
    free(payload);
    free(backup);
    free(launcher_in);
    free(player_in);
    free(target);
    free(log_path);
    free(ok_marker);
    return 0;

fail:
    /* Reverse every completed operation in strict LIFO order. */
    for (WinChange *c = done; c; c = c->next) {
        if (c->is_dir) {
            if (c->step == STEP_DIR_CREATED && !ops.remove_dir(c->installed))
                rollback_failed = 1;
        } else {
            if (c->step == STEP_INSTALLED && !ops.move_file(c->installed, c->incoming))
                rollback_failed = 1;
            if (c->exists && (c->step == STEP_BACKED_UP || c->step == STEP_INSTALLED)) {
                if (!ops.move_file(c->backup, c->installed))
                    rollback_failed = 1;
            }
        }
    }
    free_changes(done);
    free_changes(plan);
    if (log_path) {
        char msg[320];
        snprintf(msg, sizeof msg, "%s\r\n%s\r\n", error,
                 rollback_failed ? "Rollback incomplete, keep this folder for recovery"
                                 : "Previous installation preserved");
        write_marker(log_path, msg);
    }
    free(payload);
    free(backup);
    free(launcher_in);
    free(player_in);
    free(target);
    free(log_path);
    free(ok_marker);
    return -1;
}

int update_win_apply(const char *dir_utf8, const char *work_utf8)
{
    return update_win_apply_ops(dir_utf8, work_utf8, NULL);
}

void update_win_cleanup_stale(const char *exe_dir_utf8)
{
    wchar_t dir[1024];
    wchar_t *pat;
    WIN32_FIND_DATAW fd;
    HANDLE h;

    if (!utf8_to_wide(exe_dir_utf8, dir, (int)(sizeof dir / sizeof dir[0])))
        return;
    pat = join_w(dir, L".btdd-upgrade-*");
    if (!pat)
        return;
    h = FindFirstFileW(pat, &fd);
    free(pat);
    if (h == INVALID_HANDLE_VALUE)
        return;

    do {
        wchar_t *sub, *ok_m, *fail_m;
        if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || is_reparse(fd.dwFileAttributes))
            continue;
        sub = join_w(dir, fd.cFileName);
        if (!sub)
            continue;
        ok_m = join_w(sub, L".btdd_cleanup_ok");
        fail_m = join_w(sub, L"apply_failed.log");
        /* Only clean up folders that completed cleanly; never delete failed recovery folders. */
        if (ok_m && fail_m && GetFileAttributesW(ok_m) != INVALID_FILE_ATTRIBUTES &&
            GetFileAttributesW(fail_m) == INVALID_FILE_ATTRIBUTES)
            remove_tree_best_effort(sub, 0);
        free(ok_m);
        free(fail_m);
        free(sub);
    } while (FindNextFileW(h, &fd));

    FindClose(h);
}
#endif
