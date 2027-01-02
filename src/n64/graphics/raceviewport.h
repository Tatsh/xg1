#ifndef XG1_RACEVIEWPORT_H
#define XG1_RACEVIEWPORT_H

/**
 * @file
 * Split-screen arrangements, the screen rectangles of the race viewports, and the rendering of
 * one race viewport.
 */

#include "ultratypes.h"

/** Screen arrangements selected by the race configuration. */
enum {
    RACE_VIEWPORT_SINGLE,          /*!< One full-screen view. */
    RACE_VIEWPORT_TWO_HORIZONTAL,  /*!< Full-width upper and lower views. */
    RACE_VIEWPORT_TWO_VERTICAL,    /*!< Full-height left and right views. */
    RACE_VIEWPORT_FOUR,            /*!< Four quarter-screen views in row order. */
    RACE_VIEWPORT_THREE_QUADRANTS, /*!< Upper-left, upper-right, and lower-left views. */
    RACE_VIEWPORT_THREE_TOP_WIDE,  /*!< Full-width upper view and two lower views. */
    RACE_VIEWPORT_THREE_LEFT_TALL  /*!< Full-height left view and two right views. */
};

/** Pixel rectangle and projected-coordinate scale and offset, with a 32-byte N64 stride. */
typedef struct {
    s32 left;                /*!< Left pixel coordinate. */
    s32 top;                 /*!< Top pixel coordinate. */
    s32 width;               /*!< Horizontal extent in pixels. */
    s32 height;              /*!< Vertical extent in pixels. */
    f32 projectionScale[2];  /*!< Projected XY scale; not always half the rectangle dimensions. */
    f32 projectionOffset[2]; /*!< Projected XY origin in screen pixels. */
} RaceViewportRectangleCandidate;

/**
 * Current screen arrangement from the RACE_VIEWPORT constants.
 * @ghidraAddress USA: 0x8009567c
 */
extern s32 g_nSplitScreenLayout;

/** Current graphics matrix bank, zero or one, shared by viewport and HUD rendering.
 * @ghidraAddress USA: 0x80095690
 */
extern s32 g_nViewportMatrixBank;

/**
 * Screen rectangles and projected-coordinate parameters for at least four viewports.
 * Unused entries preserve their previous values when the layout changes.
 * @ghidraAddress USA: 0x801771c8
 */
extern RaceViewportRectangleCandidate g_adRaceViewportRectangles[];

/**
 * Configure active viewport rectangles from the current screen arrangement.
 * Values outside the seven RACE_VIEWPORT layouts do not change any entry.
 * Full and two-player views use projection scales (160,120); quarter views use (120,90).
 * Unused entries are neither cleared nor copied.
 * @ghidraAddress USA: 0x8004e47c
 */
void ConfigureSplitScreenViewports(void);

/**
 * Render a camera through a selected race viewport and model-detail mode.
 * @param cameraIndex Index of an initialised camera, normally zero through three.
 * @param farClipScale Multiplier applied to the camera far clip distance.
 * @param viewportIndex Index of a configured rectangle, normally zero through three.
 * @param fieldOfView Perspective field of view in degrees.
 * @param modelDetailMode Model-detail selection forwarded to scene rendering.
 * @ghidraAddress USA: 0x8006b1ac
 */
void RenderRaceSceneViewport(
    s32 cameraIndex, f32 farClipScale, s32 viewportIndex, f32 fieldOfView, s32 modelDetailMode);

#endif
