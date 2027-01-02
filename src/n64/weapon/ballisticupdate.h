#ifndef XG1_N64_BALLISTICUPDATE_H
#define XG1_N64_BALLISTICUPDATE_H

/**
 * @file
 * Launch, movement, and trail constants of the ballistic projectile and its update callback.
 */

#include "n64/weapon/ballisticrender.h"

/** Ballistic movement and trail update controls. */
enum {
    BALLISTIC_PROJECTILE_FLYING = 0,  /*!< Move, probe, and refresh the attached lens flare. */
    BALLISTIC_COLLISION_RADIUS = 10,  /*!< Radius passed to the active track movement probe. */
    BALLISTIC_TRAIL_TURN_CHOICES = 2, /*!< Random outcomes for retaining or reversing angle step. */
    BALLISTIC_EXPLOSION_EXCLUDED_MASK = 0 /*!< Explosion has no excluded racer bits. */
};

/** Constructor controls for ballistic travel and trail generation. */
enum {
    BALLISTIC_DEFERRED_RENDER = 1,    /*!< Queue the alternate display list for distance sorting. */
    BALLISTIC_INITIAL_LIFETIME = 200, /*!< Active updates before the terminal transition. */
    BALLISTIC_INITIAL_COLLISION_DELAY =
        3, /*!< Initial movement updates without collision probes. */
    BALLISTIC_INITIAL_ANGLE_RANGE = -32768, /*!< Signed argument to the original angle generator. */
    BALLISTIC_INITIAL_ANGLE_STEP = 4096,    /*!< One sixteenth of a binary turn per update. */
    BALLISTIC_UNCACHED_BUFFER = -1          /*!< No trail vertices have been generated. */
};

/** Maximum inherited speed for the double comparison. @ghidraAddress USA: 0x8009dc18 */
extern const f64 g_dBallisticInheritedSpeedLimit;
/** Capped inherited speed stored as a float. @ghidraAddress USA: 0x8009dc20 */
extern const f32 g_flBallisticInheritedSpeedLimit;
/** Forward translation before the launch rotation, in model units. */
#define BALLISTIC_LAUNCH_TRANSLATION 60.0f
/** Fixed launch rotation in degrees; the supplied hinge angle is ignored. */
#define BALLISTIC_LAUNCH_ROTATION -75.0f
/** Negative local Y sample for the launch direction. @ghidraAddress USA: 0x8009dc24 */
extern const f32 g_flBallisticDirectionSample;
/** Launch displacement in world units per update, evaluated in double precision. */
#define BALLISTIC_LAUNCH_SPEED 80.0
/** Initial maximum trail radius in world units. @ghidraAddress USA: 0x8009dc30 */
extern const f32 g_flBallisticInitialTrailRadius;
/** Fraction of maximum radius for the restart increment. @ghidraAddress USA: 0x8009dc38 */
extern const f64 g_dBallisticTrailRestartFraction;
/** Initial radius increment, forty divided by thirteen. @ghidraAddress USA: 0x8009dc40 */
extern const f32 g_flBallisticInitialRadiusStep;

/** Track-frame drift magnitude before the velocity increment doubles the vector. */
#define BALLISTIC_TRACK_DRIFT 0.7
/** Per-update displacement of old trail points along the entry velocity direction. */
#define BALLISTIC_TRAIL_ADVANCE 70.0

/**
 * Update ballistic movement, impact lifecycle, and all sixteen trail-history slots.
 * Normalise the entry velocity and velocity/up cross product before testing the phase.
 * Flying projectiles move, optionally probe collision, apply track drift, and refresh the flare.
 * A hit creates a kind-22 explosion and selects the terminal phase during the same update.
 * Terminal phase requests pool removal and releases the flare, then still updates trail history.
 * Other phases skip movement and flare operations but also update trail history.
 * @param object Writable prefix within a full 624-byte combat-effect slot.
 * @param previous Previous combat-effect list member; the callback does not read it.
 * @pre Entry velocity is nonzero. Trail point count is zero through sixteen, and the incremented
 * signed write index selects a valid history slot after wrapping. Normalisation inputs are finite
 * and nonzero. Path, collision, explosion, random, and flare dependencies are initialised.
 * The shared combat-effect update loop consumes the removal request after this callback.
 * @ghidraAddress USA: 0x800d2080
 */
void UpdateBallisticRacerProjectile(BallisticProjectilePrefix *object, void *previous);

#endif
