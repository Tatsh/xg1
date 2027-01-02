#ifndef XG1_GAMESAVEREAD_H
#define XG1_GAMESAVEREAD_H

/**
 * @file
 * Restoration of the live and saved game state from a serialised save.
 */

#include "memory.h"
#include "n64/audio/sound.h"
#include "n64/save/driversaveread.h"
#include "n64/save/gamesave.h"
#include "n64/save/gamesavestate.h"

/** Limits applied to restored values and the race modes of progression and tournaments. */
enum {
    GAME_SAVE_FULL_VOLUME = 0x10000,       /*!< Upper clamp of the volumes, unit volume in 16.16. */
    GAME_SAVE_MAX_LABEL_MODE = 2,          /*!< Highest racer label display mode. */
    GAME_SAVE_MAX_DIFFICULTY = 2,          /*!< Highest difficulty. */
    GAME_SAVE_FIRST_PROGRESSION_MODE = 6,  /*!< Race mode of the first series. */
    GAME_SAVE_SECOND_PROGRESSION_MODE = 7, /*!< Race mode of the second series. */
    GAME_SAVE_THIRD_PROGRESSION_MODE = 8,  /*!< Race mode of the third series. */
    GAME_SAVE_TOURNAMENT_MODE = 9,         /*!< Race mode of a tournament. */
    GAME_SAVE_RESUME_PROGRESSION_MODE = 10, /*!< Race mode that resumes a saved series. */
    GAME_SAVE_RESUME_TOURNAMENT_MODE = 11,  /*!< Race mode that resumes a saved tournament. */
    GAME_SAVE_MAX_RACE_MODE = 12,           /*!< Highest race mode. */
    GAME_SAVE_MAX_PROGRESSION_STAGE = 13,   /*!< Highest stage index of a series. */
    GAME_SAVE_MAX_TOURNAMENT_RACE_TYPE = 3, /*!< Highest tournament race type. */
    GAME_SAVE_MAX_TRACK_INDEX = 17          /*!< Highest selected track index. */
};

/** Menu localisation identifier read from a save, loaded by the menu fade when it differs
 * from the current identifier.
 * @ghidraAddress USA: 0x800961a8 */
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
