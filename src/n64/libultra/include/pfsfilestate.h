#ifndef XG1_N64_LIBULTRA_PFSFILESTATE_H
#define XG1_N64_LIBULTRA_PFSFILESTATE_H

/**
 * @file
 * The SDK Controller Pak file-state record and the routine that fills it for one file.
 */

#include "n64/libultra/include/io.h"

/** Complete 32-byte SDK file-state record; native alignment follows the game name. */
typedef struct {
    u32 file_size;    /*!< Allocated file bytes, equal to its page count times 256. */
    u32 game_code;    /*!< Four-byte game identifier copied from the directory entry. */
    u16 company_code; /*!< Two-byte company identifier copied from the directory entry. */
    u8 ext_name[4];   /*!< Four Pak-font extension bytes, copied without conversion. */
    u8 game_name[16]; /*!< Sixteen Pak-font name bytes, copied without conversion. */
} OSPfsState;

/**
 * Read file identity and calculate allocated size by traversing its page chain.
 * Output is written only after a valid chain reaches PFS_EOF. The active bank may change.
 * @param pfs Initialised writable Pak state with valid queue, channel, and inode metadata.
 * @param fileNumber Directory slot from zero through pfs->dir_size minus one.
 * @param state Writable file-state record, separate from Pak state and SDK scratch storage.
 * @return Zero on success, PFS_ERR_INVALID for an invalid slot, handle, or empty entry,
 * PFS_ERR_NEW_PACK for an identity change, PFS_ERR_INCONSISTENT for invalid page linkage,
 * or an error from bank selection, directory reading, or inode access.
 * @pre Caller serialises Pak access. Other identity-check errors are ignored by this ROM.
 * A chain that reaches inode access must begin in an existing bank and use page indices
 * below PFS_INODE_SIZE_PER_PAGE. The traversal must terminate without overflowing its
 * signed page or byte count. An out-of-range first bank leaves the original page value unset.
 * @ghidraAddress USA: 0x8008d5e0
 */
s32 osPfsFileState(OSPfs *pfs, s32 fileNumber, OSPfsState *state);

#endif
