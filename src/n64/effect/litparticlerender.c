#include "n64/effect/litparticlerender.h"

#include "common/vector.h"
#include "n64/graphics/raceviewportcamera.h"
#include "n64/libultra/include/gu.h"
#include "n64/scene/swayproprender.h"

void RenderLitTrackParticles(WeaponRenderCameraCandidate *camera,
                             SceneObject *sceneObject,
                             s32 bank) {
    LitTrackParticleEmitter *object = (LitTrackParticleEmitter *)sceneObject;
    f32 forward[3];
    f32 relative[3];
    f32 farClip;
    LitTrackParticle *particle;
    Mtx *matrix;
    s32 index;
    s32 phase;

    farClip = camera->farClipDistance;
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adLitTrackPropSetup);
    gSPNumLights(g_pGraphicsCommandWriteCursor++, LIT_PARTICLE_DIRECTIONAL_LIGHT_COUNT);
    gSPLight(g_pGraphicsCommandWriteCursor++,
             &object->lighting.l[0],
             LIT_PARTICLE_DIRECTIONAL_LIGHT_SLOT);
    gSPLight(g_pGraphicsCommandWriteCursor++, &object->lighting.a, LIT_PARTICLE_AMBIENT_LIGHT_SLOT);
    forward[0] = camera->view.targetPosition[0] - camera->view.eyePosition[0];
    forward[1] = camera->view.targetPosition[1] - camera->view.eyePosition[1];
    forward[2] = camera->view.targetPosition[2] - camera->view.eyePosition[2];
    for (index = 0; index < LIT_PARTICLE_COUNT; index++) {
        particle = &object->particles[index];
        if (particle->age > 0) {
            relative[0] = particle->position[0] - camera->view.eyePosition[0];
            relative[1] = particle->position[1] - camera->view.eyePosition[1];
            relative[2] = particle->position[2] - camera->view.eyePosition[2];
            if (relative[0] * relative[0] + relative[1] * relative[1] + relative[2] * relative[2] <
                    farClip * farClip &&
                DotProduct3(relative, forward) > 0.0) {
                matrix = &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bank];
                phase = (s32)((u32)particle->age * (u32)index);
                guPosition(
                    (u32 *)matrix,
                    (f32)(phase * LIT_PARTICLE_ROLL_RATE),
                    (f32)(phase * LIT_PARTICLE_PITCH_RATE),
                    (f32)(phase * LIT_PARTICLE_YAW_RATE),
                    (f32)(index * LIT_PARTICLE_SLOT_SIZE_STEP + LIT_PARTICLE_INITIAL_SIZE_WEIGHT) *
                        object->size,
                    relative[0],
                    relative[1],
                    relative[2]);
                gSPMatrix(g_pGraphicsCommandWriteCursor++,
                          matrix,
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adViewportRotatingModel);
                particle->wasVisible = 1;
            } else {
                particle->wasVisible = 0;
            }
        }
    }
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
}
