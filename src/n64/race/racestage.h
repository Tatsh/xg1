#ifndef XG1_N64_RACESTAGE_H
#define XG1_N64_RACESTAGE_H

/**
 * @file
 * Progression series, tournament brackets, and track groups of race stages.
 */

#include "n64/frontend/trackselectionupdate.h"
#include "n64/race/raceconfiguration.h"
#include "n64/results/resultsinit.h"
#include "n64/results/tournamentresults.h"

/** Progression table extents, tournament branch storage, and track-group mapping. */
enum {
    RACE_STAGE_FIRST_TABLE_ENTRIES = 5,  /*!< Four stages followed by a terminal record. */
    RACE_STAGE_SECOND_TABLE_ENTRIES = 9, /*!< Eight stages followed by a terminal record. */
    RACE_STAGE_THIRD_TABLE_ENTRIES = 13, /*!< Twelve stages followed by a terminal record. */
    RACE_STAGE_BRANCH_CAPACITY = 8,  /*!< Maximum entrants in either temporary tournament branch. */
    RACE_STAGE_FIRST_CONTROLLER = 0, /*!< Controller assigned to the first active entrant. */
    RACE_STAGE_SECOND_CONTROLLER = 1, /*!< Controller assigned to the second active entrant. */
    RACE_STAGE_CONTROLLER_COUNT = 2,  /*!< Local controller slots used by tournament matches. */
    RACE_STAGE_LABEL_PLAYER_THRESHOLD =
        3,                           /*!< Minimum player count permitting labels in modes 3/4. */
    RACE_STAGE_TRACKS_PER_ROUND = 3, /*!< Ordinary race types grouped per tournament round. */
    RACE_STAGE_EXTRA_TRACK_BASE = 13 /*!< First extra track used by the fourth tournament type. */
};

/** First progression series with its negative-track terminal record.
 * @ghidraAddress USA: 0x80096638
 */
extern const RaceProgressionStageCandidate
    g_adFirstProgressionStages[RACE_STAGE_FIRST_TABLE_ENTRIES];
/** Second progression series with its negative-track terminal record.
 * @ghidraAddress USA: 0x80096674
 */
extern const RaceProgressionStageCandidate
    g_adSecondProgressionStages[RACE_STAGE_SECOND_TABLE_ENTRIES];
/** Third progression series with its negative-track terminal record.
 * @ghidraAddress USA: 0x800966e0
 */
extern const RaceProgressionStageCandidate
    g_adThirdProgressionStages[RACE_STAGE_THIRD_TABLE_ENTRIES];
/** Tournament bracket screen selected after the next match entrants are configured.
 * @ghidraAddress USA: 0x8010d87c
 */
extern MenuScreenDescriptor g_sTournamentBracketScreen;

#endif
