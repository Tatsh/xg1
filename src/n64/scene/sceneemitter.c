#include "n64/scene/sceneemitter.h"

#include "n64/graphics/matrix.h"
#include "n64/libultra/include/gu.h"
#include "n64/results/presentation.h"

void RenderEightParticleSceneEmitter(RaceViewportCameraCandidate *camera,
                                     SceneObject *sceneObject,
                                     s32 bufferIndex) {
    EightParticleSceneEmitter *object = (EightParticleSceneEmitter *)sceneObject;
    f32 transform[4][4];
    f32 orientation[4][4];
    s32 i;
    SceneEmitterParticle *particle;
    s32 sineOffset;
    s32 cosineOffset;
    Vtx *vertices;

    object->displayListStart = g_pAlternateDisplayListCursor;
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adSceneEmitterSetup);
    if (g_nSceneEmitterDepthComparison) {
        gDPSetRenderMode(g_pAlternateDisplayListCursor++,
                         GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                         IM_RD | CVG_DST_SAVE | FORCE_BL | Z_CMP | ZMODE_XLU |
                             GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA));
    } else {
        gDPSetRenderMode(g_pAlternateDisplayListCursor++,
                         GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                         IM_RD | CVG_DST_SAVE | FORCE_BL | ZMODE_OPA |
                             GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA));
    }
    if (g_nSceneObjectDetachedAllocation) {
        BuildYRotationMatrixDegrees(orientation, 90.0f);
        BuildXRotationMatrixDegrees(transform, 90.0f);
        MultiplyMatrices4x4AliasSafe(orientation, transform, orientation);
        BuildZRotationMatrixDegrees(transform, 90.0f);
        MultiplyMatrices4x4AliasSafe(orientation, transform, orientation);
        BuildDirectionUpOrientationMatrixF(transform,
                                           object->direction[0],
                                           object->direction[1],
                                           object->direction[2],
                                           object->position[0] - camera->view.eyePosition[0],
                                           object->position[1] - camera->view.eyePosition[1],
                                           object->position[2] - camera->view.eyePosition[2]);
        MultiplyMatrices4x4AliasSafe(orientation, transform, orientation);
    } else {
        BuildDirectionUpOrientationMatrixF(
            orientation,
            camera->view.targetPosition[0] - camera->view.eyePosition[0],
            0,
            camera->view.targetPosition[2] - camera->view.eyePosition[2],
            0,
            1.0f,
            0);
    }
    BuildScaleMatrix4x4(transform, object->scale[0], object->scale[1], object->scale[2]);
    MultiplyMatrices4x4AliasSafe(orientation, transform, orientation);
    CopyMatrixWithAddedTranslation(orientation,
                                   transform,
                                   object->position[0] - camera->view.eyePosition[0],
                                   object->position[1] - camera->view.eyePosition[1],
                                   object->position[2] - camera->view.eyePosition[2]);
    PackFloatMatrixToRspFixed(transform, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
    gSPMatrix(g_pAlternateDisplayListCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    if (object->cachedRenderFrame != g_dwRaceHudRenderFrameCounter) {
        object->cachedRenderFrame = g_dwRaceHudRenderFrameCounter;
        for (i = 0; i < SCENE_EMITTER_PARTICLE_COUNT; i++) {
            particle = &object->particles[i];
            if (particle->phase != SCENE_PARTICLE_WAITING) {
                sineOffset = (sins(particle->angle) * particle->radius) >> SCENE_EMITTER_TRIG_SHIFT;
                cosineOffset =
                    (coss(particle->angle) * particle->radius) >> SCENE_EMITTER_TRIG_SHIFT;
                vertices = particle->vertices[bufferIndex];
                vertices[0].v.ob[0] = particle->position[0] + sineOffset;
                vertices[0].v.ob[1] = particle->position[1] + cosineOffset;
                vertices[0].v.ob[2] = particle->position[2];
                vertices[1].v.ob[0] = particle->position[0] + cosineOffset;
                vertices[1].v.ob[1] = particle->position[1] - sineOffset;
                vertices[1].v.ob[2] = particle->position[2];
                vertices[2].v.ob[0] = particle->position[0] - sineOffset;
                vertices[2].v.ob[1] = particle->position[1] - cosineOffset;
                vertices[2].v.ob[2] = particle->position[2];
                vertices[3].v.ob[0] = particle->position[0] - cosineOffset;
                vertices[3].v.ob[1] = particle->position[1] + sineOffset;
                vertices[3].v.ob[2] = particle->position[2];
                particle->color[0] = InterpolateIntegersFixed12(
                    SCENE_EMITTER_COLOR_MAX, object->targetColor[0], particle->colorWeight);
                particle->color[1] = InterpolateIntegersFixed12(
                    SCENE_EMITTER_COLOR_MAX, object->targetColor[1], particle->colorWeight);
                particle->color[2] = InterpolateIntegersFixed12(
                    SCENE_EMITTER_COLOR_MAX, object->targetColor[2], particle->colorWeight);
            }
        }
    }
    gDPSetTileSize(g_pAlternateDisplayListCursor++,
                   SCENE_EMITTER_SCROLL_TILE,
                   object->textureS,
                   object->textureT,
                   (SCENE_EMITTER_TEXTURE_SIZE - 1) << G_TEXTURE_IMAGE_FRAC,
                   (SCENE_EMITTER_TEXTURE_SIZE - 1) << G_TEXTURE_IMAGE_FRAC);
    for (i = 0; i < SCENE_EMITTER_PARTICLE_COUNT; i++) {
        particle = &object->particles[i];
        if (particle->phase != SCENE_PARTICLE_WAITING) {
            gDPPipeSync(g_pAlternateDisplayListCursor++);
            gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                            0,
                            0,
                            particle->color[0],
                            particle->color[1],
                            particle->color[2],
                            (u8)particle->alpha);
            gSPVertex(g_pAlternateDisplayListCursor++, particle->vertices[bufferIndex], 4, 0);
            gSP2Triangles(g_pAlternateDisplayListCursor++, 0, 1, 2, 0, 0, 2, 3, 0);
        }
    }
    gSPFogPosition(g_pAlternateDisplayListCursor++, camera->fogStart, SCENE_EMITTER_FOG_END);
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
}
