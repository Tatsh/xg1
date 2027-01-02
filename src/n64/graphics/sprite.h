#ifndef XG1_SPRITE_H
#define XG1_SPRITE_H

/**
 * @file
 * Drawing of tiled sprite atlas frames as texture rectangles or batched quads, and the state
 * shared between the sprite routines.
 */

#include "gbi.h"

/** One 24-byte indexed sprite atlas record. */
typedef struct SpriteFrame SpriteFrame;

/** Copy the logical bounds of one sprite frame to four signed outputs.
 * @param frames Readable array of 24-byte sprite frame records.
 * @param frameIndex Valid frame index; this routine does not check bounds.
 * @param left Writable left bound.
 * @param right Writable right bound.
 * @param top Writable top bound.
 * @param bottom Writable bottom bound.
 * @pre The indexed frame and all four output halfwords are valid and nonoverlapping.
 * @ghidraAddress USA: 0x80064c58
 */
void GetSpriteFrameBounds(
    SpriteFrame *frames, s32 frameIndex, s16 *left, s16 *right, s16 *top, s16 *bottom);

/**
 * Append a pipe synchronisation and write a translucent interface render mode at the cursor. The
 * cursor advances past the synchronisation only, and the render-mode command is not counted.
 *
 * @param displayList Writable command cursor.
 * @param antialias Non-zero selects the antialiased translucent surface mode; zero selects the
 *     closest-depth surface mode.
 * @ghidraAddress USA: 0x80064c04
 */
void WriteInterfaceRenderMode(Gfx **displayList, s32 antialias);

/**
 * Seven-command display list that BeginSpriteRendering calls to set up sprite drawing. Its
 * commands are included from the code image and are not yet recovered as C.
 *
 * @ghidraAddress USA: 0x80096600
 */
extern Gfx g_adSpriteDrawingSetupDisplayList[7];

/**
 * Palette last loaded into texture memory by RenderScaledTiledSpriteFrame, or null when the
 * texture lookup table is disabled. An indexed frame with the same palette skips the palette load.
 *
 * @ghidraAddress USA: 0x8015d358
 */
extern u16 *g_pCachedSpritePalette;

/**
 * Non-zero while sprite tiles are queued as batched menu quads instead of texture rectangles.
 *
 * @ghidraAddress USA: 0x8015d35c
 */
extern s32 g_nSpriteQuadBatchEnabled;

/**
 * Depth given to the vertices of batched sprite quads, truncated to 16 bits.
 *
 * @ghidraAddress USA: 0x8015d360
 */
extern s32 g_nSpriteQuadVertexDepth;

/**
 * Packed colour of the top-left vertex of batched sprite quads. Red, green, blue, and alpha occupy
 * the bytes from the least significant to the most significant.
 *
 * @ghidraAddress USA: 0x8016a534
 */
extern u32 g_dwSpriteTopLeftColor;
/**
 * Packed colour of the top-right vertex of batched sprite quads, in the byte order of
 * g_dwSpriteTopLeftColor.
 *
 * @ghidraAddress USA: 0x8016a538
 */
extern u32 g_dwSpriteTopRightColor;
/**
 * Packed colour of the bottom-right vertex of batched sprite quads, in the byte order of
 * g_dwSpriteTopLeftColor.
 *
 * @ghidraAddress USA: 0x8016a53c
 */
extern u32 g_dwSpriteBottomRightColor;
/**
 * Packed colour of the bottom-left vertex of batched sprite quads, in the byte order of
 * g_dwSpriteTopLeftColor.
 *
 * @ghidraAddress USA: 0x8016a540
 */
extern u32 g_dwSpriteBottomLeftColor;

/**
 * Append a call to the sprite setup display list, clear the cached palette, and select
 * texture-rectangle drawing at depth zero.
 *
 * @param displayList Writable command cursor advanced past one command.
 * @ghidraAddress USA: 0x80064ae8
 */
void BeginSpriteRendering(Gfx **displayList);

/** Enable perspective-correct batched sprite quads after a pipeline sync.
 * @param displayList Writable command cursor advanced past two commands.
 * @param depth Depth used by subsequent batched sprite vertices.
 * @pre The command buffer has room for two graphics commands.
 * @ghidraAddress USA: 0x80064bb0
 */
void EnableBatchedSpriteQuadDrawing(Gfx **displayList, s32 depth);

/**
 * Disable perspective correction after a pipe synchronisation and draw later sprite tiles as
 * texture rectangles at depth zero.
 *
 * @param displayList Writable command cursor advanced past two commands.
 * @ghidraAddress USA: 0x80064b64
 */
void UseSpriteTextureRectangleRendering(Gfx **displayList);

/**
 * Draw a sprite frame with separate horizontal and vertical scales through
 * RenderScaledTiledSpriteFrame, with the frame palette.
 *
 * @param displayList Writable command cursor.
 * @param frames The sprite atlas, at the base of its resource.
 * @param frameIndex The frame to draw.
 * @param x The left screen coordinate in quarter pixels.
 * @param y The top screen coordinate in quarter pixels.
 * @param scaleXFixed16 The horizontal scale in 16.16 fixed point.
 * @param scaleYFixed16 The vertical scale in 16.16 fixed point.
 * @ghidraAddress USA: 0x80066038
 */
void RenderSpriteWithAxisScales(Gfx **displayList,
                                const SpriteFrame *frames,
                                u32 frameIndex,
                                s16 x,
                                s16 y,
                                u32 scaleXFixed16,
                                u32 scaleYFixed16);

/**
 * Draw every tile of a sprite frame at a scaled position. Each tile is placed at its scaled
 * offset from the frame origin. Indexed frames load their RGBA16 palette unless it is the cached
 * palette, and direct-colour frames disable the texture lookup table. While batching is enabled,
 * each tile is queued as a menu quad with the four sprite vertex colours and the batch is flushed
 * at the end. Otherwise each tile is loaded with clamped addressing and drawn as a texture
 * rectangle whose coordinates are clipped at zero, with the texture start shifted to match.
 *
 * @param displayList Writable command cursor.
 * @param frames The sprite atlas, at the base of its resource.
 * @param frameIndex The frame to draw.
 * @param x The left screen coordinate in quarter pixels.
 * @param y The top screen coordinate in quarter pixels.
 * @param scaleXFixed16 The horizontal scale in 16.16 fixed point; the texture step is 2 to the
 *     power 26 divided by the scale.
 * @param scaleYFixed16 The vertical scale in 16.16 fixed point; the texture step is 2 to the
 *     power 26 divided by the scale.
 * @param intensityOnly Non-zero loads indexed pixels as intensity texels without a palette.
 * @ghidraAddress USA: 0x80064c94
 */
void RenderScaledTiledSpriteFrame(Gfx **displayList,
                                  const SpriteFrame *frames,
                                  u32 frameIndex,
                                  s16 x,
                                  s16 y,
                                  u32 scaleXFixed16,
                                  u32 scaleYFixed16,
                                  s32 intensityOnly);

/**
 * Draw a sprite frame with one scale on both axes through RenderScaledTiledSpriteFrame, with the
 * frame palette.
 *
 * @param displayList Writable command cursor.
 * @param frames The sprite atlas, at the base of its resource.
 * @param frameIndex The frame to draw.
 * @param x The left screen coordinate in quarter pixels.
 * @param y The top screen coordinate in quarter pixels.
 * @param scaleFixed16 The scale in 16.16 fixed point.
 * @ghidraAddress USA: 0x80066078
 */
void RenderSpriteWithUniformScale(
    Gfx **displayList, const SpriteFrame *frames, u32 frameIndex, s16 x, s16 y, u32 scaleFixed16);

/**
 * Restore perspective-correct texturing after a pipe synchronisation.
 *
 * @param displayList Writable command cursor advanced past two commands.
 * @ghidraAddress USA: 0x80064b28
 */
void EndSpriteRendering(Gfx **displayList);

#endif
