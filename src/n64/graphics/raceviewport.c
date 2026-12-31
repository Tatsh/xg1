#include "n64/graphics/raceviewportcamera.h"
#include "n64/graphics/screenflash.h"
#include "n64/resource/levelresources.h"
#include "n64/scene/scheduledanimationrender.h"

#define MIN(a, b) ((a) <= (b) ? (a) : (b))
#define MAX(a, b) ((a) <= (b) ? (b) : (a))

void RenderRaceSceneViewport(
    s32 cameraIndex, f32 farClipScale, s32 viewportIndex, f32 fieldOfView, s32 modelDetailMode) {
    f32 translation[4][4];
    f32 orientation[4][4];
    Mtx projection;
    Mtx scale;
    Mtx reflectionMatrix;
    f32 lookDirection[3];
    f32 corner[3];
    f32 bounds[3][2];
    f32 lightDirection[3];
    f32 rotatedLightDirection[3];
    f32 reflectionView[3];
    f32 viewVector[3];
    f32 reflectionSide[3];
    Mtx textureViewMatrix;
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
    f32 upX;
    f32 upY;
    f32 upZ;
    f32 worldScale;
    f32 deltaX;
    f32 deltaY;
    f32 deltaZ;
    RaceViewportRectangleCandidate *viewport;
    RaceViewportTrackObjectCandidate *object;
    RacerPhysicsStateCandidate *racer;
    Gfx *textureTile;
    s32 i;
    s32 drawDistance;
    RacerWeaponControllerCandidate *controller;
    s32 green;
    s32 blue;
    Gfx *detailDisplayList;
    Ambient *ambient;
    Light *light;
    s32 blendWeight;
    s32 red;
    s32 j;
    s32 cornerIndex;
    s32 lightCount;
    s32 objectCount;
    s32 textureFrame;
    s32 textureShift;
    f32 textureDivisor;
    f64 scaledSpeed;
    f32 racerDistance;
    f32 speedFieldOfView;
    f32 cornerDot;
    f32 viewCosine;
    u16 normalization;

    g_nViewportAccumulatedFlashOpacity = 0;
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_NOOP, G_RM_NOOP2);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_FILL);
    red = g_adRaceViewportCameras[cameraIndex].fogColor[0] *
              (VIEWPORT_COLOR_MAXIMUM - g_adRaceViewportCameras[cameraIndex].fogWhiteness) /
              VIEWPORT_COLOR_MAXIMUM +
          g_adRaceViewportCameras[cameraIndex].fogWhiteness;
    green = g_adRaceViewportCameras[cameraIndex].fogColor[1] *
                (VIEWPORT_COLOR_MAXIMUM - g_adRaceViewportCameras[cameraIndex].fogWhiteness) /
                VIEWPORT_COLOR_MAXIMUM +
            g_adRaceViewportCameras[cameraIndex].fogWhiteness;
    blue = g_adRaceViewportCameras[cameraIndex].fogColor[2] *
               (VIEWPORT_COLOR_MAXIMUM - g_adRaceViewportCameras[cameraIndex].fogWhiteness) /
               VIEWPORT_COLOR_MAXIMUM +
           g_adRaceViewportCameras[cameraIndex].fogWhiteness;
    gDPSetFillColor(g_pGraphicsCommandWriteCursor++,
                    (GPACK_RGBA5551(red, green, blue, 1) << 16) |
                        GPACK_RGBA5551(red, green, blue, 1));
    viewport = &g_adRaceViewportRectangles[viewportIndex];
    gDPFillRectangle(g_pGraphicsCommandWriteCursor++,
                     viewport->left,
                     viewport->top,
                     viewport->width - 1 + viewport->left,
                     viewport->height - 1 + viewport->top);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_1CYCLE);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adViewportInitialRenderState);
    scaledSpeed =
        __builtin_sqrtf(g_adRaceViewportCameras[cameraIndex].racer->frameDisplacement[0] *
                            g_adRaceViewportCameras[cameraIndex].racer->frameDisplacement[0] +
                        g_adRaceViewportCameras[cameraIndex].racer->frameDisplacement[1] *
                            g_adRaceViewportCameras[cameraIndex].racer->frameDisplacement[1] +
                        g_adRaceViewportCameras[cameraIndex].racer->frameDisplacement[2] *
                            g_adRaceViewportCameras[cameraIndex].racer->frameDisplacement[2]) *
        VIEWPORT_SPEED_FIELD_OF_VIEW_SCALE;
    speedFieldOfView =
        (f32)(g_adRaceViewportCameras[cameraIndex].speedFieldOfViewScale * scaledSpeed);
    if (g_dwRacerInputOptions & VIEWPORT_OPTION_WIDE_FIELD_OF_VIEW) {
        fieldOfView =
            speedFieldOfView * VIEWPORT_WIDE_SPEED_GAIN + VIEWPORT_WIDE_BASE_FIELD_OF_VIEW;
    } else if (g_dwRacerInputOptions & VIEWPORT_OPTION_FIXED_FIELD_OF_VIEW) {
        fieldOfView = speedFieldOfView + VIEWPORT_FIXED_BASE_FIELD_OF_VIEW;
    } else if (g_dwRacerInputOptions & VIEWPORT_OPTION_REDUCED_SPEED_FIELD_OF_VIEW) {
        fieldOfView += speedFieldOfView * VIEWPORT_REDUCED_SPEED_GAIN;
    } else {
        fieldOfView += speedFieldOfView;
    }
    if (g_dwRacerInputOptions & VIEWPORT_OPTION_INVERT_FIELD_OF_VIEW) {
        fieldOfView = VIEWPORT_INVERTED_FIELD_OF_VIEW_BASE - fieldOfView;
    }
    fieldOfView =
        MAX(MIN(fieldOfView, VIEWPORT_MAXIMUM_FIELD_OF_VIEW), VIEWPORT_MINIMUM_FIELD_OF_VIEW);
    worldScale = VIEWPORT_WORLD_SCALE;
    guScale((u32 *)&scale, worldScale, worldScale, worldScale);
    guPerspective((u32 *)&projection,
                  &normalization,
                  fieldOfView,
                  4.0f / 3.0f,
                  VIEWPORT_NEAR_PLANE,
                  (f32)g_adRaceViewportCameras[cameraIndex].farClipDistance * farClipScale,
                  VIEWPORT_PROJECTION_SCALE);
    gSPPerspNormalize(g_pGraphicsCommandWriteCursor++, normalization);
    guRotate((u32 *)&g_adViewportIdentityMatrix, 0, 0, worldScale, 0);
    gSPFogPosition(g_pGraphicsCommandWriteCursor++,
                   g_adRaceViewportCameras[cameraIndex].fogStart,
                   VIEWPORT_FOG_FAR_POSITION);
    gDPSetFogColor(g_pGraphicsCommandWriteCursor++, red, green, blue, VIEWPORT_COLOR_MAXIMUM);
    gDPSetBlendColor(g_pGraphicsCommandWriteCursor++, 0, 0, 0, 1);
    gDPSetAlphaCompare(g_pGraphicsCommandWriteCursor++, G_AC_NONE);
    gDPSetTextureLUT(g_pGraphicsCommandWriteCursor++, G_TT_RGBA16);
    gSPTexture(g_pGraphicsCommandWriteCursor++,
               VIEWPORT_TEXTURE_HALF_SCALE,
               VIEWPORT_TEXTURE_HALF_SCALE,
               0,
               G_TX_RENDERTILE,
               G_ON);
    guLookAt((u32 *)&g_adViewportUnscaledProjection[g_nViewportMatrixBank],
             0,
             0,
             0,
             g_adRaceViewportCameras[cameraIndex].view.targetPosition[0] -
                 g_adRaceViewportCameras[cameraIndex].view.eyePosition[0],
             g_adRaceViewportCameras[cameraIndex].view.targetPosition[1] -
                 g_adRaceViewportCameras[cameraIndex].view.eyePosition[1],
             g_adRaceViewportCameras[cameraIndex].view.targetPosition[2] -
                 g_adRaceViewportCameras[cameraIndex].view.eyePosition[2],
             g_adRaceViewportCameras[cameraIndex].view.upVector[0],
             g_adRaceViewportCameras[cameraIndex].view.upVector[1],
             g_adRaceViewportCameras[cameraIndex].view.upVector[2]);
    guMtxCatL((u32 *)&g_adViewportUnscaledProjection[g_nViewportMatrixBank],
              (u32 *)&projection,
              (u32 *)&g_adViewportUnscaledProjection[g_nViewportMatrixBank]);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_adViewportUnscaledProjection[g_nViewportMatrixBank],
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_adViewportIdentityMatrix,
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    guLookAt((u32 *)&g_adRaceViewportCameras[cameraIndex].projectedView[g_nViewportMatrixBank],
             0,
             0,
             0,
             g_adRaceViewportCameras[cameraIndex].view.targetPosition[0] -
                 g_adRaceViewportCameras[cameraIndex].view.eyePosition[0],
             g_adRaceViewportCameras[cameraIndex].view.targetPosition[1] -
                 g_adRaceViewportCameras[cameraIndex].view.eyePosition[1],
             g_adRaceViewportCameras[cameraIndex].view.targetPosition[2] -
                 g_adRaceViewportCameras[cameraIndex].view.eyePosition[2],
             g_adRaceViewportCameras[cameraIndex].view.upVector[0],
             g_adRaceViewportCameras[cameraIndex].view.upVector[1],
             g_adRaceViewportCameras[cameraIndex].view.upVector[2]);
    guMtxCatL((u32 *)&g_adRaceViewportCameras[cameraIndex].projectedView[g_nViewportMatrixBank],
              (u32 *)&scale,
              (u32 *)&g_adRaceViewportCameras[cameraIndex].projectedView[g_nViewportMatrixBank]);
    guMtxCatL((u32 *)&g_adRaceViewportCameras[cameraIndex].projectedView[g_nViewportMatrixBank],
              (u32 *)&projection,
              (u32 *)&g_adRaceViewportCameras[cameraIndex].projectedView[g_nViewportMatrixBank]);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_adRaceViewportCameras[cameraIndex].projectedView[g_nViewportMatrixBank],
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    textureTile = g_pViewportFirstTextureTileCommand;
    gDPSetTileSize(textureTile++, 0, 0, (u32)(f32)g_nSimulationTick, 0, 0);
    gDPSetTileSize(
        textureTile, 1, (u32)((f64)(f32)g_nSimulationTick * VIEWPORT_TEXTURE_TICK_SCALE), 0, 0, 0);
    gDPSetTileSize(g_pViewportSecondTextureTileCommand,
                   0,
                   (u32)((f32)g_nSimulationTick + (f32)g_nSimulationTick),
                   0,
                   0,
                   0);
    drawDistance = (s32)((f32)g_adRaceViewportCameras[cameraIndex].farClipDistance * farClipScale);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_adRaceViewportCameras[cameraIndex].projectedView[g_nViewportMatrixBank],
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_adViewportIdentityMatrix,
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adViewportTrackRenderState);
    if (g_dwRacerInputOptions & VIEWPORT_OPTION_FOG_OVERRIDE) {
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, VIEWPORT_FOG_OVERRIDE_RENDER_MODE, 0);
        gDPSetFogColor(
            g_pGraphicsCommandWriteCursor++, green, green, blue, VIEWPORT_FOG_OVERRIDE_OPACITY);
        gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++, G_CULL_FRONT | G_CULL_BACK);
    } else if (g_dwRacerInputOptions & VIEWPORT_OPTION_POINT_FILTER) {
        gDPSetTextureFilter(g_pGraphicsCommandWriteCursor++, G_TF_POINT);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, VIEWPORT_POINT_FILTER_RENDER_MODE, 0);
    }
    object = g_pLevelRuntime->objects;
    objectCount = g_pLevelRuntime->objectCount;
    lookDirection[0] = g_adRaceViewportCameras[cameraIndex].view.targetPosition[0] -
                       g_adRaceViewportCameras[cameraIndex].view.eyePosition[0];
    lookDirection[1] = g_adRaceViewportCameras[cameraIndex].view.targetPosition[1] -
                       g_adRaceViewportCameras[cameraIndex].view.eyePosition[1];
    lookDirection[2] = g_adRaceViewportCameras[cameraIndex].view.targetPosition[2] -
                       g_adRaceViewportCameras[cameraIndex].view.eyePosition[2];
    viewCosine = cosf(fieldOfView * VIEWPORT_HALF_FIELD_OF_VIEW);
    for (i = 0; i < objectCount; ++i, ++object) {
        if ((f32)object->minimum[0] - g_adRaceViewportCameras[cameraIndex].view.eyePosition[0] <
                (f32)drawDistance &&
            (f32)object->minimum[1] - g_adRaceViewportCameras[cameraIndex].view.eyePosition[1] <
                (f32)drawDistance &&
            (f32)object->minimum[2] - g_adRaceViewportCameras[cameraIndex].view.eyePosition[2] <
                (f32)drawDistance &&
            (f32)object->maximum[0] - g_adRaceViewportCameras[cameraIndex].view.eyePosition[0] >
                (f32)-drawDistance &&
            (f32)object->maximum[1] - g_adRaceViewportCameras[cameraIndex].view.eyePosition[1] >
                (f32)-drawDistance &&
            (f32)object->maximum[2] - g_adRaceViewportCameras[cameraIndex].view.eyePosition[2] >
                (f32)-drawDistance) {
            bounds[0][0] =
                (f32)object->minimum[0] - g_adRaceViewportCameras[cameraIndex].view.eyePosition[0];
            bounds[0][1] =
                (f32)object->maximum[0] - g_adRaceViewportCameras[cameraIndex].view.eyePosition[0];
            bounds[1][0] =
                (f32)object->minimum[1] - g_adRaceViewportCameras[cameraIndex].view.eyePosition[1];
            bounds[1][1] =
                (f32)object->maximum[1] - g_adRaceViewportCameras[cameraIndex].view.eyePosition[1];
            bounds[2][0] =
                (f32)object->minimum[2] - g_adRaceViewportCameras[cameraIndex].view.eyePosition[2];
            bounds[2][1] =
                (f32)object->maximum[2] - g_adRaceViewportCameras[cameraIndex].view.eyePosition[2];
            for (cornerIndex = 0; cornerIndex < VIEWPORT_TRACK_BOUND_CORNERS; ++cornerIndex) {
                corner[0] = bounds[0][cornerIndex & 1];
                corner[1] = bounds[1][(cornerIndex >> 1) & 1];
                corner[2] = bounds[2][(cornerIndex >> 2) & 1];
                cornerDot = DotProduct3(lookDirection, corner);
                if (cornerDot >= viewCosine) {
                    break;
                }
            }
            if (cornerDot >= viewCosine) {
                BuildTranslationMatrixF(
                    translation,
                    (f32)object->origin[0] -
                        g_adRaceViewportCameras[cameraIndex].view.eyePosition[0],
                    (f32)object->origin[1] -
                        g_adRaceViewportCameras[cameraIndex].view.eyePosition[1],
                    (f32)object->origin[2] -
                        g_adRaceViewportCameras[cameraIndex].view.eyePosition[2]);
                PackFloatMatrixToRspFixed(
                    translation, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][g_nViewportMatrixBank]);
                gSPMatrix(g_pGraphicsCommandWriteCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][g_nViewportMatrixBank],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gSPDisplayList(g_pGraphicsCommandWriteCursor++, object->displayList);
                ++g_nSceneMatrixCount;
            }
        }
    }
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    if (!(g_dwRacerInputOptions & VIEWPORT_OPTION_HIDE_RACERS)) {
        for (i = 0; i < g_nCollisionRacerLimit; ++i) {
            racer = &g_adRacerPhysicsStates[i];
            if (racer == g_adRaceViewportCameras[cameraIndex].racer) {
                switch (modelDetailMode) {
                case 0:
                case 1:
                case 2:
                    detailDisplayList = racer->pModelRoot->rearHighDetailDisplayList;
                    break;
                case 3:
                    detailDisplayList = racer->pModelRoot->rearLowDetailDisplayList;
                    break;
                }
            } else {
                switch (modelDetailMode) {
                case 0:
                    detailDisplayList = racer->pModelRoot->rearHighDetailDisplayList;
                    break;
                case 1:
                case 2:
                case 3:
                    detailDisplayList = racer->pModelRoot->rearLowDetailDisplayList;
                    break;
                }
            }
            switch (racer->controlMode) {
            case VIEWPORT_STANDARD_RACER_MODE:
            case VIEWPORT_SECONDARY_RACER_MODE:
                deltaX = g_adRacerPhysicsStates[i].chassisEndpoints[0][0] -
                         g_adRaceViewportCameras[cameraIndex].view.eyePosition[0];
                deltaY = racer->chassisEndpoints[0][1] -
                         g_adRaceViewportCameras[cameraIndex].view.eyePosition[1];
                deltaZ = racer->chassisEndpoints[0][2] -
                         g_adRaceViewportCameras[cameraIndex].view.eyePosition[2];
                racerDistance =
                    __builtin_sqrtf(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);
                if (!(racerDistance < (f32)drawDistance)) {
                    break;
                }
                if (racer == g_adRaceViewportCameras[cameraIndex].racer &&
                    racer->cameraMode == VIEWPORT_FIRST_PERSON_CAMERA_MODE) {
                    break;
                }
                offsetX = racer->modelHeightOffset[0] * racer->pModelRoot->rearRenderHeight;
                offsetY = racer->modelHeightOffset[1] * racer->pModelRoot->rearRenderHeight;
                offsetZ = racer->modelHeightOffset[2] * racer->pModelRoot->rearRenderHeight;
                upX = racer->upVector[0];
                upY = racer->upVector[1];
                upZ = racer->upVector[2];
                BuildDirectionUpOrientationMatrixF(
                    orientation,
                    racer->secondaryChassisPoints[0][0] - racer->secondaryChassisPoints[1][0],
                    racer->secondaryChassisPoints[0][1] - racer->secondaryChassisPoints[1][1],
                    racer->secondaryChassisPoints[0][2] - racer->secondaryChassisPoints[1][2],
                    upX,
                    upY,
                    upZ);
                CopyMatrixWithAddedTranslation(
                    orientation,
                    translation,
                    offsetX + racer->secondaryChassisPoints[1][0] -
                        g_adRaceViewportCameras[cameraIndex].view.eyePosition[0],
                    offsetY + racer->secondaryChassisPoints[1][1] -
                        g_adRaceViewportCameras[cameraIndex].view.eyePosition[1],
                    offsetZ + racer->secondaryChassisPoints[1][2] -
                        g_adRaceViewportCameras[cameraIndex].view.eyePosition[2]);
                PackFloatMatrixToRspFixed(
                    translation, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][g_nViewportMatrixBank]);
                BuildDirectionUpOrientationMatrixF(
                    orientation,
                    racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0],
                    racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1],
                    racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2],
                    upX,
                    upY,
                    upZ);
                CopyMatrixWithAddedTranslation(
                    orientation,
                    translation,
                    offsetX + racer->chassisEndpoints[0][0] -
                        g_adRaceViewportCameras[cameraIndex].view.eyePosition[0],
                    offsetY + racer->chassisEndpoints[0][1] -
                        g_adRaceViewportCameras[cameraIndex].view.eyePosition[1],
                    offsetZ + racer->chassisEndpoints[0][2] -
                        g_adRaceViewportCameras[cameraIndex].view.eyePosition[2]);
                PackFloatMatrixToRspFixed(
                    translation,
                    &g_pSceneMatrixBuffer[g_nSceneMatrixCount + 1][g_nViewportMatrixBank]);
                CopyMatrixWithAddedTranslation(
                    orientation,
                    translation,
                    offsetX + racer->chassisEndpoints[1][0] -
                        g_adRaceViewportCameras[cameraIndex].view.eyePosition[0],
                    offsetY + racer->chassisEndpoints[1][1] -
                        g_adRaceViewportCameras[cameraIndex].view.eyePosition[1],
                    offsetZ + racer->chassisEndpoints[1][2] -
                        g_adRaceViewportCameras[cameraIndex].view.eyePosition[2]);
                PackFloatMatrixToRspFixed(
                    translation,
                    &g_pSceneMatrixBuffer[g_nSceneMatrixCount + 2][g_nViewportMatrixBank]);
                gSPSetGeometryMode(g_pGraphicsCommandWriteCursor++, G_LIGHTING);
                gSPSetLights7(g_pGraphicsCommandWriteCursor++,
                              g_adRacerPhysicsStates[i].lighting.lightSets[g_nViewportMatrixBank]);
                reflectionView[0] = racer->chassisEndpoints[1][0] -
                                    g_adRaceViewportCameras[cameraIndex].view.eyePosition[0];
                reflectionView[1] = racer->chassisEndpoints[1][1] -
                                    g_adRaceViewportCameras[cameraIndex].view.eyePosition[1];
                reflectionView[2] = racer->chassisEndpoints[1][2] -
                                    g_adRaceViewportCameras[cameraIndex].view.eyePosition[2];
                viewVector[0] = g_adRaceViewportCameras[cameraIndex].view.upVector[0];
                viewVector[1] = g_adRaceViewportCameras[cameraIndex].view.upVector[1];
                viewVector[2] = g_adRaceViewportCameras[cameraIndex].view.upVector[2];
                CrossProductWithXAxisFallback(reflectionView, viewVector, reflectionSide);
                guLookAtReflect(
                    &reflectionMatrix,
                    &g_adViewportReflections[g_nViewportReflectionCount][g_nViewportMatrixBank],
                    0,
                    0,
                    0,
                    reflectionSide[0],
                    reflectionSide[1],
                    reflectionSide[2],
                    g_adRaceViewportCameras[cameraIndex].view.upVector[0],
                    g_adRaceViewportCameras[cameraIndex].view.upVector[1],
                    g_adRaceViewportCameras[cameraIndex].view.upVector[2]);
                gSPLookAt(
                    g_pGraphicsCommandWriteCursor++,
                    &g_adViewportReflections[g_nViewportReflectionCount][g_nViewportMatrixBank]);
                ++g_nViewportReflectionCount;
                if (g_dwRacerInputOptions & VIEWPORT_OPTION_ROTATING_MODEL) {
                    guPosition((u32 *)&g_pSceneMatrixBuffer[g_nSceneMatrixCount + 1]
                                                           [g_nViewportMatrixBank],
                               (f32)((f64)-racer->travelPhase * VIEWPORT_MODEL_ROTATION_SCALE),
                               0,
                               0,
                               VIEWPORT_ROTATING_MODEL_SCALE,
                               0,
                               0,
                               0);
                    gSPMatrix(g_pGraphicsCommandWriteCursor++,
                              &g_pSceneMatrixBuffer[g_nSceneMatrixCount][g_nViewportMatrixBank],
                              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                    gSPMatrix(g_pGraphicsCommandWriteCursor++,
                              &g_pSceneMatrixBuffer[g_nSceneMatrixCount + 1][g_nViewportMatrixBank],
                              G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_NOPUSH);
                    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adViewportRotatingModel);
                } else {
                    gSPSegment(g_pGraphicsCommandWriteCursor++, 4, g_pAlternateDisplayListCursor);
                    gSPTexture(g_pAlternateDisplayListCursor++,
                               VIEWPORT_REFLECTION_TEXTURE_SCALE_S,
                               VIEWPORT_REFLECTION_TEXTURE_SCALE_T,
                               0,
                               G_TX_RENDERTILE,
                               G_ON);
                    guLookAt((u32 *)&textureViewMatrix,
                             0,
                             0,
                             0,
                             g_adRaceViewportCameras[cameraIndex].view.targetPosition[0] -
                                 g_adRaceViewportCameras[cameraIndex].view.eyePosition[0],
                             g_adRaceViewportCameras[cameraIndex].view.targetPosition[1] -
                                 g_adRaceViewportCameras[cameraIndex].view.eyePosition[1],
                             g_adRaceViewportCameras[cameraIndex].view.targetPosition[2] -
                                 g_adRaceViewportCameras[cameraIndex].view.eyePosition[2],
                             g_adRaceViewportCameras[cameraIndex].view.upVector[0],
                             g_adRaceViewportCameras[cameraIndex].view.upVector[1],
                             g_adRaceViewportCameras[cameraIndex].view.upVector[2]);
                    guMtxXFML((u32 *)&textureViewMatrix,
                              racer->position[0] -
                                  g_adRaceViewportCameras[cameraIndex].view.eyePosition[0],
                              racer->position[1] -
                                  g_adRaceViewportCameras[cameraIndex].view.eyePosition[1],
                              racer->position[2] -
                                  g_adRaceViewportCameras[cameraIndex].view.eyePosition[2],
                              &viewVector[0],
                              &viewVector[1],
                              &viewVector[2]);
                    gDPSetTileSize(
                        g_pAlternateDisplayListCursor++,
                        G_TX_RENDERTILE,
                        (u32)(-(viewVector[2] +
                                g_adRaceViewportCameras[cameraIndex].textureDepthOffset) *
                              VIEWPORT_DEPTH_TEXTURE_SCALE),
                        0,
                        0,
                        0);
                    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
                    gSPSegment(g_pGraphicsCommandWriteCursor++, 6, g_pAlternateDisplayListCursor);
                    if (racer->pModelRoot->palette != 0) {
                        gDPLoadTLUT_pal16(g_pAlternateDisplayListCursor++,
                                          VIEWPORT_ANIMATED_TEXTURE_PALETTE,
                                          racer->pModelRoot->palette);
                        textureFrame = 0;
                        textureShift = VIEWPORT_SLOW_TEXTURE_SHIFT;
                        textureDivisor = VIEWPORT_SLOW_TEXTURE_DIVISOR;
                        if (racer->travelPhaseStep > VIEWPORT_FIRST_TEXTURE_SPEED) {
                            textureFrame = VIEWPORT_ANIMATED_TEXTURE_FRAME_BYTES;
                        }
                        if (racer->travelPhaseStep > VIEWPORT_SECOND_TEXTURE_SPEED) {
                            textureFrame = VIEWPORT_ANIMATED_TEXTURE_FRAME_BYTES * 2;
                            textureShift = VIEWPORT_MEDIUM_TEXTURE_SHIFT;
                            textureDivisor = VIEWPORT_MEDIUM_TEXTURE_DIVISOR;
                        }
                        if (racer->travelPhaseStep > VIEWPORT_THIRD_TEXTURE_SPEED) {
                            textureFrame = VIEWPORT_ANIMATED_TEXTURE_FRAME_BYTES * 3;
                            textureShift = VIEWPORT_FAST_TEXTURE_SHIFT;
                            textureDivisor = VIEWPORT_FAST_TEXTURE_DIVISOR;
                        }
                        gDPSetTextureImage(g_pAlternateDisplayListCursor++,
                                           G_IM_FMT_RGBA,
                                           G_IM_SIZ_16b,
                                           1,
                                           racer->pModelRoot->animatedTexture + textureFrame);
                        gDPSetTile(g_pAlternateDisplayListCursor++,
                                   G_IM_FMT_RGBA,
                                   G_IM_SIZ_16b,
                                   0,
                                   VIEWPORT_ANIMATED_TEXTURE_TMEM_WORD,
                                   G_TX_LOADTILE,
                                   0,
                                   G_TX_WRAP,
                                   VIEWPORT_ANIMATED_TEXTURE_MASK_T,
                                   0,
                                   G_TX_WRAP,
                                   VIEWPORT_ANIMATED_TEXTURE_MASK_S,
                                   textureShift);
                        gDPLoadSync(g_pAlternateDisplayListCursor++);
                        gDPLoadBlock(g_pAlternateDisplayListCursor++,
                                     G_TX_LOADTILE,
                                     0,
                                     0,
                                     VIEWPORT_ANIMATED_TEXTURE_WIDTH *
                                             VIEWPORT_ANIMATED_TEXTURE_HEIGHT / 4 -
                                         1,
                                     CALC_DXT_4b(VIEWPORT_ANIMATED_TEXTURE_WIDTH));
                        gDPPipeSync(g_pAlternateDisplayListCursor++);
                        gDPSetTile(g_pAlternateDisplayListCursor++,
                                   G_IM_FMT_RGBA,
                                   G_IM_SIZ_4b,
                                   TXL2WORDS_4b(VIEWPORT_ANIMATED_TEXTURE_WIDTH),
                                   VIEWPORT_ANIMATED_TEXTURE_TMEM_WORD,
                                   VIEWPORT_ANIMATED_TEXTURE_TILE,
                                   VIEWPORT_ANIMATED_TEXTURE_PALETTE,
                                   G_TX_WRAP,
                                   VIEWPORT_ANIMATED_TEXTURE_MASK_T,
                                   0,
                                   G_TX_WRAP,
                                   VIEWPORT_ANIMATED_TEXTURE_MASK_S,
                                   textureShift);
                        gDPSetTileSize(
                            g_pAlternateDisplayListCursor++,
                            VIEWPORT_ANIMATED_TEXTURE_TILE,
                            0,
                            0,
                            (VIEWPORT_ANIMATED_TEXTURE_WIDTH - 1) << G_TEXTURE_IMAGE_FRAC,
                            (VIEWPORT_ANIMATED_TEXTURE_HEIGHT - 1) << G_TEXTURE_IMAGE_FRAC);
                        gDPSetTileSize(g_pAlternateDisplayListCursor++,
                                       VIEWPORT_ANIMATED_TEXTURE_TILE,
                                       (u32)(-racer->travelPhase / textureDivisor),
                                       0,
                                       0,
                                       0);
                        gDPSetCombineMode(g_pAlternateDisplayListCursor++,
                                          VIEWPORT_CC_TEXTURE_REFLECTION,
                                          VIEWPORT_CC_REFLECTION_SHADE);
                    }
                    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
                    gSPSegment(g_pGraphicsCommandWriteCursor++, 7, g_pAlternateDisplayListCursor);
                    gDPSetCombineMode(g_pAlternateDisplayListCursor++,
                                      VIEWPORT_CC_TEXTURE_SHADE,
                                      VIEWPORT_CC_COLOR_PASS);
                    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
                    if (racer->transparency != 0) {
                        if (racer->transparency != VIEWPORT_COLOR_MAXIMUM || viewportIndex == i) {
                            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
                            gDPSetRenderMode(g_pGraphicsCommandWriteCursor++,
                                             VIEWPORT_CLOAK_DEPTH_RENDER_MODE,
                                             0);
                            gDPSetCombineMode(g_pGraphicsCommandWriteCursor++,
                                              VIEWPORT_CC_DEPTH_PASS,
                                              VIEWPORT_CC_COLOR_PASS);
                            gSPMatrix(
                                g_pGraphicsCommandWriteCursor++,
                                &g_pSceneMatrixBuffer[g_nSceneMatrixCount][g_nViewportMatrixBank],
                                G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                            gSPDisplayList(g_pGraphicsCommandWriteCursor++,
                                           racer->pModelRoot->secondaryChassisDisplayList);
                            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount + 1]
                                                           [g_nViewportMatrixBank],
                                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                            gSPDisplayList(g_pGraphicsCommandWriteCursor++,
                                           racer->pModelRoot->frontChassisDisplayList);
                            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount + 2]
                                                           [g_nViewportMatrixBank],
                                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                            gSPDisplayList(g_pGraphicsCommandWriteCursor++, detailDisplayList);
                            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
                            gDPSetRenderMode(g_pGraphicsCommandWriteCursor++,
                                             VIEWPORT_CLOAK_COLOR_RENDER_MODE,
                                             0);
                        } else {
                            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
                            gDPSetRenderMode(g_pGraphicsCommandWriteCursor++,
                                             VIEWPORT_OPAQUE_RACER_RENDER_MODE,
                                             0);
                        }
                        if (viewportIndex == i) {
                            lightCount = g_adRacerPhysicsStates[viewportIndex]
                                             .lighting.lightCounts[g_nViewportMatrixBank];
                            if (lightCount == 7) {
                                --lightCount;
                            }
                            controller = g_adRacerPhysicsStates[viewportIndex].weaponController;
                            if (g_adRacerPhysicsStates[viewportIndex].transparency <
                                VIEWPORT_COLOR_MAXIMUM) {
                                blendWeight = (g_adRacerPhysicsStates[viewportIndex].transparency *
                                               VIEWPORT_CLOAK_FIXED_WEIGHT_SCALE) /
                                              VIEWPORT_COLOR_MAXIMUM;
                                ambient = &g_adRacerPhysicsStates[viewportIndex]
                                               .lighting.lightSets[g_nViewportMatrixBank]
                                               .a;
                                ambient->l.col[0] =
                                    InterpolateIntegersFixed12(ambient->l.col[0], 0, blendWeight);
                                ambient->l.col[1] =
                                    InterpolateIntegersFixed12(ambient->l.col[1], 0, blendWeight);
                                ambient->l.col[2] =
                                    InterpolateIntegersFixed12(ambient->l.col[2], 0, blendWeight);
                                ambient->l.colc[0] = ambient->l.col[0];
                                ambient->l.colc[1] = ambient->l.col[1];
                                ambient->l.colc[2] = ambient->l.col[2];
                                for (j = 0; j < lightCount; ++j) {
                                    light = &g_adRacerPhysicsStates[i]
                                                 .lighting.lightSets[g_nViewportMatrixBank]
                                                 .l[j];
                                    light->l.col[0] =
                                        InterpolateIntegersFixed12(light->l.col[0], 0, blendWeight);
                                    light->l.col[1] =
                                        InterpolateIntegersFixed12(light->l.col[1], 0, blendWeight);
                                    light->l.col[2] =
                                        InterpolateIntegersFixed12(light->l.col[2], 0, blendWeight);
                                    light->l.colc[0] = light->l.col[0];
                                    light->l.colc[1] = light->l.col[1];
                                    light->l.colc[2] = light->l.col[2];
                                }
                            } else {
                                lightCount = 0;
                            }
                            light = &g_adRacerPhysicsStates[i]
                                         .lighting.lightSets[g_nViewportMatrixBank]
                                         .l[lightCount];
                            light->l.col[0] = racer->transparency / 2 + VIEWPORT_CLOAK_LIGHT_BASE;
                            light->l.col[1] = light->l.col[0];
                            light->l.col[2] = light->l.col[0];
                            light->l.colc[0] = light->l.col[0];
                            light->l.colc[1] = light->l.col[0];
                            light->l.colc[2] = light->l.col[0];
                            BuildClockwiseEulerZYXRotationMatrix(
                                translation,
                                VIEWPORT_CLOAK_LIGHT_TILT,
                                controller->secondaryTipHingeAngle * 2,
                                0);
                            lightDirection[0] = 0;
                            lightDirection[1] = VIEWPORT_CLOAKING_LIGHT_DIRECTION_SCALE;
                            lightDirection[2] = 0;
                            TransformPointByAffineMatrix(
                                translation, lightDirection, rotatedLightDirection);
                            light->l.dir[0] = (s32)rotatedLightDirection[0];
                            light->l.dir[1] = (s32)rotatedLightDirection[1];
                            light->l.dir[2] = (s32)rotatedLightDirection[2];
                            if (racer->transparency == VIEWPORT_COLOR_MAXIMUM) {
                                ambient = &g_adRacerPhysicsStates[i]
                                               .lighting.lightSets[g_nViewportMatrixBank]
                                               .a;
                                ambient->l.col[0] = 0;
                                ambient->l.col[1] = 0;
                                ambient->l.col[2] = 0;
                                ambient->l.colc[0] = ambient->l.col[0];
                                ambient->l.colc[1] = ambient->l.col[1];
                                ambient->l.colc[2] = ambient->l.col[2];
                                racer->lighting.lightCounts[g_nViewportMatrixBank] = 1;
                                for (j = 1; j < 7; ++j) {
                                    light = &g_adRacerPhysicsStates[i]
                                                 .lighting.lightSets[g_nViewportMatrixBank]
                                                 .l[j];
                                    light->l.col[0] = 0;
                                    light->l.col[1] = 0;
                                    light->l.col[2] = 0;
                                    light->l.colc[0] = light->l.col[0];
                                    light->l.colc[1] = light->l.col[1];
                                    light->l.colc[2] = light->l.col[2];
                                }
                            } else {
                                racer->lighting.lightCounts[g_nViewportMatrixBank] = lightCount + 1;
                            }
                        }
                    } else {
                        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
                        gDPSetRenderMode(
                            g_pGraphicsCommandWriteCursor++, VIEWPORT_OPAQUE_RACER_RENDER_MODE, 0);
                    }
                    if (racer->transparency != VIEWPORT_COLOR_MAXIMUM) {
                        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
                        if (viewportIndex == i) {
                            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                                            0,
                                            0,
                                            0,
                                            0,
                                            0,
                                            VIEWPORT_COLOR_MAXIMUM - racer->transparency / 2);
                        } else {
                            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                                            0,
                                            0,
                                            0,
                                            0,
                                            0,
                                            VIEWPORT_COLOR_MAXIMUM - racer->transparency);
                        }
                        gDPSetCombineMode(g_pGraphicsCommandWriteCursor++,
                                          VIEWPORT_CC_CLOAK_COLOR,
                                          VIEWPORT_CC_COLOR_PASS);
                        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                                  &g_pSceneMatrixBuffer[g_nSceneMatrixCount][g_nViewportMatrixBank],
                                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                        gSPDisplayList(g_pGraphicsCommandWriteCursor++,
                                       racer->pModelRoot->secondaryChassisDisplayList);
                        gSPMatrix(
                            g_pGraphicsCommandWriteCursor++,
                            &g_pSceneMatrixBuffer[g_nSceneMatrixCount + 1][g_nViewportMatrixBank],
                            G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                        gSPDisplayList(g_pGraphicsCommandWriteCursor++,
                                       racer->pModelRoot->frontChassisDisplayList);
                        gSPMatrix(
                            g_pGraphicsCommandWriteCursor++,
                            &g_pSceneMatrixBuffer[g_nSceneMatrixCount + 2][g_nViewportMatrixBank],
                            G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                        gSPDisplayList(g_pGraphicsCommandWriteCursor++, detailDisplayList);
                    }
                    if (racer->transparency == VIEWPORT_COLOR_MAXIMUM && viewportIndex == i) {
                        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
                        gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                                        0,
                                        0,
                                        0,
                                        0,
                                        0,
                                        VIEWPORT_CLOAK_VIEWER_OPACITY);
                        gDPSetCombineMode(g_pGraphicsCommandWriteCursor++,
                                          VIEWPORT_CC_CLOAK_COLOR,
                                          VIEWPORT_CC_COLOR_PASS);
                        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                                  &g_pSceneMatrixBuffer[g_nSceneMatrixCount][g_nViewportMatrixBank],
                                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                        gSPDisplayList(g_pGraphicsCommandWriteCursor++,
                                       racer->pModelRoot->secondaryChassisDisplayList);
                        gSPMatrix(
                            g_pGraphicsCommandWriteCursor++,
                            &g_pSceneMatrixBuffer[g_nSceneMatrixCount + 1][g_nViewportMatrixBank],
                            G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                        gSPDisplayList(g_pGraphicsCommandWriteCursor++,
                                       racer->pModelRoot->frontChassisDisplayList);
                        gSPMatrix(
                            g_pGraphicsCommandWriteCursor++,
                            &g_pSceneMatrixBuffer[g_nSceneMatrixCount + 2][g_nViewportMatrixBank],
                            G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                        gSPDisplayList(g_pGraphicsCommandWriteCursor++, detailDisplayList);
                    }
                }
                g_nSceneMatrixCount += VIEWPORT_MODEL_PART_COUNT;
                if (g_dwRacerInputOptions & VIEWPORT_OPTION_EXTRA_BILLBOARD) {
                    RenderRacerCheatBillboard(racer, &g_adRaceViewportCameras[cameraIndex].view, 1);
                }
                break;
            case VIEWPORT_SIMPLIFIED_RACER_MODE:
                deltaX = g_adRacerPhysicsStates[i].chassisEndpoints[0][0] -
                         g_adRaceViewportCameras[cameraIndex].view.eyePosition[0];
                deltaY = racer->chassisEndpoints[0][1] -
                         g_adRaceViewportCameras[cameraIndex].view.eyePosition[1];
                deltaZ = racer->chassisEndpoints[0][2] -
                         g_adRaceViewportCameras[cameraIndex].view.eyePosition[2];
                racerDistance =
                    __builtin_sqrtf(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);
                if (racerDistance < (f32)drawDistance) {
                    if (g_dwRacerInputOptions & VIEWPORT_OPTION_BILLBOARD_MASK) {
                        RenderRacerCheatBillboard(
                            racer, &g_adRaceViewportCameras[cameraIndex].view, 0);
                    } else {
                        upX = racer->upVector[0];
                        upY = racer->upVector[1];
                        upZ = racer->upVector[2];
                        BuildDirectionUpOrientationMatrixF(orientation,
                                                           racer->secondaryChassisPoints[0][0] -
                                                               racer->secondaryChassisPoints[1][0],
                                                           racer->secondaryChassisPoints[0][1] -
                                                               racer->secondaryChassisPoints[1][1],
                                                           racer->secondaryChassisPoints[0][2] -
                                                               racer->secondaryChassisPoints[1][2],
                                                           upX,
                                                           upY,
                                                           upZ);
                        CopyMatrixWithAddedTranslation(
                            orientation,
                            translation,
                            racer->secondaryChassisPoints[1][0] -
                                g_adRaceViewportCameras[cameraIndex].view.eyePosition[0],
                            racer->secondaryChassisPoints[1][1] -
                                g_adRaceViewportCameras[cameraIndex].view.eyePosition[1],
                            racer->secondaryChassisPoints[1][2] -
                                g_adRaceViewportCameras[cameraIndex].view.eyePosition[2]);
                        PackFloatMatrixToRspFixed(
                            translation,
                            &g_pSceneMatrixBuffer[g_nSceneMatrixCount][g_nViewportMatrixBank]);
                        gSPSetGeometryMode(g_pGraphicsCommandWriteCursor++, G_LIGHTING);
                        gSPSetLights7(
                            g_pGraphicsCommandWriteCursor++,
                            g_adRacerPhysicsStates[i].lighting.lightSets[g_nViewportMatrixBank]);
                        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
                        gDPSetRenderMode(
                            g_pGraphicsCommandWriteCursor++, VIEWPORT_OPAQUE_RACER_RENDER_MODE, 0);
                        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                                  &g_pSceneMatrixBuffer[g_nSceneMatrixCount][g_nViewportMatrixBank],
                                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                        gSPDisplayList(g_pGraphicsCommandWriteCursor++,
                                       racer->pModelRoot->secondaryChassisDisplayList);
                        gSPDisplayList(g_pGraphicsCommandWriteCursor++,
                                       racer->pModelRoot->frontChassisDisplayList);
                        ++g_nSceneMatrixCount;
                    }
                }
                break;
            case 3: /* This mode also skips racer geometry. */
            case RACER_CONTROL_ELIMINATED:
                break;
            }
        }
    }
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    RenderAndActivateScheduledSceneAnimations(&g_adRaceViewportCameras[cameraIndex]);
    RenderVisibleSceneObjects(&g_adRaceViewportCameras[cameraIndex], g_nViewportMatrixBank);
    RenderProjectedRacerLabels(cameraIndex);
    RenderLensFlaresForView(cameraIndex);
    DrawRacerScreenFlash(viewportIndex);
    if (g_nViewportAccumulatedFlashOpacity > 0) {
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_1CYCLE);
        gDPSetColorDither(g_pGraphicsCommandWriteCursor++, G_CD_BAYER);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
        gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
        gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                        0,
                        0,
                        g_bViewportAccumulatedFlashRed,
                        g_bViewportAccumulatedFlashGreen,
                        g_bViewportAccumulatedFlashBlue,
                        g_nViewportAccumulatedFlashOpacity);
        gSPTextureRectangle(g_pGraphicsCommandWriteCursor++,
                            g_adRaceViewportRectangles[cameraIndex].left << G_TEXTURE_IMAGE_FRAC,
                            g_adRaceViewportRectangles[cameraIndex].top << G_TEXTURE_IMAGE_FRAC,
                            (g_adRaceViewportRectangles[cameraIndex].left +
                             g_adRaceViewportRectangles[cameraIndex].width)
                                << G_TEXTURE_IMAGE_FRAC,
                            (g_adRaceViewportRectangles[cameraIndex].top +
                             g_adRaceViewportRectangles[cameraIndex].height)
                                << G_TEXTURE_IMAGE_FRAC,
                            0,
                            0,
                            0,
                            0,
                            0);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_2CYCLE);
    }
}
