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
    g_flSceneAnimationReflectionEyeX = slot->position[0];
    g_flSceneAnimationReflectionEyeY = slot->position[1];
    g_flSceneAnimationReflectionEyeZ = slot->position[2];
    g_flSceneAnimationReflectionUpX = slot->up[0];
    g_flSceneAnimationReflectionUpY = slot->up[1];
    g_flSceneAnimationReflectionUpZ = slot->up[2];
    g_flSceneAnimationReflectionTargetX = slot->position[0] + slot->forward[0];
    g_flSceneAnimationReflectionTargetY = slot->position[1] + slot->forward[1];
    g_flSceneAnimationReflectionTargetZ = slot->position[2] + slot->forward[2];
    g_sSceneAnimationCamera.view.eyePosition[0] = -g_flSceneAnimationReflectionEyeX;
    g_sSceneAnimationCamera.view.eyePosition[1] = -g_flSceneAnimationReflectionEyeZ;
    g_sSceneAnimationCamera.view.eyePosition[2] = -g_flSceneAnimationReflectionEyeY;
    g_sSceneAnimationCamera.view.targetPosition[0] = -g_flSceneAnimationReflectionTargetX;
    g_sSceneAnimationCamera.view.targetPosition[1] = -g_flSceneAnimationReflectionTargetZ;
    g_sSceneAnimationCamera.view.targetPosition[2] = -g_flSceneAnimationReflectionTargetY;
    g_sSceneAnimationCamera.view.upVector[0] = g_flSceneAnimationReflectionUpX;
    g_sSceneAnimationCamera.view.upVector[1] = g_flSceneAnimationReflectionUpZ;
    g_sSceneAnimationCamera.view.upVector[2] = g_flSceneAnimationReflectionUpY;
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
             -g_flSceneAnimationReflectionEyeX,
             g_flSceneAnimationReflectionEyeY,
             -g_flSceneAnimationReflectionEyeZ,
             -g_flSceneAnimationReflectionTargetX,
             g_flSceneAnimationReflectionTargetY,
             -g_flSceneAnimationReflectionTargetZ,
             g_flSceneAnimationReflectionUpX,
             -g_flSceneAnimationReflectionUpY,
             g_flSceneAnimationReflectionUpZ);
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
             g_flSceneAnimationReflectionUpX,
             g_flSceneAnimationReflectionUpZ,
             g_flSceneAnimationReflectionUpY);
    g_pSceneAnimationOriginProjection =
        &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][g_nViewportMatrixBank];
    guMtxCatL((u32 *)&view, (u32 *)&projection, (u32 *)g_pSceneAnimationOriginProjection);
    ((RaceViewportCameraCandidate *)g_pSceneAnimationViewContext)
        ->projectedView[g_nViewportMatrixBank] = *g_pSceneAnimationOriginProjection;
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
