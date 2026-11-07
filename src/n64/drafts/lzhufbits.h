#ifndef XG1_N64_DRAFTS_LZHUF_BITS_H
#define XG1_N64_DRAFTS_LZHUF_BITS_H

#include "lzhufdecode.h"

/**
 * Refill the shared 16-bit reservoir until more than eight bits are available.
 * The active stream and its selected DMA bank must be valid. Exhausted input is replaced by
 * zero rather than propagated as EOF.
 * @param byteType Integer type for the original intermediate input conversion, s16 or s32.
 */
#define REFILL_LZHUF_BITS(byteType)                                                                \
    while (g_bLzhufInputBitCount <= 8) {                                                           \
        s32 inputByte;                                                                             \
        ResourceStreamState *input = g_pLzhufStreamTransferState;                                  \
        if (input->cursor >= input->availableSize) {                                               \
            inputByte = ReadLzssStreamByte(input);                                                 \
        } else {                                                                                   \
            inputByte = g_abResourceStreamDmaBuffers[input->bank][input->cursor++];                \
        }                                                                                          \
        inputByte = (byteType)inputByte;                                                           \
        inputByte = (s16)inputByte == RESOURCE_STREAM_END ? 0 : inputByte;                         \
        g_wLzhufInputBitBuffer |= (s16)inputByte << (8 - g_bLzhufInputBitCount);                   \
        g_bLzhufInputBitCount += 8;                                                                \
    }

#endif
