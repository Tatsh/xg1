#ifndef XG1_N64_SCROLLINGTRACKEFFECT_H
#define XG1_N64_SCROLLINGTRACKEFFECT_H

/**
 * @file
 * Static display lists, colour variants, and the renderer of scrolling track effects.
 */

#include "n64/scene/texturescroll.h"

/** Static setup extent, tile offset, and colour opacity for scrolling track effects. */
enum {
    SCROLLING_TRACK_SETUP_COMMANDS = 27, /*!< Commands through the terminating end marker. */
    SCROLLING_TRACK_RECORD_BYTES = 32,   /*!< Placement length consumed by the stream dispatcher. */
    SCROLLING_TRACK_RENDER_FLAGS = 3,    /*!< Update and render bits enabled at construction. */
    SCROLLING_TRACK_VARIANT_COUNT = 6,   /*!< Number of valid palette and geometry variants. */
    SCROLLING_TRACK_GEOMETRY_SLOT_COUNT = 7, /*!< Includes selector zero in the setup list. */
    SCROLLING_TRACK_SECOND_TILE_S = 32,      /*!< Tile-one S origin in whole texture texels. */
    SCROLLING_TRACK_ALPHA = 128              /*!< Fixed primitive and environment opacity. */
};

/**
 * Shared two-texture setup list, including its end command.
 * The terminator's zero second word also serves as selector zero in the constructor's geometry
 * lookup; selectors above zero begin immediately after the list. Preserve that overlap.
 * @ghidraAddress USA: 0x80110d50
 */
extern const Gfx g_adScrollingTrackEffectSetup[SCROLLING_TRACK_SETUP_COMMANDS];

/** Variant geometry pointers, indexed by the placement subtype; entry zero overlaps the setup
 * list's terminating second word. @ghidraAddress USA: 0x80110e24
 */
extern const Gfx *const g_apScrollingTrackEffectGeometry[SCROLLING_TRACK_GEOMETRY_SLOT_COUNT];

/** Two stored RGBA colours; the renderer supplies its own alpha for each. */
typedef struct {
    u8 primitive[4];   /*!< Primitive RGBA, with stored alpha unused by this effect. */
    u8 environment[4]; /*!< Environment RGBA, with stored alpha unused by this effect. */
} ScrollingTrackEffectColorPair;

/** Six colour variants selected by placement subtype minus one.
 * @ghidraAddress USA: 0x80110e40
 */
extern const ScrollingTrackEffectColorPair
    g_asScrollingTrackEffectColors[SCROLLING_TRACK_VARIANT_COUNT];

/**
 * Append a camera-relative scrolling track-effect sublist and one scene matrix.
 * Record the entry alternate cursor in the object. Build a translation from world position
 * minus camera eye, pack into the current scene matrix slot and supplied bank, then load
 * modelview and increment the scene count. Reread matrix base, count, and cursor after helpers.
 * Append setup, tile-zero T scroll, tile-one T scroll with a 32-texel S origin, primitive RGB,
 * environment RGB, the current geometry list, and an end command. Phase coordinates use only
 * twelve bits, and both colour commands use alpha 128. Exactly eight commands are appended.
 * @param camera Readable camera whose first three floats provide the world-space eye.
 * @param object Writable existing track effect with readable position, phases, colours, and list.
 * @param matrixBank Scene matrix bank, zero or one, preserved across helper calls.
 * @pre Scene matrix and graphics services are initialised. Current matrix base and count select
 * valid writable storage before packing and after helper calls. Alternate output has room for
 * eight commands. Object, camera, command and matrix storage are disjoint. Static setup and the
 * selected geometry remain available for later RSP execution. Incomplete object storage remains
 * valid; this view must not be used to allocate, copy, initialise, or stride scene objects.
 * @ghidraAddress USA: 0x801059b0
 */
void RenderScrollingTrackEffect(const RacerCameraState *camera,
                                TrackEffectScroll *object,
                                s32 matrixBank);

#endif
