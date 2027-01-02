#ifndef XG1_N64_LIBULTRA_LEOINTERRUPT_H
#define XG1_N64_LIBULTRA_LEOINTERRUPT_H

/**
 * @file
 * 64DD disk-drive registers, status and buffer-manager bits, and the SDK routines that service
 * a disk interrupt and reset the buffer manager after an abnormal transfer.
 */

#include "epirawdma.h"

/** Physical disk status address passed to handle-based raw I/O. */
#define LEO_STATUS_ADDRESS 0x05000508U
/** Physical disk buffer-manager control address passed to handle-based raw I/O. */
#define LEO_BM_CONTROL_ADDRESS 0x05000510U
/** Buffer-manager command that begins the configured transfer. */
#define LEO_BM_CONTROL_START 0x80000000U
/** Buffer-manager reset command combined with the saved control register. */
#define LEO_BM_CONTROL_RESET 0x10000000U
/** Uncached disk ASIC status register; reading acknowledges its buffer-manager interrupt. */
#define LEO_STATUS_REG (*(volatile u32 *)0xA5000508)
/** Uncached buffer-manager status register. */
#define LEO_BM_STATUS_REG (*(volatile u32 *)0xA5000510)
/** Uncached buffer-manager control register, sharing its address with the status register. */
#define LEO_BM_CONTROL_REG (*(volatile u32 *)0xA5000510)
/** Disk ASIC data-request status bit. */
#define LEO_STATUS_DATA_REQUEST 0x40000000U
/** Disk ASIC C2-transfer status bit. */
#define LEO_STATUS_C2_TRANSFER 0x10000000U
/** Disk ASIC buffer-manager error status bit. */
#define LEO_STATUS_BM_ERROR 0x08000000U
/** Disk ASIC mechanical-interrupt status bit. */
#define LEO_STATUS_MECHANICAL_INTERRUPT 0x02000000U
/** Control bit acknowledging the disk mechanical interrupt. */
#define LEO_BM_CONTROL_CLEAR_MECHANICAL_INTERRUPT 0x01000000U
/** Buffer-manager single-C1 status bit. */
#define LEO_BM_STATUS_C1_SINGLE 0x00200000U
/** Buffer-manager double-C1 status bit. */
#define LEO_BM_STATUS_C1_DOUBLE 0x00400000U
/** Additional BM status condition that makes this handler record a C1 error sector. */
#define LEO_BM_STATUS_RECORD_C1 0x02000000U
/** Clear-interrupt command written to the PI status register. */
#define LEO_PI_CLEAR_INTERRUPT 2
/** CPU cartridge-interrupt mask removed when a disk interrupt overlaps an active DMA. */
#define LEO_CART_INTERRUPT_MASK 0x00000800U
/** PI and associated CPU interrupt-enable mask restored when a transfer completes. */
#define LEO_PI_INTERRUPT_MASK 0x00100401U
/** Physical disk sector-buffer address passed to raw PI DMA. */
#define LEO_SECTOR_BUFFER_ADDRESS 0x05000400U
/** Physical disk C2-buffer address passed to raw PI DMA. */
#define LEO_C2_BUFFER_ADDRESS 0x05000000U
/** Transfer command state after the final C2 transfer has been scheduled. */
#define LEO_COMMAND_COMPLETE 2
/** Two-block transfer mode, advancing from block zero to block one. */
#define LEO_TRANSFER_TRACK 2
/** Sector-oriented read mode with relaxed late-block C1 recording. */
#define LEO_TRANSFER_SECTOR 3
/** Number of data sectors transferred per disk block. */
#define LEO_DATA_SECTORS_PER_BLOCK 85
/** Sector counter expected when the original handler receives a C2 request. */
#define LEO_C2_REQUEST_SECTOR 87
/** First sector excluded from the relaxed late-block C1 condition. */
#define LEO_C1_STRICT_SECTOR 83
/** Maximum number of C1 sector positions stored in a block record. */
#define LEO_C1_SECTOR_CAPACITY 4
/** Number of sector-sized units read from the C2 buffer by each C2 DMA. */
#define LEO_C2_SECTOR_COUNT 4
/** Sector counter sentinel immediately before the first sector of a new block. */
#define LEO_SECTOR_BEFORE_FIRST (-1)
/** Sector count allowed beyond the number of recorded C1 errors in sector mode. */
#define LEO_SECTOR_C1_WINDOW 17
/** Command failure after an unsupported command or a reset following DMA overlap. */
#define LEO_TRANSFER_COMMAND_ERROR 4
/** Error status used for a buffer-manager failure and a pending second-block transfer. */
#define LEO_TRANSFER_BM_ERROR 22
/** Error status for missing data requests or too many C1 records. */
#define LEO_TRANSFER_C1_ERROR 23
/** Error status for an unexpected sector boundary or nonzero uncorrected C2 words. */
#define LEO_TRANSFER_SECTOR_ERROR 24
/** Error status when the handler enters during an active PI DMA. */
#define LEO_TRANSFER_DMA_BUSY 29

/**
 * Service a disk interrupt using the current disk handle's transfer state.
 *
 * Poll PI activity, acknowledge mechanical requests, advance sector DMA, and collect
 * C1 error positions. C2 requests may advance a two-block transfer or complete it.
 * Raw DMA return values are ignored, as in the original handler. PI polling has no timeout.
 *
 * @return Zero for an acknowledged mechanical interrupt; one on all other paths.
 * @pre g_pDiskInterruptHandle identifies a valid handle and blockNum is zero or one.
 * @pre Active buffer addresses and sector sizes describe accessible DMA storage.
 * @pre The previous block's C2 buffer permits four aligned word reads on a block transition.
 * @pre Hardware register access occurs in the disk interrupt context.
 * @ghidraAddress USA: 0x80090810
 */
s32 __osLeoInterrupt(void);

/**
 * Reset the disk buffer manager, attempt PI event notification, and restore PI interrupts.
 *
 * The existing block error status is preserved for the resumed transfer consumer.
 * Notification is discarded if the PI event queue is absent or full.
 * @pre g_pDiskInterruptHandle identifies the interrupted disk transfer.
 * @ghidraAddress USA: 0x80090eb4
 */
void __osLeoAbnormalResume(void);

#endif
