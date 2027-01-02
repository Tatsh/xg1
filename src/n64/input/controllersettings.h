#ifndef XG1_CONTROLLERSETTINGS_H
#define XG1_CONTROLLERSETTINGS_H

/**
 * @file
 * Layout of the controller settings box on the vehicle selection screen and its drawing routine.
 */

#include "n64/frontend/selectionpanel.h"

/** Position, size, colour, and text layout of the controller settings box. */
enum {
    CONTROLS_ALTERNATE_LIST_CONTROLLERS = 2, /*!< Panels below this index use the alternate list. */
    CONTROLS_CENTER_X = 160,                 /*!< Screen centre X blended into the box X. */
    CONTROLS_CENTER_Y = 120,                 /*!< Screen centre Y blended into the box Y. */
    CONTROLS_X_POSITION_WEIGHT = 7,          /*!< Weight of the panel X in the box X. */
    CONTROLS_X_POSITION_DIVISOR = 8,         /*!< Divisor of the weighted box X sum. */
    CONTROLS_Y_POSITION_WEIGHT = 11,         /*!< Weight of the panel Y in the box Y. */
    CONTROLS_Y_POSITION_DIVISOR = 12,        /*!< Divisor of the weighted box Y sum. */
    CONTROLS_HALF_WIDTH = 64,                /*!< Half the box width in pixels. */
    CONTROLS_HALF_HEIGHT = 52,               /*!< Half the box height in pixels. */
    CONTROLS_BEVEL_WIDTH = 1,                /*!< Width of the inner bevel in pixels. */
    CONTROLS_OUTER_BEVEL_WIDTH = 2,  /*!< Width of the outer zero-opacity frame in pixels. */
    CONTROLS_BACKGROUND_GRAY = 64,   /*!< Grey level of the box background. */
    CONTROLS_WHITE = 255,            /*!< Component value of the white upper-left bevel. */
    CONTROLS_FONT_HEIGHT = 5,        /*!< Font height argument of the row text. */
    CONTROLS_TEXT_REGION_WIDTH = 1,  /*!< Width of each text region. */
    CONTROLS_TEXT_REGION_HEIGHT = 1, /*!< Height of each text region. */
    CONTROLS_LABEL_GAP = 4,          /*!< Gap in pixels between a right-aligned label and X. */
    CONTROLS_FIRST_ROW_OFFSET = -42, /*!< Offset of the first row from the box centre Y. */
    CONTROLS_ROW_HEIGHT = 9,         /*!< Vertical distance between rows in pixels. */
    CONTROLS_ROW_COUNT = 11,         /*!< Number of rows, including the profile name row. */
    CONTROLS_NO_BINDING = -1         /*!< Button value of a row without a binding. */
};

/** Packed text colour of an unselected row. */
#define CONTROLS_ROW_COLOR 0xe0e0e0e0U
/** Packed text colour of the selected row. */
#define CONTROLS_SELECTED_ROW_COLOR 0x0000ffffU
/** Append a texture rectangle with whole-pixel edges to the selected display list.
 * The expansion uses the displayList variable of the caller.
 * @param left Left edge in pixels.
 * @param top Top edge in pixels.
 * @param right Right edge in pixels.
 * @param bottom Bottom edge in pixels.
 */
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
