#ifndef XG1_LZHUFDECODE_DRAFT_H
#define XG1_LZHUFDECODE_DRAFT_H

#include "common/lzhuftree.h"
#include "n64/lzhuf.h"
#include "n64/resource.h"

/** Buffered ROM stream dimensions and exhausted-input result. */
enum {
    RESOURCE_STREAM_BANK_SIZE = 1024, /*!< Maximum readable bytes per DMA bank. */
    RESOURCE_STREAM_BANK_COUNT = 2,   /*!< Alternating readable and prefetched banks. */
    RESOURCE_STREAM_END = -1 /*!< Byte-reader result after prefetched input is exhausted. */
};

/** Complete 24-byte state for a double-buffered ROM byte stream. */
typedef struct {
    u32 nextRomAddress; /*!< ROM address of the next transfer, advanced by logical bytes. */
    u32 remainingSize;  /*!< Logical compressed bytes not yet scheduled for transfer. */
    u32 bank;           /*!< Current readable DMA bank, zero or one. */
    u32 cursor;         /*!< Index of the next unread byte in the selected bank. */
    u32 availableSize;  /*!< Logical readable byte count in the selected bank. */
    u32 prefetchSize;   /*!< Logical byte count in the prefetched bank, zero at end of input. */
} ResourceStreamState;

/** Persistent transfer state for the byte-at-a-time LZHUF decoder.
 * @ghidraAddress USA: 0x80159bb0
 */
extern ResourceStreamState g_sLzhufByteStreamState;

/** Shared high-bit-first 16-bit compressed-input reservoir.
 * @ghidraAddress USA: 0x80158b56
 */
extern u16 g_wLzhufInputBitBuffer;
/** Number of available compressed bits in the shared reservoir.
 * @ghidraAddress USA: 0x80158b58
 */
extern u8 g_bLzhufInputBitCount;
/** Writable active ROM stream used by the shared LZHUF bit reader.
 * @ghidraAddress USA: 0x80158b5c
 */
extern ResourceStreamState *g_pLzhufStreamTransferState;
/** Alternating DMA byte banks shared by the compressed-resource readers.
 * @ghidraAddress USA: 0x80166cb0
 */
extern u8 g_abResourceStreamDmaBuffers[RESOURCE_STREAM_BANK_COUNT][RESOURCE_STREAM_BANK_SIZE];
/** Reused DMA request object for compressed-resource bank transfers.
 * @ghidraAddress USA: 0x80168a28
 */
extern OSIoMesg g_adResourceStreamIoMessage;
/** Distance-prefix values indexed by the next eight compressed bits.
 * @ghidraAddress USA: 0x80095af8
 */
extern const u8 g_abLzhufPositionCodes[LZHUF_LITERAL_COUNT];
/** Encoded distance-prefix lengths indexed by the next eight compressed bits.
 * @ghidraAddress USA: 0x80095bf8
 */
extern const u8 g_abLzhufPositionLengths[LZHUF_LITERAL_COUNT];
/** Switch to the prefetched ROM bank and return its first byte, scheduling another transfer.
 * Wait for a pending transfer, swap banks, reset the cursor, and update logical byte counts.
 * Transfers round up to eight bytes; logical extents retain the unrounded counts.
 * @param stream Writable complete stream whose current bank is exhausted.
 * @return Next unsigned byte, or RESOURCE_STREAM_END when no prefetched bytes remain.
 * @pre Stream bank and counters are initialised. DMA buffers, completion queue, and PI services
 * are available, and any final rounded transfer remains inside readable ROM storage.
 * @ghidraAddress USA: 0x80056ba0
 */
s32 ReadLzssStreamByte(ResourceStreamState *stream);
/** Initialise all symbol frequencies to one and build the initial paired-child Huffman tree.
 * Set the frequency sentinel to 65535 and the root parent to zero.
 * @pre The shared tree arrays are writable and exclusively owned for the call.
 * @ghidraAddress USA: 0x80057324
 */
void InitializeLzhufTree(void);

#endif
