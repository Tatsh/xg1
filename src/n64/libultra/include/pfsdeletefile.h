#ifndef XG1_N64_LIBULTRA_PFSDELETEFILE_H
#define XG1_N64_LIBULTRA_PFSDELETEFILE_H

#include "io.h"

/**
 * Delete the Pak file identified by company, game, name, and extension.
 * @param[in,out] pfs Initialised Pak handle; its selected bank may change.
 * @param companyCode Nonzero sixteen-bit company identifier.
 * @param gameCode Nonzero game identifier.
 * @param gameName Readable sixteen-byte encoded game name.
 * @param extensionName Readable four-byte encoded extension.
 * @return Zero on success, or an SDK validation, identity, lookup, or storage error.
 * @pre Caller serialises Pak access. Handle and identity buffers remain valid throughout the
 * synchronous operation. Storage errors can occur after partial Pak metadata updates.
 * Only the new-pack identity-check error stops deletion; other identity-check errors are ignored.
 * A successful lookup must provide a valid directory index. Page chains must terminate, and
 * every traversed bank must be below the bank count. Inode writes precede the directory write
 * and are not rolled back on failure. The directory's stored byte at offset nine is preserved
 * during deletion.
 * @ghidraAddress USA: 0x8008cad0
 */
s32 osPfsDeleteFile(OSPfs *pfs, u16 companyCode, u32 gameCode, u8 *gameName, u8 *extensionName);

#endif
