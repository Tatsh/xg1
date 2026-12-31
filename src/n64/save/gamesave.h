#ifndef XG1_GAMESAVE_H
#define XG1_GAMESAVE_H

#include "ultratypes.h"

enum { GAME_SAVE_SIGNATURE = ('X' << 8) | 'G', GAME_SAVE_MINIMUM_VERSION = ('0' << 8) | '1' };

/** @ghidraAddress USA: 0x80066ad4 */
u32 SerializeGameSaveSnapshot(u8 *destination);

/** @ghidraAddress USA: 0x800672d8 */
u32 GetSerializedGameSaveSize(void);

/** @ghidraAddress USA: 0x800672f8 */
s32 ExportGameSaveSnapshot(u8 *destination);

#endif
