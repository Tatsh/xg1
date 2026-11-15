#ifndef XG1_LENSFLARE_H
#define XG1_LENSFLARE_H

#include "ultratypes.h"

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

enum { LENS_FLARE_SOURCE_CAPACITY = 32 };

/** @ghidraAddress USA: 0x8017af70 */
extern s32 g_nLensFlareSourceCount;

/** @ghidraAddress USA: 0x8017af80 */
extern LensFlareSource *g_adLensFlareSources[LENS_FLARE_SOURCE_CAPACITY];

/** @ghidraAddress USA: 0x800fefa8 */
void ResetLensFlareSourceRegistry(void);

/** @ghidraAddress USA: 0x800ff98c */
void RenderLensFlareSourceForView(LensFlareSource *source, s32 viewIndex, s32 *initialized);

/** @ghidraAddress USA: 0x80100488 */
void RenderLensFlaresForView(s32 viewIndex);

#endif
