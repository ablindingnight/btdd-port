"""Windows portable updater transactional rollback verification (real NTFS + Win32 locks + fault injection)."""
from pathlib import Path
import ctypes
import os
import shutil
import subprocess
import sys
import tempfile

REPO = Path(__file__).resolve().parents[2]

HARNESS = r"""
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "update_win.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int move_op, fail_move_at, fail_restore_at, restore_op, sim_startup_rc;
static wchar_t started_marker[1024];

static int hook_move(const wchar_t *src, const wchar_t *dst)
{
    int is_restore = (wcsstr(src, L"\\backup\\") != NULL) || (wcsstr(dst, L"\\stage\\") != NULL);
    if (is_restore) {
        if (++restore_op == fail_restore_at) {
            SetLastError(ERROR_ACCESS_DENIED);
            return 0;
        }
    } else {
        if (++move_op == fail_move_at) {
            SetLastError(ERROR_DISK_FULL);
            return 0;
        }
    }
    return MoveFileExW(src, dst, 0) != 0;
}

static int hook_launch(const wchar_t *exe, const wchar_t *dir)
{
    (void)exe;
    (void)dir;
    if (sim_startup_rc != 0)
        return -1;
    if (started_marker[0]) {
        FILE *f = _wfopen(started_marker, L"wb");
        if (f) {
            fputs("started\n", f);
            fclose(f);
        }
    }
    return 0;
}

static void to_utf8(const wchar_t *ws, char *out, int cap)
{
    if (!ws || WideCharToMultiByte(CP_UTF8, 0, ws, -1, out, cap, NULL, NULL) <= 0)
        out[0] = 0;
}

int wmain(int argc, wchar_t **argv)
{
    UpdateWinOps ops;
    char arg1[1024], arg2[1024];
    if (argc < 3)
        return 2;
    to_utf8(argv[1], arg1, (int)sizeof arg1);
    to_utf8(argv[2], arg2, (int)sizeof arg2);
    if (!strcmp(arg1, "--cleanup")) {
        update_win_cleanup_stale(arg2);
        return 0;
    }
    if (argc < 6)
        return 2;
    fail_move_at = _wtoi(argv[3]);
    fail_restore_at = _wtoi(argv[4]);
    sim_startup_rc = _wtoi(argv[5]);
    if (argc >= 7)
        wcsncpy(started_marker, argv[6], 1023);
    memset(&ops, 0, sizeof ops);
    ops.move_file = hook_move;
    ops.launch_and_check = hook_launch;
    return update_win_apply_ops(arg1, arg2, &ops) == 0 ? 0 : 1;
}
"""


def write_file(path: Path, text: str):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text, encoding="utf-8")


def lock_file_read_only(path: Path):
    """Open file with GENERIC_READ + FILE_SHARE_READ (NO FILE_SHARE_DELETE) — reproduces Codex's lock."""
    k32 = ctypes.WinDLL("kernel32", use_last_error=True)
    k32.CreateFileW.restype = ctypes.c_void_p
    GENERIC_READ = 0x80000000
    FILE_SHARE_READ = 0x00000001
    OPEN_EXISTING = 3
    h = k32.CreateFileW(str(path), GENERIC_READ, FILE_SHARE_READ, None, OPEN_EXISTING, 0, None)
    if h in (None, ctypes.c_void_p(-1).value, -1):
        raise OSError(f"CreateFileW failed for {path}: {ctypes.get_last_error()}")
    return k32, h


def snapshot_tree(root: Path, skip_prefix=".btdd-upgrade-"):
    snap = {}
    for p in sorted(root.rglob("*")):
        rel = p.relative_to(root).as_posix()
        if rel.startswith(skip_prefix):
            continue
        if p.is_file():
            snap[rel] = p.read_text(encoding="utf-8")
    return snap


def run_case(helper: Path, name: str, fail_move=0, fail_restore=0, startup_rc=0, lock_target=None,
             block_backup=False, drop_player=False, expect_ok=False, expect_incomplete=False, subdir=""):
    # Exercise spaces, apostrophe, ampersand, percent signs, and exclamation mark in directory path
    with tempfile.TemporaryDirectory(prefix="Pond's & %100% ! test ") as tmp:
        install = (Path(tmp) / subdir) if subdir else Path(tmp)
        install.mkdir(parents=True, exist_ok=True)
        work = install / ".btdd-upgrade-1234-1"
        payload = work / "stage" / "PondToPavement"

        old = {
            "PondToPavement.exe": "OLD_LAUNCHER_BIN",
            "btdd_play.exe": "OLD_PLAYER_BIN",
            "art/intro.png": "OLD_ART",
            "art/user.png": "USER_KEEP",
            "btdd.cfg": "USER_CFG_KEEP",
        }
        for rel, data in old.items():
            write_file(install / rel, data)

        new = {
            "PondToPavement.exe": "NEW_LAUNCHER_BIN",
            "btdd_play.exe": "NEW_PLAYER_BIN",
            "art/intro.png": "NEW_ART",
            "newdir/sub/extra.txt": "NEW_EXTRA_FILE",
        }
        if drop_player:
            del new["btdd_play.exe"]
        for rel, data in new.items():
            write_file(payload / rel, data)

        if block_backup:
            write_file(work / "backup", "PREEXISTING_FILE_BLOCKING_BACKUP_DIR")

        lock_pair = None
        try:
            if lock_target:
                lock_pair = lock_file_read_only(install / lock_target)
            marker = install / "started.txt"
            res = subprocess.run(
                [str(helper), str(install), str(work), str(fail_move), str(fail_restore),
                 str(startup_rc), str(marker)],
                capture_output=True, text=True, timeout=15,
            )
        finally:
            if lock_pair:
                k32, h = lock_pair
                k32.CloseHandle(ctypes.c_void_p(h))

        assert res.returncode == (0 if expect_ok else 1), (name, res.returncode, res.stdout, res.stderr)

        if expect_ok:
            assert (install / "started.txt").read_text(encoding="utf-8").strip() == "started", name
            assert (work / ".btdd_cleanup_ok").exists(), name
            assert not (work / "apply_failed.log").exists(), name
            expected = {**old, **new, "started.txt": "started\n"}
            got = snapshot_tree(install)
            assert got == expected, (name, got, expected)
            # Verify startup cleanup removes `.btdd-upgrade-*` cleanly
            rc2 = subprocess.run([str(helper), "--cleanup", str(install)], timeout=10).returncode
            assert rc2 == 0 and not work.exists(), (name, "stale cleanup failed")
        else:
            log = (work / "apply_failed.log").read_text(encoding="utf-8")
            assert not (work / ".btdd_cleanup_ok").exists(), name
            assert not (install / "started.txt").exists(), name
            if expect_incomplete:
                assert "Rollback incomplete, keep this folder for recovery" in log, (name, log)
            else:
                assert "Previous installation preserved" in log, (name, log)
                got = snapshot_tree(install)
                assert got == old, (name, got, old)
                assert not (install / "newdir").exists(), (name, "newdir leaked after rollback")
            # Cleanup must NEVER delete failed recovery directories
            subprocess.run([str(helper), "--cleanup", str(install)], check=True, timeout=10)
            assert work.exists() and (work / "apply_failed.log").exists(), (name, "cleanup deleted failed log!")
        print(f"PASS: {name}")


def compile_harness(out_dir: Path, uwin_src: Path = None, exe_name: str = "win_apply_harness.exe") -> Path:
    src = out_dir / "win_apply_harness.c"
    if not src.exists():
        src.write_text(HARNESS, encoding="utf-8")
    exe = out_dir / exe_name
    uwin = uwin_src or (REPO / "src" / "launcher" / "update_win.c")
    inc = REPO / "src" / "launcher"

    # Prefer clang if directly in PATH, else MSVC via vswhere/vcvars64
    if shutil.which("cl"):
        subprocess.run(
            ["cl", "/nologo", "/std:c11", "/W4", "/WX", "/D_CRT_SECURE_NO_WARNINGS",
             f"/I{inc}", str(uwin), str(src), f"/Fe:{exe}"],
            cwd=out_dir, check=True,
        )
        return exe

    if shutil.which("clang"):
        subprocess.run(
            ["clang", "-std=c11", "-Wall", "-Wextra", "-Werror", "-D_CRT_SECURE_NO_WARNINGS",
             f"-I{inc}", str(uwin), str(src), "-o", str(exe)],
            cwd=out_dir, check=True,
        )
        return exe

    vs_candidates = [
        r"C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat",
        r"C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat",
        r"C:\Program Files\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvars64.bat",
    ]
    vcvars = next((p for p in vs_candidates if os.path.isfile(p)), None)
    if not vcvars:
        raise RuntimeError("No C compiler (cl/clang/vcvars64.bat) found to build Windows apply harness")
    bat = out_dir / f"build_{exe.stem}.bat"
    bat.write_text(
        f'@echo off\r\n'
        f'call "{vcvars}" >nul || exit /b 1\r\n'
        f'cl /nologo /std:c11 /W4 /WX /D_CRT_SECURE_NO_WARNINGS /I"{inc}" "{uwin}" "{src}" /Fe:"{exe}"\r\n',
        encoding="utf-8",
    )
    subprocess.run(["cmd", "/c", str(bat)], cwd=out_dir, check=True)
    return exe


ENUM_WRAPPER = r"""
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <wchar.h>
static int enum_injected;
static BOOL WINAPI read_next_fault(HANDLE h, LPWIN32_FIND_DATAW row)
{
    if (!enum_injected && !_wcsicmp(row->cFileName, L"@ENTRY@")) {
        enum_injected = 1;
        SetLastError(ERROR_READ_FAULT);
        return FALSE;
    }
    return FindNextFileW(h, row);
}
#define FindNextFileW read_next_fault
#include "update_win.c"
"""


def main():
    if sys.platform != "win32":
        print("SKIP: Windows-only apply test")
        return
    with tempfile.TemporaryDirectory(prefix="btdd-win-apply-build-", ignore_cleanup_errors=True) as bdir:
        bpath = Path(bdir)
        helper = compile_harness(bpath)
        run_case(helper, "locked btdd_play.exe (Codex repro)", lock_target="btdd_play.exe")
        run_case(helper, "locked PondToPavement.exe", lock_target="PondToPavement.exe")
        run_case(helper, "unavailable backup dir (file at backup path)", block_backup=True)
        run_case(helper, "missing btdd_play.exe in payload", drop_player=True)
        run_case(helper, "updated launcher crashes on startup", startup_rc=7)
        for op in (1, 2, 3, 4, 5):
            run_case(helper, f"mid-transaction fault at MoveFileExW #{op}", fail_move=op)
        run_case(helper, "failed restore reports incomplete rollback", fail_move=4, fail_restore=1,
                 expect_incomplete=True)
        run_case(helper, "full success + spaces/&/%/! path + startup cleanup", expect_ok=True)
        run_case(helper, "non-ASCII Unicode path (accented + CJK)", expect_ok=True, subdir="Th\u00e9o_\u65e5\u672c\u8a9e")
        for idx, entry in enumerate(("btdd_play.exe", "intro.png"), 1):
            wrap_c = bpath / f"wrap_enum_{idx}.c"
            wrap_c.write_text(ENUM_WRAPPER.replace("@ENTRY@", entry), encoding="utf-8")
            ehelper = compile_harness(bpath, uwin_src=wrap_c, exe_name=f"win_enum_{idx}.exe")
            run_case(ehelper, f"directory read fault after {entry}")
    print("test_win_apply: PASS (15/15 scenarios)")


if __name__ == "__main__":
    main()
