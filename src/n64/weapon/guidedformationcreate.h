#ifndef XG1_N64_GUIDEDFORMATIONCREATE_H
#define XG1_N64_GUIDEDFORMATIONCREATE_H

/**
 * @file
 * Formation variants and the constructor of a track-guided projectile formation.
 */

#include "n64/weapon/projectilecreate.h"
#include "n64/weapon/projectileformation.h"

/** Weapon formation variants and the corresponding five binary-angle entries. */
enum {
    GUIDED_FORMATION_SINGLE = 17,      /*!< Centre mount only. */
    GUIDED_FORMATION_PAIR = 18,        /*!< Inner mounts one and three. */
    GUIDED_FORMATION_WIDE_TRIPLE = 19, /*!< Centre and outer mounts zero, two, and four. */
    GUIDED_FORMATION_FOUR = 20,        /*!< All mounts except the centre. */
    GUIDED_FORMATION_FIVE = 21, /*!< Every mount; also the fallback for other weapon codes. */
    GUIDED_FORMATION_CENTER_ANGLE = 0x8000, /*!< Half-turn relative to the saved aim direction. */
    GUIDED_FORMATION_INNER_LEFT_ANGLE = 0x7e39,  /*!< Half-turn minus the inner spread angle. */
    GUIDED_FORMATION_OUTER_LEFT_ANGLE = 0x7c72,  /*!< Half-turn minus the outer spread angle. */
    GUIDED_FORMATION_INNER_RIGHT_ANGLE = 0x81c7, /*!< Half-turn plus the inner spread angle. */
    GUIDED_FORMATION_OUTER_RIGHT_ANGLE = 0x838e  /*!< Half-turn plus the outer spread angle. */
};

/** Initial lateral spread multiplier applied by subsequent formation updates.
 * @ghidraAddress USA: 0x8009cd1c
 */
#define GUIDED_FORMATION_INITIAL_SPREAD 0.5f

/** Allocate a guided controller and attempt the selected mount pattern's projectiles.
 * Copy the owner's second chassis endpoint, complete path probe, and aim into the controller. Clear
 * every member slot before spawning. Rotate saved aim against the owner's current lateral
 * axis with signed binary trigonometry, normalise it, and supply the selected mount position.
 * Request sound for the first and last attempt; failed child allocation does not stop attempts.
 * Restore the saved owner aim after the final attempt. An exhausted controller pool returns
 * without modifying owner aim or invoking child constructors.
 * @param racer Writable complete racer with finite aim/lateral vectors and valid mount storage.
 * @pre Pool and trigonometric tables are initialised. Rotated directions remain finite and
 * nonzero. Pool slots and racer storage do not overlap. Full pool slots have a 624-byte stride;
 * the formation prefix is not an allocation or copy size.
 * @ghidraAddress USA: 0x800c46b0
 */
void CreateTrackGuidedProjectileFormation(RacerPhysicsStateCandidate *racer);

#endif
