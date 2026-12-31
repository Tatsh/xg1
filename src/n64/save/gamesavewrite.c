#include "n64/save/gamesavewrite.h"

static __inline__ void WriteSaveByte(u8 **destination, u32 *size, u8 value) {
    u8 *cursor = *destination;
    if (cursor) {
        *cursor++ = value;
        *destination = cursor;
    }
    ++*size;
}

static __inline__ void WriteSaveHalfword(u8 **destination, u32 *size, u16 value) {
    u8 *cursor = *destination;
    if (cursor) {
        *cursor++ = value >> 8;
        *cursor++ = (u8)value;
        *destination = cursor;
    }
    *size += 2;
}

static __inline__ void WriteSaveWord(u8 **destination, u32 *size, u32 value) {
    u8 *cursor = *destination;
    if (cursor) {
        *cursor++ = value >> 24;
        *cursor++ = value >> 16;
        *cursor++ = value >> 8;
        *cursor++ = value;
    }
    *destination = cursor;
    *size += 4;
}

u32 SerializeGameSaveSnapshot(u8 *destination) {
    u32 size = 0;
    s32 i, j, character;
    u8 *signature = destination;

    if (signature) {
        signature[0] = GAME_SAVE_SIGNATURE >> 8;
        signature[1] = (u8)GAME_SAVE_SIGNATURE;
        destination = signature + 2;
    }
    size += 2;
    WriteSaveHalfword(&destination, &size, GAME_SAVE_MINIMUM_VERSION);
    WriteSaveWord(&destination, &size, GetMenuLocalizationIdentifier());
    for (i = 0; i < TRACK_RECORD_COUNT; ++i) {
        WriteSaveByte(&destination, &size, g_sSavedGameState.tracks[i].unlocked);
        for (j = 0; j < TRACK_RECORD_RANKS; ++j) {
            WriteSaveWord(&destination, &size, g_sSavedGameState.tracks[i].lapRecords[j].ticks);
            for (character = 0; character < SAVE_NAME_CHARACTERS; ++character) {
                WriteSaveByte(
                    &destination, &size, g_sSavedGameState.tracks[i].lapRecords[j].name[character]);
            }
        }
        for (j = 0; j < TRACK_RECORD_RANKS; ++j) {
            WriteSaveWord(&destination, &size, g_sSavedGameState.tracks[i].scoreRecords[j].points);
            for (character = 0; character < SAVE_NAME_CHARACTERS; ++character) {
                WriteSaveByte(&destination,
                              &size,
                              g_sSavedGameState.tracks[i].scoreRecords[j].name[character]);
            }
        }
    }
    WriteSaveWord(&destination, &size, g_sSavedGameState.musicVolume);
    WriteSaveWord(&destination, &size, g_sSavedGameState.soundEffectVolume);
    WriteSaveByte(&destination, &size, g_sSavedGameState.multiplayerVerticalSplit);
    WriteSaveByte(&destination, &size, g_sSavedGameState.threePlayerWidePanel);
    WriteSaveByte(&destination, &size, g_sSavedGameState.bikeLabelDisplayMode);
    WriteSaveByte(&destination, &size, g_sSavedGameState.unlocks.secondSeriesUnlocked);
    WriteSaveByte(&destination, &size, g_sSavedGameState.unlocks.thirdSeriesUnlocked);
    WriteSaveByte(&destination, &size, g_sSavedGameState.unlocks.secretRacerUnlocked);
    WriteSaveByte(&destination, &size, g_sSavedGameState.unlocks.secretRacerLevel);
    /* Difficulty and weapons come from live settings; other options use the saved snapshot. */
    WriteSaveByte(&destination, &size, g_sLiveGameSave.difficulty);
    WriteSaveByte(&destination, &size, g_sLiveGameSave.weaponsEnabled);
    WriteSaveByte(&destination, &size, g_sSavedGameState.progressionMode);
    WriteSaveByte(&destination, &size, g_sSavedGameState.progressionPlayerCount);
    WriteSaveByte(&destination, &size, g_sSavedGameState.progressionStageIndex);
    WriteSaveByte(&destination, &size, g_sSavedGameState.progressionResume);
    WriteSaveByte(&destination, &size, g_sSavedGameState.progressionVerticalSplit);
    WriteSaveByte(&destination, &size, g_sSavedGameState.progressionBikeLabelDisplayMode);
    WriteSaveByte(&destination, &size, g_sSavedGameState.progressionDifficulty);
    WriteSaveByte(&destination, &size, g_sSavedGameState.progressionWeaponsEnabled);
    for (i = 0; i < GAME_SAVE_GRID_SLOTS; ++i) {
        WriteSaveByte(&destination, &size, g_sSavedGameState.gridSlotMap[i]);
    }
    for (i = 0; i < GAME_SAVE_LOCAL_PROFILES; ++i) {
        SerializeDriverSaveRecord(&destination, &size, &g_sSavedGameState.primaryPlayers[i]);
    }
    for (i = 0; i < GAME_SAVE_LOCAL_PROFILES; ++i) {
        SerializeDriverSaveRecord(&destination, &size, &g_sSavedGameState.secondaryPlayers[i]);
    }
    for (i = 0; i < GAME_SAVE_AI_PROFILES; ++i) {
        SerializeDriverSaveRecord(&destination, &size, &g_sSavedGameState.aiRacers[i]);
    }
    WriteSaveByte(&destination, &size, g_sSavedGameState.firstAiProfileIndex);
    WriteSaveByte(&destination, &size, g_sSavedGameState.tournamentEntrantCount);
    WriteSaveByte(&destination, &size, g_sSavedGameState.tournamentStageIndex);
    WriteSaveByte(&destination, &size, g_sSavedGameState.tournamentRaceType);
    WriteSaveByte(&destination, &size, g_sSavedGameState.tournamentResume);
    WriteSaveByte(&destination, &size, g_sSavedGameState.tournamentWeaponsEnabled);
    for (i = 0; i < GAME_SAVE_CUSTOM_PROFILES; ++i) {
        SerializeDriverSaveRecord(&destination, &size, &g_sSavedGameState.customRacers[i]);
    }
    WriteSaveByte(&destination, &size, g_sSavedGameState.selectedRaceMode);
    WriteSaveByte(&destination, &size, g_sSavedGameState.selectedTrackIndex);
    return size;
}
