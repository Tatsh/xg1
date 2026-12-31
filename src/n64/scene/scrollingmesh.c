#include "n64/scene/scrollingmesh.h"

#include "n64/results/postraceresults.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/scene/animationtransform.h"

#define SCROLLING_MESH_TEXTURE_WIDTH 32
#define SCROLLING_MESH_TEXTURE_HEIGHT 32
#define SCROLLING_MESH_TEXTURE_MASK 5
#define SCROLLING_MESH_SECOND_IMAGE_BYTES 512
#define SCROLLING_MESH_SECOND_TMEM 256
#define SCROLLING_MESH_SECOND_TILE (G_TX_RENDERTILE + 1)
#define SCROLLING_MESH_SECOND_T_SHIFT 12
#define SCROLLING_MESH_T_SCROLL_SHIFT 3

void RenderSceneAnimationScrollingTextureMesh(SceneAnimationSlot *slot) {
    u8 *images;

    if (ApplySceneAnimationModelTransform(slot)) {
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                        0,
                        0,
                        slot->color[0],
                        slot->color[1],
                        slot->color[2],
                        slot->kindParameter.alpha);
        images = g_pSceneAnimationScrollingImages;
        if (images) {
            gDPLoadTextureBlock_4b(g_pGraphicsCommandWriteCursor++,
                                   images,
                                   G_IM_FMT_I,
                                   SCROLLING_MESH_TEXTURE_WIDTH,
                                   SCROLLING_MESH_TEXTURE_HEIGHT,
                                   0,
                                   G_TX_WRAP,
                                   G_TX_WRAP,
                                   SCROLLING_MESH_TEXTURE_MASK,
                                   SCROLLING_MESH_TEXTURE_MASK,
                                   G_TX_NOLOD,
                                   G_TX_NOLOD);
            gDPSetTextureImage(g_pGraphicsCommandWriteCursor++,
                               G_IM_FMT_I,
                               G_IM_SIZ_16b,
                               1,
                               images + SCROLLING_MESH_SECOND_IMAGE_BYTES);
            gDPSetTile(g_pGraphicsCommandWriteCursor++,
                       G_IM_FMT_I,
                       G_IM_SIZ_16b,
                       0,
                       SCROLLING_MESH_SECOND_TMEM,
                       G_TX_LOADTILE,
                       0,
                       G_TX_WRAP,
                       SCROLLING_MESH_TEXTURE_MASK,
                       SCROLLING_MESH_SECOND_T_SHIFT,
                       G_TX_WRAP,
                       SCROLLING_MESH_TEXTURE_MASK,
                       G_TX_NOLOD);
            gDPLoadSync(g_pGraphicsCommandWriteCursor++);
            gDPLoadBlock(g_pGraphicsCommandWriteCursor++,
                         G_TX_LOADTILE,
                         0,
                         0,
                         ((SCROLLING_MESH_TEXTURE_WIDTH * SCROLLING_MESH_TEXTURE_HEIGHT + 3) >> 2) -
                             1,
                         CALC_DXT_4b(SCROLLING_MESH_TEXTURE_WIDTH));
            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
            gDPSetTile(g_pGraphicsCommandWriteCursor++,
                       G_IM_FMT_I,
                       G_IM_SIZ_4b,
                       (((SCROLLING_MESH_TEXTURE_WIDTH >> 1) + 7) >> 3),
                       SCROLLING_MESH_SECOND_TMEM,
                       SCROLLING_MESH_SECOND_TILE,
                       0,
                       G_TX_WRAP,
                       SCROLLING_MESH_TEXTURE_MASK,
                       SCROLLING_MESH_SECOND_T_SHIFT,
                       G_TX_WRAP,
                       SCROLLING_MESH_TEXTURE_MASK,
                       G_TX_NOLOD);
            gDPSetTileSize(g_pGraphicsCommandWriteCursor++,
                           SCROLLING_MESH_SECOND_TILE,
                           0,
                           0,
                           (SCROLLING_MESH_TEXTURE_WIDTH - 1) << G_TEXTURE_IMAGE_FRAC,
                           (SCROLLING_MESH_TEXTURE_HEIGHT - 1) << G_TEXTURE_IMAGE_FRAC);
            gDPSetTileSize(g_pGraphicsCommandWriteCursor++,
                           SCROLLING_MESH_SECOND_TILE,
                           g_nMenuWorkerFrameCounter,
                           (u32)g_nMenuWorkerFrameCounter << SCROLLING_MESH_T_SCROLL_SHIFT,
                           0,
                           0);
        }
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adSceneAnimationScrollingMeshDisplayList);
    }
}
