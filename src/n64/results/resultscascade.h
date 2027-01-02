#ifndef XG1_N64_RESULTSCASCADE_H
#define XG1_N64_RESULTSCASCADE_H

/**
 * @file
 * Row styles of the results screen and the flip cascade that changes them one row after
 * another.
 */

#include "n64/frontend/menu.h"

/** Row storage, flip thresholds, and random pitch input range. */
enum {
    RESULTS_CASCADE_ROW_CAPACITY =
        8, /*!< Complete current-style, target-style, and angle arrays. */
    RESULTS_CASCADE_QUARTER_TURN = 90, /*!< First angle at which the hidden row changes style. */
    RESULTS_CASCADE_HALF_TURN = 180,   /*!< Added after changing style to skip the back face. */
    RESULTS_CASCADE_THREE_QUARTER_TURN = 270, /*!< Exclusive end of the style-change range. */
    RESULTS_CASCADE_FULL_TURN = 360,  /*!< Updated angles at or above this value reset to zero. */
    RESULTS_CASCADE_RANDOM_MASK = 255 /*!< Low random byte used for each propagated sound. */
};

/** Double pitch decrement per random-byte unit times the current row index.
 * @ghidraAddress USA: 0x8009e6e0
 */
#define RESULTS_CASCADE_RANDOM_PITCH_SCALE (1.0 / 32768.0)
/** Base pitch before the row-dependent decrement.
 * @ghidraAddress USA: 0x8009e6e8
 */
#define RESULTS_CASCADE_BASE_PITCH 1.0

/** Current row styles, committed when the corresponding flip enters its hidden interval.
 * Zero selects finish times, one lap times, and two points. Initialisation clears all entries.
 * @ghidraAddress USA: 0x8017aaf0
 */
extern s16 g_adPostRaceResultRowStyles[RESULTS_CASCADE_ROW_CAPACITY];
/** Pending row styles propagated to the following row after its start sound.
 * @ghidraAddress USA: 0x8017ab00
 */
extern s16 g_anPostRaceTargetRowStyles[RESULTS_CASCADE_ROW_CAPACITY];
/** Per-row angle in degrees, with signed halfword wrapping; zero means no active flip.
 * @ghidraAddress USA: 0x8017ab10
 */
extern s16 g_anPostRaceRowFlipAngles[RESULTS_CASCADE_ROW_CAPACITY];
/** Highest selectable style, inclusive. Nonpositive values suppress input-driven changes.
 * Initialisation selects zero, one, or two according to race mode and available results.
 * @ghidraAddress USA: 0x8017ab20
 */
extern s16 g_nPostRaceMaxRowStyle;
/** Sticky nonzero flag set when any row commits the lap-time style.
 * @ghidraAddress USA: 0x8017ab24
 */
extern s32 g_nPostRaceLapTimesViewed;
/** Sticky nonzero flag set when any row commits the points style.
 * @ghidraAddress USA: 0x8017ab28
 */
extern s32 g_nPostRacePointsViewed;

/**
 * Accept a style change and advance the results-row flip cascade.
 * Active input with a positive maximum style permits up/down navigation only while
 * row zero is idle. Up has priority and increments the current style, wrapping to zero;
 * down decrements it, wrapping to the maximum. Sound runs before the globals are reread.
 * Every nonzero angle advances, even without active input. A hidden-range update commits
 * its target style, adds a half turn, and starts the following row after a sound. That
 * row can advance again in this call. Existing next-row angles are incremented as well.
 * @param input Controller input array indexed by the active frontend port; unused unless
 * active is nonzero and the maximum style is positive.
 * @param active Nonzero permits input; it does not control cascade advancement.
 * @param step Signed angle increment, twelve or fourteen in callers; additions narrow to s16.
 * @param count Rows to update, at most eight. Nonpositive counts skip the update loop.
 * @pre Active input selects a readable controller entry. Global row arrays are initialised,
 * and angle additions fit s32 before narrowing. The sound and random services are initialised.
 * @ghidraAddress USA: 0x800ea054
 */
void UpdateResultsRowFlipCascade(MenuControllerInput *input, s32 active, s32 step, s32 count);

#endif
