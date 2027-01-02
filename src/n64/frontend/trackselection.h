#ifndef XG1_TRACKSELECTION_H
#define XG1_TRACKSELECTION_H

/**
 * @file
 * Track selection screen descriptor, menu entries, sprite handles, and release routine.
 */

#include "n64/frontend/menu.h"
#include "n64/frontend/menuentry.h"

/**
 * Menu screen descriptor of the track selection screen.
 *
 * @ghidraAddress USA: 0x8010cab8
 */
extern MenuScreenDescriptor g_sTrackSelectionScreen;

/**
 * Non-zero when a confirmed track advances the race mode stage instead of opening vehicle
 * selection. The results screen sets it, and confirmation and release clear it.
 *
 * @ghidraAddress USA: 0x8010cacc
 */
extern s32 g_nTrackSelectionAdvanceRaceMode;

/**
 * Menu entries of the screen. Entries 4 to 15 are the normal tracks, and entry 16 is the extra
 * track item when unlocked or the terminator otherwise.
 *
 * @ghidraAddress USA: 0x8010cad0
 */
extern MenuEntry g_adTrackSelectionMenuEntries[18];

/**
 * Movable resource handle of the normal track item sprites.
 *
 * @ghidraAddress USA: 0x8017a9ec
 */
extern u16 g_wTrackSelectionItemSpriteHandle;

/**
 * Movable resource handle of the category and track panel sprites.
 *
 * @ghidraAddress USA: 0x8017a9ee
 */
extern u16 g_wTrackSelectionPanelSpriteHandle;

/**
 * Movable resource handle of the control hint sprites.
 *
 * @ghidraAddress USA: 0x8017a9f0
 */
extern u16 g_wTrackSelectionControlsSpriteHandle;

/**
 * Movable resource handle of the extra track item sprites.
 *
 * @ghidraAddress USA: 0x8017a9f2
 */
extern u16 g_wTrackSelectionExtraTrackItemSpriteHandle;

/**
 * Free the four sprite handles, stop the scene animation, release the menu entries, and clear
 * g_nTrackSelectionAdvanceRaceMode.
 *
 * @param context The screen context passed to the entry callbacks.
 *
 * @ghidraAddress USA: 0x800df938
 */
void ReleaseTrackSelectionMenu(void *context);

#endif
