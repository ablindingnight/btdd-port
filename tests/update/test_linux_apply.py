"""Run on Linux from the project root. Uses only disposable installs in a temporary directory."""
from pathlib import Path
import os
import subprocess
import tempfile

# Link-time file-operation failures, without any test switches in the launcher.
HARNESS = r"""
#define _GNU_SOURCE
#include "update_linux.h"
#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

int __real_renameat2(int, const char *, int, const char *, unsigned);
int __real_rename(const char *, const char *);
int __real_chmod(const char *, mode_t);
static int operations, fault, fb_errno;
static const char *fail_promote = NULL;
static const char *fail_restore = NULL;

static int ends_with(const char *s, const char *suf)
{
    size_t sl = strlen(s), su = strlen(suf);
    return sl >= su && strcmp(s + sl - su, suf) == 0;
}

int __wrap_renameat2(int a, const char *src, int b, const char *dst, unsigned flags)
{
    if (fb_errno) {
        errno = fb_errno;
        return -1;
    }
    if (++operations == fault) {
        errno = ENOSPC;
        return -1;
    }
    return __real_renameat2(a, src, b, dst, flags);
}
int __wrap_rename(const char *src, const char *dst)
{
    if (fail_promote && strstr(src, "/stage/") && ends_with(dst, fail_promote)) {
        errno = EIO;
        return -1;
    }
    if (fail_restore && strstr(src, "/backup/") && ends_with(dst, fail_restore)) {
        errno = EIO;
        return -1;
    }
    return __real_rename(src, dst);
}
int __wrap_chmod(const char *s, mode_t mode)
{
    if (fault == -1) {
        errno = EPERM;
        return -1;
    }
    return __real_chmod(s, mode);
}
int main(int argc, char **argv)
{
    if (argc < 4) return 2;
    fault = atoi(argv[3]);
    if (argc >= 5) {
        if (!strcmp(argv[4], "EINVAL")) fb_errno = EINVAL;
        else if (!strcmp(argv[4], "ENOSYS")) fb_errno = ENOSYS;
        else if (!strcmp(argv[4], "EOPNOTSUPP")) fb_errno = EOPNOTSUPP;
    }
    if (argc >= 6 && argv[5][0]) fail_promote = argv[5];
    if (argc >= 7 && argv[6][0]) fail_restore = argv[6];
    return update_linux_apply(argv[1], argv[2]) ? 1 : 0;
}
"""


def write(path, contents, executable=False):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(contents)
    if executable:
        path.chmod(0o755)


def trial(helper, case, fault, fb_errno="", fail_promote="", fail_restore=""):
    with tempfile.TemporaryDirectory(prefix="Pond's $ test ") as name:
        install = Path(name)
        work = install / ".btdd-upgrade-ABC123"
        payload = work / "stage/PondToPavement"
        old = {"PondToPavement": "#!/bin/sh\nexit 0\n", "btdd_play": "#!/bin/sh\nexit 3\n",
               "art/intro": "original", "art/user": "untouched", "btdd.cfg": "keep"}
        for rel, data in old.items():
            write(install / rel, data, rel in ("PondToPavement", "btdd_play"))
        new = {"PondToPavement": "#!/bin/sh\necho started > started\nexit 0\n",
               "btdd_play": "#!/bin/sh\nexit 9\n", "art/intro": "updated", "new/sub/file": "new"}
        if case == "missing":
            del new["btdd_play"]
        if case in ("startup", "fallback startup"):
            new["PondToPavement"] = "#!/bin/sh\nexit 7\n"
        if case == "loader":
            new["PondToPavement"] = "#!/nonexistent/btdd-loader\n"
        for rel, data in new.items():
            write(payload / rel, data)
        args = [helper, install, work, str(fault)]
        if fb_errno:
            args += [fb_errno, fail_promote, fail_restore]
        result = subprocess.run(args, cwd=install, timeout=10, capture_output=True)
        success = case in ("success", "fallback success")
        assert result.returncode == (0 if success else 1), (case, result.stderr)
        if success:
            assert (install / "started").read_text().strip() == "started" and not work.exists()
            for rel, data in {**old, **new}.items():
                assert (install / rel).read_text() == data, (case, rel)
            for exe in ("PondToPavement", "btdd_play"):
                assert os.access(install / exe, os.X_OK)
            assert subprocess.run([install / "btdd_play"], cwd=install).returncode == 9
        elif fail_restore:
            # Compound failure: promotion + restore both failed with EIO.
            log = (work / "apply_failed.log").read_text()
            assert "Rollback incomplete" in log, log
            assert "Previous installation preserved" not in log, log
            rel_failed = fail_restore.lstrip("/")
            assert rel_failed in log, log
            assert (work / "backup" / rel_failed).read_text() == old[rel_failed], (case, rel_failed)
            # Every OTHER original file must still have been rolled back cleanly.
            for rel, data in old.items():
                if rel != rel_failed:
                    assert (install / rel).read_text() == data, (case, rel)
        else:
            log = (work / "apply_failed.log").read_text()
            assert "Previous installation preserved" in log, log
            assert not (install / "new").exists() and not (install / "started").exists()
            for rel, data in old.items():
                assert (install / rel).read_text() == data, (case, rel)
            for exe in ("PondToPavement", "btdd_play"):
                assert os.access(install / exe, os.X_OK)
            assert subprocess.run([install / "btdd_play"], cwd=install).returncode == 3
        print("PASS", case, fb_errno, fail_promote, fail_restore)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as name:
        helper = Path(name) / "apply"
        source = helper.with_suffix(".c")
        source.write_text(HARNESS)
        subprocess.run(["cc", "-std=c11", "-Wall", "-Wextra", "-Werror", "-Isrc/launcher",
                        "src/launcher/update_linux.c", source, "-Wl,--wrap=renameat2", "-Wl,--wrap=rename",
                        "-Wl,--wrap=chmod", "-o", helper], check=True)
        for scenario in ("missing", "chmod", "startup", "loader", "success"):
            trial(helper, scenario, -1 if scenario == "chmod" else 0)
        for i in range(1, 5):
            trial(helper, f"ENOSPC at file {i}", i)
        # exFAT / FAT32 / FUSE fallback suite (Codex Round-6 P1)
        for err in ("EINVAL", "ENOSYS", "EOPNOTSUPP"):
            trial(helper, "fallback success", 0, err)
            trial(helper, "fallback startup", 0, err)
            trial(helper, "fallback promote fail (recovered)", 0, err, "/btdd_play", "")
            trial(helper, "fallback compound fail (btdd_play)", 0, err, "/btdd_play", "/btdd_play")
            trial(helper, "fallback compound fail (PondToPavement)", 0, err, "/PondToPavement", "/PondToPavement")
