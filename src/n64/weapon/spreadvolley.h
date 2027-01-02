#ifndef XG1_N64_SPREADVOLLEY_H
#define XG1_N64_SPREADVOLLEY_H

/**
 * @file
 * Launch of a spread volley of straight projectiles from a racer.
 */

#include "n64/race/racerphysics.h"

/**
 * Launch straight projectiles with temporary lateral offsets to the racer's aim.
 * Save the original aim before helper calls. Weapon kind five selects mount indices one and
 * three with binary angles 0xfeef and 0x0111. Every other kind selects mounts one through four
 * with angles 0xfeef, 0xfccd, 0x0111, and 0x0333. For each shot, combine original aim times SDK
 * cosine with the current lateral vector times SDK sine in float precision, scale by 1/32768
 * in double precision, narrow to float, and normalise in place without a zero-length check.
 * Create an ungrouped projectile with formation index zero. Odd mount indices request sound;
 * even indices suppress it. Allocation results are ignored and never stop the remaining shots.
 * The weapon kind is captured once; helper changes to lateral vectors and mount positions
 * affect later shots. Restore the original aim bits after every launch attempt has completed.
 * @param racer Writable complete racer with five readable mount positions and a lateral vector.
 * @pre Each combined aim has finite, nonzero length suitable for unchecked normalisation.
 * Projectile helpers satisfy their pool, random, sound, and path requirements. Racer storage
 * remains valid through every helper call. Unrecovered racer and projectile fields remain
 * unfinished; this routine neither allocates nor strides objects using incomplete views.
 * @ghidraAddress USA: 0x800c44b8
 */
void FireRacerSpreadVolley(RacerPhysicsStateCandidate *racer);

#endif
