/* See update.h. */
#include "update.h"
#include "platform/http_get.h"
#include <stdlib.h>
#include <string.h>

int update_parse(const char *json, char *tag, size_t len)
{
    const char *p = json ? strstr(json, "\"tag_name\"") : NULL;
    size_t n = 0;
    tag[0] = 0;
    if (!p || !(p = strchr(p + 10, ':')))
        return -1;
    while (*++p == ' ' || *p == '\t' || *p == '\r' || *p == '\n')
        ;
    if (*p++ != '"')
        return -1;
    while (p[n] && p[n] != '"' && n + 1 < len)
        n++;
    if (!n || p[n] != '"')
        return -1;
    memcpy(tag, p, n);
    tag[n] = 0;
    return 0;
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
    if (!d || !*d) /* no number in it */
        return 0;
    parts(theirs, a);
    parts(ours, b);
    for (i = 0; i < 3; i++)
        if (a[i] != b[i])
            return a[i] > b[i];
    return 0;
}

static int SDLCALL run(void *p)
{
    Update *u = p;
    static char body[64 * 1024];
    char tag[32];
    if (http_get(UPDATE_HOST, UPDATE_PATH, UPDATE_AGENT, body, sizeof body, 5000) == 200 &&
        update_parse(body, tag, sizeof tag) == 0)
        SDL_snprintf(u->tag, sizeof u->tag, "%s", tag);
    else
        u->tag[0] = 0;
    SDL_SetAtomicInt(&u->done, 1);
    return 0;
}

void update_start(Update *u)
{
    if (u->th)
        return;
    SDL_SetAtomicInt(&u->done, 0);
    u->th = SDL_CreateThread(run, "update", u);
}

int update_finished(Update *u)
{
    if (!u->th || !SDL_GetAtomicInt(&u->done))
        return 0;
    SDL_WaitThread(u->th, NULL);
    u->th = NULL;
    return 1;
}

void update_wait(Update *u)
{
    if (u->th) {
        SDL_WaitThread(u->th, NULL);
        u->th = NULL;
    }
}
