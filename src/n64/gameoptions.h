#ifndef XG1_GAMEOPTIONS_H
#define XG1_GAMEOPTIONS_H

#include "menuentry.h"

enum { GAME_OPTIONS_BIKE_LABELS = 4, GAME_OPTIONS_WEAPONS = 6 };

/** @ghidraAddress USA: 0x80069854 */
void ReleaseGameOptionsMenu(void *context);

/**
 * Render the animated game-options screen, title, menu entries, and separators.
 * The title uses localized text and the menu entries receive the supplied context.
 * @param context Opaque frontend context passed to the menu-entry renderer.
 * @ghidraAddress USA: 0x800699dc
 */
void RenderGameOptionsMenu(void *context);

/** @ghidraAddress USA: 0x80096858 */
extern MenuEntry g_adGameOptionsMenuEntries[];

/** @ghidraAddress USA: 0x8015d36c */
extern u16 g_wGameOptionsLanguageTextureHandle;

/** @ghidraAddress USA: 0x8015d36e */
extern u16 g_wGameOptionsSliderSpriteHandle;

/** @ghidraAddress USA: 0x80167c04 */
extern s32 g_nBikeLabelDisplayMode;

/** @ghidraAddress USA: 0x80167c1c */
extern s32 g_nWeaponsEnabled;

#endif
