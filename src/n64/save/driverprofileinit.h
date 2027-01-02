#ifndef XG1_N64_DRIVERPROFILEINIT_H
#define XG1_N64_DRIVERPROFILEINIT_H

/**
 * @file
 * Default names of the AI racers and initialisation of a driver profile.
 */

#include "n64/save/gamesavestate.h"

/** Fourteen default AI names, each an ASCII string of at most eight characters.
 * Track records cycle through the names by unsigned record index modulo fourteen.
 * @ghidraAddress USA: 0x8009677c
 */
extern char *g_apDefaultRacerNames[GAME_SAVE_AI_PROFILES];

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

#endif
