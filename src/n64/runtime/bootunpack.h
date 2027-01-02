#ifndef XG1_N64_BOOTUNPACK_H
#define XG1_N64_BOOTUNPACK_H

/**
 * @file
 * The cartridge boot stub that expands the LZSS runtime image and enters it, and the symbols of
 * the packed image it copies.
 */

#include "common/libultra/include/ultratypes.h"

/** Enter the cartridge bootstrap, installing its stack before unpacking the game image.
 * The two empty zero-fill ranges are present in the original entry sequence.
 * @ghidraAddress USA: 0x8004b400
 */
void ramMain(void);

/** Expand the staged LZSS runtime image over its boot stub and enter the restored runtime.
 * Wait for the serial interface before setting the PIF game-started bit, copy the packed image
 * to the upper-RDRAM staging area, then unpack with a 4 KiB circular history buffer. Flush the
 * data cache before calling the restored runtime entry point.
 * @pre The packed boot image and its size header are valid and the staging destination is free.
 * @ghidraAddress USA: 0x8004b498
 */
void UnpackBootPayloadAndExecute(void);

/** Flush the data cache using the boot stub's handwritten cache loop.
 * @ghidraAddress USA: 0x8004b464
 */
void osWritebackDCacheAll_8004B464(void);

/** Enter the unpacked runtime image, starting with its zero-fill and bootstrap sequence.
 * @ghidraAddress USA: 0x8004b8a0
 */
void StartGameRuntime(void);

/** Absolute linker value giving the boot image's byte count, used as a signed copy bound. */
extern char g_nBootImageCopyBytes;

/** Upper-RDRAM staging area for the packed runtime before in-place expansion.
 * @ghidraAddress USA: 0x8024b8a0
 */
extern u8 g_abBootPackedImageStage[];

#endif
