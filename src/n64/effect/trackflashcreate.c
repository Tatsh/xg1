#include "n64/effect/trackflashrender.h"
#include "n64/effect/trackflashupdate.h"
#include "n64/race/racerreset.h"
#include "n64/scene/sceneallocation.h"
#include "n64/scene/sceneobjectload.h"
#include "n64/scene/visiblescene.h"
#include "n64/track/pathresolve.h"

typedef struct {
    f32 values[3];
} TrackFlashPosition;

s32 CreateIntermittentTrackFlash(const RaceMarkerSceneRecordCandidate *record) {
    IntermittentTrackFlash *object;
    TrackPathProbeCandidate probe;
    f32 up[3];
    u32 flags;
    RaceMarkerSceneRecordCandidate *source = (RaceMarkerSceneRecordCandidate *)record;

    if (g_nRaceLocalPlayerCount >= TRACK_FLASH_CREATE_PLAYER_LIMIT) {
        return TRACK_FLASH_RECORD_BYTES;
    }
    object = AllocateSceneObject(sizeof(*object));
    if (!object) {
        return TRACK_FLASH_RECORD_BYTES;
    }
    g_nTrackFlashCreationSequence = (u32)g_nTrackFlashCreationSequence + 1;
    flags = object->flags;
    object->identifier = g_nTrackFlashCreationSequence;
    object->scene.update = (SceneObjectUpdate *)UpdateIntermittentTrackFlash;
    object->scene.render = (SceneObjectRender *)RenderIntermittentTrackFlash;
    object->flags = flags | VISIBLE_SCENE_DEFERRED | VISIBLE_SCENE_IGNORE_CULLING;
    object->position[0] = (f32)source->position.values[0];
    object->position[1] = (f32)source->position.values[1];
    object->position[2] = (f32)source->position.values[2];
    probe.nodeIndices[0] =
        FindClosestTrackPathNode(object->position[0], object->position[1], object->position[2]);
    probe.nodeIndices[1] = PATH_PROBE_MISSING_NODE;
    *(TrackFlashPosition *)probe.initialPosition = *(TrackFlashPosition *)object->position;
    probe.activeSample = 0;
    probe.progress = 0;
    ResolveTrackPathProbeBranches(&probe, object->position, up);
    object->upVector[0] = -up[0];
    object->upVector[1] = -up[1];
    object->upVector[2] = -up[2];
    object->remainingPulses = 0;
    object->lastVisibleTick = TRACK_FLASH_UNSEEN_TICK;
    object->lastSequenceTick = TRACK_FLASH_UNSEEN_TICK;
    object->opacity = 0;
    object->decayStep = 0;
    object->reverseFacing = 0;
    object->halfWidth = 0;
    return TRACK_FLASH_RECORD_BYTES;
}
