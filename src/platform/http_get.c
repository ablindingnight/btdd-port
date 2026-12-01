/* See http_get.h. */
#include "http_get.h"

#ifdef _WIN32
#include <windows.h>
#include <winhttp.h>

static void widen(const char *s, wchar_t *w, int n)
{
    if (MultiByteToWideChar(CP_UTF8, 0, s, -1, w, n) <= 0)
        w[0] = 0;
}

int http_get(const char *host, const char *path, const char *user_agent, char *out, size_t cap, int timeout_ms)
{
    wchar_t wh[256], wp[512], wa[128];
    HINTERNET s = NULL, c = NULL, r = NULL;
    DWORD status = 0, sz = sizeof status, got;
    size_t n = 0;
    int ret = -1;
    if (!cap)
        return -1;
    out[0] = 0;
    widen(host, wh, 256);
    widen(path, wp, 512);
    widen(user_agent, wa, 128);
    s = WinHttpOpen(wa, WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!s)
        return -1;
    WinHttpSetTimeouts(s, timeout_ms, timeout_ms, timeout_ms, timeout_ms);
    c = WinHttpConnect(s, wh, INTERNET_DEFAULT_HTTPS_PORT, 0);
    if (c)
        r = WinHttpOpenRequest(c, L"GET", wp, NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE);
    if (r && WinHttpSendRequest(r, L"Accept: application/vnd.github+json\r\n", (DWORD)-1L, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
        WinHttpReceiveResponse(r, NULL) &&
        WinHttpQueryHeaders(r, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &status,
                            &sz, WINHTTP_NO_HEADER_INDEX)) {
        while (n + 1 < cap && WinHttpReadData(r, out + n, (DWORD)(cap - 1 - n), &got) && got)
            n += got;
        out[n] = 0;
        ret = (int)status;
    }
    if (r)
        WinHttpCloseHandle(r);
    if (c)
        WinHttpCloseHandle(c);
    WinHttpCloseHandle(s);
    return ret;
}
#else
int http_get(const char *host, const char *path, const char *user_agent, char *out, size_t cap, int timeout_ms)
{
    (void)host, (void)path, (void)user_agent, (void)timeout_ms;
    if (cap)
        out[0] = 0;
    return -1; /* no HTTPS client off Windows yet: the update check stays silent */
}
#endif
