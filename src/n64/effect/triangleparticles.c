#include "n64/effect/triangleparticles.h"

/* Quarter-scale texture commands require four times the RSP five-fractional-bit coordinates. */
enum {
    TRIANGLE_TEXTURE_WIDTH = 32,
    TRIANGLE_TEXTURE_COORDINATE_UNIT = 128,
    TRIANGLE_TEXTURE_EDGE = TRIANGLE_TEXTURE_COORDINATE_UNIT / 2,
    TRIANGLE_TEXTURE_CENTER = TRIANGLE_TEXTURE_WIDTH * TRIANGLE_TEXTURE_COORDINATE_UNIT / 2,
    TRIANGLE_TEXTURE_FAR_EDGE = TRIANGLE_TEXTURE_WIDTH * TRIANGLE_TEXTURE_COORDINATE_UNIT -
        TRIANGLE_TEXTURE_EDGE
};

void RenderRacerTriangleParticles(RacerCameraState *camera,
                                  RacerTriangleParticleEmitter *emitter,
                                  s32 bank) {
    f32 orientation[4][4];
    f32 translation[4][4];
    f32 relative[3];
    f32 point[3];
    f32 transformed[3];
    f32 up[3];
    RacerPhysicsStateCandidate *racer = emitter->racer;
    s32 textureS[3] = {TRIANGLE_TEXTURE_CENTER, TRIANGLE_TEXTURE_FAR_EDGE, TRIANGLE_TEXTURE_EDGE};
    s32 textureT[3] = {TRIANGLE_TEXTURE_EDGE, TRIANGLE_TEXTURE_FAR_EDGE, TRIANGLE_TEXTURE_FAR_EDGE};
    Vtx *vertices;
    RacerTriangleParticle *particle;
    s32 i, j;
    s32 angle;

    emitter->displayListStart = g_pAlternateDisplayListCursor;
    if (emitter->activeCount == 0) {
        gSPEndDisplayList(g_pAlternateDisplayListCursor++);
        return;
    }
    vertices = (Vtx *)g_pAlternateDisplayListCursor;
    g_pAlternateDisplayListCursor =
        (Gfx *)(vertices + emitter->activeCount * RACER_TRIANGLE_VERTEX_COUNT);
    emitter->displayListStart = g_pAlternateDisplayListCursor;
    CrossProductWithXAxisFallback(
        racer->trackProbe.path.sampleDirections[racer->trackProbe.path.activeSample],
        racer->trackProbe.path.sampleLateralDirections[racer->trackProbe.path.activeSample],
        up);
    NormalizeVectorComponentsUnchecked(&up[0], &up[1], &up[2]);
    point[0] = 0;
    point[1] = 0;
    point[2] = 0;
    BuildDirectionUpOrientationMatrixF(orientation,
                                       camera->targetPosition[0] - camera->eyePosition[0],
                                       camera->targetPosition[1] - camera->eyePosition[1],
                                       camera->targetPosition[2] - camera->eyePosition[2],
                                       -up[0],
                                       -up[1],
                                       -up[2]);
    BuildTranslationMatrixF(translation,
                            emitter->position[0] - camera->eyePosition[0],
                            emitter->position[1] - camera->eyePosition[1],
                            emitter->position[2] - camera->eyePosition[2]);
    PackFloatMatrixToRspFixed(translation, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bank]);
    gSPMatrix(g_pAlternateDisplayListCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bank],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adRacerTriangleParticleMaterial);
    for (i = 0; i < RACER_TRIANGLE_SLOT_COUNT; i++) {
        if (emitter->particles[i].phase) {
            particle = &emitter->particles[i];
            relative[0] = particle->position[0] - emitter->position[0];
            relative[1] = particle->position[1] - emitter->position[1];
            relative[2] = particle->position[2] - emitter->position[2];
            angle = GenerateBoundedGameRandom(RACER_TRIANGLE_RING_POINTS);
            for (j = 0; j < RACER_TRIANGLE_VERTEX_COUNT; j++) {
                point[0] = g_awRacerTriangleParticleRing[angle][0] * particle->scale;
                point[1] = g_awRacerTriangleParticleRing[angle][1] * particle->scale;
                TransformPointByAffineMatrix(orientation, point, transformed);
                vertices[j].v.ob[0] = (s32)(relative[0] + transformed[0]);
                vertices[j].v.ob[1] = (s32)(relative[1] + transformed[1]);
                vertices[j].v.ob[2] = (s32)(relative[2] + transformed[2]);
                angle += RACER_TRIANGLE_RING_STEP;
                vertices[j].v.tc[0] = textureS[j];
                vertices[j].v.tc[1] = textureT[j];
                angle %= RACER_TRIANGLE_RING_POINTS;
            }
            gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                            0,
                            0,
                            particle->color[0],
                            particle->color[1],
                            particle->color[2],
                            particle->color[3]);
            gSPVertex(g_pAlternateDisplayListCursor++, vertices, RACER_TRIANGLE_VERTEX_COUNT, 0);
            vertices += RACER_TRIANGLE_VERTEX_COUNT;
            gSP1Triangle(g_pAlternateDisplayListCursor++, 0, 1, 2, 0);
        }
    }
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
}
