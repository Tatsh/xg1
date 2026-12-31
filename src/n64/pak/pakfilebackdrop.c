#include "n64/pak/pakfilebackdrop.h"

#include "n64/frontend/menuquad.h"
#include "n64/runtime/graphicsmemory.h"

enum {
    PAK_BACKDROP_HALF_WIDTH = 160,
    PAK_BACKDROP_TOP_HEIGHT = 64,
    PAK_BACKDROP_BOTTOM_HEIGHT = 176,
    PAK_BACKDROP_ALPHA_SHIFT = 24,
    PAK_BACKDROP_EDGE_ALPHA_NUMERATOR = 7,
    PAK_BACKDROP_EDGE_ALPHA_DENOMINATOR = 8,
    PAK_BACKDROP_BOTTOM_ALPHA_DIVISOR = 2
};

#define PAK_BACKDROP_COLOR(alpha) ((u32)(alpha) << PAK_BACKDROP_ALPHA_SHIFT)
#define PAK_BACKDROP_EDGE_COLOR(alpha)                                                             \
    PAK_BACKDROP_COLOR((s32)((u32)(alpha) * PAK_BACKDROP_EDGE_ALPHA_NUMERATOR) /                   \
                       PAK_BACKDROP_EDGE_ALPHA_DENOMINATOR)

void DrawControllerPakFileManagerBackdrop(s32 opacity) {
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF, G_RM_NOOP2);
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_SHADE, G_CC_SHADE);
    gDPSetAlphaDither(g_pGraphicsCommandWriteCursor++, G_AD_NOTPATTERN);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            0,
                            0,
                            PAK_BACKDROP_HALF_WIDTH,
                            PAK_BACKDROP_TOP_HEIGHT,
                            0,
                            0,
                            0,
                            PAK_BACKDROP_EDGE_COLOR(opacity),
                            PAK_BACKDROP_EDGE_COLOR(opacity),
                            PAK_BACKDROP_COLOR(opacity),
                            PAK_BACKDROP_EDGE_COLOR(opacity));
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            PAK_BACKDROP_HALF_WIDTH,
                            0,
                            PAK_BACKDROP_HALF_WIDTH,
                            PAK_BACKDROP_TOP_HEIGHT,
                            0,
                            0,
                            0,
                            PAK_BACKDROP_EDGE_COLOR(opacity),
                            PAK_BACKDROP_EDGE_COLOR(opacity),
                            PAK_BACKDROP_EDGE_COLOR(opacity),
                            PAK_BACKDROP_COLOR(opacity));
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            0,
                            PAK_BACKDROP_TOP_HEIGHT,
                            PAK_BACKDROP_HALF_WIDTH,
                            PAK_BACKDROP_BOTTOM_HEIGHT,
                            0,
                            0,
                            0,
                            PAK_BACKDROP_EDGE_COLOR(opacity),
                            PAK_BACKDROP_COLOR(opacity),
                            PAK_BACKDROP_EDGE_COLOR(opacity),
                            PAK_BACKDROP_COLOR(opacity / PAK_BACKDROP_BOTTOM_ALPHA_DIVISOR));
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            PAK_BACKDROP_HALF_WIDTH,
                            PAK_BACKDROP_TOP_HEIGHT,
                            PAK_BACKDROP_HALF_WIDTH,
                            PAK_BACKDROP_BOTTOM_HEIGHT,
                            0,
                            0,
                            0,
                            PAK_BACKDROP_COLOR(opacity),
                            PAK_BACKDROP_EDGE_COLOR(opacity),
                            PAK_BACKDROP_COLOR(opacity / PAK_BACKDROP_BOTTOM_ALPHA_DIVISOR),
                            PAK_BACKDROP_EDGE_COLOR(opacity));
    FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetAlphaDither(g_pGraphicsCommandWriteCursor++, G_AD_NOISE);
}
