#ifndef XG1_N64_TURNINDICATOR_H
#define XG1_N64_TURNINDICATOR_H

/**
 * @file
 * The turn-direction indicator of the full-screen race HUD, its model display lists, and its
 * render modes.
 */

#include "n64/graphics/raceviewportcamera.h"

/** Minimum distance traversed by the path lookahead, in world units. @ghidraAddress USA: 0x8009c908
 */
#define TURN_INDICATOR_LOOKAHEAD_DISTANCE 6000.0f
/** Degrees of yaw per unit of lateral direction. @ghidraAddress USA: 0x8009c90c */
#define TURN_INDICATOR_YAW_SCALE 90.0f
/** Exclusive upper lateral-direction threshold. @ghidraAddress USA: 0x8009c910 */
#define TURN_INDICATOR_STRAIGHT_MAXIMUM 0.2
/** Exclusive lower lateral-direction threshold. @ghidraAddress USA: 0x8009c918 */
#define TURN_INDICATOR_STRAIGHT_MINIMUM (-0.2)
/** Fixed downward-facing model pitch, in degrees. */
#define TURN_INDICATOR_PITCH 20.0f

/** Fade bounds and immutable display-list lengths. */
enum {
    TURN_INDICATOR_FADE_STEP = 16,      /*!< Per-call change of the camera opacity. */
    TURN_INDICATOR_MAX_OPACITY = 255,   /*!< Fully visible opacity. */
    TURN_INDICATOR_BLUE = 50,           /*!< Blue component of the yellow primitive colour. */
    TURN_INDICATOR_SETUP_COMMANDS = 17, /*!< Setup commands, including the end command. */
    TURN_INDICATOR_MODEL_COMMANDS = 25  /*!< Model commands, including the end command. */
};

/**
 * Depth-writing blender that selects unscaled input colour.
 * @param cycle Literal 1 or 2 selecting the RDP blender cycle.
 * @return Render-mode flags for that cycle.
 */
#define TURN_INDICATOR_DEPTH_MODE(cycle)                                                           \
    (AA_EN | Z_CMP | Z_UPD | IM_RD | ALPHA_CVG_SEL |                                               \
     GBL_c##cycle(G_BL_CLR_IN, G_BL_0, G_BL_CLR_IN, G_BL_1))
/**
 * Fully visible model pass using destination alpha in the blender denominator.
 * @param cycle Literal 1 or 2 selecting the RDP blender cycle.
 * @return Render-mode flags for that cycle.
 */
#define TURN_INDICATOR_OPAQUE_MODE(cycle)                                                          \
    (AA_EN | Z_CMP | Z_UPD | IM_RD | ALPHA_CVG_SEL |                                               \
     GBL_c##cycle(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM))
/**
 * Fading model pass with depth comparison and wrapped coverage.
 * @param cycle Literal 1 or 2 selecting the RDP blender cycle.
 * @return Render-mode flags for that cycle.
 */
#define TURN_INDICATOR_FADE_MODE(cycle)                                                            \
    (AA_EN | Z_CMP | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | ZMODE_XLU | FORCE_BL |                    \
     GBL_c##cycle(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))

/**
 * Initial state for the turn-indicator model, including lighting and combiner setup.
 * @ghidraAddress USA: 0x801095d0
 */
extern Gfx g_adTurnIndicatorSetup[TURN_INDICATOR_SETUP_COMMANDS];
/**
 * Turn-indicator geometry and its final state commands.
 * @ghidraAddress USA: 0x80109488
 */
extern Gfx g_adTurnIndicatorModel[TURN_INDICATOR_MODEL_COMMANDS];

/**
 * Sample the path ahead and draw a fading direction model in the HUD.
 * Lookahead repeats until accumulated segment distance is at least 6000 world units.
 * Terminal nodes use the current node's alternate branch link. Any sampled link mismatch,
 * lateral direction inside the open interval (-0.2, 0.2), or negative forward direction
 * reduces opacity by 16 towards zero. Other samples increase opacity by 16 towards 255.
 * The model uses pitch 20 degrees and yaw equal to negative lateral direction times 90.
 * An invisible indicator still performs all path, direction, and rotation calculations.
 * @param camera Writable full camera; only turnIndicatorOpacity changes.
 * @param racer Readable racer with a valid active path sample, direction, and lateral axis.
 * @param x Horizontal screen position in pixels.
 * @param y Vertical screen position in pixels.
 * @param scale Model scale; the Y axis uses its negative.
 * @pre Active sample is zero or one. Successor and alternate-link traversals are valid and
 * eventually accumulate the lookahead distance. Normalised directions have nonzero length.
 * Opacity is zero through 255. Arithmetic is finite and fixed-matrix conversions fit s32.
 * Graphics and matrix buffers have capacity; the matrix bank is zero or one.
 * @ghidraAddress USA: 0x800bad60
 */
void DrawTrackTurnDirectionIndicator(RaceViewportCameraCandidate *camera,
                                     RacerPhysicsStateCandidate *racer,
                                     s32 x,
                                     s32 y,
                                     f32 scale);

#endif
