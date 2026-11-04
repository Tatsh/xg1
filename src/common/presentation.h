#ifndef XG1_PRESENTATION_H
#define XG1_PRESENTATION_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x8017abd8 */
extern u16 g_wResultPresentationStateHandle;

/** @ghidraAddress USA: 0x8017abda */
extern u16 g_wResultPresentationDataHandle;

/** @ghidraAddress USA: 0x800ee2b4 */
void ReleaseResultOutcomePresentation(void);

/** @ghidraAddress USA: 0x800ee680 */
void ReleaseResultNotificationPresentation(void);

/** @ghidraAddress USA: 0x800f5e58 */
int ReturnInactivePresentationStatus(void);

/** @ghidraAddress USA: 0x800f42dc */
void SkipTournamentBackgroundUpdate(void);

#endif
