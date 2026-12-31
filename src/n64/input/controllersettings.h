#ifndef XG1_CONTROLLERSETTINGS_H
#define XG1_CONTROLLERSETTINGS_H

#include "n64/frontend/selectionpanel.h"

enum {
    CONTROLS_ALTERNATE_LIST_CONTROLLERS = 2,
    CONTROLS_CENTER_X = 160,
    CONTROLS_CENTER_Y = 120,
    CONTROLS_X_POSITION_WEIGHT = 7,
    CONTROLS_X_POSITION_DIVISOR = 8,
    CONTROLS_Y_POSITION_WEIGHT = 11,
    CONTROLS_Y_POSITION_DIVISOR = 12,
    CONTROLS_HALF_WIDTH = 64,
    CONTROLS_HALF_HEIGHT = 52,
    CONTROLS_BEVEL_WIDTH = 1,
    CONTROLS_OUTER_BEVEL_WIDTH = 2,
    CONTROLS_BACKGROUND_GRAY = 64,
    CONTROLS_WHITE = 255,
    CONTROLS_FONT_HEIGHT = 5,
    CONTROLS_TEXT_REGION_WIDTH = 1,
    CONTROLS_TEXT_REGION_HEIGHT = 1,
    CONTROLS_LABEL_GAP = 4,
    CONTROLS_FIRST_ROW_OFFSET = -42,
    CONTROLS_ROW_HEIGHT = 9,
    CONTROLS_ROW_COUNT = 11,
    CONTROLS_NO_BINDING = -1
};

#define CONTROLS_ROW_COLOR 0xe0e0e0e0U
#define CONTROLS_SELECTED_ROW_COLOR 0x0000ffffU
#define CONTROLS_RECT(left, top, right, bottom)                                                    \
    gSPTextureRectangle((*displayList)++,                                                          \
                        (left) << G_TEXTURE_IMAGE_FRAC,                                            \
                        (top) << G_TEXTURE_IMAGE_FRAC,                                             \
                        (right) << G_TEXTURE_IMAGE_FRAC,                                           \
                        (bottom) << G_TEXTURE_IMAGE_FRAC,                                          \
                        G_TX_RENDERTILE,                                                           \
                        0,                                                                         \
                        0,                                                                         \
                        0,                                                                         \
                        0)

/** Localised action labels in controller menu order.
 * @ghidraAddress USA: 0x8010d1b0
 */
extern u32 g_adControllerSettingsTextIds[CONTROLS_ROW_COUNT];

/**
 * Draw the controller profile and highlight the selected binding.
 * @param panel Vehicle selection panel with the active controller profile.
 * @param x Horizontal centre in screen pixels before interpolation.
 * @param y Vertical centre in screen pixels before interpolation.
 * @param opacity Panel opacity from zero to 255.
 * @ghidraAddress USA: 0x800e607c
 */
void DrawVehicleSelectionControllerSettings(VehicleSelectionPanel *panel,
                                            s32 x,
                                            s32 y,
                                            s32 opacity);

#endif
