#ifndef XG1_WIDERACEHUD_H
#define XG1_WIDERACEHUD_H

/**
 * @file
 * Layout and matrices of the HUD drawn in a full-width half-height viewport of a horizontal
 * split.
 */

#include "n64/hud/fullracehud.h"

/**
 * Element positions of the horizontal-split HUD, in pixels from the viewport origin. Positions
 * without an entry here use the full-screen HUD layout.
 */
enum {
    WIDE_HUD_WEAPON_X = 272,     /*!< Horizontal position of the weapon model. */
    WIDE_HUD_WEAPON_Y = 72,      /*!< Vertical position of the weapon model. */
    WIDE_HUD_PROGRESS_Y = 20,    /*!< Vertical position of the horizontal progress strip. */
    WIDE_HUD_GAUGE_Y = 88,       /*!< Vertical position of the speedometer and health gauge. */
    WIDE_HUD_ENERGY_Y = 104,     /*!< Vertical position of the weapon-energy gauge. */
    WIDE_HUD_RADAR_Y = 120,      /*!< Vertical position of the rear radar. */
    WIDE_HUD_RADAR_TEXTURE = 28, /*!< HUD atlas descriptor index for wide-split radar markers. */
    WIDE_HUD_RECORD_Y = 96,      /*!< Vertical position of the lap-record notice. */
    WIDE_HUD_POPUP_Y = 116       /*!< Vertical position of the lap-time popup. */
};

/** Scale of the weapon model in the horizontal-split HUD. */
#define WIDE_HUD_WEAPON_SCALE 0.17f

/**
 * Perspective projection that the horizontal-split HUD builds and loads each frame.
 *
 * @ghidraAddress USA: 0x8017a830
 */
extern Mtx g_adWideHudProjectionMatrix;
/**
 * Unit scale matrix that the horizontal-split HUD rebuilds each frame.
 *
 * @ghidraAddress USA: 0x8017a7f0
 */
extern Mtx g_adWideHudScaleMatrix;

#endif
