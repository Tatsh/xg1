#ifndef XG1_N64_LENSFLARERENDER_H
#define XG1_N64_LENSFLARERENDER_H

/**
 * @file
 * Layout of lens flare sources, their ghost and halo images, and their rendering constants.
 */

#include "n64/graphics/matrix.h"
#include "n64/graphics/raceviewportcamera.h"
#include "n64/graphics/viewoverlay.h"
#include "n64/scene/lensflare.h"
#include "n64/scene/lensflareghost.h"

/** Flare kinds, halo texture layout, render colours, and ghost image sizes. */
enum {
    LENS_FLARE_VIEW_COUNT = 4,         /*!< Per-view records in each source. */
    LENS_FLARE_GHOSTS_ONLY = 0,        /*!< Kind drawing ghosts without a halo. */
    LENS_FLARE_HALO_WITH_GHOSTS = 1,   /*!< Kind drawing a coloured halo, ghosts, and a flash. */
    LENS_FLARE_HALO_ONLY = 2,          /*!< Kind drawing the second halo image without ghosts. */
    LENS_FLARE_SMALL_HALO = 3,         /*!< Kind drawing the third halo image at 0.75 scale. */
    LENS_FLARE_HALO_WIDTH = 64,        /*!< Texels per row of each I4 halo image. */
    LENS_FLARE_HALO_HEIGHT = 64,       /*!< Rows of each I4 halo image. */
    LENS_FLARE_HALO_BYTES = 2048,      /*!< Packed bytes per halo image. */
    LENS_FLARE_CULL_MARGIN = 32,       /*!< Viewport margin of the halo centre in screen pixels. */
    LENS_FLARE_TEXTURE_SCALE = 0x4000, /*!< S and T scale in unsigned 0.16 units. */
    LENS_FLARE_ALPHA_MAX = 255,        /*!< Full opacity and white environment components. */
    LENS_FLARE_PRIMITIVE_DEPTH = 0x7ff0, /*!< Primitive depth of the halo. */
    LENS_FLARE_FLASH_COLOR_BASE = 239,   /*!< Flash overlay component before the colour share. */
    LENS_FLARE_FLASH_COLOR_SHIFT = 4,    /*!< Right shift of each source colour in the flash. */
    LENS_FLARE_SMALL_GHOST_WIDTH = 16,   /*!< Texels per row of the small CI4 ghost. */
    LENS_FLARE_SMALL_GHOST_HEIGHT = 8,   /*!< Rows of the small CI4 ghost. */
    LENS_FLARE_WIDE_GHOST_WIDTH = 32,    /*!< Texels per row of the wide CI4 ghost. */
    LENS_FLARE_WIDE_GHOST_HEIGHT = 20,   /*!< Rows of the wide CI4 ghost. */
    LENS_FLARE_TALL_GHOST_WIDTH = 16,    /*!< Texels per row of the tall CI4 ghost. */
    LENS_FLARE_TALL_GHOST_HEIGHT = 17,   /*!< Rows of the tall CI4 ghost. */
    LENS_FLARE_LARGE_GHOST_WIDTH = 32,   /*!< Texels per row of the large CI4 ghost. */
    LENS_FLARE_LARGE_GHOST_HEIGHT = 25,  /*!< Rows of the large CI4 ghost. */
    LENS_FLARE_PALETTE_COLORS = 16       /*!< RGBA16 entries of the ghost palette. */
};

/** Projection and visibility of a flare source for one racer view. */
typedef struct {
    f32 projected[3];    /*!< Projected X, Y, and depth, written while projected visible. */
    f32 distanceFade;    /*!< One minus the eye distance divided by the flare range. */
    s32 visibility;      /*!< Ghost opacity from 0 to 255, rising or falling by 16 per update. */
    s8 projectedVisible; /*!< Non-zero when the source lies within range and the projected box. */
    s8 occluded;         /*!< Non-zero when the occlusion pass or an animation hides the source. */
    f32 up[3];           /*!< Projected world up, with Y negated, that orients the halo. */
} LensFlareView;

/** Full 0xc0-byte lens flare scene allocation; scene-header storage remains unfinished. */
struct LensFlareSource {
    RenderableSceneObjectCandidate renderable; /*!< Scene callbacks, position, list, and flags. */
    u8 unrecoveredSceneHeaderTail[4]; /*!< Unrecovered word at 0x24; no access identified. */
    LensFlareView views[LENS_FLARE_VIEW_COUNT]; /*!< Records indexed by the racer sound index. */
    u8 color[3];                                /*!< Halo primitive red, green, and blue. */
    u8 kind;                                    /*!< LENS_FLARE_GHOSTS_ONLY through SMALL_HALO. */
    s32 disabled; /*!< Non-zero fades the ghosts out; release sets it and acquisition clears it. */
};

/** Verified prefix of the ghost image atlas; the storage after the palette is unrecovered. */
typedef struct {
    u8 smallGhost[LENS_FLARE_SMALL_GHOST_WIDTH * LENS_FLARE_SMALL_GHOST_HEIGHT /
                  2]; /*!< Small CI4 ghost, drawn second and sixth. */
    u8 wideGhost[LENS_FLARE_WIDE_GHOST_WIDTH * LENS_FLARE_WIDE_GHOST_HEIGHT /
                 2]; /*!< Wide CI4 ghost, drawn first and fifth. */
    u8 tallGhost[LENS_FLARE_TALL_GHOST_WIDTH * LENS_FLARE_TALL_GHOST_HEIGHT /
                 2]; /*!< Tall CI4 ghost, drawn third. */
    u8 largeGhost[LENS_FLARE_LARGE_GHOST_WIDTH * LENS_FLARE_LARGE_GHOST_HEIGHT /
                  2];                       /*!< Large CI4 ghost, drawn fourth. */
    u16 palette[LENS_FLARE_PALETTE_COLORS]; /*!< RGBA16 palette shared by every ghost. */
} LensFlareGhostAtlasPrefix;

/**
 * Absolute value evaluated once by the target compiler.
 * @param value Single-precision operand.
 */
#define LENS_FLARE_ABS(value) __builtin_fabsf(value)
/** Uniform halo scale of LENS_FLARE_SMALL_HALO. */
#define LENS_FLARE_SMALL_HALO_SCALE 0.75f
/** Ghost opacity loss per unit of approximate projected radial distance. */
#define LENS_FLARE_GHOST_FALLOFF 128.0f
/** Flash opacity loss per unit of approximate projected radial distance. */
#define LENS_FLARE_FLASH_FALLOFF 512.0f
/** Scale applied after multiplying the radial envelope by visibility and distance fade. */
#define LENS_FLARE_VISIBILITY_SCALE (1.0f / 256.0f)
/** Axis position of the first ghost, the wide image. */
#define LENS_FLARE_FIRST_GHOST_AXIS (-0.5f)
/** Axis position of the second ghost, the small image. */
#define LENS_FLARE_SECOND_GHOST_AXIS (-0.2f)
/** Axis position of the third ghost, the tall image. */
#define LENS_FLARE_THIRD_GHOST_AXIS 0.3f
/** Axis position of the fourth ghost, the large image. */
#define LENS_FLARE_FOURTH_GHOST_AXIS 0.9f
/** Axis position of the fifth ghost, the wide image. */
#define LENS_FLARE_FIFTH_GHOST_AXIS 1.2f
/** Axis position of the sixth ghost, the small image. */
#define LENS_FLARE_SIXTH_GHOST_AXIS 1.6f
/**
 * Approximate distance from two magnitudes, with full weight on the larger axis.
 * @param x Non-negative horizontal magnitude.
 * @param y Non-negative vertical magnitude.
 */
#define LENS_FLARE_RADIAL_DISTANCE(x, y) ((x) > (y) ? (x) + (y) * 0.5f : (y) + (x) * 0.5f)
/** Combiner of LENS_FLARE_HALO_WITH_GHOSTS, blending primitive to environment by texel. */
#define LENS_FLARE_CC_COLORED_HALO                                                                 \
    ENVIRONMENT, PRIMITIVE, TEXEL0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0
/** Combiner of the other halo kinds, with primitive colour and texel-scaled alpha. */
#define LENS_FLARE_CC_PLAIN_HALO 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0

/**
 * CI4 ghost images and their palette.
 * @ghidraAddress USA: 0x8014f440
 */
extern LensFlareGhostAtlasPrefix g_sLensFlareGhostAtlas;
/**
 * I4 halo images; kind one uses the first image and kinds two and three the image at kind minus
 * one.
 * @ghidraAddress USA: 0x8014f9d8
 */
extern u8 g_abLensFlareHaloTextures[][LENS_FLARE_HALO_BYTES];
/**
 * Four vertices of the halo quad, drawn under the menu orthographic projection.
 * @ghidraAddress USA: 0x8010e028
 */
extern Vtx g_adLensFlareHaloVertices[4];

#endif
