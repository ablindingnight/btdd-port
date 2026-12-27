/* A real SDL update worker with a delayed, offline metadata response. */
#include "launcher/update.h"
#include "platform/http_get.h"
#include <stdio.h>

static SDL_Semaphore *entered, *resume_worker;

int http_get(const char *host, const char *path, const char *agent, char *out, size_t cap, int timeout)
{
    (void)host;
    (void)path;
    (void)agent;
    (void)out;
    (void)cap;
    (void)timeout;
    SDL_SignalSemaphore(entered);
    SDL_WaitSemaphoreTimeout(resume_worker, 10000);
    return -1; /* no asset metadata, so the upgrade should become retryable */
}

int http_get_url(const char *url, const char *agent, char *out, size_t cap, int timeout)
{
    (void)url;
    (void)agent;
    (void)out;
    (void)cap;
    (void)timeout;
    return -1;
}

int http_url_allowed(const char *url)
{
    (void)url;
    return 0;
}

int http_download_file(const char *url, const char *agent, const char *dest, int timeout, HttpProgressFn fn, void *ctx)
{
    (void)url;
    (void)agent;
    (void)dest;
    (void)timeout;
    (void)fn;
    (void)ctx;
    return -1;
}

static int run_case(int upgrade)
{
    Update u;
    int ph = UPD_IDLE, ok;
    update_init(&u, ".");
    SDL_snprintf(u.tag, sizeof u.tag, "v1.0.0");
    if (upgrade)
        update_start_upgrade(&u);
    else
        update_start(&u, 1);
    ok = u.th && SDL_WaitSemaphoreTimeout(entered, 5000);
    update_snapshot(&u, &ph, NULL, NULL, NULL, 0);
    ok = ok && update_blocks_play(ph) == upgrade;
    printf("%s: stalled %s, phase=%d, blocks_play=%d\n", ok ? "PASS" : "FAIL",
           upgrade ? "cached upgrade" : "normal check", ph, update_blocks_play(ph));
    SDL_SignalSemaphore(resume_worker);
    update_wait(&u);
    return ok && !update_blocks_play(u.phase) && (!upgrade || u.phase == UPD_ERROR);
}

int main(void)
{
    int ok;
    if (update_detect_platform(".") == UPD_PLAT_NONE) {
        puts("SKIP: self-upgrade unavailable on this platform");
        return 0;
    }
    entered = SDL_CreateSemaphore(0);
    resume_worker = SDL_CreateSemaphore(0);
    ok = entered && resume_worker && run_case(0) && run_case(1);
    SDL_DestroySemaphore(entered);
    SDL_DestroySemaphore(resume_worker);
    puts(ok ? "PASS: admission and recovery" : "FAIL: admission or recovery");
    return ok ? 0 : 1;
}
