#include "n64/runtime/graphicsmemory.h"

#include "common/memory.h"

void AllocateGraphicsFrameContexts(void) {
    g_pDoubleBufferedGraphicsTaskMemory = AllocateMainResourceArena(0x3A760);
}
