#ifndef XG1_GRAPHICSMEMORY_H
#define XG1_GRAPHICSMEMORY_H

#include "gbi.h"

enum { SCENE_MATRIX_BANK_COUNT = 2, SCENE_MATRIX_CAPACITY = 300 };

typedef Mtx SceneMatrixPair[SCENE_MATRIX_BANK_COUNT];

/** @ghidraAddress USA: 0x801689ec */
extern Gfx *g_pGraphicsCommandWriteCursor;

/** @ghidraAddress USA: 0x8016f2c8 */
extern Gfx *g_pAlternateDisplayListCursor;

/** @ghidraAddress USA: 0x80175d58 */
extern SceneMatrixPair *g_pSceneMatrixBufferBase;

/** @ghidraAddress USA: 0x80175c88 */
extern SceneMatrixPair *g_pSceneMatrixBuffer;

/** @ghidraAddress USA: 0x8004eabc */
void AllocateSceneMatrixBuffer(void);

/** @ghidraAddress USA: 0x80177288 */
extern void *g_pDoubleBufferedGraphicsTaskMemory;

/** @ghidraAddress USA: 0x800519a8 */
void AllocateGraphicsFrameContexts(void);

#endif
