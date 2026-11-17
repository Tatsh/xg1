#include "n64/drafts/trackportalload.h"

s32 LoadLinkedTrackPortalPair(TrackPortalSceneRecord *record) {
    TrackPortalEndpoint *destination, *source;
    f32 acceleration[3];

    destination = AllocateSceneObject(sizeof(TrackPortalEndpoint));
    if (!destination) {
        return TRACK_PORTAL_RECORD_BYTES;
    }
    destination->scene.update = (SceneObjectUpdate *)UpdateTrackPortalEndpoint;
    destination->scene.render = (SceneObjectRender *)RenderTrackPortalEndpoint;
    destination->position[0] = record->destinationPosition[0];
    destination->position[1] = record->destinationPosition[1];
    destination->position[2] = record->destinationPosition[2];
    InitializePairedLightSets(&destination->transit.lighting);
    InitializeGravityVector(&destination->transit.gravity);
    InitializeTrackPathProbe(
        destination->position, &destination->transit.path, TRACK_PORTAL_FIND_CLOSEST);
    ResolveTrackPathProbeBranches(&destination->transit.path, destination->position, acceleration);
    destination->transit.gravity.acceleration[0] = acceleration[0];
    destination->transit.gravity.acceleration[1] = acceleration[1];
    destination->transit.gravity.acceleration[2] = acceleration[2];
    destination->position[0] =
        destination->transit.path.samplePositions[destination->transit.path.activeSample][0];
    destination->position[1] =
        destination->transit.path.samplePositions[destination->transit.path.activeSample][1];
    destination->position[2] =
        destination->transit.path.samplePositions[destination->transit.path.activeSample][2];
    InterpolateTrackAmbientColorAtPosition(&destination->transit.lighting,
                                           destination->position[0],
                                           destination->position[1],
                                           destination->position[2],
                                           0);
    destination->transit.widthScale =
        (destination->transit.path.sideWidths[0] + destination->transit.path.sideWidths[1]) *
        TRACK_PORTAL_WIDTH_SCALE;
    destination->transit.widthScale *= TRACK_PORTAL_DESTINATION_WIDTH_SCALE;
    destination->transit.membraneVertices[0] = g_apRecoveryPortalMembraneVertices[0];
    destination->transit.membraneVertices[1] = g_apRecoveryPortalMembraneVertices[1];

    source = AllocateSceneObject(sizeof(TrackPortalEndpoint));
    if (!source) {
        return TRACK_PORTAL_RECORD_BYTES;
    }
    source->scene.update = (SceneObjectUpdate *)UpdateTrackPortalEndpoint;
    source->scene.render = (SceneObjectRender *)RenderTrackPortalEndpoint;
    source->position[0] = record->sourcePosition[0];
    source->position[1] = record->sourcePosition[1];
    source->position[2] = record->sourcePosition[2];
    InitializePairedLightSets(&source->transit.lighting);
    InitializeGravityVector(&source->transit.gravity);
    InitializeTrackPathProbe(source->position, &source->transit.path, TRACK_PORTAL_FIND_CLOSEST);
    ResolveTrackPathProbeBranches(&source->transit.path, source->position, acceleration);
    source->transit.gravity.acceleration[0] = acceleration[0];
    source->transit.gravity.acceleration[1] = acceleration[1];
    source->transit.gravity.acceleration[2] = acceleration[2];
    source->position[0] =
        source->transit.path.samplePositions[source->transit.path.activeSample][0];
    source->position[1] =
        source->transit.path.samplePositions[source->transit.path.activeSample][1];
    source->position[2] =
        source->transit.path.samplePositions[source->transit.path.activeSample][2];
    InterpolateTrackAmbientColorAtPosition(&source->transit.lighting,
                                           source->position[0],
                                           source->position[1],
                                           source->position[2],
                                           0);
    source->transit.widthScale =
        (source->transit.path.sideWidths[0] + source->transit.path.sideWidths[1]) *
        TRACK_PORTAL_WIDTH_SCALE;
    source->transit.membraneVertices[0] = destination->transit.membraneVertices[0];
    source->transit.membraneVertices[1] = destination->transit.membraneVertices[1];
    destination->transit.kind = PORTAL_TRACK_DESTINATION;
    destination->transit.paired = &source->transit;
    destination->transit.phase = PORTAL_ACTIVE;
    destination->transit.racer = 0;
    destination->transit.openingWeight = TRACK_PORTAL_INITIAL_OPENING_WEIGHT;
    destination->transit.soundHandle = PORTAL_SOUND_NONE;
    destination->transit.unrecoveredTail[0] = g_dwRaceHudRenderFrameCounter - 1;
    source->transit.paired = &destination->transit;
    source->transit.phase = PORTAL_ACTIVE;
    source->transit.kind = PORTAL_TRACK_SOURCE;
    source->transit.racer = 0;
    source->transit.openingWeight = TRACK_PORTAL_INITIAL_OPENING_WEIGHT;
    source->transit.soundHandle = PORTAL_SOUND_NONE;
    source->transit.unrecoveredTail[0] = g_dwRaceHudRenderFrameCounter - 1;
    return TRACK_PORTAL_RECORD_BYTES;
}
