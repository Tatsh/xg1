#include "n64/hud/weaponhud.h"

#include "n64/graphics/matrix.h"
#include "n64/hud/turnindicator.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/scene/scene.h"
#include "n64/weapon/weaponupdate.h"

void DrawRacerWeaponHudModel(RacerPhysicsStateCandidate *racer, s32 x, s32 y, f32 scale) {
    RacerWeaponControllerCandidate *controller = racer->weaponController;
    f32 rotation[4][4];
    f32 scaling[4][4];
    f32 yRotation;
    f32 zRotation;
    s32 alpha;
    s32 activity;

    if (!controller || (u32)controller->weaponType >= WEAPON_HUD_MODEL_COUNT) {
        return;
    }
    switch (controller->phase) {
    case WEAPON_UPDATE_IDLE:
        return;
    case WEAPON_UPDATE_DEPLOYING:
    case WEAPON_UPDATE_DETACHED:
        alpha =
            controller->transitionWeight * WEAPON_HUD_OPAQUE / WEAPON_UPDATE_FULL_TRANSITION_WEIGHT;
        break;
    case WEAPON_UPDATE_RETRACTING:
    case WEAPON_UPDATE_READY:
    case WEAPON_UPDATE_ACTIVE:
    default:
        alpha = WEAPON_HUD_OPAQUE;
        break;
    }
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adTurnIndicatorSetup);
    gDPSetEnvColor(g_pGraphicsCommandWriteCursor++,
                   0,
                   0,
                   0,
                   0 >= (WEAPON_HUD_OPAQUE >= alpha ? alpha : WEAPON_HUD_OPAQUE) ?
                       0 :
                       (WEAPON_HUD_OPAQUE >= alpha ? alpha : WEAPON_HUD_OPAQUE));
    yRotation = sinf((f32)((f32)g_nSimulationTick * g_dWeaponHudYRotationFrequency)) *
                g_dWeaponHudRotationAmplitude;
    zRotation = sinf((f32)((f32)g_nSimulationTick * g_dWeaponHudZRotationFrequency)) *
                    g_dWeaponHudRotationAmplitude +
                (f64)racer->weaponActiveFrames;
    BuildClockwiseEulerZYXRotationMatrix(rotation, 0, yRotation, zRotation);
    BuildScaleMatrix4x4(scaling, scale, -scale, scale);
    MultiplyMatrices4x4AliasSafe(rotation, scaling, rotation);
    CopyMatrixWithAddedTranslation(rotation, rotation, x, y, 0);
    PackFloatMatrixToRspFixed(rotation,
                              &g_pSceneMatrixBuffer[g_nSceneMatrixCount][g_nViewportMatrixBank]);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_adMenuOrthographicProjection,
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][g_nViewportMatrixBank],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    if (racer->weaponActivityFrames) {
        gDPSetCombineMode(
            g_pGraphicsCommandWriteCursor++, WEAPON_HUD_CC_ACTIVITY, WEAPON_HUD_CC_ACTIVITY);
        activity = racer->weaponActivityFrames * WEAPON_HUD_ACTIVITY_COLOR_STEP;
        gDPSetEnvColor(g_pGraphicsCommandWriteCursor++,
                       activity,
                       activity,
                       activity,
                       0 >= (WEAPON_HUD_OPAQUE >= alpha ? alpha : WEAPON_HUD_OPAQUE) ?
                           0 :
                           (WEAPON_HUD_OPAQUE >= alpha ? alpha : WEAPON_HUD_OPAQUE));
    }
    gSPDisplayList(g_pGraphicsCommandWriteCursor++,
                   g_adWeaponActivationConfigurations[controller->weaponType].displayList);
}
