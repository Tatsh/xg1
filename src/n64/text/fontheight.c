#include "n64/text/font.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

void SetFontPixelHeight(u32 height) {
    height &= 0xFF;
    g_nFontCharacterSpacing = FONT_DEFAULT_CHARACTER_SPACING;
    g_nFontPixelHeight = height;
    g_nFontLineSpacing = height + height / 2;
    g_nFontShadowOffset = MAX((s32)MIN(FONT_MAX_SHADOW_OFFSET, height / FONT_SHADOW_HEIGHT_DIVISOR),
                              FONT_MIN_SHADOW_OFFSET);
    g_pCachedFontCharacterRange = 0;
    g_pCachedFontFaceStrike = 0;
}
