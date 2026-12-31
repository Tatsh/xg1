#include "n64/pickup/trackpickupload.h"

#include <stddef.h>

typedef struct {
    f32 values[3];
} PickupLoadVector;

s32 LoadTrackPickup(TrackPickupSceneRecord *entry, ReusableTrackPickupPoolPrefix *pool, s32 slot) {
    PickupLoadVector start, normal;
    TrackPathProbeCandidate path;
    TrackPickupSceneRecord *record = entry;
    s32 i;
    size_t cooldownBase;
    TrackPickupCandidate *object;

    if (record->variantSet != PICKUP_LOAD_BOOST_SET && slot == PICKUP_LOAD_NO_SLOT) {
        if (g_sPhysicsRaceConfiguration.mode == RACE_CONFIGURATION_MULTIPLAYER_SCORE) {
            return CreateTrackScorePickup(record);
        }
        if (!g_nWeaponsEnabled && !g_nFinishDetectionDisabled) {
            return PICKUP_LOAD_RECORD_BYTES;
        }
        if (g_sPhysicsRaceConfiguration.mode == RACE_CONFIGURATION_SOLO_SCORE) {
            return PICKUP_LOAD_RECORD_BYTES;
        }
        if (g_sPhysicsRaceConfiguration.mode == RACE_CONFIGURATION_SOLO_LAPS) {
            return PICKUP_LOAD_RECORD_BYTES;
        }
    }
    object = AllocateSceneObject(sizeof(TrackPickupCandidate));
    if (!object) {
        return PICKUP_LOAD_RECORD_BYTES;
    }
    object->scene.update = (SceneObjectUpdate *)UpdateTrackPickup;
    object->flags = PICKUP_LOAD_ENABLED;
    object->scene.render = (SceneObjectRender *)RenderTrackPickup;
    object->variantSet = record->variantSet;
    object->variantIndex = record->initialVariantIndex;
    object->position[0] = record->position[0];
    object->position[1] = record->position[1];
    object->position[2] = record->position[2];
    object->variantIndex = 0;
    object->angles[0] = TRACK_PICKUP_INITIAL_TILT;
    object->angles[1] = 0;
    object->angles[2] = TRACK_PICKUP_INITIAL_TILT;
    object->angularVelocity[0] = 0;
    object->angularVelocity[1] = 0;
    object->angularVelocity[2] = 0;
    object->variants = g_apTrackPickupVariantSets[object->variantSet];
    object->model =
        g_adWeaponActivationConfigurations[object->variants[object->variantIndex]].displayList;
    object->variantIndex = PICKUP_LOAD_BEFORE_FIRST_VARIANT;
    object->textureScroll = PICKUP_LOAD_INITIAL_SCROLL;
    object->unrecoveredD2 = 0;
    if (record->reusable == PICKUP_LOAD_ENABLED) {
        object->variants = object->localVariants;
        object->localVariants[1] = TRACK_PICKUP_SEQUENCE_END;
        object->reusable = PICKUP_LOAD_ENABLED;
        object->phase = TRACK_PICKUP_DORMANT;
        object->localVariants[0] = 0;
        pool->slots[slot] = object;
    } else {
        object->phase = TRACK_PICKUP_WAITING;
        object->reusable = 0;
    }
    if (g_nFinishDetectionDisabled) {
        object->remainingFrames = GenerateBoundedGameRandom(PICKUP_LOAD_RANDOM_DELAY);
    } else {
        object->remainingFrames = PICKUP_LOAD_DEFAULT_DELAY;
    }
    object->upVector[0] = 0;
    object->upVector[2] = 0;
    object->upVector[1] = PICKUP_LOAD_INITIAL_UP;
    object->position[0] += record->offset[0];
    object->position[1] += record->offset[1];
    object->position[2] += record->offset[2];
    start = *(PickupLoadVector *)object->position;
    object->position[0] -= record->offset[0] * 2;
    object->position[1] -= record->offset[1] * 2;
    object->position[2] -= record->offset[2] * 2;
    ResolveCurrentTrackSegmentCollision(start.values, object->position, object->upVector);
    path.nodeIndices[0] =
        FindClosestTrackPathNode(object->position[0], object->position[1], object->position[2]);
    path.nodeIndices[1] = PATH_PROBE_MISSING_NODE;
    *(PickupLoadVector *)path.initialPosition = *(PickupLoadVector *)object->position;
    path.activeSample = 0;
    path.progress = 0;
    ResolveTrackPathProbeBranches(&path, object->position, object->upVector);
    CrossProductWithXAxisFallback(path.sampleLateralDirections[path.activeSample],
                                  path.sampleDirections[path.activeSample],
                                  normal.values);
    NormalizeVectorComponentsUnchecked(&normal.values[0], &normal.values[1], &normal.values[2]);
    object->trackDirectionY = path.sampleDirections[path.activeSample][1];
    object->upVector[0] = normal.values[0];
    object->upVector[1] = normal.values[1];
    object->upVector[2] = normal.values[2];
    object->orientationTarget[0] =
        object->position[0] + object->upVector[0] * PICKUP_LOAD_ORIENTATION_OFFSET;
    object->orientationTarget[1] =
        object->position[1] + object->upVector[1] * PICKUP_LOAD_ORIENTATION_OFFSET;
    object->orientationTarget[2] =
        object->position[2] + object->upVector[2] * PICKUP_LOAD_ORIENTATION_OFFSET;
    object->trackSideOffset = path.sampleSideOffsets[path.activeSample];
    object->ambient.l.col[2] = object->ambient.l.col[1] = object->ambient.l.col[0] =
        PICKUP_LOAD_AMBIENT;
    object->ambient.l.colc[2] = object->ambient.l.colc[1] = object->ambient.l.colc[0] =
        PICKUP_LOAD_AMBIENT_COPY;
    object->lights[0].l.col[0] = 0;
    object->lights[0].l.col[1] = PICKUP_LOAD_LIGHT_COLOR;
    object->lights[0].l.col[2] = 0;
    object->lights[0].l.colc[0] = 0;
    object->lights[0].l.colc[1] = PICKUP_LOAD_LIGHT_COPY;
    object->lights[0].l.colc[2] = 0;
    object->lights[0].l.dir[0] = object->upVector[0] * PICKUP_LOAD_LIGHT_DIRECTION;
    object->lights[0].l.dir[1] = object->upVector[1] * PICKUP_LOAD_LIGHT_DIRECTION;
    object->lights[0].l.dir[2] = object->upVector[2] * PICKUP_LOAD_LIGHT_DIRECTION;
    object->lights[1].l.col[2] = object->lights[1].l.col[1] = object->lights[1].l.col[0] =
        PICKUP_LOAD_LIGHT_COLOR;
    object->lights[1].l.colc[2] = object->lights[1].l.colc[1] = object->lights[1].l.colc[0] =
        PICKUP_LOAD_LIGHT_COPY;
    object->lights[1].l.dir[0] = object->upVector[0] * PICKUP_LOAD_OPPOSITE_LIGHT_DIRECTION;
    object->lights[1].l.dir[1] = object->upVector[1] * PICKUP_LOAD_OPPOSITE_LIGHT_DIRECTION;
    object->lights[1].l.dir[2] = object->upVector[2] * PICKUP_LOAD_OPPOSITE_LIGHT_DIRECTION;
    object->scale = 0;
    i = TRACK_PICKUP_RACER_CAPACITY - 1;
    cooldownBase = (size_t)object + i;
    while (i >= 0) {
        *(u8 *)(cooldownBase + offsetof(TrackPickupCandidate, racerCooldowns)) = 0;
        i--;
        cooldownBase--;
    }
    object->cachedRenderTick = g_dwRaceHudRenderFrameCounter - 1;
    if (g_nFinishDetectionDisabled) {
        s16 *variant;

        i = 0;
        variant = object->variants;
        for (;;) {
            s16 value = *variant++;
            if (value == TRACK_PICKUP_SEQUENCE_END || value == TRACK_PICKUP_SEQUENCE_RESTART) {
                break;
            }
            i++;
        }
        object->variantCount = i;
        object->variantIndex = GenerateBoundedGameRandom((s16)i);
    }
    return PICKUP_LOAD_RECORD_BYTES;
}
