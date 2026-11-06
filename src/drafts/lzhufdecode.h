#ifndef XG1_LZHUFDECODE_DRAFT_H
#define XG1_LZHUFDECODE_DRAFT_H

#include "lzhuf.h"
#include "resource.h"

enum {
    RESOURCE_STREAM_BANK_SIZE = 1024,
    RESOURCE_STREAM_BANK_COUNT = 2,
    RESOURCE_STREAM_END = -1,
    LZHUF_WINDOW_SIZE = 4096,
    LZHUF_MAX_MATCH = 60,
    LZHUF_MATCH_THRESHOLD = 2,
    LZHUF_LITERAL_COUNT = 256,
    LZHUF_SYMBOL_COUNT = LZHUF_LITERAL_COUNT - LZHUF_MATCH_THRESHOLD + LZHUF_MAX_MATCH,
    LZHUF_TREE_SIZE = LZHUF_SYMBOL_COUNT * 2 - 1,
    LZHUF_ROOT = LZHUF_TREE_SIZE - 1,
    LZHUF_REBUILD_FREQUENCY = 0x8000,
    LZHUF_POSITION_LOW_BITS = 6,
    LZHUF_POSITION_LOW_MASK = (1 << LZHUF_POSITION_LOW_BITS) - 1
};

typedef struct {
    u32 nextRomAddress;
    u32 remainingSize;
    u32 bank;
    u32 cursor;
    u32 availableSize;
    u32 prefetchSize;
} ResourceStreamState;

/** @ghidraAddress USA: 0x80157a20 */
extern u16 g_awLzhufNodeFrequencies[LZHUF_TREE_SIZE + 1];
/** @ghidraAddress USA: 0x80157f10 */
extern s16 g_anLzhufNodeParents[LZHUF_TREE_SIZE + LZHUF_SYMBOL_COUNT];
/** @ghidraAddress USA: 0x80158670 */
extern u16 g_awLzhufNodeChildren[LZHUF_TREE_SIZE];
/** @ghidraAddress USA: 0x80158b56 */
extern u16 g_wLzhufInputBitBuffer;
/** @ghidraAddress USA: 0x80158b58 */
extern u8 g_bLzhufInputBitCount;
/** @ghidraAddress USA: 0x80158b5c */
extern ResourceStreamState *g_pLzhufStreamTransferState;
/** @ghidraAddress USA: 0x80166cb0 */
extern u8 g_abResourceStreamDmaBuffers[RESOURCE_STREAM_BANK_COUNT][RESOURCE_STREAM_BANK_SIZE];
/** @ghidraAddress USA: 0x80168a28 */
extern OSIoMesg g_adResourceStreamIoMessage;
/** @ghidraAddress USA: 0x80095af8 */
extern const u8 g_abLzhufPositionCodes[LZHUF_LITERAL_COUNT];
/** @ghidraAddress USA: 0x80095bf8 */
extern const u8 g_abLzhufPositionLengths[LZHUF_LITERAL_COUNT];
/** @ghidraAddress USA: 0x80056ba0 */
s32 ReadLzssStreamByte(ResourceStreamState *stream);
/** @ghidraAddress USA: 0x80057324 */
void InitializeLzhufTree(void);
/** @ghidraAddress USA: 0x80057428 */
void RebuildLzhufTree(void);

#endif
