#ifndef BTDD_UPDATE_WIN_H
#define BTDD_UPDATE_WIN_H
#ifdef _WIN32
#include <stddef.h>

/* Optional Win32 filesystem/process hooks for fault-injection tests (NULL uses real Win32 APIs). */
typedef struct UpdateWinOps {
    int (*move_file)(const wchar_t *src, const wchar_t *dst);    /* returns 1 on success, 0 on failure */
    int (*create_dir)(const wchar_t *path);                      /* returns 1 on success, 0 on failure */
    int (*remove_dir)(const wchar_t *path);                      /* returns 1 on success, 0 on failure */
    int (*launch_and_check)(const wchar_t *exe, const wchar_t *dir); /* returns 0 on healthy launch, -1 on failure */
} UpdateWinOps;

/* After launcher shutdown (worker joined, SDL closed, no game running), transactionally install
 * a verified portable update staged in `work` (a direct `.btdd-upgrade-*` child of `dir`).
 * On any failure (locked executable, unavailable backup, mid-copy fault, or early startup crash),
 * rolls back every completed file/directory change in reverse order, records explicit status in
 * `<work>\apply_failed.log`, keeps `<work>` for recovery, and returns -1. */
int update_win_apply(const char *dir_utf8, const char *work_utf8);
int update_win_apply_ops(const char *dir_utf8, const char *work_utf8, const UpdateWinOps *ops);

/* Called on launcher startup to remove completed `.btdd-upgrade-*` staging folders (only those
 * explicitly marked `.btdd_cleanup_ok` with no `apply_failed.log`). */
void update_win_cleanup_stale(const char *exe_dir_utf8);

#endif
#endif
