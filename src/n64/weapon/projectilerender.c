#include "n64/weapon/projectilerender.h"

void RenderRacerWeaponProjectile(RacerCameraState *camera,
                                 RacerWeaponProjectileCandidate *projectile,
                                 s32 bufferIndex) {
    f32 orientation[4][4];
    f32 world[4][4];
    f32 rotation[4][4];
    f32 direction[3];
    f32 up[3];
    f32 right[3];
    s16 textureCoordinates[PROJECTILE_TRAIL_VERTICES_PER_POINT] = {PROJECTILE_TRAIL_CENTER_T,
                                                                   PROJECTILE_TRAIL_EDGE_T,
                                                                   PROJECTILE_TRAIL_EDGE_T,
                                                                   PROJECTILE_TRAIL_EDGE_T};
    RacerWeaponProjectileCandidate *object;
    s32 point;
    s32 oldestPoint;
    s32 trailIndex;
    s32 side;
    s32 textureS;
    f32 radius;
    f32 radiusStep;
    Vtx *vertices = 0;
    Vtx *center;

    object = projectile;
    if (object->cachedTrailBufferIndex != bufferIndex) {
        vertices = (Vtx *)g_pAlternateDisplayListCursor;
        g_pAlternateDisplayListCursor += PROJECTILE_TRAIL_VERTEX_COUNT * sizeof(Vtx) / sizeof(Gfx);
    }
    object->displayList = g_pAlternateDisplayListCursor;
    if (object->kind != PROJECTILE_EXPIRED) {
        BuildDirectionUpOrientationMatrixF(orientation,
                                           object->velocity.values[0],
                                           object->velocity.values[1],
                                           object->velocity.values[2],
                                           camera->upVector[0],
                                           camera->upVector[1],
                                           camera->upVector[2]);
        CopyMatrixWithAddedTranslation(orientation,
                                       world,
                                       object->position.values[0] - camera->eyePosition[0],
                                       object->position.values[1] - camera->eyePosition[1],
                                       object->position.values[2] - camera->eyePosition[2]);
        PackFloatMatrixToRspFixed(world, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adProjectileModelMaterial);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, object->model);
        direction[0] = camera->targetPosition[0];
        direction[1] = camera->targetPosition[1];
        direction[2] = camera->targetPosition[2];
        up[0] = camera->upVector[0];
        up[1] = camera->upVector[1];
        up[2] = camera->upVector[2];
        CrossProductWithXAxisFallback(direction, up, right);
        NormalizeVectorComponentsOrZero(&right[0], &right[1], &right[2]);
        direction[0] = object->position.values[0] - camera->eyePosition[0];
        direction[1] = object->position.values[2] - camera->eyePosition[1];
        direction[2] = object->position.values[1] - camera->eyePosition[2];
        BuildZRotationMatrixDegrees(rotation,
                                    DotProduct3(right, direction) * PROJECTILE_HALO_ROTATION_SCALE);
        BuildDirectionUpOrientationMatrixF(orientation,
                                           camera->eyePosition[0] - camera->targetPosition[0],
                                           camera->eyePosition[1] - camera->targetPosition[1],
                                           camera->eyePosition[2] - camera->targetPosition[2],
                                           camera->upVector[0],
                                           camera->upVector[1],
                                           camera->upVector[2]);
        gSPDisplayList(g_pAlternateDisplayListCursor++, g_adProjectileTrailSetup);
        /* The original tile includes coordinate 32 on both axes. */
        gDPLoadTextureTile_4b(g_pAlternateDisplayListCursor++,
                              g_abProjectileHaloTexture,
                              G_IM_FMT_I,
                              PROJECTILE_TRAIL_TEXTURE_EXTENT,
                              PROJECTILE_TRAIL_TEXTURE_EXTENT,
                              0,
                              0,
                              PROJECTILE_TRAIL_TEXTURE_EXTENT,
                              PROJECTILE_TRAIL_TEXTURE_EXTENT,
                              0,
                              G_TX_WRAP,
                              G_TX_WRAP,
                              PROJECTILE_TRAIL_TEXTURE_MASK,
                              PROJECTILE_TRAIL_TEXTURE_MASK,
                              0,
                              0);
        CopyMatrixWithAddedTranslation(orientation,
                                       world,
                                       object->position.values[0] - camera->eyePosition[0],
                                       object->position.values[1] - camera->eyePosition[1],
                                       object->position.values[2] - camera->eyePosition[2]);
        MultiplyMatrices4x4AliasSafe(rotation, world, world);
        PackFloatMatrixToRspFixed(world, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
        gSPMatrix(g_pAlternateDisplayListCursor++,
                  &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        GenerateBoundedGameRandom(PROJECTILE_HALO_RANDOM_RANGE);
        gDPSetPrimColor(
            g_pAlternateDisplayListCursor++,
            0,
            0,
            GenerateBoundedGameRandom(PROJECTILE_HALO_RANDOM_RANGE) + PROJECTILE_HALO_COLOR_MINIMUM,
            GenerateBoundedGameRandom(PROJECTILE_HALO_RANDOM_RANGE) + PROJECTILE_HALO_COLOR_MINIMUM,
            GenerateBoundedGameRandom(PROJECTILE_HALO_RANDOM_RANGE) + PROJECTILE_HALO_COLOR_MINIMUM,
            PROJECTILE_RENDER_ALPHA);
        gSPDisplayList(g_pAlternateDisplayListCursor++, g_adProjectileHaloQuad);
    }
    radius = PROJECTILE_TRAIL_INITIAL_RADIUS;
    trailIndex = object->trailWriteIndex;
    radiusStep = object->trailRadiusStep;
    oldestPoint = trailIndex + 1;
    if (oldestPoint >= object->trailPointCount) {
        oldestPoint = 0;
    }
    trailIndex = oldestPoint;
    if (object->cachedTrailBufferIndex != bufferIndex) {
        object->cachedTrailBufferIndex = bufferIndex;
        object->cachedTrailVertices = vertices;
        for (point = 0; point < object->trailPointCount; point++) {
            center = &vertices[point * PROJECTILE_TRAIL_VERTICES_PER_POINT];
            textureS = PROJECTILE_TRAIL_FIRST_S;
            if (point != 0) {
                textureS = PROJECTILE_TRAIL_LAST_S;
                if (point != PROJECTILE_TRAIL_POINT_CAPACITY - 1) {
                    textureS =
                        (PROJECTILE_TRAIL_POINT_CAPACITY - 1 - point) * PROJECTILE_TRAIL_S_STEP;
                }
            }
            direction[0] = object->trailPositions[trailIndex].values[0] -
                           object->trailPositions[oldestPoint].values[0];
            direction[1] = object->trailPositions[trailIndex].values[1] -
                           object->trailPositions[oldestPoint].values[1];
            direction[2] = object->trailPositions[trailIndex].values[2] -
                           object->trailPositions[oldestPoint].values[2];
            center->v.ob[0] = direction[0];
            center->v.ob[1] = direction[1];
            center->v.ob[2] = direction[2];
            center->v.tc[0] = textureS;
            center->v.tc[1] = textureCoordinates[0];
            for (side = 0; side < PROJECTILE_TRAIL_SIDES; side++) {
                vertices[point * PROJECTILE_TRAIL_VERTICES_PER_POINT + side + 1].v.ob[0] =
                    direction[0] + object->trailNormals[side][trailIndex][0] * radius *
                                       PROJECTILE_TRAIL_NORMAL_SCALE;
                vertices[point * PROJECTILE_TRAIL_VERTICES_PER_POINT + side + 1].v.ob[1] =
                    direction[1] + object->trailNormals[side][trailIndex][1] * radius *
                                       PROJECTILE_TRAIL_NORMAL_SCALE;
                vertices[point * PROJECTILE_TRAIL_VERTICES_PER_POINT + side + 1].v.ob[2] =
                    direction[2] + object->trailNormals[side][trailIndex][2] * radius *
                                       PROJECTILE_TRAIL_NORMAL_SCALE;
                vertices[point * PROJECTILE_TRAIL_VERTICES_PER_POINT + side + 1].v.tc[0] = textureS;
                vertices[point * PROJECTILE_TRAIL_VERTICES_PER_POINT + side + 1].v.tc[1] =
                    textureCoordinates[side + 1];
            }
            radius += radiusStep;
            if (radius >= object->trailMaximumRadius) {
                radiusStep = object->trailRadiusRestart;
            }
            trailIndex++;
            if (trailIndex >= object->trailPointCount) {
                trailIndex = 0;
            }
        }
    }
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adProjectileTrailSetup);
    gSPDisplayList(g_pAlternateDisplayListCursor++, object->trailMaterial);
    BuildTranslationMatrixF(orientation,
                            object->trailPositions[oldestPoint].values[0] - camera->eyePosition[0],
                            object->trailPositions[oldestPoint].values[1] - camera->eyePosition[1],
                            object->trailPositions[oldestPoint].values[2] - camera->eyePosition[2]);
    PackFloatMatrixToRspFixed(orientation, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
    gSPMatrix(g_pAlternateDisplayListCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                    0,
                    0,
                    PROJECTILE_RENDER_WHITE,
                    PROJECTILE_RENDER_WHITE,
                    PROJECTILE_RENDER_WHITE,
                    PROJECTILE_RENDER_ALPHA);
    gSPVertex(g_pAlternateDisplayListCursor++,
              object->cachedTrailVertices,
              PROJECTILE_TRAIL_BATCH_VERTICES,
              0);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adProjectileTrailBatchTriangles);
    gSPVertex(g_pAlternateDisplayListCursor++,
              object->cachedTrailVertices + PROJECTILE_TRAIL_BATCH_ADVANCE,
              PROJECTILE_TRAIL_BATCH_VERTICES,
              0);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adProjectileTrailBatchTriangles);
    gSPVertex(g_pAlternateDisplayListCursor++,
              object->cachedTrailVertices + PROJECTILE_TRAIL_BATCH_ADVANCE * 2,
              PROJECTILE_TRAIL_FINAL_VERTICES,
              0);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adProjectileTrailFinalTriangles);
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
}
