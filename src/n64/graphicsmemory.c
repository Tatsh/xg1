#include "graphicsmemory.h"

#include "common/memory.h"

void AllocateSceneMatrixBuffer(void) {
    g_pSceneMatrixBufferBase =
        AllocateMainResourceArena(sizeof(SceneMatrixPair) * SCENE_MATRIX_CAPACITY);
    g_pSceneMatrixBuffer = g_pSceneMatrixBufferBase;
}

void AllocateGraphicsFrameContexts(void) {
    g_pDoubleBufferedGraphicsTaskMemory = AllocateMainResourceArena(0x3A760);
}
