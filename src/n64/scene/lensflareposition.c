#include "n64/scene/lensflare.h"
#include "n64/scene/lensflareload.h"

enum { LENS_FLARE_INVALID_POSITION_INDEX = -1 };

void SetReusableLensFlarePosition(f32 position[3], s32 index) {
    ReusableLensFlarePoolPrefix *pool = g_pReusableLensFlarePool;
    LensFlareSource *source;

    if (index == LENS_FLARE_INVALID_POSITION_INDEX) {
        return;
    }
    if (!pool->active[index]) {
        return;
    }
    if (pool->available[index]) {
        return;
    }
    source = pool->sources[index];
    source->renderable.position[0] = position[0];
    source->renderable.position[1] = position[1];
    source->renderable.position[2] = position[2];
}
