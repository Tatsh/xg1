#ifndef XG1_LZHUF_H
#define XG1_LZHUF_H

/**
 * @file
 * Loading and decoding of LZHUF resources from ROM, in one call or one byte at a time.
 */

#include "ultratypes.h"

/**
 * Load a size-prefixed LZHUF resource into the main resource heap.
 * The original capacity check triggers a breakpoint; it does not provide a recoverable error.
 * @param romAddress ROM address of the decoded-size word followed by compressed bytes.
 * @return Decoded resource base allocated from the current main resource heap.
 * @pre The resource header is readable and the heap has sufficient capacity.
 * @ghidraAddress USA: 0x8004d5cc
 */
void *LoadLzhufResourceIntoHeap(u32 romAddress);

/**
 * Decode a ROM stream into memory using shared adaptive Huffman and DMA state.
 * Initialisation and DMA occur even for zero output length. The final match is copied completely
 * and can exceed the requested length by up to 59 bytes. This routine is not reentrant.
 * @param romAddress ROM address of compressed bytes without a decoded-size header.
 * @param destination Writable output, with decodedSize plus 59 bytes of capacity when nonzero.
 * @param decodedSize Requested output length in bytes; zero still initialises decoder state.
 * @pre The compressed stream is readable; no other decoder may use the shared state concurrently.
 * @ghidraAddress USA: 0x80057698
 */
void DecodeLzhufStream(u32 romAddress, void *destination, u32 decodedSize);

/**
 * Reset the byte-at-a-time decoder and start its first ROM prefetch.
 * The first 4,036 dictionary bytes are zeroed; the final 60 retain their previous values.
 * Initialisation replaces shared bit/Huffman state and any previous byte stream.
 * @param romAddress ROM address of compressed bytes without a decoded-size header.
 * @pre The initial 1,024-byte ROM transfer is readable and shared decoder state is exclusive.
 * @ghidraAddress USA: 0x80057de0
 */
void InitializeLzhufByteStream(u32 romAddress);

/**
 * Return one decoded byte and preserve any pending dictionary match for the next call.
 * Overlapping matches read the dictionary after preceding writes. Exhausted compressed input
 * becomes zero bits rather than an EOF result; callers must supply the decoded output length.
 * @return Decoded byte in the range zero through 255; no stream-end sentinel is returned.
 * @pre Initialise with InitializeLzhufByteStream. Shared decoder state must remain exclusive.
 * @ghidraAddress USA: 0x80057f48
 */
s16 DecodeNextLzhufByte(void);

/**
 * Invoke DecodeLzhufStream with the same arguments and shared-state restrictions.
 * @param romAddress ROM address of compressed bytes without a decoded-size header.
 * @param destination Writable output, with decodedSize plus 59 bytes of capacity when nonzero.
 * @param decodedSize Requested output length in bytes.
 * @pre The compressed stream is readable and shared decoder state is exclusive.
 * @ghidraAddress USA: 0x80058574
 */
void DecompressLzhufRomStream(u32 romAddress, void *destination, u32 decodedSize);

#endif
