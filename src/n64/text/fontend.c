#include "n64/text/font.h"

void EndFontRendering(Gfx **displayList) {
    FlushFontGlyphBatch(displayList);
    gDPPipeSync((*displayList)++);
    gDPSetTexturePersp((*displayList)++, G_TP_PERSP);
}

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
