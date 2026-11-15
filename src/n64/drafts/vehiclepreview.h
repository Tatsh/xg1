#ifndef XG1_VEHICLEPREVIEW_DRAFT_H
#define XG1_VEHICLEPREVIEW_DRAFT_H

#include "n64/drafts/racerphysics.h"
#include "n64/drafts/raceviewport.h"
#include "n64/graphicsmemory.h"
#include "n64/resource.h"
#include "n64/vehiclepreviewdata.h"
#include "n64/vehicleselection.h"

#define PREVIEW_FIELD_OF_VIEW 33.0f
#define PREVIEW_ASPECT (4.0f / 3.0f)
#define PREVIEW_NEAR_PLANE 40.0f
#define PREVIEW_FAR_PLANE 8000.0f
#define PREVIEW_PROJECTION_SCALE 1.0f
#define PREVIEW_SCREEN_SCALE 3.0f
#define PREVIEW_SCREEN_DIVISOR 0.25f
#define PREVIEW_SCREEN_CENTER_X 160.0f
#define PREVIEW_SCREEN_CENTER_Y 120.0f
#define PREVIEW_EYE_Y 60.0f
#define PREVIEW_EYE_Z -406.0f
#define PREVIEW_UP_Y -1.0f
#define PREVIEW_MIDPOINT_SCALE 0.5f
#define PREVIEW_HALF_TURN 180.0f
#define PREVIEW_VERTICAL_OFFSET 8.0f
#define PREVIEW_MIRROR_TRANSLATION 48.0f
#define PREVIEW_LIGHT_RED_PHASE_STEP (1.0 / 140.0)
#define PREVIEW_LIGHT_COLOR_RANGE 64.0
#define PREVIEW_LIGHT_GREEN_PHASE_STEP (1.0 / 190.0)
#define PREVIEW_LIGHT_BLUE_PHASE_STEP (1.0 / 210.0)
#define PREVIEW_MATERIAL_RED_PHASE_STEP (1.0 / 150.0)
#define PREVIEW_MATERIAL_COLOR_RANGE 127.0
#define PREVIEW_MATERIAL_GREEN_PHASE_STEP (1.0 / 170.0)
#define PREVIEW_MATERIAL_COLOR_CENTER 128.0
#define PREVIEW_MATERIAL_BLUE_PHASE_STEP (1.0 / 110.0)
#define PREVIEW_REFLECTION_RENDER_MODE                                                             \
    (Z_CMP | Z_UPD | IM_RD | CVG_DST_FULL | ZMODE_XLU | FORCE_BL |                                 \
     GBL_c1(G_BL_CLR_IN, G_BL_0, G_BL_CLR_IN, G_BL_1) |                                            \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))
#define PREVIEW_CC_TEXTURE_ALPHA TEXEL0, 0, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0
#define PREVIEW_CC_ENVIRONMENT_BLEND                                                               \
    COMBINED, ENVIRONMENT, ENV_ALPHA, ENVIRONMENT, COMBINED, 0, SHADE, 0
#define PREVIEW_CC_TEXTURE_REFLECTION TEXEL0, 0, TEXEL1, 0, TEXEL0, 0, PRIMITIVE, 0
#define PREVIEW_CC_TEXTURE 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0
#define PREVIEW_CC_SHADE COMBINED, 0, SHADE, 0, COMBINED, 0, SHADE, 0
#define PREVIEW_OPAQUE_RENDER_MODE                                                                 \
    (AA_EN | Z_CMP | Z_UPD | IM_RD | CVG_DST_CLAMP | CVG_X_ALPHA | ALPHA_CVG_SEL |                 \
     GBL_c1(G_BL_CLR_IN, G_BL_0, G_BL_CLR_IN, G_BL_1) |                                            \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))
#define PREVIEW_SCAN_RENDER_MODE                                                                   \
    (Z_CMP | IM_RD | CVG_DST_FULL | ZMODE_DEC | FORCE_BL |                                         \
     GBL_c1(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA) |                                      \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))
#define PREVIEW_SCAN_TEXTURE_RENDER_MODE                                                           \
    (AA_EN | Z_CMP | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | ZMODE_XLU | FORCE_BL |                    \
     GBL_c1(G_BL_CLR_IN, G_BL_0, G_BL_CLR_IN, G_BL_1) |                                            \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))
#define PREVIEW_CC_SCAN_SHADE PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0
#define PREVIEW_CC_SCAN_TEXTURE PRIMITIVE, 0, SHADE, 0, TEXEL0, 0, TEXEL1, 0
#define PREVIEW_CC_SCAN_TEXTURE_ALPHA 0, 0, 0, COMBINED, COMBINED, 0, PRIMITIVE, 0

#define PREVIEW_SCAN_QUARTER_TURN 90.0f
#define PREVIEW_SCAN_TRANSITION_ALPHA_SCALE 96.0f
#define PREVIEW_SCAN_ALPHA_MAXIMUM 255.0f

enum {
    PREVIEW_SCAN_NONE = 0,
    PREVIEW_SCAN_REPEATING = 1,
    PREVIEW_SCAN_NEGATIVE_ROTATION = 2,
    PREVIEW_SCAN_POSITIVE_ROTATION = 3,
    PREVIEW_SCAN_INSET = 2,
    PREVIEW_PANEL_INSET = 1,
    PREVIEW_SCREEN_WIDTH = 320,
    PREVIEW_SCREEN_HEIGHT = 240,
    PREVIEW_SCAN_FADE_DIVISOR = 3,
    PREVIEW_SCAN_MINIMUM_ALPHA = 32,
    PREVIEW_SCAN_COLOR_SCALE = 7,
    PREVIEW_SCAN_COLOR_DIVISOR = 8,
    PREVIEW_SCAN_FIRST_PERIOD = 150,
    PREVIEW_SCAN_SECOND_PERIOD = 110,
    PREVIEW_SCAN_THIRD_PERIOD = 100,
    PREVIEW_SCAN_TRAVEL_STEP = 3,
    PREVIEW_SCAN_FIRST_OFFSET = 225,
    PREVIEW_SCAN_SECOND_OFFSET = 165,
    PREVIEW_SCAN_THIRD_STEP = 2,
    PREVIEW_SCAN_THIRD_OFFSET = 100,
    PREVIEW_SCAN_TEXTURE_WIDTH = 32,
    PREVIEW_SCAN_TEXTURE_HEIGHT = 32,
    PREVIEW_SCAN_TEXTURE_MASK = 5,
    PREVIEW_SCAN_SECOND_TEXTURE_TMEM = 256,
    PREVIEW_SCAN_TEXTURE_BYTES = 512,
    PREVIEW_SCAN_TEXTURE_ALPHA_STEP = 2,
    PREVIEW_SCAN_SCROLL_RATE = 2,
    PREVIEW_SCAN_REPEAT_RED = 128,
    PREVIEW_SCAN_REPEAT_GREEN = 192,
    PREVIEW_SCAN_REPEAT_LIGHT = 160
};

enum {
    PREVIEW_TEXTURE_SCALE = 0x8000,
    PREVIEW_FULL_TEXTURE_SCALE = 65535,
    PREVIEW_REFLECTION_OPACITY_DIVISOR = 4,
    PREVIEW_ENVIRONMENT_ALPHA = 144,
    PREVIEW_FOG_NEAR = 860,
    PREVIEW_FOG_FAR = 920,
    PREVIEW_FOG_OPACITY_DIVISOR = 2,
    PREVIEW_REFLECTION_DEPTH = 65535,
    PREVIEW_BASE_MATERIAL_SEGMENT = 4,
    PREVIEW_TEXTURE_MATERIAL_SEGMENT = 6,
    PREVIEW_SHADE_MATERIAL_SEGMENT = 7
};

enum {
    PREVIEW_WHITE_LIGHT_COLOR = 255,
    PREVIEW_DIM_LIGHT_COLOR = 128,
    PREVIEW_FIRST_LIGHT_X = -121,
    PREVIEW_FIRST_LIGHT_Y = -85,
    PREVIEW_FIRST_LIGHT_Z = -84,
    PREVIEW_SECOND_LIGHT_X = 110,
    PREVIEW_SECOND_LIGHT_Y = -85,
    PREVIEW_SECOND_LIGHT_Z = -84,
    PREVIEW_THIRD_LIGHT_X = 51,
    PREVIEW_THIRD_LIGHT_Y = 73,
    PREVIEW_THIRD_LIGHT_Z = 64,
    PREVIEW_ACTIVE_LIGHT_COUNT = 3
};

/** Render the selected vehicle and its animated scan planes into the menu display list.
 * @param model Readable vehicle model and chassis origins.
 * @param lights Writable seven-light record for the preview.
 * @param opacity Signed preview opacity used by material and scan effects.
 * @param ticks Animation tick count for colour and scan movement.
 * @param roll Roll angle in degrees.
 * @param pitch Pitch angle in degrees.
 * @param yaw Yaw angle in degrees.
 * @param x Horizontal screen placement.
 * @param y Vertical screen placement.
 * @param z Depth placement.
 * @param scale Model and scan scale; the scan path divides by this value.
 * @param left Left scissor edge in pixels.
 * @param right Right scissor edge in pixels.
 * @param top Top scissor edge in pixels.
 * @param bottom Bottom scissor edge in pixels.
 * @param scanMode Zero disables scans; one repeats, two and three rotate in opposite directions.
 * Other nonzero values draw only the common textured scans.
 * @pre Model, lights, menu frame, resource handles, and display-list cursors are valid.
 * @ghidraAddress USA: 0x800e3b48
 */
void RenderVehicleSelectionModelPreview(RacerPhysicsModelCandidate *model,
                                        Lights7 *lights,
                                        s32 opacity,
                                        s32 ticks,
                                        f32 roll,
                                        f32 pitch,
                                        f32 yaw,
                                        f32 x,
                                        f32 y,
                                        f32 z,
                                        f32 scale,
                                        s32 left,
                                        s32 right,
                                        s32 top,
                                        s32 bottom,
                                        s32 scanMode);

#endif
