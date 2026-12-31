#include "n64/pickup/scorepickupinit.h"

#include "common/vector.h"
#include "n64/race/racerreset.h"
#include "n64/track/pathresolve.h"
#include "n64/weapon/weaponupdate.h"

typedef struct {
    f32 components[3];
} PickupPlacementVector;

void InitializeScorePickupPlacement(ScorePickupState *state,
                                    f32 position[3],
                                    s32 offsetX,
                                    s32 offsetY,
                                    s32 offsetZ,
                                    WavingArtworkPanel *artwork) {
    struct {
        f32 start[4];
        f32 up[4];
        TrackPathProbeCandidate probe;
    } placement;
    PickupPlacementVector *point = (PickupPlacementVector *)position;
    TrackPathProbeCandidate *path;

    state->upVector[0] = 0;
    state->upVector[2] = 0;
    state->upVector[1] = 1.0f;
    point->components[0] += offsetX;
    point->components[1] += offsetY;
    point->components[2] += offsetZ;
    *(PickupPlacementVector *)placement.start = *point;
    point->components[0] -= offsetX * 2;
    point->components[1] -= offsetY * 2;
    point->components[2] -= offsetZ * 2;
    ResolveCurrentTrackSegmentCollision(placement.start, position, state->upVector);
    placement.probe.nodeIndices[0] =
        FindClosestTrackPathNode(position[0], position[1], position[2]);
    placement.probe.nodeIndices[1] = PATH_PROBE_MISSING_NODE;
    *(PickupPlacementVector *)placement.probe.initialPosition = *point;
    placement.probe.activeSample = 0;
    placement.probe.progress = 0;
    ResolveTrackPathProbeBranches(&placement.probe, position, state->upVector);
    path = &placement.probe;
    CrossProductWithXAxisFallback(path->sampleLateralDirections[path->activeSample],
                                  path->sampleDirections[path->activeSample],
                                  placement.up);
    NormalizeVectorComponentsUnchecked(&placement.up[0], &placement.up[1], &placement.up[2]);
    state->upVector[0] = placement.up[0];
    state->upVector[1] = placement.up[1];
    state->upVector[2] = placement.up[2];
    *(PickupPlacementVector *)state->forwardDirection =
        *(PickupPlacementVector *)placement.probe.sampleDirections[placement.probe.activeSample];
    state->artwork = artwork;
    state->phase = SCORE_PICKUP_AVAILABLE;
    state->phaseProgress = 0;
    state->excludedRacer = 0;
    state->exclusionFrames = 0;
}
