/* Pond to Pavement Neo-Arcade Enamel look: WCAG 2.1 AA/AAA palette tokens (Enamel Print default + Midnight
 * Arcade OLED mode) and shared UI pieces across all launcher screens. */
#ifndef BTDD_LAUNCHER_THEME_H
#define BTDD_LAUNCHER_THEME_H
#include "kit.h"

/* Core brand enamel accents (high contrast, invariant or paired via theme_pal()) */
#define C_GREEN      0x1a612d /* emerald glow center */
#define C_GREEN_HI   0x38d957 /* emerald success / upgrade ready (AAA with ink) */
#define C_GREEN_DEEP 0x124d26 /* inactive sidebar rail (8.82:1 with paper) */
#define C_FIELD_DARK 0x0e2418 /* deep midnight emerald field outer */
#define C_HALFTONE   0x07170e
#define C_INK        0x0d1018 /* obsidian ink, borders, shadows, chrome bars */
#define C_PAPER      0xf7f1e3 /* warm enamel cream */
#define C_CARD       0xfffaf0 /* elevated inner card */
#define C_YELLOW     0xffc928 /* electric amber CTA / focus / selected tab */
#define C_RED        0xb8290d /* deep vermilion (5.55:1 AA on cream!) */
#define C_RED_HOT    0xff5e3a /* luminous vermilion for dark/OLED surfaces (6.00:1) */
#define C_CYAN       0x4ad4f5 /* verified / picture / paste / toast */
#define C_SPACE      0x181030
#define C_GREY       0x9aa5bc /* muted text on dark bars (7.68:1 AAA) */
#define C_OK         0x0b6e35 /* positive stamp on cream (6.12:1 AA) */
#define C_WARN       0xff922b
#define C_WHITE      0xfffaf0
#define C_INK_DIM    0x434857 /* muted text on cream (8.10:1 AAA) */

typedef struct ThemePalette {
    Rgb field_hi, field_mid, field_dark, halftone;
    Rgb rail_idle, rail_hover, rail_fg;
    Rgb panel, card, card_focus;
    Rgb text, text_dim, accent, ok_text;
    Rgb border, chrome, chrome_muted;
    Rgb focus_ring, focus_glow;
    int dark; /* 1 for Midnight Arcade OLED */
} ThemePalette;

typedef enum Icon {
    ICON_HOME, ICON_DISPLAY, ICON_GRAPHICS, ICON_AUDIO, ICON_CONTROLS, ICON_GAMEPLAY, ICON_MODS, ICON_ONLINE,
    ICON_BUILDS, ICON_LOGS, ICON_ABOUT, ICON_CHECK, ICON_COUNT
} Icon;

int theme_init(void);  /* builds fast 640x360 backdrop textures; 0 on success */
void theme_quit(void);
void theme_set_mode(int mode);            /* 0 = Enamel Print (default), 1 = Midnight Arcade (OLED) */
void theme_set_reduced_motion(int on);    /* 1 = freeze idle sheen & ray rotation */
const ThemePalette *theme_pal(void);

/* the emblem artwork (res/art/emblem.png, RGBA) & top-bar brand icon (res/art/icon.png); 0 if loaded. */
int theme_load_logo(const char *path);
int theme_load_icon(const char *path);
int theme_logo_art(float x, float y, float w, float h);
int theme_icon_art(float x, float y, float size);

void theme_backdrop(double t, int settings); /* field + halftone + calm turning rays */
void theme_titlebar(const char *crumb, const char *version);
void theme_footer_dock(void);                /* dedicated 48px dark bottom dock (y=672..720) */
void theme_box(float x, float y, float w, float h, Rgb fill, float border, float shadow); /* comic box */
void theme_sticker(float x, float y, const char *text, float deg);                        /* yellow caption */
void theme_badge(float x, float y, const char *text, Rgb fill, Rgb fg);                   /* 24px tall, 15px text */
float theme_badge_width(const char *text);
void theme_stamp(float rx, float cy, const char *text, Rgb c); /* right-aligned at rx, centred on cy */
void theme_emblem(float cx, float cy, float size);
void theme_logo(float cx, float y, float s1, float s2, int tagline);
/* Option 1 approved Beveled Arcade Plaque PLAY CTA (chamfered octagon matching emblem_a_enamel_crest) */
void theme_play_plaque(float x, float y, float w, float h, const char *text, const char *key_hint, int enabled,
                       int focused, double t);
void theme_burst(float x, float y, float w, float h, const char *text, float text_size, int enabled, double t);
void theme_icon(Icon ic, float x, float y, float size, Rgb c);
void theme_key(float x, float y, const char *label, float h); /* keyboard / pad key chip */
float theme_key_width(const char *label, float h);
void theme_button(float x, float y, float w, float h, const char *label, Rgb fill, Rgb fg, int focused, int disabled);
void theme_halftone_bar(float x, float y, float w, float h, float frac, double t, int stripes);
/* original generic ROM-cartridge line icon (for First-Run drop zone; zero console branding) */
void theme_rom_icon(float cx, float cy, float size, Rgb c);

#endif
