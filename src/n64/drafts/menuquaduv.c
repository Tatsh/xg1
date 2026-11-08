#include "graphicsmemory.h"
#include "menuquad.h"

void QueueMenuTexturedQuadWithUv(Gfx **displayList,
                                 s32 x,
                                 s32 y,
                                 s32 width,
                                 s32 height,
                                 u16 depth,
                                 s32 textureLeft,
                                 s32 textureTop,
                                 s32 textureRight,
                                 s32 textureBottom,
                                 u32 topLeft,
                                 u32 topRight,
                                 u32 bottomRight,
                                 u32 bottomLeft,
                                 s32 rotateVertices) {
    Vtx *vertices;

    if (g_pMenuQuadBatchVertices == 0) {
        g_dwMenuQuadBatchVertexCount = 0;
        g_pMenuQuadBatchVertices =
            &g_pMenuGraphicsFrame->vertices[g_pMenuGraphicsFrame->vertexCount];
    }

    if (rotateVertices) {
        vertices = &g_pMenuQuadBatchVertices[g_dwMenuQuadBatchVertexCount];
        vertices[3].v.ob[0] = x;
        vertices[3].v.ob[1] = y;
        vertices[3].v.ob[2] = depth;
        vertices[3].v.flag = 0;
        vertices[3].v.tc[0] = textureLeft;
        vertices[3].v.tc[1] = textureTop;
        vertices[3].v.cn[0] = topLeft;
        vertices[3].v.cn[1] = topLeft >> 8;
        vertices[3].v.cn[2] = topLeft >> 16;
        vertices[3].v.cn[3] = topLeft >> 24;
        vertices = &g_pMenuQuadBatchVertices[g_dwMenuQuadBatchVertexCount];
        vertices[0].v.ob[0] = x + width;
        vertices[0].v.ob[1] = y;
        vertices[0].v.ob[2] = depth;
        vertices[0].v.flag = 0;
        vertices[0].v.tc[0] = textureRight;
        vertices[0].v.tc[1] = textureTop;
        vertices[0].v.cn[0] = topRight;
        vertices[0].v.cn[1] = topRight >> 8;
        vertices[0].v.cn[2] = topRight >> 16;
        vertices[0].v.cn[3] = topRight >> 24;
        vertices = &g_pMenuQuadBatchVertices[g_dwMenuQuadBatchVertexCount];
        vertices[1].v.ob[0] = x + width;
        vertices[1].v.ob[1] = y + height;
        vertices[1].v.ob[2] = depth;
        vertices[1].v.flag = 0;
        vertices[1].v.tc[0] = textureRight;
        vertices[1].v.tc[1] = textureBottom;
        vertices[1].v.cn[0] = bottomRight;
        vertices[1].v.cn[1] = bottomRight >> 8;
        vertices[1].v.cn[2] = bottomRight >> 16;
        vertices[1].v.cn[3] = bottomRight >> 24;
        vertices = &g_pMenuQuadBatchVertices[g_dwMenuQuadBatchVertexCount];
        vertices[2].v.ob[0] = x;
        vertices[2].v.ob[1] = y + height;
        vertices[2].v.ob[2] = depth;
        vertices[2].v.flag = 0;
        vertices[2].v.tc[0] = textureLeft;
        vertices[2].v.tc[1] = textureBottom;
        vertices[2].v.cn[0] = bottomLeft;
        vertices[2].v.cn[1] = bottomLeft >> 8;
        vertices[2].v.cn[2] = bottomLeft >> 16;
        vertices[2].v.cn[3] = bottomLeft >> 24;
    } else {
        vertices = &g_pMenuQuadBatchVertices[g_dwMenuQuadBatchVertexCount];
        vertices[0].v.ob[0] = x;
        vertices[0].v.ob[1] = y;
        vertices[0].v.ob[2] = depth;
        vertices[0].v.flag = 0;
        vertices[0].v.tc[0] = textureLeft;
        vertices[0].v.tc[1] = textureTop;
        vertices[0].v.cn[0] = topLeft;
        vertices[0].v.cn[1] = topLeft >> 8;
        vertices[0].v.cn[2] = topLeft >> 16;
        vertices[0].v.cn[3] = topLeft >> 24;
        vertices = &g_pMenuQuadBatchVertices[g_dwMenuQuadBatchVertexCount];
        vertices[1].v.ob[0] = x + width;
        vertices[1].v.ob[1] = y;
        vertices[1].v.ob[2] = depth;
        vertices[1].v.flag = 0;
        vertices[1].v.tc[0] = textureRight;
        vertices[1].v.tc[1] = textureTop;
        vertices[1].v.cn[0] = topRight;
        vertices[1].v.cn[1] = topRight >> 8;
        vertices[1].v.cn[2] = topRight >> 16;
        vertices[1].v.cn[3] = topRight >> 24;
        vertices = &g_pMenuQuadBatchVertices[g_dwMenuQuadBatchVertexCount];
        vertices[2].v.ob[0] = x + width;
        vertices[2].v.ob[1] = y + height;
        vertices[2].v.ob[2] = depth;
        vertices[2].v.flag = 0;
        vertices[2].v.tc[0] = textureRight;
        vertices[2].v.tc[1] = textureBottom;
        vertices[2].v.cn[0] = bottomRight;
        vertices[2].v.cn[1] = bottomRight >> 8;
        vertices[2].v.cn[2] = bottomRight >> 16;
        vertices[2].v.cn[3] = bottomRight >> 24;
        vertices = &g_pMenuQuadBatchVertices[g_dwMenuQuadBatchVertexCount];
        vertices[3].v.ob[0] = x;
        vertices[3].v.ob[1] = y + height;
        vertices[3].v.ob[2] = depth;
        vertices[3].v.flag = 0;
        vertices[3].v.tc[0] = textureLeft;
        vertices[3].v.tc[1] = textureBottom;
        vertices[3].v.cn[0] = bottomLeft;
        vertices[3].v.cn[1] = bottomLeft >> 8;
        vertices[3].v.cn[2] = bottomLeft >> 16;
        vertices[3].v.cn[3] = bottomLeft >> 24;
    }

    g_pMenuQuadBatchEntries[g_dwMenuQuadBatchQuadCount].vertices[0] =
        g_dwMenuQuadBatchVertexCount + 3;
    g_pMenuQuadBatchEntries[g_dwMenuQuadBatchQuadCount].vertices[1] =
        g_dwMenuQuadBatchVertexCount + 2;
    g_pMenuQuadBatchEntries[g_dwMenuQuadBatchQuadCount].vertices[2] =
        g_dwMenuQuadBatchVertexCount + 1;
    g_pMenuQuadBatchEntries[g_dwMenuQuadBatchQuadCount].vertices[3] = g_dwMenuQuadBatchVertexCount;
    g_dwMenuQuadBatchQuadCount++;
    g_dwMenuQuadBatchVertexCount += MENU_QUAD_VERTICES_PER_QUAD;
    g_pMenuGraphicsFrame->vertexCount += MENU_QUAD_VERTICES_PER_QUAD;
    if (g_dwMenuQuadBatchQuadCount >= MENU_QUAD_BATCH_CAPACITY ||
        g_dwMenuQuadBatchVertexCount >= MENU_QUAD_VERTEX_FLUSH_THRESHOLD) {
        FlushMenuQuadBatch(displayList);
    }
}
