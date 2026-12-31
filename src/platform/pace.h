/* High-refresh-rate presentation pacer & optional sub-frame motion smoothing (Phase 3.4).
 *
 * Strictly OUTSIDE deterministic NES simulation and save states:
 *   - Game logic & physics remain locked at authentic NTSC 60.0988 Hz (zero Nes/M15/netplay changes).
 *   - On 90 Hz (Steam Deck OLED), 120 Hz, 144 Hz, or VRR displays, uses ONE unified phase-preserving
 *     presentation deadline across simulation and idle-wait iterations: emits one submission per
 *     deadline with elapsed periods skipped arithmetically (avoiding catch-up bursts), plus optional
 *     monotonic ARGB temporal smoothing. */
#ifndef BTDD_PACE_H
#define BTDD_PACE_H

#include <stdint.h>

enum {
    PRESENT_AUTO = 0,     /* 60 Hz on <= 75 Hz screens; match display on 90/120/144+ Hz screens */
    PRESENT_60 = 1,       /* locked 60 Hz (best battery life on handhelds/laptops) */
    PRESENT_MATCH = 2,    /* match native display refresh rate */
    PRESENT_UNLOCKED = 3, /* unthrottled presentation for VRR / FreeSync / G-Sync */
    PRESENT_COUNT = 4
};

extern const char *const pace_mode_names[PRESENT_COUNT];

typedef struct Pace {
    double sim_hz;
    double display_hz;
    double target_hz;
    int mode;
    int smooth_motion;
    int deadline_valid;
    uint64_t sim_period_ns;
    uint64_t present_period_ns;
    uint64_t last_sim_ns;
    uint64_t next_present_ns;
    uint64_t sim_frames;
    uint64_t present_frames;
    uint64_t smooth_frames;
} Pace;

int pace_mode_from_name(const char *name);
void pace_init(Pace *p, double sim_hz, double display_hz, int mode, int smooth_motion, uint64_t now_ns);
void pace_configure(Pace *p, double display_hz, int mode, int smooth_motion);
/* Rebase presentation schedule cleanly after pause, menu exit, window restore, or mode change. */
void pace_rebase(Pace *p, uint64_t now_ns);
int pace_is_high_refresh(const Pace *p);
void pace_note_sim_frame(Pace *p, uint64_t now_ns);
/* Returns 1 when a presentation deadline is due and consumes it (advancing strictly past now_ns in O(1)). */
int pace_should_present(Pace *p, uint64_t now_ns);
float pace_subframe_alpha(const Pace *p, uint64_t now_ns);
uint64_t pace_sleep_ns(const Pace *p, uint64_t now_ns, uint64_t next_sim_ns);

/* Fast fixed-point (0..256) ARGB8888 temporal blend between previous and current 60 Hz frames. */
void pace_blend_argb(const uint32_t *prev, const uint32_t *cur, uint32_t *out, int w, int h, float alpha);

#endif
