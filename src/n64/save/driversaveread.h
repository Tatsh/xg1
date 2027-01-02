#ifndef XG1_N64_DRIVERSAVEREAD_H
#define XG1_N64_DRIVERSAVEREAD_H

/**
 * @file
 * Decoding of one driver profile from a serialised save.
 */

#include "n64/save/gamesavestate.h"

/** Highest vehicle index accepted in a saved driver record. */
#define DRIVER_SAVE_MAX_VEHICLE 9

/** Highest result rating accepted in a saved driver record. */
#define DRIVER_SAVE_MAX_RATING 4

/**
 * Decode up to 31 available bytes into a runtime driver profile.
 * Points use a signed big-endian halfword. Controller, vehicle, rating, confirmation,
 * and human-control bytes are signed. Controller indices are clamped to -1 through 3,
 * vehicle indices to 0 through 9, and ratings to 0 through 4.
 * Missing fields decode as zero without consuming input. A missing points halfword
 * does not consume a lone available byte. The eight-byte name receives a terminator.
 * Eight saved action indices become single-bit masks; N64 shifts use their low five bits.
 * The ninth runtime binding and profile alignment padding are not written.
 * @param source Nonnull writable cursor object, advanced by the number of consumed bytes.
 * Its cursor must reference readable input whenever remaining is positive.
 * @param remaining Nonnull signed byte-count object, decreased only for completed reads.
 * Zero and negative counts are preserved and result in default fields.
 * @param profile Nonnull writable driver profile with its full runtime extent.
 * @pre Cursor and count objects are distinct and separate from input and profile storage.
 * Input and profile storage do not overlap.
 * @ghidraAddress USA: 0x80067318
 */
void DeserializeDriverSaveRecord(const u8 **source,
                                 s32 *remaining,
                                 DriverSaveProfileCandidate *profile);

#endif
