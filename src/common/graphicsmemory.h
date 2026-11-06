#ifndef XG1_GRAPHICSMEMORY_H
#define XG1_GRAPHICSMEMORY_H

#include "gbi.h"

enum { SCENE_MATRIX_BANK_COUNT = 2, SCENE_MATRIX_CAPACITY = 300 };

typedef Mtx SceneMatrixPair[SCENE_MATRIX_BANK_COUNT];

enum { MENU_MATRIX_CAPACITY = 256, MENU_VERTEX_CAPACITY = 2048 };

typedef struct {
    Mtx matrices[MENU_MATRIX_CAPACITY];
    Vtx vertices[MENU_VERTEX_CAPACITY];
    s32 matrixCount;
    s32 vertexCount;
} MenuGraphicsFrame;

/** @ghidraAddress USA: 0x80095f54 */
extern MenuGraphicsFrame *g_pMenuGraphicsFrame;

/** @ghidraAddress USA: 0x8015c24c */
extern MenuGraphicsFrame *g_pMenuGraphicsFrameBuffer0;

/** @ghidraAddress USA: 0x8015c250 */
extern MenuGraphicsFrame *g_pMenuGraphicsFrameBuffer1;

/** @ghidraAddress USA: 0x801689ec */
extern Gfx *g_pGraphicsCommandWriteCursor;

/** @ghidraAddress USA: 0x8016a138 */
extern Mtx g_sMenuOrthographicProjection;

/** @ghidraAddress USA: 0x801630e8 */
extern Mtx g_sMenuIdentityMatrix;

/** @ghidraAddress USA: 0x8016f2c8 */
extern Gfx *g_pAlternateDisplayListCursor;

/** @ghidraAddress USA: 0x80175d58 */
extern SceneMatrixPair *g_pSceneMatrixBufferBase;

/** @ghidraAddress USA: 0x80175c88 */
extern SceneMatrixPair *g_pSceneMatrixBuffer;

/** @ghidraAddress USA: 0x801755a4 */
extern s32 g_nSceneMatrixCount;

/** @ghidraAddress USA: 0x8004eabc */
void AllocateSceneMatrixBuffer(void);

/** @ghidraAddress USA: 0x80177288 */
extern void *g_pDoubleBufferedGraphicsTaskMemory;

/** @ghidraAddress USA: 0x800519a8 */
void AllocateGraphicsFrameContexts(void);

#endif
