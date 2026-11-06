#ifndef XG1_CHASEFORMATION_DRAFT_H
#define XG1_CHASEFORMATION_DRAFT_H

#include "racerai.h"
#include "scene.h"

enum {
    CHASE_MEMBER_COUNT = 6,
    CHASE_APPROACHING = 0,
    CHASE_FOLLOWING = 1,
    CHASE_DETACHING = 2,
    CHASE_RACER_DETACHED = 3,
    CHASE_PROGRESS_PERIOD = 0x10000,
    CHASE_BRANCH_SHIFT = 11,
    CHASE_LOOKAHEAD_PROGRESS = 100,
    CHASE_FOLLOW_FRAMES = 1200,
    CHASE_COMPLETION_SCORE = 5,
    CHASE_PICKUP_FRAME_MASK = 63,
    CHASE_PICKUP_VARIANT_COUNT = 16,
    CHASE_RANDOM_SIDE_BOUND = -32768,
    CHASE_RANDOM_SIDE_CENTER = 16384
};

typedef struct {
    f32 longitudinalOffset;
    f32 lateralOffset;
    f32 longitudinalOscillation;
    f32 lateralAmplitude;
    f32 longitudinalAmplitude;
    f32 lateralPhase;
    f32 longitudinalPhase;
    f32 lateralPhaseStep;
    f32 longitudinalPhaseStep;
    RacerPhysicsStateCandidate *racer;
} ChaseFormationMember;

typedef struct SixRacerChaseFormationState {
    TrackPathProbeCandidate path;
    RacerPhysicsStateCandidate *leader;
    f32 speed;
    s32 phase;
    u8 unrecoveredControl[4]; /* +0xb0 */
    s32 memberCount;
    s32 remainingFollowFrames;
    s32 attachedCount;
    f32 targetGap;
    ChaseFormationMember members[CHASE_MEMBER_COUNT];
    s32 currentBranch;
} SixRacerChaseFormationState;

#define CHASE_SPEED_MEMORY 0.001
#define CHASE_GAP_RESPONSE 0.3
#define CHASE_APPROACH_MIN_SPEED 15.0f
#define CHASE_FOLLOW_MIN_SPEED 30.0f
#define CHASE_FOLLOW_RECOVERY_SPEED 50.0f
#define CHASE_DETACH_SPEED 100.0f
#define CHASE_CAMERA_DISTANCE_SCALE 1.6
#define CHASE_LONGITUDINAL_RESPONSE 0.03
#define CHASE_LATERAL_RESPONSE 0.1
#define CHASE_RANDOM_SIDE_SCALE 0.00006060606028768234f

/** @ghidraAddress USA: 0x800ab2c8 */
void InitializeSixRacerChaseFormation(SixRacerChaseFormationState *state);
/** @ghidraAddress USA: 0x800ab6b8 */
void OffsetRacerAwayFromTrackSurface(RacerPhysicsStateCandidate *racer);
/** @ghidraAddress USA: 0x800a114c */
s32 SpawnReusableTrackPickupOnSegment(TrackPathProbeCandidate *path,
                                      f32 sideOffset,
                                      const u16 *variants,
                                      s32 index);
/** @ghidraAddress USA: 0x80106ebc */
extern u16 g_awChasePickupVariants[CHASE_PICKUP_VARIANT_COUNT];
/** @ghidraAddress USA: 0x80175d60 */
extern SixRacerChaseFormationState g_sChaseFormationState;
/** @ghidraAddress USA: 0x800ab8fc */
void UpdateSixRacerChaseFormation(SixRacerChaseFormationState *state);

#endif
