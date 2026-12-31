#include "n64/graphics/hudvertex.h"

void SetHudSpriteVertex(HudSpriteVertex *vertex, s32 x, s32 y, s32 s, s32 t, u32 alpha) {
    vertex->x = x;
    vertex->y = y;
    vertex->z = 0;
    vertex->s = s;
    vertex->t = t;
    vertex->alpha = alpha;
}
