#include "n64/frontend/menuquad.h"
#include "n64/runtime/graphicsmemory.h"

void QueueMenuTexturedQuadXZ(Gfx **displayList,
                             s32 x,
                             s32 z,
                             s32 width,
                             s32 length,
                             s32 y,
                             s16 textureWidth,
                             s32 textureLength,
                             u32 startLeft,
                             u32 startRight,
                             u32 endRight,
                             u32 endLeft) {
    Vtx *vertices;
    s16 left = x;
    s16 start = z;
    u16 vertexY = y;
    s32 right;
    s32 end;

    if (g_pMenuQuadBatchVertices == 0) {
        g_dwMenuQuadBatchVertexCount = 0;
        g_pMenuQuadBatchVertices =
            &g_pMenuGraphicsFrame->vertices[g_pMenuGraphicsFrame->vertexCount];
    }
    right = x + width;
    vertices = &g_pMenuQuadBatchVertices[g_dwMenuQuadBatchVertexCount];
    vertices[0].v.ob[0] = left;
    vertices[0].v.ob[1] = vertexY;
    vertices[0].v.ob[2] = start;
    vertices[0].v.flag = 0;
    vertices[0].v.tc[0] = 0;
    vertices[0].v.tc[1] = 0;
    vertices[0].v.cn[0] = startLeft;
    vertices[0].v.cn[1] = startLeft >> 8;
    vertices[0].v.cn[2] = startLeft >> 16;
    vertices[0].v.cn[3] = startLeft >> 24;
    vertices = &g_pMenuQuadBatchVertices[g_dwMenuQuadBatchVertexCount];
    vertices[1].v.ob[0] = right;
    vertices[1].v.ob[1] = vertexY;
    vertices[1].v.ob[2] = start;
    vertices[1].v.flag = 0;
    vertices[1].v.tc[0] = (u32)textureWidth << MENU_QUAD_TEXTURE_FRACTION_BITS;
    vertices[1].v.tc[1] = 0;
    vertices[1].v.cn[0] = startRight;
    vertices[1].v.cn[1] = startRight >> 8;
    vertices[1].v.cn[2] = startRight >> 16;
    vertices[1].v.cn[3] = startRight >> 24;
    vertices = &g_pMenuQuadBatchVertices[g_dwMenuQuadBatchVertexCount];
    end = z + length;
    vertices[2].v.ob[0] = right;
    vertices[2].v.ob[1] = vertexY;
    vertices[2].v.ob[2] = end;
    vertices[2].v.flag = 0;
    vertices[2].v.tc[0] = (u32)textureWidth << MENU_QUAD_TEXTURE_FRACTION_BITS;
    vertices[2].v.tc[1] = (u32)textureLength << MENU_QUAD_TEXTURE_FRACTION_BITS;
    vertices[2].v.cn[0] = endRight;
    vertices[2].v.cn[1] = endRight >> 8;
    vertices[2].v.cn[2] = endRight >> 16;
    vertices[2].v.cn[3] = endRight >> 24;
    vertices = &g_pMenuQuadBatchVertices[g_dwMenuQuadBatchVertexCount];
    vertices[3].v.ob[0] = left;
    vertices[3].v.ob[1] = vertexY;
    vertices[3].v.ob[2] = end;
    vertices[3].v.flag = 0;
    vertices[3].v.tc[0] = 0;
    vertices[3].v.tc[1] = (u32)textureLength << MENU_QUAD_TEXTURE_FRACTION_BITS;
    vertices[3].v.cn[0] = endLeft;
    vertices[3].v.cn[1] = endLeft >> 8;
    vertices[3].v.cn[2] = endLeft >> 16;
    vertices[3].v.cn[3] = endLeft >> 24;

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
