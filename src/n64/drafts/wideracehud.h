#ifndef XG1_WIDERACEHUD_DRAFT_H
#define XG1_WIDERACEHUD_DRAFT_H

#include "fullracehud.h"

enum {
    WIDE_HUD_WEAPON_X = 272,
    WIDE_HUD_WEAPON_Y = 72,
    WIDE_HUD_PROGRESS_Y = 20,
    WIDE_HUD_GAUGE_Y = 88,
    WIDE_HUD_ENERGY_Y = 104,
    WIDE_HUD_RADAR_Y = 120,
    WIDE_HUD_RADAR_TEXTURE = 28, /*!< HUD atlas descriptor index for wide-split radar markers. */
    WIDE_HUD_RECORD_Y = 96,
    WIDE_HUD_POPUP_Y = 116
};

#define WIDE_HUD_WEAPON_SCALE 0.17f

/** @ghidraAddress USA: 0x8017a830 */
extern Mtx g_adWideHudProjectionMatrix;
/** @ghidraAddress USA: 0x8017a7f0 */
extern Mtx g_adWideHudScaleMatrix;

#endif
