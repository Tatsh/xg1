#ifndef XG1_N64_VEHICLEPREVIEW_H
#define XG1_N64_VEHICLEPREVIEW_H

/**
 * @file
 * Perspective parameters and the renderer of the rotating vehicle model preview.
 */

#include "n64/frontend/vehiclepreviewdata.h"
#include "n64/frontend/vehicleselection.h"
#include "n64/graphics/raceviewportcamera.h"
#include "n64/race/racerphysics.h"
#include "n64/resource/resource.h"
#include "n64/runtime/graphicsmemory.h"

/** Perspective field of view in degrees. */
#define PREVIEW_FIELD_OF_VIEW 33.0f
/** Width-to-height ratio of the preview projection. */
#define PREVIEW_ASPECT (4.0f / 3.0f)
/** Distance to the near clipping plane. */
#define PREVIEW_NEAR_PLANE 40.0f
/** Distance to the far clipping plane. */
#define PREVIEW_FAR_PLANE 8000.0f
/** Scale passed to the perspective matrix builder. */
#define PREVIEW_PROJECTION_SCALE 1.0f
/** Scale applied before converting menu coordinates to screen coordinates. */
#define PREVIEW_SCREEN_SCALE 3.0f
/** Final divisor factor for menu-to-screen coordinates. */
#define PREVIEW_SCREEN_DIVISOR 0.25f
/** Horizontal center of the preview viewport in pixels. */
#define PREVIEW_SCREEN_CENTER_X 160.0f
/** Vertical center of the preview viewport in pixels. */
#define PREVIEW_SCREEN_CENTER_Y 120.0f
/** Preview camera eye height. */
#define PREVIEW_EYE_Y 60.0f
/** Preview camera eye depth. */
#define PREVIEW_EYE_Z -406.0f
/** Camera up-vector Y component. */
#define PREVIEW_UP_Y -1.0f
/** Factor used to average the two chassis origins. */
#define PREVIEW_MIDPOINT_SCALE 0.5f
/** Half-turn added to the vehicle yaw in degrees. */
#define PREVIEW_HALF_TURN 180.0f
/** Vertical offset applied to the displayed vehicle. */
#define PREVIEW_VERTICAL_OFFSET 8.0f
/** Vertical displacement of the reflected vehicle. */
#define PREVIEW_MIRROR_TRANSLATION 48.0f
/** Red preview-light animation phase per tick. */
#define PREVIEW_LIGHT_RED_PHASE_STEP (1.0 / 140.0)
/** Amplitude of animated preview-light color channels. */
#define PREVIEW_LIGHT_COLOR_RANGE 64.0
/** Green preview-light animation phase per tick. */
#define PREVIEW_LIGHT_GREEN_PHASE_STEP (1.0 / 190.0)
/** Blue preview-light animation phase per tick. */
#define PREVIEW_LIGHT_BLUE_PHASE_STEP (1.0 / 210.0)
/** Red vehicle-material animation phase per tick. */
#define PREVIEW_MATERIAL_RED_PHASE_STEP (1.0 / 150.0)
/** Amplitude of animated vehicle-material color channels. */
#define PREVIEW_MATERIAL_COLOR_RANGE 127.0
/** Green vehicle-material animation phase per tick. */
#define PREVIEW_MATERIAL_GREEN_PHASE_STEP (1.0 / 170.0)
/** Center value of the animated vehicle-material color. */
#define PREVIEW_MATERIAL_COLOR_CENTER 128.0
/** Blue vehicle-material animation phase per tick. */
#define PREVIEW_MATERIAL_BLUE_PHASE_STEP (1.0 / 110.0)
/** Translucent render mode used for the reflected vehicle. */
#define PREVIEW_REFLECTION_RENDER_MODE                                                             \
    (Z_CMP | Z_UPD | IM_RD | CVG_DST_FULL | ZMODE_XLU | FORCE_BL |                                 \
     GBL_c1(G_BL_CLR_IN, G_BL_0, G_BL_CLR_IN, G_BL_1) |                                            \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))
/** Combine inputs for a shaded texture with primitive alpha. */
#define PREVIEW_CC_TEXTURE_ALPHA TEXEL0, 0, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0
/** Combine inputs for environment-color blending. */
#define PREVIEW_CC_ENVIRONMENT_BLEND                                                               \
    COMBINED, ENVIRONMENT, ENV_ALPHA, ENVIRONMENT, COMBINED, 0, SHADE, 0
/** Combine inputs for the vehicle's reflected textures. */
#define PREVIEW_CC_TEXTURE_REFLECTION TEXEL0, 0, TEXEL1, 0, TEXEL0, 0, PRIMITIVE, 0
/** Combine inputs that select a texture with primitive alpha. */
#define PREVIEW_CC_TEXTURE 0, 0, 0, TEXEL0, TEXEL0, 0, PRIMITIVE, 0
/** Combine inputs for the final shaded color. */
#define PREVIEW_CC_SHADE COMBINED, 0, SHADE, 0, COMBINED, 0, SHADE, 0
/** Opaque render mode used for the main vehicle. */
#define PREVIEW_OPAQUE_RENDER_MODE                                                                 \
    (AA_EN | Z_CMP | Z_UPD | IM_RD | CVG_DST_CLAMP | CVG_X_ALPHA | ALPHA_CVG_SEL |                 \
     GBL_c1(G_BL_CLR_IN, G_BL_0, G_BL_CLR_IN, G_BL_1) |                                            \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))
/** Render mode used for untextured scan planes. */
#define PREVIEW_SCAN_RENDER_MODE                                                                   \
    (Z_CMP | IM_RD | CVG_DST_FULL | ZMODE_DEC | FORCE_BL |                                         \
     GBL_c1(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA) |                                      \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))
/** Render mode used for textured scan planes. */
#define PREVIEW_SCAN_TEXTURE_RENDER_MODE                                                           \
    (AA_EN | Z_CMP | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | ZMODE_XLU | FORCE_BL |                    \
     GBL_c1(G_BL_CLR_IN, G_BL_0, G_BL_CLR_IN, G_BL_1) |                                            \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))
/** Combine inputs for primitive-colored scan shading. */
#define PREVIEW_CC_SCAN_SHADE PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0
/** First-cycle combine inputs for textured scans. */
#define PREVIEW_CC_SCAN_TEXTURE PRIMITIVE, 0, SHADE, 0, TEXEL0, 0, TEXEL1, 0
/** Second-cycle combine inputs for textured-scan alpha. */
#define PREVIEW_CC_SCAN_TEXTURE_ALPHA 0, 0, 0, COMBINED, COMBINED, 0, PRIMITIVE, 0

/** Quarter-turn applied to rotating scan planes in degrees. */
#define PREVIEW_SCAN_QUARTER_TURN 90.0f
/** Scale applied to the transition scan's alpha. */
#define PREVIEW_SCAN_TRANSITION_ALPHA_SCALE 96.0f
/** Upper bound of scan alpha values. */
#define PREVIEW_SCAN_ALPHA_MAXIMUM 255.0f

/** Scan modes, viewport dimensions, and scan animation parameters. */
enum {
    PREVIEW_SCAN_NONE = 0,                  /*!< Draw no scan planes. */
    PREVIEW_SCAN_REPEATING = 1,             /*!< Draw three repeating scan planes. */
    PREVIEW_SCAN_NEGATIVE_ROTATION = 2,     /*!< Draw scans with negative rotation. */
    PREVIEW_SCAN_POSITIVE_ROTATION = 3,     /*!< Draw scans with positive rotation. */
    PREVIEW_SCAN_INSET = 2,                 /*!< Inset of the scan scissor in pixels. */
    PREVIEW_PANEL_INSET = 1,                /*!< Inset of the restored panel scissor. */
    PREVIEW_SCREEN_WIDTH = 320,             /*!< Width of the menu framebuffer in pixels. */
    PREVIEW_SCREEN_HEIGHT = 240,            /*!< Height of the menu framebuffer in pixels. */
    PREVIEW_SCAN_FADE_DIVISOR = 3,          /*!< Divisor of opacity-dependent scan fading. */
    PREVIEW_SCAN_MINIMUM_ALPHA = 32,        /*!< Base alpha added to scan fading. */
    PREVIEW_SCAN_COLOR_SCALE = 7,           /*!< Numerator of scan color scaling. */
    PREVIEW_SCAN_COLOR_DIVISOR = 8,         /*!< Denominator of scan color scaling. */
    PREVIEW_SCAN_FIRST_PERIOD = 150,        /*!< Tick period of the first scan position. */
    PREVIEW_SCAN_SECOND_PERIOD = 110,       /*!< Tick period of the second scan position. */
    PREVIEW_SCAN_THIRD_PERIOD = 100,        /*!< Tick period of the third scan position. */
    PREVIEW_SCAN_TRAVEL_STEP = 3,           /*!< First and second scan travel per tick. */
    PREVIEW_SCAN_FIRST_OFFSET = 225,        /*!< Centering offset of the first scan. */
    PREVIEW_SCAN_SECOND_OFFSET = 165,       /*!< Centering offset of the second scan. */
    PREVIEW_SCAN_THIRD_STEP = 2,            /*!< Third scan travel per tick. */
    PREVIEW_SCAN_THIRD_OFFSET = 100,        /*!< Centering offset of the third scan. */
    PREVIEW_SCAN_TEXTURE_WIDTH = 32,        /*!< Scan texture width in texels. */
    PREVIEW_SCAN_TEXTURE_HEIGHT = 32,       /*!< Scan texture height in texels. */
    PREVIEW_SCAN_TEXTURE_MASK = 5,          /*!< Texture coordinate mask for 32 texels. */
    PREVIEW_SCAN_SECOND_TEXTURE_TMEM = 256, /*!< Texture memory offset of the second scan. */
    PREVIEW_SCAN_TEXTURE_BYTES = 512,       /*!< Byte offset of the second scan texture. */
    PREVIEW_SCAN_TEXTURE_ALPHA_STEP = 2,    /*!< Alpha falloff per position unit. */
    PREVIEW_SCAN_SCROLL_RATE = 2,           /*!< Vertical texture scroll per tick. */
    PREVIEW_SCAN_REPEAT_RED = 128,          /*!< Red channel of the first repeating scan. */
    PREVIEW_SCAN_REPEAT_GREEN = 192,        /*!< Green channel of the first repeating scan. */
    PREVIEW_SCAN_REPEAT_LIGHT = 160         /*!< Bright channel of later repeating scans. */
};

/** Texture, material, reflection, and fog settings for the preview. */
enum {
    PREVIEW_TEXTURE_SCALE = 0x8000,         /*!< Half-scale texture coordinates. */
    PREVIEW_FULL_TEXTURE_SCALE = 65535,     /*!< Full-scale texture coordinates. */
    PREVIEW_REFLECTION_OPACITY_DIVISOR = 4, /*!< Reflection alpha divisor. */
    PREVIEW_ENVIRONMENT_ALPHA = 144,        /*!< Environment blend alpha. */
    PREVIEW_FOG_NEAR = 860,                 /*!< Near fog position. */
    PREVIEW_FOG_FAR = 920,                  /*!< Far fog position. */
    PREVIEW_FOG_OPACITY_DIVISOR = 2,        /*!< Fog alpha divisor. */
    PREVIEW_REFLECTION_DEPTH = 65535,       /*!< Primitive depth of the reflection. */
    PREVIEW_BASE_MATERIAL_SEGMENT = 4,      /*!< Base material display-list segment. */
    PREVIEW_TEXTURE_MATERIAL_SEGMENT = 6,   /*!< Textured material display-list segment. */
    PREVIEW_SHADE_MATERIAL_SEGMENT = 7      /*!< Shaded material display-list segment. */
};

/** Fixed light colors, directions, and active light count. */
enum {
    PREVIEW_WHITE_LIGHT_COLOR = 255, /*!< Full-intensity light channel. */
    PREVIEW_DIM_LIGHT_COLOR = 128,   /*!< Half-intensity light channel. */
    PREVIEW_FIRST_LIGHT_X = -121,    /*!< First light direction X component. */
    PREVIEW_FIRST_LIGHT_Y = -85,     /*!< First light direction Y component. */
    PREVIEW_FIRST_LIGHT_Z = -84,     /*!< First light direction Z component. */
    PREVIEW_SECOND_LIGHT_X = 110,    /*!< Second light direction X component. */
    PREVIEW_SECOND_LIGHT_Y = -85,    /*!< Second light direction Y component. */
    PREVIEW_SECOND_LIGHT_Z = -84,    /*!< Second light direction Z component. */
    PREVIEW_THIRD_LIGHT_X = 51,      /*!< Third light direction X component. */
    PREVIEW_THIRD_LIGHT_Y = 73,      /*!< Third light direction Y component. */
    PREVIEW_THIRD_LIGHT_Z = 64,      /*!< Third light direction Z component. */
    PREVIEW_ACTIVE_LIGHT_COUNT = 3   /*!< Number of active directional lights. */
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
