#ifndef XG1_SHOTDISPATCH_H
#define XG1_SHOTDISPATCH_H

/**
 * @file
 * Damage, impact, beam, and aiming constants of the racer shot and beam dispatcher.
 */

#include "n64/weapon/pooledshots.h"

/** Damage profiles, impact scatter, shot lifetime, and barrel spacing. */
enum {
    RACER_SHOT_DAMAGE_PROFILE_COUNT = 3,  /*!< Damage values, indexed by operations zero to two. */
    RACER_SHOT_IMPACT_RANDOM_RANGE = 30,  /*!< Random divisor of each impact scatter component. */
    RACER_SHOT_IMPACT_RANDOM_CENTER = 15, /*!< Value subtracted to centre the impact scatter. */
    RACER_SHOT_INITIAL_TICKS = 200,       /*!< Updates that a newly fired shot remains in flight. */
    RACER_SHOT_BARREL_OFFSET = 20         /*!< Lateral distance of a small shot from the centre. */
};

/**
 * Damage of the beam operation.
 * @ghidraAddress USA: 0x8009cc88
 */
#define RACER_SHOT_BEAM_DAMAGE (1.0f / 12.0f)
/**
 * Damage of a large shot.
 * @ghidraAddress USA: 0x8009cc8c
 */
#define RACER_SHOT_LARGE_DAMAGE 2.0f
/**
 * Damage of a small shot.
 * @ghidraAddress USA: 0x8009cc90
 */
#define RACER_SHOT_SMALL_DAMAGE 3.0f
/**
 * Beam length added by each beam request, in world units.
 * @ghidraAddress USA: 0x8009ccb0
 */
#define RACER_BEAM_EXTENSION_PER_REQUEST 5.0
/**
 * Double-precision beam length at which the extension stops, in world units.
 * @ghidraAddress USA: 0x8009ccb8
 */
#define RACER_BEAM_MAXIMUM_LENGTH 50.0
/**
 * Single-precision beam length stored once the extension arrives at the maximum.
 * @ghidraAddress USA: 0x8009ccc0
 */
#define RACER_BEAM_MAXIMUM_LENGTH_FLOAT 50.0f
/**
 * Largest forward distance along the aim at which a racer can be a shot target.
 * @ghidraAddress USA: 0x8009ccc8
 */
#define RACER_SHOT_TARGET_DISTANCE_LIMIT 4096.0
/**
 * Speed added to the firing racer's frame displacement to give the shot speed.
 * @ghidraAddress USA: 0x8009ccd0
 */
#define RACER_SHOT_FORWARD_SPEED 100.0
/**
 * Scale of the flight time applied to the summed current and previous target velocity.
 * @ghidraAddress USA: 0x8009ccd8
 */
#define RACER_SHOT_TARGET_LEAD_SCALE 0.5
/**
 * Height added to the Y coordinate of a shot's start position.
 * @ghidraAddress USA: 0x8009cce0
 */
#define RACER_SHOT_SPAWN_HEIGHT 40.0f

#endif
