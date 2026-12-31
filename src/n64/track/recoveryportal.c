#include "n64/track/recoveryportal.h"

#include "common/libultra/include/memory.h"
#include "n64/race/racerphysics.h"
#include "n64/resource/levelresources.h"
#include "n64/results/presentation.h"
#include "n64/track/pathframe.h"

void CreateRacerRecoveryPortalPair(RacerPhysicsStateCandidate *racer) {
    TrackPathProbeCandidate path;
    f32 position[3];
    f32 velocity[3];
    RacerPortalEndpointPrefix *exit;
    RacerPortalEndpointPrefix *entry;
    PortalTransitState *exitState;
    PortalTransitState *entryState;
    TrackPathNodeCandidate *nodes;
    s32 node;
    s32 nextNode;
    s32 thirdNode;
    s32 step;

    if (g_nFreeCombatEffectSlots < RECOVERY_PORTAL_REQUIRED_SLOTS) {
        racer->recoveryState = RACER_RECOVERY_REQUESTED;
        return;
    }
    exit = AllocateCombatEffectSlot(RECOVERY_PORTAL_EXIT_POOL_KIND);
    if (!exit) {
        return;
    }
    exit->update = UpdateRacerPortalEndpoint;
    exit->render = RenderRacerPortalEndpoint;
    exit->position[0] =
        racer->trackProbe.path.samplePositions[racer->trackProbe.path.activeSample][0];
    exit->position[1] =
        racer->trackProbe.path.samplePositions[racer->trackProbe.path.activeSample][1];
    exit->position[2] =
        racer->trackProbe.path.samplePositions[racer->trackProbe.path.activeSample][2];
    entry = AllocateCombatEffectSlot(RECOVERY_PORTAL_ENTRY_POOL_KIND);
    exitState = &exit->transit;
    if (!entry) {
        return;
    }
    entry->update = UpdateRacerPortalEndpoint;
    entry->render = RenderRacerPortalEndpoint;
    entry->position[0] =
        racer->trackProbe.path.samplePositions[racer->trackProbe.path.activeSample][0];
    entry->position[1] =
        racer->trackProbe.path.samplePositions[racer->trackProbe.path.activeSample][1];
    entry->position[2] =
        racer->trackProbe.path.samplePositions[racer->trackProbe.path.activeSample][2];
    entryState = &entry->transit;
    entryState->path = racer->trackProbe.path;
    path = racer->trackProbe.path;
    nodes = g_pLevelRuntime->dataRoot->pathNodes;
    node = path.transitionNodeIndex;
    if (node != RECOVERY_PORTAL_MISSING_NODE) {
        while (!(nodes[node].branchAttributes & RECOVERY_PORTAL_PATH_ANCHOR)) {
            node = GetNextTrackPathNode(nodes, node);
        }
    } else {
        node = path.nodeIndices[path.activeSample];
    }
    nextNode = GetNextTrackPathNode(nodes, node);
    thirdNode = GetNextTrackPathNode(nodes, nextNode);
    position[0] = nodes[node].position[0];
    position[1] = nodes[node].position[1];
    position[2] = nodes[node].position[2];
    path.nodeIndices[1] = RECOVERY_PORTAL_MISSING_NODE;
    path.activeSample = 0;
    path.nodeIndices[0] = node;
    InterpolateTrackPathProbeFrame(
        &path, position, &nodes[node], &nodes[nextNode], &nodes[thirdNode], 0);
    exit->position[0] = path.samplePositions[0][0];
    exit->position[1] = path.samplePositions[0][1];
    exit->position[2] = path.samplePositions[0][2];
    exitState->paired = entryState;
    exitState->racer = racer;
    exitState->lighting = racer->lighting;
    exitState->path = path;
    exitState->gravity = racer->gravity;
    exitState->phase = PORTAL_OPENING_FOR_RECOVERY;
    exitState->kind = PORTAL_RECOVERY_DESTINATION;
    exitState->remainingTicks = RECOVERY_PORTAL_EXIT_TICKS;
    exitState->openingWeight = 0;
    exitState->soundHandle = PORTAL_SOUND_NONE;
    exitState->unrecoveredTail[0] = g_dwRaceHudRenderFrameCounter - 1;
    exitState->membraneVertices[0] = g_apRecoveryPortalMembraneVertices[0];
    exitState->membraneVertices[1] = g_apRecoveryPortalMembraneVertices[1];
    exitState->widthScale =
        (exitState->path.sideWidths[0] + exitState->path.sideWidths[1]) * PORTAL_WIDTH_SCALE;
    memcpy(position, racer->chassisEndpoints[0], sizeof(position));
    memcpy(velocity, racer->velocity, sizeof(velocity));
    for (step = 0; step < RECOVERY_PORTAL_PREDICTION_STEPS; step++) {
        position[0] += velocity[0];
        position[1] += velocity[1];
        position[2] += velocity[2];
        velocity[0] += racer->gravity.acceleration[0];
        velocity[1] += racer->gravity.acceleration[1];
        velocity[2] += racer->gravity.acceleration[2];
    }
    entry->position[0] = position[0];
    entry->position[1] = position[1];
    entry->position[2] = position[2];
    entryState->path.activeSample = 0;
    memcpy(entryState->path.samplePositions[0], position, sizeof(position));
    memcpy(position, entryState->path.sampleDirections[0], sizeof(position));
    entryState->path.sampleDirections[0][0] = -entryState->path.sampleUpVectors[0][0];
    entryState->path.sampleDirections[0][1] = -entryState->path.sampleUpVectors[0][1];
    entryState->path.sampleDirections[0][2] = -entryState->path.sampleUpVectors[0][2];
    entryState->path.sampleUpVectors[0][0] = -position[0];
    entryState->path.sampleUpVectors[0][1] = -position[1];
    entryState->path.sampleUpVectors[0][2] = -position[2];
    entryState->path.sampleSideOffsets[0] = RECOVERY_PORTAL_INITIAL_PREDICTION;
    NormalizeVectorComponentsUnchecked(&entryState->path.sampleDirections[0][0],
                                       &entryState->path.sampleDirections[0][1],
                                       &entryState->path.sampleDirections[0][2]);
    NormalizeVectorComponentsUnchecked(&entryState->path.sampleUpVectors[0][0],
                                       &entryState->path.sampleUpVectors[0][1],
                                       &entryState->path.sampleUpVectors[0][2]);
    CrossProductWithXAxisFallback(entryState->path.sampleDirections[0],
                                  entryState->path.sampleUpVectors[0],
                                  entryState->path.sampleLateralDirections[0]);
    entryState->paired = exitState;
    entryState->racer = racer;
    entryState->lighting = racer->lighting;
    entryState->gravity = racer->gravity;
    entryState->phase = PORTAL_OPENING_FOR_RECOVERY;
    entryState->kind = PORTAL_RECOVERY_SOURCE;
    entryState->openingWeight = 0;
    entryState->soundHandle = PORTAL_SOUND_NONE;
    entryState->unrecoveredTail[0] = g_dwRaceHudRenderFrameCounter - 1;
    entryState->membraneVertices[0] = exitState->membraneVertices[0];
    entryState->membraneVertices[1] = exitState->membraneVertices[1];
    entryState->widthScale = RECOVERY_PORTAL_ENTRY_WIDTH;
    entryState->remainingTicks = PORTAL_LIFETIME_TICKS;
}
