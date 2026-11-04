#ifndef XG1_GRAPHICSMEMORY_H
#define XG1_GRAPHICSMEMORY_H

#include "gbi.h"

/** @ghidraAddress USA: 0x801689ec */
extern Gfx *g_pGraphicsCommandWriteCursor;

/** @ghidraAddress USA: 0x80175d58 */
extern u8 *g_pbRenderScratchBase;

/** @ghidraAddress USA: 0x80175c88 */
extern u8 *g_pbRenderScratchCursor;

/** @ghidraAddress USA: 0x8004eabc */
void AllocateSceneMatrixBuffer(void);

/** @ghidraAddress USA: 0x80177288 */
extern void *g_pDoubleBufferedGraphicsTaskMemory;

/** @ghidraAddress USA: 0x800519a8 */
void AllocateGraphicsFrameContexts(void);

#endif
