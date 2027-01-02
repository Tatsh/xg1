#ifndef XG1_N64_RACERRANKINGS_H
#define XG1_N64_RACERRANKINGS_H

/**
 * @file
 * Race positions and within-lap ordering of the active racers.
 */

#include "ultratypes.h"

/**
 * Signed active racer count used by interaction and ranking loops, normally zero through eight.
 * @ghidraAddress USA: 0x80095340
 */
extern s32 g_nCollisionRacerLimit;

/**
 * Active racer indices sorted by ascending unsigned within-lap progress.
 * Equal progress preserves racer-index order. Only the active prefix is updated.
 * @ghidraAddress USA: 0x801689f0
 */
extern s32 g_anLapProgressRacerOrder[];

/**
 * Rebuild race positions and the independent within-lap racer ordering.
 * Signed packed progress sorts descending; unsigned low-half progress sorts ascending.
 * Ties preserve racer-index order. Race positions are one-based; within-lap indices are zero-based.
 * Increment each racer's overtake counter once when its new position improves, regardless of gain.
 * Zero active count leaves racer and order storage unchanged.
 * @pre g_nCollisionRacerLimit is zero through eight, within the complete racer array.
 * @pre Racer and order storage remain accessible and are not concurrently modified.
 * @ghidraAddress USA: 0x800a521c
 */
void UpdateRacerProgressRankings(void);

#endif
