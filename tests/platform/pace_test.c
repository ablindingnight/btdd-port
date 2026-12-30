/* Unit tests for Phase 3.4 high-refresh presentation pacer & sub-frame temporal smoothing. */
#include "platform/pace.h"
#include <math.h>
#include <stdio.h>

static int failed;
static void check(int ok, const char *what)
{
    printf("%s: %s\n", ok ? "ok  " : "FAIL", what);
    failed |= !ok;
}

int main(void)
{
    const double sim_hz = 60.098813897440515;

    /* 1. Mode parsing & display Hz sanitization */
    check(pace_mode_from_name("auto") == PRESENT_AUTO && pace_mode_from_name("60") == PRESENT_60 &&
              pace_mode_from_name("60Hz") == PRESENT_60 && pace_mode_from_name("match") == PRESENT_MATCH &&
              pace_mode_from_name("unlocked") == PRESENT_UNLOCKED && pace_mode_from_name("bogus") == -1,
          "pace_mode_from_name: parses all modes case-insensitively and rejects invalid names");

    /* 2. Auto picks 60 Hz on 60 Hz screen, 90 Hz on Steam Deck OLED, 120/144 Hz on high-refresh monitors */
    {
        Pace p60, p90, p120, p144, p0, plock;
        pace_init(&p60, sim_hz, 60.0, PRESENT_AUTO, 0, 1000000ULL);
        pace_init(&p90, sim_hz, 90.0, PRESENT_AUTO, 1, 1000000ULL);
        pace_init(&p120, sim_hz, 120.0, PRESENT_AUTO, 1, 1000000ULL);
        pace_init(&p144, sim_hz, 144.0, PRESENT_AUTO, 1, 1000000ULL);
        pace_init(&p0, sim_hz, 0.0, PRESENT_AUTO, 1, 1000000ULL);
        pace_init(&plock, sim_hz, 144.0, PRESENT_60, 1, 1000000ULL);
        check(!pace_is_high_refresh(&p60) && !pace_is_high_refresh(&p0) && !pace_is_high_refresh(&plock) &&
                  pace_is_high_refresh(&p90) && pace_is_high_refresh(&p120) && pace_is_high_refresh(&p144) &&
                  fabs(p90.target_hz - 90.0) < 0.01 && fabs(p120.target_hz - 120.0) < 0.01 &&
                  fabs(p144.target_hz - 144.0) < 0.01 && fabs(plock.target_hz - sim_hz) < 0.01,
              "pace_init: auto selects 60/90/120/144 Hz cleanly, handles 0 Hz dummy, honors PRESENT_60 battery cap");
    }

    /* 3. Sub-frame phase alpha clamping & 120 Hz presentation cadence */
    {
        Pace p;
        uint64_t t0 = 100000000ULL;
        pace_init(&p, sim_hz, 120.0, PRESENT_MATCH, 1, t0);
        pace_note_sim_frame(&p, t0);
        {
            float a0 = pace_subframe_alpha(&p, t0);
            float a_half = pace_subframe_alpha(&p, t0 + p.sim_period_ns / 2);
            float a_end = pace_subframe_alpha(&p, t0 + p.sim_period_ns * 2);
            int p1 = pace_should_present(&p, t0);
            int p2 = pace_should_present(&p, t0 + 1000000ULL); /* 1 ms later: not yet due at 120 Hz (8.33 ms) */
            int p3 = pace_should_present(&p, t0 + 9000000ULL); /* 9 ms later: due! */
            check(a0 == 0.0f && fabsf(a_half - 0.5f) < 0.01f && a_end == 1.0f && p1 == 1 && p2 == 0 && p3 == 1 &&
                      p.present_frames == 2,
                  "pace cadence: 120 Hz present interval & sub-frame alpha in [0, 1]");
        }
    }

    /* 4. Sleep duration capping (<= 4 ms, 0 in PRESENT_UNLOCKED) */
    {
        Pace p, pu;
        uint64_t t0 = 100000000ULL;
        pace_init(&p, sim_hz, 120.0, PRESENT_AUTO, 0, t0);
        pace_init(&pu, sim_hz, 144.0, PRESENT_UNLOCKED, 0, t0);
        p.next_present_ns = t0 + 8333333ULL;
        {
            uint64_t s_long = pace_sleep_ns(&p, t0, t0 + 16600000ULL);
            uint64_t s_near = pace_sleep_ns(&p, t0 + 8000000ULL, t0 + 16600000ULL);
            uint64_t s_unl = pace_sleep_ns(&pu, t0, t0 + 16600000ULL);
            check(s_long == 4000000ULL && s_near == 0ULL && s_unl == 0ULL,
                  "pace_sleep_ns: caps at 4 ms, leaves 0.5 ms precision spin margin, 0 when unlocked");
        }
    }

    /* 5. Fixed-point ARGB8888 temporal blend accuracy */
    {
        uint32_t prev[4] = {0xFF000000u, 0xFFFF0000u, 0xFF102030u, 0xFF123456u};
        uint32_t cur[4]  = {0xFFFFFFFFu, 0xFF00FF00u, 0xFF304050u, 0xFF123456u};
        uint32_t out0[4], outh[4], out1[4];
        pace_blend_argb(prev, cur, out0, 4, 1, 0.0f);
        pace_blend_argb(prev, cur, outh, 4, 1, 0.5f);
        pace_blend_argb(prev, cur, out1, 4, 1, 1.0f);
        check(out0[0] == prev[0] && out0[1] == prev[1] && out1[0] == cur[0] && out1[1] == cur[1] &&
                  outh[0] == 0xFF808080u && outh[1] == 0xFF808000u && outh[2] == 0xFF203040u &&
                  outh[3] == 0xFF123456u,
              "pace_blend_argb: exact endpoint preservation & midpoint rounding with 0xFF alpha");
    }

    printf("%s\n", failed ? "FAIL" : "PASS");
    return failed;
}
