#include "n64/frontend/wavingartwork.h"
#include "n64/graphics/scaledsprite.h"

void SelectWavingPanelTexture(WavingArtworkPanel *panel, void *resource, s32 imageIndex) {
    const SpriteFrame *frame;
    u8 *image;
    u8 *pixels;
    u16 *palette;

    frame = &((const SpriteFrame *)resource)[imageIndex];
    image = (u8 *)resource + frame->tilesOffset;
    pixels = image + sizeof(SpriteTile);
    palette = (u16 *)((u8 *)resource + frame->paletteOffset + SPRITE_PALETTE_HEADER_BYTES);
    panel->texturePixels = pixels;
    panel->texturePalette = palette;
    panel->textureWidth = ((SpriteTile *)image)->width;
    panel->textureHeight = ((SpriteTile *)image)->height;
}
