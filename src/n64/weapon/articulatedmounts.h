#ifndef XG1_N64_ARTICULATEDMOUNTS_H
#define XG1_N64_ARTICULATEDMOUNTS_H

/**
 * @file
 * Hinge geometry and the update of the five articulated weapon mount positions of a racer.
 */

#include "n64/weapon/weaponrender_types.h"

/** Frame indices shared with the five racer mount positions. */
enum {
    ARTICULATED_MOUNT_ORIENTATION = 0,   /*!< Chassis direction and controller up-vector frame. */
    ARTICULATED_MOUNT_NEGATIVE_BASE = 1, /*!< Base hinge translated towards negative local X. */
    ARTICULATED_MOUNT_NEGATIVE_TIP = 2,  /*!< Tip hinge composed with the negative-X base hinge. */
    ARTICULATED_MOUNT_POSITIVE_BASE = 3, /*!< Opposing base hinge using the negated base angle. */
    ARTICULATED_MOUNT_POSITIVE_TIP = 4   /*!< Opposing tip hinge using the negated tip angle. */
};

/** First tip's local X displacement, encoded as float bits 0xc1958a7e. */
#define ARTICULATED_MOUNT_NEGATIVE_TIP_X (-18.692623138427734f)
/** Opposing tip's local X displacement, encoded as float bits 0x419144b3. */
#define ARTICULATED_MOUNT_POSITIVE_TIP_X 18.158544540405273f

/** Local X multipliers zero, negative one, negative one, one, one, copied before displacement.
 * @ghidraAddress USA: 0x8009d8ac
 */
extern const f32 g_adArticulatedWeaponMountSides[RACER_WEAPON_MOUNT_COUNT];
/** Negative-X base pivot in local model units.
 * @ghidraAddress USA: 0x8009dbd8
 */
extern const f32 g_flArticulatedMountNegativeBaseX;
/** Common base-pivot Y displacement in local model units, including its small nonzero value.
 * @ghidraAddress USA: 0x8009dbdc
 */
extern const f32 g_flArticulatedMountBaseY;
/** Common base-pivot Z displacement in local model units, including its small nonzero value.
 * @ghidraAddress USA: 0x8009dbe0
 */
extern const f32 g_flArticulatedMountBaseZ;
/** Common tip-pivot Y displacement in local model units.
 * @ghidraAddress USA: 0x8009dbe4
 */
extern const f32 g_flArticulatedMountTipY;
/** Common tip-pivot Z displacement in local model units.
 * @ghidraAddress USA: 0x8009dbe8
 */
extern const f32 g_flArticulatedMountTipZ;
/** Positive-X base pivot in local model units; not inferred by negating the other pivot.
 * @ghidraAddress USA: 0x8009dbec
 */
extern const f32 g_flArticulatedMountPositiveBaseX;

/**
 * Update displacement and compute active projectile mount positions from a two-sided hinge chain.
 * Always calculate attachment displacement and add the entry racer's world position, even if
 * no mount is active. Build every hinge frame and configuration yaw before testing mask bits.
 * Mount zero uses the translated configuration yaw. Mounts one through four still perform the
 * translation call, then overwrite its result with yaw times the corresponding hinge frame.
 * Each active result is composed with chassis orientation, transformed at the local origin,
 * and added to the controller position. Inactive mount positions are unchanged.
 * @param controller Writable controller view with valid racer and mountConfiguration references.
 * @pre The racer reference captured on entry remains valid and has five writable mount positions.
 * Orientation helper fallbacks apply to degenerate chassis direction and controller up vectors.
 * Angles, coordinates, and matrix arithmetic are finite. Input structures and local matrix
 * storage do not overlap. Displacement and matrix services are initialised. Only the low five
 * activeMountMask bits are tested. Controller matrix caches are not written by this routine.
 * @ghidraAddress USA: 0x800d1474
 */
void UpdateArticulatedWeaponMounts(RacerWeaponControllerCandidate *controller);

#endif
