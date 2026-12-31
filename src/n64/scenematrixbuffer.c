#include "common/memory.h"
#include "graphicsmemory.h"

void AllocateSceneMatrixBuffer(void) {
    g_pSceneMatrixBufferBase =
        AllocateMainResourceArena(sizeof(SceneMatrixPair) * SCENE_MATRIX_CAPACITY);
    g_pSceneMatrixBuffer = g_pSceneMatrixBufferBase;
}
