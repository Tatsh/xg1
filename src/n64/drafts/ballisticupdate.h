#ifndef XG1_N64_DRAFTS_BALLISTICUPDATE_H
#define XG1_N64_DRAFTS_BALLISTICUPDATE_H

#include "n64/drafts/ballisticrender.h"

/** Ballistic movement and trail update controls. */
enum {
    BALLISTIC_PROJECTILE_FLYING = 0,  /*!< Move, probe, and refresh the attached lens flare. */
    BALLISTIC_COLLISION_RADIUS = 10,  /*!< Radius passed to the active track movement probe. */
    BALLISTIC_TRAIL_TURN_CHOICES = 2, /*!< Random outcomes for retaining or reversing angle step. */
    BALLISTIC_EXPLOSION_EXCLUDED_MASK = 0 /*!< Explosion has no excluded racer bits. */
};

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
