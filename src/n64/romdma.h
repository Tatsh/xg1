#ifndef XG1_ROMDMA_H
#define XG1_ROMDMA_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x8004d128 */
s32 ReadRomDmaBlocking(u32 romAddress, void *destination, u32 size);

#endif
