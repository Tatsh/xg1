#ifndef XG1_GAMESAVEREAD_H
#define XG1_GAMESAVEREAD_H

#include "memory.h"
#include "n64/audio/sound.h"
#include "n64/save/driversaveread.h"
#include "n64/save/gamesave.h"
#include "n64/save/gamesavestate.h"

enum {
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

/**
 * Restore game settings and records from a big-endian save.
 * @param source Input buffer with at least remaining readable bytes for a positive count.
 * @param remaining Number of available bytes.
 * @return Zero for an invalid signature or an unsupported older version, otherwise one.
 * @ghidraAddress USA: 0x80067710
 */
s32 DeserializeGameSave(const u8 *source, s32 remaining);

#endif
