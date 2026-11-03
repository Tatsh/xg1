#ifndef XG1_PACKEDGEOMETRY_H
#define XG1_PACKEDGEOMETRY_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x8004f830 */
void InitializePackedGeometryByteDecoder(u32 romAddress);

/** @ghidraAddress USA: 0x8004f850 */
u8 ReadPackedGeometryDecodedByte(void);

/** @ghidraAddress USA: 0x8004f870 */
u32 ReadPackedGeometryDecodedWord(void);

#endif
