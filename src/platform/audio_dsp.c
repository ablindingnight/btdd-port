/* Host-side audio DSP, click-free queue recovery, rate correction & telemetry (see audio_dsp.h). */
#include "audio_dsp.h"
#include <math.h>
#include <string.h>

#define PI_D 3.14159265358979323846

static void reset_filter_state(AudioDsp *d)
{
    d->z1 = 0.0f;
    d->z2 = 0.0f;
    d->dc_x1 = 0.0f;
    d->dc_y1 = 0.0f;
}

static float flush_tiny(float v)
{
    return (fabsf(v) < 1e-20f) ? 0.0f : v;
}

static void compute_filters(AudioDsp *d)
{
    double fs = d->sample_rate > 8000 ? (double)d->sample_rate : 48000.0;
    /* 2-pole Butterworth low-pass at min(14500 Hz, 0.42 * fs) to attenuate high-frequency box-filter aliasing */
    double fc = 14500.0;
    if (fc > 0.42 * fs)
        fc = 0.42 * fs;
    {
        double k = tan(PI_D * fc / fs);
        double k2 = k * k;
        double norm = 1.0 / (1.0 + 1.4142135623730951 * k + k2);
        d->b0 = (float)(k2 * norm);
        d->b1 = (float)(2.0 * k2 * norm);
        d->b2 = (float)(k2 * norm);
        d->a1 = (float)(2.0 * (k2 - 1.0) * norm);
        d->a2 = (float)((1.0 - 1.4142135623730951 * k + k2) * norm);
    }
    /* Gentle 1-pole DC blocker (~15 Hz) */
    d->dc_r = (float)(1.0 - (2.0 * PI_D * 15.0 / fs));
    if (d->dc_r < 0.90f)
        d->dc_r = 0.90f;
    if (d->dc_r > 0.9995f)
        d->dc_r = 0.9995f;
    d->fade_len = (int)(fs * 0.0013333333 + 0.5);
    if (d->fade_len < 16)
        d->fade_len = 16;
    if (d->fade_len > 256)
        d->fade_len = 256;
}

void audio_dsp_init(AudioDsp *d, int sample_rate, int mode)
{
    memset(d, 0, sizeof *d);
    d->sample_rate = sample_rate > 8000 ? sample_rate : 48000;
    d->mode = (mode == AUDIO_DSP_CLEAN) ? AUDIO_DSP_CLEAN : AUDIO_DSP_OFF;
    compute_filters(d);
    d->fade_pos = 0; /* start ready; caller arms discontinuity fade if desired */
    d->gap_active = 0;
}

void audio_dsp_set_mode(AudioDsp *d, int mode)
{
    int nm = (mode == AUDIO_DSP_CLEAN) ? AUDIO_DSP_CLEAN : AUDIO_DSP_OFF;
    if (nm != d->mode) {
        d->mode = nm;
        reset_filter_state(d);
    }
}

void audio_dsp_note_discontinuity(AudioDsp *d, int reset_filters)
{
    if (!d)
        return;
    if (!d->gap_active) {
        d->stats.queue_discontinuities++;
        d->gap_active = 1;
    }
    if (reset_filters)
        reset_filter_state(d);
    d->fade_pos = 1; /* ramp samples 0..fade_len-1 smoothly from 0 -> 1 on next delivered audio */
}

void audio_dsp_note_skipped(AudioDsp *d, size_t count, int reset_filters)
{
    if (!d)
        return;
    d->stats.skipped_samples += (uint64_t)count;
    audio_dsp_note_discontinuity(d, reset_filters);
}

static float soft_limit(float x)
{
    /* Linear below 0.85; smooth tanh knee mapping [0.85, +inf) -> [0.85, 0.995] sample ceiling */
    const float knee = 0.85f;
    const float head = 0.145f;
    float ax = fabsf(x);
    if (ax <= knee)
        return x;
    {
        float excess = (ax - knee) / head;
        float lim = knee + head * tanhf(excess);
        return x < 0.0f ? -lim : lim;
    }
}

void audio_dsp_process(AudioDsp *d, float *samples, size_t count)
{
    size_t i;
    if (!d || !samples || !count)
        return;
    d->gap_active = 0;
    for (i = 0; i < count; i++) {
        float x = samples[i];
        d->stats.samples_processed++;
        if (isfinite(x)) {
            float ax = fabsf(x);
            if (ax > d->stats.peak_in)
                d->stats.peak_in = ax;
            if (ax >= 0.999f)
                d->stats.clipped_samples++;
        } else if (d->mode == AUDIO_DSP_CLEAN) {
            /* Guard recursive biquad & DC blocker against NaN/Inf poisoning */
            reset_filter_state(d);
            x = 0.0f;
        }

        if (d->mode == AUDIO_DSP_CLEAN) {
            /* 1. Gentle DC blocker */
            float dc = x - d->dc_x1 + d->dc_r * d->dc_y1;
            d->dc_x1 = x;
            d->dc_y1 = flush_tiny(dc);
            /* 2. 2-pole Butterworth low-pass (Direct Form II transposed) */
            float y = d->b0 * dc + d->z1;
            d->z1 = flush_tiny(d->b1 * dc - d->a1 * y + d->z2);
            d->z2 = flush_tiny(d->b2 * dc - d->a2 * y);
            if (!isfinite(y)) {
                reset_filter_state(d);
                y = 0.0f;
            }
            /* 3. Flush tiny filter tails and apply smooth sample-ceiling soft-knee limiter */
            x = soft_limit(flush_tiny(y));
        }

        if (d->fade_pos > 0) {
            int idx = d->fade_pos - 1;
            float g = (float)idx / (float)d->fade_len;
            /* Raised-cosine ease-in (0.5 - 0.5*cos(pi*g)) for zero derivative click at start/end */
            float gain = 0.5f - 0.5f * cosf((float)PI_D * g);
            if (d->fade_pos == 1)
                d->stats.fades_applied++;
            x *= gain;
            if (++d->fade_pos > d->fade_len)
                d->fade_pos = 0;
        }
        samples[i] = x;
    }
}

float audio_dsp_rate_ratio(int queued_bytes, int target_bytes)
{
    float err;
    if (target_bytes <= 0)
        return 1.0f;
    err = (float)(queued_bytes - target_bytes) / (float)target_bytes;
    /* Deadband ±15% around target queue depth so steady-state playback runs at exact 1.000x */
    if (err > -0.15f && err < 0.15f)
        return 1.0f;
    /* Gentle proportional nudge up to ±0.5% (imperceptible pitch shift, ~8.6 cents max) */
    {
        float ratio = 1.0f + err * 0.005f;
        if (ratio < 0.995f)
            ratio = 0.995f;
        if (ratio > 1.005f)
            ratio = 1.005f;
        return ratio;
    }
}
