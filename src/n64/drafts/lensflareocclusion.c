#include "n64/lensflareocclusion.h"

#include "n64/drafts/lensflarerender.h"
#include "n64/racegraphicsbegin.h"
#include "n64/raceviewport.h"
#include "n64/spatialsound.h"

#define LENS_OCCLUSION_MAXIMUM_DEPTH 1.0f
#define LENS_OCCLUSION_FULL_DEPTH 262143.0f
#define LENS_OCCLUSION_DEPTH_BIAS 0.99

/* shortcut: Table-address setup and register allocation differ; revisit expressions to match. */
void UpdateLensFlareOcclusionFromDepthBuffer(u16 *depthBuffer) {
    s32 sourceIndex;
    s32 viewIndex;
    LensFlareView *view;
    RaceViewportRectangleCandidate *rectangle;
    s32 x, y;
    f32 projectedDepth;
    f32 depth;
    u32 packed;
    s32 expanded;

    for (sourceIndex = 0; sourceIndex < g_nLensFlareSourceCount; sourceIndex++) {
        for (viewIndex = 0; viewIndex < g_nActiveRaceViewportCount; viewIndex++) {
            view = &g_adLensFlareSources[sourceIndex]->views[viewIndex];
            g_adLensFlareSources[sourceIndex]->views[viewIndex].occluded = 0;
            if (!view->projectedVisible) {
                continue;
            }
            rectangle = &g_adRaceViewportRectangles[viewIndex];
            x = rectangle->projectionOffset[0] + view->projected[0] * rectangle->projectionScale[0];
            y = rectangle->projectionOffset[1] - view->projected[1] * rectangle->projectionScale[1];
            if (x < rectangle->left || x >= rectangle->left + rectangle->width ||
                y < rectangle->top || y >= rectangle->top + rectangle->height) {
                continue;
            }
            projectedDepth = g_adLensFlareSources[sourceIndex]->views[viewIndex].projected[2];
            if (!(projectedDepth <= LENS_OCCLUSION_MAXIMUM_DEPTH)) {
                projectedDepth = LENS_OCCLUSION_MAXIMUM_DEPTH;
            }
            if (projectedDepth <= 0.0f) {
                depth = 0.0f;
            } else {
                projectedDepth = g_adLensFlareSources[sourceIndex]->views[viewIndex].projected[2];
                if (!(projectedDepth <= LENS_OCCLUSION_MAXIMUM_DEPTH)) {
                    projectedDepth = LENS_OCCLUSION_MAXIMUM_DEPTH;
                }
                depth = projectedDepth * LENS_OCCLUSION_FULL_DEPTH * LENS_OCCLUSION_DEPTH_BIAS;
            }
            packed = depthBuffer[y * RACE_GRAPHICS_SCREEN_WIDTH + x];
            expanded =
                ((s32)(packed & LENS_OCCLUSION_MANTISSA_MASK) >> LENS_OCCLUSION_MANTISSA_SHIFT)
                << g_adLensFlareDepthExpansion[packed >> LENS_OCCLUSION_EXPONENT_SHIFT]
                       .mantissaShift;
            expanded +=
                g_adLensFlareDepthExpansion[packed >> LENS_OCCLUSION_EXPONENT_SHIFT].baseDepth;
            if ((f32)expanded < depth) {
                g_adLensFlareSources[sourceIndex]->views[viewIndex].occluded = 1;
            }
        }
    }
}
