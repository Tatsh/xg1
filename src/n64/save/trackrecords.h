#ifndef XG1_TRACKRECORDS_H
#define XG1_TRACKRECORDS_H

#include "ultratypes.h"

enum { TRACK_RECORD_COUNT = 13, TRACK_RECORD_RANKS = 3, SAVE_NAME_CHARACTERS = 8 };

typedef struct {
    s32 ticks;
    char name[SAVE_NAME_CHARACTERS + 1];
} RacerLapRecordCandidate;

typedef struct {
    s32 points;
    char name[SAVE_NAME_CHARACTERS + 1];
} RacerScoreRecordCandidate;

typedef struct {
    s32 unlocked;
    RacerLapRecordCandidate lapRecords[TRACK_RECORD_RANKS];
    RacerScoreRecordCandidate scoreRecords[TRACK_RECORD_RANKS];
} RacerTrackRecordCandidate;

#endif
