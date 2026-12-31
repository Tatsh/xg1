#include "n64/effect/beamemitterrender.h"

void RenderDeployableBeamEmitter(RacerCameraState *camera,
                                 DeployableBeamEmitterPrefixCandidate *object,
                                 s32 bufferIndex) {
    DeployableBeamEmitterPrefixCandidate *emitter = object;
    f32 orientation[4][4];
    f32 rotation[4][4];
    f32 transform[4][4];
    f32 world[4][4];
    Mtx reflectionMatrix;

    emitter->displayListStart = g_pAlternateDisplayListCursor;
    InterpolateTrackAmbientColorAtPosition(
        &emitter->lighting, emitter->position[0], emitter->position[1], emitter->position[2], 0);
    SelectStrongestLocalPointLights(
        &emitter->lighting, emitter->position[0], emitter->position[1], emitter->position[2]);
    gSPSetLights7(g_pGraphicsCommandWriteCursor++, emitter->lighting.lightSets[bufferIndex]);
    BuildDirectionUpOrientationMatrixF(orientation,
                                       emitter->forwardDirection[0],
                                       emitter->forwardDirection[1],
                                       emitter->forwardDirection[2],
                                       -emitter->velocity[0],
                                       -emitter->velocity[1],
                                       -emitter->velocity[2]);
    BuildYRotationMatrixDegrees(rotation, emitter->rotationDegrees);
    BuildScaleMatrix4x4(transform, emitter->modelScale, emitter->modelScale, emitter->modelScale);
    MultiplyMatrices4x4AliasSafe(transform, rotation, transform);
    CopyMatrixWithAddedTranslation(transform,
                                   world,
                                   emitter->modelOffset[0],
                                   emitter->modelOffset[1],
                                   emitter->modelOffset[2]);
    MultiplyMatrices4x4AliasSafe(world, orientation, world);
    CopyMatrixWithAddedTranslation(world,
                                   transform,
                                   emitter->position[0] - camera->eyePosition[0],
                                   emitter->position[1] - camera->eyePosition[1],
                                   emitter->position[2] - camera->eyePosition[2]);
    PackFloatMatrixToRspFixed(transform, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adAreaExplosionDebrisSetup);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adWeaponDefaultAttachmentDetail);
    BuildScaleMatrix4x4(transform, emitter->modelScale, emitter->modelScale, emitter->modelScale);
    MultiplyMatrices4x4AliasSafe(transform, orientation, transform);
    CopyMatrixWithAddedTranslation(transform,
                                   world,
                                   emitter->position[0] - camera->eyePosition[0],
                                   emitter->position[1] - camera->eyePosition[1],
                                   emitter->position[2] - camera->eyePosition[2]);
    PackFloatMatrixToRspFixed(world, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adWeaponDefaultAttachment);
    if (emitter->phase == BEAM_EMITTER_EXPANDING || emitter->phase == BEAM_EMITTER_ACTIVE) {
        guLookAtReflect(&reflectionMatrix,
                        &emitter->reflections[bufferIndex],
                        camera->eyePosition[0] - camera->targetPosition[0],
                        camera->eyePosition[1] - camera->targetPosition[1],
                        camera->eyePosition[2] - camera->targetPosition[2],
                        0,
                        0,
                        0,
                        camera->upVector[0],
                        camera->upVector[1],
                        camera->upVector[2]);
        gSPLookAt(g_pAlternateDisplayListCursor++, &emitter->reflections[bufferIndex]);
        gDPPipeSync(g_pAlternateDisplayListCursor++);
        gDPLoadTextureBlock_4b(g_pAlternateDisplayListCursor++,
                               g_abBeamEmitterFieldTexture,
                               G_IM_FMT_I,
                               BEAM_EMITTER_FIELD_TEXTURE_WIDTH,
                               BEAM_EMITTER_FIELD_TEXTURE_HEIGHT,
                               0,
                               G_TX_WRAP,
                               G_TX_WRAP,
                               BEAM_EMITTER_FIELD_TEXTURE_MASK,
                               BEAM_EMITTER_FIELD_TEXTURE_MASK,
                               0,
                               0);
        gSPTexture(g_pAlternateDisplayListCursor++,
                   BEAM_EMITTER_FIELD_TEXTURE_SCALE,
                   BEAM_EMITTER_FIELD_TEXTURE_SCALE,
                   0,
                   G_TX_RENDERTILE,
                   G_ON);
        gDPSetTileSize(g_pAlternateDisplayListCursor++,
                       G_TX_RENDERTILE,
                       -(u32)emitter->rotationDegrees,
                       emitter->radius + emitter->radius,
                       (BEAM_EMITTER_FIELD_TEXTURE_WIDTH << G_TEXTURE_IMAGE_FRAC) -
                           BEAM_EMITTER_FIELD_TEXTURE_HALF_TEXEL,
                       (BEAM_EMITTER_FIELD_TEXTURE_HEIGHT << G_TEXTURE_IMAGE_FRAC) -
                           BEAM_EMITTER_FIELD_TEXTURE_HALF_TEXEL);
        BuildScaleMatrix4x4(transform,
                            emitter->radius * BEAM_EMITTER_FIELD_RADIUS_SCALE,
                            BEAM_EMITTER_FIELD_HEIGHT_SCALE,
                            emitter->radius * BEAM_EMITTER_FIELD_RADIUS_SCALE);
        MultiplyMatrices4x4AliasSafe(transform, rotation, transform);
        CopyMatrixWithAddedTranslation(transform,
                                       world,
                                       emitter->modelOffset[0],
                                       emitter->modelOffset[1],
                                       emitter->modelOffset[2]);
        MultiplyMatrices4x4AliasSafe(world, orientation, transform);
        CopyMatrixWithAddedTranslation(transform,
                                       world,
                                       object->position[0] - camera->eyePosition[0],
                                       object->position[1] - camera->eyePosition[1],
                                       object->position[2] - camera->eyePosition[2]);
        PackFloatMatrixToRspFixed(world, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
        gSPMatrix(g_pAlternateDisplayListCursor++,
                  &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                        0,
                        0,
                        emitter->color[0],
                        emitter->color[1],
                        emitter->color[2],
                        BEAM_EMITTER_FIELD_OPACITY);
        gSPDisplayList(g_pAlternateDisplayListCursor++, g_adBeamEmitterFieldSetup);
    }
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
}
