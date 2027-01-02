#ifndef XG1_N64_LIBULTRA_PFSREADWRITEFILE_H
#define XG1_N64_LIBULTRA_PFSREADWRITEFILE_H

/**
 * @file
 * The SDK routine that reads or writes the data of a Controller Pak file, with its directory
 * status, error code, and inode-cache sentinel.
 */

#include "n64/libultra/include/io.h"

/** File occupancy, read errors, and the initial inode-cache bank sentinel. */
enum {
    DIR_STATUS_OCCUPIED = 2, /*!< File data has been written at least once. */
    PFS_ERR_BAD_DATA = 6,    /*!< Read rejected because the directory occupancy bit is absent. */
    PFS_FILE_UNCACHED_BANK = 0xff /*!< No bank's inode table has yet been read into the cache. */
};

/**
 * Transfer aligned 32-byte blocks through a Controller Pak file's page chain.
 * Other identity-check errors are ignored unless the result is PFS_ERR_NEW_PACK.
 * Nonzero flags write data; only PFS_WRITE sets an absent directory occupancy bit.
 * Bank selections and successful writes before an error are not rolled back.
 * @param pfs Nonnull configured Pak handle. Caller serialises Pak access.
 * The active bank may change even when a later operation fails.
 * @param fileNumber Directory index from zero through pfs->dir_size minus one.
 * @param flag PFS_READ for reading, PFS_WRITE for writing with occupancy update.
 * Values other than zero and one write without an occupancy update.
 * @param offset Nonnegative byte offset divisible by BLOCKSIZE.
 * @param sizeInBytes Positive byte count divisible by BLOCKSIZE.
 * @param dataBuffer Readable for writes or writable for reads for sizeInBytes bytes.
 * Successfully transferred blocks may precede an error; remaining bytes are untouched.
 * @return Zero on success, PFS_ERR_INVALID for invalid arguments or chain termination,
 * PFS_ERR_INCONSISTENT for malformed page links, PFS_ERR_NEW_PACK for an identity change,
 * PFS_ERR_BAD_DATA for an unwritten file read, or the first transport/inode error.
 * @pre Handle, buffer, and internal scratch storage do not overlap. Handle queue and
 * channel are valid. No direct file-size check occurs; page links bound the transfer.
 * @ghidraAddress USA: 0x8008d1dc
 */
s32 osPfsReadWriteFile(
    OSPfs *pfs, s32 fileNumber, u8 flag, s32 offset, s32 sizeInBytes, u8 *dataBuffer);

#endif
