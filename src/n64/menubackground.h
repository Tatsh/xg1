#ifndef XG1_MENUBACKGROUND_H
#define XG1_MENUBACKGROUND_H

#include "common/menutriangle.h"

/** Texture, raster, and fixed-point dimensions of the procedural menu background. */
enum {
    PROCEDURAL_MENU_TEXTURE_WIDTH = 64,  /*!< CI8 texture width in texels. */
    PROCEDURAL_MENU_TEXTURE_HEIGHT = 32, /*!< CI8 texture height in texels. */
    PROCEDURAL_MENU_TEXTURE_COUNT = 2,   /*!< Number of graphics-bank texture images. */
    PROCEDURAL_MENU_SCREEN_WIDTH = 320,  /*!< Full background width in screen pixels. */
    PROCEDURAL_MENU_SCREEN_HEIGHT = 240, /*!< Full background height in screen pixels. */
    PROCEDURAL_MENU_MAX_OPACITY = 255,   /*!< Opaque render-mode threshold. */
    PROCEDURAL_MENU_TEXTURE_S_MASK = 6,  /*!< RDP wrap mask for the 64-texel width. */
    PROCEDURAL_MENU_TEXTURE_T_MASK = 5,  /*!< RDP wrap mask for the 32-texel height. */
    PROCEDURAL_MENU_UV_SHIFT = 5,        /*!< Fractional bits in explicit vertex UV coordinates. */
    PROCEDURAL_MENU_TRIANGLE_COUNT = 3,  /*!< Animated triangles contributing to the texture. */
    PROCEDURAL_MENU_PLASMA_WAVE_COUNT = 3, /*!< Row and column wave accumulators. */
    PROCEDURAL_MENU_SCRATCH_WIDTH = 32,    /*!< Scratch image width in pixels. */
    PROCEDURAL_MENU_SCRATCH_HEIGHT = 16    /*!< Scratch image height in pixels. */
};

/** CI8 image with the eight-byte alignment required by RDP image transfers. */
typedef union {
    u8 pixels[PROCEDURAL_MENU_TEXTURE_HEIGHT]
             [PROCEDURAL_MENU_TEXTURE_WIDTH]; /*!< Indexed texels. */
    u64 forceStructureAlignment; /*!< Alignment member, not additional image storage. */
} ProceduralMenuTexture;

/**
 * Full 0x1508-byte background allocation with two aligned procedural images.
 * Scratch pixels form a half-resolution triangle raster mirrored into the current image.
 */
typedef struct {
    u16 paletteHandle;          /*!< Movable handle to the 256-entry RGBA16 palette. */
    u16 overlayTextureHandle;   /*!< Optional overlay image handle, zero when absent. */
    s32 plasmaEnabled;          /*!< Nonzero selects plasma generation and one full-screen quad. */
    u32 plasmaPhaseScale;       /*!< Scale applied to plasma wave phase accumulators. */
    f32 textureCoordinateScale; /*!< Multiplier of the image width and height for UV extents. */
    AnimatedTriangleState triangles[PROCEDURAL_MENU_TRIANGLE_COUNT]; /*!< Triangle animation. */
    u32 columnPhase[PROCEDURAL_MENU_PLASMA_WAVE_COUNT]; /*!< Column wave phase accumulators. */
    u32 rowPhase[PROCEDURAL_MENU_PLASMA_WAVE_COUNT];    /*!< Row wave phase accumulators. */
    ProceduralMenuTexture textures[PROCEDURAL_MENU_TEXTURE_COUNT]; /*!< CI8 images by bank. */
    u8 scratchPixels[PROCEDURAL_MENU_SCRATCH_HEIGHT][PROCEDURAL_MENU_SCRATCH_WIDTH]; /*!< Raster. */
} ProceduralMenuBackground;

/** Half-opacity black vertex colour in low-byte-red menu colour order. */
#define PROCEDURAL_MENU_BLACK_CORNER 0x80000000U

/**
 * Movable handle to the background allocation, zero after release.
 * @ghidraAddress USA: 0x8017abf8
 */
extern u16 g_wProceduralMenuBackgroundHandle;

/**
 * Allocate a procedural background, load optional resources, and initialise its animation.
 * Publish the narrowed allocation handle before resolving its storage. Load palette and overlay
 * independently when their identifiers are nonzero, storing zero handles otherwise. Preserve the
 * plasma selector and texture-scale bits. Multiply phaseScale by 256 in float precision, truncate
 * to an unsigned integer, and store the phase multiplier. Clear each of the two images in reverse
 * byte order. Initialise every triangle centre at speed one and its three vertices at speed 0.5,
 * then clear its colour phase. Clear row and column plasma phases and disable framebuffer clearing.
 * Scratch pixels and natural alignment padding are preserved. Helpers may change the published
 * handle; subsequent construction continues through the initially resolved storage pointer.
 * @param plasmaEnabled Nonzero selects plasma rendering; zero selects animated triangles.
 * @param phaseScale Multiplier converted to the stored fixed-point plasma phase scale.
 * @param textureScale Texture-coordinate multiplier stored unchanged.
 * @param paletteResource Palette resource identifier, or zero to omit loading a palette.
 * @param overlayResource Overlay resource identifier, or zero to omit the overlay.
 * @pre Resource and random-number services are available. Allocation succeeds and resolves to a
 * complete writable background; neither failure is checked. The float phase-scale product is
 * finite and between zero and the largest representable float below 2^32. A previous background
 * has been released. Helpers preserve valid resolved storage throughout construction.
 * @ghidraAddress USA: 0x800f0d74
 */
void InitializeProceduralMenuBackground(
    s32 plasmaEnabled, f32 phaseScale, f32 textureScale, s32 paletteResource, s32 overlayResource);

/**
 * Randomise oscillator phases and rates and clear the current displacement.
 * @param point Writable oscillator storage.
 * @param speed Speed multiplier for subsequent oscillator updates.
 * @ghidraAddress USA: 0x800f0700
 */
void InitializeProceduralPointOscillator(ProceduralPointOscillator *point, f32 speed);

/**
 * Advance the wave and modulation phases and calculate the current displacement.
 * @param point Writable initialised oscillator.
 * @ghidraAddress USA: 0x800f0874
 */
void AdvanceProceduralPointOscillator(ProceduralPointOscillator *point);

/** Advance six plasma phases and the three animated menu triangles.
 * Each phase receives a fresh byte of random increment. Triangle oscillators advance in centre,
 * then vertex order; colour phases wrap after ANIMATED_TRIANGLE_COLOR_PERIOD ticks.
 * @pre The procedural background handle resolves to a complete writable allocation.
 * @ghidraAddress USA: 0x800f0ff0
 */
void AdvanceProceduralMenuPatterns(void);

/**
 * Initialise one centre and three vertex oscillators and clear the colour phase.
 * @param state Writable triangle animation storage.
 * @ghidraAddress USA: 0x800f09fc
 */
void InitializeAnimatedTriangleState(AnimatedTriangleState *state);

/**
 * Advance all four oscillators and wrap the colour phase at its period.
 * @param state Writable initialised triangle animation.
 * @ghidraAddress USA: 0x800f0a64
 */
void UpdateAnimatedTriangleState(AnimatedTriangleState *state);

/**
 * Generate the current bank's procedural image from plasma or animated triangles.
 * Plasma combines three row and three column waves with wrapping phase products and signed
 * division before byte narrowing. Triangle mode copies the other bank, clears scratch,
 * rasterises a full-size triangle and a half-resolution triangle, mirrors nonzero scratch
 * pixels into four quadrants, and rasterises the final full-size triangle. Transparent
 * scratch pixels preserve copied or previously rasterised texels. Oscillator state is unchanged.
 * @pre The background handle resolves to a full writable allocation. Graphics bank is zero
 * or one. Plasma requires 1024 readable signed wave samples. Triangle coordinates and scale
 * permit valid raster scan indices and finite signed conversion. Resource services run.
 * @ghidraAddress USA: 0x800f11a0
 */
void UpdateProceduralMenuTexture(void);

/**
 * Upload the current CI8 image and palette, queue its geometry, and flush the menu batch.
 * Plasma uses one full-screen quad. Triangle mode uses four quadrants with a tinted border
 * and half-opacity black at their common centre. Existing queued geometry is also flushed.
 * UV extents truncate before fixed-point conversion; plasma extents additionally narrow to 16 bits.
 * Opacity values at least 255 select opaque rendering; primitive alpha always uses the low byte.
 * @param red Border red component, normally zero through 255; ignored in plasma mode.
 * @param green Border green component, normally zero through 255; ignored in plasma mode.
 * @param blue Border blue component, normally zero through 255; ignored in plasma mode.
 * @param opacity Primitive alpha and signed render-mode selector, normally zero through 255.
 * @pre The background and palette handles resolve, graphics bank is zero or one, UV arithmetic
 * fits signed 32 bits, and the graphics, menu vertex, and batch buffers have sufficient space.
 * @ghidraAddress USA: 0x800f14f0
 */
void RenderProceduralMenuBackground(s32 red, s32 green, s32 blue, s32 opacity);

/**
 * Draw the optional 64-by-32 RGBA16 overlay across the 320-by-240 menu screen.
 * Resolve the background, then return without graphics operations when its overlay handle is
 * zero. Otherwise disable palette lookup, load physical orthographic and identity matrices,
 * set perspective normalisation, and select translucent rendering. Texture colour is unchanged;
 * texture alpha is multiplied by primitive alpha. Clamp both texture axes without wrap masks.
 * Queue a depth-zero full-screen quad with zero vertex colours, flush the entire existing menu
 * batch, and restore RGBA16 palette lookup. Other graphics settings remain as configured here.
 * @param opacity Primitive alpha; only the low eight bits enter the command, without clamping.
 * @pre The background handle resolves to a complete allocation. Any nonzero overlay handle
 * resolves to at least 4096 readable bytes aligned for RGBA16 texture transfer. Projection and
 * identity matrices, perspective normalisation, resource services, and menu batching are valid.
 * Command, vertex, and quad buffers have sufficient space, including any pending geometry.
 * Input allocations and graphics output storage do not overlap.
 * @ghidraAddress USA: 0x800f1af8
 */
void DrawMenuBackgroundOverlayTexture(s32 opacity);

/**
 * Update and draw the procedural image, then draw its overlay at half the supplied opacity.
 * @param red Border red component.
 * @param green Border green component.
 * @param blue Border blue component.
 * @param opacity Background alpha; signed division by two supplies the overlay alpha.
 * @pre The background allocation resolves and graphics buffers have space for both draws.
 * @ghidraAddress USA: 0x800f1d70
 */
void DrawAnimatedMenuBackground(s32 red, s32 green, s32 blue, s32 opacity);

/**
 * Free the background and any nonzero palette and overlay handles, then clear the main handle.
 * A zero main handle returns without resource operations.
 * @ghidraAddress USA: 0x800f0f74
 */
void ReleaseProceduralMenuBackground(void);

/**
 * Queue and flush four white alpha gradients around the 320-by-240 menu screen.
 * Append pipe synchronisation, physical orthographic and identity matrix loads, perspective
 * normalisation, translucent surface blending, and shade-only combining. Left and right strips
 * are 32 pixels wide; top and bottom strips are 24 pixels high. Each fades from opaque white at
 * the outside edge to transparent white at the inside edge. Depth and texture extents are zero.
 * Queue strips in left, right, top, bottom order, then flush the entire current menu batch.
 * Pending geometry can flush during appends and is included in the final flush. The function
 * does not configure quad textures or restore rendering state, matrices, or perspective scale.
 * Every flush clears all batch-record pixel pointers, including unused records.
 * @pre Orthographic and identity matrices, perspective scale, graphics cursor, vertex storage,
 * and menu batching are initialised and valid. Command and vertex allocations include room for
 * sixteen new vertices, six setup commands, and all commands emitted by pending and new quads.
 * Existing record texture metadata is valid for any flush that consumes it.
 * Helpers preserve valid shared graphics storage; their cursor changes affect subsequent writes.
 * @ghidraAddress USA: 0x800f1de0
 */
void DrawMenuEdgeGradientFrame(void);

#endif
