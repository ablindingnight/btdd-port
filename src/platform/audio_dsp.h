/* Host-side audio DSP, click-free queue recovery, rate correction & telemetry (Phase 3.3).
 *
 * Strictly OUTSIDE deterministic NES emulation and save states (zero changes to Nes / Apu layout
 * or nes_state_fingerprint()). Processes the float mono buffer returned by apu_take() right before
 * SDL_PutAudioStreamData():
 *   - Separate telemetry for clipped input samples (|x| >= 0.999 before DSP), host-skipped samples,
 *     queue discontinuities (clears, skips, or starvation recoveries, deduplicated per gap), and
 *     click-free recovery fade ramps (counted when a ramp actually begins on delivered samples).
 *   - Click-free 64-sample (~1.33 ms @ 48 kHz) raised-cosine fade-in after pause, rewind, load-state,
 *     skip, or queue recovery so queue discontinuities never pop or click.
 *   - Optional band-limited output stage (AUDIO_DSP_CLEAN): 1-pole 15 Hz DC blocker + 2-pole
 *     Butterworth low-pass (14.5 kHz) + smooth tanh soft-knee limiter above 0.85 with a 0.995 sample
 *     ceiling, non-finite state recovery, and subnormal tail flushing.
 *   - Gentle dynamic playback rate correction ratio (0.995..1.005) for SDL_SetAudioStreamFrequencyRatio()
 *     to absorb host clock / netplay drift smoothly without dropping frames or clearing the stream. */
#ifndef BTDD_AUDIO_DSP_H
#define BTDD_AUDIO_DSP_H

#include <stddef.h>
#include <stdint.h>

enum {
    AUDIO_DSP_OFF = 0,   /* authentic direct APU output + click-free recovery fades & telemetry */
    AUDIO_DSP_CLEAN = 1, /* optional 2-pole band-limited low-pass + DC blocker + soft-knee limiter */
    AUDIO_DSP_COUNT = 2
};

typedef struct AudioDspStats {
    uint64_t samples_processed;
    uint64_t clipped_samples;       /* input samples at/above hard clip (|x| >= 0.999) before DSP */
    uint64_t skipped_samples;       /* host samples skipped due to queue overflow or enqueue failure */
    uint64_t queue_discontinuities; /* stream clears, resets, skips, or starvation recoveries (deduped per gap) */
    uint64_t fades_applied;         /* click-free recovery ramps actually started on delivered audio */
    float peak_in;                  /* highest finite absolute sample seen before DSP */
} AudioDspStats;

typedef struct AudioDsp {
    int sample_rate;
    int mode; /* AUDIO_DSP_OFF or AUDIO_DSP_CLEAN */
    /* 2-pole Butterworth low-pass biquad state (Direct Form II transposed) */
    float b0, b1, b2, a1, a2;
    float z1, z2;
    /* 1-pole DC blocker (~15 Hz) */
    float dc_r, dc_x1, dc_y1;
    /* Click-free fade-in state (0 = idle, 1..fade_len = ramping up) */
    int fade_len;
    int fade_pos;
    int gap_active; /* 1 while inside an active discontinuity/pause/skip gap until next delivered block */
    AudioDspStats stats;
} AudioDsp;

void audio_dsp_init(AudioDsp *d, int sample_rate, int mode);
void audio_dsp_set_mode(AudioDsp *d, int mode);
/* Call whenever the SDL audio stream is cleared, resumed from pause/rewind/load, or recovers from empty.
 * Resets filter transients if reset_filters != 0 and arms a click-free fade-in ramp (deduplicated per gap). */
void audio_dsp_note_discontinuity(AudioDsp *d, int reset_filters);
/* Call when host audio samples are skipped (e.g., queue ceiling exceeded or SDL enqueue failed). */
void audio_dsp_note_skipped(AudioDsp *d, size_t count, int reset_filters);
/* Process `count` mono float samples in place. Safe when count == 0 or samples == NULL. */
void audio_dsp_process(AudioDsp *d, float *samples, size_t count);
/* Compute a gentle playback frequency ratio in [0.995, 1.005] to steer `queued_bytes` smoothly
 * toward `target_bytes` (returns 1.0f inside the deadband or if target_bytes <= 0). */
float audio_dsp_rate_ratio(int queued_bytes, int target_bytes);

#endif
