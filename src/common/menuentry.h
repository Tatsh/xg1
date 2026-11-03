#ifndef XG1_MENUENTRY_H
#define XG1_MENUENTRY_H

#include "ultratypes.h"

typedef struct {
    u8 unknown[52]; /* +0x00: record stride is recovered; fields remain unrecovered. */
} MenuEntry;

/** @ghidraAddress USA: 0x8006f390 */
void ReleaseMenuEntryCallbacks(MenuEntry *entries, void *context);

#endif
