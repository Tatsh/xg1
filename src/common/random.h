#ifndef XG1_RANDOM_H
#define XG1_RANDOM_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x80096050 */
extern u64 g_qwGameRandomState;

/** @ghidraAddress USA: 0x8005da90 */
u32 NextMixed64RandomValue(void);

/** @ghidraAddress USA: 0x8005da70 */
void SeedMixed64RandomGenerator(u32 seed);

#endif
