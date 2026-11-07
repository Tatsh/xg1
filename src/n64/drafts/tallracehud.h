#ifndef XG1_TALLRACEHUD_DRAFT_H
#define XG1_TALLRACEHUD_DRAFT_H

#include "fullracehud.h"

enum {
    TALL_HUD_PICKUP_X = 32,
    TALL_HUD_WEAPON_X = 134,
    TALL_HUD_PROGRESS_X = 30,
    TALL_HUD_PROGRESS_Y = 120,
    TALL_HUD_VERTICAL_PROGRESS = 1,
    TALL_HUD_CLOCK_X = 110,
    TALL_HUD_LAP_X = 114,
    TALL_HUD_POSITION_X = 32,
    TALL_HUD_SPEED_X = 102,
    TALL_HUD_HEALTH_X = 32,
    TALL_HUD_RADAR_X = 100,
    TALL_HUD_RADAR_Y = 196,
    TALL_HUD_RADAR_HALF_WIDTH = 26, /*!< Horizontal radar limit from its centre, in pixels. */
    TALL_HUD_RADAR_TEXTURE = 28,    /*!< HUD atlas descriptor index for tall-split radar markers. */
    TALL_HUD_RECORD_X = 99,
    TALL_HUD_RECORD_Y = 88,
    TALL_HUD_POPUP_X = 99,
    TALL_HUD_POPUP_Y = 68
};

/** @ghidraAddress USA: 0x8017a8b0 */
extern Mtx g_adTallHudProjectionMatrix;
/** @ghidraAddress USA: 0x8017a870 */
extern Mtx g_adTallHudScaleMatrix;

#endif
