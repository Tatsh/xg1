#include "beamemitterrender.h"

void RenderDeployableBeamEmitter(RacerCameraState *camera,
                                 DeployableBeamEmitterPrefixCandidate *object,
                                 s32 bufferIndex) {
    f32 orientation[4][4];
    f32 rotation[4][4];
    f32 transform[4][4];
    f32 world[4][4];
    Mtx reflectionMatrix;

    object->displayListStart = g_pAlternateDisplayListCursor;
    InterpolateTrackAmbientColorAtPosition(
        &object->lighting, object->position[0], object->position[1], object->position[2], 0);
    SelectStrongestLocalPointLights(
        &object->lighting, object->position[0], object->position[1], object->position[2]);
    gSPSetLights7(g_pGraphicsCommandWriteCursor++, object->lighting.lightSets[bufferIndex]);
    BuildDirectionUpOrientationMatrixF(orientation,
                                       object->forwardDirection[0],
                                       object->forwardDirection[1],
                                       object->forwardDirection[2],
                                       -object->velocity[0],
                                       -object->velocity[1],
                                       -object->velocity[2]);
    BuildYRotationMatrixDegrees(rotation, object->rotationDegrees);
    BuildScaleMatrix4x4(transform, object->modelScale, object->modelScale, object->modelScale);
    MultiplyMatrices4x4AliasSafe(transform, rotation, transform);
    CopyMatrixWithAddedTranslation(
        transform, world, object->modelOffset[0], object->modelOffset[1], object->modelOffset[2]);
    MultiplyMatrices4x4AliasSafe(world, orientation, world);
    CopyMatrixWithAddedTranslation(world,
                                   transform,
                                   object->position[0] - camera->eyePosition[0],
                                   object->position[1] - camera->eyePosition[1],
                                   object->position[2] - camera->eyePosition[2]);
    PackFloatMatrixToRspFixed(transform, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adAreaExplosionDebrisSetup);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adWeaponDefaultAttachmentDetail);
    BuildScaleMatrix4x4(transform, object->modelScale, object->modelScale, object->modelScale);
    MultiplyMatrices4x4AliasSafe(transform, orientation, transform);
    CopyMatrixWithAddedTranslation(transform,
                                   world,
                                   object->position[0] - camera->eyePosition[0],
                                   object->position[1] - camera->eyePosition[1],
                                   object->position[2] - camera->eyePosition[2]);
    PackFloatMatrixToRspFixed(world, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adWeaponDefaultAttachment);
    if (object->phase == BEAM_EMITTER_EXPANDING || object->phase == BEAM_EMITTER_ACTIVE) {
        guLookAtReflect(&reflectionMatrix,
                        &object->reflections[bufferIndex],
                        camera->eyePosition[0] - camera->targetPosition[0],
                        camera->eyePosition[1] - camera->targetPosition[1],
                        camera->eyePosition[2] - camera->targetPosition[2],
                        0,
                        0,
                        0,
                        camera->upVector[0],
                        camera->upVector[1],
                        camera->upVector[2]);
        gSPLookAt(g_pAlternateDisplayListCursor++, &object->reflections[bufferIndex]);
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
                       -(u32)object->rotationDegrees,
                       object->radius + object->radius,
                       (BEAM_EMITTER_FIELD_TEXTURE_WIDTH << G_TEXTURE_IMAGE_FRAC) -
                           BEAM_EMITTER_FIELD_TEXTURE_HALF_TEXEL,
                       (BEAM_EMITTER_FIELD_TEXTURE_HEIGHT << G_TEXTURE_IMAGE_FRAC) -
                           BEAM_EMITTER_FIELD_TEXTURE_HALF_TEXEL);
        BuildScaleMatrix4x4(transform,
                            object->radius * BEAM_EMITTER_FIELD_RADIUS_SCALE,
                            BEAM_EMITTER_FIELD_HEIGHT_SCALE,
                            object->radius * BEAM_EMITTER_FIELD_RADIUS_SCALE);
        MultiplyMatrices4x4AliasSafe(transform, rotation, transform);
        CopyMatrixWithAddedTranslation(transform,
                                       world,
                                       object->modelOffset[0],
                                       object->modelOffset[1],
                                       object->modelOffset[2]);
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
                        object->color[0],
                        object->color[1],
                        object->color[2],
                        BEAM_EMITTER_FIELD_OPACITY);
        gSPDisplayList(g_pAlternateDisplayListCursor++, g_adBeamEmitterFieldSetup);
    }
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
}
