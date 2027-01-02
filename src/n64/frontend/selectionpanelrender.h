#ifndef XG1_SELECTIONPANELRENDER_DRAFT_H
#define XG1_SELECTIONPANELRENDER_DRAFT_H

/**
 * @file
 * Rendering of one vehicle selection panel with its layout constants, the preview models, and
 * the text format strings of the panel.
 */

#include "n64/frontend/menubackground.h"
#include "n64/frontend/selectionstats.h"
#include "n64/frontend/vehiclepreview.h"
#include "n64/hud/racehud.h"
#include "n64/input/controllersettings.h"

/** Geometry, text, and opacity constants of the panel rendering. */
enum {
    SELECTION_PANEL_MINIMUM_EXTENT =
        4, /*!< Width and height in pixels that a panel must exceed to be drawn. */
    SELECTION_VIEWPORT_DEPTH = 511, /*!< Depth scale and translation of the panel viewport. */
    SELECTION_NAME_FADE_THRESHOLD =
        64, /*!< Statistics opacity above which the player name is drawn. */
    SELECTION_NAME_FADE_MULTIPLIER =
        4, /*!< Multiplier of the statistics opacity in the name opacity. */
    SELECTION_NAME_FADE_DIVISOR =
        3, /*!< Divisor of the multiplied statistics opacity in the name opacity. */
    SELECTION_NAME_FADE_OFFSET =
        85, /*!< Amount subtracted from the scaled statistics opacity in the name opacity. */
    SELECTION_NAME_INSET = 8, /*!< Name offset in pixels from the top-left corner, and ready text
                                 offset above the centre. */
    SELECTION_NAME_MINIMUM_X = 28,      /*!< Smallest horizontal name position in pixels. */
    SELECTION_NAME_MINIMUM_Y = 24,      /*!< Smallest vertical name position in pixels. */
    SELECTION_NAME_FONT_HEIGHT = 5,     /*!< Pixel height argument of the name text. */
    SELECTION_TEXT_REGION_WIDTH = 1,    /*!< Third region integer of the name and ready text. */
    SELECTION_TEXT_REGION_HEIGHT = 1,   /*!< Fourth region integer of the name text. */
    SELECTION_READY_TEXT_HEIGHT = 16,   /*!< Pixel height argument of the ready text. */
    SELECTION_READY_PROMPT_TEXT_ID = 1, /*!< Localised menu text identifier of the ready prompt. */
    SELECTION_READY_TEXT_WIDTH = 240,   /*!< Fourth region integer of the ready text. */
    SELECTION_TEXT_WHITE = 0xffffff,    /*!< White RGB colour of the panel text. */
    SELECTION_BACKGROUND_OPACITY_DIVISOR =
        2 /*!< Divisor of the panel opacity for the background overlay. */
};

/** Amount added to the sum of two edges before the centre is computed in whole pixels. */
#define SELECTION_PANEL_CENTER_BIAS 1.0f
/** Factor that turns the sum of two edges into their midpoint. */
#define SELECTION_PANEL_CENTER_SCALE 0.5f
/** Scale of the preview model per pixel of panel width plus height. */
#define SELECTION_PANEL_MODEL_SCALE (1.0f / 512.0f)
/** Opaque black RGBA5551 pixel of the panel border. */
#define SELECTION_PANEL_BORDER_PIXEL GPACK_RGBA5551(0, 0, 0, 1)
/** Fill colour with the border pixel in both halves. */
#define SELECTION_PANEL_BORDER_COLOR                                                               \
    ((SELECTION_PANEL_BORDER_PIXEL << 16) | SELECTION_PANEL_BORDER_PIXEL)

/**
 * Preview model of each selectable vehicle, loaded when the screen opens.
 *
 * @ghidraAddress USA: 0x8017aa50
 */
extern RacerPhysicsModelCandidate *g_apVehicleSelectionModels[SELECTION_VEHICLE_CAPACITY];
/**
 * Font command string of the player name, ending in a byte string.
 *
 * @ghidraAddress USA: 0x8009e644
 */
extern const char g_szSelectionPanelNameFormat[];
/**
 * Font command string of the ready prompt, ending in a 16-bit string.
 *
 * @ghidraAddress USA: 0x8009e64c
 */
extern const char g_szSelectionPanelReadyFormat[];

/**
 * Draw a vehicle selection panel larger than the minimum extent.
 *
 * The routine draws the background overlay, the spinning vehicle preview, the statistics, the
 * controls page, the player name, the ready prompt, and a one-pixel black border, each at its
 * opacity scaled by the panel opacity.
 *
 * @param panel The panel to draw.
 * @ghidraAddress USA: 0x800e6a08
 */
void RenderVehicleSelectionPanel(VehicleSelectionPanel *panel);

#endif
