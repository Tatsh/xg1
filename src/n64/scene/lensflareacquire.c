#include "n64/scene/lensflare.h"
#include "n64/scene/lensflareload.h"

enum { LENS_FLARE_NO_AVAILABLE_SLOT = -1 };

s32 AcquireReusableLensFlareAtPosition(f32 position[3]) {
    ReusableLensFlarePoolPrefix *pool = g_pReusableLensFlarePool;
    LensFlareSource *source;
    s32 index;

    for (index = 0; index < LENS_FLARE_REUSABLE_CAPACITY; index++) {
        if (!pool->active[index]) {
            return LENS_FLARE_NO_AVAILABLE_SLOT;
        }
        if (pool->available[index]) {
            source = pool->sources[index];
            source->disabled = 0;
            source->renderable.position[0] = position[0];
            source->renderable.position[1] = position[1];
            source->renderable.position[2] = position[2];
            pool->available[index] = 0;
            return index;
        }
    }
    return LENS_FLARE_NO_AVAILABLE_SLOT;
}
