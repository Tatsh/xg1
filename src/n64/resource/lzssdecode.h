#ifndef XG1_N64_LZSSDECODE_H
#define XG1_N64_LZSSDECODE_H

/**
 * @file
 * History layout and token parameters of the LZSS decoder.
 */

#include "n64/resource/lzhufdecode.h"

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

#endif
