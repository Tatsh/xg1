#include "n64/track/teleportpair.h"

#include "n64/race/racerphysics.h"
#include "n64/results/presentation.h"
#include "n64/track/portalnormals.h"

void CreateRacerTeleportPortalPair(RacerPhysicsStateCandidate *racer) {
    RacerPortalEndpointPrefix *source;
    RacerPortalEndpointPrefix *destination;
    RacerPortalEndpointPrefix *endpoint;

    endpoint = AllocateCombatEffectSlot(TELEPORT_PORTAL_SOURCE_POOL_KIND);
    if (!endpoint) {
        return;
    }
    endpoint->update = UpdateRacerPortalEndpoint;
    endpoint->render = RenderRacerPortalEndpoint;
    endpoint->position[0] =
        racer->trackProbe.path.samplePositions[racer->trackProbe.path.activeSample][0];
    endpoint->position[1] =
        racer->trackProbe.path.samplePositions[racer->trackProbe.path.activeSample][1];
    endpoint->position[2] =
        racer->trackProbe.path.samplePositions[racer->trackProbe.path.activeSample][2];
    source = endpoint;
    endpoint = AllocateCombatEffectSlot(TELEPORT_PORTAL_DESTINATION_POOL_KIND);
    if (!endpoint) {
        return;
    }
    endpoint->update = UpdateRacerPortalEndpoint;
    endpoint->render = RenderRacerPortalEndpoint;
    endpoint->position[0] =
        racer->trackProbe.path.samplePositions[racer->trackProbe.path.activeSample][0];
    endpoint->position[1] =
        racer->trackProbe.path.samplePositions[racer->trackProbe.path.activeSample][1];
    endpoint->position[2] =
        racer->trackProbe.path.samplePositions[racer->trackProbe.path.activeSample][2];
    destination = endpoint;
    source->transit.paired = &destination->transit;
    source->transit.racer = racer;
    source->transit.lighting = racer->lighting;
    source->transit.path = racer->trackProbe.path;
    source->transit.gravity = racer->gravity;
    source->transit.phase = PORTAL_OPENING;
    source->transit.kind = PORTAL_TELEPORT_SOURCE;
    source->transit.remainingTicks = TELEPORT_PORTAL_OPENING_TICKS;
    source->transit.openingWeight = 0;
    source->transit.soundHandle = PORTAL_SOUND_NONE;
    source->transit.unrecoveredTail[0] = g_dwRaceHudRenderFrameCounter - 1;
    source->transit.membraneVertices[0] = g_apTrackPortalMembraneVertices[0];
    source->transit.membraneVertices[1] = g_apTrackPortalMembraneVertices[1];
    source->transit.widthScale =
        (source->transit.path.sideWidths[0] + source->transit.path.sideWidths[1]) *
        PORTAL_WIDTH_SCALE;
    destination->transit.paired = &source->transit;
    destination->transit.racer = racer;
    destination->transit.lighting = racer->lighting;
    destination->transit.path = racer->trackProbe.path;
    destination->transit.gravity = racer->gravity;
    destination->transit.phase = PORTAL_DORMANT;
    destination->transit.kind = PORTAL_TELEPORT_DESTINATION;
    destination->transit.openingWeight = 0;
    destination->transit.soundHandle = PORTAL_SOUND_NONE;
    destination->transit.unrecoveredTail[0] = g_dwRaceHudRenderFrameCounter - 1;
    destination->transit.membraneVertices[0] = source->transit.membraneVertices[0];
    destination->transit.membraneVertices[1] = source->transit.membraneVertices[1];
}
