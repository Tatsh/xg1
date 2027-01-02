#ifndef XG1_RACERESULTS_H
#define XG1_RACERESULTS_H

/**
 * @file
 * Resource handles, menu entries, and release routines of the results screens, with the save
 * prompt stage and the cell-text state of the results rows.
 */

#include "n64/frontend/menuentry.h"
#include "ultratypes.h"

/**
 * Menu entries of the results screen: continue, exit, and track selection.
 *
 * @ghidraAddress USA: 0x8010d204
 */
extern MenuEntry g_adPostRaceResultsMenuEntries[];

/**
 * Movable resource handle of the results rows.
 *
 * @ghidraAddress USA: 0x8017aa80
 */
extern u16 g_wPostRaceResultsRowsHandle;

/**
 * Movable resource handle of the results-screen sprites.
 *
 * @ghidraAddress USA: 0x8017ab3c
 */
extern u16 g_wPostRaceResultsSpriteHandle;

/**
 * Release the menu-entry callbacks and the resources of the results screen, stop its scene
 * animation, and restore the heap checkpoint.
 *
 * @param context Menu context passed to the callback release.
 * @ghidraAddress USA: 0x800e9fe8
 */
void ReleasePostRaceResultsScreen(void *context);

/**
 * Release the tournament history backdrop and its resource, and restore the heap checkpoint.
 *
 * @param context Unused by the routine.
 * @ghidraAddress USA: 0x800eeda4
 */
void ReleaseTournamentResultsScreen(void *context);

/**
 * Movable resource handle of the results resource shared by the results and tournament history
 * screens.
 *
 * @ghidraAddress USA: 0x8017aab4
 */
extern u16 g_wResultsResourceHandle;

/**
 * Stage of the post-race save sequence.
 *
 * @ghidraAddress USA: 0x8017ab88
 */
extern s32 g_nRaceResultsSavePromptStage;

/** Clear the pending notification and advance the post-race save prompt stage.
 * A nonzero Pak dialog result also clears progression, tournament, and progress save requests.
 * @ghidraAddress USA: 0x800ef604
 */
void CompletePostRaceResultsNotification(void);

/**
 * Advance the post-race save sequence by one stage. Pak operations call it on completion.
 *
 * @ghidraAddress USA: 0x800ef5ec
 */
void AdvanceRaceResultsSavePromptStage(void);

/**
 * Nonzero while the text of a results cell is open.
 *
 * @ghidraAddress USA: 0x8017abd0
 */
extern s32 g_nResultsCellTextActive;

/**
 * Close the open cell text: end font rendering, pop the cell modelview matrix, and clear the
 * active flag.
 *
 * @ghidraAddress USA: 0x800eb920
 */
void FinishResultsCellText(void);

#endif
