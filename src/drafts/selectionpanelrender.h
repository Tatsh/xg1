#ifndef XG1_SELECTIONPANELRENDER_DRAFT_H
#define XG1_SELECTIONPANELRENDER_DRAFT_H

#include "controllersettings.h"
#include "menubackground.h"
#include "racehud.h"
#include "vehiclepreview.h"

enum {
    SELECTION_PANEL_MINIMUM_EXTENT = 4,
    SELECTION_VIEWPORT_DEPTH = 511,
    SELECTION_NAME_FADE_THRESHOLD = 64,
    SELECTION_NAME_FADE_MULTIPLIER = 4,
    SELECTION_NAME_FADE_DIVISOR = 3,
    SELECTION_NAME_FADE_OFFSET = 85,
    SELECTION_NAME_INSET = 8,
    SELECTION_NAME_MINIMUM_X = 28,
    SELECTION_NAME_MINIMUM_Y = 24,
    SELECTION_NAME_FONT_HEIGHT = 5,
    SELECTION_TEXT_REGION_WIDTH = 1,
    SELECTION_TEXT_REGION_HEIGHT = 1,
    SELECTION_READY_TEXT_HEIGHT = 16,
    SELECTION_READY_PROMPT_TEXT_ID = 1,
    SELECTION_READY_TEXT_WIDTH = 240,
    SELECTION_TEXT_WHITE = 0xffffff,
    SELECTION_BACKGROUND_OPACITY_DIVISOR = 2
};

#define SELECTION_PANEL_CENTER_BIAS 1.0f
#define SELECTION_PANEL_CENTER_SCALE 0.5f
#define SELECTION_PANEL_MODEL_SCALE (1.0f / 512.0f)
#define SELECTION_PANEL_BORDER_PIXEL GPACK_RGBA5551(0, 0, 0, 1)
#define SELECTION_PANEL_BORDER_COLOR                                                               \
    ((SELECTION_PANEL_BORDER_PIXEL << 16) | SELECTION_PANEL_BORDER_PIXEL)

/** @ghidraAddress USA: 0x8017aa50 */
extern RacerPhysicsModelCandidate *g_apVehicleSelectionModels[SELECTION_VEHICLE_CAPACITY];
/** @ghidraAddress USA: 0x8009e644 */
extern const char g_szSelectionPanelNameFormat[];
/** @ghidraAddress USA: 0x8009e64c */
extern const char g_szSelectionPanelReadyFormat[];

/** @ghidraAddress USA: 0x800e5d68 */
void DrawVehicleSelectionStatistics(s32 vehicle,
                                    const s32 *statistics,
                                    s32 left,
                                    s32 right,
                                    s32 top,
                                    s32 bottom,
                                    s32 opacity,
                                    s32 selectedVehicle);
/** @ghidraAddress USA: 0x800e6a08 */
void RenderVehicleSelectionPanel(VehicleSelectionPanel *panel);

#endif
