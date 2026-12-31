#include "n64/track/portalmembrane.h"

#include "n64/graphics/matrix.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/weapon/weaponupdate.h"

#define PORTAL_MEMBRANE_NARROW_HEIGHT 0.5
#define PORTAL_MEMBRANE_OPEN_HEIGHT 1.0f
#define PORTAL_MEMBRANE_DEPTH_SCALE 2.0f

enum {
    PORTAL_MEMBRANE_LIGHT_COUNT = 2,
    PORTAL_MEMBRANE_TEXTURE_SCALE = 0x1000,
    PORTAL_MEMBRANE_TEXTURE_TILE = 1,
    PORTAL_MEMBRANE_TILE_WIDTH = 0,
    PORTAL_MEMBRANE_TILE_HEIGHT = 0,
    PORTAL_MEMBRANE_ROW_VERTICES = 10,
    PORTAL_MEMBRANE_TRIPLE_ROW_VERTICES = 30,
    PORTAL_MEMBRANE_DOUBLE_ROW_VERTICES = 20,
    PORTAL_MEMBRANE_CACHED_FIRST_ROW = 20
};

void RenderPortalMembrane(const RacerCameraState *camera,
                          PortalTransitState *state,
                          s32 bufferIndex) {
    Mtx reflectionMatrix;
    f32 orientation[4][4];
    f32 transform[4][4];
    f32 direction[3];
    f32 cameraUp[3];
    f32 reflectionUp[3];
    f32 width;
    f32 height;
    Vtx *vertices;
    f32(*sample)[3];
    f32(*forward)[3];

    switch (state->kind) {
    case PORTAL_TRACK_SOURCE:
    case PORTAL_TRACK_DESTINATION:
        gSPNumLights(g_pGraphicsCommandWriteCursor++, PORTAL_MEMBRANE_LIGHT_COUNT);
        gSPLight(g_pGraphicsCommandWriteCursor++, &g_sPortalTrackLights.l[0], 1);
        gSPLight(g_pGraphicsCommandWriteCursor++, &g_sPortalTrackLights.l[1], 2);
        gSPLight(g_pGraphicsCommandWriteCursor++, &g_sPortalTrackLights.a, 3);
        break;
    case PORTAL_TELEPORT_DESTINATION:
        gSPNumLights(g_pGraphicsCommandWriteCursor++, PORTAL_MEMBRANE_LIGHT_COUNT);
        gSPLight(g_pGraphicsCommandWriteCursor++, &g_sPortalTeleportExitLights.l[0], 1);
        gSPLight(g_pGraphicsCommandWriteCursor++, &g_sPortalTeleportExitLights.l[1], 2);
        gSPLight(g_pGraphicsCommandWriteCursor++, &g_sPortalTeleportExitLights.a, 3);
        break;
    case PORTAL_TELEPORT_SOURCE:
        gSPNumLights(g_pGraphicsCommandWriteCursor++, PORTAL_MEMBRANE_LIGHT_COUNT);
        gSPLight(g_pGraphicsCommandWriteCursor++, &g_sPortalTeleportEntryLights.l[0], 1);
        gSPLight(g_pGraphicsCommandWriteCursor++, &g_sPortalTeleportEntryLights.l[1], 2);
        gSPLight(g_pGraphicsCommandWriteCursor++, &g_sPortalTeleportEntryLights.a, 3);
        break;
    case PORTAL_RECOVERY_DESTINATION:
    case PORTAL_RECOVERY_SOURCE:
        gSPNumLights(g_pGraphicsCommandWriteCursor++, PORTAL_MEMBRANE_LIGHT_COUNT);
        gSPLight(g_pGraphicsCommandWriteCursor++, &g_sPortalRecoveryLights.l[0], 1);
        gSPLight(g_pGraphicsCommandWriteCursor++, &g_sPortalRecoveryLights.l[1], 2);
        gSPLight(g_pGraphicsCommandWriteCursor++, &g_sPortalRecoveryLights.a, 3);
        break;
    }
    vertices = state->membraneVertices[bufferIndex];
    direction[0] = state->path.sampleDirections[state->path.activeSample][0];
    direction[1] = state->path.sampleDirections[state->path.activeSample][1];
    direction[2] = state->path.sampleDirections[state->path.activeSample][2];
    {
        RacerCameraState *view = (RacerCameraState *)camera;

        cameraUp[0] = view->upVector[0];
        cameraUp[1] = view->upVector[1];
        cameraUp[2] = view->upVector[2];
        CrossProductWithXAxisFallback(direction, cameraUp, reflectionUp);
        guLookAtReflect(&reflectionMatrix,
                        &state->reflections[bufferIndex],
                        0.0f,
                        0.0f,
                        0.0f,
                        reflectionUp[0],
                        reflectionUp[1],
                        reflectionUp[2],
                        view->upVector[0],
                        view->upVector[1],
                        view->upVector[2]);
    }
    gSPLookAt(g_pGraphicsCommandWriteCursor++, &state->reflections[bufferIndex]);
    gSPTexture(g_pGraphicsCommandWriteCursor++,
               PORTAL_MEMBRANE_TEXTURE_SCALE,
               PORTAL_MEMBRANE_TEXTURE_SCALE,
               0,
               G_TX_RENDERTILE,
               G_ON);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adPortalMembraneSetup);
    sample = &state->path.sampleUpVectors[state->path.activeSample];
    forward = &state->path.sampleDirections[state->path.activeSample];
    BuildDirectionUpOrientationMatrixF(orientation,
                                       (*forward)[0],
                                       (*forward)[1],
                                       (*forward)[2],
                                       -(*sample)[0],
                                       -(*sample)[1],
                                       -(*sample)[2]);
    width = InterpolateFloatWith4096Weight(0.0f, state->widthScale, state->openingWeight);
    if (state->kind == PORTAL_RECOVERY_SOURCE || state->kind == PORTAL_TRACK_DESTINATION) {
        height = width * PORTAL_MEMBRANE_NARROW_HEIGHT;
    } else {
        height =
            InterpolateFloatWith4096Weight(0.0f, PORTAL_MEMBRANE_OPEN_HEIGHT, state->openingWeight);
    }
    BuildScaleMatrix4x4(transform, width, height, PORTAL_MEMBRANE_DEPTH_SCALE);
    MultiplyMatrices4x4AliasSafe(transform, orientation, orientation);
    sample = &state->path.samplePositions[state->path.activeSample];
    CopyMatrixWithAddedTranslation(orientation,
                                   transform,
                                   (*sample)[0] - camera->eyePosition[0],
                                   (*sample)[1] - camera->eyePosition[1],
                                   (*sample)[2] - camera->eyePosition[2]);
    PackFloatMatrixToRspFixed(transform, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adPortalMembraneSurfaceSetup);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adPortalMembraneTextureSetup);
    gDPSetTileSize(g_pGraphicsCommandWriteCursor++,
                   PORTAL_MEMBRANE_TEXTURE_TILE,
                   state->textureScroll,
                   0,
                   PORTAL_MEMBRANE_TILE_WIDTH,
                   PORTAL_MEMBRANE_TILE_HEIGHT);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gSPVertex(g_pGraphicsCommandWriteCursor++, vertices, PORTAL_MEMBRANE_TRIPLE_ROW_VERTICES, 0);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adPortalMembraneTripleRowTriangles);
    gSPVertex(g_pGraphicsCommandWriteCursor++,
              vertices + PORTAL_MEMBRANE_TRIPLE_ROW_VERTICES,
              PORTAL_MEMBRANE_DOUBLE_ROW_VERTICES,
              0);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adPortalMembraneContinuingRowsTriangles);
    gSPVertex(g_pGraphicsCommandWriteCursor++,
              vertices + 4 * PORTAL_MEMBRANE_ROW_VERTICES,
              PORTAL_MEMBRANE_TRIPLE_ROW_VERTICES,
              0);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adPortalMembraneTripleRowTriangles);
    gSPVertex(g_pGraphicsCommandWriteCursor++,
              vertices + 7 * PORTAL_MEMBRANE_ROW_VERTICES,
              PORTAL_MEMBRANE_DOUBLE_ROW_VERTICES,
              0);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adPortalMembraneContinuingRowsTriangles);
    gSPVertex(g_pGraphicsCommandWriteCursor++,
              vertices + 9 * PORTAL_MEMBRANE_ROW_VERTICES,
              PORTAL_MEMBRANE_ROW_VERTICES,
              PORTAL_MEMBRANE_CACHED_FIRST_ROW);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adPortalMembraneFinalRowTriangles);
}
