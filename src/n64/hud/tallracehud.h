#ifndef XG1_TALLRACEHUD_H
#define XG1_TALLRACEHUD_H

/**
 * @file
 * Layout and matrices of the HUD drawn in a half-width full-height viewport of a vertical split.
 */

#include "n64/hud/fullracehud.h"

/**
 * Element positions of the vertical-split HUD, in pixels from the viewport origin. Positions
 * without a vertical entry use the full-screen HUD rows.
 */
enum {
    TALL_HUD_PICKUP_X = 32,         /*!< Left edge of the pickup queue. */
    TALL_HUD_WEAPON_X = 134,        /*!< Horizontal position of the weapon model. */
    TALL_HUD_PROGRESS_X = 30,       /*!< Left edge of the vertical progress strip. */
    TALL_HUD_PROGRESS_Y = 120,      /*!< Vertical centre of the progress strip. */
    TALL_HUD_VERTICAL_PROGRESS = 1, /*!< Orientation argument selecting a vertical strip. */
    TALL_HUD_CLOCK_X = 110,         /*!< Horizontal position of the lap clock or score digits. */
    TALL_HUD_LAP_X = 114,           /*!< Horizontal position of the lap indicator. */
    TALL_HUD_POSITION_X = 32,       /*!< Horizontal position of the race-position glyph. */
    TALL_HUD_SPEED_X = 102,         /*!< Horizontal position of the speedometer. */
    TALL_HUD_HEALTH_X = 32,         /*!< Horizontal position of the health and energy gauges. */
    TALL_HUD_RADAR_X = 100,         /*!< Horizontal centre of the rear radar. */
    TALL_HUD_RADAR_Y = 196,         /*!< Vertical position of the rear radar. */
    TALL_HUD_RADAR_HALF_WIDTH = 26, /*!< Horizontal radar limit from its centre, in pixels. */
    TALL_HUD_RADAR_TEXTURE = 28,    /*!< HUD atlas descriptor index for tall-split radar markers. */
    TALL_HUD_RECORD_X = 99,         /*!< Horizontal centre of the lap-record notice. */
    TALL_HUD_RECORD_Y = 88,         /*!< Vertical position of the lap-record notice. */
    TALL_HUD_POPUP_X = 99,          /*!< Horizontal centre of the lap-time popup. */
    TALL_HUD_POPUP_Y = 68           /*!< Vertical position of the lap-time popup. */
};

/**
 * Perspective projection that the vertical-split HUD builds and loads each frame.
 *
 * @ghidraAddress USA: 0x8017a8b0
 */
extern Mtx g_adTallHudProjectionMatrix;
/**
 * Unit scale matrix that the vertical-split HUD rebuilds each frame.
 *
 * @ghidraAddress USA: 0x8017a870
 */
extern Mtx g_adTallHudScaleMatrix;

#endif
