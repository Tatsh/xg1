#include "n64/scorepickupinit.h"

#include "common/vector.h"
#include "n64/drafts/pathresolve.h"
#include "n64/drafts/racerreset.h"
#include "n64/drafts/weaponupdate.h"

typedef struct {
    f32 components[3];
} PickupPlacementVector;

/* shortcut: Saved bases and scheduling differ; revisit expressions to finish the byte match. */
void InitializeScorePickupPlacement(ScorePickupState *state,
                                    f32 position[3],
                                    s32 offsetX,
                                    s32 offsetY,
                                    s32 offsetZ,
                                    WavingArtworkPanel *artwork) {
    f32 start[3];
    f32 up[3];
    TrackPathProbeCandidate probe;

    state->upVector[0] = 0;
    state->upVector[2] = 0;
    state->upVector[1] = 1.0f;
    position[0] += offsetX;
    position[1] += offsetY;
    position[2] += offsetZ;
    *(PickupPlacementVector *)start = *(PickupPlacementVector *)position;
    position[0] -= offsetX * 2;
    position[1] -= offsetY * 2;
    position[2] -= offsetZ * 2;
    ResolveCurrentTrackSegmentCollision(start, position, state->upVector);
    probe.nodeIndices[0] = FindClosestTrackPathNode(position[0], position[1], position[2]);
    probe.nodeIndices[1] = PATH_PROBE_MISSING_NODE;
    *(PickupPlacementVector *)probe.initialPosition = *(PickupPlacementVector *)position;
    probe.activeSample = 0;
    probe.progress = 0;
    ResolveTrackPathProbeBranches(&probe, position, state->upVector);
    CrossProductWithXAxisFallback(probe.sampleLateralDirections[probe.activeSample],
                                  probe.sampleDirections[probe.activeSample],
                                  up);
    NormalizeVectorComponentsUnchecked(&up[0], &up[1], &up[2]);
    state->upVector[0] = up[0];
    state->upVector[1] = up[1];
    state->upVector[2] = up[2];
    *(PickupPlacementVector *)state->forwardDirection =
        *(PickupPlacementVector *)probe.sampleDirections[probe.activeSample];
    state->artwork = artwork;
    state->phase = SCORE_PICKUP_AVAILABLE;
    state->phaseProgress = 0;
    state->excludedRacer = 0;
    state->exclusionFrames = 0;
}
