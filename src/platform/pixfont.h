/* The in-game menu's 8x8 pixel font: Press Start 2P (SIL OFL, res/fonts), loaded unmodified from fonts/ next to the
 * exe and rasterised at 8 px into a one-bit atlas per renderer. Falls back to SDL's debug font if the file is missing.
 * Text takes the renderer's draw colour, like SDL_RenderDebugText. */
#ifndef BTDD_PIXFONT_H
#define BTDD_PIXFONT_H
#include <SDL3/SDL.h>

void pixfont_text(SDL_Renderer *r, float x, float y, const char *s);

#endif
