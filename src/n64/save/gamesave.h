#ifndef XG1_GAMESAVE_H
#define XG1_GAMESAVE_H

/**
 * @file
 * Serialisation of the saved game state into a big-endian Controller Pak save.
 */

#include "ultratypes.h"

/** Header halfwords of a serialised save. */
enum {
    GAME_SAVE_SIGNATURE = ('X' << 8) | 'G', /*!< First halfword of every save. */
    /** Version written, and the oldest version read. */
    GAME_SAVE_MINIMUM_VERSION = ('0' << 8) | '1'
};

/** Serialise the saved game state, or only measure it.
 * @param destination Buffer for the save, or null to count the bytes without writing.
 * @return Number of bytes of the save.
 * @ghidraAddress USA: 0x80066ad4 */
u32 SerializeGameSaveSnapshot(u8 *destination);

/** Measure the serialised save.
 * @return Number of bytes that SerializeGameSaveSnapshot writes.
 * @ghidraAddress USA: 0x800672d8 */
u32 GetSerializedGameSaveSize(void);

/** Serialise the saved game state for a Controller Pak write.
 * @param destination Buffer of at least GetSerializedGameSaveSize bytes.
 * @return One.
 * @ghidraAddress USA: 0x800672f8 */
s32 ExportGameSaveSnapshot(u8 *destination);

#endif
