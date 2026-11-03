#include "graphicsmemory.h"

#include "memory.h"

void AllocateGraphicsFrameContexts(void) {
    g_pDoubleBufferedGraphicsTaskMemory = AllocateMainResourceArena(0x3A760);
}
