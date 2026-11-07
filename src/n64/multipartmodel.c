#include "n64/multipartmodel.h"

void RenderSceneAnimationMultipartModel(SceneAnimationSlot *slot) {
    Mtx reflectionMatrix;
    Mtx *center, *first, *second;
    LookAt *reflection;
    RacerPhysicsModelCandidate *model;
    f64 scale, x, y, z;
    s32 visible;

    center = &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][g_nViewportMatrixBank];
    first = &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][g_nViewportMatrixBank];
    second = &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][g_nViewportMatrixBank];
    reflection = &g_adViewportReflections[g_nViewportReflectionCount++][g_nViewportMatrixBank];
    if (slot->kind == MULTIPART_MODEL_SELECTED_KIND) {
        if (g_nSceneAnimationSelectedModel >= MULTIPART_MODEL_COUNT) {
            g_pDeferredSceneAnimationModel = slot;
            return;
        }
        model = g_apSceneAnimationRacerModels[g_nSceneAnimationSelectedModel];
    } else {
        model = g_apSceneAnimationRacerModels[slot->kind - MULTIPART_MODEL_FIRST_FIXED_KIND];
    }
    scale = slot->scale;
    if (scale != 0 && slot->kind != MULTIPART_MODEL_SELECTED_KIND) {
        x = slot->position[0];
        y = slot->position[1];
        z = slot->position[2];
        slot->position[0] += (f32)((s16)GenerateBoundedGameRandom(MULTIPART_MODEL_RANDOM_BOUND) -
                                   MULTIPART_MODEL_RANDOM_CENTER) *
                             (MULTIPART_MODEL_TEMPORARY_SCALE - slot->scale);
        slot->position[1] += (f32)((s16)GenerateBoundedGameRandom(MULTIPART_MODEL_RANDOM_BOUND) -
                                   MULTIPART_MODEL_RANDOM_CENTER) *
                             (MULTIPART_MODEL_TEMPORARY_SCALE - slot->scale);
        slot->position[2] += (f32)((s16)GenerateBoundedGameRandom(MULTIPART_MODEL_RANDOM_BOUND) -
                                   MULTIPART_MODEL_RANDOM_CENTER) *
                             (MULTIPART_MODEL_TEMPORARY_SCALE - slot->scale);
        slot->scale = MULTIPART_MODEL_TEMPORARY_SCALE;
        visible = ApplySceneAnimationModelTransform(slot);
        slot->position[0] = x;
        slot->position[1] = y;
        slot->position[2] = z;
        slot->scale = scale;
    } else {
        visible = ApplySceneAnimationModelTransform(slot);
    }
    if (!visible) {
        return;
    }
    if (slot->position[0] == g_adSceneAnimationReflectionEye[0] &&
        slot->position[1] == g_adSceneAnimationReflectionEye[1] &&
        slot->position[2] == g_adSceneAnimationReflectionEye[2]) {
        guLookAtReflect(&reflectionMatrix,
                        reflection,
                        g_adSceneAnimationReflectionEye[0] - g_adSceneAnimationReflectionTarget[0],
                        g_adSceneAnimationReflectionEye[1] - g_adSceneAnimationReflectionTarget[1],
                        g_adSceneAnimationReflectionEye[2] - g_adSceneAnimationReflectionTarget[2],
                        slot->position[0],
                        slot->position[1],
                        slot->position[2],
                        g_adSceneAnimationReflectionUp[0],
                        g_adSceneAnimationReflectionUp[1],
                        g_adSceneAnimationReflectionUp[2]);
    } else {
        guLookAtReflect(&reflectionMatrix,
                        reflection,
                        g_adSceneAnimationReflectionEye[0],
                        g_adSceneAnimationReflectionEye[1],
                        g_adSceneAnimationReflectionEye[2],
                        slot->position[0],
                        slot->position[1],
                        slot->position[2],
                        g_adSceneAnimationReflectionUp[0],
                        g_adSceneAnimationReflectionUp[1],
                        g_adSceneAnimationReflectionUp[2]);
    }
    gSPLookAt(g_pGraphicsCommandWriteCursor++, reflection);
    gSPSegment(g_pGraphicsCommandWriteCursor++,
               MULTIPART_MODEL_FIRST_SEGMENT,
               g_pAlternateDisplayListCursor);
    gSPSegment(g_pGraphicsCommandWriteCursor++,
               MULTIPART_MODEL_SECOND_SEGMENT,
               g_pAlternateDisplayListCursor);
    gSPSegment(g_pGraphicsCommandWriteCursor++,
               MULTIPART_MODEL_THIRD_SEGMENT,
               g_pAlternateDisplayListCursor);
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, SCENE_MODEL_RENDER_MODE(G_BL_1MA), 0);
    gDPSetCombineMode(
        g_pGraphicsCommandWriteCursor++, SCENE_MODEL_CC_LIT_TEXTURE, SCENE_MODEL_CC_PASS);
    guTranslate(
        center,
        -(model->chassisOrigins[0][0] + model->chassisOrigins[1][0]) * MULTIPART_MODEL_ORIGIN_HALF,
        -(model->chassisOrigins[0][1] + model->chassisOrigins[1][1]) * MULTIPART_MODEL_ORIGIN_HALF,
        -(model->chassisOrigins[0][2] + model->chassisOrigins[1][2]) * MULTIPART_MODEL_ORIGIN_HALF);
    guTranslate(first,
                model->chassisOrigins[0][0],
                model->chassisOrigins[0][1],
                model->chassisOrigins[0][2]);
    guTranslate(second,
                model->chassisOrigins[1][0],
                model->chassisOrigins[1][1],
                model->chassisOrigins[1][2]);
    gSPMatrix(g_pGraphicsCommandWriteCursor++, center, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_NOPUSH);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, model->secondaryChassisDisplayList);
    gSPMatrix(g_pGraphicsCommandWriteCursor++, first, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, model->frontChassisDisplayList);
    gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
    gSPMatrix(g_pGraphicsCommandWriteCursor++, second, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, model->rearHighDetailDisplayList);
    gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
}
