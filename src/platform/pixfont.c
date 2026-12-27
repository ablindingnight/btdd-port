/* Press Start 2P at 8 px (see pixfont.h). */
#include "pixfont.h"

#include "stb_truetype.h"

#define FIRST 32
#define COUNT 95 /* printable ASCII */

static SDL_Renderer *atlas_ren;
static SDL_Texture *atlas;
static int tried;

static SDL_Texture *build(SDL_Renderer *r)
{
    char path[1024];
    size_t len;
    unsigned char *ttf;
    stbtt_fontinfo f;
    Uint32 px[COUNT * 8 * 8];
    float scale;
    int asc, i;
    SDL_Surface *s;
    SDL_Texture *t = NULL;
    SDL_snprintf(path, sizeof path, "%sfonts/PressStart2P-Regular.ttf", SDL_GetBasePath() ? SDL_GetBasePath() : "");
    ttf = SDL_LoadFile(path, &len);
    if (!ttf || len < 64) {
        SDL_free(ttf);
        return NULL;
    }
    {
        int font_off = stbtt_GetFontOffsetForIndex(ttf, 0);
        if (font_off < 0 || !stbtt_InitFont(&f, ttf, font_off)) {
            SDL_free(ttf);
            return NULL;
        }
    }
    scale = stbtt_ScaleForMappingEmToPixels(&f, 8);
    stbtt_GetFontVMetrics(&f, &asc, NULL, NULL);
    SDL_memset(px, 0, sizeof px);
    for (i = 0; i < COUNT; i++) {
        unsigned char g[8 * 8];
        int x0, y0, x1, y1, gx, gy, base = (int)SDL_floorf((float)asc * scale + 0.5f);
        SDL_memset(g, 0, sizeof g);
        stbtt_GetCodepointBitmapBox(&f, FIRST + i, scale, scale, &x0, &y0, &x1, &y1);
        stbtt_MakeCodepointBitmap(&f, g, 8, 8, 8, scale, scale, FIRST + i);
        for (gy = 0; gy < 8; gy++)
            for (gx = 0; gx < 8; gx++) {
                int ox = x0 + gx, oy = base + y0 + gy;
                if (ox >= 0 && ox < 8 && oy >= 0 && oy < 8 && g[gy * 8 + gx] >= 128)
                    px[oy * COUNT * 8 + i * 8 + ox] = 0xffffffffu;
            }
        /* Slashed/dotted zero ('0') so join codes are unmistakable from letter 'O' */
        if (FIRST + i == '0') {
            px[3 * COUNT * 8 + i * 8 + 4] = 0xffffffffu;
            px[4 * COUNT * 8 + i * 8 + 3] = 0xffffffffu;
        }
    }
    SDL_free(ttf);
    s = SDL_CreateSurfaceFrom(COUNT * 8, 8, SDL_PIXELFORMAT_ARGB8888, px, COUNT * 8 * 4);
    if (s) {
        t = SDL_CreateTextureFromSurface(r, s);
        SDL_DestroySurface(s);
    }
    if (t) {
        SDL_SetTextureScaleMode(t, SDL_SCALEMODE_NEAREST);
        SDL_SetTextureBlendMode(t, SDL_BLENDMODE_BLEND);
    }
    return t;
}

void pixfont_text(SDL_Renderer *r, float x, float y, const char *s)
{
    Uint8 cr, cg, cb, ca;
    if (r != atlas_ren) { /* a new renderer (the old one took its textures with it) */
        atlas_ren = r;
        atlas = NULL;
        tried = 0;
    }
    if (!tried) {
        tried = 1;
        atlas = build(r);
    }
    if (!atlas) {
        SDL_RenderDebugText(r, x, y, s);
        return;
    }
    SDL_GetRenderDrawColor(r, &cr, &cg, &cb, &ca);
    SDL_SetTextureColorMod(atlas, cr, cg, cb);
    SDL_SetTextureAlphaMod(atlas, ca);
    for (; *s; s++, x += 8) {
        int c = (unsigned char)*s;
        SDL_FRect src, dst = {x, y, 8, 8};
        if (c == ' ')
            continue;
        if (c < FIRST || c >= FIRST + COUNT)
            c = '?';
        src.x = (float)((c - FIRST) * 8);
        src.y = 0;
        src.w = src.h = 8;
        SDL_RenderTexture(r, atlas, &src, &dst);
    }
}
