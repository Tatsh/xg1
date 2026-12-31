#include "n64/effect/litparticlecreate.h"

#include "n64/effect/litparticlerender.h"
#include "n64/race/racerreset.h"
#include "n64/scene/sceneallocation.h"
#include "n64/scene/visiblescene.h"
#include "n64/track/pathresolve.h"

enum {
    LIT_PARTICLE_CREATE_PLAYER_LIMIT = 3,
    LIT_PARTICLE_RECORD_BYTES = 32,
    LIT_PARTICLE_AMBIENT_NUMERATOR = 3,
    LIT_PARTICLE_AMBIENT_DENOMINATOR = 8,
    LIT_PARTICLE_CONTINUOUS_EMISSION = 0,
    LIT_PARTICLE_DISABLED_EMISSION = -1,
    LIT_PARTICLE_INITIALLY_VISIBLE = 1
};

typedef struct {
    f32 values[3];
} LitParticleVector;

s32 CreateLitTrackParticleEmitter(LitTrackParticleEmitterRecord *record, s32 initiallyEnabled) {
    LitTrackParticleEmitter *object;
    TrackPathProbeCandidate probe;
    f32 up[3];
    s32 index;

    if (g_nRaceLocalPlayerCount >= LIT_PARTICLE_CREATE_PLAYER_LIMIT) {
        return LIT_PARTICLE_RECORD_BYTES;
    }
    object = AllocateSceneObject(sizeof(LitTrackParticleEmitter));
    if (!object) {
        return LIT_PARTICLE_RECORD_BYTES;
    }
    object->renderable.scene.update = (SceneObjectUpdate *)UpdateLitTrackParticles;
    object->renderable.scene.render = (SceneObjectRender *)RenderLitTrackParticles;
    object->renderable.flags |= VISIBLE_SCENE_IGNORE_CULLING;
    object->renderable.position[0] = record->position[0];
    object->renderable.position[1] = record->position[1];
    object->renderable.position[2] = record->position[2];
    probe.nodeIndices[0] = FindClosestTrackPathNode(object->renderable.position[0],
                                                    object->renderable.position[1],
                                                    object->renderable.position[2]);
    probe.nodeIndices[1] = PATH_PROBE_MISSING_NODE;
    *(LitParticleVector *)probe.initialPosition = *(LitParticleVector *)object->renderable.position;
    probe.activeSample = 0;
    probe.progress = 0;
    ResolveTrackPathProbeBranches(&probe, object->renderable.position, up);
    object->targetVelocity[0] = up[0] * g_flLitParticleTargetVelocityScale;
    object->targetVelocity[1] = up[1] * g_flLitParticleTargetVelocityScale;
    object->targetVelocity[2] = up[2] * g_flLitParticleTargetVelocityScale;
    object->launchVelocity[0] = record->launchVelocity[0] * g_dLitParticleLaunchVelocityScale;
    object->launchVelocity[1] = record->launchVelocity[1] * g_dLitParticleLaunchVelocityScale;
    object->launchVelocity[2] = record->launchVelocity[2] * g_dLitParticleLaunchVelocityScale;
    object->size = (f32)record->size * g_dLitParticleRecordSizeScale;
    object->lighting.a.l.col[0] = object->lighting.a.l.colc[0] =
        record->color[0] * LIT_PARTICLE_AMBIENT_NUMERATOR / LIT_PARTICLE_AMBIENT_DENOMINATOR;
    object->lighting.a.l.col[1] = object->lighting.a.l.colc[1] =
        record->color[1] * LIT_PARTICLE_AMBIENT_NUMERATOR / LIT_PARTICLE_AMBIENT_DENOMINATOR;
    object->lighting.a.l.col[2] = object->lighting.a.l.colc[2] =
        record->color[2] * LIT_PARTICLE_AMBIENT_NUMERATOR / LIT_PARTICLE_AMBIENT_DENOMINATOR;
    object->lighting.l[0].l.col[0] = object->lighting.l[0].l.colc[0] = record->color[0];
    object->lighting.l[0].l.col[1] = object->lighting.l[0].l.colc[1] = record->color[1];
    object->lighting.l[0].l.col[2] = object->lighting.l[0].l.colc[2] = record->color[2];
    object->lighting.l[0].l.dir[0] = (s32)(-up[0] * g_flLitParticleLightDirectionScale);
    object->lighting.l[0].l.dir[1] = (s32)(-up[1] * g_flLitParticleLightDirectionScale);
    object->lighting.l[0].l.dir[2] = (s32)(-up[2] * g_flLitParticleLightDirectionScale);
    if (initiallyEnabled) {
        object->emissionFrames = LIT_PARTICLE_CONTINUOUS_EMISSION;
    } else {
        object->emissionFrames = LIT_PARTICLE_DISABLED_EMISSION;
    }
    for (index = 0; index < LIT_PARTICLE_COUNT; index++) {
        object->particles[index].age = 0;
        object->particles[index].wasVisible = LIT_PARTICLE_INITIALLY_VISIBLE;
    }
    return LIT_PARTICLE_RECORD_BYTES;
}
