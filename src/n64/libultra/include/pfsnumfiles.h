#ifndef XG1_N64_LIBULTRA_PFSNUMFILES_H
#define XG1_N64_LIBULTRA_PFSNUMFILES_H

/**
 * @file
 * The SDK routine that counts the used and available Controller Pak directory entries.
 */

#include "n64/libultra/include/io.h"

/**
 * Count occupied directory records and report the directory's entry capacity.
 * Records with both nonzero game and company codes count as occupied. The active bank
 * is changed to zero when necessary. Outputs are written only after the complete scan.
 * Identity errors other than PFS_ERR_NEW_PACK are ignored by the original routine.
 * @param pfs Initialised writable Pak state with valid queue, channel, and directory metadata.
 * @param maximumFiles Writable output receiving pfs->dir_size on success.
 * @param usedFiles Writable output receiving the number of occupied records on success.
 * @return Zero on success, PFS_ERR_INVALID for an uninitialised handle, PFS_ERR_NEW_PACK for
 * a replaced Pak, or an error from bank selection or a directory read. Errors preserve outputs.
 * @pre Output words are disjoint from each other, Pak state, and SDK scratch storage.
 * @ghidraAddress USA: 0x8008df50
 */
s32 osPfsNumFiles(OSPfs *pfs, s32 *maximumFiles, s32 *usedFiles);

#endif
