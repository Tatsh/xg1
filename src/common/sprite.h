#ifndef XG1_SPRITE_H
#define XG1_SPRITE_H

#include "gbi.h"

typedef struct SpriteFrame SpriteFrame;

/** @ghidraAddress USA: 0x80064c94 */
void RenderScaledTiledSpriteFrame(Gfx **displayList,
                                  const SpriteFrame *frames,
                                  u32 frameIndex,
                                  s16 x,
                                  s16 y,
                                  u32 scaleXFixed16,
                                  u32 scaleYFixed16,
                                  s32 intensityOnly);

/** @ghidraAddress USA: 0x80066078 */
void RenderSpriteWithUniformScale(
    Gfx **displayList, const SpriteFrame *frames, u32 frameIndex, s16 x, s16 y, u32 scaleFixed16);

/** @ghidraAddress USA: 0x80064b28 */
void EndSpriteRendering(Gfx **displayList);

#endif
