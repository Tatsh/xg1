#include "sprite.h"

void RenderSpriteWithUniformScale(
    Gfx **displayList, const SpriteFrame *frames, u32 frameIndex, s16 x, s16 y, u32 scaleFixed16) {
    RenderScaledTiledSpriteFrame(
        displayList, frames, frameIndex, x, y, scaleFixed16, scaleFixed16, 0);
}

void EndSpriteRendering(Gfx **displayList) {
    gDPPipeSync((*displayList)++);
    gDPSetTexturePersp((*displayList)++, G_TP_PERSP);
}
