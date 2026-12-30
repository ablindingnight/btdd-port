/* Host-side audio DSP, click-free queue recovery, rate correction & telemetry (Phase 3.3).
 *
 * Strictly OUTSIDE deterministic NES emulation and save states (zero changes to Nes / Apu layout
 * or nes_state_fingerprint()). Processes the float mono buffer returned by apu_take() right before
 * SDL_PutAudioStreamData():
 *   - Separate telemetry for clipped input samples (|x| >= 0.999), queue discontinuities (clears /
 *     underruns), and click-free recovery fade ramps.
 *   - Click-free 64-sample (~1.33 ms @ 48 kHz) cosine/linear fade-in after pause, rewind, load-state,
 *     or queue recovery so queue discontinuities never pop or click.
 *   - Optional band-limited output stage (AUDIO_DSP_CLEAN): 2-pole Butterworth low-pass (14.5 kHz)
 *     + gentle DC blocker + smooth tanh soft-knee limiter above 0.85, keeping output cleanly in [-1, 1].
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
    uint64_t clipped_samples;       /* input samples at/above hard clip (|x| >= 0.999) */
    uint64_t queue_discontinuities; /* stream clears, resets, or starvation recoveries */
    uint64_t fades_applied;         /* click-free recovery ramps triggered */
    float peak_in;                  /* highest absolute sample seen before DSP */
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
    AudioDspStats stats;
} AudioDsp;

void audio_dsp_init(AudioDsp *d, int sample_rate, int mode);
void audio_dsp_set_mode(AudioDsp *d, int mode);
/* Call whenever the SDL audio stream is cleared, resumed from pause/rewind/load, or recovers from empty.
 * Resets filter transients if reset_filters != 0 and arms a click-free fade-in ramp. */
void audio_dsp_note_discontinuity(AudioDsp *d, int reset_filters);
/* Process `count` mono float samples in place. Safe when count == 0 or samples == NULL. */
void audio_dsp_process(AudioDsp *d, float *samples, size_t count);
/* Compute a gentle playback frequency ratio in [0.995, 1.005] to steer `queued_bytes` smoothly
 * toward `target_bytes` (returns 1.0f inside the deadband or if target_bytes <= 0). */
float audio_dsp_rate_ratio(int queued_bytes, int target_bytes);

#endif
