#ifndef XG1_GAMESAVEWRITE_H
#define XG1_GAMESAVEWRITE_H

/**
 * @file
 * Encoding of one driver profile into a serialised save.
 */

#include "n64/frontend/menu.h"
#include "n64/save/gamesave.h"
#include "n64/save/gamesavestate.h"

/** Number of bytes emitted for one driver profile in the save format. */
#define DRIVER_SAVE_RECORD_BYTES 31

/**
 * Append a 31-byte driver record, or measure it when the destination cursor is null.
 * Write the low sixteen points bits in big-endian order, low bytes of controller and vehicle,
 * eight finish-place counts, rating, eight name bytes, confirmation, and human-control flag.
 * Follow with the eight saved action indices. Each is the least exponent e for which 2^e is
 * at least the unsigned mask; zero and one both encode as zero.
 * The ninth runtime binding and terminating name byte are not saved.
 * @param destination Writable cursor pointer; a null cursor measures without writing bytes.
 * A nonnull cursor advances by 31 bytes, without alignment requirements for the byte buffer.
 * @param size Writable accumulated byte count, increased by 31 modulo 2 to the power 32.
 * @param profile Readable driver profile; fields are narrowed without validation.
 * @pre Cursor and count objects are nonnull, distinct, and separate from profile and output.
 * Nonnull output has at least 31 writable bytes and does not overlap the input profile.
 * Saved masks are at most 0x80000000; larger values cause original shift-loop nonprogress.
 * The profile remains readable in measurement mode, including all saved action masks.
 * @ghidraAddress USA: 0x800666b4
 */
void SerializeDriverSaveRecord(u8 **destination, u32 *size, DriverSaveProfileCandidate *profile);

#endif
