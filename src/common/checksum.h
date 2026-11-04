#ifndef XG1_CHECKSUM_H
#define XG1_CHECKSUM_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x800708bc */
u32 CalculateScrambledByteChecksum(const u8 *data, u32 length);

#endif
