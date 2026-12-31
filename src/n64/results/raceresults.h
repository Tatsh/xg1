#ifndef XG1_RACERESULTS_H
#define XG1_RACERESULTS_H

#include "n64/frontend/menuentry.h"
#include "ultratypes.h"

/** @ghidraAddress USA: 0x8010d204 */
extern MenuEntry g_adPostRaceResultsMenuEntries[];

/** @ghidraAddress USA: 0x8017aa80 */
extern u16 g_wPostRaceResultsRowsHandle;

/** @ghidraAddress USA: 0x8017ab3c */
extern u16 g_wPostRaceResultsSpriteHandle;

/** @ghidraAddress USA: 0x800e9fe8 */
void ReleasePostRaceResultsScreen(void *context);

/** @ghidraAddress USA: 0x800eeda4 */
void ReleaseTournamentResultsScreen(void *context);

/** @ghidraAddress USA: 0x8017aab4 */
extern u16 g_wResultsResourceHandle;

/** @ghidraAddress USA: 0x8017ab88 */
extern s32 g_nRaceResultsSavePromptStage;

/** Clear the pending notification and advance the post-race save prompt stage.
 * A nonzero Pak dialog result also clears progression, tournament, and progress save requests.
 * @ghidraAddress USA: 0x800ef604
 */
void CompletePostRaceResultsNotification(void);

/** @ghidraAddress USA: 0x800ef5ec */
void AdvanceRaceResultsSavePromptStage(void);

/** @ghidraAddress USA: 0x8017abd0 */
extern s32 g_nResultsCellTextActive;

/** @ghidraAddress USA: 0x800eb920 */
void FinishResultsCellText(void);

#endif
