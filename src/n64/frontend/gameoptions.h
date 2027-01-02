#ifndef XG1_GAMEOPTIONS_H
#define XG1_GAMEOPTIONS_H

/**
 * @file
 * Game-options screen callbacks, its widget array, and the progress-password result handler.
 */

#include "n64/frontend/menuentry.h"

/** Widget indices and resource identifiers used by the game-options screen. */
enum {
    GAME_OPTIONS_BIKE_LABELS = 4,                /*!< Bike-label display choice widget. */
    GAME_OPTIONS_WEAPONS = 6,                    /*!< Weapons-enabled choice widget. */
    GAME_OPTIONS_LANGUAGE_TEXTURE_RESOURCE = 30, /*!< Localized language texture resource. */
    GAME_OPTIONS_SLIDER_SPRITE_RESOURCE = 43,    /*!< Slider sprite resource. */
    GAME_OPTIONS_SCENE_ANIMATION = 21            /*!< Background scene animation resource. */
};

/** Save the heap, load widget resources, seed choices, and start the animation.
 * @param context Frontend context forwarded to widget initialization.
 * @pre The resource archive, menu widgets, scene animation, and heap are initialized.
 * @ghidraAddress USA: 0x800697c0
 */
void InitializeGameOptionsMenu(void *context);

/**
 * Release option widgets and resources, commit the two settings, and restore the menu heap.
 * @param context Opaque release context forwarded to each widget callback.
 * @ghidraAddress USA: 0x80069854
 */
void ReleaseGameOptionsMenu(void *context);

/**
 * Render the animated game-options screen, title, menu entries, and separators.
 * The title uses localized text and the menu entries receive the supplied context.
 * @param context Opaque frontend context passed to the menu-entry renderer.
 * @ghidraAddress USA: 0x800699dc
 */
void RenderGameOptionsMenu(void *context);

/**
 * Terminated game-options widget array used by input, rendering, and release.
 * @ghidraAddress USA: 0x80096858
 */
extern MenuEntry g_adGameOptionsMenuEntries[];

/**
 * Update game-options widgets, handle menu return or password entry, and advance scene animation.
 * @param input Controller-state array indexed by the active frontend controller port.
 * @param active Nonzero permits selection and button responses; widgets still update when zero.
 * @ghidraAddress USA: 0x800698d4
 */
void UpdateGameOptionsMenu(MenuControllerInput *input, s32 active);

/**
 * Apply an accepted progress password and show an error banner if decoding fails.
 * @param accepted Nonzero when the text-entry keyboard accepted its contents.
 * @param context Unused context supplied by the game-options menu.
 * @ghidraAddress USA: 0x8006a350
 */
void HandleProgressPasswordEntryResult(s32 accepted, void *context);

/**
 * Movable resource handle for the language-choice texture, freed on screen release.
 * @ghidraAddress USA: 0x8015d36c
 */
extern u16 g_wGameOptionsLanguageTextureHandle;

/**
 * Movable resource handle for the slider sprite, freed on screen release.
 * @ghidraAddress USA: 0x8015d36e
 */
extern u16 g_wGameOptionsSliderSpriteHandle;

/**
 * Committed bike-label display choice copied from the menu on release.
 * @ghidraAddress USA: 0x80167c04
 */
extern s32 g_nBikeLabelDisplayMode;

/** Big-endian low halfword of the persisted bike-label choice.
 * @ghidraAddress USA: 0x80167c06
 */
extern u16 g_wBikeLabelDisplayModeChoice;

/**
 * Nonzero when the released game-options menu enables weapons.
 * @ghidraAddress USA: 0x80167c1c
 */
extern s32 g_nWeaponsEnabled;

#endif
