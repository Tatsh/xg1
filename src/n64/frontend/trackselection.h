#ifndef XG1_TRACKSELECTION_H
#define XG1_TRACKSELECTION_H

#include "n64/frontend/menu.h"
#include "n64/frontend/menuentry.h"

/** @ghidraAddress USA: 0x8010cab8 */
extern MenuScreenDescriptor g_sTrackSelectionScreen;

/** @ghidraAddress USA: 0x8010cacc */
extern s32 g_nTrackSelectionAdvanceRaceMode;

/** @ghidraAddress USA: 0x8010cad0 */
extern MenuEntry g_adTrackSelectionMenuEntries[18];

/** @ghidraAddress USA: 0x8017a9ec */
extern u16 g_wTrackSelectionItemSpriteHandle;

/** @ghidraAddress USA: 0x8017a9ee */
extern u16 g_wTrackSelectionPanelSpriteHandle;

/** @ghidraAddress USA: 0x8017a9f0 */
extern u16 g_wTrackSelectionControlsSpriteHandle;

/** @ghidraAddress USA: 0x8017a9f2 */
extern u16 g_wTrackSelectionExtraTrackItemSpriteHandle;

/** @ghidraAddress USA: 0x800df938 */
void ReleaseTrackSelectionMenu(void *context);

#endif
