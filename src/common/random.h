#ifndef XG1_RANDOM_H
#define XG1_RANDOM_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x8009578c */
extern u16 g_wBoundedRandomXorState;

/** @ghidraAddress USA: 0x8009578e */
extern u16 g_wBoundedRandomAddState;

/** @ghidraAddress USA: 0x80056a9c */
s16 GenerateBoundedGameRandom(s16 limit);

/** @ghidraAddress USA: 0x80096050 */
extern u64 g_qwGameRandomState;

/** @ghidraAddress USA: 0x8005da90 */
u32 NextMixed64RandomValue(void);

/** @ghidraAddress USA: 0x8005da70 */
void SeedMixed64RandomGenerator(u32 seed);

#endif
