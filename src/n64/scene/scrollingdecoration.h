#ifndef XG1_N64_SCROLLINGDECORATION_H
#define XG1_N64_SCROLLINGDECORATION_H

/**
 * @file
 * Static display lists and the renderer of the two-layer scrolling track decoration.
 */

#include "n64/scene/texturescroll.h"

/** Original display-list extents and primitive opacity. */
enum {
    SCROLLING_DECORATION_SETUP_COMMANDS = 29,  /*!< Shared texture and render setup commands. */
    SCROLLING_DECORATION_FIRST_COMMANDS = 108, /*!< First layer's geometry commands. */
    SCROLLING_DECORATION_SECOND_COMMANDS = 63, /*!< Second layer's geometry commands. */
    SCROLLING_DECORATION_ALPHA = 128           /*!< Fixed primitive opacity for both layers. */
};

/** Shared setup list, including texture loads and the list terminator.
 * @ghidraAddress USA: 0x8010f6e8
 */
extern const Gfx g_adScrollingDecorationSetup[SCROLLING_DECORATION_SETUP_COMMANDS];
/** First-layer geometry list, including its terminator.
 * @ghidraAddress USA: 0x8014bcb8
 */
extern const Gfx g_adScrollingDecorationFirstLayer[SCROLLING_DECORATION_FIRST_COMMANDS];
/** Second-layer geometry list, including its terminator.
 * @ghidraAddress USA: 0x8014c018
 */
extern const Gfx g_adScrollingDecorationSecondLayer[SCROLLING_DECORATION_SECOND_COMMANDS];

/**
 * Build a camera-relative translation and append a two-layer scrolling decoration sublist.
 * Record the current alternate command cursor in the object before matrix calls. Pack translation
 * into the current scene matrix slot and supplied bank, then load that slot into modelview and
 * advance the allocation count. Matrix-buffer and count changes during helper calls are visible
 * when the command is emitted. Append setup, tile-zero T scroll, tile-one S scroll, primitive RGB
 * with alpha 128, first-layer geometry, translucent render mode, second-layer geometry, and end.
 * Scroll coordinates retain only twelve bits. RGB is sampled after matrix packing. Nine commands
 * are appended; the caller executes the sublist through the recorded start pointer.
 * @param camera Readable camera whose first three eye-position floats supply the relative origin.
 * @param object Writable existing decoration with readable position, scroll phases, and RGB.
 * @param matrixBank Scene matrix bank, zero or one, preserved across matrix helper calls.
 * @pre Matrix services, resident static lists, and graphics buffers are initialised. Scene count
 * selects a valid slot before packing and after helpers. Alternate storage has nine free commands.
 * Camera, object, buffers, and matrices are disjoint. Unreconstructed object ranges remain valid.
 * @ghidraAddress USA: 0x801043d8
 */
void RenderTwoLayerScrollingDecoration(const RacerCameraState *camera,
                                       DecorationScroll *object,
                                       s32 matrixBank);

#endif
