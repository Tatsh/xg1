#ifndef XG1_N64_PAKREAD_H
#define XG1_N64_PAKREAD_H

/**
 * @file
 * Lookup, checksum verification, and loading of the Controller Pak save of the game.
 */

#include "n64/pak/controllerpak.h"

/** Save lookup, recovery hints, and the verified corrupted-data dialog. */
enum {
    PAK_LOAD_NO_FILE = -1,      /*!< Missing save directory slot. */
    PAK_LOAD_NO_SIZE_HINT = -1, /*!< Recovery is called without a requested-capacity hint. */
    PAK_LOAD_CORRUPT_TEXT = 14, /*!< Corrupted-data warning in USA string resource 7. */
    PAK_LOAD_RETRY_TEXT = 36,   /*!< RETRY button in USA string resource 7. */
    PAK_LOAD_IGNORE_TEXT = 118, /*!< IGNORE button in USA string resource 7. */
    PAK_LOAD_RETRY_RESPONSE = 0 /*!< First dialog button restarts the complete load operation. */
};

/**
 * Validate or deserialize a checksummed payload before its allocation is released.
 * @param payload Readable payload bytes, excluding the trailing checksum from the byte count.
 * The pointer is valid only during the callback; copy retained data to caller-managed storage.
 * @param payloadBytes Signed payload length, equal to file size minus four checksum bytes.
 * @return Nonzero accepts the payload. Zero opens the same retry/ignore dialog as bad checksums.
 * Callback side effects are not rolled back on rejection or retry.
 */
typedef s32 (*ControllerPakLoadPayload)(const u8 *payload, s32 payloadBytes);

/**
 * Find and load this game's Controller Pak save, verify its checksum, and invoke its reader.
 * Each retry resets success and the directory slot, identifies the accessory if necessary,
 * and repeats file lookup. A missing save exits with the current success value, normally one,
 * without invoking the reader. Other errors pass through recovery and may restart the load.
 * A nonpositive signed file size opens a corrupted-data dialog before allocation. Positive
 * files get a fresh movable allocation, zero fill, and a full SDK read. Reacquire the pointer
 * after zero fill. Verify every payload byte before calling the reader with a byte count.
 * Read retries release their allocation before restarting. Bad checksums and rejected payloads
 * offer RETRY or IGNORE; ignore clears success. Always release an allocated handle and pop
 * one request on final exit. Reader mutations remain visible even after rejection.
 * @param inputs Frontend controller records forwarded to accessory recovery.
 * @param port Valid zero-based controller port.
 * @param load Nonnull reader receiving the payload and its signed byte count.
 * @pre Shared Pak state, request stack, resource allocator, and dialog services are initialised.
 * Successful positive SDK file sizes include at least four bytes and permit an aligned trailing
 * checksum-word read. SDK transfer sizes and buffers satisfy osPfsReadWriteFile's requirements.
 * @ghidraAddress USA: 0x80072cac
 */
void LoadChecksummedControllerPakSave(MenuControllerInput *inputs,
                                      s32 port,
                                      ControllerPakLoadPayload load);

#endif
