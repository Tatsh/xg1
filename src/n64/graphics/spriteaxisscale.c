#include "n64/graphics/sprite.h"

void RenderSpriteWithAxisScales(Gfx **displayList,
                                const SpriteFrame *frames,
                                u32 frameIndex,
                                s16 x,
                                s16 y,
                                u32 scaleXFixed16,
                                u32 scaleYFixed16) {
    RenderScaledTiledSpriteFrame(
        displayList, frames, frameIndex, x, y, scaleXFixed16, scaleYFixed16, 0);
}

void RenderSpriteWithUniformScale(
    Gfx **displayList, const SpriteFrame *frames, u32 frameIndex, s16 x, s16 y, u32 scaleFixed16) {
    RenderScaledTiledSpriteFrame(
        displayList, frames, frameIndex, x, y, scaleFixed16, scaleFixed16, 0);
}
