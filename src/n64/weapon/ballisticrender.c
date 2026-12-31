#include "n64/weapon/ballisticrender.h"

void RenderBallisticRacerProjectile(RacerCameraState *camera,
                                    BallisticProjectilePrefix *projectile,
                                    s32 bufferIndex) {
    f32 orientation[4][4];
    f32 world[4][4];
    s16 textureCoordinates[PROJECTILE_TRAIL_VERTICES_PER_POINT] = {PROJECTILE_TRAIL_CENTER_T,
                                                                   PROJECTILE_TRAIL_EDGE_T,
                                                                   PROJECTILE_TRAIL_EDGE_T,
                                                                   PROJECTILE_TRAIL_EDGE_T};
    s32 trailIndex, oldestPoint, point, side, textureS;
    f32 radius, radiusStep;
    Vtx *vertices = 0;
    Vtx *center;
    BallisticProjectilePrefix *object = projectile;

    if (object->phase == BALLISTIC_PROJECTILE_TERMINAL) {
        object->displayList = g_pAlternateDisplayListCursor;
        gSPEndDisplayList(g_pAlternateDisplayListCursor++);
        return;
    }
    if (object->cachedTrailBufferIndex != bufferIndex) {
        vertices = (Vtx *)g_pAlternateDisplayListCursor;
        g_pAlternateDisplayListCursor += PROJECTILE_TRAIL_VERTEX_COUNT * sizeof(Vtx) / sizeof(Gfx);
    }
    object->displayList = g_pAlternateDisplayListCursor;
    BuildScaleMatrix4x4(world, BALLISTIC_MODEL_SCALE, BALLISTIC_MODEL_SCALE, BALLISTIC_MODEL_SCALE);
    BuildXRotationMatrixDegrees(orientation, BALLISTIC_MODEL_X_ROTATION);
    MultiplyMatrices4x4AliasSafe(world, orientation, world);
    BuildDirectionUpOrientationMatrixF(orientation,
                                       object->velocity.values[0],
                                       object->velocity.values[1],
                                       object->velocity.values[2],
                                       object->trailUp.values[0],
                                       object->trailUp.values[1],
                                       object->trailUp.values[2]);
    MultiplyMatrices4x4AliasSafe(world, orientation, world);
    CopyMatrixWithAddedTranslation(world,
                                   orientation,
                                   projectile->position.values[0] - camera->eyePosition[0],
                                   projectile->position.values[1] - camera->eyePosition[1],
                                   projectile->position.values[2] - camera->eyePosition[2]);
    PackFloatMatrixToRspFixed(orientation, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adBallisticProjectileModelSetup);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adWeaponLauncherSlot);
    if (object->cachedTrailBufferIndex != bufferIndex) {
        radius = PROJECTILE_TRAIL_INITIAL_RADIUS;
        radiusStep = object->trailRadiusStep;
        trailIndex = object->trailWriteIndex;
        oldestPoint = trailIndex + 1;
        object->cachedTrailBufferIndex = bufferIndex;
        object->cachedTrailVertices = vertices;
        if (oldestPoint >= object->trailPointCount) {
            oldestPoint = 0;
        }
        trailIndex = oldestPoint;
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
            center->v.ob[0] = object->trailPositions[trailIndex].values[0];
            center->v.ob[1] = object->trailPositions[trailIndex].values[1];
            center->v.ob[2] = object->trailPositions[trailIndex].values[2];
            center->v.tc[0] = textureS;
            center->v.tc[1] = textureCoordinates[0];
            for (side = 0; side < PROJECTILE_TRAIL_SIDES; side++) {
                vertices[point * PROJECTILE_TRAIL_VERTICES_PER_POINT + side + 1].v.ob[0] =
                    object->trailPositions[trailIndex].values[0] +
                    object->trailNormals[side][trailIndex][0] * radius *
                        PROJECTILE_TRAIL_NORMAL_SCALE;
                vertices[point * PROJECTILE_TRAIL_VERTICES_PER_POINT + side + 1].v.ob[1] =
                    object->trailPositions[trailIndex].values[1] +
                    object->trailNormals[side][trailIndex][1] * radius *
                        PROJECTILE_TRAIL_NORMAL_SCALE;
                vertices[point * PROJECTILE_TRAIL_VERTICES_PER_POINT + side + 1].v.ob[2] =
                    object->trailPositions[trailIndex].values[2] +
                    object->trailNormals[side][trailIndex][2] * radius *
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
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adBallisticProjectileTrailSetup);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adBallisticProjectileTrailTextures);
    BuildTranslationMatrixF(orientation,
                            projectile->position.values[0] - camera->eyePosition[0],
                            projectile->position.values[1] - camera->eyePosition[1],
                            projectile->position.values[2] - camera->eyePosition[2]);
    PackFloatMatrixToRspFixed(orientation, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
    gSPMatrix(g_pAlternateDisplayListCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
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
