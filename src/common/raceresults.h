#ifndef XG1_RACERESULTS_H
#define XG1_RACERESULTS_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x800eeda4 */
void ReleaseTournamentResultsScreen(void *context);

/** @ghidraAddress USA: 0x8017aab4 */
extern u16 g_wResultsResourceHandle;

/** @ghidraAddress USA: 0x8017ab88 */
extern s32 g_nRaceResultsSavePromptStage;

/** @ghidraAddress USA: 0x800ef5ec */
void AdvanceRaceResultsSavePromptStage(void);

/** @ghidraAddress USA: 0x8017abd0 */
extern s32 g_nResultsCellTextActive;

/** @ghidraAddress USA: 0x800eb920 */
void FinishResultsCellText(void);

#endif
