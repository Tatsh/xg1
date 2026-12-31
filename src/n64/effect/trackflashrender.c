#include "n64/effect/trackflashrender.h"

#include "common/vector.h"
#include "n64/graphics/matrix.h"

void RenderIntermittentTrackFlash(RaceViewportCameraCandidate *camera,
                                  IntermittentTrackFlash *object,
                                  s32 bufferIndex) {
    f32 orientation[4][4], translated[4][4];
    f32 direction[3], offset[3];
    f32 clipDistance = camera->farClipDistance;
    f32 distanceSquared, x, z;

    object->displayListStart = g_pAlternateDisplayListCursor;
    direction[0] = camera->view.targetPosition[0] - camera->view.eyePosition[0];
    direction[1] = camera->view.targetPosition[1] - camera->view.eyePosition[1];
    direction[2] = camera->view.targetPosition[2] - camera->view.eyePosition[2];
    offset[0] = camera->view.eyePosition[0] - object->position[0];
    offset[1] = camera->view.eyePosition[1] - object->position[1];
    offset[2] = camera->view.eyePosition[2] - object->position[2];
    distanceSquared = offset[0] * offset[0] + offset[1] * offset[1] + offset[2] * offset[2];
    if ((f64)distanceSquared < (f64)(clipDistance * clipDistance) * g_dTrackFlashSquaredClipScale &&
        (f64)DotProduct3(offset, direction) < 0.0) {
        if (object->opacity > 0) {
            x = object->position[0] - camera->view.eyePosition[0];
            z = object->position[2] - camera->view.eyePosition[2];
            if (object->reverseFacing) {
                x = -x;
                z = -z;
            }
            BuildDirectionUpOrientationMatrixF(orientation,
                                               x,
                                               0,
                                               z,
                                               object->upVector[0],
                                               object->upVector[1],
                                               object->upVector[2]);
            if (object->halfWidth) {
                BuildScaleMatrix4x4(
                    translated, TRACK_FLASH_HALF_WIDTH_SCALE, 1.0f, TRACK_FLASH_HALF_WIDTH_SCALE);
                MultiplyMatrices4x4AliasSafe(orientation, translated, orientation);
            }
            CopyMatrixWithAddedTranslation(orientation,
                                           translated,
                                           object->position[0] - camera->view.eyePosition[0],
                                           object->position[1] - camera->view.eyePosition[1],
                                           object->position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(translated,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(g_pAlternateDisplayListCursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                            0,
                            0,
                            TRACK_FLASH_COLOR_MAXIMUM,
                            TRACK_FLASH_COLOR_MAXIMUM,
                            TRACK_FLASH_COLOR_MAXIMUM,
                            (u8)object->opacity);
            gDPSetEnvColor(g_pAlternateDisplayListCursor++,
                           0,
                           0,
                           TRACK_FLASH_COLOR_MAXIMUM,
                           (u8)object->opacity);
            gSPDisplayList(g_pAlternateDisplayListCursor++, g_adIntermittentTrackFlashDisplayList);
        }
        object->lastVisibleTick = g_nSimulationTick;
        if (camera->trackedFlashIdentifier == object->identifier) {
            camera->trackedFlashDistanceSquared = distanceSquared;
            camera->fogWhiteness = object->opacity;
        } else if (object->opacity > camera->fogWhiteness) {
            camera->trackedFlashIdentifier = object->identifier;
            camera->trackedFlashDistanceSquared = distanceSquared;
            camera->fogWhiteness = object->opacity;
        }
    } else if (camera->trackedFlashIdentifier == object->identifier) {
        camera->trackedFlashIdentifier = TRACK_FLASH_NONE;
        camera->fogWhiteness = 0;
        camera->trackedFlashDistanceSquared = g_flTrackFlashNoDistance;
    }
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
}
