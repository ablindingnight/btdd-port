/* Unit tests for Phase 3.4 high-refresh-rate display pacing, stall recovery & ARGB8888 temporal blend. */
#include "platform/pace.h"
#include <math.h>
#include <stdio.h>

static int failed;
static void check(int ok, const char *what)
{
    printf("%s: %s\n", ok ? "ok  " : "FAIL", what);
    failed |= !ok;
}

static int simulate_unified_loop(double display_hz, int mode, int smooth, uint64_t duration_ns, uint64_t *out_sims,
                                 uint64_t *out_presents, uint64_t *out_short_gaps)
{
    const double sim_hz = 60.098813897440515;
    const uint64_t sim_period = (uint64_t)(1e9 / sim_hz + 0.5);
    Pace p;
    uint64_t now = 1000000000ULL;
    uint64_t end = now + duration_ns;
    uint64_t next_sim = now;
    uint64_t last_present = 0;
    uint64_t sims = 0, presents = 0, short_gaps = 0;

    pace_init(&p, sim_hz, display_hz, mode, smooth, now);
    while (now < end) {
        int hi = pace_is_high_refresh(&p);
        int run_sim = now >= next_sim;
        if (run_sim) {
            next_sim += sim_period;
            sims++;
            pace_note_sim_frame(&p, now);
            if (!hi || pace_should_present(&p, now)) {
                if (last_present && (now - last_present) < 2000000ULL)
                    short_gaps++;
                last_present = now;
                presents++;
            }
        } else if (hi && sims > 0 && pace_should_present(&p, now)) {
            if (last_present && (now - last_present) < 2000000ULL)
                short_gaps++;
            last_present = now;
            presents++;
        }
        /* Step clock cleanly to the next simulation or presentation boundary */
        {
            uint64_t nxt = next_sim;
            if (hi && p.deadline_valid && p.next_present_ns < nxt)
                nxt = p.next_present_ns;
            if (nxt <= now)
                nxt = now + 250000ULL;
            now = nxt;
        }
    }
    *out_sims = sims;
    *out_presents = presents;
    *out_short_gaps = short_gaps;
    return 0;
}

int main(void)
{
    const double sim_hz = 60.098813897440515;

    /* 1. Mode parsing & case insensitivity */
    check(pace_mode_from_name("auto") == PRESENT_AUTO && pace_mode_from_name("60") == PRESENT_60 &&
              pace_mode_from_name("60Hz") == PRESENT_60 && pace_mode_from_name("MATCH") == PRESENT_MATCH &&
              pace_mode_from_name("unlocked") == PRESENT_UNLOCKED && pace_mode_from_name("bogus") == -1,
          "pace_mode_from_name: parses all modes case-insensitively and rejects invalid names");

    /* 2. Auto mode selects 60 Hz on standard screens, native Hz on 90/120/144 Hz, handles 0 Hz dummy */
    {
        Pace p60, p90, p120, p144, p0, pcap;
        pace_init(&p60, sim_hz, 60.0, PRESENT_AUTO, 0, 0);
        pace_init(&p90, sim_hz, 90.0, PRESENT_AUTO, 0, 0);
        pace_init(&p120, sim_hz, 120.0, PRESENT_AUTO, 0, 0);
        pace_init(&p144, sim_hz, 144.0, PRESENT_AUTO, 0, 0);
        pace_init(&p0, sim_hz, 0.0, PRESENT_AUTO, 0, 0);
        pace_init(&pcap, sim_hz, 144.0, PRESENT_60, 0, 0);
        check(!pace_is_high_refresh(&p60) && pace_is_high_refresh(&p90) && p90.target_hz == 90.0 &&
                  pace_is_high_refresh(&p120) && p120.target_hz == 120.0 && pace_is_high_refresh(&p144) &&
                  p144.target_hz == 144.0 && !pace_is_high_refresh(&p0) && p0.display_hz == 60.0 &&
                  !pace_is_high_refresh(&pcap) && fabs(pcap.target_hz - sim_hz) < 0.01,
              "pace_init: auto selects 60/90/120/144 Hz cleanly, handles 0 Hz dummy, honors PRESENT_60 battery cap");
    }

    /* 3. Unified simulation + presentation loop cadence at 60/90/120/144 Hz (Codex P1 regression) */
    {
        static const double hz_list[4] = {60.0, 90.0, 120.0, 144.0};
        int all_ok = 1;
        for (int i = 0; i < 4; i++) {
            for (int sm = 0; sm <= 1; sm++) {
                uint64_t sims = 0, pres = 0, gaps = 0;
                double expected = (hz_list[i] < 75.0) ? sim_hz : hz_list[i];
                simulate_unified_loop(hz_list[i], PRESENT_AUTO, sm, 2000000000ULL, &sims, &pres, &gaps);
                double meas_hz = (double)pres / 2.0;
                double sim_meas = (double)sims / 2.0;
                if (fabs(meas_hz - expected) > 1.5 || fabs(sim_meas - sim_hz) > 1.0 || gaps != 0) {
                    printf("  cadence mismatch at %.0fHz smooth=%d: pres=%.1fHz (want %.1f), sim=%.1fHz, gaps=%llu\n",
                           hz_list[i], sm, meas_hz, expected, sim_meas, (unsigned long long)gaps);
                    all_ok = 0;
                }
            }
        }
        check(all_ok, "unified loop cadence: exact 60/90/120/144 Hz submissions/s with 0 double-submits (smooth on & off)");
    }

    /* 4. Short stall (99 ms) & long stall (2 s) produce zero catch-up bursts (Codex P1 secondary) */
    {
        static const double hz_list[3] = {90.0, 120.0, 144.0};
        int no_burst = 1;
        for (int i = 0; i < 3; i++) {
            Pace p;
            int hits_99 = 0, hits_2s = 0;
            pace_init(&p, sim_hz, hz_list[i], PRESENT_AUTO, 0, 0);
            (void)pace_should_present(&p, 0);
            for (int k = 0; k < 20; k++)
                hits_99 += pace_should_present(&p, 99000000ULL);
            for (int k = 0; k < 20; k++)
                hits_2s += pace_should_present(&p, 2099000000ULL);
            if (hits_99 != 1 || hits_2s != 1)
                no_burst = 0;
        }
        check(no_burst, "stall recovery: 99 ms and 2 s stalls emit exactly 1 present (zero catch-up bursts)");
    }

    /* 5. Rebase & mode-change invalidation + sub-frame alpha clamping */
    {
        Pace p;
        pace_init(&p, sim_hz, 120.0, PRESENT_AUTO, 1, 1000000000ULL);
        int first = pace_should_present(&p, 1000000000ULL);
        int early = pace_should_present(&p, 1004000000ULL);
        int due = pace_should_present(&p, 1009000000ULL);
        pace_configure(&p, 144.0, PRESENT_AUTO, 1); /* must invalidate old deadline */
        int after_cfg = !p.deadline_valid && pace_should_present(&p, 1009500000ULL) == 1 &&
                        pace_should_present(&p, 1009500000ULL) == 0;
        pace_note_sim_frame(&p, 1000000000ULL);
        float a0 = pace_subframe_alpha(&p, 1000000000ULL);
        float amid = pace_subframe_alpha(&p, 1000000000ULL + p.sim_period_ns / 2);
        float a1 = pace_subframe_alpha(&p, 1000000000ULL + p.sim_period_ns * 2);
        check(first == 1 && early == 0 && due == 1 && after_cfg &&
                  a0 == 0.0f && amid > 0.48f && amid < 0.52f && a1 == 1.0f,
              "pace cadence & rebase: 120->144 Hz invalidates deadline cleanly & alpha clamps to [0, 1]");
    }

    /* 6. Hybrid sleep calculation caps at 4 ms and leaves 0.5 ms spin tail */
    {
        Pace p120, punl;
        pace_init(&p120, sim_hz, 120.0, PRESENT_AUTO, 0, 0);
        (void)pace_should_present(&p120, 0);
        pace_init(&punl, sim_hz, 120.0, PRESENT_UNLOCKED, 0, 0);
        uint64_t sl_far = pace_sleep_ns(&p120, 0, 16000000ULL);
        uint64_t sl_mid = pace_sleep_ns(&p120, 6000000ULL, 16000000ULL);
        uint64_t sl_spin = pace_sleep_ns(&p120, 8000000ULL, 16000000ULL);
        uint64_t sl_unl = pace_sleep_ns(&punl, 0, 16000000ULL);
        check(sl_far == 4000000ULL && sl_mid > 1500000ULL && sl_mid < 2000000ULL &&
                  sl_spin == 0 && sl_unl == 0,
              "pace_sleep_ns: caps at 4 ms, leaves 0.5 ms precision spin margin, 0 when unlocked");
    }

    /* 7. Fixed-point ARGB8888 temporal blend accuracy & edge endpoints */
    {
        uint32_t prev[4] = {0xFF000000u, 0xFF102030u, 0xFFFFFFFFu, 0xFF804020u};
        uint32_t cur[4] = {0xFFFFFFFFu, 0xFF506070u, 0xFF000000u, 0xFF804020u};
        uint32_t out[4] = {0};
        pace_blend_argb(prev, cur, out, 4, 1, 0.0f);
        int ok0 = (out[0] == prev[0] && out[1] == prev[1] && out[2] == prev[2] && out[3] == prev[3]);
        pace_blend_argb(prev, cur, out, 4, 1, 1.0f);
        int ok1 = (out[0] == cur[0] && out[1] == cur[1] && out[2] == cur[2] && out[3] == cur[3]);
        pace_blend_argb(prev, cur, out, 4, 1, 0.5f);
        int okm = (out[0] == 0xFF808080u && out[1] == 0xFF304050u && out[2] == 0xFF808080u && out[3] == 0xFF804020u);
        check(ok0 && ok1 && okm, "pace_blend_argb: exact endpoint preservation & midpoint rounding with 0xFF alpha");
    }

    printf("%s\n", failed ? "FAIL" : "PASS");
    return failed;
}
