#ifndef XG1_N64_TEXTUREQUAD_H
#define XG1_N64_TEXTUREQUAD_H

/**
 * @file
 * Drawing of CI8 textures with RGBA16 palettes as screen rectangles and oriented quads.
 */

#include "ultratypes.h"

/** Complete 16-byte descriptor for indexed pixels and their 256-entry palette. */
typedef struct {
    u16 width;         /*!< Texture width in texels. */
    u16 height;        /*!< Texture height in texels. */
    u8 *data;          /*!< Loaded resource base for the relative pixel and palette offsets. */
    u32 pixelOffset;   /*!< Byte offset from data to the CI8 pixel block. */
    u32 paletteOffset; /*!< Byte offset from data to the 256-entry RGBA16 palette. */
} Ci8Texture;

/** One texel per pixel in the RDP rectangle derivative's 5.10 fixed-point units. */
#define CI8_RECTANGLE_TEXEL_STEP (1 << 10)

/** Load a full RGBA16 palette and draw an unscaled CI8 screen rectangle.
 * Emit six palette commands, seven pixel-loading commands, a pipe synchronisation,
 * three rectangle commands, and a final pipe synchronisation. Both texture axes clamp,
 * with no mask or level-of-detail shift. Start texture coordinates are zero and each screen
 * pixel advances one texel. Screen coordinates and dimensions are packed into twelve-bit
 * quarter-pixel fields without clipping. Load-block texel count is capped by the SDK macro.
 * @param texture Readable 16-byte descriptor with loaded CI8 pixels and a 256-entry palette.
 * @param x Left screen coordinate in integer pixels.
 * @param y Top screen coordinate in integer pixels.
 * @pre Graphics cursor has room for eighteen commands (144 bytes), disjoint from the descriptor.
 * Texture data and render material are initialised. Dimensions fit the RDP texture memory and
 * tile limits for useful output; no validation or failure result is provided.
 * @ghidraAddress USA: 0x800b99b0
 */
void DrawPalettedTextureRectangle(Ci8Texture *texture, s32 x, s32 y);

/** Load CI8 pixels and draw an unscaled screen rectangle with the current palette.
 * Emit seven pixel-loading commands, a pipe synchronisation, three rectangle commands,
 * and a final pipe synchronisation. Advance one texel per screen pixel, starting at texture
 * coordinates zero. Both axes clamp without masks or level-of-detail shifts. Screen bounds
 * use twelve-bit quarter-pixel fields without clipping. The SDK load-block macro caps the
 * transfer count; no dimension validation or failure result is provided. Palette offset is
 * not read, no palette commands are emitted, and other render state is preserved.
 * @param texture Readable 16-byte descriptor whose data plus pixel offset addresses CI8 pixels.
 * @param x Left screen coordinate in integer pixels.
 * @param y Top screen coordinate in integer pixels.
 * @pre Graphics cursor has room for twelve commands (96 bytes), disjoint from the descriptor
 * and cursor storage. Palette, lookup mode, and render material are initialised. Dimensions
 * fit texture memory and tile limits for useful output. Coordinate addition and shifts fit
 * signed 32-bit arithmetic; resource offsets stay within the loaded object.
 * @ghidraAddress USA: 0x800ba204
 */
void DrawCi8TextureScreenRectangle(Ci8Texture *texture, s32 x, s32 y);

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
