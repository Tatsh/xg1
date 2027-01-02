#ifndef XG1_N64_ARTWORKWIDGET_H
#define XG1_N64_ARTWORKWIDGET_H

/**
 * @file
 * Menu widget that displays waving artwork panels, with its render modes and animation constants.
 */

#include "n64/frontend/wavingartwork.h"

/** Widget events, texture indexing, and colour parameters. */
enum {
    ARTWORK_WIDGET_INITIALISE = 0,      /*!< Allocate the panel and its movable vertex storage. */
    ARTWORK_WIDGET_RELEASE = 1,         /*!< Release panel resources and the panel allocation. */
    ARTWORK_WIDGET_UPDATE = 2,          /*!< Advance panel oscillators. */
    ARTWORK_WIDGET_RENDER = 3,          /*!< Draw the panel and menu artwork geometry. */
    ARTWORK_WIDGET_FULL_OPACITY = 255,  /*!< Initial stored panel opacity and white colour value. */
    ARTWORK_WIDGET_OPACITY_DIVISOR = 3, /*!< Divisor before narrowing mesh opacity to 16 bits. */
    ARTWORK_WIDGET_LOCALIZED_VALUE_STRIDE = 3, /*!< Word-index multiplier for texture selection. */
    ARTWORK_WIDGET_GEOMETRY_OPACITY = 85       /*!< Fixed opacity of the shaded menu geometry. */
};

/** Depth-tested, depth-writing translucent geometry with wrapped coverage.
 * @param cycle Blender cycle, one or two.
 * @return RDP render-mode bits for the selected cycle.
 */
#define ARTWORK_WIDGET_RENDER_MODE(cycle)                                                          \
    (AA_EN | Z_CMP | Z_UPD | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | FORCE_BL |                        \
     GBL_c##cycle(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))
/** Multiply primitive colour and opacity by vertex shade in each combiner cycle. */
#define ARTWORK_WIDGET_PRIMITIVE_SHADE PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0

/** Initial oscillator phase-rate scale. @ghidraAddress USA: 0x8004c354 */
#define ARTWORK_WIDGET_PHASE_RATE 0.6667f
/** Initial displacement amplitude scale. @ghidraAddress USA: 0x8004c358 */
#define ARTWORK_WIDGET_DISPLACEMENT_SCALE 1.25f
/** Initial phase-variation scale. @ghidraAddress USA: 0x8004c35c */
#define ARTWORK_WIDGET_VARIATION_RATE 1.0f
/** Pitch and heading of the panel transform, in degrees. @ghidraAddress USA: 0x8004c360 */
#define ARTWORK_WIDGET_TILT -20.0f
/** X and Y translation of the panel, in world units. @ghidraAddress USA: 0x8004c364 */
#define ARTWORK_WIDGET_TRANSLATION 48.0f
/** Uniform scale of the panel transform. @ghidraAddress USA: 0x8004c368 */
#define ARTWORK_WIDGET_PANEL_SCALE 0.7f
/** Uniform scale of the shaded geometry. @ghidraAddress USA: 0x8004c36c */
#define ARTWORK_WIDGET_GEOMETRY_SCALE 0.0625f

/**
 * Seven verified words following the options screen's English language identifier.
 * The first is texture image index seven; the next six are text identifiers 133 through 138.
 * The artwork callback indexes this mixed block at three times its stored selector, initially zero.
 * The declaration describes the verified view through the following menu-entry allocation.
 * @ghidraAddress USA: 0x8009683c
 */
extern s32 g_anGameOptionsLocalizedValues[7];
/** Fifty original display-list commands, including the terminator, for shaded options artwork.
 * @ghidraAddress USA: 0x80096f28
 */
extern Gfx g_adGameOptionsArtworkGeometry[50];

/**
 * Allocate, release, update, or render the waving artwork attached to an options menu entry.
 * Initialisation allocates a complete panel, initialises movable vertices without a texture,
 * sets oscillator scales, stores the allocation handle and pointer, and resets selector, option,
 * transition, and stored opacity. Release snapshots the handle before releasing panel resources.
 * Rendering allocates two menu matrices, selects an image from the shared language resource,
 * and draws the mesh with fade.choiceFade divided by three and narrowed to unsigned 16 bits.
 * Draw shaded geometry with white primitive colour and opacity 85, then restore orthographic and
 * identity matrices through physical addresses. Unsupported events return zero immediately.
 * @param entries Writable menu-entry allocation; the selected entry must exist.
 * @param index Index of the selected entry.
 * @param event Widget event; unrecognised values return zero without accessing entries.
 * @param buttons Unused button bits.
 * @param context Unused screen context; may be null.
 * @return Zero for every event.
 * @pre For release, update, or render, content.artwork refers to an initialised complete panel.
 * Initialisation requires sufficient movable heap storage. Rendering requires two free matrix
 * slots, display-list space, a valid language texture resource, and a selector whose tripled index
 * addresses the localisation block and selects a valid image. The normal caller uses selector zero.
 * @ghidraAddress USA: 0x80069b98
 */
s32 HandleWavingArtworkMenuWidget(
    MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context);

#endif
