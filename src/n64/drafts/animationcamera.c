#include "n64/drafts/animationcamera.h"

#include "n64/libultra/include/gu.h"

void ApplySceneAnimationCamera(SceneAnimationSlot *slot) {
    Mtx projection;
    Mtx view;
    u16 normalization;
    s32 fogStart;

    if (g_nSceneAnimationWorldCoordinatesEnabled) {
        return;
    }
    if (g_pSceneAnimationBackgroundRenderer) {
        g_pSceneAnimationBackgroundRenderer(slot->color[0], slot->color[1], slot->color[2]);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_2CYCLE);
    }
    g_adSceneAnimationReflectionEye[0] = slot->position[0];
    g_adSceneAnimationReflectionEye[1] = slot->position[1];
    g_adSceneAnimationReflectionEye[2] = slot->position[2];
    g_adSceneAnimationReflectionUp[0] = slot->up[0];
    g_adSceneAnimationReflectionUp[1] = slot->up[1];
    g_adSceneAnimationReflectionUp[2] = slot->up[2];
    g_adSceneAnimationReflectionTarget[0] = slot->position[0] + slot->forward[0];
    g_adSceneAnimationReflectionTarget[1] = slot->position[1] + slot->forward[1];
    g_adSceneAnimationReflectionTarget[2] = slot->position[2] + slot->forward[2];
    g_sSceneAnimationCamera.view.eyePosition[0] = -g_adSceneAnimationReflectionEye[0];
    g_sSceneAnimationCamera.view.eyePosition[1] = -g_adSceneAnimationReflectionEye[2];
    g_sSceneAnimationCamera.view.eyePosition[2] = -g_adSceneAnimationReflectionEye[1];
    g_sSceneAnimationCamera.view.targetPosition[0] = -g_adSceneAnimationReflectionTarget[0];
    g_sSceneAnimationCamera.view.targetPosition[1] = -g_adSceneAnimationReflectionTarget[2];
    g_sSceneAnimationCamera.view.targetPosition[2] = -g_adSceneAnimationReflectionTarget[1];
    g_sSceneAnimationCamera.view.upVector[0] = g_adSceneAnimationReflectionUp[0];
    g_sSceneAnimationCamera.view.upVector[1] = g_adSceneAnimationReflectionUp[2];
    g_sSceneAnimationCamera.view.upVector[2] = g_adSceneAnimationReflectionUp[1];
    g_sSceneAnimationCamera.farClipDistance = ANIMATION_CAMERA_FAR_CLIP;
    g_sSceneAnimationCamera.racer = 0;
    g_pSceneAnimationViewContext = &g_sSceneAnimationCamera.view;
    guPerspective((u32 *)&projection,
                  &normalization,
                  slot->scale * ANIMATION_CAMERA_FIELD_OF_VIEW,
                  ANIMATION_CAMERA_ASPECT,
                  ANIMATION_CAMERA_NEAR,
                  ANIMATION_CAMERA_FAR,
                  ANIMATION_CAMERA_PROJECTION_SCALE);
    guLookAt((u32 *)&view,
             -g_adSceneAnimationReflectionEye[0],
             g_adSceneAnimationReflectionEye[1],
             -g_adSceneAnimationReflectionEye[2],
             -g_adSceneAnimationReflectionTarget[0],
             g_adSceneAnimationReflectionTarget[1],
             -g_adSceneAnimationReflectionTarget[2],
             g_adSceneAnimationReflectionUp[0],
             -g_adSceneAnimationReflectionUp[1],
             g_adSceneAnimationReflectionUp[2]);
    g_pSceneAnimationViewProjection =
        &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][g_nViewportMatrixBank];
    guMtxCatL((u32 *)&view, (u32 *)&projection, (u32 *)g_pSceneAnimationViewProjection);
    guLookAt((u32 *)&view,
             0.0f,
             0.0f,
             0.0f,
             -slot->forward[0],
             -slot->forward[2],
             -slot->forward[1],
             g_adSceneAnimationReflectionUp[0],
             g_adSceneAnimationReflectionUp[2],
             g_adSceneAnimationReflectionUp[1]);
    g_pSceneAnimationOriginProjection =
        &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][g_nViewportMatrixBank];
    guMtxCatL((u32 *)&view, (u32 *)&projection, (u32 *)g_pSceneAnimationOriginProjection);
    g_sSceneAnimationCamera.projectedView[g_nViewportMatrixBank] =
        *g_pSceneAnimationOriginProjection;
    gSPPerspNormalize(g_pGraphicsCommandWriteCursor++, normalization);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              g_pSceneAnimationViewProjection,
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    fogStart = ANIMATION_CAMERA_FOG_BASE - slot->kindParameter.fogDepthAdjustment;
    gSPFogPosition(g_pGraphicsCommandWriteCursor++, fogStart, ANIMATION_CAMERA_FOG_END);
    gDPSetFogColor(g_pGraphicsCommandWriteCursor++,
                   slot->color[0],
                   slot->color[1],
                   slot->color[2],
                   ANIMATION_CAMERA_ALPHA);
    g_sSceneAnimationCamera.fogStart = fogStart;
}
