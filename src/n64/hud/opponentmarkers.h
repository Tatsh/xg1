#ifndef XG1_N64_OPPONENTMARKERS_H
#define XG1_N64_OPPONENTMARKERS_H

/**
 * @file
 * The edge markers that point towards opponents outside the viewport, with their layout
 * limits and geometry constants.
 */

#include "n64/hud/raceprogressstrip.h"

/** Screen limits, fade parameters, and atlas indices for opponent direction markers. */
enum {
    OPPONENT_MARKER_LEFT = 20,              /*!< Minimum left boundary, in pixels. */
    OPPONENT_MARKER_RIGHT = 300,            /*!< Maximum right boundary, in pixels. */
    OPPONENT_MARKER_TOP = 16,               /*!< Minimum top boundary, in pixels. */
    OPPONENT_MARKER_BOTTOM = 224,           /*!< Maximum bottom boundary, in pixels. */
    OPPONENT_MARKER_MAX_ALPHA = 224,        /*!< Opacity before subtracting the label fade. */
    OPPONENT_MARKER_TEXTURE = 25,           /*!< Atlas image for mode zero. */
    OPPONENT_MARKER_ALTERNATE_TEXTURE = 28, /*!< Atlas image for any nonzero mode. */
    OPPONENT_MARKER_TEXTURE_SCALE = 0x8000  /*!< RSP texture scale along both axes. */
};

/** Half multiplier for the clamped rectangle centre. @ghidraAddress USA: 0x8009ca2c */
#define OPPONENT_MARKER_HALF 0.5f
/** Minimum intersection denominator magnitude. @ghidraAddress USA: 0x8009ca30 */
#define OPPONENT_MARKER_INTERSECTION_EPSILON 0.0001
/** Rejected or nonpositive intersection parameter. @ghidraAddress USA: 0x8009ca38 */
#define OPPONENT_MARKER_NO_INTERSECTION 4294967296.0f
/** Double-precision inset from the selected rectangle edge. @ghidraAddress USA: 0x8009ca48 */
#define OPPONENT_MARKER_INSET_SCALE 0.8

/**
 * Select the smaller parameter, with the second argument preferred for unordered comparisons.
 * @param a First expression without side effects; may be evaluated twice.
 * @param b Second expression without side effects; may be evaluated twice.
 * @return First value when a is at most b; otherwise b.
 */
#define OPPONENT_MARKER_MIN(a, b) ((a) <= (b) ? (a) : (b))

/**
 * Draw yellow direction markers inside the clamped viewport rectangle.
 * Skip the observing sound-racer index, transparent racers, and nonpositive marker opacity.
 * Opacity is 224 minus three halves of the camera label opacity, with integer truncation.
 * Directions use camera eye-to-target forward and its cross product with the camera up vector.
 * The nearest positive rectangle-edge intersection is inset by 0.8 before positioning a marker.
 * Even a nonpositive racer count emits the three setup commands after calculating camera axes.
 * @param racer Readable observing racer; soundRacerIndex identifies the excluded array entry.
 * @param viewport Readable screen rectangle; edges clamp against pixels 20, 300, 16, and 224.
 * @param camera Readable full camera with label opacity for every racer in the array.
 * @param mode Zero selects atlas image 25; any nonzero value selects image 28.
 * @pre Camera forward and each eligible camera-to-racer direction have nonzero length.
 * Racer count fits the racer and camera-label arrays. Intermediates are finite and integer
 * conversions fit signed 32 bits. Texture descriptors, pixels, palettes, and graphics buffers
 * are valid, with space for all original helper commands.
 * @ghidraAddress USA: 0x800be51c
 */
void DrawOffscreenOpponentMarkers(RacerPhysicsStateCandidate *racer,
                                  RaceViewportRectangleCandidate *viewport,
                                  RaceViewportCameraCandidate *camera,
                                  s32 mode);

#endif
