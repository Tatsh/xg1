#ifndef XG1_LZHUF_H
#define XG1_LZHUF_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x8004d5cc */
void *LoadLzhufResourceIntoHeap(u32 romAddress);

/** @ghidraAddress USA: 0x80057698 */
void DecodeLzhufStream(u32 romAddress, void *destination, u32 decodedSize);

/** @ghidraAddress USA: 0x80057de0 */
void InitializeLzhufByteStream(u32 romAddress);

/** @ghidraAddress USA: 0x80057f48 */
s16 DecodeNextLzhufByte(void);

/** @ghidraAddress USA: 0x80058574 */
void DecompressLzhufRomStream(u32 romAddress, void *destination, u32 decodedSize);

#endif
