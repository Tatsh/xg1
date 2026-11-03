#include "font.h"

void SetFontBatchingEnabled(s32 enabled) {
    g_nFontBatchingEnabled = enabled;
}

void SetFontLineSpacing(u8 spacing) {
    g_nFontLineSpacing = spacing;
}

void SetFontCharacterSpacing(s8 spacing) {
    g_nFontCharacterSpacing = spacing;
}
