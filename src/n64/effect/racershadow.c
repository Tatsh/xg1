#include "n64/effect/racershadow.h"

void RenderRacerProjectedShadow(RaceViewportCameraCandidate *camera,
                                SceneObject *sceneObject,
                                s32 bufferIndex) {
    RacerProjectedShadow *object = (RacerProjectedShadow *)sceneObject;
    f32 world[4][4];
    RacerShadowVector separation;
    RacerShadowVector probeEnd;
    RacerShadowVector gravity;
    RacerShadowVector lateral;
    RacerPhysicsStateCandidate *racer;
    f32 distance;
    f32 cosine;
    f32 length;
    f32 limit;
    s32 stableContact;
    s32 culled;

    racer = object->racer;
    stableContact = 1;
    object->displayListStart = g_pAlternateDisplayListCursor;
    if (!object->enabled) {
        gSPEndDisplayList(g_pAlternateDisplayListCursor++);
        return;
    }
    if (object->cachedRenderFrame != g_dwRaceHudRenderFrameCounter) {
        object->cachedRenderFrame = g_dwRaceHudRenderFrameCounter;
        gravity.values[0] = racer->gravity.acceleration[0];
        gravity.values[1] = racer->gravity.acceleration[1];
        gravity.values[2] = racer->gravity.acceleration[2];
        NormalizeVectorComponentsUnchecked(
            &gravity.values[0], &gravity.values[1], &gravity.values[2]);
        if (racer->frontTrackContact.surfaceCorrection[0] == 0.0 &&
            racer->frontTrackContact.surfaceCorrection[1] == 0.0 &&
            racer->frontTrackContact.surfaceCorrection[2] == 0.0 &&
            racer->rearTrackContact.surfaceCorrection[0] == 0.0 &&
            racer->rearTrackContact.surfaceCorrection[1] == 0.0 &&
            racer->rearTrackContact.surfaceCorrection[2] == 0.0) {
            stableContact = 0;
        } else if (racer->frontTrackContact.kind > 0 || racer->rearTrackContact.kind > 0 ||
                   racer->frontContactFrames != RACER_SHADOW_STABLE_CONTACT_FRAMES ||
                   racer->rearContactFrames != racer->frontContactFrames) {
            stableContact = 0;
        }
        if (!stableContact) {
            separation.values[0] = racer->position[0];
            separation.values[1] = racer->position[1];
            separation.values[2] = racer->position[2];
            object->position.values[0] =
                gravity.values[0] * RACER_SHADOW_PROBE_DISTANCE + separation.values[0];
            object->position.values[1] =
                gravity.values[1] * RACER_SHADOW_PROBE_DISTANCE + separation.values[1];
            object->position.values[2] =
                gravity.values[2] * RACER_SHADOW_PROBE_DISTANCE + separation.values[2];
            /* The original saves the probe endpoint before collision resolution overwrites it. */
            probeEnd = object->position;
            ResolveCurrentTrackSegmentCollision(
                separation.values, object->position.values, object->normal.values);
            separation.values[0] -= object->position.values[0];
            separation.values[1] -= object->position.values[1];
            separation.values[2] -= object->position.values[2];
            distance = __builtin_sqrtf(separation.values[0] * separation.values[0] +
                                       separation.values[1] * separation.values[1] +
                                       separation.values[2] * separation.values[2]) *
                       RACER_SHADOW_DISTANCE_FADE;
            if (distance > RACER_SHADOW_MAXIMUM_OPACITY) {
                distance = RACER_SHADOW_MAXIMUM_OPACITY;
            }
            object->color[3] = (u32)(RACER_SHADOW_MAXIMUM_OPACITY - distance);
        } else {
            object->normal.values[0] = racer->frontTrackContact.surfaceCorrection[0];
            object->normal.values[1] = racer->frontTrackContact.surfaceCorrection[1];
            object->normal.values[2] = racer->frontTrackContact.surfaceCorrection[2];
            distance =
                (racer->pModelRoot->movementProbeRadius + racer->pModelRoot->rearRenderHeight) *
                    RACER_SHADOW_CONTACT_HEIGHT_SCALE -
                RACER_SHADOW_SURFACE_OFFSET;
            object->position.values[0] = racer->position[0] + gravity.values[0] * distance;
            object->position.values[1] = racer->position[1] + gravity.values[1] * distance;
            object->position.values[2] = racer->position[2] + gravity.values[2] * distance;
            object->color[3] = RACER_SHADOW_CONTACT_OPACITY;
        }
        if (object->normal.values[0] != 0.0 || object->normal.values[1] != 0.0 ||
            object->normal.values[2] != 0.0) {
            NormalizeVectorComponentsUnchecked(
                &object->normal.values[0], &object->normal.values[1], &object->normal.values[2]);
            CrossProductWithXAxisFallback(
                racer->weaponAimDirection, object->normal.values, lateral.values);
            CrossProductWithXAxisFallback(
                object->normal.values, lateral.values, object->forwardDirection.values);
        } else {
            object->normal.values[0] = -racer->gravity.acceleration[0];
            object->normal.values[1] = -racer->gravity.acceleration[1];
            object->normal.values[2] = -racer->gravity.acceleration[2];
            object->forwardDirection = *(RacerShadowVector *)racer->weaponAimDirection;
        }
        if (racer->transparency) {
            object->color[3] = object->color[3] *
                               (RACER_SHADOW_TRANSPARENCY_MAXIMUM - racer->transparency) /
                               RACER_SHADOW_TRANSPARENCY_MAXIMUM;
        }
        cosine = DotProduct3(object->forwardDirection.values, object->normal.values);
        length = __builtin_sqrtf(
            object->forwardDirection.values[0] * object->forwardDirection.values[0] +
            object->forwardDirection.values[1] * object->forwardDirection.values[1] +
            object->forwardDirection.values[2] * object->forwardDirection.values[2]);
        if (length != 0.0f) {
            cosine /= length;
            cosine /= __builtin_sqrtf(object->normal.values[0] * object->normal.values[0] +
                                      object->normal.values[1] * object->normal.values[1] +
                                      object->normal.values[2] * object->normal.values[2]);
        } else {
            cosine = RACER_SHADOW_ZERO_DIRECTION_COSINE;
        }
        if ((cosine == RACER_SHADOW_PARALLEL_COSINE) |
            (cosine == RACER_SHADOW_ANTIPARALLEL_COSINE)) {
            gSPEndDisplayList(g_pAlternateDisplayListCursor++);
            return;
        }
        BuildDirectionUpOrientationMatrixF(object->orientation,
                                           object->forwardDirection.values[0],
                                           object->forwardDirection.values[1],
                                           object->forwardDirection.values[2],
                                           object->normal.values[0],
                                           object->normal.values[1],
                                           object->normal.values[2]);
        limit = (s32)((u32)camera->farClipDistance + RACER_SHADOW_CULL_MARGIN);
        separation.values[0] = camera->view.eyePosition[0] - object->position.values[0];
        separation.values[1] = camera->view.eyePosition[1] - object->position.values[1];
        separation.values[2] = camera->view.eyePosition[2] - object->position.values[2];
        culled = 0;
        if (separation.values[0] > limit || separation.values[0] < -limit) {
            culled = 1;
        }
        if (separation.values[1] > limit || separation.values[1] < -limit) {
            culled = 1;
        }
        if (separation.values[2] > limit || separation.values[2] < -limit) {
            culled = 1;
        }
        if (culled) {
            gSPEndDisplayList(g_pAlternateDisplayListCursor++);
            return;
        }
    }
    if (!object->color[3]) {
        gSPEndDisplayList(g_pAlternateDisplayListCursor++);
        return;
    }
    gDPLoadTextureBlock_4b(g_pAlternateDisplayListCursor++,
                           object->texture,
                           G_IM_FMT_I,
                           RACER_SHADOW_TEXTURE_WIDTH,
                           RACER_SHADOW_TEXTURE_HEIGHT,
                           0,
                           G_TX_WRAP,
                           G_TX_WRAP,
                           RACER_SHADOW_TEXTURE_MASK_S,
                           RACER_SHADOW_TEXTURE_MASK_T,
                           0,
                           0);
    CopyMatrixWithAddedTranslation(object->orientation,
                                   world,
                                   object->position.values[0] - camera->view.eyePosition[0],
                                   object->position.values[1] - camera->view.eyePosition[1],
                                   object->position.values[2] - camera->view.eyePosition[2]);
    PackFloatMatrixToRspFixed(world, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
    gSPMatrix(g_pAlternateDisplayListCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                    0,
                    0,
                    object->color[0],
                    object->color[1],
                    object->color[2],
                    object->color[3]);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adRacerShadowSetup);
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
}
