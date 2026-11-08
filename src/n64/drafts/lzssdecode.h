#ifndef XG1_N64_DRAFTS_LZSSDECODE_H
#define XG1_N64_DRAFTS_LZSSDECODE_H

#include "n64/drafts/lzhufdecode.h"

/** LZSS history layout and packed token parameters. */
enum {
    LZSS_WINDOW_SIZE = 4096,  /*!< Circular history size in bytes. */
    LZSS_MAX_MATCH = 18,      /*!< Maximum match length encoded by a four-bit length. */
    LZSS_MATCH_THRESHOLD = 2, /*!< Added to the length nibble before an inclusive copy loop. */
    LZSS_HISTORY_MASK = LZSS_WINDOW_SIZE - 1, /*!< History address wrap mask. */
    LZSS_FLAGS_REMAINING = 0xff00,  /*!< Sentinel bits appended above each new flag byte. */
    LZSS_FLAGS_AVAILABLE = 0x100,   /*!< Sentinel indicating that another token flag remains. */
    LZSS_LITERAL_FLAG = 1,          /*!< Low flag bit selecting an uncompressed byte. */
    LZSS_POSITION_HIGH_MASK = 0xf0, /*!< High history-position nibble in the second match byte. */
    LZSS_POSITION_HIGH_SHIFT = 4,   /*!< Shift from the packed high nibble to address bits 8..11. */
    LZSS_LENGTH_MASK = 0x0f,        /*!< Encoded length minus three. */
    LZSS_DMA_ALIGNMENT = 8          /*!< Transfer byte-count alignment for the PI DMA buffers. */
};

/**
 * Consume one available bank byte or refill through the original stream service.
 * @param result Writable integer lvalue receiving a signed 16-bit byte or RESOURCE_STREAM_END.
 * @param stream Initialised writable ResourceStreamState lvalue without expression side effects.
 * @pre The selected bank is zero or one and its readable extent matches availableSize.
 * Stream refill dependencies and the DMA completion queue are initialised.
 */
#define LZSS_READ_STREAM_BYTE(result, stream)                                                      \
    {                                                                                              \
        if ((stream).cursor >= (stream).availableSize) {                                           \
            (result) = ReadLzssStreamByte(&(stream));                                              \
        } else {                                                                                   \
            (result) = g_abResourceStreamDmaBuffers[(stream).bank][(stream).cursor++];             \
        }                                                                                          \
        (result) = (s16)(result);                                                                  \
    }

#endif
