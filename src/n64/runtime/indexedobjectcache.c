#include "n64/runtime/indexedobjectcache.h"

void ResetIndexedObjectPointerCache(void) {
    s32 index = INDEXED_OBJECT_CACHE_CAPACITY - 1;
    u32 *slot = &g_adIndexedObjectCacheSlots[INDEXED_OBJECT_CACHE_CAPACITY - 1];

    do {
        *slot = 0;
        --index;
        --slot;
    } while (index >= 0);
    g_dwIndexedObjectCacheState = 0;
}
