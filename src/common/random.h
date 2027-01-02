#ifndef XG1_RANDOM_H
#define XG1_RANDOM_H

/**
 * @file
 * Bounded sixteen-bit game random generator and the 64-bit mixed random generator.
 */

#include "ultratypes.h"

/** First bounded RNG state word, XOR-mixed with the second and rotated left.
 * @ghidraAddress USA: 0x8009578c
 */
extern u16 g_wBoundedRandomXorState;

/** Second bounded RNG state word, subtract/XOR-mixed and rotated right.
 * @ghidraAddress USA: 0x8009578e
 */
extern u16 g_wBoundedRandomAddState;

/** Advance the two-word generator and return a signed bounded remainder.
 * @param limit Nonzero signed divisor.
 * @return Signed 16-bit remainder of the generated nonnegative 15-bit value.
 * @pre The generator state is initialised and calls are serialised with state seeding.
 * @ghidraAddress USA: 0x80056a9c
 */
s16 GenerateBoundedGameRandom(s16 limit);

/** State of the 64-bit mixed random generator.
 * @ghidraAddress USA: 0x80096050
 */
extern u64 g_qwGameRandomState;

/** Advance the 64-bit mixed generator and return bits of its new state.
 * Multiply the state by 1103515245 and add 12345 modulo 2^64, then replace it with the XOR of
 * the state shifted left by 15 and the state shifted right by 27.
 * @return Bits 4 through 35 of the new state.
 * @ghidraAddress USA: 0x8005da90
 */
u32 NextMixed64RandomValue(void);

/** Replace the 64-bit mixed generator state with a zero-extended seed.
 * @param seed New value of the low 32 bits of the state.
 * @ghidraAddress USA: 0x8005da70
 */
void SeedMixed64RandomGenerator(u32 seed);

#endif
