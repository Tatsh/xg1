#ifndef XG1_N64_LENSFLAREOCCLUSION_H
#define XG1_N64_LENSFLAREOCCLUSION_H

/**
 * @file
 * Depth-buffer occlusion tests of projected lens flare sources.
 */

#include "common/libultra/include/ultratypes.h"

/** Compressed depth fields and expansion-table extent. */
enum {
    LENS_OCCLUSION_EXPONENT_SHIFT = 13,    /*!< Upper three bits select the expansion entry. */
    LENS_OCCLUSION_MANTISSA_MASK = 0x1ffc, /*!< Encoded mantissa without two depth-delta bits. */
    LENS_OCCLUSION_MANTISSA_SHIFT = 2,     /*!< Remove the unused depth-delta bits. */
    LENS_OCCLUSION_EXPONENT_COUNT = 8      /*!< One entry for each three-bit exponent. */
};

/** Expansion parameters for one exponent of a compressed depth-buffer sample. */
typedef struct {
    s32 mantissaShift; /*!< Left shift applied to the eleven-bit mantissa. */
    s32 baseDepth;     /*!< Integer depth added after shifting the mantissa. */
} LensFlareDepthExpansionEntry;

/** Constant eight-entry compressed-depth expansion table; each entry is eight bytes.
 * @ghidraAddress USA: 0x8010e068
 */
extern const LensFlareDepthExpansionEntry
    g_adLensFlareDepthExpansion[LENS_OCCLUSION_EXPONENT_COUNT];

/**
 * Refresh each registered flare's occlusion byte for every active viewport.
 * Clear occlusion before checking projected visibility. Convert projected XY to pixel coordinates
 * with the viewport scales and offsets, truncating towards zero; reject positions outside the
 * rectangle's inclusive left/top and exclusive right/bottom edges. Clamp projected depth above
 * one, map nonpositive depths to zero, and otherwise multiply by float 262143 then double 0.99
 * before narrowing to float. An unordered upper-bound comparison selects one. Expand the sampled
 * packed depth using its exponent and mantissa; set occlusion only when expanded depth is strictly
 * less than the biased flare depth. Other view bytes and inactive slots remain unchanged.
 * Nonpositive source or view counts skip the corresponding traversal without sampling depth.
 * @param depthBuffer Readable 320-by-240 array of packed sixteen-bit depth samples.
 * @pre Registry count is at most thirty-two and active view count is at most four.
 * Registered sources and active viewport rectangles remain valid and disjoint from depth storage.
 * Pixel conversions and rectangle-edge additions fit signed thirty-two bits. Active rectangles
 * lie within the framebuffer. Existing scene-header ranges remain unfinished in source types.
 * @ghidraAddress USA: 0x80100560
 */
void UpdateLensFlareOcclusionFromDepthBuffer(u16 *depthBuffer);

#endif
