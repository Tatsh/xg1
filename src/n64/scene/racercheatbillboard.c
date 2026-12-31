#include "n64/scene/racercheatbillboard.h"

#include "n64/frontend/namecheatartwork.h"
#include "n64/graphics/matrix.h"
#include "n64/race/raceconfiguration.h"
#include "n64/race/racerphysics.h"
#include "n64/runtime/graphicsmemory.h"

#define RACER_CHEAT_BILLBOARD_SCALE_X 0.3333f
#define RACER_CHEAT_BILLBOARD_SCALE_Y 0.45f
#define RACER_CHEAT_BILLBOARD_SCALE_Z 0.5f
#define RACER_CHEAT_BILLBOARD_VERTICAL_OFFSET 16.0f

void RenderRacerCheatBillboard(RacerPhysicsStateCandidate *racer,
                               RacerCameraState *camera,
                               s32 force) {
    f32 orientation[4][4];
    f32 transformed[4][4];
    f32 difference[3];

    if (force && (racer->soundRacerIndex != g_nNameCheatBillboardRacerIndex ||
                  g_sPhysicsRaceConfiguration.mode == RACE_CONFIGURATION_SOLO_SCORE)) {
        return;
    }

    difference[0] = racer->chassisEndpoints[1][0] - camera->eyePosition[0];
    difference[1] = racer->chassisEndpoints[1][1] - camera->eyePosition[1];
    difference[2] = racer->chassisEndpoints[1][2] - camera->eyePosition[2];
    BuildDirectionUpOrientationMatrixF(orientation,
                                       difference[0],
                                       difference[1],
                                       difference[2],
                                       racer->upVector[0],
                                       racer->upVector[1],
                                       racer->upVector[2]);
    if (force) {
        BuildScaleMatrix4x4(transformed,
                            RACER_CHEAT_BILLBOARD_SCALE_X,
                            RACER_CHEAT_BILLBOARD_SCALE_Y,
                            RACER_CHEAT_BILLBOARD_SCALE_Z);
        CopyMatrixWithAddedTranslation(
            transformed, transformed, 0.0f, RACER_CHEAT_BILLBOARD_VERTICAL_OFFSET, 0.0f);
        MultiplyMatrices4x4AliasSafe(transformed, orientation, orientation);
    }
    CopyMatrixWithAddedTranslation(
        orientation, transformed, difference[0], difference[1], difference[2]);
    PackFloatMatrixToRspFixed(transformed,
                              &g_pSceneMatrixBuffer[g_nSceneMatrixCount][g_nViewportMatrixBank]);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][g_nViewportMatrixBank],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adNameCheatBillboardDisplayList);
}
