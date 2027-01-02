#ifndef XG1_N64_DEFAULTSETTINGS_H
#define XG1_N64_DEFAULTSETTINGS_H

/**
 * @file
 * Default records and option values of a new game save, and their initialisation.
 */

#include "n64/save/driverprofileinit.h"

/** Default record scores, initially available tracks, and option values. */
enum {
    DEFAULT_SETTINGS_FIRST_CATEGORY_TRACK = 0,  /*!< First track of the first category. */
    DEFAULT_SETTINGS_SECOND_CATEGORY_TRACK = 3, /*!< First track of the second category. */
    DEFAULT_SETTINGS_THIRD_CATEGORY_TRACK = 6,  /*!< First track of the third category. */
    DEFAULT_SETTINGS_EXTRA_TRACK = 12,          /*!< Extra track outside the four categories. */
    DEFAULT_SETTINGS_TOP_SCORE = 15,            /*!< Highest initial score-record value. */
    DEFAULT_SETTINGS_SCORE_STEP = 5,            /*!< Score reduction for each successive rank. */
    DEFAULT_SETTINGS_FULL_VOLUME = 65536,       /*!< Unit master volume in 16.16 fixed point. */
    DEFAULT_SETTINGS_ENABLED = 1,               /*!< Enabled option or human-profile selector. */
    DEFAULT_SETTINGS_DISABLED = 0,              /*!< Disabled option or AI-profile selector. */
    DEFAULT_SETTINGS_LABEL_MODE = 2,            /*!< Initial bike-label display mode. */
    DEFAULT_SETTINGS_DIFFICULTY = 0,            /*!< Lowest valid difficulty selector. */
    DEFAULT_SETTINGS_TOURNAMENT_RACE_TYPE = 0,  /*!< Initial tournament race-type selector. */
    DEFAULT_SETTINGS_PROGRESSION_MODE = 6,      /*!< Initial progression race mode. */
    DEFAULT_SETTINGS_PROGRESSION_PLAYERS = 8,   /*!< Original default before save-load clamping. */
    DEFAULT_SETTINGS_NO_STAGE = -1,             /*!< No progression or tournament stage selected. */
    DEFAULT_SETTINGS_HIDDEN_CONTROLLER = -1,    /*!< Custom profile starts without a controller. */
    DEFAULT_SETTINGS_SELECTED_MODE = 6          /*!< Initial selected progression race mode. */
};

/** Thirteen signed track factors multiplied by the rank factors for initial lap ticks.
 * @ghidraAddress USA: 0x800967b4
 */
extern s32 g_anDefaultLapTrackFactors[TRACK_RECORD_COUNT];
/** Three signed rank factors, 58, 60, and 65, multiplied by each track factor.
 * @ghidraAddress USA: 0x800967e8
 */
extern s32 g_anDefaultLapRankFactors[TRACK_RECORD_RANKS];

/**
 * Initialise default records, options, local profiles, AI profiles, and tournament storage.
 * Unlock the first tracks of the first three categories and the extra track. Each track receives
 * three lap records from the factor tables and score records of fifteen, ten, and five, with
 * matching names. Initialise two banks of four human profiles, fourteen AI profiles, and sixteen
 * custom human profiles; override custom controller indices to minus one. Assign eight active AI
 * pointers and an identity grid map, then copy all 0x1120 live bytes to the saved snapshot.
 * Preserve bytes after name terminators, acceleration scale, profile alignment bytes, and projected
 * racer-label mode.
 * @pre Live and saved allocations have the complete verified extent. Tables and driver-profile
 * dependencies are initialised; names fit their destination arrays. Record products fit signed
 * 32-bit integers.
 * @ghidraAddress USA: 0x800662e0
 */
void InitializeDefaultGameSettings(void);

#endif
