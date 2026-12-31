#include "n64/weapon/pooledshots.h"

void RenderPooledRacerShots(WeaponRenderCameraCandidate *camera, s32 bufferIndex) {
    f32 transform[4][4];
    f32 orientation[4][4];
    f32 rotated[4][4];
    f32 relative[3];
    f32 viewDirection[3];
    s16 impactCounts[RACER_SHOT_IMPACT_STAGES] = {0};
    s16 pendingTextures[RACER_SHOT_IMPACT_TEXTURES] = {0};
    s32 i, stage;
    s32 outside;
    s32 anyImpact;
    s32 cullRange;

    cullRange = camera->farClipDistance + RACER_SHOT_CULL_MARGIN;
    viewDirection[0] = camera->view.targetPosition[0] - camera->view.eyePosition[0];
    viewDirection[1] = camera->view.targetPosition[1] - camera->view.eyePosition[1];
    viewDirection[2] = camera->view.targetPosition[2] - camera->view.eyePosition[2];
    if (g_sRacerShotPool.activeCount) {
        BuildDirectionUpOrientationMatrixF(
            orientation,
            camera->view.targetPosition[0] - camera->view.eyePosition[0],
            camera->view.targetPosition[1] - camera->view.eyePosition[1],
            camera->view.targetPosition[2] - camera->view.eyePosition[2],
            camera->view.upVector[0],
            camera->view.upVector[1],
            camera->view.upVector[2]);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adRacerShotBaseSetup);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adRacerShotLargeMeshSetup);
        for (i = 0; i < RACER_SHOT_CAPACITY; ++i) {
            if (g_sRacerShotPool.states[i] == RACER_SHOT_FLYING &&
                g_sRacerShotPool.meshKinds[i] == RACER_SHOT_LARGE_QUAD) {
                relative[0] = camera->view.eyePosition[0] - g_sRacerShotPool.positions[i][0];
                relative[1] = camera->view.eyePosition[1] - g_sRacerShotPool.positions[i][1];
                relative[2] = camera->view.eyePosition[2] - g_sRacerShotPool.positions[i][2];
                outside = 0;
                if (relative[0] > cullRange || relative[0] < -cullRange ||
                    relative[1] > cullRange || relative[1] < -cullRange ||
                    relative[2] > cullRange || relative[2] < -cullRange) {
                    outside = 1;
                }
                if (!outside && (f64)DotProduct3(relative, viewDirection) < 0.0) {
                    CopyMatrixWithAddedTranslation(
                        orientation,
                        transform,
                        g_sRacerShotPool.positions[i][0] - camera->view.eyePosition[0],
                        g_sRacerShotPool.positions[i][1] - camera->view.eyePosition[1],
                        g_sRacerShotPool.positions[i][2] - camera->view.eyePosition[2]);
                    PackFloatMatrixToRspFixed(
                        transform, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                    gSPMatrix(g_pGraphicsCommandWriteCursor++,
                              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adRacerShotLargeMesh);
                }
            }
        }
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adRacerShotSmallMeshSetup);
        for (i = 0; i < RACER_SHOT_CAPACITY; ++i) {
            if (g_sRacerShotPool.states[i] == RACER_SHOT_FLYING &&
                g_sRacerShotPool.meshKinds[i] == RACER_SHOT_SMALL_QUAD) {
                relative[0] = camera->view.eyePosition[0] - g_sRacerShotPool.positions[i][0];
                relative[1] = camera->view.eyePosition[1] - g_sRacerShotPool.positions[i][1];
                relative[2] = camera->view.eyePosition[2] - g_sRacerShotPool.positions[i][2];
                outside = 0;
                if (relative[0] > cullRange || relative[0] < -cullRange ||
                    relative[1] > cullRange || relative[1] < -cullRange ||
                    relative[2] > cullRange || relative[2] < -cullRange) {
                    outside = 1;
                }
                if (!outside && (f64)DotProduct3(relative, viewDirection) < 0.0) {
                    CopyMatrixWithAddedTranslation(
                        orientation,
                        transform,
                        g_sRacerShotPool.positions[i][0] - camera->view.eyePosition[0],
                        g_sRacerShotPool.positions[i][1] - camera->view.eyePosition[1],
                        g_sRacerShotPool.positions[i][2] - camera->view.eyePosition[2]);
                    PackFloatMatrixToRspFixed(
                        transform, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                    gSPMatrix(g_pGraphicsCommandWriteCursor++,
                              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adRacerShotSmallMesh);
                }
            }
        }
    }
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adRacerBeamSetup);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++, 0, 0, 255, 0, 0, RACER_BEAM_ALPHA);
    for (i = 0; i < RACER_BEAM_CAPACITY; ++i) {
        if (g_sRacerBeamPool.states[i] == RACER_SHOT_FLYING) {
            relative[0] =
                camera->view.eyePosition[0] - g_sRacerBeamPool.owners[i]->chassisEndpoints[0][0];
            relative[1] =
                camera->view.eyePosition[1] - g_sRacerBeamPool.owners[i]->chassisEndpoints[0][1];
            relative[2] =
                camera->view.eyePosition[2] - g_sRacerBeamPool.owners[i]->chassisEndpoints[0][2];
            outside = 0;
            if (relative[0] > cullRange || relative[0] < -cullRange) {
                outside = 1;
            }
            if (relative[1] > cullRange || relative[1] < -cullRange) {
                outside = 1;
            }
            if (relative[2] > cullRange || relative[2] < -cullRange) {
                outside = 1;
            }
            if (!outside) {
                BuildDirectionUpOrientationMatrixF(transform,
                                                   g_sRacerBeamPool.directions[i][0],
                                                   g_sRacerBeamPool.directions[i][1],
                                                   g_sRacerBeamPool.directions[i][2],
                                                   g_sRacerBeamPool.owners[i]->upVector[0],
                                                   g_sRacerBeamPool.owners[i]->upVector[1],
                                                   g_sRacerBeamPool.owners[i]->upVector[2]);
                BuildScaleMatrix4x4(orientation, 1.0f, 1.0f, g_sRacerBeamPool.lengths[i]);
                MultiplyMatrices4x4AliasSafe(orientation, transform, orientation);
                CopyMatrixWithAddedTranslation(orientation,
                                               transform,
                                               g_sRacerBeamPool.owners[i]->chassisEndpoints[0][0] -
                                                   camera->view.eyePosition[0],
                                               g_sRacerBeamPool.owners[i]->chassisEndpoints[0][1] -
                                                   camera->view.eyePosition[1],
                                               g_sRacerBeamPool.owners[i]->chassisEndpoints[0][2] -
                                                   camera->view.eyePosition[2]);
                PackFloatMatrixToRspFixed(transform,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(g_pGraphicsCommandWriteCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adRacerBeamMesh);
            }
        }
    }
    anyImpact = 0;
    for (i = 0; i < RACER_SHOT_CAPACITY; ++i) {
        if (g_sRacerShotPool.states[i] == RACER_SHOT_IMPACT) {
            ++impactCounts[g_sRacerShotPool.remainingTicks[i]];
            pendingTextures[g_abRacerShotImpactTextureGroups[g_sRacerShotPool.remainingTicks[i]]] =
                1;
            anyImpact = 1;
        }
    }
    if (anyImpact) {
        BuildDirectionUpOrientationMatrixF(
            transform,
            camera->view.eyePosition[0] - camera->view.targetPosition[0],
            camera->view.eyePosition[1] - camera->view.targetPosition[1],
            camera->view.eyePosition[2] - camera->view.targetPosition[2],
            camera->view.upVector[0],
            camera->view.upVector[1],
            camera->view.upVector[2]);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adRacerShotImpactSetup);
        gSPTexture(g_pGraphicsCommandWriteCursor++,
                   RACER_SHOT_TEXTURE_SCALE,
                   RACER_SHOT_TEXTURE_SCALE,
                   0,
                   G_TX_RENDERTILE,
                   G_ON);
        for (stage = RACER_SHOT_IMPACT_STAGES - 1; stage >= 0; --stage) {
            if (impactCounts[stage]) {
                if (pendingTextures[g_abRacerShotImpactTextureGroups[stage]]) {
                    gSPDisplayList(
                        g_pGraphicsCommandWriteCursor++,
                        g_apRacerShotImpactTextureSetup[g_abRacerShotImpactTextureGroups[stage]]);
                    pendingTextures[g_abRacerShotImpactTextureGroups[stage]] = 0;
                }
                gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                                0,
                                0,
                                255,
                                0,
                                0,
                                g_abRacerShotImpactAlpha[stage]);
                BuildZRotationMatrixDegrees(
                    orientation, GenerateBoundedGameRandom(RACER_SHOT_FULL_TURN_DEGREES));
                MultiplyMatrices4x4AliasSafe(orientation, transform, rotated);
                for (i = 0; i < RACER_SHOT_CAPACITY; ++i) {
                    if (g_sRacerShotPool.states[i] == RACER_SHOT_IMPACT &&
                        g_sRacerShotPool.remainingTicks[i] == stage) {
                        relative[0] =
                            camera->view.eyePosition[0] - g_sRacerShotPool.positions[i][0];
                        relative[1] =
                            camera->view.eyePosition[1] - g_sRacerShotPool.positions[i][1];
                        relative[2] =
                            camera->view.eyePosition[2] - g_sRacerShotPool.positions[i][2];
                        outside = 0;
                        if (relative[0] > cullRange || relative[0] < -cullRange) {
                            outside = 1;
                        }
                        if (relative[1] > cullRange || relative[1] < -cullRange) {
                            outside = 1;
                        }
                        if (relative[2] > cullRange || relative[2] < -cullRange) {
                            outside = 1;
                        }
                        if (!outside && (f64)DotProduct3(relative, viewDirection) < 0.0) {
                            CopyMatrixWithAddedTranslation(
                                rotated,
                                orientation,
                                g_sRacerShotPool.positions[i][0] - camera->view.eyePosition[0],
                                g_sRacerShotPool.positions[i][1] - camera->view.eyePosition[1],
                                g_sRacerShotPool.positions[i][2] - camera->view.eyePosition[2]);
                            PackFloatMatrixToRspFixed(
                                orientation,
                                &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                            gSPDisplayList(g_pGraphicsCommandWriteCursor++,
                                           g_apRacerShotImpactMeshes[stage]);
                        }
                    }
                }
            }
        }
    }
}
