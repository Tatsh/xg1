#include "chaseformation.h"

static __inline__ s32 NextChasePathNode(const TrackPathNodeCandidate *nodes, s32 index) {
    if (nodes[index].branchLink == PATH_LINK_END) {
        return -1;
    }
    if (nodes[index + 1].branchLink == PATH_LINK_END) {
        return index + 1;
    }
    return nodes[index + 1].branchLink & PATH_LINK_END ?
               nodes[index + 1].branchLink & PATH_LINK_INDEX_MASK :
               index + 1;
}

/* @stub Exact instruction matching and control storage remain unfinished. */
void UpdateSixRacerChaseFormation(SixRacerChaseFormationState *state) {
    f32 delta[3];
    f32 up[3];
    TrackPathNodeCandidate *nodes;
    TrackPathProbeCandidate *leaderPath;
    RacerPhysicsStateCandidate *racer;
    s32 targetProgress;
    s32 activeSample;
    s32 currentNode;
    s32 nextNode;
    s32 followingNode;
    s32 branch;
    s32 wrap;
    s32 foundBranch;
    s32 i;
    s32 nextProgress;
    f32 gap;
    f32 sideOffset;

    if (g_nRacerMovementMode) {
        racer = state->leader;
        nodes = g_pLevelRuntime->dataRoot->pathNodes;
        targetProgress = (u16)state->path.progress;
        activeSample = racer->trackProbe.path.activeSample;
        leaderPath = &racer->trackProbe.path;
        if (targetProgress < (u16)leaderPath->progress) {
            targetProgress += CHASE_PROGRESS_PERIOD;
        }
        wrap = 0;
        branch = (s16)state->path.branchAttributes[state->path.activeSample];
        currentNode = leaderPath->nodeIndices[activeSample];
        targetProgress += CHASE_LOOKAHEAD_PROGRESS;
        nextNode = NextChasePathNode(nodes, currentNode);
        followingNode = NextChasePathNode(nodes, nextNode);
        foundBranch = 0;
        do {
            if (nodes[nextNode].branchLink == PATH_LINK_END) {
                nextNode = nodes[currentNode].branchLink;
                nextNode = NextChasePathNode(nodes, nextNode);
                followingNode = NextChasePathNode(nodes, nextNode);
            }
            currentNode = nextNode;
            nextNode = followingNode;
            followingNode = NextChasePathNode(nodes, nextNode);
            if ((nodes[nextNode].branchAttributes >> CHASE_BRANCH_SHIFT) == branch) {
                foundBranch = 1;
                break;
            }
            if (nodes[currentNode].branchLink != currentNode &&
                (nodes[nodes[currentNode].branchLink].branchAttributes >> CHASE_BRANCH_SHIFT) ==
                    branch) {
                foundBranch = 1;
                break;
            }
            if (!nodes[currentNode].progress) {
                wrap = CHASE_PROGRESS_PERIOD;
            }
        } while (nodes[currentNode].progress + wrap < targetProgress);
        if (!foundBranch) {
            for (i = 0; i < state->memberCount; i++) {
                OffsetRacerAwayFromTrackSurface(state->members[i].racer);
            }
        }
        for (i = 0; i < state->memberCount; i++) {
            racer = state->members[i].racer;
            if (racer->controlMode != CHASE_RACER_DETACHED) {
                break;
            }
        }
        if (i == state->memberCount) {
            InitializeSixRacerChaseFormation(state);
            if (state->defeatedCount == state->memberCount) {
                g_adRacerPhysicsStates[0].score += CHASE_COMPLETION_SCORE;
            }
        }
        racer = state->leader;
        activeSample = state->path.activeSample;
        if ((s16)state->path.branchAttributes[activeSample] !=
            (s16)racer->trackProbe.path.branchAttributes[racer->trackProbe.path.activeSample]) {
            i = activeSample ^ 1;
            if (state->path.nodeIndices[i] != -1 &&
                (s16)state->path.branchAttributes[i] ==
                    (s16)racer->trackProbe.path
                        .branchAttributes[racer->trackProbe.path.activeSample ^ 1]) {
                activeSample = i;
            }
        }
        gap = state->path.progress - racer->trackProbe.path.progress;
        currentNode = state->path.nodeIndices[activeSample];
        nextNode = NextChasePathNode(nodes, currentNode);
        nextProgress = nodes[nextNode].progress;
        if (!nextProgress) {
            nextProgress = CHASE_PROGRESS_PERIOD;
        }
        delta[0] = nodes[nextNode].position[0] - nodes[currentNode].position[0];
        delta[1] = nodes[nextNode].position[1] - nodes[currentNode].position[1];
        delta[2] = nodes[nextNode].position[2] - nodes[currentNode].position[2];
        gap = gap / (nextProgress - nodes[currentNode].progress) *
              __builtin_sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
        state->speed *= CHASE_SPEED_MEMORY;
        state->speed += (state->targetGap - gap) * CHASE_GAP_RESPONSE;
        switch (state->phase) {
        case CHASE_APPROACHING:
            if (state->speed < CHASE_APPROACH_MIN_SPEED &&
                gap < ((RaceViewportCameraCandidate *)g_adRacerPhysicsStates[0].camera)
                              ->farClipDistance *
                          CHASE_CAMERA_DISTANCE_SCALE) {
                state->speed = CHASE_APPROACH_MIN_SPEED;
            }
            if (gap < state->targetGap) {
                state->phase = CHASE_FOLLOWING;
            }
            state->remainingFollowFrames = CHASE_FOLLOW_FRAMES;
            break;
        case CHASE_FOLLOWING:
            if (state->speed < CHASE_FOLLOW_MIN_SPEED &&
                gap < ((RaceViewportCameraCandidate *)g_adRacerPhysicsStates[0].camera)
                              ->farClipDistance *
                          CHASE_CAMERA_DISTANCE_SCALE) {
                state->speed = CHASE_FOLLOW_RECOVERY_SPEED;
            }
            if (!--state->remainingFollowFrames) {
                state->phase = CHASE_DETACHING;
            }
            break;
        case CHASE_DETACHING:
            if (state->speed < CHASE_DETACH_SPEED) {
                if (gap < ((RaceViewportCameraCandidate *)g_adRacerPhysicsStates[0].camera)
                                  ->farClipDistance *
                              CHASE_CAMERA_DISTANCE_SCALE) {
                    state->speed = CHASE_DETACH_SPEED;
                } else {
                    for (i = 0; i < state->memberCount; i++) {
                        OffsetRacerAwayFromTrackSurface(state->members[i].racer);
                    }
                }
            }
            break;
        }
        delta[0] = state->path.samplePositions[activeSample][0] +
                   state->path.sampleDirections[activeSample][0] * state->speed;
        delta[1] = state->path.samplePositions[activeSample][1] +
                   state->path.sampleDirections[activeSample][1] * state->speed;
        delta[2] = state->path.samplePositions[activeSample][2] +
                   state->path.sampleDirections[activeSample][2] * state->speed;
        ResolveTrackPathProbeBranches(&state->path, delta, up);
        activeSample = state->path.activeSample;
        state->currentBranch = (s16)state->path.branchAttributes[activeSample];
        for (i = 0; i < state->memberCount; i++) {
            racer = state->members[i].racer;
            state->members[i].lateralOffset =
                sinf(state->members[i].lateralPhase) * state->members[i].lateralAmplitude;
            state->members[i].lateralPhase += state->members[i].lateralPhaseStep;
            state->members[i].longitudinalOscillation =
                sinf(state->members[i].longitudinalPhase) * state->members[i].longitudinalAmplitude;
            state->members[i].longitudinalPhase += state->members[i].longitudinalPhaseStep;
            currentNode = state->path.nodeIndices[activeSample];
            gap = state->path.progress - racer->trackProbe.path.progress;
            nextNode = NextChasePathNode(nodes, currentNode);
            nextProgress = nodes[nextNode].progress;
            if (!nextProgress) {
                nextProgress = CHASE_PROGRESS_PERIOD;
            }
            delta[0] = nodes[nextNode].position[0] - nodes[currentNode].position[0];
            delta[1] = nodes[nextNode].position[1] - nodes[currentNode].position[1];
            delta[2] = nodes[nextNode].position[2] - nodes[currentNode].position[2];
            gap = gap / (nextProgress - nodes[currentNode].progress) *
                  __builtin_sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
            racer->chaseLongitudinalCorrection = (state->members[i].longitudinalOscillation +
                                                  state->members[i].longitudinalOffset + gap) *
                                                 CHASE_LONGITUDINAL_RESPONSE;
            if (state->members[i].lateralOffset < 0) {
                delta[0] = racer->trackProbe.path.sampleLateralDirections[activeSample][0] *
                           racer->trackProbe.path.sideWidths[1] * state->members[i].lateralOffset;
                delta[1] = racer->trackProbe.path.sampleLateralDirections[activeSample][1] *
                           racer->trackProbe.path.sideWidths[1] * state->members[i].lateralOffset;
                delta[2] = racer->trackProbe.path.sampleLateralDirections[activeSample][2] *
                           racer->trackProbe.path.sideWidths[1] * state->members[i].lateralOffset;
            } else {
                delta[0] = racer->trackProbe.path.sampleLateralDirections[activeSample][0] *
                           racer->trackProbe.path.sideWidths[0] * state->members[i].lateralOffset;
                delta[1] = racer->trackProbe.path.sampleLateralDirections[activeSample][1] *
                           racer->trackProbe.path.sideWidths[0] * state->members[i].lateralOffset;
                delta[2] = racer->trackProbe.path.sampleLateralDirections[activeSample][2] *
                           racer->trackProbe.path.sideWidths[0] * state->members[i].lateralOffset;
            }
            delta[0] += racer->trackProbe.path.samplePositions[activeSample][0];
            delta[1] += racer->trackProbe.path.samplePositions[activeSample][1];
            delta[2] += racer->trackProbe.path.samplePositions[activeSample][2];
            delta[0] -= racer->chassisEndpoints[1][0];
            delta[1] -= racer->chassisEndpoints[1][1];
            delta[2] -= racer->chassisEndpoints[1][2];
            racer->chaseLateralCorrection =
                DotProduct3(delta, racer->trackProbe.path.sampleLateralDirections[activeSample]) *
                CHASE_LATERAL_RESPONSE;
        }
        if (!(g_nSimulationTick & CHASE_PICKUP_FRAME_MASK)) {
            sideOffset =
                (GenerateBoundedGameRandom(CHASE_RANDOM_SIDE_BOUND) - CHASE_RANDOM_SIDE_CENTER) *
                CHASE_RANDOM_SIDE_SCALE;
            SpawnReusableTrackPickupOnSegment(
                &state->path,
                sideOffset,
                g_awChasePickupVariants,
                GenerateBoundedGameRandom(CHASE_PICKUP_VARIANT_COUNT));
        }
    }
}
