#ifndef XG1_N64_FINISHRANKING_H
#define XG1_N64_FINISHRANKING_H

/**
 * @file
 * The finish records of a race and the ranking that estimates finish times for unfinished
 * racers before the results open.
 */

#include "ultratypes.h"

/** Eight-byte race finish record used for actual and projected finish times. */
typedef struct {
    s32 racerIndex; /*!< Zero-based index into the complete racer array. */
    u32 tick; /*!< Actual or projected simulation tick; unavailable estimates use 0xffffffff. */
} RacerFinishRecordCandidate;

/**
 * Configured race length in laps, normally one through five.
 * @ghidraAddress USA: 0x80095678
 */
extern s32 g_nRaceLapCount;

/**
 * Number of populated actual and projected finish records, normally zero through eight.
 * @ghidraAddress USA: 0x80171300
 */
extern s32 g_nFinishRecordCount;

/**
 * Finish records appended by finish detection and projected ranking, sorted before results.
 * Tick comparisons during ranking are unsigned; equal values preserve their earlier order.
 * @ghidraAddress USA: 0x80168a98
 */
extern RacerFinishRecordCandidate g_adRaceFinishRecords[];

/**
 * Append projected finish records for unfinished racers and stably sort all records by tick.
 * Capture elapsed simulation ticks once. Divide elapsed ticks by signed packed progress minus
 * one lap, then scale to ticks per lap and the configured race length using single precision.
 * Negative progress produces unavailable finish and lap estimates. Replace lap durations from
 * signed high-half progress minus one through the configured final lap. Existing finish records
 * are retained before sorting; finish flags and race positions are not changed.
 * @pre Active racer count is zero through eight. Finish records have capacity for their existing
 * prefix and every unfinished active racer. Existing records represent finished racers.
 * @pre Lap count and progress select writable lap storage. Lap-zero progress selects the previous
 * lap duration immediately before the five-element lap array. Division by zero and out-of-range
 * float-to-integer conversions retain target FPU behaviour; ordinary inputs have positive progress
 * and representable estimates. State is accessible and is not concurrently modified.
 * @ghidraAddress USA: 0x800ae5ec
 */
void RankRacersByProjectedFinishTime(void);

#endif
