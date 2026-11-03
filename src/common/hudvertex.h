#ifndef XG1_HUDVERTEX_H
#define XG1_HUDVERTEX_H

#include "ultratypes.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 unknown06[2]; /* +0x06 */
    s16 s;
    s16 t;
    u8 unknown0C[3]; /* +0x0C */
    u8 alpha;
} HudSpriteVertex;

/** @ghidraAddress USA: 0x800beb1c */
void SetHudSpriteVertex(HudSpriteVertex *vertex, s32 x, s32 y, s32 s, s32 t, u32 alpha);

#endif
