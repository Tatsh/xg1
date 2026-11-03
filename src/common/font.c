#include "font.h"

void SetFontFamily(u8 family) {
    g_nFontFamily = family;
    g_pCachedFontCharacterRange = 0;
    g_pCachedFontFaceStrike = 0;
}

void SetFontBatchingEnabled(s32 enabled) {
    g_nFontBatchingEnabled = enabled;
}

void SetFontLineSpacing(u8 spacing) {
    g_nFontLineSpacing = spacing;
}

void SetFontCharacterSpacing(s8 spacing) {
    g_nFontCharacterSpacing = spacing;
}
