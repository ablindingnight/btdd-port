/* A tiny HTTPS GET for the launcher's opt-in update check (WinHTTP on Windows; elsewhere it reports failure, so the
 * check stays silent). Sends only a generic User-Agent: no cookies, ids or personal data. */
#ifndef BTDD_HTTP_GET_H
#define BTDD_HTTP_GET_H
#include <stddef.h>

/* GET https://<host><path> into out (NUL-terminated, cut at cap - 1). Returns the HTTP status, or -1 on failure. */
int http_get(const char *host, const char *path, const char *user_agent, char *out, size_t cap, int timeout_ms);

#endif
