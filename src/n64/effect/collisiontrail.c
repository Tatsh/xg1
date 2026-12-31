#include "n64/effect/collisiontrail.h"

void RenderRacerCollisionTrail(RacerCameraState *camera,
                               RacerCollisionTrailPrefixCandidate *object,
                               s32 bufferIndex) {
    f32 orientation[4][4];
    f32 rotation[4][4];
    f32 halo[4][4];
    f32 right[3];
    f32 direction[3];
    f32 up[3];
    s16 textureCoordinates[COLLISION_TRAIL_VERTICES_PER_POINT] = {COLLISION_TRAIL_CENTER_T,
                                                                  COLLISION_TRAIL_EDGE_T,
                                                                  COLLISION_TRAIL_EDGE_T,
                                                                  COLLISION_TRAIL_EDGE_T};
    RacerCollisionTrailPrefixCandidate *trail;
    Vtx *vertices = 0;
    Vtx *center;
    f32 radius;
    f32 radiusStep;
    s32 point;
    s32 trailIndex;
    s32 oldestPoint;
    s32 side;
    s32 textureS;

    trail = object;
    if (trail->cachedTrailBufferIndex != bufferIndex) {
        vertices = (Vtx *)g_pAlternateDisplayListCursor;
        g_pAlternateDisplayListCursor += COLLISION_TRAIL_VERTEX_COUNT * sizeof(Vtx) / sizeof(Gfx);
    }
    trail->displayListStart = g_pAlternateDisplayListCursor;
    direction[0] = camera->targetPosition[0];
    direction[1] = camera->targetPosition[1];
    direction[2] = camera->targetPosition[2];
    up[0] = camera->upVector[0];
    up[1] = camera->upVector[1];
    up[2] = camera->upVector[2];
    CrossProductWithXAxisFallback(direction, up, right);
    guNormalize(&right[0], &right[1], &right[2]);
    direction[0] = trail->position[0] - camera->eyePosition[0];
    direction[1] = trail->position[2] - camera->eyePosition[1];
    direction[2] = trail->position[1] - camera->eyePosition[2];
    BuildZRotationMatrixDegrees(
        rotation, DotProduct3(right, direction) * COLLISION_TRAIL_HALO_ROTATION_SCALE);
    CopyMatrixWithAddedTranslation(rotation, halo, 0, 0, COLLISION_TRAIL_HALO_DEPTH_OFFSET);
    BuildDirectionUpOrientationMatrixF(orientation,
                                       camera->eyePosition[0] - camera->targetPosition[0],
                                       camera->eyePosition[1] - camera->targetPosition[1],
                                       camera->eyePosition[2] - camera->targetPosition[2],
                                       camera->upVector[0],
                                       camera->upVector[1],
                                       camera->upVector[2]);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adCollisionTrailSetup);
    gDPSetCombineMode(
        g_pAlternateDisplayListCursor++, COLLISION_TRAIL_CC_HALO, COLLISION_TRAIL_CC_PASS);
    gDPLoadTextureTile_4b(g_pAlternateDisplayListCursor++,
                          g_abProjectileHaloTexture,
                          G_IM_FMT_I,
                          PROJECTILE_TRAIL_TEXTURE_EXTENT,
                          PROJECTILE_TRAIL_TEXTURE_EXTENT,
                          0,
                          0,
                          PROJECTILE_TRAIL_TEXTURE_EXTENT - 1,
                          PROJECTILE_TRAIL_TEXTURE_EXTENT - 1,
                          0,
                          G_TX_WRAP,
                          G_TX_WRAP,
                          PROJECTILE_TRAIL_TEXTURE_MASK,
                          PROJECTILE_TRAIL_TEXTURE_MASK,
                          0,
                          0);
    gSPTexture(g_pAlternateDisplayListCursor++,
               RACER_SHOT_TEXTURE_SCALE,
               RACER_SHOT_TEXTURE_SCALE,
               0,
               G_TX_RENDERTILE,
               G_ON);
    gDPSetTileSize(g_pAlternateDisplayListCursor++,
                   G_TX_RENDERTILE,
                   0,
                   0,
                   COLLISION_TRAIL_HALO_TILE_EXTENT << G_TEXTURE_IMAGE_FRAC,
                   COLLISION_TRAIL_HALO_TILE_EXTENT << G_TEXTURE_IMAGE_FRAC);
    CopyMatrixWithAddedTranslation(orientation,
                                   rotation,
                                   trail->position[0] - camera->eyePosition[0],
                                   trail->position[1] - camera->eyePosition[1],
                                   trail->position[2] - camera->eyePosition[2]);
    MultiplyMatrices4x4AliasSafe(halo, rotation, rotation);
    PackFloatMatrixToRspFixed(rotation, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
    gSPMatrix(g_pAlternateDisplayListCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    GenerateBoundedGameRandom(COLLISION_TRAIL_HALO_RANDOM_RANGE);
    gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                    0,
                    0,
                    GenerateBoundedGameRandom(COLLISION_TRAIL_HALO_RANDOM_RANGE) +
                        COLLISION_TRAIL_HALO_COLOR_MINIMUM,
                    GenerateBoundedGameRandom(COLLISION_TRAIL_HALO_RANDOM_RANGE) +
                        COLLISION_TRAIL_HALO_COLOR_MINIMUM,
                    GenerateBoundedGameRandom(COLLISION_TRAIL_HALO_RANDOM_RANGE) +
                        COLLISION_TRAIL_HALO_COLOR_MINIMUM,
                    COLLISION_TRAIL_HALO_OPACITY);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adRacerShotLargeMesh);
    if (trail->cachedTrailBufferIndex != bufferIndex) {
        radius = COLLISION_TRAIL_INITIAL_RADIUS;
        radiusStep = trail->trailRadiusStep;
        trailIndex = trail->trailWriteIndex;
        trail->cachedTrailBufferIndex = bufferIndex;
        trail->cachedTrailVertices = vertices;
        oldestPoint = trailIndex + 1;
        if (oldestPoint >= trail->trailPointCount) {
            oldestPoint = 0;
        }
        trailIndex = oldestPoint;

        for (point = 0; point < trail->trailPointCount; point++) {
            center = &vertices[point * COLLISION_TRAIL_VERTICES_PER_POINT];
            switch (point) {
            case 0:
                textureS = COLLISION_TRAIL_FIRST_S;
                break;
            case COLLISION_TRAIL_POINT_CAPACITY - 1:
                textureS = COLLISION_TRAIL_LAST_S;
                break;
            default:
                textureS = (COLLISION_TRAIL_POINT_CAPACITY - 1 - point) * COLLISION_TRAIL_S_STEP;
                break;
            }
            center->v.ob[0] = trail->trailPositions[trailIndex][0];
            center->v.ob[1] = trail->trailPositions[trailIndex][1];
            center->v.ob[2] = trail->trailPositions[trailIndex][2];
            center->v.tc[0] = textureS;
            center->v.tc[1] = textureCoordinates[0];
            for (side = 0; side < COLLISION_TRAIL_SIDES; side++) {
                vertices[point * COLLISION_TRAIL_VERTICES_PER_POINT + side + 1].v.ob[0] =
                    trail->trailPositions[trailIndex][0] +
                    trail->trailNormals[side][trailIndex][0] * radius *
                        COLLISION_TRAIL_NORMAL_SCALE;
                vertices[point * COLLISION_TRAIL_VERTICES_PER_POINT + side + 1].v.ob[1] =
                    trail->trailPositions[trailIndex][1] +
                    trail->trailNormals[side][trailIndex][1] * radius *
                        COLLISION_TRAIL_NORMAL_SCALE;
                vertices[point * COLLISION_TRAIL_VERTICES_PER_POINT + side + 1].v.ob[2] =
                    trail->trailPositions[trailIndex][2] +
                    trail->trailNormals[side][trailIndex][2] * radius *
                        COLLISION_TRAIL_NORMAL_SCALE;
                vertices[point * COLLISION_TRAIL_VERTICES_PER_POINT + side + 1].v.tc[0] = textureS;
                vertices[point * COLLISION_TRAIL_VERTICES_PER_POINT + side + 1].v.tc[1] =
                    textureCoordinates[side + 1];
            }
            radius += radiusStep;
            if (radius >= trail->trailMaximumRadius) {
                radiusStep = trail->trailRadiusAfterMaximumStep;
            }
            trailIndex++;
            if (trailIndex >= trail->trailPointCount) {
                trailIndex = 0;
            }
        }
    }
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adCollisionTrailSetup);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adCollisionTrailMaterial);
    BuildTranslationMatrixF(orientation,
                            object->position[0] - camera->eyePosition[0],
                            object->position[1] - camera->eyePosition[1],
                            object->position[2] - camera->eyePosition[2]);
    PackFloatMatrixToRspFixed(orientation, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
    gSPMatrix(g_pAlternateDisplayListCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPVertex(g_pAlternateDisplayListCursor++,
              trail->cachedTrailVertices,
              PROJECTILE_TRAIL_BATCH_VERTICES,
              0);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adProjectileTrailBatchTriangles);
    gSPVertex(g_pAlternateDisplayListCursor++,
              trail->cachedTrailVertices + PROJECTILE_TRAIL_BATCH_ADVANCE,
              PROJECTILE_TRAIL_BATCH_VERTICES,
              0);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adProjectileTrailBatchTriangles);
    gSPVertex(g_pAlternateDisplayListCursor++,
              trail->cachedTrailVertices + PROJECTILE_TRAIL_BATCH_ADVANCE * 2,
              PROJECTILE_TRAIL_FINAL_VERTICES,
              0);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adProjectileTrailFinalTriangles);
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
}
