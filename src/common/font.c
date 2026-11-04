#include "font.h"

#include "resource.h"

void SetFontRectangleRenderMode(Gfx **displayList) {
    FlushFontGlyphBatch(displayList);
    gDPPipeSync((*displayList)++);
    gDPSetTexturePersp((*displayList)++, G_TP_NONE);
    gDPSetCombineMode((*displayList)++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    g_nFontQuadRenderingEnabled = 0;
    g_nFontQuadVertexDepth = 0;
}

void SetFontQuadRenderMode(Gfx **displayList, s32 depth) {
    FlushFontGlyphBatch(displayList);
    gDPPipeSync((*displayList)++);
    gDPSetTexturePersp((*displayList)++, G_TP_PERSP);
    gDPSetCombineMode((*displayList)++, G_CC_MODULATEIA, G_CC_MODULATEIA);
    g_nFontQuadRenderingEnabled = 1;
    g_nFontQuadVertexDepth = depth;
}

void SetTextBatchRenderMode(Gfx **displayList, s32 antialiasing) {
    FlushFontGlyphBatch(displayList);
    gDPPipeSync((*displayList)++);
    if (antialiasing) {
        gDPSetRenderMode((*displayList)++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    } else {
        gDPSetRenderMode((*displayList)++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    }
}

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
