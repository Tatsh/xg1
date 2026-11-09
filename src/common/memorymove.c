#include "common/memory.h"

#ifndef XG1_MEMORY_MOVE_DEFINITION
#define XG1_MEMORY_MOVE_DEFINITION
#endif

XG1_MEMORY_MOVE_DEFINITION void
MoveOverlappingMemory(u8 *destination, const u8 *source, s32 count) {
    if (source >= destination || destination >= source + count) {
        if (!((unsigned long)destination & (sizeof(u32) - 1)) &&
            !((unsigned long)source & (sizeof(u32) - 1))) {
            while ((u32)count >= sizeof(u32)) {
                *(u32 *)destination = *(const u32 *)source;
                source += sizeof(u32);
                destination += sizeof(u32);
                count -= sizeof(u32);
            }
            while (count--) {
                *destination++ = *source++;
            }
        } else {
            while (count--) {
                *destination++ = *source++;
            }
        }
    } else {
        destination += count - 1;
        source += count - 1;
        while (count--) {
            *destination-- = *source--;
        }
    }
}
