#ifndef XG1_GRAPHICSMEMORY_H
#define XG1_GRAPHICSMEMORY_H

/** @ghidraAddress USA: 0x80177288 */
extern void *g_pDoubleBufferedGraphicsTaskMemory;

/** @ghidraAddress USA: 0x800519a8 */
void AllocateGraphicsFrameContexts(void);

#endif
