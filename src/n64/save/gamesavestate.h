#ifndef XG1_GAMESAVESTATE_H
#define XG1_GAMESAVESTATE_H

/**
 * @file
 * Layout of the live game state and of its copy written to the Controller Pak.
 */

#include "n64/save/saveprofile.h"

/** Profile counts, grid size, and size of the game state. */
enum {
    GAME_SAVE_LOCAL_PROFILES = 4,    /*!< Profiles of the local players. */
    GAME_SAVE_AI_PROFILES = 14,      /*!< Profiles of the AI racers. */
    GAME_SAVE_CUSTOM_PROFILES = 16,  /*!< Profiles of the tournament entrants. */
    GAME_SAVE_GRID_SLOTS = 8,        /*!< Racers on the starting grid. */
    GAME_SAVE_RUNTIME_BYTES = 0x1120 /*!< Size of GameSaveRuntimeCandidate, copied whole. */
};

/** Unlocked series and the secret racer, encoded in the progress password. */
typedef struct {
    s32 secondSeriesUnlocked; /*!< Non-zero once the second series is available, at 0x0. */
    s32 thirdSeriesUnlocked;  /*!< Non-zero once the third series is available, at 0x4. */
    s32 secretRacerUnlocked;  /*!< Non-zero once the secret racer is available, at 0x8. */
    s32 secretRacerLevel;     /*!< Two-bit secret racer level, raised to the saved level, at 0xc. */
} RaceProgressionUnlockCandidate;

/** Options, records, profiles, and race setup of the game.
 * Full snapshot extent is proven; one action binding remains unfinished. */
typedef struct {
    /** Unlock flags and records of each track, at 0x0. */
    RacerTrackRecordCandidate tracks[TRACK_RECORD_COUNT];
    s32 soundEffectVolume; /*!< Sound effect volume in 16.16 fixed point, 0 through 0x10000, at
                              0x514. */
    s32 musicVolume;       /*!< Music volume in 16.16 fixed point, 0 through 0x10000, at 0x518. */
    /** Non-zero to split two-player screens vertically, and to select the tall-left three-player
     * layout instead of the wide-top layout, at 0x51c. */
    s32 multiplayerVerticalSplit;
    /** Non-zero to select a tall-left or wide-top three-player layout, zero for three quadrants,
     * at 0x520. */
    s32 threePlayerWidePanel;
    s32 bikeLabelDisplayMode;               /*!< Racer label option, 0 through 2, at 0x524. */
    RaceProgressionUnlockCandidate unlocks; /*!< Unlocked series and secret racer, at 0x528. */
    s32 difficulty; /*!< Difficulty, 0 through 2, also reordering the starting grid, at 0x538. */
    s32 weaponsEnabled;         /*!< Non-zero when races have weapons, at 0x53c. */
    f32 accelerationRaceScale;  /*!< Acceleration scale of the series stage, or one, at 0x540. */
    s32 progressionMode;        /*!< Race mode of the current series, 6 through 8, at 0x544. */
    s32 progressionPlayerCount; /*!< Local players in the current series, 1 or 2 when restored, at
                                   0x548. */
    s32 progressionStageIndex;  /*!< Stage of the current series, 0 through 13, at 0x54c. */
    s32 progressionResume;      /*!< Non-zero when a saved series can be resumed, at 0x550. */
    /** Profiles of the local players, at 0x554. */
    DriverSaveProfileCandidate primaryPlayers[GAME_SAVE_LOCAL_PROFILES];
    /** Local player profiles of the saved series, restored on resume, at 0x684. */
    DriverSaveProfileCandidate secondaryPlayers[GAME_SAVE_LOCAL_PROFILES];
    /** Profiles of the AI racers, at 0x7b4. */
    DriverSaveProfileCandidate aiRacers[GAME_SAVE_AI_PROFILES];
    s32 firstAiProfileIndex; /*!< AI profile of the first AI grid slot in the current series, at
                                0xbdc. */
    s32 progressionVerticalSplit; /*!< Vertical split option of the saved series, at 0xbe0. */
    s32 progressionBikeLabelDisplayMode; /*!< Racer label option of the saved series, at 0xbe4. */
    s32 progressionDifficulty;           /*!< Difficulty of the saved series, at 0xbe8. */
    s32 progressionWeaponsEnabled;       /*!< Weapon option of the saved series, at 0xbec. */
    s32 tournamentEntrantCount;          /*!< Entrants of the current tournament, at 0xbf0. */
    s32 tournamentStageIndex;            /*!< Stage of the current tournament, at 0xbf4. */
    s32 tournamentRaceType; /*!< Track selection of the tournament, 0 through 3, at 0xbf8. */
    s32 tournamentResume;   /*!< Non-zero when a saved tournament can be resumed, at 0xbfc. */
    /** Tournament entrants, at 0xc00. */
    DriverSaveProfileCandidate customRacers[GAME_SAVE_CUSTOM_PROFILES];
    s32 tournamentWeaponsEnabled;  /*!< Weapon option of the saved tournament, at 0x10c0. */
    s32 selectedRaceMode;          /*!< Race mode chosen in the menus, 0 through 12, at 0x10c4. */
    s32 selectedTrackIndex;        /*!< Track of the next race, 0 through 17, at 0x10c8. */
    s32 raceSetupRacerCount;       /*!< Racers of the race mode, at 0x10cc. */
    s32 raceSetupLocalPlayerCount; /*!< Local players who joined the race, at 0x10d0. */
    s32 minimumLocalPlayers;       /*!< Fewest ready players that the vehicle selection accepts, at
                                      0x10d4. */
    s32 maximumLocalPlayers;     /*!< Most players that the vehicle selection accepts, at 0x10d8. */
    s32 projectedRacerLabelMode; /*!< Racer label mode of the current race, read by the HUD labels,
                                    at 0x10dc. */
    /** Profile of each entrant of the race, at 0x10e0. */
    DriverSaveProfileCandidate *activeEntrantProfiles[GAME_SAVE_GRID_SLOTS];
    s32 gridSlotMap[GAME_SAVE_GRID_SLOTS]; /*!< Starting grid slot of each entrant, 0 through 7, at
                                              0x1100. */
} GameSaveRuntimeCandidate;

/** Game state that the menus and races read and write.
 * @ghidraAddress USA: 0x801676e0 */
extern GameSaveRuntimeCandidate g_sLiveGameSave;
/** Copy of the game state serialised into the Controller Pak save.
 * @ghidraAddress USA: 0x80176080 */
extern GameSaveRuntimeCandidate g_sSavedGameState;

#endif
