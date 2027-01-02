#ifndef XG1_N64_ROTATINGBEAMCREATE_H
#define XG1_N64_ROTATINGBEAMCREATE_H

/**
 * @file
 * Lifetimes, constants, and the constructor of surface-aligned rotating collision beams.
 */

#include "n64/effect/rotatingbeamupdate.h"
#include "n64/weapon/weaponupdate.h"

/** Beam lifetimes selected by the finish-detection mode. */
enum {
    ROTATING_BEAM_RACE_LIFETIME = 12000,       /*!< Update count with finish detection enabled. */
    ROTATING_BEAM_UNRESTRICTED_LIFETIME = 1800 /*!< Update count with finish detection disabled. */
};

/** Dimensionless double scale of fifty for the point difference on each side of the cast.
 * @ghidraAddress USA: 0x8009ee28
 */
extern const f64 g_dRotatingBeamSurfaceCastScale;
/** Available extent of 200 world units when finish detection is disabled.
 * @ghidraAddress USA: 0x8009ee30
 */
extern const f32 g_flRotatingBeamUnrestrictedExtent;
/** Minimum available extent of ten world units permitting allocation.
 * @ghidraAddress USA: 0x8009ee34
 */
extern const f32 g_flRotatingBeamMinimumExtent;
/** Double one-third multiplier from available extent to fully deployed beam radius.
 * @ghidraAddress USA: 0x8009ee38
 */
extern const f64 g_dRotatingBeamRadiusFraction;
/** Initial base and endpoint scales, both equal to one.
 * @ghidraAddress USA: 0x8009ee40
 */
extern const f32 g_flRotatingBeamInitialScale;

/**
 * Cast across a surface point and construct a rotating beam in a shared combat-effect slot.
 * Subtract segmentPoint from surfacePoint and scale the float difference by fifty in double
 * precision. Cast from surfacePoint minus the scaled vector to surfacePoint plus the vector.
 * Use the collision service's adjusted endpoint as the beam origin. Ignore its integer result;
 * return when all normal components are zero.
 * With finish detection enabled, calculate available lateral extent from the active path
 * sample and side width, returning below ten world units. Otherwise use an extent of 200.
 * After successful allocation, install callbacks and the deferred-rendering flag, construct
 * the surface frame, initialise deployment and lifetime, and copy the racer's gravity.
 * Unused shared-slot storage is preserved. Allocation failure does not write the pool payload.
 * @param racer Readable complete racer record with valid weapon, aim, gravity, and path data.
 * @param surfacePoint Three readable world coordinates; may refer to a racer weapon mount.
 * @param segmentPoint Three readable coordinates defining the cast direction with surfacePoint;
 * may refer to another mount in the same racer.
 * @pre Collision and combat-effect services are initialised. With finish detection enabled,
 * activeSample is zero or one. Inputs and arithmetic results are finite. A nonzero collision
 * normal permits normalisation. Racer and input vectors do not overlap the allocated slot.
 * @ghidraAddress USA: 0x800fbdb0
 */
void SpawnSurfaceAlignedRotatingBeam(WeaponUpdateRacerCandidate *racer,
                                     f32 surfacePoint[3],
                                     f32 segmentPoint[3]);

#endif
