#ifndef XG1_N64_FRAMEBUFFERTILES_H
#define XG1_N64_FRAMEBUFFERTILES_H

/**
 * @file
 * Tile geometry, projection, and renderer of the captured-framebuffer tile transition.
 */

#include "n64/runtime/graphicsmemory.h"
#include "n64/transition/framebuffertransition.h"

/** Framebuffer tile geometry and texture-coordinate scales. */
enum {
    FRAMEBUFFER_TILE_COLUMNS = 8,         /*!< Number of quads across the framebuffer. */
    FRAMEBUFFER_TILE_ROWS = 8,            /*!< Number of quads down the framebuffer. */
    FRAMEBUFFER_TILE_SCREEN_WIDTH = 320,  /*!< Framebuffer width in pixels. */
    FRAMEBUFFER_TILE_SCREEN_HEIGHT = 240, /*!< Framebuffer height in pixels. */
    FRAMEBUFFER_TILE_WIDTH = 40,          /*!< Quad width in pixels. */
    FRAMEBUFFER_TILE_HEIGHT = 30,         /*!< Quad height in pixels. */
    FRAMEBUFFER_TILE_VERTICES = 4,        /*!< Vertices stored per quad. */
    FRAMEBUFFER_TILE_BANK_VERTICES = 256, /*!< Vertices in one complete grid bank. */
    FRAMEBUFFER_TILE_TEXEL_SHIFT = 5,     /*!< Fractional bits in RSP vertex texture coordinates. */
    FRAMEBUFFER_TILE_LOAD_ALIGN_MASK = -4, /*!< Align the left source texel to four pixels. */
    FRAMEBUFFER_TILE_LOAD_WIDTH_MAX = 63,  /*!< Maximum loaded width minus one. */
    FRAMEBUFFER_TILE_LOAD_HEIGHT_MAX = 31  /*!< Maximum loaded height minus one. */
};

/** Far plane of the default orthographic tile projection. */
#define FRAMEBUFFER_TILE_FAR_PLANE 1000.0f
/** Near plane of the default orthographic tile projection. */
#define FRAMEBUFFER_TILE_NEAR_PLANE -1000.0f
/** Scale of the default orthographic tile projection. */
#define FRAMEBUFFER_TILE_PROJECTION_SCALE 1.0f

/**
 * Select the smaller value; arguments may be evaluated more than once.
 * @param a First integer expression, without side effects.
 * @param b Second integer expression, without side effects.
 * @return The smaller value.
 */
#define FRAMEBUFFER_TILE_MIN(a, b) ((a) <= (b) ? (a) : (b))
/**
 * Select the larger value; arguments may be evaluated more than once.
 * @param a First integer expression, without side effects.
 * @param b Second integer expression, without side effects.
 * @return The larger value.
 */
#define FRAMEBUFFER_TILE_MAX(a, b) ((a) >= (b) ? (a) : (b))

/**
 * Antialiased opaque framebuffer compositing for either RDP cycle.
 * @param cycle Literal 1 or 2 selecting the RDP cycle.
 * @return Render-mode bitmask, including blender selection for the requested cycle.
 */
#define FRAMEBUFFER_TILE_RENDER_MODE(cycle)                                                        \
    (AA_EN | IM_RD | CVG_DST_CLAMP | ZMODE_OPA | ALPHA_CVG_SEL |                                   \
     GBL_c##cycle(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM))

/** One 4096-byte bank of vertices for the complete 64-tile grid. */
typedef Vtx FramebufferTransitionVertexBank[FRAMEBUFFER_TILE_BANK_VERTICES];

/**
 * Vertex banks indexed by the current viewport matrix bank, normally zero or one.
 * Each accessed bank has FRAMEBUFFER_TILE_BANK_VERTICES vertices; outer bounds are unproven.
 * @ghidraAddress USA: 0x801807d0
 */
extern FramebufferTransitionVertexBank g_aavFramebufferTransitionVertices[];

/**
 * Menu view-projection matrix, formed by guMtxCatL from guLookAt and guPerspective results.
 * @ghidraAddress USA: 0x801630a8
 */
extern Mtx g_sMenuPerspectiveViewProjection;

/**
 * RSP perspective-normalisation factor used with a transition-provided transform.
 * @ghidraAddress USA: 0x80175fd0
 */
extern u16 g_wMenuPerspectiveNormalization;

/**
 * Render captured framebuffer tiles through the selected transition callbacks.
 * Default rendering allocates one scene projection matrix when no transform callback exists.
 * Every call writes 256 vertices in the selected bank and emits texture loads for all 64 tiles.
 * The first column deliberately loads from four pixels before the captured-image row.
 * Requires valid graphics buffers, a selected transition descriptor, and display-list space.
 * @ghidraAddress USA: 0x800ef808
 */
void RenderFramebufferTileTransition(void);

#endif
