#ifndef XG1_N64_LIBULTRA_VIREGS_H
#define XG1_N64_LIBULTRA_VIREGS_H

/**
 * @file
 * Addresses and field masks of the video-interface registers and the macros that read and
 * write an uncached register.
 */

#include "ultratypes.h"

/** Uncached VI control register. */
#define VI_CONTROL_REG 0xa4400000
/** Uncached frame-buffer physical-origin register. */
#define VI_ORIGIN_REG 0xa4400004
/** Uncached frame-buffer pixel-width register. */
#define VI_WIDTH_REG 0xa4400008
/** Uncached half-line interrupt register. */
#define VI_INTR_REG 0xa440000c
/** Uncached current half-line and field register. */
#define VI_V_CURRENT_LINE_REG 0xa4400010
/** Current-line register bit selecting the active even or odd field. */
#define VI_FIELD_MASK 1
/** Uncached horizontal colour-burst timing register. */
#define VI_BURST_REG 0xa4400014
/** Uncached vertical half-line-count register. */
#define VI_V_SYNC_REG 0xa4400018
/** Uncached horizontal line-timing register. */
#define VI_H_SYNC_REG 0xa440001c
/** Uncached alternating horizontal line-length register. */
#define VI_LEAP_REG 0xa4400020
/** Uncached horizontal active-video start/end register. */
#define VI_H_START_REG 0xa4400024
/** Uncached vertical active-video start/end register. */
#define VI_V_START_REG 0xa4400028
/** Uncached vertical colour-burst timing register. */
#define VI_V_BURST_REG 0xa440002c
/** Uncached horizontal scale and offset register. */
#define VI_X_SCALE_REG 0xa4400030
/** Uncached vertical scale and offset register. */
#define VI_Y_SCALE_REG 0xa4400034

/** Low twelve bits containing a VI 2.10 scale. */
#define VI_SCALE_MASK 0xfff
/** Fractional ten-bit subpixel offset mask. */
#define VI_2_10_FPART_MASK 0x3ff
/** Bit position of the subpixel offset in a VI scale register. */
#define VI_SUBPIXEL_SH 16

/** Read a volatile 32-bit hardware register.
 * @param address Uncached word-aligned register address.
 * @return Register value observed by this access.
 */
#define IO_READ(address) (*(volatile u32 *)(address))
/** Write a volatile 32-bit hardware register.
 * @param address Uncached word-aligned register address.
 * @param value Word written to the register.
 */
#define IO_WRITE(address, value) (*(volatile u32 *)(address) = (value))

#endif
