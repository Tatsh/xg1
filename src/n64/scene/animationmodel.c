#include "n64/scene/animationmodel.h"

void RenderSceneAnimationResourceModel(SceneAnimationSlot *slot) {
    f32 rotation[4][4];
    f32 rotatedUp[3];
    Mtx reflectionMatrix;
    s32 index;
    u32 setGeometry = 0;
    u32 clearGeometry = 0;
    SceneAnimationModelResource *resource;
    LookAt *reflection;
    CameraFacingSceneBillboard *billboard;

    index = slot->kind - SCENE_MODEL_FIRST_KIND;
    if (index < 0 || (u32)index >= SCENE_MODEL_RESOURCE_COUNT) {
        return;
    }
    resource = &g_adSceneAnimationModelResources[index];
    if (!resource->displayList) {
        return;
    }
    if (slot->kind == SCENE_MODEL_SPINNING_UP_KIND) {
        guRotateF(rotation,
                  (s32)((u32)g_nSimulationTick << SCENE_MODEL_SPIN_ANGLE_SHIFT) %
                      SCENE_MODEL_FULL_TURN,
                  slot->forward[0],
                  slot->forward[1],
                  slot->forward[2]);
        guMtxXFMF(rotation,
                  slot->up[0],
                  slot->up[1],
                  slot->up[2],
                  &rotatedUp[0],
                  &rotatedUp[1],
                  &rotatedUp[2]);
        {
            f32 x = rotatedUp[0];
            f32 y = rotatedUp[1];
            f32 z = rotatedUp[2];

            slot->up[0] = x;
            slot->up[1] = y;
            slot->up[2] = z;
        }
    }
    if (!ApplySceneAnimationModelTransform(slot)) {
        return;
    }
    if (slot->kind == SCENE_MODEL_TEXTURE_WIPE_KIND) {
        if (g_nSceneAnimationRenderFrame < 0) {
            index = 0;
        } else if (g_nSceneAnimationRenderFrame < SCENE_MODEL_WIPE_FIRST_FRAME) {
            index = SCENE_MODEL_WIPE_FRACTION_ONE;
        } else if (g_nSceneAnimationRenderFrame < SCENE_MODEL_WIPE_LAST_FRAME) {
            index = SCENE_MODEL_WIPE_FRACTION_ONE -
                    ((g_nSceneAnimationRenderFrame - SCENE_MODEL_WIPE_FIRST_FRAME)
                     << SCENE_MODEL_WIPE_FRACTION_SHIFT) /
                        (SCENE_MODEL_WIPE_LAST_FRAME - SCENE_MODEL_WIPE_FIRST_FRAME);
        } else {
            index = 0;
        }
        index = SCENE_MODEL_MAX(SCENE_MODEL_MIN(index, SCENE_MODEL_WIPE_COLUMN_MAXIMUM), 0);
        gSPSegment(g_pGraphicsCommandWriteCursor++,
                   SCENE_MODEL_WIPE_SEGMENT,
                   g_pAlternateDisplayListCursor);
        gDPPipeSync(g_pAlternateDisplayListCursor++);
        gDPSetTextureLUT(g_pAlternateDisplayListCursor++, G_TT_NONE);
        gDPSetRenderMode(g_pAlternateDisplayListCursor++, SCENE_MODEL_WIPE_RENDER_MODE, 0);
        gDPSetCombineMode(
            g_pAlternateDisplayListCursor++, SCENE_MODEL_CC_WIPE, SCENE_MODEL_CC_PASS);
        gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                        0,
                        0,
                        SCENE_MODEL_COLOR_MAXIMUM,
                        0,
                        0,
                        SCENE_MODEL_COLOR_MAXIMUM);
        gDPSetTileSize(g_pAlternateDisplayListCursor++,
                       G_TX_RENDERTILE,
                       index << G_TEXTURE_IMAGE_FRAC,
                       SCENE_MODEL_WIPE_FIRST_ROW << G_TEXTURE_IMAGE_FRAC,
                       (SCENE_MODEL_WIPE_TEXTURE_WIDTH - 1) << G_TEXTURE_IMAGE_FRAC,
                       (SCENE_MODEL_WIPE_TEXTURE_HEIGHT - 1) << G_TEXTURE_IMAGE_FRAC);
        gSPEndDisplayList(g_pAlternateDisplayListCursor++);
        gSPSegment(g_pGraphicsCommandWriteCursor++,
                   SCENE_MODEL_RESTORE_SEGMENT,
                   g_pAlternateDisplayListCursor);
        gDPPipeSync(g_pAlternateDisplayListCursor++);
        gDPSetTextureLUT(g_pAlternateDisplayListCursor++, G_TT_RGBA16);
        gDPSetRenderMode(g_pAlternateDisplayListCursor++, SCENE_MODEL_RENDER_MODE(G_BL_1MA), 0);
        gSPEndDisplayList(g_pAlternateDisplayListCursor++);
    }
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    if (resource->flags & SCENE_MODEL_LIGHTING) {
        setGeometry |= G_LIGHTING;
    } else {
        clearGeometry |= G_LIGHTING;
    }
    gSPSetGeometryMode(g_pGraphicsCommandWriteCursor++, setGeometry);
    gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++, clearGeometry);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, SCENE_MODEL_RENDER_MODE(G_BL_1MA), 0);
    gDPSetCombineMode(
        g_pGraphicsCommandWriteCursor++, SCENE_MODEL_CC_LIT_TEXTURE, SCENE_MODEL_CC_PASS);
    if (slot->kind == SCENE_MODEL_REFLECTION_KIND) {
        reflection = &g_adViewportReflections[g_nViewportReflectionCount++][g_nViewportMatrixBank];
        if (slot->position[0] == g_flSceneAnimationReflectionEyeX &&
            slot->position[1] == g_flSceneAnimationReflectionEyeY &&
            slot->position[2] == g_flSceneAnimationReflectionEyeZ) {
            guLookAtReflect(&reflectionMatrix,
                            reflection,
                            g_flSceneAnimationReflectionEyeX - g_flSceneAnimationReflectionTargetX,
                            g_flSceneAnimationReflectionEyeY - g_flSceneAnimationReflectionTargetY,
                            g_flSceneAnimationReflectionEyeZ - g_flSceneAnimationReflectionTargetZ,
                            slot->position[0],
                            slot->position[1],
                            slot->position[2],
                            g_flSceneAnimationReflectionUpX,
                            g_flSceneAnimationReflectionUpY,
                            g_flSceneAnimationReflectionUpZ);
        } else {
            guLookAtReflect(&reflectionMatrix,
                            reflection,
                            g_flSceneAnimationReflectionEyeX,
                            g_flSceneAnimationReflectionEyeY,
                            g_flSceneAnimationReflectionEyeZ,
                            slot->position[0],
                            slot->position[1],
                            slot->position[2],
                            g_flSceneAnimationReflectionUpX,
                            g_flSceneAnimationReflectionUpY,
                            g_flSceneAnimationReflectionUpZ);
        }
        gSPLookAt(g_pGraphicsCommandWriteCursor++, reflection);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, SCENE_MODEL_RENDER_MODE(G_BL_A_MEM), 0);
    }
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, resource->displayList);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    if ((slot->kind == SCENE_MODEL_FORWARD_ATTACHMENT_KIND ||
         slot->kind == SCENE_MODEL_UP_ATTACHMENT_KIND) &&
        slot->boundObject && g_nSceneAnimationWorldCoordinatesEnabled) {
        billboard = slot->boundObject;
        if (slot->kind == SCENE_MODEL_FORWARD_ATTACHMENT_KIND) {
            ((CameraFacingSceneBillboard *)slot->boundObject)->position[0] =
                slot->position[0] - g_flSceneAnimationCameraOffsetX +
                g_pSceneAnimationViewContext->eyePosition[0] +
                slot->forward[0] * (slot->scale * SCENE_MODEL_FORWARD_ATTACHMENT_DISTANCE);
            ((CameraFacingSceneBillboard *)slot->boundObject)->position[1] =
                -slot->position[2] - g_flSceneAnimationCameraOffsetY +
                g_pSceneAnimationViewContext->eyePosition[1] -
                slot->forward[2] * (slot->scale * SCENE_MODEL_FORWARD_ATTACHMENT_DISTANCE);
            ((CameraFacingSceneBillboard *)slot->boundObject)->position[2] =
                slot->position[1] - g_flSceneAnimationCameraOffsetZ +
                g_pSceneAnimationViewContext->eyePosition[2] +
                slot->forward[1] * (slot->scale * SCENE_MODEL_FORWARD_ATTACHMENT_DISTANCE);
            billboard->color[0] = 0;
            billboard->color[1] = 0;
            billboard->color[2] = 0;
            billboard->scale[0] = slot->scale * SCENE_MODEL_FORWARD_ATTACHMENT_SCALE;
            billboard->scale[1] = slot->scale * SCENE_MODEL_FORWARD_ATTACHMENT_SCALE;
        } else {
            ((CameraFacingSceneBillboard *)slot->boundObject)->position[0] =
                slot->position[0] - g_flSceneAnimationCameraOffsetX +
                g_pSceneAnimationViewContext->eyePosition[0] +
                slot->up[0] * (slot->scale * SCENE_MODEL_UP_ATTACHMENT_DISTANCE);
            ((CameraFacingSceneBillboard *)slot->boundObject)->position[1] =
                -slot->position[2] - g_flSceneAnimationCameraOffsetY +
                g_pSceneAnimationViewContext->eyePosition[1] -
                slot->up[2] * (slot->scale * SCENE_MODEL_UP_ATTACHMENT_DISTANCE);
            ((CameraFacingSceneBillboard *)slot->boundObject)->position[2] =
                slot->position[1] - g_flSceneAnimationCameraOffsetZ +
                g_pSceneAnimationViewContext->eyePosition[2] +
                slot->up[1] * (slot->scale * SCENE_MODEL_UP_ATTACHMENT_DISTANCE);
            billboard->color[0] = SCENE_MODEL_COLOR_MAXIMUM;
            billboard->color[1] = SCENE_MODEL_COLOR_MAXIMUM;
            billboard->color[2] = SCENE_MODEL_COLOR_MAXIMUM;
            billboard->scale[0] = slot->scale * SCENE_MODEL_UP_ATTACHMENT_SCALE;
            billboard->scale[1] = slot->scale * SCENE_MODEL_UP_ATTACHMENT_SCALE;
        }
        billboard = slot->boundObject;
        billboard->scene.render(
            g_pSceneAnimationViewContext, &billboard->scene, g_nViewportMatrixBank);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++,
                       ((CameraFacingSceneBillboard *)slot->boundObject)->displayListStart);
    } else if (slot->kind == SCENE_MODEL_SCROLLING_PAIR_KIND) {
        gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                        0,
                        0,
                        slot->color[0],
                        slot->color[1],
                        slot->color[2],
                        slot->kindParameter.alpha);
        RenderSceneAnimationScrollingQuadPair();
    }
}
