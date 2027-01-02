#ifndef XG1_N64_INDEXEDOBJECTCACHE_H
#define XG1_N64_INDEXEDOBJECTCACHE_H

/**
 * @file
 * The indexed object cache that the race session clears, and its reset routine.
 */

#include "common/libultra/include/ultratypes.h"

/** Number of four-byte slots cleared by the race-session cache reset. */
enum {
    INDEXED_OBJECT_CACHE_CAPACITY = 255 /*!< Slots in the cache. */
};

/** Cache storage cleared at race-session initialisation.
 * @ghidraAddress USA: 0x8017ed40
 */
extern u32 g_adIndexedObjectCacheSlots[INDEXED_OBJECT_CACHE_CAPACITY];

/** Separate state word cleared after the cache slots. @ghidraAddress USA: 0x80106eec */
extern u32 g_dwIndexedObjectCacheState;

/** Clear the cache slots from last to first and reset its state word.
 * @ghidraAddress USA: 0x8004e1f0
 */
void ResetIndexedObjectPointerCache(void);

#endif
