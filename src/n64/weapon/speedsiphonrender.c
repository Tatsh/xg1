#include "n64/weapon/speedsiphonrender.h"

#include "common/random.h"

#define SPEED_SIPHON_CORE_SCALE 0.5f

void RenderRacerSpeedSiphonBeam(RacerCameraState *camera,
                                RacerSpeedSiphonBeamPrefix *beam,
                                s32 bufferIndex) {
    f32 transform[4][4];
    f32 world[4][4];
    f32 muzzle[3];
    f32 offset[3];
    WeaponUpdateControllerCandidate *controller =
        (WeaponUpdateControllerCandidate *)beam->racer->weaponController;
    s32 bank = bufferIndex;
    f32 textureScale;

    beam->displayListStart = g_pAlternateDisplayListCursor;
    muzzle[0] = g_adSpeedSiphonMuzzleOffset[0];
    muzzle[1] = g_adSpeedSiphonMuzzleOffset[1];
    muzzle[2] = g_adSpeedSiphonMuzzleOffset[2];
    BuildDirectionUpOrientationMatrixF(transform,
                                       controller->effect.aimed.direction[0],
                                       controller->effect.aimed.direction[1],
                                       controller->effect.aimed.direction[2],
                                       controller->upVector[0],
                                       controller->upVector[1],
                                       controller->upVector[2]);
    TransformPointByAffineMatrix(transform, muzzle, offset);
    BuildScaleMatrix4x4(world, beam->width, beam->width, beam->length);
    BuildDirectionUpOrientationMatrixF(transform,
                                       beam->direction[0],
                                       beam->direction[1],
                                       beam->direction[2],
                                       controller->upVector[0],
                                       controller->upVector[1],
                                       controller->upVector[2]);
    MultiplyMatrices4x4AliasSafe(world, transform, transform);
    CopyMatrixWithAddedTranslation(transform,
                                   world,
                                   beam->origin[0] - camera->eyePosition[0] + offset[0],
                                   beam->origin[1] - camera->eyePosition[1] + offset[1],
                                   beam->origin[2] - camera->eyePosition[2] + offset[2]);
    PackFloatMatrixToRspFixed(world, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bank]);
    gSPMatrix(g_pAlternateDisplayListCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bank],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adSpeedSiphonSetup);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adSpeedSiphonBodyTexture);
    textureScale =
        InterpolateFloatWith4096Weight(g_flSpeedSiphonTextureStart,
                                       g_flSpeedSiphonTextureEnd,
                                       (f32)((f64)beam->length * g_dSpeedSiphonTextureWeightScale));
    gSPTexture(g_pAlternateDisplayListCursor++,
               SPEED_SIPHON_TEXTURE_S_SCALE,
               (u32)textureScale,
               0,
               G_TX_RENDERTILE,
               G_ON);
    gDPSetTileSize(g_pAlternateDisplayListCursor++,
                   G_TX_RENDERTILE,
                   GenerateBoundedGameRandom(SPEED_SIPHON_RANDOM_SCROLL),
                   beam->secondTextureOffset,
                   (SPEED_SIPHON_TEXTURE_SIZE - 1) << G_TEXTURE_IMAGE_FRAC,
                   (SPEED_SIPHON_TEXTURE_SIZE - 1) << G_TEXTURE_IMAGE_FRAC);
    gDPSetPrimColor(g_pAlternateDisplayListCursor++, 0, 0, 0, 255, 64, 160);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adSpeedSiphonMesh);
    BuildScaleMatrix4x4(transform, SPEED_SIPHON_CORE_SCALE, SPEED_SIPHON_CORE_SCALE, 1.0f);
    MultiplyMatrices4x4AliasSafe(transform, world, world);
    PackFloatMatrixToRspFixed(world, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bank]);
    gSPMatrix(g_pAlternateDisplayListCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bank],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adSpeedSiphonCoreTexture);
    gDPSetTileSize(g_pAlternateDisplayListCursor++,
                   G_TX_RENDERTILE,
                   beam->firstTextureOffset,
                   0,
                   (SPEED_SIPHON_TEXTURE_SIZE - 1) << G_TEXTURE_IMAGE_FRAC,
                   (SPEED_SIPHON_TEXTURE_SIZE - 1) << G_TEXTURE_IMAGE_FRAC);
    gDPSetPrimColor(g_pAlternateDisplayListCursor++, 0, 0, 128, 255, 255, 192);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adSpeedSiphonMesh);
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
}
