#ifndef XG1_N64_DRAFTS_DEFAULTSETTINGS_H
#define XG1_N64_DRAFTS_DEFAULTSETTINGS_H

#include "n64/gamesavestate.h"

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

/** Fourteen default AI names, each an ASCII string of at most eight characters.
 * Track records cycle through the names by unsigned record index modulo fourteen.
 * @ghidraAddress USA: 0x8009677c
 */
extern char *g_apDefaultRacerNames[GAME_SAVE_AI_PROFILES];
/** Thirteen signed track factors multiplied by the rank factors for initial lap ticks.
 * @ghidraAddress USA: 0x800967b4
 */
extern s32 g_anDefaultLapTrackFactors[TRACK_RECORD_COUNT];
/** Three signed rank factors, 58, 60, and 65, multiplied by each track factor.
 * @ghidraAddress USA: 0x800967e8
 */
extern s32 g_anDefaultLapRankFactors[TRACK_RECORD_RANKS];

/** Initialise one complete driver profile while preserving its alignment bytes.
 * Clear points, finish counts, rating, and name confirmation. Human profiles use the index
 * modulo eight for their vehicle, modulo four for their controller, and a numbered Player name.
 * AI profiles use modulo seven for their vehicle, controller minus one, and a table name.
 * Initialise the nine runtime controller masks and publish the supplied human selector.
 * @param profile Writable complete 76-byte profile.
 * @param index Nonnegative profile index; at most fifteen for the original default arrays.
 * @param human Nonzero selects numbered human names and a controller, zero selects AI defaults.
 * @pre Generated names fit eight characters plus the terminator. AI indices address the name table.
 * @ghidraAddress USA: 0x80066120
 */
void InitializeDriverProfile(DriverSaveProfileCandidate *profile, s32 index, s32 human);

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
