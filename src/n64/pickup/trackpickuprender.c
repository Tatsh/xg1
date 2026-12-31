#include "n64/pickup/trackpickuprender.h"

/* Preserve the original camera reads across matrix calls. */
#define PICKUP_EYE(camera) (((RacerCameraState *)(camera))->eyePosition)

void RenderTrackPickup(const RacerCameraState *camera, SceneObject *sceneObject, s32 bufferIndex) {
    TrackPickupCandidate *object = (TrackPickupCandidate *)sceneObject;
    f32 transform[4][4], temporary[4][4];

    object->displayListStart = g_pAlternateDisplayListCursor;
    if (object->phase == TRACK_PICKUP_WAITING || object->phase == TRACK_PICKUP_DORMANT) {
        gSPEndDisplayList(g_pAlternateDisplayListCursor++);
        return;
    }
    if (object->category != TRACK_PICKUP_BOOST) {
        gSPNumLights(g_pGraphicsCommandWriteCursor++, PICKUP_RENDER_LIGHT_COUNT);
        gSPLight(g_pGraphicsCommandWriteCursor++, &object->lights[0], PICKUP_RENDER_FIRST_LIGHT);
        gSPLight(g_pGraphicsCommandWriteCursor++, &object->lights[1], PICKUP_RENDER_SECOND_LIGHT);
        gSPLight(g_pGraphicsCommandWriteCursor++, &object->ambient, PICKUP_RENDER_AMBIENT_LIGHT);
        if (object->cachedRenderTick != g_dwRaceHudRenderFrameCounter) {
            object->cachedRenderTick = g_dwRaceHudRenderFrameCounter;
            BuildClockwiseEulerZYXRotationMatrix(
                transform, object->angles[0], object->angles[1], object->angles[2]);
            BuildScaleMatrix4x4(temporary, object->scale, object->scale, object->scale);
            MultiplyMatrices4x4AliasSafe(temporary, transform, transform);
            CopyMatrixWithAddedTranslation(
                transform, object->cachedModelTransform, 0, PICKUP_RENDER_MODEL_HEIGHT, 0);
        }
        BuildDirectionUpOrientationMatrixF(transform,
                                           object->orientationTarget[0] - PICKUP_EYE(camera)[0],
                                           object->orientationTarget[1] - PICKUP_EYE(camera)[1],
                                           object->orientationTarget[2] - PICKUP_EYE(camera)[2],
                                           object->upVector[0],
                                           object->upVector[1],
                                           object->upVector[2]);
        MultiplyMatrices4x4AliasSafe(object->cachedModelTransform, transform, temporary);
        CopyMatrixWithAddedTranslation(temporary,
                                       transform,
                                       object->position[0] - PICKUP_EYE(camera)[0],
                                       object->position[1] - PICKUP_EYE(camera)[1],
                                       object->position[2] - PICKUP_EYE(camera)[2]);
        PackFloatMatrixToRspFixed(transform,
                                  &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adTrackPickupModelSetup);
        if (object->phase == TRACK_PICKUP_COLLECTED_SHRINK) {
            gDPSetCombineMode(g_pGraphicsCommandWriteCursor++,
                              PICKUP_RENDER_CC_ENVIRONMENT,
                              PICKUP_RENDER_CC_PASS);
        } else {
            gDPSetCombineMode(g_pGraphicsCommandWriteCursor++,
                              PICKUP_RENDER_CC_SHADED_PRIMITIVE,
                              PICKUP_RENDER_CC_PASS);
        }
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, object->model);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    }
    BuildDirectionUpOrientationMatrixF(transform,
                                       object->position[0] - PICKUP_EYE(camera)[0],
                                       0,
                                       object->position[2] - PICKUP_EYE(camera)[2],
                                       object->upVector[0],
                                       object->upVector[1],
                                       object->upVector[2]);
    BuildScaleMatrix4x4(
        temporary, PICKUP_RENDER_HALO_WIDTH, object->scale, PICKUP_RENDER_HALO_WIDTH);
    MultiplyMatrices4x4AliasSafe(temporary, transform, transform);
    CopyMatrixWithAddedTranslation(transform,
                                   temporary,
                                   object->position[0] - PICKUP_EYE(camera)[0],
                                   object->position[1] - PICKUP_EYE(camera)[1],
                                   object->position[2] - PICKUP_EYE(camera)[2]);
    PackFloatMatrixToRspFixed(temporary, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
    gSPMatrix(g_pAlternateDisplayListCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adTrackPickupHaloTextures);
    gDPSetTileSize(g_pAlternateDisplayListCursor++,
                   PICKUP_RENDER_SCROLL_TILE,
                   0,
                   -(s32)object->textureScroll >> 1,
                   0,
                   0);
    if (object->category == TRACK_PICKUP_BOOST) {
        gDPSetPrimColor(g_pAlternateDisplayListCursor++, 0, 0, PICKUP_RENDER_COLOR_MAX, 0, 0, 0);
    } else {
        gDPSetPrimColor(g_pAlternateDisplayListCursor++, 0, 0, 0, PICKUP_RENDER_COLOR_MAX, 0, 0);
    }
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adTrackPickupHaloQuad);
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
}
