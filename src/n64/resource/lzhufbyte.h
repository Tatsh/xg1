#ifndef XG1_N64_LZHUF_BYTE_H
#define XG1_N64_LZHUF_BYTE_H

/**
 * @file
 * Match and dictionary state of the byte-at-a-time LZHUF decoder.
 */

#include "n64/resource/lzhufdecode.h"

/** Pending match source index in the 4,096-byte dictionary. @ghidraAddress USA: 0x80158b60 */
extern s16 g_nLzhufMatchSourceIndex;
/** Total byte length of the pending match, or zero initially. @ghidraAddress USA: 0x80158b62 */
extern s16 g_nLzhufMatchLength;
/** Bytes already returned from the pending match. @ghidraAddress USA: 0x80158b64 */
extern s16 g_nLzhufMatchBytesEmitted;
/** Next dictionary write index, wrapped after each output byte. @ghidraAddress USA: 0x80158b66 */
extern s16 g_nLzhufDictionaryWriteIndex;
/**
 * Verified dictionary view; original allocation beyond the first 4,096 bytes is unfinished.
 * Initialisation clears only the first 4,036 bytes. Never infer a larger allocation or padding
 * from this view. Every byte decoder read and write uses a wrapped dictionary index.
 * @ghidraAddress USA: 0x80158b70
 */
extern u8 g_abLzhufByteWindow[LZHUF_WINDOW_SIZE];

#endif
