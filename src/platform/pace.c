/* High-refresh-rate presentation pacer & optional sub-frame motion smoothing (see pace.h). */
#include "pace.h"
#include <string.h>

const char *const pace_mode_names[PRESENT_COUNT] = {"auto", "60", "match", "unlocked"};

static int ascii_icmp(const char *a, const char *b)
{
    for (; *a && *b; a++, b++) {
        unsigned char ca = (unsigned char)*a, cb = (unsigned char)*b;
        if (ca >= 'A' && ca <= 'Z')
            ca = (unsigned char)(ca - 'A' + 'a');
        if (cb >= 'A' && cb <= 'Z')
            cb = (unsigned char)(cb - 'A' + 'a');
        if (ca != cb)
            return (int)ca - (int)cb;
    }
    return (int)(unsigned char)*a - (int)(unsigned char)*b;
}

int pace_mode_from_name(const char *name)
{
    int i;
    if (!name || !name[0])
        return -1;
    for (i = 0; i < PRESENT_COUNT; i++)
        if (!ascii_icmp(name, pace_mode_names[i]))
            return i;
    if (!ascii_icmp(name, "60hz"))
        return PRESENT_60;
    return -1;
}

static double clamp_hz(double hz)
{
    if (!(hz >= 24.0 && hz <= 480.0))
        return 60.0;
    return hz;
}

void pace_configure(Pace *p, double display_hz, int mode, int smooth_motion)
{
    double prev_hz = p->target_hz;
    int prev_mode = p->mode;
    p->display_hz = clamp_hz(display_hz);
    p->mode = (mode >= 0 && mode < PRESENT_COUNT) ? mode : PRESENT_AUTO;
    p->smooth_motion = smooth_motion != 0;

    if (p->mode == PRESENT_60) {
        p->target_hz = p->sim_hz;
        p->present_period_ns = p->sim_period_ns;
    } else if (p->mode == PRESENT_UNLOCKED) {
        p->target_hz = p->display_hz > p->sim_hz ? p->display_hz : p->sim_hz;
        p->present_period_ns = 0;
    } else if (p->mode == PRESENT_MATCH) {
        p->target_hz = p->display_hz > p->sim_hz ? p->display_hz : p->sim_hz;
        p->present_period_ns = (uint64_t)(1e9 / p->target_hz + 0.5);
    } else {
        /* PRESENT_AUTO: 60 Hz on standard screens; match native Hz on 90/120/144+ Hz displays */
        if (p->display_hz >= 75.0) {
            p->target_hz = p->display_hz;
            p->present_period_ns = (uint64_t)(1e9 / p->target_hz + 0.5);
        } else {
            p->target_hz = p->sim_hz;
            p->present_period_ns = p->sim_period_ns;
        }
    }
    if (p->target_hz != prev_hz || p->mode != prev_mode)
        p->deadline_valid = 0; /* rebase cleanly on next present */
}

void pace_rebase(Pace *p, uint64_t now_ns)
{
    p->last_sim_ns = now_ns;
    p->next_present_ns = now_ns;
    p->deadline_valid = 0;
}

void pace_init(Pace *p, double sim_hz, double display_hz, int mode, int smooth_motion, uint64_t now_ns)
{
    memset(p, 0, sizeof *p);
    p->sim_hz = (sim_hz >= 24.0 && sim_hz <= 240.0) ? sim_hz : 60.098813897440515;
    p->sim_period_ns = (uint64_t)(1e9 / p->sim_hz + 0.5);
    pace_configure(p, display_hz, mode, smooth_motion);
    pace_rebase(p, now_ns);
}

int pace_is_high_refresh(const Pace *p)
{
    return p->mode == PRESENT_UNLOCKED || p->target_hz >= 75.0;
}

void pace_note_sim_frame(Pace *p, uint64_t now_ns)
{
    p->last_sim_ns = now_ns;
    p->sim_frames++;
}

int pace_should_present(Pace *p, uint64_t now_ns)
{
    if (p->mode == PRESENT_UNLOCKED || p->present_period_ns == 0) {
        p->present_frames++;
        return 1;
    }
    if (!p->deadline_valid) {
        p->next_present_ns = now_ns + p->present_period_ns;
        p->deadline_valid = 1;
        p->present_frames++;
        return 1;
    }
    if (now_ns < p->next_present_ns)
        return 0;
    /* Skip any elapsed periods arithmetically in O(1) so stalls never trigger catch-up bursts */
    {
        uint64_t behind = now_ns - p->next_present_ns;
        uint64_t skips = behind / p->present_period_ns + 1ULL;
        p->next_present_ns += skips * p->present_period_ns;
    }
    p->present_frames++;
    return 1;
}

float pace_subframe_alpha(const Pace *p, uint64_t now_ns)
{
    uint64_t dt;
    float a;
    if (!p->sim_period_ns || now_ns <= p->last_sim_ns)
        return 0.0f;
    dt = now_ns - p->last_sim_ns;
    if (dt >= p->sim_period_ns)
        return 1.0f;
    a = (float)((double)dt / (double)p->sim_period_ns);
    if (a < 0.0f)
        a = 0.0f;
    if (a > 1.0f)
        a = 1.0f;
    return a;
}

uint64_t pace_sleep_ns(const Pace *p, uint64_t now_ns, uint64_t next_sim_ns)
{
    uint64_t wake = next_sim_ns;
    uint64_t margin;
    if (p->mode == PRESENT_UNLOCKED)
        return 0;
    if (pace_is_high_refresh(p) && p->deadline_valid && p->next_present_ns > now_ns &&
        (wake == 0 || p->next_present_ns < wake))
        wake = p->next_present_ns;
    if (wake <= now_ns)
        return 0;
    /* Leave a short precision spin tail (0.5 ms) so wakes hit within sub-ms without burning CPU */
    margin = 500000ULL;
    if (wake - now_ns <= margin)
        return 0;
    {
        uint64_t sl = (wake - now_ns) - margin;
        if (sl > 4000000ULL)
            sl = 4000000ULL; /* cap to 4 ms so input/netplay stay snappy */
        return sl;
    }
}

void pace_blend_argb(const uint32_t *prev, const uint32_t *cur, uint32_t *out, int w, int h, float alpha)
{
    size_t n = (size_t)w * (size_t)h;
    unsigned t, inv;
    size_t i;
    if (!prev || !cur || !out || w <= 0 || h <= 0)
        return;
    if (alpha <= 0.02f) {
        if (out != prev)
            memcpy(out, prev, n * sizeof(uint32_t));
        return;
    }
    if (alpha >= 0.98f) {
        if (out != cur)
            memcpy(out, cur, n * sizeof(uint32_t));
        return;
    }
    t = (unsigned)(alpha * 256.0f + 0.5f);
    if (t > 256u)
        t = 256u;
    inv = 256u - t;
    for (i = 0; i < n; i++) {
        uint32_t a = prev[i];
        uint32_t b = cur[i];
        if (a == b) {
            out[i] = b;
            continue;
        }
        uint32_t rb = (((a & 0x00FF00FFu) * inv + (b & 0x00FF00FFu) * t + 0x00800080u) >> 8) & 0x00FF00FFu;
        uint32_t g = (((a & 0x0000FF00u) * inv + (b & 0x0000FF00u) * t + 0x00008000u) >> 8) & 0x0000FF00u;
        out[i] = 0xFF000000u | rb | g;
    }
}
