#include "n64/scene/trackparticleload.h"

#include "common/vector.h"
#include "n64/race/racerreset.h"
#include "n64/scene/sceneallocation.h"
#include "n64/scene/visiblescene.h"
#include "n64/track/pathresolve.h"

enum {
    TRACK_PARTICLE_PLAYER_LIMIT = 2,
    TRACK_PARTICLE_RECORD_BYTES = 32,
    TRACK_PARTICLE_RECORD_DIRECTION_FIRST_TRACK = 12,
    TRACK_PARTICLE_INITIAL_VISIBLE_TICK = -65536
};

typedef struct {
    f32 values[3];
} TrackParticleVector;

s32 LoadTrackTwelveParticleEmitter(const RaceMarkerSceneRecordCandidate *record,
                                   s32 alternateAtlas) {
    RaceMarkerSceneRecordCandidate *recordData = (RaceMarkerSceneRecordCandidate *)record;
    AnimatedSpriteParticleEmitter *object;
    TrackPathProbeCandidate probe;
    f32 up[3];
    u32 renderFlags;
    s32 i;

    if (g_nRaceLocalPlayerCount >= TRACK_PARTICLE_PLAYER_LIMIT) {
        return TRACK_PARTICLE_RECORD_BYTES;
    }
    object = AllocateSceneObject(sizeof(*object));
    if (!object) {
        return TRACK_PARTICLE_RECORD_BYTES;
    }
    renderFlags = object->renderFlags;
    object->scene.update = (SceneObjectUpdate *)UpdateAnimatedSpriteParticles;
    object->directional = alternateAtlas;
    object->scene.render = (SceneObjectRender *)RenderAnimatedSpriteParticles;
    object->renderFlags = renderFlags | VISIBLE_SCENE_IGNORE_CULLING;
    object->position[0] = recordData->position.values[0];
    object->position[1] = recordData->position.values[1];
    object->position[2] = recordData->position.values[2];
    probe.nodeIndices[0] =
        FindClosestTrackPathNode(object->position[0], object->position[1], object->position[2]);
    probe.nodeIndices[1] = PATH_PROBE_MISSING_NODE;
    *(TrackParticleVector *)probe.initialPosition = *(TrackParticleVector *)object->position;
    probe.activeSample = 0;
    probe.progress = 0;
    ResolveTrackPathProbeBranches(&probe, object->position, up);
    object->up[0] = -up[0];
    object->up[1] = -up[1];
    object->up[2] = -up[2];
    if (alternateAtlas || g_nLoadedRaceTrackIndex >= TRACK_PARTICLE_RECORD_DIRECTION_FIRST_TRACK) {
        object->direction[0] = recordData->extent.values[0];
        object->direction[1] = recordData->extent.values[1];
        object->direction[2] = recordData->extent.values[2];
        NormalizeVectorComponentsOrZero(
            &object->direction[0], &object->direction[1], &object->direction[2]);
    } else {
        object->direction[0] = -probe.sampleDirections[probe.activeSample][0];
        object->direction[1] = -probe.sampleDirections[probe.activeSample][1];
        object->direction[2] = -probe.sampleDirections[probe.activeSample][2];
    }
    object->lastVisibleTick = TRACK_PARTICLE_INITIAL_VISIBLE_TICK;
    for (i = 0; i < ANIMATED_PARTICLE_COUNT; i++) {
        object->particles[i].age = 0;
        object->particles[i].position[0] = object->position[0];
        object->particles[i].position[1] = object->position[1];
        object->particles[i].position[2] = object->position[2];
        object->particles[i].velocity[0] = 0;
        object->particles[i].velocity[1] = 0;
        object->particles[i].velocity[2] = 0;
        object->particles[i].targetVelocity[0] = 0;
        object->particles[i].targetVelocity[1] = 0;
        object->particles[i].targetVelocity[2] = 0;
    }
    return TRACK_PARTICLE_RECORD_BYTES;
}
