#ifndef XG1_TRACKRECORDS_H
#define XG1_TRACKRECORDS_H

/**
 * @file
 * Lap time and score records of each track in the game save.
 */

#include "ultratypes.h"

/** Record table dimensions. */
enum {
    TRACK_RECORD_COUNT = 13, /*!< Number of tracks with records. */
    TRACK_RECORD_RANKS = 3,  /*!< Records of each kind per track, best first. */
    SAVE_NAME_CHARACTERS = 8 /*!< Characters of a saved name before its terminator. */
};

/** Lap time record of 0x10 bytes. */
typedef struct {
    s32 ticks; /*!< Lap time in race timer ticks of 1/60 second, at 0x0. */
    char name[SAVE_NAME_CHARACTERS + 1]; /*!< Terminated name of the driver, at 0x4. */
} RacerLapRecordCandidate;

/** Score record of 0x10 bytes. */
typedef struct {
    s32 points;                          /*!< Score of the race, at 0x0. */
    char name[SAVE_NAME_CHARACTERS + 1]; /*!< Terminated name of the driver, at 0x4. */
} RacerScoreRecordCandidate;

/** Unlock flag and records of one track, 0x64 bytes. */
typedef struct {
    s32 unlocked; /*!< Non-zero once the track is available, at 0x0. */
    RacerLapRecordCandidate lapRecords[TRACK_RECORD_RANKS]; /*!< Fastest laps, ascending, at 0x4. */
    RacerScoreRecordCandidate scoreRecords[TRACK_RECORD_RANKS]; /*!< Best scores, at 0x34. */
} RacerTrackRecordCandidate;

#endif
