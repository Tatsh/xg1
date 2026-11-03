#include "graphicsmemory.h"

#include "memory.h"

void AllocateSceneMatrixBuffer(void) {
    g_pbRenderScratchBase = AllocateMainResourceArena(0x9600);
    g_pbRenderScratchCursor = g_pbRenderScratchBase;
}

void AllocateGraphicsFrameContexts(void) {
    g_pDoubleBufferedGraphicsTaskMemory = AllocateMainResourceArena(0x3A760);
}
