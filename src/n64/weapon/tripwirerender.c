#include "n64/weapon/tripwirerender.h"

void RenderTrackTripwireTrap(RacerCameraState *camera, TrackTripwireTrap *trap, s32 bufferIndex) {
    f32 scale[4][4];
    f32 transform[4][4];
    f32 orientation[4][4];
    f32 world[4][4];
    TripwireVector normal;
    s16 textureCoordinates[TRIPWIRE_BEAM_VERTICES][2] = {
        {TRIPWIRE_TEXTURE_INSET, TRIPWIRE_TEXTURE_FAR_EDGE},
        {TRIPWIRE_TEXTURE_INSET, TRIPWIRE_TEXTURE_INSET},
        {TRIPWIRE_TEXTURE_FAR_EDGE, TRIPWIRE_TEXTURE_FAR_EDGE},
        {TRIPWIRE_TEXTURE_FAR_EDGE, TRIPWIRE_TEXTURE_INSET}};
    Vtx *vertices;
    f32 firstWobble;
    f32 secondWobble;
    s32 i;
    TrackTripwireTrap *object = trap;

    vertices = 0;
    if (object->cachedBeamBufferIndex != bufferIndex) {
        vertices = (Vtx *)g_pAlternateDisplayListCursor;
        g_pAlternateDisplayListCursor = (Gfx *)(vertices + TRIPWIRE_BEAM_VERTICES);
    }
    object->displayListStart = g_pAlternateDisplayListCursor;
    InterpolateTrackAmbientColorAtPosition(&object->lighting,
                                           object->position.values[0],
                                           object->position.values[1],
                                           object->position.values[2],
                                           0);
    SelectStrongestLocalPointLights(&object->lighting,
                                    object->position.values[0],
                                    object->position.values[1],
                                    object->position.values[2]);
    gSPSetLights7(g_pGraphicsCommandWriteCursor++, object->lighting.lightSets[bufferIndex]);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adTripwireEndpointSetup);
    firstWobble = sins((u16)object->endpointAngles[0]) * TRIPWIRE_WOBBLE_SCALE;
    secondWobble = sins((u16)object->endpointAngles[1]) * TRIPWIRE_WOBBLE_SCALE;
    BuildScaleMatrix4x4(
        scale, TRIPWIRE_ENDPOINT_WIDTH_SCALE, object->endpointScale, TRIPWIRE_ENDPOINT_WIDTH_SCALE);
    CopyMatrixWithAddedTranslation(scale, transform, 0, firstWobble, 0);
    BuildDirectionUpOrientationMatrixF(orientation,
                                       object->forwardDirection.values[0],
                                       object->forwardDirection.values[1],
                                       object->forwardDirection.values[2],
                                       -object->gravityAcceleration.values[0],
                                       -object->gravityAcceleration.values[1],
                                       -object->gravityAcceleration.values[2]);
    MultiplyMatrices4x4AliasSafe(transform, orientation, transform);
    CopyMatrixWithAddedTranslation(transform,
                                   world,
                                   object->endpointPositions[0].values[0] - camera->eyePosition[0],
                                   object->endpointPositions[0].values[1] - camera->eyePosition[1],
                                   object->endpointPositions[0].values[2] - camera->eyePosition[2]);
    PackFloatMatrixToRspFixed(world, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adWeaponHingedAttachment);
    CopyMatrixWithAddedTranslation(scale, transform, 0, secondWobble, 0);
    MultiplyMatrices4x4AliasSafe(transform, orientation, transform);
    CopyMatrixWithAddedTranslation(transform,
                                   world,
                                   object->endpointPositions[1].values[0] - camera->eyePosition[0],
                                   object->endpointPositions[1].values[1] - camera->eyePosition[1],
                                   object->endpointPositions[1].values[2] - camera->eyePosition[2]);
    PackFloatMatrixToRspFixed(world, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adWeaponHingedAttachmentDetail);
    if (object->phase != TRIPWIRE_TRAVELLING) {
        if (object->cachedBeamBufferIndex != bufferIndex) {
            object->cachedBeamBufferIndex = bufferIndex;
            object->cachedBeamVertices = vertices;
            normal = object->gravityAcceleration;
            guNormalize(&normal.values[0], &normal.values[1], &normal.values[2]);
            for (i = 0; i < TRIPWIRE_BEAM_VERTICES; i++) {
                vertices[i].v.tc[0] = textureCoordinates[i][0];
                vertices[i].v.tc[1] = textureCoordinates[i][1];
            }
            vertices[0].v.ob[0] = -normal.values[0] * secondWobble;
            vertices[0].v.ob[1] = -normal.values[1] * secondWobble;
            vertices[0].v.ob[2] = -normal.values[2] * secondWobble;
            vertices[1].v.ob[0] = -normal.values[0] * object->beamRadius;
            vertices[1].v.ob[1] = -normal.values[1] * object->beamRadius;
            vertices[1].v.ob[2] = -normal.values[2] * object->beamRadius;
            vertices[2].v.ob[0] =
                object->endpointPositions[0].values[0] - object->endpointPositions[1].values[0];
            vertices[2].v.ob[1] =
                object->endpointPositions[0].values[1] - object->endpointPositions[1].values[1];
            vertices[2].v.ob[2] =
                object->endpointPositions[0].values[2] - object->endpointPositions[1].values[2];
            vertices[2].v.ob[0] -= normal.values[0] * firstWobble;
            vertices[2].v.ob[1] -= normal.values[1] * firstWobble;
            vertices[2].v.ob[2] -= normal.values[2] * firstWobble;
            vertices[3].v.ob[0] = (u16)vertices[2].v.ob[0] + (u16)vertices[1].v.ob[0];
            vertices[3].v.ob[1] = (u16)vertices[2].v.ob[1] + (u16)vertices[1].v.ob[1];
            vertices[3].v.ob[2] = (u16)vertices[2].v.ob[2] + (u16)vertices[1].v.ob[2];
            vertices[1].v.ob[0] = (u16)vertices[1].v.ob[0] + (u16)vertices[0].v.ob[0];
            vertices[1].v.ob[1] = (u16)vertices[1].v.ob[1] + (u16)vertices[0].v.ob[1];
            vertices[1].v.ob[2] = (u16)vertices[1].v.ob[2] + (u16)vertices[0].v.ob[2];
        }
        BuildTranslationMatrixF(scale,
                                object->endpointPositions[1].values[0] - camera->eyePosition[0],
                                object->endpointPositions[1].values[1] - camera->eyePosition[1],
                                object->endpointPositions[1].values[2] - camera->eyePosition[2]);
        PackFloatMatrixToRspFixed(scale, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adTripwireBeamSetup);
        gSPVertex(
            g_pGraphicsCommandWriteCursor++, object->cachedBeamVertices, TRIPWIRE_BEAM_VERTICES, 0);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gSP2Triangles(g_pGraphicsCommandWriteCursor++, 0, 1, 2, 0, 1, 3, 2, 0);
    }
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
}
