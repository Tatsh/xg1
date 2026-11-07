#ifndef XG1_RACEMODESELECTION_H
#define XG1_RACEMODESELECTION_H

#include "menuentry.h"

/** @ghidraAddress USA: 0x8010c4d4 */
extern MenuEntry g_adRaceModeSelectionMenuEntries[];

/** @ghidraAddress USA: 0x8017a9c0 */
extern u16 g_wRaceModeSelectionItemSpriteHandle;

/** @ghidraAddress USA: 0x8017a9c2 */
extern u16 g_wRaceModeSelectionPanelSpriteHandle;

/** @ghidraAddress USA: 0x8017a9c4 */
extern u16 g_wRaceModeSelectionDecorationSpriteHandle;

/** @ghidraAddress USA: 0x800dd2f8 */
void ReleaseRaceModeSelectionMenu(void *context);

#endif
