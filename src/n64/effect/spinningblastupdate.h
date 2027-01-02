#ifndef XG1_N64_SPINNINGBLASTUPDATE_H
#define XG1_N64_SPINNINGBLASTUPDATE_H

/**
 * @file
 * Constants and the per-frame update of the spinning area blast.
 */

#include "n64/effect/areaexplosionupdate.h"

/** Per-update increment of the 4096-based shell interpolation weight.
 * @ghidraAddress USA: 0x8009c864
 */
extern const f32 g_flSpinningBlastWeightStep;
/** Expansion threshold at which the shell finishes.
 * @ghidraAddress USA: 0x8009c868
 */
extern const f32 g_flSpinningBlastWeightLimit;
/** Weight stored after the shell finishes expansion.
 * @ghidraAddress USA: 0x8009c86c
 */
extern const f32 g_flSpinningBlastFinalWeight;
/** Upper interpolation endpoint for integer expansion progress.
 * @ghidraAddress USA: 0x8009c870
 */
extern const f32 g_flSpinningBlastProgressMaximum;
/** Weight above which shell opacity is interpolated.
 * @ghidraAddress USA: 0x8009c874
 */
extern const f32 g_flSpinningBlastFadeWeight;
/** Initial interpolation endpoint for late shell opacity.
 * @ghidraAddress USA: 0x8009c878
 */
extern const f32 g_flSpinningBlastOpacityBase;
/** World-space damage radius multiplier, applied in double precision.
 * @ghidraAddress USA: 0x8009c880
 */
extern const f64 g_dSpinningBlastRadiusScale;
/** Falloff endpoint at the centre of the blast.
 * @ghidraAddress USA: 0x8009c888
 */
extern const f64 g_dSpinningBlastFullFalloff;
/** Double-precision radial contribution to impulse magnitude.
 * @ghidraAddress USA: 0x8009c890
 */
extern const f64 g_dSpinningBlastImpulseRange;
/** Impulse magnitude at the inclusive damage-radius boundary.
 * @ghidraAddress USA: 0x8009c898
 */
extern const f64 g_dSpinningBlastImpulseBase;
/** Mass offset in the impulse attenuation denominator.
 * @ghidraAddress USA: 0x8009c8a0
 */
extern const f64 g_dSpinningBlastMassOffset;
/** Numerator of the double-precision mass attenuation ratio.
 * @ghidraAddress USA: 0x8009c8a8
 */
extern const f64 g_dSpinningBlastMassScale;
/** Health multiplier before narrowing the velocity damping factor to float.
 * @ghidraAddress USA: 0x8009c8b0
 */
extern const f64 g_dSpinningBlastHealthDamping;

/**
 * Expand the spinning shell and apply its initial radial damage and lateral impulse.
 * Nonnegative shell phases zero and one advance the interpolation weight by 85. A weight
 * of at least 4096 finishes the shell and stores 4095. Update integer expansion progress
 * and radius through the original 4096-weight interpolation; fade opacity above weight 1460.
 * Phase zero after expansion affects every racer within maximumRadius times 86, including
 * racers excluded by includedRacerMask, then becomes phase one. An expansion that finishes
 * the shell suppresses the initial pulse. Damage varies linearly with distance. Lateral
 * impulse uses aim crossed with gravity, its sign selected by displacement dot axis.
 * Damage is applied before health-dependent damping and impulse addition to both velocity
 * histories. A finished shell requests removal independently of debris state.
 * @param object Writable complete 624-byte effect allocation with initialised shell state.
 * @param previous Unused prior-list argument; may be null.
 * @pre Racer count fits the allocated array. Pulse radius is positive. Vehicle mass plus
 * 400 permits finite division. Inputs and intermediate arithmetic are finite; float-to-integer
 * conversions fit signed 32 bits. Damage dependencies and racer parameters are initialised.
 * @ghidraAddress USA: 0x800b8e64
 */
void UpdateSpinningAreaBlast(AreaExplosion *object, void *previous);

#endif
