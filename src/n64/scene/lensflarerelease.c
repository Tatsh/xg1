#include "n64/scene/lensflare.h"
#include "n64/scene/lensflareload.h"

enum { LENS_FLARE_INVALID_RELEASE_INDEX = -1, LENS_FLARE_RELEASED = 1 };

void ReleaseReusableLensFlare(s32 index) {
    ReusableLensFlarePoolPrefix *pool = g_pReusableLensFlarePool;

    if (index == LENS_FLARE_INVALID_RELEASE_INDEX) {
        return;
    }
    if (!pool->active[index]) {
        return;
    }
    if (pool->available[index]) {
        return;
    }
    pool->sources[index]->disabled = LENS_FLARE_RELEASED;
    pool->available[index] = LENS_FLARE_RELEASED;
}
