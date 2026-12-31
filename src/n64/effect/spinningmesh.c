#include "n64/effect/spinningmesh.h"

#include "n64/graphics/raceviewportcamera.h"
#include "n64/libultra/include/gu.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/scene/scene.h"

#define SPINNING_MESH_ROLL_RATE 0.5
#define SPINNING_MESH_PITCH_RATE 0.9
#define SPINNING_MESH_YAW_RATE 1.5
#define SPINNING_MESH_RENDER_MODE                                                                  \
    (AA_EN | Z_CMP | Z_UPD | IM_RD | CVG_X_ALPHA | ALPHA_CVG_SEL |                                 \
     GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_A_IN) |                                  \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_IN))

void RenderSceneAnimationSpinningMesh(SceneAnimationSlot *slot) {
    Mtx *matrix = &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][g_nViewportMatrixBank];

    if (ApplySceneAnimationModelTransform(slot)) {
        guRotateRPY((u32 *)matrix,
                    (f32)((f64)(f32)g_nSimulationTick * SPINNING_MESH_ROLL_RATE / slot->scale),
                    (f32)((f64)(f32)g_nSimulationTick * SPINNING_MESH_PITCH_RATE / slot->scale),
                    (f32)((f64)(f32)g_nSimulationTick * SPINNING_MESH_YAW_RATE / slot->scale));
        gSPMatrix(
            g_pGraphicsCommandWriteCursor++, matrix, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_NOPUSH);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gSPSetGeometryMode(g_pGraphicsCommandWriteCursor++, G_LIGHTING);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, SPINNING_MESH_RENDER_MODE, 0);
        gDPSetCombineLERP(g_pGraphicsCommandWriteCursor++,
                          TEXEL0,
                          0,
                          SHADE,
                          0,
                          0,
                          0,
                          0,
                          TEXEL0,
                          0,
                          0,
                          0,
                          COMBINED,
                          0,
                          0,
                          0,
                          COMBINED);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adViewportRotatingModel);
    }
}
