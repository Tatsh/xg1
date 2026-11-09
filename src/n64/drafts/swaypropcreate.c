#include "n64/drafts/swaypropcreate.h"

#include "common/vector.h"
#include "n64/drafts/pathresolve.h"
#include "n64/drafts/racerreset.h"
#include "n64/drafts/sceneobjectload.h"
#include "n64/drafts/swaypropupdate.h"
#include "n64/sceneallocation.h"

typedef struct {
    f32 values[3];
} SwayPropVector;

s32 CreateSwayingTrackProp(const RaceMarkerSceneRecordCandidate *record, s32 swayEnabled) {
    SwayingTrackPropCandidate *object;
    TrackPathProbeCandidate probe;
    f32 up[3];
    f32 direction[3];

    if (g_nRaceLocalPlayerCount >= SWAY_PROP_CREATE_PLAYER_LIMIT) {
        return SWAY_PROP_PLACEMENT_BYTES;
    }
    object = AllocateSceneObject(sizeof(SwayingTrackPropCandidate));
    if (!object) {
        return SWAY_PROP_PLACEMENT_BYTES;
    }
    object->renderable.scene.update = (SceneObjectUpdate *)UpdateSwayingTrackProp;
    object->renderable.scene.render = (SceneObjectRender *)RenderSwayingTrackProp;
    object->phase = g_nSwayPropCreationSequence = (u32)g_nSwayPropCreationSequence + 1;
    object->swayEnabled = swayEnabled;
    object->nearestRacer = 0;
    object->axialOffset = 0;
    object->renderable.position[0] = record->position.values[0];
    object->renderable.position[1] = record->position.values[1];
    object->renderable.position[2] = record->position.values[2];
    probe.nodeIndices[0] = FindClosestTrackPathNode(object->renderable.position[0],
                                                    object->renderable.position[1],
                                                    object->renderable.position[2]);
    probe.nodeIndices[1] = PATH_PROBE_MISSING_NODE;
    *(SwayPropVector *)probe.initialPosition = *(SwayPropVector *)object->renderable.position;
    probe.activeSample = 0;
    probe.progress = 0;
    ResolveTrackPathProbeBranches(&probe, object->renderable.position, up);
    if (swayEnabled) {
        object->axis[0] = record->extent.values[0];
        object->axis[1] = record->extent.values[1];
        object->axis[2] = record->extent.values[2];
        NormalizeVectorComponentsUnchecked(&object->axis[0], &object->axis[1], &object->axis[2]);
        object->axis[0] *= SWAY_PROP_INITIAL_AXIS_SCALE;
        object->axis[1] *= SWAY_PROP_INITIAL_AXIS_SCALE;
        object->axis[2] *= SWAY_PROP_INITIAL_AXIS_SCALE;
    } else {
        object->axis[0] = -up[0];
        object->axis[1] = -up[1];
        object->axis[2] = -up[2];
    }
    direction[0] = probe.sampleDirections[probe.activeSample][0];
    direction[1] = probe.sampleDirections[probe.activeSample][1];
    direction[2] = probe.sampleDirections[probe.activeSample][2];
    CrossProductWithXAxisFallback(object->axis, direction, object->direction);
    object->lighting.a.l.col[0] = object->lighting.a.l.colc[0] = SWAY_PROP_INITIAL_AMBIENT;
    object->lighting.a.l.col[1] = object->lighting.a.l.colc[1] = SWAY_PROP_INITIAL_AMBIENT;
    object->lighting.a.l.col[2] = object->lighting.a.l.colc[2] = SWAY_PROP_INITIAL_AMBIENT;
    object->deflection[0] = 0;
    object->deflection[1] = 0;
    object->deflection[2] = 0;
    object->lighting.l[0].l.col[0] = object->lighting.l[0].l.colc[0] = SWAY_PROP_INITIAL_LIGHT;
    object->lighting.l[0].l.col[1] = object->lighting.l[0].l.colc[1] = SWAY_PROP_INITIAL_LIGHT;
    object->lighting.l[0].l.col[2] = object->lighting.l[0].l.colc[2] = SWAY_PROP_INITIAL_LIGHT;
    object->lighting.l[0].l.dir[0] = (s32)(-up[0] * SWAY_PROP_LIGHT_DIRECTION_SCALE);
    object->lighting.l[0].l.dir[1] = (s32)(-up[1] * SWAY_PROP_LIGHT_DIRECTION_SCALE);
    object->lighting.l[0].l.dir[2] = (s32)(-up[2] * SWAY_PROP_LIGHT_DIRECTION_SCALE);
    if (swayEnabled) {
        if (g_nRaceLocalPlayerCount < SWAY_PROP_FLARE_PLAYER_LIMIT) {
            LoadSceneLensFlareSource(record, LENS_FLARE_GHOSTS_ONLY, 0, 0);
            object->flare = g_pLastAllocatedSceneObject;
        } else {
            object->flare = 0;
        }
        LoadCameraFacingSceneBillboard(record);
        object->billboard = g_pLastAllocatedSceneObject;
    } else {
        object->flare = 0;
        object->billboard = 0;
    }
    return SWAY_PROP_PLACEMENT_BYTES;
}
