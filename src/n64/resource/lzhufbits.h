#ifndef XG1_N64_LZHUF_BITS_H
#define XG1_N64_LZHUF_BITS_H

/**
 * @file
 * Refill of the input bit reservoir of the LZHUF decoder.
 */

#include "n64/resource/lzhufdecode.h"

/**
 * Refill the shared 16-bit reservoir until more than eight bits are available.
 * The active stream and its selected DMA bank must be valid. Exhausted input is replaced by
 * zero rather than propagated as EOF. Each raw byte is stored in the caller's `inputByte`.
 * @param byteType Integer type for the original intermediate input conversion, s16 or s32.
 */
#define REFILL_LZHUF_BITS(byteType)                                                                \
    while (g_bLzhufInputBitCount <= 8) {                                                           \
        s32 inputBits;                                                                             \
        ResourceStreamState *input = g_pLzhufStreamTransferState;                                  \
        if (input->cursor >= input->availableSize) {                                               \
            inputByte = ReadLzssStreamByte(input);                                                 \
        } else {                                                                                   \
            inputByte = g_abResourceStreamDmaBuffers[input->bank][input->cursor++];                \
        }                                                                                          \
        inputBits = (byteType)inputByte;                                                           \
        inputBits = (s16)inputBits == RESOURCE_STREAM_END ? 0 : inputBits;                         \
        g_wLzhufInputBitBuffer |= (s16)inputBits << (8 - g_bLzhufInputBitCount);                   \
        g_bLzhufInputBitCount += 8;                                                                \
    }

#endif
