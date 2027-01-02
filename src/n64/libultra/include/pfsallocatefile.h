#ifndef XG1_N64_LIBULTRA_PFSALLOCATEFILE_H
#define XG1_N64_LIBULTRA_PFSALLOCATEFILE_H

/**
 * @file
 * The SDK routine that creates a Controller Pak file, and its directory status codes.
 */

#include "n64/libultra/include/io.h"

/** No unused Controller Pak directory entry is available. */
#define PFS_DIR_FULL 8

/** A Controller Pak file with the requested codes and names already exists. */
#define PFS_ERR_EXIST 9

/** Allocate Controller Pak pages and write a directory entry for a new file.
 * Size rounds up to 256-byte pages. Pages can span banks; earlier inode writes are not rolled
 * back after a later failure. A zero rounded page count returns PFS_ERR_INVALID. Only
 * PFS_ERR_NEW_PACK from __osCheckId is propagated; other identity-check results are ignored.
 * The free-block query's result is also ignored before comparing its byte output with byteCount.
 * Directory status and the format-defined reserved byte are not initialised by this routine.
 * @param pfs Initialised writable Pak state, with at least one bank and valid queue/channel.
 * @param companyCode Nonzero company code, read as an unsigned sixteen-bit value.
 * @param gameCode Nonzero game code.
 * @param gameName Readable sixteen-byte Pak-encoded name, copied without a terminator check.
 * @param extensionName Readable four-byte Pak-encoded extension, copied without a terminator check.
 * @param byteCount Requested byte size; addition of 255 must fit signed 32 bits.
 * @param fileNumber Writable directory index, also updated by intermediate file searches on errors.
 * @return Zero on success; PFS_ERR_INVALID for invalid codes/state/zero rounded size,
 * PFS_ERR_NEW_PACK for changed media, PFS_ERR_EXIST for an existing file, PFS_DATA_FULL for
 * insufficient free bytes, PFS_DIR_FULL for a full directory, PFS_ERR_INCONSISTENT when the
 * bank search cannot satisfy the request, or a propagated search/inode/page/directory-write error.
 * @pre Positive byteCount is required for normal allocation. The Pak and its identifier remain
 * stable during the synchronous operation. A failed free-block query must still provide a
 * readable byte output before this routine can use it. Source and output buffers do not overlap.
 * @ghidraAddress USA: 0x8008ad30
 */
s32 osPfsAllocateFile(OSPfs *pfs,
                      u16 companyCode,
                      u32 gameCode,
                      u8 *gameName,
                      u8 *extensionName,
                      s32 byteCount,
                      s32 *fileNumber);

#endif
