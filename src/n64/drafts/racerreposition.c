#include "n64/drafts/racerreposition.h"

#include "memory.h"

void RepositionRacerAtNextFlaggedPathNode(RacerPhysicsStateCandidate *racer) {
    TrackPathNodeCandidate *nodes = g_pLevelRuntime->dataRoot->pathNodes;
    s32 current = racer->trackProbe.path.transitionNodeIndex;
    s32 next;
    s32 following;
    f32 sample[3];
    f32 start[3];
    f32 end[3];
    f32 normal[3];

    while (!(nodes[current].branchAttributes & PATH_PROBE_TRANSITION_END)) {
        if (nodes[current].branchLink == PATH_LINK_END) {
            current = PATH_PROBE_MISSING_NODE;
        } else if (nodes[current + 1].branchLink == PATH_LINK_END) {
            current++;
        } else {
            current = nodes[current + 1].branchLink & PATH_LINK_END ?
                          nodes[current + 1].branchLink & PATH_LINK_INDEX_MASK :
                          current + 1;
        }
    }
    if (nodes[current].branchLink == PATH_LINK_END) {
        next = PATH_PROBE_MISSING_NODE;
    } else if (nodes[current + 1].branchLink == PATH_LINK_END) {
        next = current + 1;
    } else {
        next = nodes[current + 1].branchLink & PATH_LINK_END ?
                   nodes[current + 1].branchLink & PATH_LINK_INDEX_MASK :
                   current + 1;
    }
    if (nodes[next].branchLink == PATH_LINK_END) {
        following = PATH_PROBE_MISSING_NODE;
    } else if (nodes[next + 1].branchLink == PATH_LINK_END) {
        following = next + 1;
    } else {
        following = nodes[next + 1].branchLink & PATH_LINK_END ?
                        nodes[next + 1].branchLink & PATH_LINK_INDEX_MASK :
                        next + 1;
    }
    sample[0] = nodes[current].position[0];
    sample[1] = nodes[current].position[1];
    sample[2] = nodes[current].position[2];
    racer->trackProbe.path.nodeIndices[1] = PATH_PROBE_MISSING_NODE;
    racer->trackProbe.path.activeSample = 0;
    racer->trackProbe.path.nodeIndices[0] = current;
    InterpolateTrackPathProbeFrame(
        &racer->trackProbe.path, sample, &nodes[current], &nodes[next], &nodes[following], 0);
    sample[0] = racer->trackProbe.path.sampleUpVectors[0][0];
    sample[1] = racer->trackProbe.path.sampleUpVectors[0][1];
    sample[2] = racer->trackProbe.path.sampleUpVectors[0][2];
    NormalizeVectorComponentsUnchecked(&sample[0], &sample[1], &sample[2]);
    start[0] = racer->trackProbe.path.samplePositions[0][0] -
               sample[0] * RACER_REPOSITION_CAST_HALF_LENGTH;
    start[1] = racer->trackProbe.path.samplePositions[0][1] -
               sample[1] * RACER_REPOSITION_CAST_HALF_LENGTH;
    start[2] = racer->trackProbe.path.samplePositions[0][2] -
               sample[2] * RACER_REPOSITION_CAST_HALF_LENGTH;
    end[0] = racer->trackProbe.path.samplePositions[0][0] +
             sample[0] * RACER_REPOSITION_CAST_HALF_LENGTH;
    end[1] = racer->trackProbe.path.samplePositions[0][1] +
             sample[1] * RACER_REPOSITION_CAST_HALF_LENGTH;
    end[2] = racer->trackProbe.path.samplePositions[0][2] +
             sample[2] * RACER_REPOSITION_CAST_HALF_LENGTH;
    ResolveCurrentTrackSegmentCollision(start, end, normal);
    racer->chassisEndpoints[1][0] = end[0] - sample[0] * RACER_REPOSITION_SUPPORT_OFFSET;
    racer->chassisEndpoints[1][1] = end[1] - sample[1] * RACER_REPOSITION_SUPPORT_OFFSET;
    racer->chassisEndpoints[1][2] = end[2] - sample[2] * RACER_REPOSITION_SUPPORT_OFFSET;
    racer->chassisEndpoints[0][0] =
        racer->chassisEndpoints[1][0] +
        racer->trackProbe.path.sampleDirections[0][0] * RACER_REPOSITION_CHASSIS_LENGTH;
    racer->chassisEndpoints[0][1] =
        racer->chassisEndpoints[1][1] +
        racer->trackProbe.path.sampleDirections[0][1] * RACER_REPOSITION_CHASSIS_LENGTH;
    racer->chassisEndpoints[0][2] =
        racer->chassisEndpoints[1][2] +
        racer->trackProbe.path.sampleDirections[0][2] * RACER_REPOSITION_CHASSIS_LENGTH;
    racer->velocity[0] = 0;
    racer->velocity[1] = 0;
    racer->velocity[2] = 0;
    memcpy(racer->previousVelocity, racer->velocity, sizeof(racer->velocity));
    memcpy(racer->lastFrontProbePosition, racer->chassisEndpoints[0], sizeof(racer->velocity));
    memcpy(racer->lastRearProbePosition, racer->chassisEndpoints[1], sizeof(racer->velocity));
    memcpy(racer->secondaryChassisPoints[0], racer->chassisEndpoints[0], sizeof(racer->velocity));
    memcpy(racer->secondaryPointVelocities[0], racer->velocity, sizeof(racer->velocity));
    memcpy(racer->secondaryChassisPoints[1], racer->chassisEndpoints[1], sizeof(racer->velocity));
    memcpy(racer->secondaryPointVelocities[1], racer->previousVelocity, sizeof(racer->velocity));
    racer->position[0] = racer->chassisEndpoints[1][0] +
                         (racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0]) *
                             RACER_REPOSITION_MIDPOINT_WEIGHT;
    racer->position[1] = racer->chassisEndpoints[1][1] +
                         (racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1]) *
                             RACER_REPOSITION_MIDPOINT_WEIGHT;
    racer->position[2] = racer->chassisEndpoints[1][2] +
                         (racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2]) *
                             RACER_REPOSITION_MIDPOINT_WEIGHT;
    racer->finishMovementFlag = 1;
}
