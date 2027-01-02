#ifndef XG1_LENSFLARE_H
#define XG1_LENSFLARE_H

/**
 * @file
 * Reusable lens flare pool access, the lens flare source registry, and per-view flare rendering.
 */

#include "ultratypes.h"

/** Lens flare scene object with per-view projection and visibility. */
typedef struct LensFlareSource LensFlareSource;

/**
 * Acquire the first available reusable lens flare and assign its world position.
 * Stop with failure if an uninitialised source is reached before an available slot.
 * @param position Readable three-component world-space position copied into the source.
 * @return Acquired index from zero through fifteen, or -1 if no slot is available.
 * @pre The reusable flare pool and source pointers are initialised.
 * @ghidraAddress USA: 0x80100820
 */
s32 AcquireReusableLensFlareAtPosition(f32 position[3]);

/** Move an acquired reusable flare to a new world position.
 * The ROM ignores index -1, inactive slots, and slots marked available.
 * @param position Readable three-component world-space position.
 * @param index Acquired reusable-flare index, or -1 for no flare.
 * @pre Other indices are within the reusable pool and its source pointer is valid.
 * @ghidraAddress USA: 0x80100888
 */
void SetReusableLensFlarePosition(f32 position[3], s32 index);

/** Mark an acquired reusable flare available and hide its source.
 * The ROM ignores index -1, inactive slots, and slots already available.
 * @param index Acquired reusable-flare index, or -1 for no flare.
 * @pre Other indices are within the reusable pool and its source pointer is valid.
 * @ghidraAddress USA: 0x801008dc
 */
void ReleaseReusableLensFlare(s32 index);

/** Lens flare source registry limit. */
enum {
    LENS_FLARE_SOURCE_CAPACITY = 32 /*!< Sources the registry accepts. */
};

/**
 * Number of registered lens flare sources.
 * @ghidraAddress USA: 0x8017af70
 */
extern s32 g_nLensFlareSourceCount;

/**
 * Registered lens flare sources in loading order, rendered for every view.
 * @ghidraAddress USA: 0x8017af80
 */
extern LensFlareSource *g_adLensFlareSources[LENS_FLARE_SOURCE_CAPACITY];

/**
 * Empty the lens flare source registry by clearing its count.
 * @ghidraAddress USA: 0x800fefa8
 */
void ResetLensFlareSourceRegistry(void);

/**
 * Append the halo, ghosts, and flash of one flare source for a view to the graphics list.
 * Sources that are not projected visible emit no commands. The first drawn source emits the shared
 * ghost state and sets the initialisation flag. Halo kinds draw a halo quad when its centre
 * lies within the viewport plus a 32-pixel margin. Kinds below LENS_FLARE_HALO_ONLY with a
 * positive visibility draw six ghosts along the projected flare axis, and
 * LENS_FLARE_HALO_WITH_GHOSTS also sets the view overlay flash colour.
 * @param source Readable registered source.
 * @param viewIndex View record and viewport rectangle index.
 * @param initialized Writable flag, zero until the shared ghost state has been emitted.
 * @ghidraAddress USA: 0x800ff98c
 */
void RenderLensFlareSourceForView(LensFlareSource *source, s32 viewIndex, s32 *initialized);

/**
 * Render every registered flare source for a view, then restore two-cycle perspective
 * rendering if a source emitted the shared ghost state.
 * @param viewIndex View record and viewport rectangle index.
 * @ghidraAddress USA: 0x80100488
 */
void RenderLensFlaresForView(s32 viewIndex);

#endif
