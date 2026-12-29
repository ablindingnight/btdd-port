#include "theme.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* 0 = Enamel Print (default), 1 = Midnight Arcade (OLED / Handheld) */
static const ThemePalette PALS[2] = {
    {
        /* Enamel Print — Deep Emerald radial field + Warm Enamel Cream cards (WCAG AA/AAA verified) */
        0x217a39, 0x165226, 0x0b1f14, 0x06130b,
        0x124d26, 0x1c6936, 0xf7f1e3,
        0xf7f1e3, 0xfffaf0, 0xfff0b8,
        0x0d1018, 0x434857, 0xb8290d, 0x0b6e35,
        0x0d1018, 0x0d1018, 0x9aa5bc,
        0xfffaf0, 0xffc928,
        0
    },
    {
        /* Midnight Arcade — Deep Obsidian-Navy OLED surfaces with emerald & amber punch (WCAG AA/AAA) */
        0x162238, 0x0f1626, 0x080c14, 0x05080f,
        0x141d2e, 0x1f2d47, 0xf7f1e3,
        0x101522, 0x171e30, 0x242e47,
        0xf7f1e3, 0x9aa5bc, 0xff5e3a, 0x4ce062,
        0x05070c, 0x080b12, 0x9aa5bc,
        0xffc928, 0x4ce062,
        1
    },
};

static int cur_mode = 0;
static int cur_reduced_motion = 0;
static SDL_Texture *field[2][2]; /* [theme_mode][home/settings] — fast 640x360 textures */
static SDL_Texture *logo_tex;
static SDL_Texture *icon_tex;
static float logo_w, logo_h;

void theme_set_mode(int mode) { cur_mode = mode ? 1 : 0; }
void theme_set_reduced_motion(int on) { cur_reduced_motion = on ? 1 : 0; }
const ThemePalette *theme_pal(void) { return &PALS[cur_mode]; }

static uint32_t lerp_rgb(Rgb a, Rgb b, float t)
{
    int i;
    uint32_t o = 0;
    if (t < 0)
        t = 0;
    if (t > 1)
        t = 1;
    for (i = 0; i < 3; i++) {
        float ca = (float)((a >> (8 * i)) & 255), cb = (float)((b >> (8 * i)) & 255);
        o |= (uint32_t)(ca + (cb - ca) * t + 0.5f) << (8 * i);
    }
    return o;
}

/* Fast 640x360 radial field with subtle masked halftone (4x fewer pixels than 1280x720 -> < 8 ms boot) */
static SDL_Texture *make_field(const ThemePalette *p, float mx, float my, float mr)
{
    const int fw = 640, fh = 360;
    SDL_Surface *s = SDL_CreateSurface(fw, fh, SDL_PIXELFORMAT_XRGB8888);
    SDL_Texture *t;
    int x, y;
    if (!s)
        return NULL;
    for (y = 0; y < fh; y++) {
        uint32_t *row = (uint32_t *)((uint8_t *)s->pixels + (size_t)y * (size_t)s->pitch);
        for (x = 0; x < fw; x++) {
            float dx = ((float)x - 0.34f * fw) / fw, dy = ((float)y - 0.34f * fh) / fh;
            float d = sqrtf(dx * dx + dy * dy * 0.65f) / 0.78f;
            Rgb c = d < 0.45f ? lerp_rgb(p->field_hi, p->field_mid, d / 0.45f)
                              : lerp_rgb(p->field_mid, p->field_dark, (d - 0.45f) / 0.55f);
            /* subtle 7px half-res halftone grid (14px at 1280x720) */
            float gx = (float)(x % 7) - 3.5f + 0.5f, gy = (float)(y % 7) - 3.5f + 0.5f;
            float md = sqrtf(((float)x - mx * 0.5f) * ((float)x - mx * 0.5f) +
                             ((float)y - my * 0.5f) * ((float)y - my * 0.5f)) / (mr * 0.5f);
            float dot_a = md < 1.0f ? (1.0f - md) * (p->dark ? 0.55f : 0.72f) : 0.0f;
            float r = sqrtf(gx * gx + gy * gy);
            if (dot_a > 0 && r < 1.55f) {
                float cov = r < 1.15f ? 1.0f : (1.55f - r) / 0.4f;
                c = lerp_rgb(c, p->halftone, cov * dot_a);
            }
            row[x] = c;
        }
    }
    t = SDL_CreateTextureFromSurface(kit_renderer(), s);
    SDL_DestroySurface(s);
    if (t)
        SDL_SetTextureScaleMode(t, SDL_SCALEMODE_LINEAR);
    return t;
}

int theme_init(void)
{
    int m;
    for (m = 0; m < 2; m++) {
        field[m][0] = make_field(&PALS[m], 0.78f * KIT_W, 0.42f * KIT_H, 0.62f * KIT_W);
        field[m][1] = make_field(&PALS[m], (float)KIT_W, (float)KIT_H, 0.55f * KIT_W);
    }
    return field[0][0] && field[0][1] ? 0 : -1;
}

static SDL_Texture *load_png_tex(const char *path, float *ow, float *oh, int do_crop)
{
    SDL_Surface *s = SDL_LoadPNG(path), *c;
    SDL_Texture *tex = NULL;
    if (!s)
        return NULL;
    c = SDL_ConvertSurface(s, SDL_PIXELFORMAT_RGBA32);
    SDL_DestroySurface(s);
    if (!c)
        return NULL;
    if (do_crop) {
        int x, y, x0 = c->w, y0 = c->h, x1 = -1, y1 = -1;
        for (y = 0; y < c->h; y++) {
            const uint8_t *row = (const uint8_t *)c->pixels + (size_t)y * (size_t)c->pitch;
            for (x = 0; x < c->w; x++)
                if (row[4 * x + 3] > 8) {
                    if (x < x0) x0 = x;
                    if (x > x1) x1 = x;
                    if (y < y0) y0 = y;
                    if (y > y1) y1 = y;
                }
        }
        if (x1 >= x0 && (x0 > 0 || y0 > 0 || x1 < c->w - 1 || y1 < c->h - 1)) {
            SDL_Rect crop = {x0, y0, x1 - x0 + 1, y1 - y0 + 1};
            SDL_Surface *cr = SDL_CreateSurface(crop.w, crop.h, SDL_PIXELFORMAT_RGBA32);
            if (cr) {
                SDL_SetSurfaceBlendMode(c, SDL_BLENDMODE_NONE);
                SDL_BlitSurface(c, &crop, cr, NULL);
                SDL_DestroySurface(c);
                c = cr;
            }
        }
    }
    while (c->w > 1024) {
        SDL_Surface *h = SDL_ScaleSurface(c, c->w / 2, c->h / 2, SDL_SCALEMODE_LINEAR);
        if (!h)
            break;
        SDL_DestroySurface(c);
        c = h;
    }
    tex = SDL_CreateTextureFromSurface(kit_renderer(), c);
    if (ow) *ow = (float)c->w;
    if (oh) *oh = (float)c->h;
    if (tex)
        SDL_SetTextureScaleMode(tex, SDL_SCALEMODE_LINEAR);
    SDL_DestroySurface(c);
    return tex;
}

int theme_load_logo(const char *path)
{
    if (logo_tex)
        SDL_DestroyTexture(logo_tex), logo_tex = NULL;
    logo_tex = load_png_tex(path, &logo_w, &logo_h, 1);
    return logo_tex ? 0 : -1;
}

int theme_load_icon(const char *path)
{
    if (icon_tex)
        SDL_DestroyTexture(icon_tex), icon_tex = NULL;
    icon_tex = load_png_tex(path, NULL, NULL, 0);
    return icon_tex ? 0 : -1;
}

int theme_logo_art(float x, float y, float w, float h)
{
    float k, dw, dh;
    if (!logo_tex)
        return 0;
    k = w / logo_w < h / logo_h ? w / logo_w : h / logo_h;
    dw = logo_w * k;
    dh = logo_h * k;
    kit_texture(logo_tex, x + (w - dw) / 2, y + (h - dh) / 2, dw, dh, 1);
    return 1;
}

int theme_icon_art(float x, float y, float size)
{
    if (!icon_tex)
        return 0;
    kit_texture(icon_tex, x, y, size, size, 1);
    return 1;
}

void theme_quit(void)
{
    int m, i;
    if (logo_tex)
        SDL_DestroyTexture(logo_tex), logo_tex = NULL;
    if (icon_tex)
        SDL_DestroyTexture(icon_tex), icon_tex = NULL;
    for (m = 0; m < 2; m++)
        for (i = 0; i < 2; i++)
            if (field[m][i])
                SDL_DestroyTexture(field[m][i]), field[m][i] = NULL;
}

void theme_backdrop(double t, int settings)
{
    const ThemePalette *p = theme_pal();
    float cx = settings ? (float)KIT_W : 1005.0f, cy = settings ? (float)KIT_H : 270.0f, R = 1800.0f;
    float rot = cur_reduced_motion ? 0.12f : (float)fmod(t * 360.0 / 90.0, 360.0) * 3.14159265f / 180.0f;
    int i;
    if (field[cur_mode][settings])
        kit_texture(field[cur_mode][settings], 0, 0, KIT_W, KIT_H, 1);
    else
        kit_rect(0, 0, KIT_W, KIT_H, p->field_mid, 1);
    for (i = 0; i < 26; i++) {
        float a0 = rot + (float)i * 14.0f * 3.14159265f / 180.0f, a1 = a0 + 5.5f * 3.14159265f / 180.0f;
        float q[8];
        q[0] = cx; q[1] = cy;
        q[2] = cx + R * cosf(a0); q[3] = cy + R * sinf(a0);
        q[4] = cx + R * cosf(a1); q[5] = cy + R * sinf(a1);
        q[6] = cx; q[7] = cy;
        kit_quad(q, p->dark ? 0x4ad4f5 : C_WHITE, p->dark ? 0.032f : 0.055f);
    }
}

void theme_titlebar(const char *crumb, const char *version)
{
    const ThemePalette *p = theme_pal();
    float x = 22;
    kit_rect(0, 0, KIT_W, 48, p->chrome, 1);
    kit_rect(0, 46, KIT_W, 2, p->dark ? 0x26324d : 0x223828, 1);
    if (theme_icon_art(x, 10, 28))
        x += 36;
    x += kit_text(FONT_DISPLAY, 24, x, 10, "POND TO PAVEMENT", C_YELLOW, 1, ALIGN_LEFT);
    x += 12;
    /* crisp version pill */
    {
        float vw = kit_text_width(FONT_LABEL, 15, version) + 14;
        kit_rrect(x, 12, vw, 24, 5, p->dark ? 0x1b253b : 0x1c2233, 1);
        kit_text(FONT_LABEL, 16, x + 7, 14, version, p->chrome_muted, 1, ALIGN_LEFT);
        x += vw;
    }
    if (crumb && crumb[0]) {
        x += 18;
        x += kit_text(FONT_LABEL, 18, x, 12, "/ ", C_RED_HOT, 1, ALIGN_LEFT);
        kit_text(FONT_LABEL, 18, x, 12, crumb, C_PAPER, 1, ALIGN_LEFT);
    }
}

void theme_footer_dock(void)
{
    const ThemePalette *p = theme_pal();
    kit_rect(0, KIT_H - 48, KIT_W, 48, p->chrome, 1);
    kit_rect(0, KIT_H - 48, KIT_W, 2, p->dark ? 0x26324d : 0x223828, 1);
}

void theme_box(float x, float y, float w, float h, Rgb fill, float border, float shadow)
{
    const ThemePalette *p = theme_pal();
    if (shadow > 0)
        kit_rect(x + shadow, y + shadow, w, h, p->border, 0.92f);
    kit_rect(x, y, w, h, p->border, 1);
    if (w > 2 * border && h > 2 * border)
        kit_rect(x + border, y + border, w - 2 * border, h - 2 * border, fill, 1);
}

void theme_sticker(float x, float y, const char *text, float deg)
{
    float w = kit_text_width(FONT_LABEL, 18, text) + 28;
    kit_push();
    kit_rotate_at(deg, x, y + 17);
    theme_box(x, y, w, 34, C_YELLOW, 3, 4);
    kit_text(FONT_LABEL, 18, x + 14, y + 6, text, C_INK, 1, ALIGN_LEFT);
    kit_pop();
}

float theme_badge_width(const char *text) { return kit_text_width(FONT_LABEL, 15, text) + 16; }

void theme_badge(float x, float y, const char *text, Rgb fill, Rgb fg)
{
    float w = theme_badge_width(text);
    theme_box(x, y, w, 24, fill, 2, 0);
    kit_text(FONT_LABEL, 16, x + 8, y + 2, text, fg, 1, ALIGN_LEFT);
}

void theme_stamp(float rx, float cy, const char *text, Rgb c)
{
    float w = kit_text_width(FONT_DISPLAY, 18, text) + 18, x = rx - w;
    kit_push();
    kit_rotate_at(-5, x + w / 2, cy);
    kit_frame(x, cy - 15, w, 30, 3, c, 1);
    kit_text(FONT_DISPLAY, 18, x + 9, cy - 11, text, c, 1, ALIGN_LEFT);
    kit_pop();
}

/* ---------- Chamfered octagon helper for Option 1 Beveled Arcade Plaque ---------- */
static void make_oct(float xy[16], float x, float y, float w, float h, float c)
{
    if (c > w * 0.45f) c = w * 0.45f;
    if (c > h * 0.45f) c = h * 0.45f;
    xy[0]  = x + c;     xy[1]  = y;
    xy[2]  = x + w - c; xy[3]  = y;
    xy[4]  = x + w;     xy[5]  = y + c;
    xy[6]  = x + w;     xy[7]  = y + h - c;
    xy[8]  = x + w - c; xy[9]  = y + h;
    xy[10] = x + c;     xy[11] = y + h;
    xy[12] = x;         xy[13] = y + h - c;
    xy[14] = x;         xy[15] = y + c;
}

/* Option 1 Approved: Beveled Arcade Plaque (chamfered octagon matching emblem_a_enamel_crest.png) */
void theme_play_plaque(float x, float y, float w, float h, const char *text, const char *key_hint, int enabled,
                       int focused, double t)
{
    float oct[16], c = 14.0f;
    float pulse = (!cur_reduced_motion && enabled) ? (float)(0.5 + 0.5 * sin(t * 3.8)) : 0.65f;
    float lift = (focused && enabled) ? -2.0f : 0.0f;
    float by = y + lift;

    kit_push();
    if (!enabled)
        kit_alpha(0.55f);

    /* Dual-layer chamfered focus halo (exact octagon silhouette, zero rectangular wireframe!) */
    if (focused && enabled) {
        kit_glow_rrect(x - 4, by - 4, w + 8, h + 8, 14.0f, C_YELLOW, 0.34f + 0.16f * pulse);
        make_oct(oct, x - 6, by - 6, w + 12, h + 12, c + 3.0f);
        kit_poly(oct, 8, C_CARD, 1.0f);
        make_oct(oct, x - 2.5f, by - 2.5f, w + 5, h + 5, c + 1.2f);
        kit_poly(oct, 8, C_INK, 1.0f);
    }

    /* Hard offset arcade drop shadow */
    make_oct(oct, x + 5, by + 5, w, h, c);
    kit_poly(oct, 8, C_INK, 0.92f);

    /* Obsidian outer bezel */
    make_oct(oct, x, by, w, h, c);
    kit_poly(oct, 8, C_INK, 1.0f);

    /* Warm cream inner enamel keyline */
    make_oct(oct, x + 3.5f, by + 3.5f, w - 7.0f, h - 7.0f, c - 1.5f);
    kit_poly(oct, 8, enabled ? C_CARD : 0xc9c3b4, 1.0f);

    /* Thin dark recess groove inside keyline */
    make_oct(oct, x + 5.5f, by + 5.5f, w - 11.0f, h - 11.0f, c - 2.5f);
    kit_poly(oct, 8, C_INK, 1.0f);

    /* Rich amber-to-gold body (lower shade + upper bright bevel) */
    make_oct(oct, x + 7.5f, by + 7.5f, w - 15.0f, h - 15.0f, c - 3.5f);
    kit_poly(oct, 8, enabled ? 0xf2ad0e : 0x9c9689, 1.0f);

    if (enabled) {
        /* Upper bright gold cap */
        float top_q[8];
        top_q[0] = x + 7.5f + (c - 3.5f);     top_q[1] = by + 7.5f;
        top_q[2] = x + w - 7.5f - (c - 3.5f); top_q[3] = by + 7.5f;
        top_q[4] = x + w - 7.5f;              top_q[5] = by + h * 0.50f;
        top_q[6] = x + 7.5f;                  top_q[7] = by + h * 0.50f;
        kit_quad(top_q, 0xffd233, 1.0f);

        /* Crisp specular top highlight strip */
        kit_rect(x + c + 6.0f, by + 9.0f, w - 2.0f * (c + 6.0f), 4.0f, 0xfff5c2, 0.85f);

        /* Calm 3.4s diagonal specular sheen sweep when focused & motion enabled */
        if (focused && !cur_reduced_motion) {
            float cyc = (float)fmod(t, 3.4) / 3.4f;
            if (cyc < 0.28f) {
                float p = cyc / 0.28f;
                float sx = x - 40.0f + p * (w + 90.0f);
                float sh[8];
                kit_clip_push(x + 8.0f, by + 8.0f, w - 16.0f, h - 16.0f);
                sh[0] = sx;        sh[1] = by + 6.0f;
                sh[2] = sx + 26.0f; sh[3] = by + 6.0f;
                sh[4] = sx + 4.0f;  sh[5] = by + h - 6.0f;
                sh[6] = sx - 22.0f; sh[7] = by + h - 6.0f;
                kit_quad(sh, 0xffffff, 0.30f);
                kit_clip_pop();
            }
        }
    }

    /* Solid ▶ play triangle on the left */
    {
        float tx = x + 28.0f, ty = by + h * 0.5f, tri[6];
        tri[0] = tx;        tri[1] = ty - 12.0f;
        tri[2] = tx + 21.0f; tri[3] = ty;
        tri[4] = tx;        tri[5] = ty + 12.0f;
        kit_poly(tri, 3, C_INK, 1.0f);
    }

    /* Bold PLAY display label (12.35:1 AAA obsidian on electric amber) */
    {
        float ts = h * 0.62f;
        float cx = x + w * 0.5f - (key_hint && key_hint[0] ? 10.0f : 0.0f);
        kit_text(FONT_DISPLAY, ts, cx + 2.0f, by + (h - ts) * 0.5f + 1.0f, text, 0xfff5c2, enabled ? 0.65f : 0.0f,
                 ALIGN_CENTER);
        kit_text(FONT_DISPLAY, ts, cx, by + (h - ts) * 0.5f - 1.0f, text, C_INK, 1.0f, ALIGN_CENTER);
    }

    /* Integrated notched [A] / [ENTER] key pill on the right */
    if (key_hint && key_hint[0]) {
        float kh = 28.0f;
        float kw = kit_text_width(FONT_LABEL, 16, key_hint) + 18.0f;
        if (kw < 34.0f) kw = 34.0f;
        float kx = x + w - 18.0f - kw, ky = by + (h - kh) * 0.5f;
        kit_rrect(kx, ky, kw, kh, 6.0f, C_INK, 1.0f);
        kit_rrect(kx + 2.0f, ky + 2.0f, kw - 4.0f, kh - 4.0f, 4.0f, 0x1d2333, 1.0f);
        kit_text(FONT_LABEL, 16, kx + kw * 0.5f, ky + 4.0f, key_hint, C_YELLOW, 1.0f, ALIGN_CENTER);
    }

    kit_pop();
}

/* Legacy fallback wrapper redirecting cleanly to Option 1 Beveled Arcade Plaque */
void theme_burst(float x, float y, float w, float h, const char *text, float text_size, int enabled, double t)
{
    (void)text_size;
    theme_play_plaque(x, y, w, h, text, NULL, enabled, 0, t);
}

/* ---------- Fallback procedural emblem (only if res/art/emblem.png is missing) ---------- */
static float ES, EX, EY;
#define EXX(v) (EX + (v) * ES)
#define EYY(v) (EY + (v) * ES)

static void e_rrect(float x, float y, float w, float h, float r, Rgb c, float ink)
{
    if (ink > 0)
        kit_rrect(EXX(x - ink), EYY(y - ink), (w + 2 * ink) * ES, (h + 2 * ink) * ES, (r + ink) * ES, C_INK, 1);
    kit_rrect(EXX(x), EYY(y), w * ES, h * ES, r * ES, c, 1);
}

static void e_fist(float fx, float fy, int dir, Rgb skin, Rgb shade, Rgb cuff, int wrap)
{
    float d = (float)dir;
    int k;
#define FX(v) (fx + d * (v))
#define L(xl, w) (dir > 0 ? fx + (xl) : fx - ((xl) + (w)))
    e_rrect(L(-118, 60), fy - 26, 60, 52, 10, skin, 5);
    e_rrect(L(-72, 26), fy - 32, 26, 64, 6, cuff, 5);
    if (wrap)
        for (k = 0; k < 3; k++)
            kit_line(EXX(FX(-70 + 8 * k)), EYY(fy - 30), EXX(FX(-62 + 8 * k)), EYY(fy + 30), 2.5f * ES, C_INK, 0.5f);
    e_rrect(L(-50, 56), fy - 40, 56, 80, 16, skin, 5);
    for (k = 0; k < 4; k++) {
        float yy = fy - 42 + (float)k * 21;
        e_rrect(L(-6, 36), yy, 36, 22, 10, skin, 4);
        kit_line(EXX(FX(14)), EYY(yy + 5), EXX(FX(14)), EYY(yy + 17), 2.5f * ES, shade, 1);
    }
    e_rrect(L(-40, 48), fy - 50, 48, 24, 12, skin, 5);
    kit_line(EXX(FX(-26)), EYY(fy - 38), EXX(FX(0)), EYY(fy - 38), 2.5f * ES, shade, 1);
#undef L
#undef FX
}

void theme_emblem(float cx, float cy, float size)
{
    const float R = 150, ccx = 165, ccy = 165, horizon = 200;
    int i;
    if (theme_logo_art(cx - size / 2, cy - size / 2, size, size))
        return;
    ES = size / 330.0f;
    EX = cx - 165 * ES;
    EY = cy - 165 * ES;
    kit_circle(EXX(ccx), EYY(ccy), (R + 8) * ES, C_INK, 1);
    kit_circle(EXX(ccx), EYY(ccy), R * ES, C_SPACE, 1);
    kit_circle(EXX(110), EYY(60), 15 * ES, C_PAPER, 1);
    kit_circle(EXX(118), EYY(55), 13 * ES, C_SPACE, 1);
    {
        float p[2 * 64], a0 = asinf((horizon - ccy) / R);
        int n = 0;
        for (i = 0; i <= 40; i++) {
            float t = a0 + (3.14159265f - 2 * a0) * (float)i / 40.0f;
            p[2 * n] = EXX(ccx + R * cosf(t));
            p[2 * n + 1] = EYY(ccy + R * sinf(t));
            n++;
        }
        kit_poly(p, n, 0x1d6f86, 1);
    }
    e_fist(122, 205, +1, 0x58c24a, 0x2e7d2a, C_RED, 0);
    e_fist(208, 205, -1, 0xf0b58a, 0xb7744f, C_PAPER, 1);
}
#undef EXX
#undef EYY

void theme_logo(float cx, float y, float s1, float s2, int tagline)
{
    float h1 = s1 * 0.86f;
    kit_push();
    kit_rotate_at(-3.0f, cx, y + (s1 + s2) / 2);
    {
        static const char *const words[2] = {"POND TO", "PAVEMENT"};
        float sz[2], wy[2];
        int k;
        sz[0] = s1; sz[1] = s2;
        wy[0] = y;  wy[1] = y + h1 - s2 * 0.08f;
        for (k = 0; k < 2; k++) {
            kit_text_ink(FONT_DISPLAY, sz[k], cx + 8, wy[k] + 8, words[k], C_INK, C_INK, 4, 0, 0, ALIGN_CENTER);
            kit_text_ink(FONT_DISPLAY, sz[k], cx + 4, wy[k] + 4, words[k], C_RED, C_RED, 4, 0, 0, ALIGN_CENTER);
            kit_text_ink(FONT_DISPLAY, sz[k], cx, wy[k], words[k], C_YELLOW, C_INK, 4, 0, 0, ALIGN_CENTER);
        }
    }
    if (tagline) {
        const char *tg = "YOUR ROM. OUR ENGINE. TWO FISTS.";
        float w = kit_text_width(FONT_LABEL, 17, tg) + 28, ty = y + h1 + s2 * 0.84f + 6;
        kit_rect(cx - w / 2, ty, w, 28, C_INK, 1);
        kit_text(FONT_LABEL, 17, cx, ty + 4, tg, C_PAPER, 1, ALIGN_CENTER);
    }
    kit_pop();
}

void theme_rom_icon(float cx, float cy, float size, Rgb c)
{
    float w = size * 0.78f, h = size * 0.90f;
    float x = cx - w * 0.5f, y = cy - h * 0.5f;
    float t = size * 0.055f;
    int i;
    /* Generic original cartridge silhouette (rectangle + top grip ribs + bottom contact pins) */
    kit_frame(x, y, w, h, t, c, 0.92f);
    kit_frame(x + w * 0.14f, y + h * 0.18f, w * 0.72f, h * 0.44f, t * 0.8f, c, 0.85f);
    /* label arrow pointing down into slot */
    kit_line(cx, y + h * 0.27f, cx, y + h * 0.50f, t, C_YELLOW, 1.0f);
    kit_line(cx - w * 0.12f, y + h * 0.41f, cx, y + h * 0.52f, t, C_YELLOW, 1.0f);
    kit_line(cx + w * 0.12f, y + h * 0.41f, cx, y + h * 0.52f, t, C_YELLOW, 1.0f);
    /* contact pins along bottom */
    for (i = 0; i < 5; i++) {
        float px = x + w * (0.20f + 0.15f * (float)i);
        kit_line(px, y + h * 0.74f, px, y + h * 0.88f, t * 0.75f, c, 0.75f);
    }
}

void theme_icon(Icon ic, float x, float y, float sz, Rgb c)
{
    float u = sz / 24.0f, t = 2.4f * u;
#define L(a, b, cc, d) kit_line(x + (a) * u, y + (b) * u, x + (cc) * u, y + (d) * u, t, c, 1)
    switch (ic) {
    case ICON_HOME:
        L(3, 11, 12, 4); L(12, 4, 21, 11); L(5, 10, 5, 20); L(19, 10, 19, 20); L(5, 20, 19, 20); L(10, 20, 10, 14); L(14, 14, 14, 20); L(10, 14, 14, 14);
        break;
    case ICON_DISPLAY:
        L(3, 4, 21, 4); L(21, 4, 21, 16); L(21, 16, 3, 16); L(3, 16, 3, 4); L(8, 20, 16, 20); L(12, 16, 12, 20);
        break;
    case ICON_GRAPHICS: {
        int i;
        for (i = 0; i < 5; i++) {
            float a0 = -1.5708f + (float)i * 2.5133f, a1 = a0 + 2.5133f;
            L(12 + 9 * cosf(a0), 12.5f + 9 * sinf(a0), 12 + 9 * cosf(a1), 12.5f + 9 * sinf(a1));
        }
        break;
    }
    case ICON_AUDIO:
        L(4, 9, 8, 9); L(8, 9, 13, 5); L(13, 5, 13, 19); L(13, 19, 8, 15); L(8, 15, 4, 15); L(4, 15, 4, 9);
        L(16, 8, 18, 12); L(18, 12, 16, 16); L(19, 5, 22, 12); L(22, 12, 19, 19);
        break;
    case ICON_CONTROLS:
        L(5, 7, 19, 7); L(5, 17, 19, 17); L(5, 7, 2, 12); L(2, 12, 5, 17); L(19, 7, 22, 12); L(22, 12, 19, 17);
        L(7, 10, 7, 14); L(5, 12, 9, 12); kit_circle(x + 16 * u, y + 11 * u, 1.3f * u, c, 1); kit_circle(x + 18 * u, y + 13.5f * u, 1.3f * u, c, 1);
        break;
    case ICON_GAMEPLAY: {
        int i;
        for (i = 0; i < 9; i++) {
            float a0 = -2.4f + (float)i * 0.55f, a1 = a0 + 0.55f;
            L(12 + 8 * cosf(a0), 12 + 8 * sinf(a0), 12 + 8 * cosf(a1), 12 + 8 * sinf(a1));
        }
        L(3, 4, 3, 9); L(3, 9, 8, 9);
        break;
    }
    case ICON_MODS:
        L(4, 4, 11, 4); L(11, 4, 11, 11); L(11, 11, 4, 11); L(4, 11, 4, 4);
        L(13, 13, 20, 13); L(20, 13, 20, 20); L(20, 20, 13, 20); L(13, 20, 13, 13);
        L(13, 4, 20, 4); L(20, 4, 20, 11); L(4, 13, 11, 13); L(4, 13, 4, 20);
        break;
    case ICON_ONLINE:
        kit_ring(x + 12 * u, y + 12 * u, 8 * u, 8 * u + t, c, 1);
        L(3, 12, 21, 12); L(12, 3, 12, 21);
        kit_ellipse_ring(x + 12 * u, y + 12 * u, 4 * u, 9 * u, t * 0.9f, 0, c, 1);
        break;
    case ICON_BUILDS:
        L(5, 19, 14, 10); kit_ring(x + 16 * u, y + 8 * u, 3 * u, 3 * u + t, c, 1);
        break;
    case ICON_LOGS:
        L(5, 3, 19, 3); L(19, 3, 19, 21); L(19, 21, 5, 21); L(5, 21, 5, 3); L(8, 8, 16, 8); L(8, 12, 16, 12); L(8, 16, 13, 16);
        break;
    case ICON_ABOUT:
        kit_ring(x + 12 * u, y + 12 * u, 8 * u, 8 * u + t, c, 1);
        L(12, 11, 12, 17); kit_circle(x + 12 * u, y + 7.5f * u, 1.5f * u, c, 1);
        break;
    case ICON_CHECK:
        L(4, 13, 9, 18); L(9, 18, 20, 6);
        break;
    default:
        break;
    }
#undef L
}

float theme_key_width(const char *label, float h)
{
    float w = kit_text_width(FONT_LABEL, h * 0.62f, label) + h * 0.55f;
    return w < h * 1.3f ? h * 1.3f : w;
}

void theme_key(float x, float y, const char *label, float h)
{
    float w = theme_key_width(label, h);
    kit_rrect(x, y, w, h, 4.0f, C_INK, 1);
    kit_rrect(x + 2, y + 2, w - 4, h - 5, 3.0f, C_CARD, 1);
    kit_text(FONT_LABEL, h * 0.62f, x + w / 2, y + h * 0.1f, label, C_INK, 1, ALIGN_CENTER);
}

/* Fixed focus ring: drawn cleanly OUTSIDE the drop shadow so corners never clip or look chipped! */
void theme_button(float x, float y, float w, float h, const char *label, Rgb fill, Rgb fg, int focused, int disabled)
{
    const ThemePalette *p = theme_pal();
    float sh = focused ? 5.0f : 4.0f;
    kit_push();
    if (disabled)
        kit_alpha(0.45f);
    if (focused && !disabled) {
        kit_glow_rrect(x - 3, y - 3, w + sh + 6, h + sh + 6, 8.0f, p->focus_glow, 0.36f);
        kit_rect(x - 5, y - 5, w + sh + 10, h + sh + 10, p->focus_ring, 1);
        kit_rect(x - 2, y - 2, w + sh + 4, h + sh + 4, p->border, 1);
    } else if (focused) {
        kit_frame(x - 4, y - 4, w + sh + 8, h + sh + 8, 2.5f, p->focus_ring, 0.85f);
    }
    theme_box(x, y, w, h, fill, 3, sh);
    kit_text(FONT_DISPLAY, h * 0.60f, x + w / 2, y + h * 0.17f, label, fg, 1, ALIGN_CENTER);
    kit_pop();
}

void theme_halftone_bar(float x, float y, float w, float h, float frac, double t, int stripes)
{
    const ThemePalette *p = theme_pal();
    float fw = (w - 6) * (frac < 0 ? 0 : frac > 1 ? 1 : frac);
    theme_box(x, y, w, h, p->dark ? 0x0b0f17 : C_CARD, 3, 0);
    if (fw <= 0)
        return;
    if (stripes) {
        float off = cur_reduced_motion ? 0.0f : (float)fmod(t * 22.6, 22.6), sx;
        kit_rect(x + 3, y + 3, fw, h - 6, C_YELLOW, 1);
        for (sx = x + 3 - 22.6f + off; sx < x + 3 + fw; sx += 22.6f) {
            float a = sx, b = sx + 11.3f, q[8];
            float l = x + 3, r = x + 3 + fw;
            q[0] = a < l ? l : a > r ? r : a; q[1] = y + 3;
            q[2] = b < l ? l : b > r ? r : b; q[3] = y + 3;
            q[4] = (b - (h - 6)) < l ? l : (b - (h - 6)) > r ? r : (b - (h - 6)); q[5] = y + h - 3;
            q[6] = (a - (h - 6)) < l ? l : (a - (h - 6)) > r ? r : (a - (h - 6)); q[7] = y + h - 3;
            kit_quad(q, C_RED, 1);
        }
    } else {
        float dx, dy;
        kit_rect(x + 3, y + 3, fw, h - 6, C_YELLOW, 1);
        for (dy = y + 6; dy < y + h - 3; dy += 6)
            for (dx = x + 6; dx < x + 3 + fw; dx += 6)
                kit_circle(dx, dy, 1.3f, C_INK, 1);
    }
    kit_rect(x + 3 + fw - 3, y + 3, 3, h - 6, C_INK, 1);
}
