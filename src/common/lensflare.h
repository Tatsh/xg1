#ifndef XG1_LENSFLARE_H
#define XG1_LENSFLARE_H

#include "ultratypes.h"

typedef struct LensFlareSource LensFlareSource;

/** @ghidraAddress USA: 0x80100888 */
void SetReusableLensFlarePosition(f32 position[3], s32 index);

/** @ghidraAddress USA: 0x801008dc */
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
