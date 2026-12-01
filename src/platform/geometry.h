/* Picture geometry (M10 part 3): where the NES picture goes in a window, shared by btdd_play's SDL renderer and
 * GPU paths, the launcher and btdd_gfxshot. Display only.
 *
 * NES pixels are not square: on a TV they were about 8:7 (wider than tall), so the 256x240 picture is about
 * 292x240. Choices:
 *   square  - 1:1 pixels (the picture is 256 wide)
 *   4:3     - the whole visible picture is 4:3, as a TV showed it
 *   8:7     - the NES pixel shape (default; about 4:3 once 8 lines are cropped top and bottom)
 *   stretch - fills the window
 * Even lines: when a whole-number vertical scale still fills the window within 15 %, it is used, so every NES line
 * gets the same number of screen lines (even scanlines, no shimmer); the rest becomes a black border.
 * Overscan crop: 8 lines top and bottom hidden, as most TVs did. */
#ifndef BTDD_GEOMETRY_H
#define BTDD_GEOMETRY_H
#include <math.h>
#include <string.h>

enum { ASPECT_SQUARE, ASPECT_4_3, ASPECT_8_7, ASPECT_STRETCH, ASPECT_COUNT };
#define GEOMETRY_CROP 8 /* overscan crop: lines hidden top and bottom */

static inline const char *aspect_name(int a)
{
    static const char *const n[ASPECT_COUNT] = {"square", "4:3", "8:7", "stretch"};
    return n[a >= 0 && a < ASPECT_COUNT ? a : ASPECT_8_7];
}

/* "square", "4:3", "8:7", "stretch", or the old 0 (square) / 1 (4:3); -1 if unknown */
static inline int aspect_from_name(const char *s)
{
    int i;
    if (!strcmp(s, "0"))
        return ASPECT_SQUARE;
    if (!strcmp(s, "1"))
        return ASPECT_4_3;
    for (i = 0; i < ASPECT_COUNT; i++)
        if (!strcmp(s, aspect_name(i)))
            return i;
    return -1;
}

/* Width of one NES pixel in NES line heights (0 = stretch). */
static inline float aspect_par(int aspect, int vis_h)
{
    switch (aspect) {
    case ASPECT_SQUARE:
        return 1.0f;
    case ASPECT_4_3:
        return (4.0f / 3.0f) * (float)vis_h / 256.0f;
    case ASPECT_STRETCH:
        return 0.0f;
    default:
        return 8.0f / 7.0f;
    }
}

/* The picture's rectangle (x, y, w, h) in a ww x wh area. pic_w = picture width in NES pixels (256, or wider with
 * the widescreen mod), vis_h = visible lines (240, or 224 cropped). strict = whole-number scale on both axes
 * (square pixels, nearest filter: "pixel perfect"). */
static inline void geometry_rect(int aspect, int even, int strict, int pic_w, int vis_h, int ww, int wh, float r[4])
{
    float par = aspect_par(aspect, vis_h), pw, ph = (float)vis_h, k;
    if (par == 0.0f || ww <= 0 || wh <= 0) {
        r[0] = r[1] = 0;
        r[2] = (float)ww;
        r[3] = (float)wh;
        return;
    }
    pw = (float)pic_w * par;
    k = fminf((float)ww / pw, (float)wh / ph);
    if (strict && par == 1.0f)
        k = k < 1.0f ? 1.0f : floorf(k);
    else if (even && floorf(k) >= 1.0f && floorf(k) >= 0.85f * k)
        k = floorf(k);
    r[2] = pw * k;
    r[3] = ph * k;
    r[0] = ((float)ww - r[2]) / 2;
    r[1] = ((float)wh - r[3]) / 2;
}

/* Window size for a scale factor (stretch opens like 8:7). */
static inline void geometry_window(int aspect, int scale, int pic_w, int vis_h, int *w, int *h)
{
    float par = aspect_par(aspect == ASPECT_STRETCH ? ASPECT_8_7 : aspect, vis_h);
    *w = (int)((float)pic_w * par * (float)scale + 0.5f);
    *h = vis_h * scale;
}

#endif
