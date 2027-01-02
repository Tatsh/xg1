#ifndef XG1_N64_CHASEFORMATION_H
#define XG1_N64_CHASEFORMATION_H

/**
 * @file
 * Layout, phases, tuning constants, and the per-update steering of the six-racer chase formation.
 */

#include "n64/pickup/trackpickupspawn.h"
#include "n64/race/racerai.h"
#include "n64/race/racerdetach.h"
#include "n64/scene/scene.h"
#include "n64/weapon/chaseformationinit.h"

/** Formation size, phases, path-progress arithmetic, and pickup scheduling. */
enum {
    CHASE_MEMBER_COUNT = 6,   /*!< Chase racers, using runtime racers one through six. */
    CHASE_APPROACHING = 0,    /*!< The probe closes on the first racer until the target gap. */
    CHASE_FOLLOWING = 1,      /*!< The probe follows the first racer for a fixed time. */
    CHASE_DETACHING = 2,      /*!< The probe pulls away and lifts members off the track. */
    CHASE_RACER_DETACHED = 3, /*!< Racer control mode written when a member is removed. */
    CHASE_PROGRESS_PERIOD = 0x10000,  /*!< Path progress of one lap, added when progress wraps. */
    CHASE_BRANCH_SHIFT = 11,          /*!< Right shift from node branch attributes to a branch. */
    CHASE_LOOKAHEAD_PROGRESS = 100,   /*!< Path progress searched ahead for the leader's branch. */
    CHASE_FOLLOW_FRAMES = 1200,       /*!< Updates spent following before the detaching phase. */
    CHASE_COMPLETION_SCORE = 5,       /*!< Score given to the first racer for a full defeat. */
    CHASE_PICKUP_FRAME_MASK = 63,     /*!< Simulation tick mask; a pickup spawns every 64 ticks. */
    CHASE_PICKUP_VARIANT_COUNT = 16,  /*!< Entries in the chase pickup variant table. */
    CHASE_RANDOM_SIDE_BOUND = -32768, /*!< Random divisor that yields 0 through 32767. */
    CHASE_RANDOM_SIDE_CENTER = 16384  /*!< Random value subtracted to centre the side offset. */
};

/** One racer of the chase formation and its oscillating placement relative to the probe. */
typedef struct {
    f32 longitudinalOffset;      /*!< Base distance from the probe along the path, at 0x0. */
    f32 lateralOffset;           /*!< Current signed fraction of the track side width, at 0x4. */
    f32 longitudinalOscillation; /*!< Current longitudinal sine term in world units, at 0x8. */
    f32 lateralAmplitude;        /*!< Peak lateral fraction of the side width, at 0xc. */
    f32 longitudinalAmplitude;   /*!< Peak longitudinal oscillation in world units, at 0x10. */
    f32 lateralPhase;            /*!< Lateral sine phase in radians, at 0x14. */
    f32 longitudinalPhase;       /*!< Longitudinal sine phase in radians, at 0x18. */
    f32 lateralPhaseStep;        /*!< Radians added to the lateral phase each update, at 0x1c. */
    f32 longitudinalPhaseStep; /*!< Radians added to the longitudinal phase per update, at 0x20. */
    RacerPhysicsStateCandidate *racer; /*!< Runtime racer steered by the member, at 0x24. */
} ChaseFormationMember;

/** Shared path probe, phase, and members of the six-racer chase formation. */
typedef struct SixRacerChaseFormationState {
    TrackPathProbeCandidate path; /*!< Probe moved along the track ahead of the members, at 0x0. */
    RacerPhysicsStateCandidate *leader; /*!< First runtime racer, tracked by the probe, at 0xa4. */
    f32 speed; /*!< Probe advance along its path direction per update, at 0xa8. */
    s32 phase; /*!< CHASE_APPROACHING, CHASE_FOLLOWING, or CHASE_DETACHING, at 0xac. */
    u8 unrecoveredControl[4];  /*!< Unrecovered word at 0xb0; no routine here reads or writes it. */
    s32 memberCount;           /*!< Active members, set to CHASE_MEMBER_COUNT, at 0xb4. */
    s32 remainingFollowFrames; /*!< Updates remaining in the following phase, at 0xb8. */
    s32 defeatedCount;         /*!< Members defeated since the formation started, at 0xbc. */
    f32 targetGap; /*!< Path distance the probe aims to retain ahead of the leader, at 0xc0. */
    ChaseFormationMember members[CHASE_MEMBER_COUNT]; /*!< Formation members, at 0xc4. */
    s32 currentBranch; /*!< Signed branch attributes of the probe's active sample, at 0x1b4. */
} SixRacerChaseFormationState;

/** Fraction of the previous probe speed retained each update. */
#define CHASE_SPEED_MEMORY 0.001
/** Probe speed added per world unit of shortfall against the target gap. */
#define CHASE_GAP_RESPONSE 0.3
/** Minimum probe speed while approaching within the scaled far clip distance. */
#define CHASE_APPROACH_MIN_SPEED 15.0f
/** Probe speed below which the following phase applies its recovery speed. */
#define CHASE_FOLLOW_MIN_SPEED 30.0f
/** Probe speed set while following when the speed falls below the following minimum. */
#define CHASE_FOLLOW_RECOVERY_SPEED 50.0f
/** Minimum probe speed while detaching within the scaled far clip distance. */
#define CHASE_DETACH_SPEED 100.0f
/** Multiplier of the first racer's far clip distance that bounds the speed floors. */
#define CHASE_CAMERA_DISTANCE_SCALE 1.6
/** Longitudinal correction per world unit of member placement error. */
#define CHASE_LONGITUDINAL_RESPONSE 0.03
/** Lateral correction per world unit of member placement error. */
#define CHASE_LATERAL_RESPONSE 0.1
/** Scale from the centred random value to a side offset of about plus or minus 0.99. */
#define CHASE_RANDOM_SIDE_SCALE 0.00006060606028768234f

/**
 * Reusable pickup variants from which the chase formation spawns a pickup on the probe's path.
 * @ghidraAddress USA: 0x80106ebc
 */
extern u16 g_awChasePickupVariants[CHASE_PICKUP_VARIANT_COUNT];
/**
 * Chase formation updated by the race worker.
 * @ghidraAddress USA: 0x80175d60
 */
extern SixRacerChaseFormationState g_sChaseFormationState;
/**
 * Advance the chase probe and steer each member racer for one update.
 * Returns at once while racer movement is disabled. When the leader's branch is not found within
 * the lookahead, every member is lifted off the track. When every member is detached, the
 * formation restarts and the first racer gains CHASE_COMPLETION_SCORE if all were defeated.
 * The probe speed follows the gap to the leader through the three phases. Each member receives
 * longitudinal and lateral corrections from its oscillating offsets. Every 64 simulation ticks a
 * reusable pickup is placed at a random side offset on the probe's path.
 * @param state Writable formation with valid leader and member racer pointers.
 * @ghidraAddress USA: 0x800ab8fc
 */
void UpdateSixRacerChaseFormation(SixRacerChaseFormationState *state);

#endif
