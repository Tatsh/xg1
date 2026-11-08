#ifndef XG1_RACECONFIGURATION_DRAFT_H
#define XG1_RACECONFIGURATION_DRAFT_H

#include "gamesaveread.h"
#include "menu.h"
#include "tournamentbracket.h"
#include "trackselection.h"

/** Observed setup modes and parameters; original titles of modes zero through five are unverified.
 */
enum {
    RACE_CONFIGURATION_SINGLE_RACE = 0, /*!< One local player with an eight-racer grid. */
    RACE_CONFIGURATION_SOLO_LAPS = 1,   /*!< Single-racer setup with racer labels disabled. */
    RACE_CONFIGURATION_SOLO_SCORE = 2,  /*!< Alternate single-racer setup with labels disabled. */
    RACE_CONFIGURATION_MULTIPLAYER_LAPS = 3,  /*!< Two-to-four-player setup with optional labels. */
    RACE_CONFIGURATION_MULTIPLAYER_SCORE = 4, /*!< Alternate two-to-four-player setup. */
    RACE_CONFIGURATION_MULTIPLAYER_LABELS = 5, /*!< Multiplayer setup forcing racer labels. */
    RACE_CONFIGURATION_ATTRACT = 12,          /*!< Rotating demonstration without local entrants. */
    RACE_CONFIGURATION_MEDIUM_DIFFICULTY = 1, /*!< Difficulty selecting the middle grid swaps. */
    RACE_CONFIGURATION_HIGH_DIFFICULTY = 2,   /*!< Difficulty selecting the final grid swaps. */
    RACE_CONFIGURATION_MEDIUM_GRID_FIRST = 3, /*!< Grid slot exchanged with entrant zero. */
    RACE_CONFIGURATION_MEDIUM_GRID_SECOND = 4, /*!< Grid slot exchanged with entrant one. */
    RACE_CONFIGURATION_HIGH_GRID_FIRST =
        7, /*!< Hard-difficulty slot exchanged with entrant zero. */
    RACE_CONFIGURATION_HIGH_GRID_SECOND =
        6, /*!< Hard-difficulty slot exchanged with entrant one. */
    RACE_CONFIGURATION_SECOND_SERIES_AI = 3, /*!< First AI profile for the second series. */
    RACE_CONFIGURATION_THIRD_SERIES_AI = 6,  /*!< First AI profile for the third series. */
    RACE_CONFIGURATION_DEMO_AI_VARIANTS =
        7, /*!< Attract sequence modulus for the first AI profile. */
    RACE_CONFIGURATION_DEMO_LAYOUT_PERIOD = 12, /*!< Attract viewport-layout period. */
    RACE_CONFIGURATION_DEMO_VERTICAL_INDEX =
        8, /*!< Sequence remainder selecting vertical layout. */
    RACE_CONFIGURATION_DEMO_TRACK_GROUP =
        3, /*!< Group size and stride in attract track selection. */
    RACE_CONFIGURATION_DEMO_TRACK_COUNT = 9, /*!< Number of ordinary tracks used by attract mode. */
    RACE_CONFIGURATION_DEMO_RACERS = 4,      /*!< Number of AI racers in an attract race. */
    RACE_CONFIGURATION_MINIMUM_MULTIPLAYER = 2, /*!< Minimum local players in multiplayer modes. */
    RACE_CONFIGURATION_TOURNAMENT_RACERS = 2,   /*!< Entrants racing in a tournament match. */
    RACE_CONFIGURATION_UNASSIGNED_CONTROLLER =
        -1,                                  /*!< No controller assigned to a custom profile. */
    RACE_CONFIGURATION_UNSTARTED_STAGE = -1, /*!< Stage immediately before the first race. */
    RACE_CONFIGURATION_UNUSED_TOURNAMENT_POINTS = 255, /*!< Initial points for custom profiles. */
    RACE_CONFIGURATION_RESUME_ERROR_SOUND = 41, /*!< Sound for an unavailable saved continuation. */
    RACE_CONFIGURATION_FULL_VOLUME = 0x10000,   /*!< Full sound-control volume in 16.16 units. */
    RACE_CONFIGURATION_CENTRE_PAN = 64 /*!< Sound-control pan value for the centre position. */
};

/** Selected race mode before the latest reconfiguration.
 * @ghidraAddress USA: 0x800967f4
 */
extern s32 g_nPreviousRaceMode;
/** Selected track before the latest reconfiguration.
 * @ghidraAddress USA: 0x800967f8
 */
extern s32 g_nPreviousRaceSetupTrackIndex;
/** Difficulty before the latest reconfiguration.
 * @ghidraAddress USA: 0x800967fc
 */
extern s32 g_nPreviousRaceDifficulty;
/** Two-player split-layout preference before the latest reconfiguration.
 * @ghidraAddress USA: 0x80096800
 */
extern s32 g_nPreviousTwoPlayerViewportLayout;
/** Nonnegative attract sequence selecting AI, track, and layout; incremented after preparation.
 * @ghidraAddress USA: 0x80168800
 */
extern s32 g_nDemoRaceSequenceIndex;

/**
 * Configure the next race or advance a progression series or tournament match.
 * Ordinary modes select racer labels and prepare the race interface immediately. Progression
 * modes increment the stage, load its track and acceleration scale, and unlock that track.
 * Stage zero requests vehicle selection; later stages prepare the race interface.
 * The first progression stage permits one or two local players; later stages restore the saved
 * progression player count. Tournament mode increments the match, resolves and filters both
 * branches, maps the round/type to a track, assigns two custom profiles and controller slots,
 * and requests the bracket screen. Unsupported modes make no changes.
 * @pre Live game state is initialised. Progression stage plus one indexes a playable table
 * entry; terminal negative-track records are excluded by the caller. Tournament entrant count
 * is 2..16, the incremented match is valid, and each resolved branch fits eight entrant indices.
 * Filtering retains at least one valid custom-profile index per branch; the first indices
 * identify distinct profiles. Track/round arithmetic and stage increments fit signed 32 bits.
 * Menu and race-interface dependencies are initialised. Stage and entrant indices are unchecked.
 * @ghidraAddress USA: 0x80068c7c
 */
void AdvanceRaceModeStage(void);
/**
 * Clear menu focus, select demo/input options, and prepare localised race-interface text.
 * @param demo Nonzero for attract preparation; zero uses the configured interactive options.
 * @pre Localisation tables and destination text buffers are initialised, and translated
 * strings fit those buffers. Race and cheat configuration globals are valid.
 * @ghidraAddress USA: 0x8005bdd0
 */
void PrepareRaceInterfaceTextAndCheats(s32 demo);

/**
 * Snapshot prior configuration, reset entrant/grid state, and configure a selected race mode.
 * Ordinary modes open track selection; progression modes initialise and advance their series.
 * Tournament setup clears the custom roster before opening its editor. Continuation modes
 * restore the corresponding saved profiles and settings, or queue an error sound when absent.
 * Attract mode rotates AI, track, and layout, prepares the interface, then advances its counter.
 * Unrecognised modes still perform common initialisation but select no mode-specific action.
 * @param mode Race mode zero through twelve, or an unsupported signed value as described above.
 * @pre Live/saved snapshots and menu/audio dependencies are initialised. Resumed progression
 * has a valid mode, playable next stage, player count, AI index, profiles, and grid mapping.
 * Resumed tournaments have valid entrants, next match, and surviving branch profiles.
 * The attract sequence is nonnegative and its arithmetic and increment fit signed 32 bits.
 * Full profile copies require the original 76-byte stride; the ninth binding remains unfinished.
 * @ghidraAddress USA: 0x80068360
 */
void ConfigureRaceModeAndEntrants(s32 mode);

#endif
