#ifndef XG1_N64_TRACKSELECTIONRENDER_H
#define XG1_N64_TRACKSELECTIONRENDER_H

/**
 * @file
 * Renderer of the track-selection screen and its gradient-bar and control-sheet parameters.
 */

#include "ultratypes.h"

/** Gradient-bar layout, RGBA channels, and control-sheet frame identifiers. */
enum {
    TRACK_MENU_UPPER_BAR_X = 60,          /*!< Left edge of the fixed upper gradient. */
    TRACK_MENU_UPPER_BAR_Y = 26,          /*!< Top edge of the fixed upper gradient. */
    TRACK_MENU_UPPER_BAR_WIDTH = 260,     /*!< Width of the upper gradient. */
    TRACK_MENU_TITLE_BAR_WIDTH = 250,     /*!< Width of the title-relative reverse gradient. */
    TRACK_MENU_BAR_HEIGHT = 3,            /*!< Vertical extent of both gradients. */
    TRACK_MENU_COLOR_MAX = 255,           /*!< Fully enabled eight-bit colour channel. */
    TRACK_MENU_CONTROL_ALPHA = 128,       /*!< Primitive alpha applied to the control sprites. */
    TRACK_MENU_A_BUTTON_FRAME = 0,        /*!< Green A button in original resource 28. */
    TRACK_MENU_B_BUTTON_FRAME = 1,        /*!< Blue B button in original resource 28. */
    TRACK_MENU_UP_ARROW_FRAME = 2,        /*!< Upward arrow in original resource 28. */
    TRACK_MENU_DOWN_ARROW_FRAME = 3,      /*!< Downward arrow in original resource 28. */
    TRACK_MENU_A_BUTTON_X = 52 * 4,       /*!< A-button centre X in quarter-pixel sprite units. */
    TRACK_MENU_UP_ARROW_X = 32 * 4,       /*!< Upper-arrow centre X in quarter-pixel units. */
    TRACK_MENU_UPPER_CONTROL_Y = 24 * 4,  /*!< Upper controls' centre Y in quarter-pixel units. */
    TRACK_MENU_B_BUTTON_X = 268 * 4,      /*!< B-button centre X in quarter-pixel units. */
    TRACK_MENU_DOWN_ARROW_X = 288 * 4,    /*!< Lower-arrow centre X in quarter-pixel units. */
    TRACK_MENU_LOWER_CONTROL_Y = 220 * 4, /*!< Lower controls' centre Y in quarter-pixel units. */
    TRACK_MENU_SPRITE_SCALE_ONE = 65536,  /*!< Unit sprite scale in unsigned 16.16 units. */
    TRACK_MENU_INCOMING_PREVIEW = 0,      /*!< Current preview retains its entrance animation. */
    TRACK_MENU_OUTGOING_PREVIEW = 1       /*!< Outgoing preview uses stationary record rows. */
};

/** White RGBA corner colour for the opaque side of a gradient. */
#define TRACK_MENU_GRADIENT_WHITE 0xffffffffU

/** Convert signed title 16.16 coordinates to floating-point menu coordinates.
 * @ghidraAddress USA: 0x8009e2a0
 */
extern const f64 g_dTrackSelectionTitleFixedToPixels;

/**
 * Render scene playback, opposing gradient bars, controls, entries, and record previews.
 * Reserve one matrix from the entry graphics frame before rendering scene playback. Build
 * its title translation only after the fixed upper bar is flushed. The A button and upper
 * arrow are drawn only when the previous screen is race-mode or vehicle selection. Always
 * draw the B button and lower arrow, reacquiring the control-sheet resource before each draw.
 * Disable colour dithering around menu entries, then restore the magic-square mode. Draw
 * current and outgoing record previews only for nonnegative track indices and positive
 * opacity; their animation-mode arguments differ.
 * @param context Opaque frontend context forwarded unchanged to RenderMenuEntryLayers.
 * @pre Graphics frame, command cursor, animation playback, controls resource, and menu entries
 * are initialised. The captured frame has a free matrix slot. Queued quads, sprite frames,
 * and preview helpers have enough geometry and command storage. Valid preview indices address
 * track records. Title conversion fits the SDK's signed fixed-point matrix representation.
 * @ghidraAddress USA: 0x800e03c8
 */
void RenderTrackSelectionMenu(void *context);

#endif
