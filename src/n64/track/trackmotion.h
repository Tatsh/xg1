#ifndef XG1_TRACKMOTION_H
#define XG1_TRACKMOTION_H

/**
 * @file
 * Track-constrained motion of chase-formation racers.
 */

#include "n64/effect/combateffect.h"
#include "n64/weapon/chaseformation.h"

/** Three-component vector copied as one structure. */
typedef struct {
    f32 values[3]; /*!< XYZ components. */
} TrackMotionVector;

/** Contact kinds and explosion arguments of track-constrained motion. */
enum {
    TRACK_MOTION_NO_CONTACT = -1,            /*!< Contact kind with no track contact. */
    TRACK_MOTION_FORCE_DETACH_CONTACT = 4,   /*!< Rear contact kind that destroys the racer. */
    TRACK_MOTION_EXPLOSION_KIND = 60,        /*!< Explosion kind of a destroyed chase racer. */
    TRACK_MOTION_EXPLOSION_EXCLUDED_MASK = 0 /*!< Explosion exclusion mask; no racer is excluded. */
};

/** Fraction of velocity retained each update. @ghidraAddress USA: 0x8009bf20 */
#define TRACK_MOTION_VELOCITY_MEMORY 0.95
/** Fraction of lateral velocity removed each update. @ghidraAddress USA: 0x8009bf28 */
#define TRACK_MOTION_LATERAL_DAMPING 0.2
/**
 * Fraction of forward velocity removed each update while the rear contact has a track contact.
 *
 * @ghidraAddress USA: 0x8009bf30
 */
#define TRACK_MOTION_LONGITUDINAL_DAMPING 0.01
/** Forward offset of the render position from the rear endpoint. @ghidraAddress USA: 0x8009bf38 */
#define TRACK_MOTION_RENDER_POSITION_OFFSET 0.1
/**
 * Health below which the racer explodes and adds one to the score of racer 0.
 *
 * @ghidraAddress USA: 0x8009bf40
 */
#define TRACK_MOTION_DEFEAT_HEALTH 50.0f

/**
 * Advance the racer along the track and update both chassis contacts.
 * Damp the velocity, move the rear endpoint through the track probe, rebuild the front endpoint,
 * up vector, and aim direction from the path, and destroy the racer when its health falls below
 * TRACK_MOTION_DEFEAT_HEALTH, it falls behind racer 0, or its rear contact forces a detach.
 *
 * @param racer Chase-formation racer to move.
 * @ghidraAddress USA: 0x800ac38c
 */
void IntegrateRacerTrackConstrainedMotion(RacerPhysicsStateCandidate *racer);

#endif
