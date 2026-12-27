/* See update.h. */
#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L
#endif
#include "update.h"
#include "platform/http_get.h"
#include "rom/sha256.h"
#include "unzip.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <direct.h>
#include <windows.h>
#else
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

static int str_starts(const char *s, const char *pre) { return strncmp(s, pre, strlen(pre)) == 0; }

static int str_ends(const char *s, const char *suf)
{
    size_t ns = strlen(s), nf = strlen(suf);
    return ns >= nf && strcmp(s + ns - nf, suf) == 0;
}

#if defined(_WIN32) || !defined(BTDD_UPDATE_NO_SDL)
static int file_exists(const char *path)
{
    FILE *f = path ? fopen(path, "rb") : NULL;
    if (!f)
        return 0;
    fclose(f);
    return 1;
}
#endif

static int is_hex64(const char *s)
{
    int i;
    if (!s)
        return 0;
    for (i = 0; i < 64; i++)
        if (!isxdigit((unsigned char)s[i]))
            return 0;
    return s[64] == 0;
}

static void lower_hex64(const char *src, char dst[65])
{
    int i;
    for (i = 0; i < 64; i++)
        dst[i] = (char)tolower((unsigned char)src[i]);
    dst[64] = 0;
}

/* ---- strict depth-aware JSON helpers (direct-child lookup + balanced container validation) ---- */
static const char *json_ws(const char *p, const char *end)
{
    while (p < end && (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n'))
        p++;
    return p;
}

/* Parse a JSON string starting at `p` (pointing at `"`). Writes decoded string into `out` if non-NULL;
 * returns pointer just past the closing `"`, or NULL on unterminated / malformed string. */
static const char *json_read_str(const char *p, const char *end, char *out, size_t cap)
{
    size_t n = 0;
    if (out && cap)
        out[0] = 0;
    if (p >= end || *p != '"')
        return NULL;
    p++;
    while (p < end && *p != '"') {
        char c = *p++;
        if (c == '\\') {
            if (p >= end)
                return NULL;
            c = *p++;
        }
        if (out && n + 1 < cap)
            out[n++] = c;
    }
    if (p >= end || *p != '"')
        return NULL;
    if (out && cap)
        out[n] = 0;
    return p + 1;
}

/* Skip any JSON value starting at `p` (object, array, string, number, true/false/null).
 * Returns pointer just past the value, or NULL if truncated / malformed. */
static const char *json_skip_value(const char *p, const char *end)
{
    p = json_ws(p, end);
    if (p >= end)
        return NULL;
    if (*p == '"')
        return json_read_str(p, end, NULL, 0);
    if (*p == '{' || *p == '[') {
        char open = *p++, close = (open == '{') ? '}' : ']';
        int depth = 1;
        while (p < end && depth > 0) {
            if (*p == '"') {
                p = json_read_str(p, end, NULL, 0);
                if (!p)
                    return NULL;
                continue;
            }
            if (*p == open)
                depth++;
            else if (*p == close)
                depth--;
            p++;
        }
        return (depth == 0) ? p : NULL;
    }
    while (p < end && *p != ',' && *p != '}' && *p != ']' && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n')
        p++;
    return p;
}

/* Locate a DIRECT child key `"<key>"` inside a complete JSON object `[obj, obj_end)` (where `*obj == '{'`,
 * `obj_end[-1] == '}'`). Nested objects (e.g. `uploader`) are skipped as opaque values.
 * On hit, stores [val_start, val_end) and returns 0; else -1. */
static int json_obj_direct(const char *obj, const char *obj_end, const char *key, const char **val_start,
                           const char **val_end)
{
    const char *p = obj;
    if (!obj || obj_end <= obj + 1 || *obj != '{' || obj_end[-1] != '}')
        return -1;
    p = json_ws(obj + 1, obj_end - 1);
    while (p < obj_end - 1) {
        char kbuf[96];
        const char *vs, *ve;
        p = json_read_str(p, obj_end - 1, kbuf, sizeof kbuf);
        if (!p)
            return -1;
        p = json_ws(p, obj_end - 1);
        if (p >= obj_end - 1 || *p != ':')
            return -1;
        vs = json_ws(p + 1, obj_end - 1);
        ve = json_skip_value(vs, obj_end - 1);
        if (!ve)
            return -1;
        if (strcmp(kbuf, key) == 0) {
            if (val_start) *val_start = vs;
            if (val_end) *val_end = ve;
            return 0;
        }
        p = json_ws(ve, obj_end - 1);
        if (p < obj_end - 1 && *p == ',')
            p = json_ws(p + 1, obj_end - 1);
    }
    return -1;
}

static int json_direct_str(const char *obj, const char *obj_end, const char *key, char *out, size_t cap)
{
    const char *vs, *ve;
    if (out && cap)
        out[0] = 0;
    if (json_obj_direct(obj, obj_end, key, &vs, &ve) != 0)
        return -1;
    return json_read_str(vs, ve, out, cap) ? 0 : -1;
}

static uint64_t json_direct_u64(const char *obj, const char *obj_end, const char *key)
{
    const char *vs, *ve;
    if (json_obj_direct(obj, obj_end, key, &vs, &ve) != 0)
        return 0;
    if (vs < ve && isdigit((unsigned char)*vs))
        return (uint64_t)strtoull(vs, NULL, 10);
    return 0;
}

/* Validate and locate the complete root JSON object [root_s, root_e). Rejects truncated payloads! */
static int json_root_obj(const char *json, const char **root_s, const char **root_e)
{
    const char *end, *s, *e;
    if (!json)
        return -1;
    end = json + strlen(json);
    s = json_ws(json, end);
    if (s >= end || *s != '{')
        return -1;
    e = json_skip_value(s, end);
    if (!e || e <= s + 1 || e[-1] != '}')
        return -1;
    if (json_ws(e, end) != end)
        return -1;
    *root_s = s;
    *root_e = e;
    return 0;
}

int update_parse(const char *json, char *tag, size_t len)
{
    const char *rs, *re;
    if (!json || !tag || !len)
        return -1;
    tag[0] = 0;
    if (json_root_obj(json, &rs, &re) != 0)
        return -1;
    if (json_direct_str(rs, re, "tag_name", tag, len) != 0 || !tag[0])
        return -1;
    return 0;
}

static int asset_matches(const char *name, UpdatePlatform plat)
{
    switch (plat) {
    case UPD_PLAT_WIN_SETUP:
        return str_starts(name, "PondToPavement-setup-") && str_ends(name, ".exe");
    case UPD_PLAT_WIN_PORTABLE:
        return str_starts(name, "PondToPavement-portable-") && str_ends(name, ".zip");
    case UPD_PLAT_LINUX_X86_64:
        return str_starts(name, "PondToPavement-linux-x86_64-") && str_ends(name, ".tar.gz");
    case UPD_PLAT_LINUX_AARCH64:
        return str_starts(name, "PondToPavement-linux-aarch64-") && str_ends(name, ".tar.gz");
    default:
        return 0;
    }
}

int update_parse_release(const char *json, UpdatePlatform plat, UpdateRelease *out)
{
    const char *rs, *re, *as, *ae, *p;
    if (!json || !out)
        return -1;
    memset(out, 0, sizeof *out);
    if (json_root_obj(json, &rs, &re) != 0)
        return -1;
    if (json_direct_str(rs, re, "tag_name", out->tag, sizeof out->tag) != 0 || !out->tag[0])
        return -1;
    if (json_obj_direct(rs, re, "assets", &as, &ae) != 0)
        return 0; /* complete tag-only release object; no assets key */
    if (ae <= as + 1 || *as != '[' || ae[-1] != ']')
        return -1; /* malformed assets field */
    p = json_ws(as + 1, ae - 1);
    while (p < ae - 1) {
        const char *oe = json_skip_value(p, ae - 1);
        if (!oe)
            return -1;
        if (*p == '{' && oe[-1] == '}') {
            char name[128], url[512], digest[128];
            if (json_direct_str(p, oe, "name", name, sizeof name) == 0 &&
                json_direct_str(p, oe, "browser_download_url", url, sizeof url) == 0) {
                if (str_starts(name, "SHA256SUMS") && str_ends(name, ".txt") && !out->sums_url[0])
                    snprintf(out->sums_url, sizeof out->sums_url, "%s", url);
                if (asset_matches(name, plat) && !out->asset_url[0]) {
                    snprintf(out->asset_name, sizeof out->asset_name, "%s", name);
                    snprintf(out->asset_url, sizeof out->asset_url, "%s", url);
                    out->asset_size = json_direct_u64(p, oe, "size");
                    if (json_direct_str(p, oe, "digest", digest, sizeof digest) == 0 &&
                        str_starts(digest, "sha256:") && is_hex64(digest + 7))
                        lower_hex64(digest + 7, out->asset_sha256);
                }
            }
        }
        p = json_ws(oe, ae - 1);
        if (p < ae - 1 && *p == ',')
            p = json_ws(p + 1, ae - 1);
    }
    return 0;
}

int update_parse_sha256sums(const char *txt, const char *filename, char hex[65])
{
    const char *p = txt;
    size_t flen;
    if (!txt || !filename || !filename[0] || !hex)
        return -1;
    hex[0] = 0;
    flen = strlen(filename);
    while (*p) {
        const char *eol = strchr(p, '\n');
        size_t llen = eol ? (size_t)(eol - p) : strlen(p);
        while (llen > 0 && (p[llen - 1] == '\r' || p[llen - 1] == ' ' || p[llen - 1] == '\t'))
            llen--;
        if (llen >= 66 + flen) {
            char cand[65];
            memcpy(cand, p, 64);
            cand[64] = 0;
            if (is_hex64(cand) && (p[64] == ' ' || p[64] == '\t')) {
                const char *fn = p + 64;
                while (fn < p + llen && (*fn == ' ' || *fn == '\t' || *fn == '*'))
                    fn++;
                if ((size_t)(p + llen - fn) == flen && memcmp(fn, filename, flen) == 0) {
                    lower_hex64(cand, hex);
                    return 0;
                }
            }
        }
        if (!eol)
            break;
        p = eol + 1;
    }
    return -1;
}

/* numeric parts of "v1.2.3" (anything after the numbers, like "-beta", is ignored) */
static void parts(const char *v, long out[3])
{
    int i;
    while (*v && (*v < '0' || *v > '9'))
        v++;
    for (i = 0; i < 3; i++) {
        char *end;
        out[i] = strtol(v, &end, 10);
        v = end;
        if (*v != '.') {
            for (i++; i < 3; i++)
                out[i] = 0;
            break;
        }
        v++;
    }
}

int update_newer(const char *theirs, const char *ours)
{
    long a[3], b[3];
    int i;
    const char *d = theirs;
    while (d && *d && (*d < '0' || *d > '9'))
        d++;
    if (!d || !*d)
        return 0;
    parts(theirs, a);
    parts(ours, b);
    for (i = 0; i < 3; i++)
        if (a[i] != b[i])
            return a[i] > b[i];
    return 0;
}

/* The UI thread owns game creation and upgrade admission. Once admitted the worker
 * stays in a blocking phase until failure or launcher exit, even with a cached tag. */
int update_blocks_play(int phase)
{
    return phase != UPD_IDLE && phase != UPD_ERROR && phase != UPD_CHECKING;
}

UpdatePlatform update_detect_platform(const char *exe_dir)
{
#ifdef _WIN32
    char unins[600];
    if (exe_dir && exe_dir[0]) {
        snprintf(unins, sizeof unins, "%s\\unins000.exe", exe_dir);
        if (file_exists(unins))
            return UPD_PLAT_WIN_SETUP;
    }
    return UPD_PLAT_WIN_PORTABLE;
#elif defined(__linux__)
    (void)exe_dir;
#if defined(__aarch64__) || defined(_M_ARM64)
    return UPD_PLAT_LINUX_AARCH64;
#else
    return UPD_PLAT_LINUX_X86_64;
#endif
#else
    (void)exe_dir;
    return UPD_PLAT_NONE;
#endif
}

#ifndef BTDD_UPDATE_NO_SDL
static void set_state(Update *u, int phase, uint64_t done, uint64_t total, const char *msg)
{
    if (u->lock)
        SDL_LockMutex(u->lock);
    u->phase = phase;
    u->bytes_done = done;
    u->bytes_total = total;
    if (msg)
        SDL_snprintf(u->status, sizeof u->status, "%s", msg);
    if (u->lock)
        SDL_UnlockMutex(u->lock);
}

/* Non-destructive writability probe: creates a unique file exclusively (CREATE_NEW / O_EXCL) so it
 * can NEVER truncate or delete any pre-existing user file, and removes only the file it just created. */
static int dir_is_writable(const char *dir)
{
    char probe[640];
    int attempt;
    if (!dir || !dir[0])
        return 0;
    for (attempt = 0; attempt < 16; attempt++) {
#ifdef _WIN32
        wchar_t wprobe[640];
        HANDLE h;
        snprintf(probe, sizeof probe, "%s\\.btdd_probe_%lu_%d.tmp", dir, (unsigned long)GetCurrentProcessId(), attempt);
        if (MultiByteToWideChar(CP_UTF8, 0, probe, -1, wprobe, 640) <= 0)
            return 0;
        h = CreateFileW(wprobe, GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_ATTRIBUTE_TEMPORARY, NULL);
        if (h != INVALID_HANDLE_VALUE) {
            CloseHandle(h);
            DeleteFileW(wprobe);
            return 1;
        }
        if (GetLastError() != ERROR_FILE_EXISTS)
            return 0;
#else
        int fd;
        snprintf(probe, sizeof probe, "%s/.btdd_probe_%ld_%d.tmp", dir, (long)getpid(), attempt);
        fd = open(probe, O_CREAT | O_EXCL | O_WRONLY, 0600);
        if (fd >= 0) {
            close(fd);
            unlink(probe);
            return 1;
        }
        if (errno != EEXIST)
            return 0;
#endif
    }
    return 0;
}

static int SDLCALL run_check(void *p)
{
    Update *u = (Update *)p;
    char *body = (char *)malloc(128 * 1024);
    UpdateRelease rel;
    int ok = 0;
    memset(&rel, 0, sizeof rel);
    if (body) {
        UpdatePlatform plat = update_detect_platform(u->exe_dir);
        if (http_get(UPDATE_HOST, UPDATE_PATH, UPDATE_AGENT, body, 128 * 1024, 6000) == 200 &&
            update_parse_release(body, plat, &rel) == 0 && rel.tag[0])
            ok = 1;
        free(body);
    }
    if (u->lock)
        SDL_LockMutex(u->lock);
    u->check_ok = ok;
    if (ok) {
        SDL_snprintf(u->tag, sizeof u->tag, "%s", rel.tag);
        u->rel = rel;
        u->status[0] = 0;
    } else {
        u->tag[0] = 0;
        memset(&u->rel, 0, sizeof u->rel);
        if (u->manual)
            SDL_snprintf(u->status, sizeof u->status, "Could not reach GitHub — try again later");
    }
    u->phase = UPD_IDLE;
    if (u->lock)
        SDL_UnlockMutex(u->lock);
    SDL_SetAtomicInt(&u->done, 1);
    return 0;
}

static int dl_progress(uint64_t done, uint64_t total, void *ctx)
{
    Update *u = (Update *)ctx;
    char msg[128];
    if (SDL_GetAtomicInt(&u->cancel))
        return 1;
    if (total > 0)
        SDL_snprintf(msg, sizeof msg, "Downloading %s... %.1f / %.1f MB", u->rel.tag,
                     (double)done / 1048576.0, (double)total / 1048576.0);
    else
        SDL_snprintf(msg, sizeof msg, "Downloading %s... %.1f MB", u->rel.tag, (double)done / 1048576.0);
    set_state(u, UPD_DOWNLOADING, done, total ? total : u->rel.asset_size, msg);
    return 0;
}

static int make_temp_dir(const Update *u, const char *tag, char *out, size_t cap)
{
#ifdef __linux__
    /* Extract alongside the install so activation and rollback need no further copies. */
    int len = snprintf(out, cap, "%s/.btdd-upgrade-XXXXXX", u->exe_dir);
    (void)tag;
    return len > 0 && (size_t)len < cap && mkdtemp(out) != NULL;
#else
    static unsigned seq = 0;
    char clean[32];
    size_t i, n = 0;
    (void)u;
    seq++;
    for (i = 0; tag[i] && n + 1 < sizeof clean; i++) {
        char c = tag[i];
        clean[n++] = (isalnum((unsigned char)c) || c == '.' || c == '-' || c == '_') ? c : '_';
    }
    clean[n] = 0;
#ifdef _WIN32
    {
        char tmp[512];
        DWORD len = GetTempPathA((DWORD)sizeof tmp, tmp);
        if (!len || len >= sizeof tmp)
            snprintf(tmp, sizeof tmp, ".");
        while (len > 1 && (tmp[len - 1] == '\\' || tmp[len - 1] == '/'))
            tmp[--len] = 0;
        snprintf(out, cap, "%s\\btdd-upgrade-%s-%lu-%u", tmp, clean, (unsigned long)GetCurrentProcessId(), seq);
        return _mkdir(out) == 0;
    }
#else
    snprintf(out, cap, "/tmp/btdd-upgrade-%s-%ld-%u", clean, (long)getpid(), seq);
    return mkdir(out, 0700) == 0;
#endif
#endif
}

static int SDLCALL run_upgrade(void *p)
{
    Update *u = (Update *)p;
    UpdateRelease rel;
    UpdatePlatform plat;
    char work[600], part[768], final_path[768], expected_sha[65], actual_sha[65];

    if (u->lock)
        SDL_LockMutex(u->lock);
    rel = u->rel;
    if (u->lock)
        SDL_UnlockMutex(u->lock);
    plat = update_detect_platform(u->exe_dir);

    /* If triggered from a cached tag in launcher.ini, fetch fresh release asset metadata first */
    if (!rel.asset_url[0]) {
        char *body = (char *)malloc(128 * 1024);
        set_state(u, UPD_FETCHING, 0, 0, "Fetching release info from GitHub...");
        if (body) {
            if (http_get(UPDATE_HOST, UPDATE_PATH, UPDATE_AGENT, body, 128 * 1024, 10000) == 200)
                (void)update_parse_release(body, plat, &rel);
            free(body);
        }
        if (u->lock) {
            SDL_LockMutex(u->lock);
            u->rel = rel;
            if (rel.tag[0])
                SDL_snprintf(u->tag, sizeof u->tag, "%s", rel.tag);
            SDL_UnlockMutex(u->lock);
        }
    }

    if (!rel.asset_url[0] || !http_url_allowed(rel.asset_url)) {
        set_state(u, UPD_ERROR, 0, 0, "No compatible download found — use the Releases page");
        SDL_SetAtomicInt(&u->done, 1);
        return 0;
    }
    if (!dir_is_writable(u->exe_dir)) {
        set_state(u, UPD_ERROR, 0, 0, "Install folder is read-only — use the Releases page");
        SDL_SetAtomicInt(&u->done, 1);
        return 0;
    }

    if (!make_temp_dir(u, rel.tag, work, sizeof work)) {
        set_state(u, UPD_ERROR, 0, 0, "Could not create a private staging folder");
        SDL_SetAtomicInt(&u->done, 1);
        return 0;
    }
    snprintf(part, sizeof part, "%s/%s.part", work, rel.asset_name);
    snprintf(final_path, sizeof final_path, "%s/%s", work, rel.asset_name);
    remove(part);
    remove(final_path);

    set_state(u, UPD_DOWNLOADING, 0, rel.asset_size, "Connecting to GitHub...");
    if (http_download_file(rel.asset_url, UPDATE_AGENT, part, 120000, dl_progress, u) != 0) {
        remove(part);
        if (SDL_GetAtomicInt(&u->cancel))
            set_state(u, UPD_IDLE, 0, 0, "Upgrade cancelled");
        else
            set_state(u, UPD_ERROR, 0, 0, "Download failed — check connection or use Releases page");
        SDL_SetAtomicInt(&u->done, 1);
        return 0;
    }

    /* Resolve expected SHA-256 (release digest, or fallback SHA256SUMS.txt) */
    set_state(u, UPD_VERIFYING, rel.asset_size, rel.asset_size, "Verifying SHA-256 checksum...");
    expected_sha[0] = 0;
    if (is_hex64(rel.asset_sha256)) {
        lower_hex64(rel.asset_sha256, expected_sha);
    } else if (rel.sums_url[0] && http_url_allowed(rel.sums_url)) {
        char sums[8192];
        if (http_get_url(rel.sums_url, UPDATE_AGENT, sums, sizeof sums, 15000) == 200)
            (void)update_parse_sha256sums(sums, rel.asset_name, expected_sha);
    }
    if (!is_hex64(expected_sha)) {
        remove(part);
        set_state(u, UPD_ERROR, 0, 0, "Could not verify release checksum — use the Releases page");
        SDL_SetAtomicInt(&u->done, 1);
        return 0;
    }
    if (sha256_file_hex(part, actual_sha) != 0 || strcmp(actual_sha, expected_sha) != 0) {
        remove(part);
        set_state(u, UPD_ERROR, 0, 0, "Checksum mismatch (corrupted download) — try again");
        SDL_SetAtomicInt(&u->done, 1);
        return 0;
    }
    if (rename(part, final_path) != 0) {
        remove(part);
        set_state(u, UPD_ERROR, 0, 0, "Could not stage downloaded file — try again");
        SDL_SetAtomicInt(&u->done, 1);
        return 0;
    }

    set_state(u, UPD_APPLYING, rel.asset_size, rel.asset_size, "Starting updater...");

#ifdef _WIN32
    if (plat == UPD_PLAT_WIN_SETUP) {
        char cmd_utf8[1600];
        wchar_t cmd_w[1600];
        STARTUPINFOW si;
        PROCESS_INFORMATION pi;
        snprintf(cmd_utf8, sizeof cmd_utf8,
                 "\"%s\" /SP- /SILENT /CLOSEAPPLICATIONS /RESTARTAPPLICATIONS /CURRENTUSER /DIR=\"%s\"",
                 final_path, u->exe_dir);
        MultiByteToWideChar(CP_UTF8, 0, cmd_utf8, -1, cmd_w, 1600);
        memset(&si, 0, sizeof si);
        memset(&pi, 0, sizeof pi);
        si.cb = sizeof si;
        if (!CreateProcessW(NULL, cmd_w, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
            set_state(u, UPD_ERROR, 0, 0, "Could not launch installer — use the Releases page");
            SDL_SetAtomicInt(&u->done, 1);
            return 0;
        }
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
        set_state(u, UPD_READY_TO_QUIT, rel.asset_size, rel.asset_size, "Installer launched — closing launcher...");
        SDL_SetAtomicInt(&u->done, 1);
        return 0;
    } else if (plat == UPD_PLAT_WIN_PORTABLE) {
        char stage[768], check_exe[900], check_play[900], bat[768], cmd_utf8[1024];
        wchar_t cmd_w[1024];
        FILE *f = fopen(final_path, "rb");
        uint8_t *zbuf = NULL;
        long zlen = 0;
        int nfiles;
        STARTUPINFOW si;
        PROCESS_INFORMATION pi;
        if (!f || fseek(f, 0, SEEK_END) != 0 || (zlen = ftell(f)) <= 0 || zlen > 64L * 1024 * 1024 ||
            fseek(f, 0, SEEK_SET) != 0 || !(zbuf = (uint8_t *)malloc((size_t)zlen)) ||
            fread(zbuf, 1, (size_t)zlen, f) != (size_t)zlen) {
            if (f) fclose(f);
            free(zbuf);
            set_state(u, UPD_ERROR, 0, 0, "Could not read downloaded ZIP — try again");
            SDL_SetAtomicInt(&u->done, 1);
            return 0;
        }
        fclose(f);
        snprintf(stage, sizeof stage, "%s\\stage", work);
        nfiles = unzip_extract_all(zbuf, (size_t)zlen, stage);
        free(zbuf);
        snprintf(check_exe, sizeof check_exe, "%s\\PondToPavement\\PondToPavement.exe", stage);
        snprintf(check_play, sizeof check_play, "%s\\PondToPavement\\btdd_play.exe", stage);
        if (nfiles <= 0 || !file_exists(check_exe) || !file_exists(check_play)) {
            set_state(u, UPD_ERROR, 0, 0, "Downloaded ZIP failed validation — use Releases page");
            SDL_SetAtomicInt(&u->done, 1);
            return 0;
        }
        snprintf(bat, sizeof bat, "%s\\apply.cmd", work);
        f = fopen(bat, "wb");
        if (!f) {
            set_state(u, UPD_ERROR, 0, 0, "Could not create update script");
            SDL_SetAtomicInt(&u->done, 1);
            return 0;
        }
        fprintf(f,
                "@echo off\r\n"
                "setlocal\r\n"
                "set \"PID=%lu\"\r\n"
                "set \"SRC=%s\\PondToPavement\"\r\n"
                "set \"DST=%s\"\r\n"
                "set \"BAK=%s\\.btdd_prev_%%PID%%\"\r\n"
                "for /L %%%%i in (1,1,30) do (\r\n"
                "  tasklist /FI \"PID eq %%PID%%\" 2>nul | find \"%%PID%%\" >nul || goto :copy\r\n"
                "  ping -n 2 127.0.0.1 >nul\r\n"
                ")\r\n"
                "echo Timed out waiting for launcher PID %%PID%% > \"%s\\apply_failed.log\"\r\n"
                "exit /b 1\r\n"
                ":copy\r\n"
                "mkdir \"%%BAK%%\" 2>nul\r\n"
                "if exist \"%%DST%%\\PondToPavement.exe\" copy /Y \"%%DST%%\\PondToPavement.exe\" \"%%BAK%%\\PondToPavement.exe\" >nul\r\n"
                "if exist \"%%DST%%\\btdd_play.exe\" copy /Y \"%%DST%%\\btdd_play.exe\" \"%%BAK%%\\btdd_play.exe\" >nul\r\n"
                "robocopy \"%%SRC%%\" \"%%DST%%\" /E /IS /IT /R:5 /W:1 /NFL /NDL /NJH /NJS /NC /NS /NP > \"%s\\robocopy.log\"\r\n"
                "if errorlevel 8 (\r\n"
                "  set \"RC=%%ERRORLEVEL%%\"\r\n"
                "  if exist \"%%BAK%%\\PondToPavement.exe\" copy /Y \"%%BAK%%\\PondToPavement.exe\" \"%%DST%%\\PondToPavement.exe\" >nul\r\n"
                "  if exist \"%%BAK%%\\btdd_play.exe\" copy /Y \"%%BAK%%\\btdd_play.exe\" \"%%DST%%\\btdd_play.exe\" >nul\r\n"
                "  echo Robocopy failed with exit code %%RC%%; prior executables restored > \"%s\\apply_failed.log\"\r\n"
                "  exit /b %%RC%%\r\n"
                ")\r\n"
                "rmdir /S /Q \"%%BAK%%\" 2>nul\r\n"
                "start \"\" /D \"%%DST%%\" \"%%DST%%\\PondToPavement.exe\"\r\n"
                "rmdir /S /Q \"%s\" 2>nul\r\n",
                (unsigned long)GetCurrentProcessId(), stage, u->exe_dir, u->exe_dir, work, work, work, work);
        fclose(f);
        snprintf(cmd_utf8, sizeof cmd_utf8, "cmd.exe /C \"%s\"", bat);
        MultiByteToWideChar(CP_UTF8, 0, cmd_utf8, -1, cmd_w, 1024);
        memset(&si, 0, sizeof si);
        memset(&pi, 0, sizeof pi);
        si.cb = sizeof si;
        if (!CreateProcessW(NULL, cmd_w, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) {
            set_state(u, UPD_ERROR, 0, 0, "Could not start portable updater");
            SDL_SetAtomicInt(&u->done, 1);
            return 0;
        }
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
        set_state(u, UPD_READY_TO_QUIT, rel.asset_size, rel.asset_size, "Applying portable update...");
        SDL_SetAtomicInt(&u->done, 1);
        return 0;
    }
#elif defined(__linux__)
    if (plat == UPD_PLAT_LINUX_X86_64 || plat == UPD_PLAT_LINUX_AARCH64) {
        char stage[768], check_exe[900], check_play[900];
        pid_t pid;
        int status = 0;
        snprintf(stage, sizeof stage, "%s/stage", work);
        if (mkdir(stage, 0700) != 0) {
            set_state(u, UPD_ERROR, 0, 0, "Could not prepare Linux staging directory");
            SDL_SetAtomicInt(&u->done, 1);
            return 0;
        }
        pid = fork();
        if (pid == 0) {
            char *argv[] = {(char *)"tar", (char *)"-xzf", final_path, (char *)"-C", stage, NULL};
            execvp("tar", argv);
            _exit(127);
        }
        if (pid < 0 || waitpid(pid, &status, 0) < 0 || !WIFEXITED(status) || WEXITSTATUS(status) != 0) {
            set_state(u, UPD_ERROR, 0, 0, "Could not extract tar.gz — use the Releases page");
            SDL_SetAtomicInt(&u->done, 1);
            return 0;
        }
        snprintf(check_exe, sizeof check_exe, "%s/PondToPavement/PondToPavement", stage);
        snprintf(check_play, sizeof check_play, "%s/PondToPavement/btdd_play", stage);
        if (!file_exists(check_exe) || !file_exists(check_play)) {
            set_state(u, UPD_ERROR, 0, 0, "Archive failed validation — use the Releases page");
            SDL_SetAtomicInt(&u->done, 1);
            return 0;
        }
        /* The main thread joins this worker and closes SDL before touching the install. */
        SDL_snprintf(u->pending_install, sizeof u->pending_install, "%s", work);
        set_state(u, UPD_READY_TO_QUIT, rel.asset_size, rel.asset_size, "Applying update & relaunching...");
        SDL_SetAtomicInt(&u->done, 1);
        return 0;
    }
#endif
    set_state(u, UPD_ERROR, 0, 0, "Self-upgrade not supported on this OS — use Releases page");
    SDL_SetAtomicInt(&u->done, 1);
    return 0;
}

void update_init(Update *u, const char *exe_dir)
{
    memset(u, 0, sizeof *u);
    u->lock = SDL_CreateMutex();
    if (exe_dir)
        SDL_snprintf(u->exe_dir, sizeof u->exe_dir, "%s", exe_dir);
}

void update_start(Update *u, int manual)
{
    int ph;
    if (u->th)
        return;
    if (u->lock)
        SDL_LockMutex(u->lock);
    ph = u->phase;
    if (update_blocks_play(ph)) {
        if (u->lock) SDL_UnlockMutex(u->lock);
        return;
    }
    u->mode = 0;
    u->manual = manual ? 1 : 0;
    u->phase = UPD_CHECKING;
    if (manual)
        SDL_snprintf(u->status, sizeof u->status, "Checking GitHub for updates...");
    if (u->lock)
        SDL_UnlockMutex(u->lock);
    SDL_SetAtomicInt(&u->done, 0);
    SDL_SetAtomicInt(&u->cancel, 0);
    u->th = SDL_CreateThread(run_check, "update_check", u);
    if (!u->th) {
        set_state(u, UPD_ERROR, 0, 0, "Could not start update check thread — try again");
        SDL_SetAtomicInt(&u->done, 1);
    }
}

int update_finished(Update *u)
{
    if (!SDL_GetAtomicInt(&u->done))
        return 0;
    if (u->th) {
        SDL_WaitThread(u->th, NULL);
        u->th = NULL;
    }
    SDL_SetAtomicInt(&u->done, 0);
    return 1;
}

int update_can_upgrade(const Update *u)
{
    return u && update_detect_platform(u->exe_dir) != UPD_PLAT_NONE;
}

int update_start_upgrade(Update *u)
{
    int ph;
    if (!u || u->th || update_detect_platform(u->exe_dir) == UPD_PLAT_NONE)
        return -1;
    if (u->lock)
        SDL_LockMutex(u->lock);
    ph = u->phase;
    if (ph != UPD_IDLE && ph != UPD_ERROR) {
        if (u->lock) SDL_UnlockMutex(u->lock);
        return -1;
    }
    u->mode = 1;
    u->phase = u->rel.asset_url[0] ? UPD_DOWNLOADING : UPD_FETCHING;
    u->bytes_done = 0;
    u->bytes_total = u->rel.asset_size;
    SDL_snprintf(u->status, sizeof u->status, "Starting upgrade...");
    if (u->lock)
        SDL_UnlockMutex(u->lock);
    SDL_SetAtomicInt(&u->done, 0);
    SDL_SetAtomicInt(&u->cancel, 0);
    u->th = SDL_CreateThread(run_upgrade, "update_upgrade", u);
    if (!u->th) {
        set_state(u, UPD_ERROR, 0, 0, "Could not start upgrade thread — try again");
        SDL_SetAtomicInt(&u->done, 1);
        return -1;
    }
    return 0;
}

void update_snapshot(Update *u, int *phase, uint64_t *done, uint64_t *total, char *status, size_t status_len)
{
    if (u->lock)
        SDL_LockMutex(u->lock);
    if (phase) *phase = u->phase;
    if (done) *done = u->bytes_done;
    if (total) *total = u->bytes_total;
    if (status && status_len)
        SDL_snprintf(status, status_len, "%s", u->status);
    if (u->lock)
        SDL_UnlockMutex(u->lock);
}

void update_wait(Update *u)
{
    SDL_SetAtomicInt(&u->cancel, 1);
    if (u->th) {
        SDL_WaitThread(u->th, NULL);
        u->th = NULL;
    }
    if (u->lock) {
        SDL_DestroyMutex(u->lock);
        u->lock = NULL;
    }
}
#endif /* BTDD_UPDATE_NO_SDL */
