#ifndef XG1_N64_SWAYPROPUPDATE_H
#define XG1_N64_SWAYPROPUPDATE_H

/**
 * @file
 * Proximity constants and the per-frame update of swaying track props near racers.
 */

#include "n64/scene/swayproprender.h"

/** Initial squared-distance bound for nearest-racer selection, in world units squared.
 * @ghidraAddress USA: 0x8009f1f4
 */
extern const f32 g_flSwayPropSearchDistanceSquared;
/** Strict squared-distance limit for racer repulsion, in world units squared.
 * @ghidraAddress USA: 0x8009f1f8
 */
extern const f32 g_flSwayPropRepulsionDistanceSquared;
/** Double-precision multiplier of existing deflection before repulsion is subtracted.
 * @ghidraAddress USA: 0x8009f200
 */
extern const f64 g_dSwayPropProximityRetention;
/** Distance from which the racer separation is subtracted to obtain repulsion strength.
 * @ghidraAddress USA: 0x8009f208
 */
extern const f32 g_flSwayPropRepulsionRadius;
/** Double-precision multiplier of each normalised, distance-weighted repulsion component.
 * @ghidraAddress USA: 0x8009f210
 */
extern const f64 g_dSwayPropRepulsionScale;
/** Double-precision deflection damping applied on every update after optional repulsion.
 * @ghidraAddress USA: 0x8009f218
 */
extern const f64 g_dSwayPropDeflectionRetention;
/** Double-precision sine phase advance per tick after the tick first converts to float.
 * @ghidraAddress USA: 0x8009f220
 */
extern const f64 g_dSwayPropAxialPhaseRate;
/** Sine amplitude of axial motion in world units.
 * @ghidraAddress USA: 0x8009f228
 */
extern const f32 g_flSwayPropAxialAmplitude;
/** Distance subtracted from the axial offset for the optional billboard position.
 * @ghidraAddress USA: 0x8009f22c
 */
extern const f32 g_flSwayPropBillboardOffset;

/**
 * Refresh racer proximity, damp deflection, and advance axial motion and attached objects.
 * Rotating mode refreshes the nearest racer only when the low three tick and phase bits
 * agree. Select the first strictly nearer racer within the initial squared-distance bound;
 * no qualifying racer clears the cached pointer. Other updates retain the pointer.
 * A cached racer strictly inside the repulsion radius contributes normalised repulsion
 * after proximity retention. Apply deflection damping whether or not a racer contributes.
 * Compute axial motion from a float-converted tick, double phase arithmetic, and sinf.
 * Optional flare and billboard positions follow the axis from the base position, with
 * the billboard displaced by the additional offset. Preserve original component order
 * when attached objects alias each other or the prop.
 * @param object Writable complete 128-byte prop allocation.
 * @param previous Previous scene object supplied by list traversal; unused and may be null.
 * @pre Racer count and cached pointer address valid racer storage. Motion inputs and
 * intermediate arithmetic are finite, with positive separation for a contributing racer.
 * Coincident cached racer and prop enter the original division by zero without a fallback.
 * Non-null attached objects have writable renderable position prefixes.
 * @ghidraAddress USA: 0x801036d8
 */
void UpdateSwayingTrackProp(SwayingTrackPropCandidate *object, SceneObject *previous);

#endif
