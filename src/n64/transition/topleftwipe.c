#include "n64/transition/topleftwipe.h"

#include "n64/transition/transitionpattern.h"

void DrawTopLeftDiagonalScreenWipe(s32 progress, s32 red, s32 green, s32 blue, s32 colorCorner) {
    Vtx *vertices = &g_pMenuGraphicsFrame->vertices[g_pMenuGraphicsFrame->vertexCount];

    g_pMenuGraphicsFrame->vertexCount += TOP_LEFT_WIPE_VERTEX_COUNT;
    vertices[TOP_LEFT_WIPE_CORNER].v.ob[0] = 0;
    vertices[TOP_LEFT_WIPE_CORNER].v.ob[1] = 0;
    vertices[TOP_LEFT_WIPE_CORNER].v.ob[2] = 0;
    vertices[TOP_LEFT_WIPE_CORNER].v.flag = 0;
    vertices[TOP_LEFT_WIPE_CORNER].v.tc[0] = 0;
    vertices[TOP_LEFT_WIPE_CORNER].v.tc[1] = 0;
    vertices[TOP_LEFT_WIPE_CORNER].v.cn[0] = 0;
    vertices[TOP_LEFT_WIPE_CORNER].v.cn[1] = 0;
    vertices[TOP_LEFT_WIPE_CORNER].v.cn[2] = 0;
    vertices[TOP_LEFT_WIPE_CORNER].v.cn[3] = 0;

    vertices[TOP_LEFT_WIPE_TOP_EDGE].v.ob[0] = progress * TRANSITION_WIDTH / TRANSITION_FIXED_ONE;
    vertices[TOP_LEFT_WIPE_TOP_EDGE].v.ob[1] = 0;
    vertices[TOP_LEFT_WIPE_TOP_EDGE].v.ob[2] = 0;
    vertices[TOP_LEFT_WIPE_TOP_EDGE].v.flag = 0;
    vertices[TOP_LEFT_WIPE_TOP_EDGE].v.tc[0] = 0;
    vertices[TOP_LEFT_WIPE_TOP_EDGE].v.tc[1] = 0;
    vertices[TOP_LEFT_WIPE_TOP_EDGE].v.cn[0] = 0;
    vertices[TOP_LEFT_WIPE_TOP_EDGE].v.cn[1] = 0;
    vertices[TOP_LEFT_WIPE_TOP_EDGE].v.cn[2] = 0;
    vertices[TOP_LEFT_WIPE_TOP_EDGE].v.cn[3] = 0;

    vertices[TOP_LEFT_WIPE_LEFT_EDGE].v.ob[0] = 0;
    vertices[TOP_LEFT_WIPE_LEFT_EDGE].v.ob[1] = progress * TRANSITION_HEIGHT / TRANSITION_FIXED_ONE;
    vertices[TOP_LEFT_WIPE_LEFT_EDGE].v.ob[2] = 0;
    vertices[TOP_LEFT_WIPE_LEFT_EDGE].v.flag = 0;
    vertices[TOP_LEFT_WIPE_LEFT_EDGE].v.tc[0] = 0;
    vertices[TOP_LEFT_WIPE_LEFT_EDGE].v.tc[1] = 0;
    vertices[TOP_LEFT_WIPE_LEFT_EDGE].v.cn[0] = 0;
    vertices[TOP_LEFT_WIPE_LEFT_EDGE].v.cn[1] = 0;
    vertices[TOP_LEFT_WIPE_LEFT_EDGE].v.cn[2] = 0;
    vertices[TOP_LEFT_WIPE_LEFT_EDGE].v.cn[3] = 0;

    vertices[TOP_LEFT_WIPE_TOP_RIGHT].v.ob[0] = TRANSITION_WIDTH;
    vertices[TOP_LEFT_WIPE_TOP_RIGHT].v.ob[1] = 0;
    vertices[TOP_LEFT_WIPE_TOP_RIGHT].v.ob[2] = 0;
    vertices[TOP_LEFT_WIPE_TOP_RIGHT].v.flag = 0;
    vertices[TOP_LEFT_WIPE_TOP_RIGHT].v.tc[0] = 0;
    vertices[TOP_LEFT_WIPE_TOP_RIGHT].v.tc[1] = 0;
    vertices[TOP_LEFT_WIPE_TOP_RIGHT].v.cn[0] = 0;
    vertices[TOP_LEFT_WIPE_TOP_RIGHT].v.cn[1] = 0;
    vertices[TOP_LEFT_WIPE_TOP_RIGHT].v.cn[2] = 0;
    vertices[TOP_LEFT_WIPE_TOP_RIGHT].v.cn[3] = 0;

    vertices[TOP_LEFT_WIPE_BOTTOM_LEFT].v.ob[0] = 0;
    vertices[TOP_LEFT_WIPE_BOTTOM_LEFT].v.ob[1] = TRANSITION_HEIGHT;
    vertices[TOP_LEFT_WIPE_BOTTOM_LEFT].v.ob[2] = 0;
    vertices[TOP_LEFT_WIPE_BOTTOM_LEFT].v.flag = 0;
    vertices[TOP_LEFT_WIPE_BOTTOM_LEFT].v.tc[0] = 0;
    vertices[TOP_LEFT_WIPE_BOTTOM_LEFT].v.tc[1] = 0;
    vertices[TOP_LEFT_WIPE_BOTTOM_LEFT].v.cn[0] = 0;
    vertices[TOP_LEFT_WIPE_BOTTOM_LEFT].v.cn[1] = 0;
    vertices[TOP_LEFT_WIPE_BOTTOM_LEFT].v.cn[2] = 0;
    vertices[TOP_LEFT_WIPE_BOTTOM_LEFT].v.cn[3] = 0;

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
