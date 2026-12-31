#include "common/memory.h"
#include "n64/runtime/graphicsmemory.h"

void AllocateSceneMatrixBuffer(void) {
    g_pSceneMatrixBufferBase =
        AllocateMainResourceArena(sizeof(SceneMatrixPair) * SCENE_MATRIX_CAPACITY);
    g_pSceneMatrixBuffer = g_pSceneMatrixBufferBase;
}
