#ifndef XG1_PACKEDGEOMETRY_H
#define XG1_PACKEDGEOMETRY_H

/**
 * @file
 * Byte and 16-bit reads from an LZHUF-compressed geometry stream in the cartridge.
 */

#include "ultratypes.h"

/**
 * Start decoding an LZHUF byte stream through InitializeLzhufByteStream.
 *
 * @param romAddress The cartridge address of the compressed stream.
 * @ghidraAddress USA: 0x8004f830
 */
void InitializePackedGeometryByteDecoder(u32 romAddress);

/**
 * Decode the next byte of the current LZHUF stream.
 *
 * @return The decoded byte.
 * @ghidraAddress USA: 0x8004f850
 */
u8 ReadPackedGeometryDecodedByte(void);

/**
 * Decode the next two bytes of the current LZHUF stream as a big-endian 16-bit value.
 *
 * @return The first byte shifted left by eight bits, combined with the second byte, from 0 to
 *     0xffff.
 * @ghidraAddress USA: 0x8004f870
 */
u32 ReadPackedGeometryDecodedWord(void);

#endif
