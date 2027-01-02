#ifndef XG1_N64_LIBULTRA_PFSREPAIRPACKID_H
#define XG1_N64_LIBULTRA_PFSREPAIRPACKID_H

/**
 * @file
 * The SDK routine that probes Controller Pak banks and rewrites damaged identity blocks, with
 * its constants and identity record.
 */

#include "n64/libultra/include/io.h"

/** Constants for probing Controller Pak banks and replacing redundant identity blocks. */
enum {
    PFS_MAX_BANKS = 62,           /*!< Maximum number of candidate banks probed. */
    PFS_BANK_PROBE_BLOCK = 0,     /*!< Destructively tested first block in each bank. */
    PFS_BANK_PROBE_MARKER = 0x80, /*!< High bit combined with the candidate bank number. */
    PFS_DEVICE_MEMORY = 1,        /*!< Device flag indicating at least one writable memory bank. */
    PFS_DEVICE_OTHER_BITS = 0xfffe, /*!< Device flags preserved from the previous identity. */
    PFS_ID_0AREA = 1,               /*!< First identity copy, read back after repair. */
    PFS_ID_1AREA = 3,               /*!< Second identity copy. */
    PFS_ID_2AREA = 4,               /*!< Third identity copy. */
    PFS_ID_3AREA = 6,               /*!< Fourth identity copy. */
    PFS_ID_COPIES = 4,              /*!< Number of redundant identity copies written. */
    PFS_ID_WRITE_FORCE = 1,         /*!< Permit writes to protected identity blocks. */
    PFS_ERR_ID_FATAL = 10           /*!< No valid ID copy, or repaired ID readback mismatch. */
};

/** One 32-byte Controller Pak identity block, stored in big-endian order. */
typedef struct {
    u32 repaired;   /*!< All bits set when repair generates the identity. */
    u32 random;     /*!< CPU count register sampled before probing the banks. */
    u64 serial_mid; /*!< Middle serial-number bits copied from the previous identity. */
    u64 serial_low; /*!< Low serial-number bits copied from the previous identity. */
    u16 deviceid;   /*!< Device flags; bit zero indicates writable memory banks. */
    u8 banks;       /*!< Number of independently writable banks discovered, from zero to 62. */
    u8 version;     /*!< Filesystem version copied from the previous identity. */
    u16 checksum;   /*!< Sum modulo 65536 of the first fourteen big-endian halfwords. */
    u16 inverted_checksum; /*!< Sum modulo 65536 of the inverses of those halfwords. */
} __OSPackId;

/**
 * Probe writable banks and replace all four Controller Pak identity copies.
 * Each probe overwrites the first block with a bank marker and inverted remaining bytes.
 * A successful bank probe must read back exactly and must not alias the primary bank.
 * Probe data is not restored. Partial identity writes are not rolled back after an error.
 * @param pfs Valid Pak handle with a configured queue and controller channel.
 * The active bank becomes zero on a successful return; failures may retain a probe bank.
 * @param badid Readable previous identity supplying serial numbers, device flags, and version.
 * @param newid Writable, eight-byte-aligned identity, separate from pfs; it may equal badid.
 * Exact aliasing replaces the previous identity in place; partial overlap is unsupported.
 * Fields may be partially updated on failure; early transport errors may precede all updates.
 * @return Zero after successful readback; otherwise the first transport error or
 * PFS_ERR_ID_FATAL when the first identity copy differs from the generated identity.
 * @pre All pointers are nonnull. Caller serialises access to the selected Controller Pak.
 * @ghidraAddress USA: 0x8008baa4
 */
s32 __osRepairPackId(OSPfs *pfs, __OSPackId *badid, __OSPackId *newid);

#endif
