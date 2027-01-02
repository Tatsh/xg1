#ifndef XG1_N64_PAKVERIFY_H
#define XG1_N64_PAKVERIFY_H

/**
 * @file
 * Read and write verification of a Controller Pak through a temporary or existing save file.
 */

#include "ultratypes.h"

/** Pak verification transfer and temporary-file dimensions. */
enum {
    PAK_VERIFY_TRANSFER_BYTES = 32, /*!< First data block tested when allocation is unavailable. */
    PAK_VERIFY_FILE_BYTES = 256,    /*!< Single-page temporary file allocation. */
    PAK_VERIFY_EXTENSION_BYTES = 4  /*!< Encoded extension including zero-filled trailing bytes. */
};

/** Encoded temporary-file extension, copied to writable stack storage before SDK calls.
 * @ghidraAddress USA: 0x8004c6e4
 */
extern const u8 g_abPakVerificationExtension[PAK_VERIFY_EXTENSION_BYTES];

/**
 * Probe file creation or verify and restore the first block of an existing save file.
 * Successful temporary allocation and an existing temporary file both trigger lookup and
 * deletion; the return depends only on lookup success. A full directory or data area instead
 * probes the normal save. Missing normal saves and unwritten-file reads are accepted.
 * Otherwise, add each byte's index to a saved block, write and reread the modified block,
 * restore the original block, and compare the reread bytes. All three transfers are attempted
 * even after errors. Index addition wraps to eight bits. Delete errors are ignored.
 *
 * @param port Controller port in zero through three with an initialised shared SDK handle.
 * @return One for an accepted allocation, lookup, or read/write probe; zero for a rejected SDK
 * result or changed data. Success does not prove that deletion or all read/write paths ran.
 * @pre Pak identity fields and SDK services are initialised, and Pak access is serialised.
 * Failed reads may partially update their buffers. Restoration is attempted but can fail.
 * @ghidraAddress USA: 0x80071928
 */
s32 VerifyControllerPakFileReadWrite(s32 port);

#endif
