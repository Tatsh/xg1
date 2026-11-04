#include "font.h"

#include "resource.h"

void EndFontRendering(Gfx **displayList) {
    FlushFontGlyphBatch(displayList);
    gDPPipeSync((*displayList)++);
    gDPSetTexturePersp((*displayList)++, G_TP_PERSP);
}

void AllocateFontBatchBuffers(void) {
    g_pQueuedTextGlyphRecords = AllocatePermanentResourceBytes(0x1800);
    g_pQueuedTextGlyphGroups = AllocatePermanentResourceBytes(0x300);
}

void SetFontTextColor(u32 color) {
    g_dwFontPrimaryColor = color | 0xFF000000;
    g_dwFontSecondaryColor = 0x00FF00FF;
}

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
