#include "n64/drafts/topleftwipe.h"

#include "n64/drafts/transitionpattern.h"

#define TOP_LEFT_VERTEX(vertex, x, y)                                                              \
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

void DrawTopLeftDiagonalScreenWipe(s32 progress, s32 red, s32 green, s32 blue, s32 colorCorner) {
    Vtx *vertices = &g_pMenuGraphicsFrame->vertices[g_pMenuGraphicsFrame->vertexCount];

    g_pMenuGraphicsFrame->vertexCount += TOP_LEFT_WIPE_VERTEX_COUNT;
    TOP_LEFT_VERTEX(vertices[TOP_LEFT_WIPE_CORNER], 0, 0);
    TOP_LEFT_VERTEX(
        vertices[TOP_LEFT_WIPE_TOP_EDGE], progress * TRANSITION_WIDTH / TRANSITION_FIXED_ONE, 0);
    TOP_LEFT_VERTEX(
        vertices[TOP_LEFT_WIPE_LEFT_EDGE], 0, progress * TRANSITION_HEIGHT / TRANSITION_FIXED_ONE);
    TOP_LEFT_VERTEX(vertices[TOP_LEFT_WIPE_TOP_RIGHT], TRANSITION_WIDTH, 0);
    TOP_LEFT_VERTEX(vertices[TOP_LEFT_WIPE_BOTTOM_LEFT], 0, TRANSITION_HEIGHT);
    gSPVertex(g_pGraphicsCommandWriteCursor++, vertices, TOP_LEFT_WIPE_VERTEX_COUNT, 0);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, TRANSITION_DEPTH_RENDER_MODE, G_RM_NOOP2);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++, 0, 0, 0, 0, 0, 0);
    gDPSetPrimDepth(g_pGraphicsCommandWriteCursor++, 0, 0);
    if (colorCorner) {
        gSP2Triangles(g_pGraphicsCommandWriteCursor++,
                      TOP_LEFT_WIPE_LEFT_EDGE,
                      TOP_LEFT_WIPE_BOTTOM_LEFT,
                      TOP_LEFT_WIPE_TOP_EDGE,
                      0,
                      TOP_LEFT_WIPE_TOP_EDGE,
                      TOP_LEFT_WIPE_BOTTOM_LEFT,
                      TOP_LEFT_WIPE_TOP_RIGHT,
                      0);
    } else {
        gSP1Triangle(g_pGraphicsCommandWriteCursor++,
                     TOP_LEFT_WIPE_CORNER,
                     TOP_LEFT_WIPE_LEFT_EDGE,
                     TOP_LEFT_WIPE_TOP_EDGE,
                     0);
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
        gSP1Triangle(g_pGraphicsCommandWriteCursor++,
                     TOP_LEFT_WIPE_CORNER,
                     TOP_LEFT_WIPE_LEFT_EDGE,
                     TOP_LEFT_WIPE_TOP_EDGE,
                     0);
    } else {
        gSP2Triangles(g_pGraphicsCommandWriteCursor++,
                      TOP_LEFT_WIPE_LEFT_EDGE,
                      TOP_LEFT_WIPE_BOTTOM_LEFT,
                      TOP_LEFT_WIPE_TOP_EDGE,
                      0,
                      TOP_LEFT_WIPE_TOP_EDGE,
                      TOP_LEFT_WIPE_BOTTOM_LEFT,
                      TOP_LEFT_WIPE_TOP_RIGHT,
                      0);
    }
}
