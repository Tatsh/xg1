#ifndef XG1_GU_H
#define XG1_GU_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x8007c600 */
f32 SquareRootFloat(f32 value);

/** @ghidraAddress USA: 0x8007d158 */
void guMtxL2F(f32 destination[4][4], const u32 source[16]);

#endif
