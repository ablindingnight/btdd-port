/* See http_get.h. */
#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L
#endif
#include "http_get.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int ci_eq_n(const char *a, const char *b, size_t n)
{
    size_t i;
    for (i = 0; i < n; i++) {
        unsigned char ca = (unsigned char)a[i], cb = (unsigned char)b[i];
        if (ca >= 'A' && ca <= 'Z') ca = (unsigned char)(ca + ('a' - 'A'));
        if (cb >= 'A' && cb <= 'Z') cb = (unsigned char)(cb + ('a' - 'A'));
        if (ca != cb)
            return 0;
    }
    return 1;
}

static int host_allowed(const char *host, size_t len)
{
    static const char *const OK[] = {
        "github.com",
        "api.github.com",
        "objects.githubusercontent.com",
        "release-assets.githubusercontent.com",
        "github-releases.githubusercontent.com",
    };
    size_t i;
    for (i = 0; i < sizeof OK / sizeof OK[0]; i++) {
        size_t n = strlen(OK[i]);
        if (len == n && ci_eq_n(host, OK[i], n))
            return 1;
    }
    return 0;
}

int http_url_allowed(const char *url)
{
    const char *p, *slash;
    if (!url || strncmp(url, "https://", 8) != 0)
        return 0;
    p = url + 8;
    slash = strchr(p, '/');
    if (!slash || slash == p)
        return 0;
    /* Reject credentials or custom ports in authority */
    if (memchr(p, '@', (size_t)(slash - p)) || memchr(p, ':', (size_t)(slash - p)))
        return 0;
    return host_allowed(p, (size_t)(slash - p));
}

#ifdef _WIN32
#include <windows.h>
#include <winhttp.h>

static void widen(const char *s, wchar_t *w, int n)
{
    if (MultiByteToWideChar(CP_UTF8, 0, s, -1, w, n) <= 0)
        w[0] = 0;
}

static int split_url(const char *url, char *host, size_t hcap, char *path, size_t pcap)
{
    const char *p, *slash;
    size_t hlen, plen;
    if (!http_url_allowed(url))
        return -1;
    p = url + 8;
    slash = strchr(p, '/');
    hlen = (size_t)(slash - p);
    plen = strlen(slash);
    if (hlen + 1 > hcap || plen + 1 > pcap)
        return -1;
    memcpy(host, p, hlen);
    host[hlen] = 0;
    memcpy(path, slash, plen + 1);
    return 0;
}

static int winhttp_get_common(const char *host, const char *path, const char *user_agent, const wchar_t *accept_hdr,
                              char *out, size_t cap, FILE *fp, int timeout_ms, HttpProgressFn progress, void *ctx)
{
    char cur_host[256], cur_path[2048];
    wchar_t wh[256], wp[2048], wa[128];
    HINTERNET s = NULL;
    int hop, ret = -1;
    uint8_t chunk[16384];

    if (out && cap)
        out[0] = 0;
    if (!host || !path || !user_agent)
        return -1;
    snprintf(cur_host, sizeof cur_host, "%s", host);
    snprintf(cur_path, sizeof cur_path, "%s", path);
    widen(user_agent, wa, 128);
    s = WinHttpOpen(wa, WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!s)
        return -1;
    WinHttpSetTimeouts(s, timeout_ms, timeout_ms, timeout_ms, timeout_ms);

    /* Explicit HTTPS-only, host-allowlisted redirect loop (never allow HTTPS->HTTP downgrade or off-allowlist hops) */
    for (hop = 0; hop < 6; hop++) {
        HINTERNET c = NULL, r = NULL;
        DWORD status = 0, sz = sizeof status, got = 0;
        wchar_t cl_buf[64], loc_w[2304];
        DWORD cl_sz = sizeof cl_buf, loc_sz = sizeof loc_w;
        uint64_t total = 0, done = 0;
        size_t n = 0;
        DWORD policy = WINHTTP_OPTION_REDIRECT_POLICY_NEVER;

        if (!host_allowed(cur_host, strlen(cur_host)))
            break;
        widen(cur_host, wh, 256);
        widen(cur_path, wp, 2048);
        c = WinHttpConnect(s, wh, INTERNET_DEFAULT_HTTPS_PORT, 0);
        if (c)
            r = WinHttpOpenRequest(c, L"GET", wp, NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
                                   WINHTTP_FLAG_SECURE);
        if (r)
            WinHttpSetOption(r, WINHTTP_OPTION_REDIRECT_POLICY, &policy, sizeof policy);
        if (r && WinHttpSendRequest(r, accept_hdr, accept_hdr ? (DWORD)-1L : 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
            WinHttpReceiveResponse(r, NULL) &&
            WinHttpQueryHeaders(r, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                                WINHTTP_HEADER_NAME_BY_INDEX, &status, &sz, WINHTTP_NO_HEADER_INDEX)) {
            if (status == 301 || status == 302 || status == 303 || status == 307 || status == 308) {
                char loc_u8[2304];
                int ok_redir = 0;
                if (WinHttpQueryHeaders(r, WINHTTP_QUERY_LOCATION, WINHTTP_HEADER_NAME_BY_INDEX, loc_w, &loc_sz,
                                        WINHTTP_NO_HEADER_INDEX) &&
                    WideCharToMultiByte(CP_UTF8, 0, loc_w, -1, loc_u8, (int)sizeof loc_u8, NULL, NULL) > 0) {
                    if (loc_u8[0] == '/' && loc_u8[1] != '/') {
                        snprintf(cur_path, sizeof cur_path, "%s", loc_u8);
                        ok_redir = 1;
                    } else if (split_url(loc_u8, cur_host, sizeof cur_host, cur_path, sizeof cur_path) == 0) {
                        ok_redir = 1;
                    }
                }
                WinHttpCloseHandle(r);
                WinHttpCloseHandle(c);
                if (!ok_redir)
                    break;
                continue;
            }
            if (WinHttpQueryHeaders(r, WINHTTP_QUERY_CONTENT_LENGTH, WINHTTP_HEADER_NAME_BY_INDEX, cl_buf, &cl_sz,
                                    WINHTTP_NO_HEADER_INDEX))
                total = (uint64_t)_wcstoui64(cl_buf, NULL, 10);
            if (fp) {
                if (status == 200) {
                    int aborted = 0;
                    for (;;) {
                        if (!WinHttpReadData(r, chunk, (DWORD)sizeof chunk, &got)) {
                            aborted = 1;
                            break;
                        }
                        if (!got)
                            break;
                        if (fwrite(chunk, 1, got, fp) != got) {
                            aborted = 1;
                            break;
                        }
                        done += got;
                        if (progress && progress(done, total, ctx) != 0) {
                            aborted = 1;
                            break;
                        }
                    }
                    if (!aborted && total > 0 && done != total)
                        aborted = 1;
                    ret = aborted ? -1 : 0;
                }
            } else if (out && cap) {
                int truncated = 0, read_err = 0;
                for (;;) {
                    if (n + 1 >= cap) {
                        uint8_t extra;
                        if (!WinHttpReadData(r, &extra, 1, &got))
                            read_err = 1;
                        else if (got > 0)
                            truncated = 1;
                        break;
                    }
                    if (!WinHttpReadData(r, out + n, (DWORD)(cap - 1 - n), &got)) {
                        read_err = 1;
                        break;
                    }
                    if (!got)
                        break;
                    n += got;
                }
                out[n] = 0;
                if (!read_err && !truncated && total > 0 && (uint64_t)n != total)
                    read_err = 1;
                ret = (read_err || truncated) ? -1 : (int)status;
            }
        }
        if (r)
            WinHttpCloseHandle(r);
        if (c)
            WinHttpCloseHandle(c);
        break;
    }
    WinHttpCloseHandle(s);
    return ret;
}

int http_get(const char *host, const char *path, const char *user_agent, char *out, size_t cap, int timeout_ms)
{
    if (!cap)
        return -1;
    return winhttp_get_common(host, path, user_agent, L"Accept: application/vnd.github+json\r\n", out, cap, NULL,
                              timeout_ms, NULL, NULL);
}

int http_get_url(const char *url, const char *user_agent, char *out, size_t cap, int timeout_ms)
{
    char host[256], path[2048];
    if (!cap || split_url(url, host, sizeof host, path, sizeof path) != 0)
        return -1;
    return winhttp_get_common(host, path, user_agent, NULL, out, cap, NULL, timeout_ms, NULL, NULL);
}

int http_download_file(const char *url, const char *user_agent, const char *dest_path, int timeout_ms,
                       HttpProgressFn progress, void *ctx)
{
    char host[256], path[2048];
    FILE *fp;
    int rc;
    if (!dest_path || split_url(url, host, sizeof host, path, sizeof path) != 0)
        return -1;
    fp = fopen(dest_path, "wb");
    if (!fp)
        return -1;
    rc = winhttp_get_common(host, path, user_agent, NULL, NULL, 0, fp, timeout_ms, progress, ctx);
    if (fclose(fp) != 0)
        rc = -1;
    if (rc != 0)
        remove(dest_path);
    return rc;
}

#else
#include <sys/wait.h>
#include <unistd.h>

static int curl_to_buf(const char *url, const char *user_agent, const char *accept_hdr, char *out, size_t cap,
                       int timeout_ms)
{
    int fd[2];
    pid_t pid;
    int status = 0;
    char tbuf[32];
    size_t n = 0;
    ssize_t r;

    if (!cap || !http_url_allowed(url))
        return -1;
    out[0] = 0;
    snprintf(tbuf, sizeof tbuf, "%d", timeout_ms > 1000 ? timeout_ms / 1000 : 1);
    if (pipe(fd) != 0)
        return -1;
    pid = fork();
    if (pid < 0) {
        close(fd[0]);
        close(fd[1]);
        return -1;
    }
    if (pid == 0) {
        char *argv[18];
        int k = 0;
        close(fd[0]);
        dup2(fd[1], STDOUT_FILENO);
        close(fd[1]);
        argv[k++] = (char *)"curl";
        argv[k++] = (char *)"-fsSL";
        argv[k++] = (char *)"--proto";
        argv[k++] = (char *)"=https";
        argv[k++] = (char *)"--proto-redir";
        argv[k++] = (char *)"=https";
        argv[k++] = (char *)"--max-redirs";
        argv[k++] = (char *)"5";
        argv[k++] = (char *)"--max-time";
        argv[k++] = tbuf;
        argv[k++] = (char *)"-A";
        argv[k++] = (char *)user_agent;
        if (accept_hdr) {
            argv[k++] = (char *)"-H";
            argv[k++] = (char *)accept_hdr;
        }
        argv[k++] = (char *)url;
        argv[k] = NULL;
        execvp("curl", argv);
        _exit(127);
    }
    close(fd[1]);
    {
        int truncated = 0;
        while (n + 1 < cap && (r = read(fd[0], out + n, cap - 1 - n)) > 0)
            n += (size_t)r;
        if (n + 1 >= cap) {
            char extra;
            if (read(fd[0], &extra, 1) > 0)
                truncated = 1;
        }
        close(fd[0]);
        out[n] = 0;
        if (waitpid(pid, &status, 0) < 0 || !WIFEXITED(status) || WEXITSTATUS(status) != 0 || truncated)
            return -1;
    }
    return 200;
}

int http_get(const char *host, const char *path, const char *user_agent, char *out, size_t cap, int timeout_ms)
{
    char url[2304];
    if (!host || !path || !cap)
        return -1;
    snprintf(url, sizeof url, "https://%s%s", host, path);
    return curl_to_buf(url, user_agent, "Accept: application/vnd.github+json", out, cap, timeout_ms);
}

int http_get_url(const char *url, const char *user_agent, char *out, size_t cap, int timeout_ms)
{
    return curl_to_buf(url, user_agent, NULL, out, cap, timeout_ms);
}

int http_download_file(const char *url, const char *user_agent, const char *dest_path, int timeout_ms,
                       HttpProgressFn progress, void *ctx)
{
    pid_t pid;
    int status = 0;
    char tbuf[32];
    (void)progress;
    (void)ctx;
    if (!dest_path || !http_url_allowed(url))
        return -1;
    snprintf(tbuf, sizeof tbuf, "%d", timeout_ms > 1000 ? timeout_ms / 1000 : 1);
    pid = fork();
    if (pid < 0)
        return -1;
    if (pid == 0) {
        char *argv[18];
        int k = 0;
        argv[k++] = (char *)"curl";
        argv[k++] = (char *)"-fsSL";
        argv[k++] = (char *)"--proto";
        argv[k++] = (char *)"=https";
        argv[k++] = (char *)"--proto-redir";
        argv[k++] = (char *)"=https";
        argv[k++] = (char *)"--max-redirs";
        argv[k++] = (char *)"5";
        argv[k++] = (char *)"--max-time";
        argv[k++] = tbuf;
        argv[k++] = (char *)"-A";
        argv[k++] = (char *)user_agent;
        argv[k++] = (char *)"-o";
        argv[k++] = (char *)dest_path;
        argv[k++] = (char *)url;
        argv[k] = NULL;
        execvp("curl", argv);
        _exit(127);
    }
    if (waitpid(pid, &status, 0) < 0 || !WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        remove(dest_path);
        return -1;
    }
    return 0;
}
#endif
