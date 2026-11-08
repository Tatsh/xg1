#ifndef XG1_RACEVIEWPORT_CANDIDATE_H
#define XG1_RACEVIEWPORT_CANDIDATE_H

#include "graphicsmemory.h"
#include "n64/drafts/racerlabels.h"
#include "n64/raceviewport.h"
#include "racerphysics.h"
#include "viewoverlay.h"
#include "weaponrender_types.h"

/** Per-racer label storage bound for each camera. */
enum { RACER_CAMERA_LABEL_CAPACITY = 8 /*!< Maximum racers represented by label arrays. */ };

/** Complete 0x1f0-byte camera extent with explicitly unfinished interior ranges. */
typedef struct {
    RacerCameraState view;    /*!< Eye, target, and up vectors in world coordinates. */
    f32 eyeVelocity[3];       /*!< Integrated chase-camera velocity at 0x24. */
    Mtx projectedView[2];     /*!< RSP view/projection matrices for the two graphics banks. */
    s32 farClipDistance;      /*!< Far clipping distance in world units. */
    s32 fogStart;             /*!< Fog onset parameter used by scene rendering. */
    s32 fogPlaneIndex;        /*!< Selected level fog plane. */
    u8 fogColor[3];           /*!< Fog red, green, and blue components at 0xbc..0xbe. */
    u8 unrecoveredFogTail[1]; /*!< Unresolved camera byte at 0xbf; padding is not established. */
    f32 frameDisplacement[3]; /*!< Current eye position minus its previous position. */
    f32 textureDepthOffset;   /*!< View-relative offset added to racer texture depth. */
    RacerPhysicsStateCandidate *racer; /*!< Camera owner, or null while unassigned. */
    u8 racerLabelInView[RACER_CAMERA_LABEL_CAPACITY]; /*!< Per-racer frustum and viewport flags. */
    u8 racerLabelNear[RACER_CAMERA_LABEL_CAPACITY];   /*!< Per-racer near-depth flags. */
    s32 racerLabelVisibleTicks[RACER_CAMERA_LABEL_CAPACITY]; /*!< Label visibility counters. */
    s32 racerLabelHiddenTicks[RACER_CAMERA_LABEL_CAPACITY];  /*!< Label rearm counters. */
    u8 racerLabelOpacity[RACER_CAMERA_LABEL_CAPACITY]; /*!< Label alpha values, normally 0..192. */
    s32 trackedFlashIdentifier; /*!< Selected intermittent-flash identifier, or negative one. */
    f32 trackedFlashDistanceSquared; /*!< Eye-to-selected-flash distance in squared world units. */
    s32 fogWhiteness;                /*!< Fog-colour interpolation weight towards white. */
    u8 unrecoveredFieldOfViewState[0xc]; /*!< Unfinished declarations at 0x138..0x143. */
    f32 speedFieldOfViewScale; /*!< Speed/boost response multiplier for the field of view. */
    TrackPathProbeCandidate pathTracking; /*!< Camera branch and track-frame samples at 0x148. */
    s32 turnIndicatorOpacity; /*!< Turn indicator alpha, initially 255; valid range 0..255. */
} RaceViewportCameraCandidate;

/** Relocated track object with a 40-byte N64 stride. */
typedef struct {
    s32 origin[3];    /*!< Object origin in world coordinates. */
    s32 minimum[3];   /*!< Minimum XYZ world bounds. */
    s32 maximum[3];   /*!< Maximum XYZ world bounds. */
    Gfx *displayList; /*!< Relocated display list for the object. */
} RaceViewportTrackObjectCandidate;

/**
 * Full camera records with a 0x1f0-byte stride; active indices are normally zero through three.
 * @ghidraAddress USA: 0x80094b80
 */
extern RaceViewportCameraCandidate g_adRaceViewportCameras[];
/**
 * Shared fixed-point identity transformation.
 * @ghidraAddress USA: 0x8015d730
 */
extern Mtx g_adViewportIdentityMatrix;
/**
 * Unscaled perspective matrices for the two graphics banks.
 * @ghidraAddress USA: 0x8015d770
 */
extern Mtx g_adViewportUnscaledProjection[2];
/**
 * Writable tile command retained for the first animated texture layer.
 * @ghidraAddress USA: 0x8016a520
 */
extern Gfx *g_pViewportFirstTextureTileCommand;
/**
 * Writable tile command retained for the second animated texture layer.
 * @ghidraAddress USA: 0x80168a8c
 */
extern Gfx *g_pViewportSecondTextureTileCommand;
/**
 * Shared initial viewport graphics-state display list.
 * @ghidraAddress USA: 0x80097480
 */
extern Gfx g_adViewportInitialRenderState[];
/**
 * Shared graphics-state display list for track geometry.
 * @ghidraAddress USA: 0x80097408
 */
extern Gfx g_adViewportTrackRenderState[];
/**
 * Double-precision multiplier for speed-dependent field-of-view response.
 * @ghidraAddress USA: 0x8004c3e0
 */
extern const f64 g_dViewportSpeedFieldOfViewScale;
/**
 * Speed gain used by the wide field-of-view option.
 * @ghidraAddress USA: 0x8004c3e8
 */
extern const f32 g_flViewportWideSpeedGain;
/**
 * Base field of view for the wide option, in degrees.
 * @ghidraAddress USA: 0x8004c3ec
 */
extern const f32 g_flViewportWideBaseFieldOfView;
/**
 * Base field of view for the fixed option, in degrees.
 * @ghidraAddress USA: 0x8004c3f0
 */
extern const f32 g_flViewportFixedBaseFieldOfView;
/**
 * Speed gain used by the reduced-response option.
 * @ghidraAddress USA: 0x8004c3f4
 */
extern const f32 g_flViewportReducedSpeedGain;
/**
 * Base angle for the inverted field-of-view calculation, in degrees.
 * @ghidraAddress USA: 0x8004c3f8
 */
extern const f32 g_flViewportInvertedFieldOfViewBase;
/**
 * Upper field-of-view clamp, in degrees.
 * @ghidraAddress USA: 0x8004c3fc
 */
extern const f32 g_flViewportMaximumFieldOfView;
/**
 * Lower field-of-view clamp, in degrees.
 * @ghidraAddress USA: 0x8004c400
 */
extern const f32 g_flViewportMinimumFieldOfView;
/**
 * Uniform world-to-view transformation scale.
 * @ghidraAddress USA: 0x8004c404
 */
extern const f32 g_flViewportWorldScale;
/**
 * Perspective near-plane distance.
 * @ghidraAddress USA: 0x8004c408
 */
extern const f32 g_flViewportNearPlane;
/**
 * Perspective projection scale argument.
 * @ghidraAddress USA: 0x8004c40c
 */
extern const f32 g_flViewportProjectionScale;
/**
 * Double-precision animation-tick multiplier for texture offsets.
 * @ghidraAddress USA: 0x8004c418
 */
extern const f64 g_dViewportTextureTickScale;
/**
 * Half-angle multiplier used by the projection calculation.
 * @ghidraAddress USA: 0x8004c42c
 */
extern const f32 g_flViewportHalfFieldOfView;

/**
 * Number of allocated reflection records for the current frame.
 * @ghidraAddress USA: 0x801755a0
 */
extern s32 g_nViewportReflectionCount;
/**
 * Reflection-look records, each with two graphics banks.
 * @ghidraAddress USA: 0x80175648
 */
extern LookAt g_adViewportReflections[][2];
/**
 * Shared display list for the optional rotating model.
 * @ghidraAddress USA: 0x80153678
 */
extern Gfx g_adViewportRotatingModel[];
/**
 * Double-precision multiplier for model animation angle.
 * @ghidraAddress USA: 0x8004c448
 */
extern const f64 g_dViewportModelRotationScale;
/**
 * Uniform scale for the optional rotating model.
 * @ghidraAddress USA: 0x8004c450
 */
extern const f32 g_flViewportRotatingModelScale;
/**
 * Multiplier converting view depth to texture offset.
 * @ghidraAddress USA: 0x8004c454
 */
extern const f32 g_flViewportDepthTextureScale;
/**
 * Animation speed for the first texture layer.
 * @ghidraAddress USA: 0x8004c45c
 */
extern const f32 g_flViewportFirstTextureSpeed;
/**
 * Tick divisor for the slow texture shift.
 * @ghidraAddress USA: 0x8004c460
 */
extern const f32 g_flViewportSlowTextureDivisor;
/**
 * Animation speed for the second texture layer.
 * @ghidraAddress USA: 0x8004c464
 */
extern const f32 g_flViewportSecondTextureSpeed;
/**
 * Tick divisor for the medium texture shift.
 * @ghidraAddress USA: 0x8004c468
 */
extern const f32 g_flViewportMediumTextureDivisor;
/**
 * Animation speed for the third texture layer.
 * @ghidraAddress USA: 0x8004c46c
 */
extern const f32 g_flViewportThirdTextureSpeed;
/**
 * Tick divisor for the fast texture shift.
 * @ghidraAddress USA: 0x8004c470
 */
extern const f32 g_flViewportFastTextureDivisor;
/**
 * Multiplier for the cloaking light direction.
 * @ghidraAddress USA: 0x8004c478
 */
extern const f32 g_flViewportCloakingLightDirectionScale;

/**
 * Interpolate signed integers with a 12-bit fractional weight.
 * @param first First endpoint.
 * @param second Second endpoint.
 * @param weight Fixed-point weight; 4096 selects the second endpoint.
 * @return Interpolated signed value.
 * @ghidraAddress USA: 0x80056b40
 */
s32 InterpolateIntegersFixed12(s32 first, s32 second, s32 weight);
/**
 * Build the clockwise Euler ZYX rotation used by scene and HUD models.
 * @param matrix Writable 4 by 4 result matrix.
 * @param x X rotation in degrees.
 * @param y Y rotation in degrees.
 * @param z Z rotation in degrees.
 * @ghidraAddress USA: 0x8005493c
 */
void BuildClockwiseEulerZYXRotationMatrix(f32 matrix[4][4], f32 x, f32 y, f32 z);

/** Viewport option bits, pass selectors, and graphics-format constants. */
enum {
    VIEWPORT_OPTION_ROTATING_MODEL = 1,       /*!< Draw the optional rotating model. */
    VIEWPORT_OPTION_WIDE_FIELD_OF_VIEW = 2,   /*!< Select wide base angle and speed response. */
    VIEWPORT_OPTION_FIXED_FIELD_OF_VIEW = 4,  /*!< Select the fixed base angle. */
    VIEWPORT_OPTION_INVERT_FIELD_OF_VIEW = 8, /*!< Invert the calculated field of view. */
    VIEWPORT_OPTION_HIDE_RACERS = 0x20,       /*!< Suppress racer geometry. */
    VIEWPORT_OPTION_FOG_OVERRIDE = 0x40,      /*!< Select the fog-colour override pass. */
    VIEWPORT_OPTION_POINT_FILTER = 0x80,      /*!< Select point-filtered rendering. */
    VIEWPORT_OPTION_BILLBOARD_MASK = 0x3000,  /*!< Bits selecting cheat billboard behaviour. */
    VIEWPORT_OPTION_EXTRA_BILLBOARD = 0x2000, /*!< Select the additional billboard mode. */
    VIEWPORT_OPTION_REDUCED_SPEED_FIELD_OF_VIEW =
        0x800,                            /*!< Reduce speed-dependent field-of-view response. */
    VIEWPORT_COLOR_MAXIMUM = 255,         /*!< Maximum colour component and opacity. */
    VIEWPORT_FOG_FAR_POSITION = 1000,     /*!< RDP far-fog parameter. */
    VIEWPORT_TRACK_BOUND_CORNERS = 8,     /*!< Corners tested for each axis-aligned object bound. */
    VIEWPORT_TEXTURE_HALF_SCALE = 0x8000, /*!< Half-scale RSP texture coordinates. */
    VIEWPORT_FOG_OVERRIDE_OPACITY = 96,   /*!< Opacity for the fog override pass. */
    VIEWPORT_STANDARD_RACER_MODE = 0,     /*!< Standard racer rendering pass. */
    VIEWPORT_SECONDARY_RACER_MODE = 1,    /*!< Secondary racer rendering pass. */
    VIEWPORT_SIMPLIFIED_RACER_MODE = 2,   /*!< Simplified racer rendering pass. */
    VIEWPORT_FIRST_PERSON_CAMERA_MODE = 1,       /*!< First-person camera mode code. */
    VIEWPORT_MODEL_PART_COUNT = 3,               /*!< Parts in the selected racer model. */
    VIEWPORT_ANIMATED_TEXTURE_FRAME_BYTES = 256, /*!< Bytes per animated texture frame. */
    VIEWPORT_CLOAK_FIXED_WEIGHT_SCALE = 4096, /*!< Unity for fixed-point cloaking interpolation. */
    VIEWPORT_CLOAK_LIGHT_TILT = 45,           /*!< Cloaking light tilt, in degrees. */
    VIEWPORT_CLOAK_LIGHT_BASE = 127,          /*!< Base signed light component magnitude. */
    VIEWPORT_CLOAK_VIEWER_OPACITY = 128,      /*!< Cloaking opacity for the observing racer. */
    VIEWPORT_REFLECTION_TEXTURE_SCALE_S = 0x1000, /*!< Reflection S texture scale. */
    VIEWPORT_REFLECTION_TEXTURE_SCALE_T = 0x800,  /*!< Reflection T texture scale. */
    VIEWPORT_ANIMATED_TEXTURE_WIDTH = 32,         /*!< Animated texture width, in texels. */
    VIEWPORT_ANIMATED_TEXTURE_HEIGHT = 16,        /*!< Animated texture height, in texels. */
    VIEWPORT_ANIMATED_TEXTURE_TILE = 1,           /*!< Tile index for animated textures. */
    VIEWPORT_ANIMATED_TEXTURE_PALETTE = 1,        /*!< Palette bank for animated textures. */
    VIEWPORT_ANIMATED_TEXTURE_TMEM_WORD = 0x80,   /*!< Animated texture origin, in TMEM words. */
    VIEWPORT_ANIMATED_TEXTURE_MASK_S = 5,         /*!< Logarithmic S wrapping extent. */
    VIEWPORT_ANIMATED_TEXTURE_MASK_T = 4,         /*!< Logarithmic T wrapping extent. */
    VIEWPORT_SLOW_TEXTURE_SHIFT = -2,             /*!< Texture shift for the slow animation rate. */
    VIEWPORT_MEDIUM_TEXTURE_SHIFT = -1, /*!< Texture shift for the medium animation rate. */
    VIEWPORT_FAST_TEXTURE_SHIFT = 0     /*!< Texture shift for the fast animation rate. */
};

/** Depth-writing pass for cloaking geometry. */
#define VIEWPORT_CLOAK_DEPTH_RENDER_MODE                                                           \
    (AA_EN | Z_CMP | Z_UPD | IM_RD | CVG_X_ALPHA | ALPHA_CVG_SEL |                                 \
     GBL_c1(G_BL_CLR_IN, G_BL_0, G_BL_CLR_IN, G_BL_1) |                                            \
     GBL_c2(G_BL_CLR_MEM, G_BL_0, G_BL_CLR_MEM, G_BL_1))
/** Blended colour pass for cloaking geometry. */
#define VIEWPORT_CLOAK_COLOR_RENDER_MODE                                                           \
    (AA_EN | Z_CMP | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | ZMODE_DEC | FORCE_BL |                    \
     GBL_c1(G_BL_CLR_IN, G_BL_0, G_BL_CLR_IN, G_BL_1) |                                            \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))
/** Combine base and reflection texels with primitive-modulated texture alpha. */
#define VIEWPORT_CC_TEXTURE_REFLECTION TEXEL0, 0, TEXEL1, 0, PRIMITIVE, 0, TEXEL0, 0
/** Multiply the preceding reflection colour by vertex shade. */
#define VIEWPORT_CC_REFLECTION_SHADE SHADE, 0, COMBINED, 0, 0, 0, 0, COMBINED
/** Multiply base texture colour by vertex shade. */
#define VIEWPORT_CC_TEXTURE_SHADE TEXEL0, 0, SHADE, 0, 0, 0, 0, TEXEL0
/** Forward the preceding colour and alpha. */
#define VIEWPORT_CC_COLOR_PASS 0, 0, 0, COMBINED, 0, 0, 0, COMBINED
/** Discard colour and forward texture alpha for depth coverage. */
#define VIEWPORT_CC_DEPTH_PASS 0, 0, 0, 0, 0, 0, 0, TEXEL0
/** Multiply texture colour by shade and texture alpha by primitive alpha. */
#define VIEWPORT_CC_CLOAK_COLOR TEXEL0, 0, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0
/** Depth-writing opaque racer pass with fog blending. */
#define VIEWPORT_OPAQUE_RACER_RENDER_MODE                                                          \
    (AA_EN | Z_CMP | Z_UPD | IM_RD | CVG_DST_CLAMP | CVG_X_ALPHA | ALPHA_CVG_SEL |                 \
     GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA) |                                   \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))
/** Translucent fog override pass with wrapped coverage. */
#define VIEWPORT_FOG_OVERRIDE_RENDER_MODE                                                          \
    (AA_EN | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | FORCE_BL |                                        \
     GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA) |                                   \
     GBL_c2(G_BL_CLR_IN, G_BL_A_FOG, G_BL_CLR_MEM, G_BL_1MA))
/** Depth-writing point-filter option with destination-alpha blending. */
#define VIEWPORT_POINT_FILTER_RENDER_MODE                                                          \
    (Z_CMP | Z_UPD | CVG_DST_FULL | ALPHA_CVG_SEL |                                                \
     GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA) |                                   \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM))

/**
 * Render and activate scheduled scene animations for a view.
 * @param camera Readable camera with initialised scene-animation dependencies.
 * @ghidraAddress USA: 0x800fbbd0
 */
void RenderAndActivateScheduledSceneAnimations(RaceViewportCameraCandidate *camera);
/**
 * Render visible objects from the scene-object lists.
 * @param camera Readable camera with valid view vectors.
 * @param bank Graphics bank, zero or one, with sufficient command and matrix storage.
 * @ghidraAddress USA: 0x8009f690
 */
void RenderVisibleSceneObjects(RaceViewportCameraCandidate *camera, s32 bank);
/**
 * Render lens flares for a configured camera.
 * @param cameraIndex Valid camera index with initialised flare, texture, and graphics storage.
 * @ghidraAddress USA: 0x80100488
 */
void RenderLensFlaresForView(s32 cameraIndex);
/**
 * Draw the screen flash associated with a racer.
 * @param racerIndex Valid racer index with initialised flash and graphics storage.
 * @ghidraAddress USA: 0x800f4a74
 */
void DrawRacerScreenFlash(s32 racerIndex);
/**
 * Render the racer cheat billboard for a camera.
 * @param racer Readable racer with valid billboard dependencies.
 * @param camera Readable camera with valid view vectors.
 * @param force Nonzero requests the forced billboard mode.
 * @ghidraAddress USA: 0x8005e054
 */
void RenderRacerCheatBillboard(RacerPhysicsStateCandidate *racer,
                               RaceViewportCameraCandidate *camera,
                               s32 force);

#endif
