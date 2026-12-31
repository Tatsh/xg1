#include "n64/effect/rotatingbeam.h"

void RenderRotatingCollisionBeam(RacerCameraState *camera,
                                 RotatingCollisionBeamPrefix *object,
                                 s32 bufferIndex) {
    f32 transform[4][4], temporary[4][4], baseTransform[4][4];
    f32 endpoint[3], rotatedEndpoint[3];
    f32 radiusScale;

    object->displayList = g_pAlternateDisplayListCursor;
    BuildScaleMatrix4x4(transform, object->baseScale, object->baseScale, object->baseScale);
    MultiplyMatrices4x4AliasSafe(transform, object->orientation, baseTransform);
    CopyMatrixWithAddedTranslation(baseTransform,
                                   transform,
                                   object->position[0] - camera->eyePosition[0],
                                   object->position[1] - camera->eyePosition[1],
                                   object->position[2] - camera->eyePosition[2]);
    PackFloatMatrixToRspFixed(transform, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adRotatingCollisionBeamBaseMaterial);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adWeaponRotatingBeamCenter);

    BuildYRotationMatrixDegrees(temporary, object->angle);
    CopyMatrixWithAddedTranslation(temporary, transform, 0, ROTATING_BEAM_HEIGHT, 0);
    radiusScale = (f64)object->radius * ROTATING_BEAM_RADIUS_SCALE;
    BuildScaleMatrix4x4(temporary,
                        radiusScale,
                        InterpolateFloatWith4096Weight(ROTATING_BEAM_INITIAL_THICKNESS,
                                                       ROTATING_BEAM_THICKNESS,
                                                       (f32)object->growthWeight),
                        ROTATING_BEAM_THICKNESS);
    MultiplyMatrices4x4AliasSafe(temporary, transform, transform);
    MultiplyMatrices4x4AliasSafe(transform, baseTransform, transform);
    CopyMatrixWithAddedTranslation(transform,
                                   temporary,
                                   object->position[0] - camera->eyePosition[0],
                                   object->position[1] - camera->eyePosition[1],
                                   object->position[2] - camera->eyePosition[2]);
    PackFloatMatrixToRspFixed(temporary, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
    gSPMatrix(g_pAlternateDisplayListCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adRotatingCollisionBeamMesh);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adWeaponGlowSetup);

    BuildDirectionUpOrientationMatrixF(transform,
                                       camera->eyePosition[0] - camera->targetPosition[0],
                                       camera->eyePosition[1] - camera->targetPosition[1],
                                       camera->eyePosition[2] - camera->targetPosition[2],
                                       camera->upVector[0],
                                       camera->upVector[1],
                                       camera->upVector[2]);
    BuildScaleMatrix4x4(
        temporary, object->endpointScale, object->endpointScale, object->endpointScale);
    MultiplyMatrices4x4AliasSafe(temporary, transform, transform);
    endpoint[0] = object->radius;
    endpoint[1] = ROTATING_BEAM_HEIGHT;
    endpoint[2] = 0;
    BuildYRotationMatrixDegrees(temporary, object->angle);
    TransformPointByAffineMatrix(temporary, endpoint, rotatedEndpoint);
    TransformPointByAffineMatrix(baseTransform, rotatedEndpoint, endpoint);
    CopyMatrixWithAddedTranslation(transform,
                                   temporary,
                                   (object->position[0] - camera->eyePosition[0]) + endpoint[0],
                                   (object->position[1] - camera->eyePosition[1]) + endpoint[1],
                                   (object->position[2] - camera->eyePosition[2]) + endpoint[2]);
    PackFloatMatrixToRspFixed(temporary, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
    gSPMatrix(g_pAlternateDisplayListCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                    0,
                    0,
                    GenerateBoundedGameRandom(ROTATING_BEAM_RANDOM_RED_BOUND) +
                        ROTATING_BEAM_RED_BIAS,
                    0,
                    0,
                    ROTATING_BEAM_FLARE_ALPHA);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adRotatingCollisionBeamFlare);
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
}
