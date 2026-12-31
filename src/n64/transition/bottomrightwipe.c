#include "n64/transition/bottomrightwipe.h"

void DrawBottomRightDiagonalScreenWipe(
    s32 progress, s32 red, s32 green, s32 blue, s32 colorCorner) {
    Vtx *vertices = &g_pMenuGraphicsFrame->vertices[g_pMenuGraphicsFrame->vertexCount];

    g_pMenuGraphicsFrame->vertexCount += BOTTOM_RIGHT_WIPE_VERTEX_COUNT;

    vertices[BOTTOM_RIGHT_WIPE_CORNER].v.ob[0] = TRANSITION_WIDTH;
    vertices[BOTTOM_RIGHT_WIPE_CORNER].v.ob[1] = TRANSITION_HEIGHT;
    vertices[BOTTOM_RIGHT_WIPE_CORNER].v.ob[2] = 0;
    vertices[BOTTOM_RIGHT_WIPE_CORNER].v.flag = 0;
    vertices[BOTTOM_RIGHT_WIPE_CORNER].v.tc[0] = 0;
    vertices[BOTTOM_RIGHT_WIPE_CORNER].v.tc[1] = 0;
    vertices[BOTTOM_RIGHT_WIPE_CORNER].v.cn[0] = 0;
    vertices[BOTTOM_RIGHT_WIPE_CORNER].v.cn[1] = 0;
    vertices[BOTTOM_RIGHT_WIPE_CORNER].v.cn[2] = 0;
    vertices[BOTTOM_RIGHT_WIPE_CORNER].v.cn[3] = 0;

    vertices[BOTTOM_RIGHT_WIPE_BOTTOM_EDGE].v.ob[0] =
        TRANSITION_WIDTH - progress * TRANSITION_WIDTH / TRANSITION_FIXED_ONE;
    vertices[BOTTOM_RIGHT_WIPE_BOTTOM_EDGE].v.ob[1] = TRANSITION_HEIGHT;
    vertices[BOTTOM_RIGHT_WIPE_BOTTOM_EDGE].v.ob[2] = 0;
    vertices[BOTTOM_RIGHT_WIPE_BOTTOM_EDGE].v.flag = 0;
    vertices[BOTTOM_RIGHT_WIPE_BOTTOM_EDGE].v.tc[0] = 0;
    vertices[BOTTOM_RIGHT_WIPE_BOTTOM_EDGE].v.tc[1] = 0;
    vertices[BOTTOM_RIGHT_WIPE_BOTTOM_EDGE].v.cn[0] = 0;
    vertices[BOTTOM_RIGHT_WIPE_BOTTOM_EDGE].v.cn[1] = 0;
    vertices[BOTTOM_RIGHT_WIPE_BOTTOM_EDGE].v.cn[2] = 0;
    vertices[BOTTOM_RIGHT_WIPE_BOTTOM_EDGE].v.cn[3] = 0;

    vertices[BOTTOM_RIGHT_WIPE_RIGHT_EDGE].v.ob[0] = TRANSITION_WIDTH;
    vertices[BOTTOM_RIGHT_WIPE_RIGHT_EDGE].v.ob[1] =
        TRANSITION_HEIGHT - progress * TRANSITION_HEIGHT / TRANSITION_FIXED_ONE;
    vertices[BOTTOM_RIGHT_WIPE_RIGHT_EDGE].v.ob[2] = 0;
    vertices[BOTTOM_RIGHT_WIPE_RIGHT_EDGE].v.flag = 0;
    vertices[BOTTOM_RIGHT_WIPE_RIGHT_EDGE].v.tc[0] = 0;
    vertices[BOTTOM_RIGHT_WIPE_RIGHT_EDGE].v.tc[1] = 0;
    vertices[BOTTOM_RIGHT_WIPE_RIGHT_EDGE].v.cn[0] = 0;
    vertices[BOTTOM_RIGHT_WIPE_RIGHT_EDGE].v.cn[1] = 0;
    vertices[BOTTOM_RIGHT_WIPE_RIGHT_EDGE].v.cn[2] = 0;
    vertices[BOTTOM_RIGHT_WIPE_RIGHT_EDGE].v.cn[3] = 0;

    vertices[BOTTOM_RIGHT_WIPE_TOP_RIGHT].v.ob[0] = TRANSITION_WIDTH;
    vertices[BOTTOM_RIGHT_WIPE_TOP_RIGHT].v.ob[1] = 0;
    vertices[BOTTOM_RIGHT_WIPE_TOP_RIGHT].v.ob[2] = 0;
    vertices[BOTTOM_RIGHT_WIPE_TOP_RIGHT].v.flag = 0;
    vertices[BOTTOM_RIGHT_WIPE_TOP_RIGHT].v.tc[0] = 0;
    vertices[BOTTOM_RIGHT_WIPE_TOP_RIGHT].v.tc[1] = 0;
    vertices[BOTTOM_RIGHT_WIPE_TOP_RIGHT].v.cn[0] = 0;
    vertices[BOTTOM_RIGHT_WIPE_TOP_RIGHT].v.cn[1] = 0;
    vertices[BOTTOM_RIGHT_WIPE_TOP_RIGHT].v.cn[2] = 0;
    vertices[BOTTOM_RIGHT_WIPE_TOP_RIGHT].v.cn[3] = 0;

    vertices[BOTTOM_RIGHT_WIPE_BOTTOM_LEFT].v.ob[0] = 0;
    vertices[BOTTOM_RIGHT_WIPE_BOTTOM_LEFT].v.ob[1] = TRANSITION_HEIGHT;
    vertices[BOTTOM_RIGHT_WIPE_BOTTOM_LEFT].v.ob[2] = 0;
    vertices[BOTTOM_RIGHT_WIPE_BOTTOM_LEFT].v.flag = 0;
    vertices[BOTTOM_RIGHT_WIPE_BOTTOM_LEFT].v.tc[0] = 0;
    vertices[BOTTOM_RIGHT_WIPE_BOTTOM_LEFT].v.tc[1] = 0;
    vertices[BOTTOM_RIGHT_WIPE_BOTTOM_LEFT].v.cn[0] = 0;
    vertices[BOTTOM_RIGHT_WIPE_BOTTOM_LEFT].v.cn[1] = 0;
    vertices[BOTTOM_RIGHT_WIPE_BOTTOM_LEFT].v.cn[2] = 0;
    vertices[BOTTOM_RIGHT_WIPE_BOTTOM_LEFT].v.cn[3] = 0;

    gSPVertex(g_pGraphicsCommandWriteCursor++, vertices, BOTTOM_RIGHT_WIPE_VERTEX_COUNT, 0);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, TRANSITION_DEPTH_RENDER_MODE, G_RM_NOOP2);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++, 0, 0, 0, 0, 0, 0);
    gDPSetPrimDepth(g_pGraphicsCommandWriteCursor++, 0, 0);
    if (colorCorner) {
        gSP2Triangles(g_pGraphicsCommandWriteCursor++,
                      BOTTOM_RIGHT_WIPE_RIGHT_EDGE,
                      BOTTOM_RIGHT_WIPE_BOTTOM_LEFT,
                      BOTTOM_RIGHT_WIPE_BOTTOM_EDGE,
                      0,
                      BOTTOM_RIGHT_WIPE_RIGHT_EDGE,
                      BOTTOM_RIGHT_WIPE_TOP_RIGHT,
                      BOTTOM_RIGHT_WIPE_BOTTOM_LEFT,
                      0);
    } else {
        gSP1Triangle(g_pGraphicsCommandWriteCursor++,
                     BOTTOM_RIGHT_WIPE_CORNER,
                     BOTTOM_RIGHT_WIPE_RIGHT_EDGE,
                     BOTTOM_RIGHT_WIPE_BOTTOM_EDGE,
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
                     BOTTOM_RIGHT_WIPE_CORNER,
                     BOTTOM_RIGHT_WIPE_RIGHT_EDGE,
                     BOTTOM_RIGHT_WIPE_BOTTOM_EDGE,
                     0);
    } else {
        gSP2Triangles(g_pGraphicsCommandWriteCursor++,
                      BOTTOM_RIGHT_WIPE_RIGHT_EDGE,
                      BOTTOM_RIGHT_WIPE_BOTTOM_LEFT,
                      BOTTOM_RIGHT_WIPE_BOTTOM_EDGE,
                      0,
                      BOTTOM_RIGHT_WIPE_RIGHT_EDGE,
                      BOTTOM_RIGHT_WIPE_TOP_RIGHT,
                      BOTTOM_RIGHT_WIPE_BOTTOM_LEFT,
                      0);
    }
}
