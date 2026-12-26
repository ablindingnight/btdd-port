/* Tiny HTTPS GET and streaming file download for the launcher's opt-in Check & Upgrade feature.
 * Windows: WinHTTP (system DLL, zero third-party deps). POSIX: execvp("curl", ...) with no shell.
 * Sends only a generic User-Agent: no cookies, ids, or personal data. */
#ifndef BTDD_HTTP_GET_H
#define BTDD_HTTP_GET_H
#include <stddef.h>
#include <stdint.h>

/* Return 0 to continue downloading, non-zero to abort cleanly. */
typedef int (*HttpProgressFn)(uint64_t done, uint64_t total, void *ctx);

/* 1 iff url is https:// on an official GitHub release host (github.com / *.githubusercontent.com / api.github.com). */
int http_url_allowed(const char *url);

/* GET https://<host><path> into out (NUL-terminated, cut at cap - 1). Returns HTTP status, or -1 on failure. */
int http_get(const char *host, const char *path, const char *user_agent, char *out, size_t cap, int timeout_ms);

/* GET an allowlisted https:// URL into out (follows redirects). Returns HTTP status, or -1 on failure. */
int http_get_url(const char *url, const char *user_agent, char *out, size_t cap, int timeout_ms);

/* Stream an allowlisted https:// URL directly to dest_path (follows redirects). Returns 0 on HTTP 200, -1 on error/cancel. */
int http_download_file(const char *url, const char *user_agent, const char *dest_path, int timeout_ms,
                       HttpProgressFn progress, void *ctx);

#endif
