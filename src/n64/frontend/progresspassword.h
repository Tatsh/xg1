#ifndef XG1_N64_PROGRESSPASSWORD_H
#define XG1_N64_PROGRESSPASSWORD_H

/**
 * @file
 * Encoding and decoding of the six-character progress-unlock password.
 */

#include "ultratypes.h"

/** Progress-password character counts and numeric radix. */
enum {
    PROGRESS_PASSWORD_RADIX = 29,      /*!< Entries in the custom character alphabet. */
    PROGRESS_PASSWORD_DIGITS = 6,      /*!< Four payload digits followed by two checksum digits. */
    PROGRESS_PASSWORD_BUFFER_BYTES = 7 /*!< Six mutable characters and a terminating byte. */
};

/**
 * Password alphabet BCDFGHJKLMNPQRSTVWXZ123456789, followed by a null byte.
 * Numeric indices zero through 28 correspond to the listed characters. Lowercase ASCII
 * versions of the letters are accepted by decoding; digits have only their literal form.
 * @ghidraAddress USA: 0x80096804
 */
extern const char g_szProgressPasswordAlphabet[PROGRESS_PASSWORD_RADIX + 1];

/**
 * Encode live progression as six alphabet characters followed by a null byte.
 * Pack twelve track unlock flags in index order, then second-series, third-series,
 * and secret-racer unlock flags, treating each nonzero word as true. Append secret-racer
 * level bits zero then one, reversing their order in the low two payload bits. Ignore
 * higher level bits, track twelve, and other save fields. XOR the 17-bit payload with
 * 0x7368 and emit four base-29 digits, least significant first. Digits four and five
 * are (digit zero + digit two) and (digit one + digit three), respectively, modulo 29.
 * Convert all six numeric digits through g_szProgressPasswordAlphabet. Save data is read
 * without modification; bytes beyond the terminator are preserved.
 * @param buffer At least seven writable bytes, disjoint from the alphabet and live save.
 * A null pointer is invalid. Existing buffer contents are ignored.
 * @pre Calls are serial with progression updates and save operations.
 * @ghidraAddress USA: 0x800692d0
 */
void EncodeProgressUnlockPassword(char *buffer);

/**
 * Decode a six-character password and replace the corresponding live progression state.
 * Normalise each character in turn to a numeric alphabet index, accepting listed uppercase
 * characters and their lowercase ASCII letter equivalents. An invalid character stops
 * immediately; preceding bytes remain normalised and following bytes are untouched.
 * After all six conversions, require digit four to equal (digit zero + digit two) modulo
 * 29, digit five to equal (digit one + digit three) modulo 29, and byte six to equal zero.
 * Reconstruct four little-endian base-29 digits and XOR the protocol mask 0x7368.
 * Its lowest two bits supply the secret-racer level in reversed bit order. The next three
 * bits supply secret-racer, third-series, and second-series unlocks. The next twelve bits
 * overwrite track unlocks from index eleven down to zero. Track twelve and other save data
 * are preserved. Higher payload bits are accepted and ignored. Unlocks are replaced,
 * including clearing existing values, rather than merged with previous progress.
 * @param buffer At least seven readable bytes, with the first six writable and disjoint
 * from the alphabet and live game-save storage. A null pointer is invalid.
 * @return One after complete validation and state replacement; zero on invalid input.
 * Failure never changes live progression state, but can change the input prefix.
 * @pre Calls are serial with progression updates, password entry, and save operations.
 * @ghidraAddress USA: 0x800694a8
 */
s32 DecodeProgressUnlockPassword(char *buffer);

#endif
