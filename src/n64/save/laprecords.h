#ifndef XG1_N64_LAPRECORDS_H
#define XG1_N64_LAPRECORDS_H

/**
 * @file
 * Insertion of lap time records after a race and selection of the lap to highlight.
 */

#include "ultratypes.h"

/** Limits and sound controls used while inserting a lap-time record. */
enum {
    LAP_RECORD_UNSET = -1,              /*!< No eligible racer or completed lap. */
    LAP_RECORD_MAX_TICKS = 0x7fffffff,  /*!< Initial minimum before scanning positive lap times. */
    LAP_RECORD_LAPS = 5,                /*!< Maximum stored lap durations per racer. */
    LAP_RECORD_TICKS_PER_SECOND = 60,   /*!< Race timer frequency used in the prompt. */
    LAP_RECORD_SECONDS_PER_MINUTE = 60, /*!< Seconds in the prompt's minute field. */
    LAP_RECORD_CENTISECONDS = 100,      /*!< Hundredths of a second per second. */
    LAP_RECORD_SOUND = 42,              /*!< Record name-entry opening sample. */
    LAP_RECORD_SOUND_VOLUME = 0xc000,   /*!< Opening volume in unsigned 16.16 units. */
    LAP_RECORD_SOUND_PAN = 64           /*!< Centre pan for the opening sample. */
};

/** Pitch multiplier for the record name-entry opening sample. */
#define LAP_RECORD_SOUND_PITCH 0.5f

/**
 * Wide formatted time passed to record name entry. Storage belongs to the results screen.
 * @ghidraAddress USA: 0x8017ab70
 */
extern u16 g_awPostRaceRecordPrompt[];

/**
 * Find the fastest completed human lap and fastest completed lap across all result racers.
 * Stop each racer's scan at the first nonpositive lap duration, up to five laps. Strict
 * comparisons retain the earliest racer and lap on ties. Increased acceleration or unlimited
 * boost in the saved feature flags skips both record insertion and lap highlighting.
 * When insertion is enabled, a human lap strictly faster than the third saved time is inserted
 * in ascending order. Copy the driver's name, open name entry, and increment awarded points
 * when the new record takes first place. Highlight the fastest overall lap after callbacks.
 * @param updateProgress Nonzero permits inserting a saved record and opening name entry.
 * Zero still selects the fastest overall lap for highlighting.
 * @pre The selected track index addresses the live save's track table. Result count and result
 * storage agree; each result has valid profile and physics pointers. Saved lap records are
 * sorted ascending. Profile names are terminated and fit the saved name field. Shared wide
 * prompt storage can hold the formatted time. Called UI and sound services are initialised.
 * @ghidraAddress USA: 0x800e82a0
 */
void UpdatePostRaceLapRecords(s32 updateProgress);

#endif
