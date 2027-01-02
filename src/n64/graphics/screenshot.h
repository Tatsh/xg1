#ifndef XG1_N64_SCREENSHOT_H
#define XG1_N64_SCREENSHOT_H

/**
 * @file
 * Export of a blurred RGBA5551 image to a numbered TGA file through the monitor host-transfer
 * services.
 */

#include "ultratypes.h"

/** Native capture dimensions, TGA storage, and RGBA5551 conversion parameters. */
enum {
    SCREENSHOT_WIDTH = 320,     /*!< Pixels in each captured row. */
    SCREENSHOT_HEIGHT = 240,    /*!< Rows exported from bottom to top. */
    SCREENSHOT_ROW_BYTES = 960, /*!< Three BGR bytes per pixel in the shared row buffer. */
    SCREENSHOT_FILENAME_BYTES =
        128, /*!< Local formatted filename capacity including its terminator. */
    SCREENSHOT_HOST_OPEN_MODE =
        0, /*!< Screenshot open-mode value; host interpretation is unproved. */
    SCREENSHOT_TGA_HEADER_BYTES = 18, /*!< Complete uncompressed true-colour TGA header. */
    SCREENSHOT_NEIGHBORS = 8,         /*!< Adjacent flat offsets, including diagonal samples. */
    SCREENSHOT_CHANNEL_MAXIMUM = 31,  /*!< Maximum five-bit channel and mask-weight denominator. */
    SCREENSHOT_BLUE_SHIFT = 1,        /*!< Blue channel starts above the RGBA5551 alpha bit. */
    SCREENSHOT_GREEN_SHIFT = 6,       /*!< Green channel starts at bit six. */
    SCREENSHOT_RED_SHIFT = 11,        /*!< Red channel occupies the highest five bits. */
    SCREENSHOT_CHANNEL_EXPANSION = 3, /*!< Expand five-bit channels by multiplying by eight. */
    SCREENSHOT_AVERAGE_SHIFT = 3 /*!< Truncate the mean of eight neighbouring channel samples. */
};

/** Signed decimal sequence appended to screenshot names and incremented before opening.
 * @ghidraAddress USA: 0x80097404
 */
extern s32 g_nScreenshotSequenceNumber;
/** Original percent-s, percent-d, dot-tga filename format including the terminator.
 * @ghidraAddress USA: 0x8004c390
 */
extern const char g_szScreenshotFilenameFormat[9];
/** Mutable native 320-by-240, 24-bit, bottom-origin TGA header written before pixel rows.
 * @ghidraAddress USA: 0x800973f0
 */
extern u8 g_abScreenshotTgaHeader[SCREENSHOT_TGA_HEADER_BYTES];
/** Shared single-row BGR output storage overwritten once for every captured row.
 * @ghidraAddress USA: 0x8015d370
 */
extern u8 g_abScreenshotBgrScanline[SCREENSHOT_ROW_BYTES];

/** Export a bottom-up TGA with an eight-neighbour masked blur through the cartridge monitor.
 * The mask uses its low five bits, including bit zero. Weight is thirty-one minus that value.
 * For each five-bit colour channel, average eight adjacent samples, blend the difference with
 * the centre using the weight, multiply by eight, and divide by thirty-one toward zero. Emit
 * blue, green, red bytes. Channel expansion produces a maximum of 248 without bit replication.
 * Flat neighbours cross row boundaries and read beyond image edges without clipping.
 * Format the filename, reread and increment the global sequence, then open with mode zero.
 * Write the header and all 240 rows and close even if opening or writing reports failure.
 * @param name Readable terminated filename prefix; formatted output must fit 128 bytes.
 * @param current Readable 320-by-240 native RGBA5551 image with 321 readable halfwords before
 * and after the image, all within its backing allocation.
 * @param mask Readable 320-by-240 array supplying the low-five-bit inverse blur weights.
 * @pre Monitor host-transfer services are available. Input allocations remain readable through
 * all transfers and do not overlap the shared output row. The function is not reentrant.
 * @ghidraAddress USA: 0x8006a3d8
 */
void ExportMaskedBlurScreenshotTga(const char *name, u16 *current, u16 *mask);

#endif
