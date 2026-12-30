/* Unit tests for Phase 3.3 host-side audio DSP, recovery fades, skip accounting, defensive filtering & telemetry. */
#include "platform/audio_dsp.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define PI_D 3.14159265358979323846

static int failed;
static void check(int ok, const char *what)
{
    printf("%s: %s\n", ok ? "ok  " : "FAIL", what);
    failed |= !ok;
}

static float rms_sine(int mode, double freq_hz, int rate)
{
    AudioDsp d;
    float buf[2048];
    double sum = 0.0;
    audio_dsp_init(&d, rate, mode);
    for (int i = 0; i < 2048; i++)
        buf[i] = 0.5f * (float)sin(2.0 * PI_D * freq_hz * (double)i / (double)rate);
    audio_dsp_process(&d, buf, 2048);
    /* Measure steady-state second half */
    for (int i = 1024; i < 2048; i++)
        sum += (double)buf[i] * (double)buf[i];
    return (float)sqrt(sum / 1024.0);
}

int main(void)
{
    /* 1. AUDIO_DSP_OFF is bit-exact pass-through when no discontinuity fade is pending */
    {
        AudioDsp d;
        float ref[64], buf[64];
        audio_dsp_init(&d, 48000, AUDIO_DSP_OFF);
        for (int i = 0; i < 64; i++)
            ref[i] = buf[i] = (float)(i - 32) / 64.0f;
        audio_dsp_process(&d, buf, 64);
        check(memcmp(ref, buf, sizeof ref) == 0 && d.stats.samples_processed == 64 &&
                  d.stats.clipped_samples == 0 && d.stats.queue_discontinuities == 0,
              "AUDIO_DSP_OFF: bit-exact pass-through with zero clipped samples");
    }

    /* 2. Clipped-sample telemetry counts |x| >= 0.999 separately from discontinuities */
    {
        AudioDsp d;
        float buf[8] = {0.2f, 1.0f, -1.0f, 0.9995f, -0.5f, 0.0f, 0.8f, -0.999f};
        audio_dsp_init(&d, 48000, AUDIO_DSP_OFF);
        audio_dsp_process(&d, buf, 8);
        check(d.stats.clipped_samples == 4 && d.stats.queue_discontinuities == 0 && d.stats.peak_in >= 0.9999f,
              "telemetry: counts clipped samples separately from queue discontinuities");
    }

    /* 3. Click-free recovery fade-in counts on delivery, deduplicates repeated gaps, ramps 0 -> 1 */
    {
        AudioDsp d;
        float buf[128];
        int mono_ok = 1;
        audio_dsp_init(&d, 48000, AUDIO_DSP_OFF);
        audio_dsp_note_discontinuity(&d, 1);
        audio_dsp_note_discontinuity(&d, 1); /* same gap must not double-count */
        check(d.stats.queue_discontinuities == 1 && d.stats.fades_applied == 0,
              "recovery fade: deduplicates repeated gap signals & defers fades_applied until audio arrives");
        for (int i = 0; i < 128; i++)
            buf[i] = 0.5f;
        audio_dsp_process(&d, buf, 128);
        for (int i = 1; i < d.fade_len; i++)
            if (buf[i] < buf[i - 1])
                mono_ok = 0;
        check(buf[0] == 0.0f && mono_ok && fabsf(buf[127] - 0.5f) < 1e-6f &&
                  d.stats.queue_discontinuities == 1 && d.stats.fades_applied == 1 && d.fade_pos == 0,
              "recovery fade: raised-cosine ramp 0 -> 1 over fade_len with exact telemetry");
    }

    /* 4. Host skipped-sample accounting & single recovery fade after multi-block skip */
    {
        AudioDsp d;
        float buf[128];
        audio_dsp_init(&d, 48000, AUDIO_DSP_CLEAN);
        audio_dsp_note_skipped(&d, 799, 1);
        audio_dsp_note_skipped(&d, 799, 1);
        for (int i = 0; i < 128; i++)
            buf[i] = 0.4f;
        audio_dsp_process(&d, buf, 128);
        check(d.stats.skipped_samples == 1598 && d.stats.queue_discontinuities == 1 &&
                  d.stats.fades_applied == 1 && buf[0] == 0.0f,
              "skip recovery: counts skipped_samples, deduplicates gap, fades next delivered block");
    }

    /* 5. Band-limited AUDIO_DSP_CLEAN preserves 1 kHz passband and attenuates 20 kHz aliasing */
    {
        float r_1k_off = rms_sine(AUDIO_DSP_OFF, 1000.0, 48000);
        float r_1k_clean = rms_sine(AUDIO_DSP_CLEAN, 1000.0, 48000);
        float r_20k_off = rms_sine(AUDIO_DSP_OFF, 20000.0, 48000);
        float r_20k_clean = rms_sine(AUDIO_DSP_CLEAN, 20000.0, 48000);
        float gain_1k = r_1k_clean / r_1k_off;
        float gain_20k = r_20k_clean / r_20k_off;
        printf("  band-limited gains: 1kHz=%.3f, 20kHz=%.3f\n", gain_1k, gain_20k);
        check(gain_1k > 0.96f && gain_1k < 1.02f && gain_20k < 0.35f,
              "AUDIO_DSP_CLEAN: 1 kHz passband flat (>0.96) & 20 kHz stopband attenuated (<0.35)");
    }

    /* 6. Soft-knee limiter keeps hot transients strictly inside (-1, 1) with no NaN/Inf */
    {
        AudioDsp d;
        float buf[128];
        int bounded = 1;
        audio_dsp_init(&d, 48000, AUDIO_DSP_CLEAN);
        for (int i = 0; i < 128; i++)
            buf[i] = (i & 4) ? 2.5f : -2.5f;
        audio_dsp_process(&d, buf, 128);
        for (int i = 0; i < 128; i++)
            if (!(buf[i] > -1.0f && buf[i] < 1.0f))
                bounded = 0;
        check(bounded && d.stats.clipped_samples == 128,
              "AUDIO_DSP_CLEAN: soft-knee limiter bounds hot transients strictly inside (-1, 1)");
    }

    /* 7. Defensive non-finite recovery & zero subnormal filter tails in AUDIO_DSP_CLEAN (Codex P3) */
    {
        AudioDsp d;
        float nan_buf[4] = {NAN, 0.25f, INFINITY, -0.25f};
        float imp_buf[8192];
        int subnormals = 0;
        audio_dsp_init(&d, 48000, AUDIO_DSP_CLEAN);
        audio_dsp_process(&d, nan_buf, 4);
        check(isfinite(nan_buf[0]) && isfinite(nan_buf[1]) && isfinite(nan_buf[2]) && isfinite(nan_buf[3]) &&
                  nan_buf[0] == 0.0f && nan_buf[1] != 0.0f,
              "AUDIO_DSP_CLEAN: recovers cleanly from NaN/Inf inputs without poisoning filter state");
        audio_dsp_init(&d, 48000, AUDIO_DSP_CLEAN);
        memset(imp_buf, 0, sizeof imp_buf);
        imp_buf[0] = 1.0f;
        audio_dsp_process(&d, imp_buf, 8192);
        for (int i = 0; i < 8192; i++)
            if (fpclassify(imp_buf[i]) == FP_SUBNORMAL)
                subnormals++;
        check(subnormals == 0, "AUDIO_DSP_CLEAN: unit impulse tail produces zero subnormal floats");
    }

    /* 8. Gentle dynamic rate-correction ratio clamping & deadband */
    {
        float r_mid = audio_dsp_rate_ratio(10000, 10000);
        float r_dead = audio_dsp_rate_ratio(11000, 10000);
        float r_fast = audio_dsp_rate_ratio(50000, 10000);
        float r_slow = audio_dsp_rate_ratio(1000, 10000);
        float r_zero = audio_dsp_rate_ratio(1000, 0);
        check(r_mid == 1.0f && r_dead == 1.0f && r_zero == 1.0f &&
                  r_fast > 1.0f && r_fast <= 1.005f && r_slow < 1.0f && r_slow >= 0.995f,
              "rate correction: 1.0x in deadband, gently clamped to [0.995, 1.005]");
    }

    printf("%s\n", failed ? "FAIL" : "PASS");
    return failed;
}
