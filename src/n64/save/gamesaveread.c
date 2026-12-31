#include "n64/save/gamesaveread.h"

static __inline__ s32 ClampSaveValue(s32 value, s32 low, s32 high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}
#define CLAMP_SAVE_VALUE(value, low, high)                                                         \
    if ((value) < (low)) {                                                                         \
        (value) = (low);                                                                           \
    } else if ((high) < (value)) {                                                                 \
        (value) = (high);                                                                          \
    }

static __inline__ s8 ReadSaveByte(const u8 **source, s32 *remaining) {
    u8 value;
    if (*remaining >= 1) {
        value = **source;
        ++*source;
        --*remaining;
        return value;
    }
    return 0;
}

static __inline__ s16 ReadSaveHalfword(const u8 **source, s32 *remaining) {
    u32 high, low;
    const u8 *cursor;
    if (*remaining >= 2) {
        cursor = *source;
        high = *cursor++;
        low = *cursor++;
        *source = cursor;
        *remaining -= 2;
        return low | (high << 8);
    }
    return 0;
}

static __inline__ u32 ReadSaveWord(const u8 **source, s32 *remaining) {
    u32 first, second, third, fourth;
    const u8 *cursor;
    if (*remaining >= 4) {
        cursor = *source;
        first = *cursor++;
        second = *cursor++;
        third = *cursor++;
        fourth = *cursor++;
        *source = cursor;
        *remaining -= 4;
        return (first << 24) | (second << 16) | (third << 8) | fourth;
    }
    return 0;
}

s32 DeserializeGameSave(const u8 *source, s32 remaining) {
    u16 signature, version;
    s32 value;
    s32 i, j, character;

    signature = ReadSaveHalfword(&source, &remaining);
    version = ReadSaveHalfword(&source, &remaining);
    if ((signature != GAME_SAVE_SIGNATURE) | (version < GAME_SAVE_MINIMUM_VERSION)) {
        return 0;
    }
    g_dwPendingInterfaceStringTableSelection = ReadSaveWord(&source, &remaining);
    for (i = 0; i < TRACK_RECORD_COUNT; ++i) {
        if ((s8)ReadSaveByte(&source, &remaining)) {
            g_sLiveGameSave.tracks[i].unlocked = 1;
        }
        for (j = 0; j < TRACK_RECORD_RANKS; ++j) {
            g_sLiveGameSave.tracks[i].lapRecords[j].ticks = ReadSaveWord(&source, &remaining);
            for (character = 0; character < SAVE_NAME_CHARACTERS; ++character) {
                g_sLiveGameSave.tracks[i].lapRecords[j].name[character] =
                    ReadSaveByte(&source, &remaining);
            }
            g_sLiveGameSave.tracks[i].lapRecords[j].name[character] = 0;
        }
        for (j = 0; j < TRACK_RECORD_RANKS; ++j) {
            g_sLiveGameSave.tracks[i].scoreRecords[j].points = ReadSaveWord(&source, &remaining);
            for (character = 0; character < SAVE_NAME_CHARACTERS; ++character) {
                g_sLiveGameSave.tracks[i].scoreRecords[j].name[character] =
                    ReadSaveByte(&source, &remaining);
            }
            g_sLiveGameSave.tracks[i].scoreRecords[j].name[character] = 0;
        }
    }
    value = ReadSaveWord(&source, &remaining);
    CLAMP_SAVE_VALUE(value, 0, GAME_SAVE_FULL_VOLUME)
    g_sLiveGameSave.musicVolume = value;
    value = ReadSaveWord(&source, &remaining);
    CLAMP_SAVE_VALUE(value, 0, GAME_SAVE_FULL_VOLUME)
    g_sLiveGameSave.soundEffectVolume = value;
    g_sLiveGameSave.multiplayerVerticalSplit = (s8)ReadSaveByte(&source, &remaining);
    g_sLiveGameSave.threePlayerWidePanel = (s8)ReadSaveByte(&source, &remaining);
    g_sLiveGameSave.bikeLabelDisplayMode =
        ClampSaveValue((s8)ReadSaveByte(&source, &remaining), 0, GAME_SAVE_MAX_LABEL_MODE);
    if ((s8)ReadSaveByte(&source, &remaining)) {
        g_sLiveGameSave.unlocks.secondSeriesUnlocked = 1;
    }
    if ((s8)ReadSaveByte(&source, &remaining)) {
        g_sLiveGameSave.unlocks.thirdSeriesUnlocked = 1;
    }
    if ((s8)ReadSaveByte(&source, &remaining)) {
        g_sLiveGameSave.unlocks.secretRacerUnlocked = 1;
    }
    i = (s8)ReadSaveByte(&source, &remaining);
    g_sLiveGameSave.unlocks.secretRacerLevel = g_sLiveGameSave.unlocks.secretRacerLevel >= i ?
                                                   g_sLiveGameSave.unlocks.secretRacerLevel :
                                                   i;
    g_sLiveGameSave.difficulty =
        ClampSaveValue((s8)ReadSaveByte(&source, &remaining), 0, GAME_SAVE_MAX_DIFFICULTY);
    g_sLiveGameSave.weaponsEnabled = (s8)ReadSaveByte(&source, &remaining);
    g_sLiveGameSave.progressionMode = ClampSaveValue((s8)ReadSaveByte(&source, &remaining),
                                                     GAME_SAVE_FIRST_PROGRESSION_MODE,
                                                     GAME_SAVE_THIRD_PROGRESSION_MODE);
    g_sLiveGameSave.progressionPlayerCount =
        ClampSaveValue((s8)ReadSaveByte(&source, &remaining), 1, 2);
    g_sLiveGameSave.progressionStageIndex =
        ClampSaveValue((s8)ReadSaveByte(&source, &remaining), 0, GAME_SAVE_MAX_PROGRESSION_STAGE);
    g_sLiveGameSave.progressionResume = (s8)ReadSaveByte(&source, &remaining);
    g_sLiveGameSave.progressionVerticalSplit = (s8)ReadSaveByte(&source, &remaining);
    g_sLiveGameSave.progressionBikeLabelDisplayMode =
        ClampSaveValue((s8)ReadSaveByte(&source, &remaining), 0, GAME_SAVE_MAX_LABEL_MODE);
    g_sLiveGameSave.progressionDifficulty =
        ClampSaveValue((s8)ReadSaveByte(&source, &remaining), 0, GAME_SAVE_MAX_DIFFICULTY);
    g_sLiveGameSave.progressionWeaponsEnabled = (s8)ReadSaveByte(&source, &remaining);
    for (i = 0; i < GAME_SAVE_GRID_SLOTS; ++i) {
        g_sLiveGameSave.gridSlotMap[i] =
            ClampSaveValue((s8)ReadSaveByte(&source, &remaining), 0, GAME_SAVE_GRID_SLOTS - 1);
    }
    for (i = 0; i < GAME_SAVE_LOCAL_PROFILES; ++i) {
        DeserializeDriverSaveRecord(&source, &remaining, &g_sLiveGameSave.primaryPlayers[i]);
    }
    for (i = 0; i < GAME_SAVE_LOCAL_PROFILES; ++i) {
        DeserializeDriverSaveRecord(&source, &remaining, &g_sLiveGameSave.secondaryPlayers[i]);
    }
    for (i = 0; i < GAME_SAVE_AI_PROFILES; ++i) {
        DeserializeDriverSaveRecord(&source, &remaining, &g_sLiveGameSave.aiRacers[i]);
    }
    g_sLiveGameSave.firstAiProfileIndex =
        ClampSaveValue((s8)ReadSaveByte(&source, &remaining), 0, GAME_SAVE_AI_PROFILES - 1);
    g_sLiveGameSave.tournamentEntrantCount = (s8)ReadSaveByte(&source, &remaining);
    g_sLiveGameSave.tournamentStageIndex = (s8)ReadSaveByte(&source, &remaining);
    g_sLiveGameSave.tournamentRaceType = ClampSaveValue(
        (s8)ReadSaveByte(&source, &remaining), 0, GAME_SAVE_MAX_TOURNAMENT_RACE_TYPE);
    g_sLiveGameSave.tournamentResume = (s8)ReadSaveByte(&source, &remaining);
    g_sLiveGameSave.tournamentWeaponsEnabled = (s8)ReadSaveByte(&source, &remaining);
    for (i = 0; i < GAME_SAVE_CUSTOM_PROFILES; ++i) {
        DeserializeDriverSaveRecord(&source, &remaining, &g_sLiveGameSave.customRacers[i]);
    }
    g_sLiveGameSave.selectedRaceMode =
        ClampSaveValue((s8)ReadSaveByte(&source, &remaining), 0, GAME_SAVE_MAX_RACE_MODE);
    g_sLiveGameSave.selectedTrackIndex =
        ClampSaveValue((s8)ReadSaveByte(&source, &remaining), 0, GAME_SAVE_MAX_TRACK_INDEX);
    if (g_sLiveGameSave.progressionResume &&
        (g_sLiveGameSave.selectedRaceMode == GAME_SAVE_FIRST_PROGRESSION_MODE ||
         g_sLiveGameSave.selectedRaceMode == GAME_SAVE_SECOND_PROGRESSION_MODE ||
         g_sLiveGameSave.selectedRaceMode == GAME_SAVE_THIRD_PROGRESSION_MODE)) {
        g_sLiveGameSave.selectedRaceMode = GAME_SAVE_RESUME_PROGRESSION_MODE;
    } else if (g_sLiveGameSave.tournamentResume &&
               g_sLiveGameSave.selectedRaceMode == GAME_SAVE_TOURNAMENT_MODE) {
        g_sLiveGameSave.selectedRaceMode = GAME_SAVE_RESUME_TOURNAMENT_MODE;
    }
    MoveOverlappingMemory(
        (u8 *)&g_sSavedGameState, (const u8 *)&g_sLiveGameSave, GAME_SAVE_RUNTIME_BYTES);
    SetMusicMasterVolume(g_sLiveGameSave.musicVolume);
    SetGeneralSoundEffectVolumeScale(g_sLiveGameSave.soundEffectVolume);
    return 1;
}
