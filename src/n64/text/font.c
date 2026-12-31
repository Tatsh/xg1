#include "n64/text/font.h"

void SetFontCharacterSpacing(s8 spacing) {
    g_nFontCharacterSpacing = spacing;
}

void SetFontLineSpacing(u8 spacing) {
    g_nFontLineSpacing = spacing;
}

void SetFontTextColor(u32 color) {
    g_dwFontPrimaryColor = color | 0xFF000000;
    g_dwFontSecondaryColor = 0x00FF00FF;
}

void SetFontBatchingEnabled(s32 enabled) {
    g_nFontBatchingEnabled = enabled;
}
