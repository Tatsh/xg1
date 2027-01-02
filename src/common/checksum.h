#ifndef XG1_CHECKSUM_H
#define XG1_CHECKSUM_H

/**
 * @file
 * Scrambled byte checksum of the save file and its parameters.
 */

#include "ultratypes.h"

/** Initial accumulator for the save-file checksum. */
#define CHECKSUM_INITIAL_VALUE 27U
/** Addend applied to the wrapping mask state before multiplication. */
#define CHECKSUM_MASK_INCREMENT 5U
/** Multiplier applied to the wrapping mask state for each byte. */
#define CHECKSUM_MASK_MULTIPLIER 21U
/** Bit offset of the eight-bit mask extracted from the previous state. */
#define CHECKSUM_MASK_BYTE_SHIFT 9
/** Number of consecutive bit weights before the shift returns to zero. */
#define CHECKSUM_WEIGHT_PERIOD 17

/**
 * Sum masked bytes with cycling bit weights and unsigned accumulator wrapping.
 * The mask state advances modulo 2^32 after each byte. Weights cycle from zero through
 * CHECKSUM_WEIGHT_PERIOD minus one. An empty input returns CHECKSUM_INITIAL_VALUE.
 * @param data Readable byte sequence of at least length bytes; may be null only for zero length.
 * @param length Number of bytes included in the checksum.
 * @return Accumulator modulo 2^32; no error indication is produced.
 * @ghidraAddress USA: 0x800708bc
 */
u32 CalculateScrambledByteChecksum(const u8 *data, u32 length);

#endif
