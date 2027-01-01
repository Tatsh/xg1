#include "n64/scene/animationtransform.h"

#include "n64/graphics/raceviewport.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/scene/animationlighting.h"

s32 ApplySceneAnimationModelTransform(SceneAnimationSlot *slot) {
    f32 transform[4][4];
    f64 side[3];
    f64 x, y, z;
    f64 forwardX, forwardY, forwardZ;
    f64 upX, upY, upZ;
    f64 scale;
    Mtx *matrix = &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][g_nViewportMatrixBank];

    scale = slot->scale;
    if (g_nSceneAnimationWorldCoordinatesEnabled) {
        x = g_adSceneAnimationCameraOffset[0] - slot->position[0];
        y = -slot->position[2] - g_adSceneAnimationCameraOffset[1];
        z = g_adSceneAnimationCameraOffset[2] - slot->position[1];
        forwardX = -slot->forward[0];
        forwardY = -slot->forward[2];
        forwardZ = -slot->forward[1];
        upX = -slot->up[0];
        upY = -slot->up[2];
        upZ = -slot->up[1];
        if (x * x + y * y + z * z > (f64)(g_flSceneAnimationMaximumModelDistance *
                                          g_flSceneAnimationMaximumModelDistance)) {
            return 0;
        }
    } else {
        x = slot->position[0];
        y = slot->position[1];
        z = slot->position[2];
        forwardX = slot->forward[0];
        forwardY = slot->forward[1];
        forwardZ = slot->forward[2];
        upX = slot->up[0];
        upY = slot->up[1];
        upZ = slot->up[2];
    }
    if (!g_nSceneAnimationLightingApplied) {
        ApplySceneAnimationLighting();
    }
    CalculateCrossProduct3(
        forwardX, forwardY, forwardZ, upX, upY, upZ, &side[0], &side[1], &side[2]);
    NormalizeVectorComponentsWithForwardFallback(&side[0], &side[1], &side[2]);
    transform[0][0] = side[0] * scale;
    transform[0][1] = -side[1] * scale;
    transform[0][2] = side[2] * scale;
    transform[0][3] = 0.0f;
    transform[1][0] = upX * scale;
    transform[1][1] = -upY * scale;
    transform[1][2] = upZ * scale;
    transform[1][3] = 0.0f;
    transform[2][0] = forwardX * scale;
    transform[2][1] = -forwardY * scale;
    transform[2][2] = forwardZ * scale;
    transform[2][3] = 0.0f;
    transform[3][0] = -x;
    transform[3][1] = y;
    transform[3][2] = -z;
    transform[3][3] = 1.0f;
    guMtxF2L(transform, matrix);
    gSPMatrix(g_pGraphicsCommandWriteCursor++, matrix, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    return 1;
}
