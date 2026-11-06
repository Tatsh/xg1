#ifndef XG1_GAMESAVESTATE_H
#define XG1_GAMESAVESTATE_H

#include "saveprofile.h"

enum {
    GAME_SAVE_LOCAL_PROFILES = 4,
    GAME_SAVE_AI_PROFILES = 14,
    GAME_SAVE_CUSTOM_PROFILES = 16,
    GAME_SAVE_GRID_SLOTS = 8,
    GAME_SAVE_RUNTIME_BYTES = 0x1120
};

typedef struct {
    s32 secondSeriesUnlocked;
    s32 thirdSeriesUnlocked;
    s32 secretRacerUnlocked;
    s32 secretRacerLevel;
} RaceProgressionUnlockCandidate;

/* Full snapshot extent is proven; two setup limits and one action binding remain unfinished. */
typedef struct {
    RacerTrackRecordCandidate tracks[TRACK_RECORD_COUNT];
    s32 soundEffectVolume;
    s32 musicVolume;
    s32 multiplayerVerticalSplit;
    s32 threePlayerWidePanel;
    s32 bikeLabelDisplayMode;
    RaceProgressionUnlockCandidate unlocks;
    s32 difficulty;
    s32 weaponsEnabled;
    f32 accelerationRaceScale;
    s32 progressionMode;
    s32 progressionPlayerCount;
    s32 progressionStageIndex;
    s32 progressionResume;
    DriverSaveProfileCandidate primaryPlayers[GAME_SAVE_LOCAL_PROFILES];
    DriverSaveProfileCandidate secondaryPlayers[GAME_SAVE_LOCAL_PROFILES];
    DriverSaveProfileCandidate aiRacers[GAME_SAVE_AI_PROFILES];
    s32 firstAiProfileIndex;
    s32 progressionVerticalSplit;
    s32 progressionBikeLabelDisplayMode;
    s32 progressionDifficulty;
    s32 progressionWeaponsEnabled;
    s32 tournamentEntrantCount;
    s32 tournamentStageIndex;
    s32 tournamentRaceType;
    s32 tournamentResume;
    DriverSaveProfileCandidate customRacers[GAME_SAVE_CUSTOM_PROFILES];
    s32 tournamentWeaponsEnabled;
    s32 selectedRaceMode;
    s32 selectedTrackIndex;
    s32 raceSetupRacerCount;
    s32 raceSetupLocalPlayerCount;
    u8 unrecoveredSetupLimits[8]; /* +0x10d4; written limits, no padding claim */
    s32 projectedRacerLabelMode;
    DriverSaveProfileCandidate *activeEntrantProfiles[GAME_SAVE_GRID_SLOTS];
    s32 gridSlotMap[GAME_SAVE_GRID_SLOTS];
} GameSaveRuntimeCandidate;

/** @ghidraAddress USA: 0x801676e0 */
extern GameSaveRuntimeCandidate g_sLiveGameSave;
/** @ghidraAddress USA: 0x80176080 */
extern GameSaveRuntimeCandidate g_sSavedGameState;

#endif
