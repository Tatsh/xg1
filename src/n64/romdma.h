#ifndef XG1_ROMDMA_H
#define XG1_ROMDMA_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x80056d74 */
void ReadRomWithDoubleBufferedDma(u32 romAddress, u32 size, void *destination);

/** @ghidraAddress USA: 0x8004d128 */
s32 ReadRomDmaBlocking(u32 romAddress, void *destination, u32 size);

/** @ghidraAddress USA: 0x8004d1a8 */
void ReadUnalignedRomDmaBlocking(u32 romAddress, void *destination, s32 size);

/** @ghidraAddress USA: 0x8004d714 */
void LoadLzhufResourceToBuffer(u32 romAddress, u32 *destination);

#endif
