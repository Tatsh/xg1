#ifndef XG1_MENUQUAD_H
#define XG1_MENUQUAD_H

#include "gbi.h"

/** @ghidraAddress USA: 0x8005c7b0 */
void SetMenuQuadTexture(Gfx **displayList,
                        const void *pixels,
                        s32 bitsPerPixel,
                        s32 intensityOnly,
                        u16 width,
                        u16 height,
                        u16 paletteIndex);

/** @ghidraAddress USA: 0x8005c858 */
void QueueMenuTexturedQuadXY(Gfx **displayList,
                             s32 x,
                             s32 y,
                             s32 width,
                             s32 height,
                             s32 depth,
                             s32 textureWidth,
                             s32 textureHeight,
                             u32 topLeft,
                             u32 topRight,
                             u32 bottomRight,
                             u32 bottomLeft);

/** @ghidraAddress USA: 0x8005d12c */
void FlushMenuQuadBatch(Gfx **displayList);

#endif
