#include "n64/effect/spriteparticles.h"

void RenderAnimatedSpriteParticles(RaceViewportCameraCandidate *camera,
                                   SceneObject *sceneObject,
                                   s32 bufferIndex) {
    AnimatedSpriteParticleEmitter *object = (AnimatedSpriteParticleEmitter *)sceneObject;
    f32 orientation[4][4];
    f32 translated[4][4];
    f32 forward[3], cameraUp[3], side[3], delta[3];
    f32 upX, upY, upZ;
    f32 farDistance;
    f64 distanceSquared, farSquared;
    AnimatedParticleTexture *texture = &g_sAnimatedParticleTexture;
    AnimatedSpriteParticle *particle;
    s32 i, frame, reverseFacing;

    farDistance = camera->farClipDistance;
    if (object->directional) {
        texture = &g_sDirectionalParticleTexture;
    }
    forward[0] = camera->view.targetPosition[0] - camera->view.eyePosition[0];
    forward[1] = camera->view.targetPosition[1] - camera->view.eyePosition[1];
    forward[2] = camera->view.targetPosition[2] - camera->view.eyePosition[2];
    cameraUp[0] = camera->view.upVector[0];
    cameraUp[1] = camera->view.upVector[1];
    cameraUp[2] = camera->view.upVector[2];
    delta[0] = camera->view.eyePosition[0] - object->position[0];
    delta[1] = camera->view.eyePosition[1] - object->position[1];
    delta[2] = camera->view.eyePosition[2] - object->position[2];
    distanceSquared = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2];
    farSquared = (f64)(farDistance * farDistance);
    if (distanceSquared < farSquared * ANIMATED_PARTICLE_VISIBILITY_RANGE_SQUARED &&
        DotProduct3(delta, forward) < 0.0) {
        if (distanceSquared < farSquared * ANIMATED_PARTICLE_DRAW_RANGE_SQUARED) {
            gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adAnimatedParticleSetup);
            gDPLoadTextureBlock_4b(g_pGraphicsCommandWriteCursor++,
                                   texture->indices,
                                   G_IM_FMT_CI,
                                   ANIMATED_PARTICLE_ATLAS_WIDTH,
                                   ANIMATED_PARTICLE_ATLAS_HEIGHT,
                                   0,
                                   G_TX_CLAMP,
                                   G_TX_CLAMP,
                                   G_TX_NOMASK,
                                   G_TX_NOMASK,
                                   G_TX_NOLOD,
                                   G_TX_NOLOD);
            gDPLoadTLUT_pal16(g_pGraphicsCommandWriteCursor++, 0, texture->palette);
            upX = -camera->racer->trackProbe.path
                       .sampleUpVectors[camera->racer->trackProbe.path.activeSample][0];
            upY = -camera->racer->trackProbe.path
                       .sampleUpVectors[camera->racer->trackProbe.path.activeSample][1];
            upZ = -camera->racer->trackProbe.path
                       .sampleUpVectors[camera->racer->trackProbe.path.activeSample][2];
            if (!object->directional) {
                BuildDirectionUpOrientationMatrixF(
                    orientation, -forward[0], -forward[1], -forward[2], upX, upY, upZ);
            }
            for (i = 0; i < ANIMATED_PARTICLE_COUNT; i++) {
                particle = &object->particles[i];
                if (particle->age > 0) {
                    delta[0] = particle->position[0] - camera->view.eyePosition[0];
                    delta[1] = particle->position[1] - camera->view.eyePosition[1];
                    delta[2] = particle->position[2] - camera->view.eyePosition[2];
                    frame = (particle->age / ANIMATED_PARTICLE_FRAME_TICKS) &
                            (ANIMATED_PARTICLE_FRAMES - 1);
                    if (object->directional) {
                        CrossProductWithXAxisFallback(delta, cameraUp, side);
                        reverseFacing = DotProduct3(side, particle->velocity) < 0.0f;
                        if (reverseFacing) {
                            BuildDirectionUpOrientationMatrixF(
                                orientation, forward[0], forward[1], forward[2], upX, upY, upZ);
                        } else {
                            BuildDirectionUpOrientationMatrixF(
                                orientation, -forward[0], -forward[1], -forward[2], upX, upY, upZ);
                        }
                    }
                    CopyMatrixWithAddedTranslation(
                        orientation, translated, delta[0], delta[1], delta[2]);
                    PackFloatMatrixToRspFixed(
                        translated, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                    gSPMatrix(g_pGraphicsCommandWriteCursor++,
                              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                    gSPVertex(g_pGraphicsCommandWriteCursor++,
                              g_adAnimatedParticleFrames[frame],
                              ANIMATED_PARTICLE_QUAD_VERTICES,
                              0);
                    gSP2Triangles(g_pGraphicsCommandWriteCursor++, 0, 1, 2, 0, 0, 2, 3, 0);
                }
            }
            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        }
        object->lastVisibleTick = g_nSimulationTick;
    }
}
