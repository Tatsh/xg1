#ifndef XG1_LENSFLARERENDER_DRAFT_H
#define XG1_LENSFLARERENDER_DRAFT_H

#include "lensflare.h"
#include "matrix.h"
#include "raceviewport.h"
#include "viewoverlay.h"

enum {
    LENS_FLARE_VIEW_COUNT = 4,
    LENS_FLARE_GHOSTS_ONLY = 0,
    LENS_FLARE_HALO_WITH_GHOSTS = 1,
    LENS_FLARE_HALO_ONLY = 2,
    LENS_FLARE_SMALL_HALO = 3,
    LENS_FLARE_HALO_WIDTH = 64,
    LENS_FLARE_HALO_HEIGHT = 64,
    LENS_FLARE_HALO_BYTES = 2048,
    LENS_FLARE_CULL_MARGIN = 32,
    LENS_FLARE_TEXTURE_SCALE = 0x4000,
    LENS_FLARE_ALPHA_MAX = 255,
    LENS_FLARE_PRIMITIVE_DEPTH = 0x7ff0,
    LENS_FLARE_FLASH_COLOR_BASE = 239,
    LENS_FLARE_FLASH_COLOR_SHIFT = 4,
    LENS_FLARE_SMALL_GHOST_WIDTH = 16,
    LENS_FLARE_SMALL_GHOST_HEIGHT = 8,
    LENS_FLARE_WIDE_GHOST_WIDTH = 32,
    LENS_FLARE_WIDE_GHOST_HEIGHT = 20,
    LENS_FLARE_TALL_GHOST_WIDTH = 16,
    LENS_FLARE_TALL_GHOST_HEIGHT = 17,
    LENS_FLARE_LARGE_GHOST_WIDTH = 32,
    LENS_FLARE_LARGE_GHOST_HEIGHT = 25,
    LENS_FLARE_PALETTE_COLORS = 16
};

typedef struct {
    f32 projected[3];
    f32 distanceFade;
    s32 visibility;
    s8 projectedVisible;
    s8 occluded;
    f32 up[3];
} LensFlareView;

/* Full allocation extent; scene-header storage remains unfinished. */
struct LensFlareSource {
    RenderableSceneObjectCandidate renderable;
    u8 unrecoveredSceneHeaderTail[4]; /* +0x24 */
    LensFlareView views[LENS_FLARE_VIEW_COUNT];
    u8 color[3];
    u8 kind;
    s32 disabled;
};

typedef struct {
    u8 smallGhost[LENS_FLARE_SMALL_GHOST_WIDTH * LENS_FLARE_SMALL_GHOST_HEIGHT / 2];
    u8 wideGhost[LENS_FLARE_WIDE_GHOST_WIDTH * LENS_FLARE_WIDE_GHOST_HEIGHT / 2];
    u8 tallGhost[LENS_FLARE_TALL_GHOST_WIDTH * LENS_FLARE_TALL_GHOST_HEIGHT / 2];
    u8 largeGhost[LENS_FLARE_LARGE_GHOST_WIDTH * LENS_FLARE_LARGE_GHOST_HEIGHT / 2];
    u16 palette[LENS_FLARE_PALETTE_COLORS];
} LensFlareGhostAtlasPrefix;

#define LENS_FLARE_ABS(value) __builtin_fabsf(value)
#define LENS_FLARE_SMALL_HALO_SCALE 0.75f
#define LENS_FLARE_GHOST_FALLOFF 128.0f
#define LENS_FLARE_FLASH_FALLOFF 512.0f
#define LENS_FLARE_VISIBILITY_SCALE (1.0f / 256.0f)
#define LENS_FLARE_FIRST_GHOST_AXIS (-0.5f)
#define LENS_FLARE_SECOND_GHOST_AXIS (-0.2f)
#define LENS_FLARE_THIRD_GHOST_AXIS 0.3f
#define LENS_FLARE_FOURTH_GHOST_AXIS 0.9f
#define LENS_FLARE_FIFTH_GHOST_AXIS 1.2f
#define LENS_FLARE_SIXTH_GHOST_AXIS 1.6f
#define LENS_FLARE_RADIAL_DISTANCE(view)                                                           \
    (LENS_FLARE_ABS((view)->projected[1]) < LENS_FLARE_ABS((view)->projected[0]) ?                 \
         LENS_FLARE_ABS((view)->projected[0]) + LENS_FLARE_ABS((view)->projected[1]) * 0.5f :      \
         LENS_FLARE_ABS((view)->projected[1]) + LENS_FLARE_ABS((view)->projected[0]) * 0.5f)
#define LENS_FLARE_RADIAL_ALPHA(view, falloff)                                                     \
    ((f32)LENS_FLARE_ALPHA_MAX - LENS_FLARE_RADIAL_DISTANCE(view) * (falloff))
#define LENS_FLARE_CC_COLORED_HALO                                                                 \
    ENVIRONMENT, PRIMITIVE, TEXEL0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0
#define LENS_FLARE_CC_PLAIN_HALO 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0

/** @ghidraAddress USA: 0x8014f440 */
extern LensFlareGhostAtlasPrefix g_sLensFlareGhostAtlas;
/** @ghidraAddress USA: 0x8014f9d8 */
extern u8 g_abLensFlareHaloTextures[][LENS_FLARE_HALO_BYTES];
/** @ghidraAddress USA: 0x8010e028 */
extern Vtx g_adLensFlareHaloVertices[4];

/** @ghidraAddress USA: 0x800ff45c */
void RenderLensFlareGhostSprite(f32 axisPosition,
                                const u8 *pixels,
                                f32 projectedX,
                                f32 projectedY,
                                s32 opacity,
                                s32 width,
                                s32 height,
                                s32 viewIndex);

#endif
