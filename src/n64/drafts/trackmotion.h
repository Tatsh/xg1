#ifndef XG1_TRACKMOTION_DRAFT_H
#define XG1_TRACKMOTION_DRAFT_H

#include "chaseformation.h"
#include "combateffect.h"

typedef struct {
    f32 values[3];
} TrackMotionVector;

enum {
    TRACK_MOTION_NO_CONTACT = -1,
    TRACK_MOTION_FORCE_DETACH_CONTACT = 4,
    TRACK_MOTION_EXPLOSION_KIND = 60,
    TRACK_MOTION_EXPLOSION_EXCLUDED_MASK = 0
};

/** @ghidraAddress USA: 0x8009bf20 */
#define TRACK_MOTION_VELOCITY_MEMORY 0.95
/** @ghidraAddress USA: 0x8009bf28 */
#define TRACK_MOTION_LATERAL_DAMPING 0.2
/** @ghidraAddress USA: 0x8009bf30 */
#define TRACK_MOTION_LONGITUDINAL_DAMPING 0.01
/** @ghidraAddress USA: 0x8009bf38 */
#define TRACK_MOTION_RENDER_POSITION_OFFSET 0.1
/** @ghidraAddress USA: 0x8009bf40 */
#define TRACK_MOTION_DEFEAT_HEALTH 50.0f

/**
 * @stub
 * Exact instructions and remaining racer layout ranges are unfinished.
 * @ghidraAddress USA: 0x800ac38c
 */
void IntegrateRacerTrackConstrainedMotion(RacerPhysicsStateCandidate *racer);

#endif
