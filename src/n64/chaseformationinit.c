#include "n64/drafts/chaseformation.h"

#define CHASE_INITIAL_LEAD_DISTANCE                                                                \
    (((RaceViewportCameraCandidate *)g_adRacerPhysicsStates[0].camera)->farClipDistance *          \
     CHASE_CAMERA_DISTANCE_SCALE)
#define CHASE_PLACEMENT_TRAILING_GAP 300.0
#define CHASE_LATERAL_QUARTER_PHASE 1.5707639455795288f
#define CHASE_LATERAL_HALF_PHASE 3.1415278911590576f
#define CHASE_LATERAL_THREE_QUARTER_PHASE 4.712291717529297f
#define CHASE_INITIAL_LATERAL_PHASE_STEP 0.03490586578845978f
#define CHASE_INITIAL_LONGITUDINAL_PHASE_STEP 0.03141527622938156f

void InitializeSixRacerChaseFormation(SixRacerChaseFormationState *state) {
    state->memberCount = CHASE_MEMBER_COUNT;
    state->speed = 0;
    state->leader = &g_adRacerPhysicsStates[0];
    state->phase = CHASE_APPROACHING;
    state->defeatedCount = 0;
    state->targetGap = g_flChaseFormationInitialTargetGap;
    InitializePathProbeAheadOfRacer(state->leader, &state->path, CHASE_INITIAL_LEAD_DISTANCE);
    InitializeRacerAheadAlongTrackPath(&g_adRacerPhysicsStates[0],
                                       &g_adRacerPhysicsStates[1],
                                       CHASE_INITIAL_LEAD_DISTANCE - 800.0 -
                                           CHASE_PLACEMENT_TRAILING_GAP);
    InitializeRacerAheadAlongTrackPath(&g_adRacerPhysicsStates[0],
                                       &g_adRacerPhysicsStates[2],
                                       CHASE_INITIAL_LEAD_DISTANCE - 1300.0 -
                                           CHASE_PLACEMENT_TRAILING_GAP);
    InitializeRacerAheadAlongTrackPath(&g_adRacerPhysicsStates[0],
                                       &g_adRacerPhysicsStates[3],
                                       CHASE_INITIAL_LEAD_DISTANCE - 1800.0 -
                                           CHASE_PLACEMENT_TRAILING_GAP);
    InitializeRacerAheadAlongTrackPath(&g_adRacerPhysicsStates[0],
                                       &g_adRacerPhysicsStates[4],
                                       CHASE_INITIAL_LEAD_DISTANCE - 1000.0 -
                                           CHASE_PLACEMENT_TRAILING_GAP);
    InitializeRacerAheadAlongTrackPath(&g_adRacerPhysicsStates[0],
                                       &g_adRacerPhysicsStates[5],
                                       CHASE_INITIAL_LEAD_DISTANCE - 1500.0 -
                                           CHASE_PLACEMENT_TRAILING_GAP);
    InitializeRacerAheadAlongTrackPath(&g_adRacerPhysicsStates[0],
                                       &g_adRacerPhysicsStates[6],
                                       CHASE_INITIAL_LEAD_DISTANCE - 2000.0 -
                                           CHASE_PLACEMENT_TRAILING_GAP);
    state->members[0].longitudinalOffset = -1100.0f;
    state->members[0].racer = &g_adRacerPhysicsStates[1];
    state->members[0].lateralAmplitude = 0.5f;
    state->members[0].lateralPhase = CHASE_LATERAL_QUARTER_PHASE;
    state->members[0].lateralPhaseStep = CHASE_INITIAL_LATERAL_PHASE_STEP;
    state->members[0].longitudinalAmplitude = 400.0f;
    state->members[0].longitudinalPhase = CHASE_LATERAL_QUARTER_PHASE;
    state->members[0].longitudinalPhaseStep = CHASE_INITIAL_LONGITUDINAL_PHASE_STEP;
    g_adRacerPhysicsStates[1].chaseFormation = state;
    g_adRacerPhysicsStates[1].chaseMemberIndex = 0;
    state->members[1].longitudinalOffset = -1600.0f;
    state->members[1].racer = &g_adRacerPhysicsStates[2];
    state->members[1].lateralAmplitude = 0.5f;
    state->members[1].lateralPhase = -CHASE_LATERAL_QUARTER_PHASE;
    state->members[1].lateralPhaseStep = CHASE_INITIAL_LATERAL_PHASE_STEP;
    state->members[1].longitudinalAmplitude = 400.0f;
    state->members[1].longitudinalPhase = CHASE_LATERAL_THREE_QUARTER_PHASE;
    state->members[1].longitudinalPhaseStep = CHASE_INITIAL_LONGITUDINAL_PHASE_STEP;
    g_adRacerPhysicsStates[2].chaseFormation = state;
    g_adRacerPhysicsStates[2].chaseMemberIndex = 1;
    state->members[2].longitudinalOffset = -2100.0f;
    state->members[2].racer = &g_adRacerPhysicsStates[3];
    state->members[2].lateralAmplitude = 0.5f;
    state->members[2].lateralPhase = CHASE_LATERAL_HALF_PHASE;
    state->members[2].lateralPhaseStep = CHASE_INITIAL_LATERAL_PHASE_STEP;
    state->members[2].longitudinalAmplitude = 400.0f;
    state->members[2].longitudinalPhase = CHASE_LATERAL_HALF_PHASE;
    state->members[2].longitudinalPhaseStep = CHASE_INITIAL_LONGITUDINAL_PHASE_STEP;
    g_adRacerPhysicsStates[3].chaseFormation = state;
    g_adRacerPhysicsStates[3].chaseMemberIndex = 2;
    state->members[3].longitudinalOffset = -1300.0f;
    state->members[3].racer = &g_adRacerPhysicsStates[4];
    state->members[3].lateralAmplitude = 0.5f;
    state->members[3].lateralPhase = CHASE_LATERAL_QUARTER_PHASE;
    state->members[3].lateralPhaseStep = CHASE_INITIAL_LATERAL_PHASE_STEP;
    state->members[3].longitudinalAmplitude = 400.0f;
    state->members[3].longitudinalPhase = CHASE_LATERAL_THREE_QUARTER_PHASE;
    state->members[3].longitudinalPhaseStep = CHASE_INITIAL_LONGITUDINAL_PHASE_STEP;
    g_adRacerPhysicsStates[4].chaseFormation = state;
    g_adRacerPhysicsStates[4].chaseMemberIndex = 3;
    state->members[4].longitudinalOffset = -1800.0f;
    state->members[4].racer = &g_adRacerPhysicsStates[5];
    state->members[4].lateralAmplitude = 0.5f;
    state->members[4].lateralPhase = -CHASE_LATERAL_QUARTER_PHASE;
    state->members[4].lateralPhaseStep = CHASE_INITIAL_LATERAL_PHASE_STEP;
    state->members[4].longitudinalAmplitude = 400.0f;
    state->members[4].longitudinalPhase = CHASE_LATERAL_HALF_PHASE;
    state->members[4].longitudinalPhaseStep = CHASE_INITIAL_LONGITUDINAL_PHASE_STEP;
    g_adRacerPhysicsStates[5].chaseFormation = state;
    g_adRacerPhysicsStates[5].chaseMemberIndex = 4;
    state->members[5].longitudinalOffset = -2300.0f;
    state->members[5].racer = &g_adRacerPhysicsStates[6];
    state->members[5].lateralAmplitude = 0.5f;
    state->members[5].lateralPhase = CHASE_LATERAL_HALF_PHASE;
    state->members[5].lateralPhaseStep = CHASE_INITIAL_LATERAL_PHASE_STEP;
    state->members[5].longitudinalAmplitude = 400.0f;
    state->members[5].longitudinalPhase = CHASE_LATERAL_QUARTER_PHASE;
    state->members[5].longitudinalPhaseStep = CHASE_INITIAL_LONGITUDINAL_PHASE_STEP;
    g_adRacerPhysicsStates[6].chaseFormation = state;
    g_adRacerPhysicsStates[6].chaseMemberIndex = 5;
    g_nCollisionRacerLimit = CHASE_MEMBER_COUNT + 1;
}
