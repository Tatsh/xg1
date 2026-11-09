#include "n64/drafts/bottomrightwipe.h"

#define BOTTOM_RIGHT_VERTEX(vertex, x, y)                                                          \
    do {                                                                                           \
        (vertex).v.ob[0] = (x);                                                                    \
        (vertex).v.ob[1] = (y);                                                                    \
        (vertex).v.ob[2] = 0;                                                                      \
        (vertex).v.flag = 0;                                                                       \
        (vertex).v.tc[0] = 0;                                                                      \
        (vertex).v.tc[1] = 0;                                                                      \
        (vertex).v.cn[0] = 0;                                                                      \
        (vertex).v.cn[1] = 0;                                                                      \
        (vertex).v.cn[2] = 0;                                                                      \
        (vertex).v.cn[3] = 0;                                                                      \
    } while (0)

void DrawBottomRightDiagonalScreenWipe(
    s32 progress, s32 red, s32 green, s32 blue, s32 colorCorner) {
    Vtx *vertices = &g_pMenuGraphicsFrame->vertices[g_pMenuGraphicsFrame->vertexCount];

    g_pMenuGraphicsFrame->vertexCount += BOTTOM_RIGHT_WIPE_VERTEX_COUNT;
    BOTTOM_RIGHT_VERTEX(vertices[BOTTOM_RIGHT_WIPE_CORNER], TRANSITION_WIDTH, TRANSITION_HEIGHT);
    BOTTOM_RIGHT_VERTEX(vertices[BOTTOM_RIGHT_WIPE_BOTTOM_EDGE],
                        TRANSITION_WIDTH - progress * TRANSITION_WIDTH / TRANSITION_FIXED_ONE,
                        TRANSITION_HEIGHT);
    BOTTOM_RIGHT_VERTEX(vertices[BOTTOM_RIGHT_WIPE_RIGHT_EDGE],
                        TRANSITION_WIDTH,
                        TRANSITION_HEIGHT - progress * TRANSITION_HEIGHT / TRANSITION_FIXED_ONE);
    BOTTOM_RIGHT_VERTEX(vertices[BOTTOM_RIGHT_WIPE_TOP_RIGHT], TRANSITION_WIDTH, 0);
    BOTTOM_RIGHT_VERTEX(vertices[BOTTOM_RIGHT_WIPE_BOTTOM_LEFT], 0, TRANSITION_HEIGHT);
    gSPVertex(g_pGraphicsCommandWriteCursor++, vertices, BOTTOM_RIGHT_WIPE_VERTEX_COUNT, 0);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, TRANSITION_DEPTH_RENDER_MODE, G_RM_NOOP2);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++, 0, 0, 0, 0, 0, 0);
    gDPSetPrimDepth(g_pGraphicsCommandWriteCursor++, 0, 0);
    if (colorCorner) {
        gSP2Triangles(g_pGraphicsCommandWriteCursor++, 2, 4, 1, 0, 2, 3, 4, 0);
    } else {
        gSP1Triangle(g_pGraphicsCommandWriteCursor++, 0, 2, 1, 0);
    }
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetPrimColor(
        g_pGraphicsCommandWriteCursor++, 0, 0, red, green, blue, TRANSITION_OPAQUE_ALPHA);
    gDPSetPrimDepth(g_pGraphicsCommandWriteCursor++, TRANSITION_FAR_DEPTH, 0);
    if (g_nScreenTransitionDepthOnly) {
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, TRANSITION_DEPTH_RENDER_MODE, G_RM_NOOP2);
    } else {
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, TRANSITION_COLOR_RENDER_MODE, G_RM_NOOP2);
    }
    if (colorCorner) {
        gSP1Triangle(g_pGraphicsCommandWriteCursor++, 0, 2, 1, 0);
    } else {
        gSP2Triangles(g_pGraphicsCommandWriteCursor++, 2, 4, 1, 0, 2, 3, 4, 0);
    }
}
