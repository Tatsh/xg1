#ifndef XG1_N64_TEXTUREQUAD_H
#define XG1_N64_TEXTUREQUAD_H

#include "ultratypes.h"

/** Complete 16-byte descriptor for indexed pixels and their 256-entry palette. */
typedef struct {
    u16 width;         /*!< Texture width in texels. */
    u16 height;        /*!< Texture height in texels. */
    u8 *data;          /*!< Loaded resource base for the relative pixel and palette offsets. */
    u32 pixelOffset;   /*!< Byte offset from data to the CI8 pixel block. */
    u32 paletteOffset; /*!< Byte offset from data to the 256-entry RGBA16 palette. */
} Ci8Texture;

/** Load a 256-entry palette and draw an oriented indexed texture quad.
 * @param texture Readable texture descriptor with valid pixel and palette data.
 * @param x Screen-space translation X in pixels.
 * @param y Screen-space translation Y in pixels.
 * @param angle Z rotation in degrees, used when either target coordinate is negative.
 * @param offsetX Local horizontal vertex offset in pixels.
 * @param offsetY Local vertical vertex offset in pixels.
 * @param targetX Nonnegative reference X for directional orientation, or a negative sentinel.
 * @param targetY Nonnegative reference Y for directional orientation, or a negative sentinel.
 * @pre Palette and pixel data are loaded and readable. Graphics storage meets the requirements
 * of DrawCi8TextureOrientedQuad, plus six commands for palette loading.
 * @ghidraAddress USA: 0x800b9c80
 */
void DrawPalettedTextureOrientedQuad(Ci8Texture *texture,
                                     s32 x,
                                     s32 y,
                                     f32 angle,
                                     s32 offsetX,
                                     s32 offsetY,
                                     s32 targetX,
                                     s32 targetY);

/** Load CI8 pixels and draw four vertices with local rotation and screen translation.
 * Negative target X or Y selects Z rotation by angle. Otherwise the orientation helper receives
 * direction (0,0,-1) and up (x-targetX,y-targetY,0). Width and height halves truncate towards zero;
 * odd dimensions produce a geometric extent one pixel smaller than the corresponding dimension.
 * Texture coordinates use dimension times 128, narrowed to signed 16 bits. Vertex flags and
 * colours are untouched. The shared alternate cursor advances by 128 bytes, although only the
 * first four vertices are initialised. The renderer uses one scene matrix in the current bank.
 * @param texture Readable texture descriptor; no palette is loaded by this routine.
 * @param x Screen-space translation X in pixels.
 * @param y Screen-space translation Y in pixels.
 * @param angle Z rotation in degrees, used only with a negative target coordinate.
 * @param offsetX Local horizontal vertex offset in pixels.
 * @param offsetY Local vertical vertex offset in pixels.
 * @param targetX Reference X for directional orientation, or a negative sentinel for rotation.
 * @param targetY Reference Y for directional orientation, or a negative sentinel for rotation.
 * @pre Pixel data and graphics state are initialised, including the palette and render material.
 * The command buffer has room for fourteen commands, the alternate cursor has 128 writable
 * bytes, and the scene matrix bank has one available slot. Arithmetic fits signed 32 bits.
 * @ghidraAddress USA: 0x800b9d5c
 */
void DrawCi8TextureOrientedQuad(Ci8Texture *texture,
                                s32 x,
                                s32 y,
                                f32 angle,
                                s32 offsetX,
                                s32 offsetY,
                                s32 targetX,
                                s32 targetY);

#endif
