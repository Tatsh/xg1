#ifndef XG1_GAMESAVEREAD_DRAFT_H
#define XG1_GAMESAVEREAD_DRAFT_H

#include "gamesave.h"
#include "gamesavestate.h"
#include "memory.h"
#include "sound.h"

enum {
    GAME_SAVE_SIGNATURE = ('X' << 8) | 'G',
    GAME_SAVE_MINIMUM_VERSION = ('0' << 8) | '1',
    GAME_SAVE_FULL_VOLUME = 0x10000,
    GAME_SAVE_MAX_LABEL_MODE = 2,
    GAME_SAVE_MAX_DIFFICULTY = 2,
    GAME_SAVE_FIRST_PROGRESSION_MODE = 6,
    GAME_SAVE_SECOND_PROGRESSION_MODE = 7,
    GAME_SAVE_THIRD_PROGRESSION_MODE = 8,
    GAME_SAVE_TOURNAMENT_MODE = 9,
    GAME_SAVE_RESUME_PROGRESSION_MODE = 10,
    GAME_SAVE_RESUME_TOURNAMENT_MODE = 11,
    GAME_SAVE_MAX_RACE_MODE = 12,
    GAME_SAVE_MAX_PROGRESSION_STAGE = 13,
    GAME_SAVE_MAX_TOURNAMENT_RACE_TYPE = 3,
    GAME_SAVE_MAX_TRACK_INDEX = 17
};

/** @ghidraAddress USA: 0x800961a8 */
extern u32 g_dwPendingInterfaceStringTableSelection;

/** @ghidraAddress USA: 0x80067318 */
void DeserializeDriverSaveRecord(const u8 **source,
                                 s32 *remaining,
                                 DriverSaveProfileCandidate *profile);

/**
 * @stub
 * @ghidraAddress USA: 0x80067710
 */
s32 DeserializeGameSave(const u8 *source, s32 remaining);

#endif
