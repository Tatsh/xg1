#ifndef XG1_SPRITE_H
#define XG1_SPRITE_H

#include "gbi.h"

typedef struct SpriteFrame SpriteFrame;

/** @ghidraAddress USA: 0x80064c04 */
void WriteInterfaceRenderMode(Gfx **displayList, s32 antialias);

/** @ghidraAddress USA: 0x80096600 */
extern Gfx g_adSpriteDrawingSetupDisplayList[7];

/** @ghidraAddress USA: 0x8015d358 */
extern u16 *g_pCachedSpritePalette;

/** @ghidraAddress USA: 0x8015d35c */
extern s32 g_nSpriteQuadBatchEnabled;

/** @ghidraAddress USA: 0x8015d360 */
extern s32 g_nSpriteQuadVertexDepth;

/** @ghidraAddress USA: 0x8016a534 */
extern u32 g_dwSpriteTopLeftColor;
/** @ghidraAddress USA: 0x8016a538 */
extern u32 g_dwSpriteTopRightColor;
/** @ghidraAddress USA: 0x8016a53c */
extern u32 g_dwSpriteBottomRightColor;
/** @ghidraAddress USA: 0x8016a540 */
extern u32 g_dwSpriteBottomLeftColor;

/** @ghidraAddress USA: 0x80064ae8 */
void BeginSpriteRendering(Gfx **displayList);

/** Enable perspective-correct batched sprite quads after a pipeline sync.
 * @param displayList Writable command cursor advanced past two commands.
 * @param depth Depth used by subsequent batched sprite vertices.
 * @pre The command buffer has room for two graphics commands.
 * @ghidraAddress USA: 0x80064bb0
 */
void EnableBatchedSpriteQuadDrawing(Gfx **displayList, s32 depth);

/** @ghidraAddress USA: 0x80064b64 */
void UseSpriteTextureRectangleRendering(Gfx **displayList);

/** @ghidraAddress USA: 0x80066038 */
void RenderSpriteWithAxisScales(Gfx **displayList,
                                const SpriteFrame *frames,
                                u32 frameIndex,
                                s16 x,
                                s16 y,
                                u32 scaleXFixed16,
                                u32 scaleYFixed16);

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
