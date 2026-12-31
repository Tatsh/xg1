#include "n64/frontend/countdownsprite.h"

#include "n64/hud/raceprogressstrip.h"

#define COUNTDOWN_EARLIEST_TICK (-90.0)
#define COUNTDOWN_ALPHA_STEP 8.5f
#define COUNTDOWN_OPAQUE 255.0f
#define COUNTDOWN_NORMAL_SCALE 1.0f
#define COUNTDOWN_HALF_SIZE 0.5f
#define COUNTDOWN_TEXTURE_STEP 1024.0f
#define COUNTDOWN_TEXTURE_CLIP_SHIFT 7
#define COUNTDOWN_MAX(a, b) ((a) > (b) ? (a) : (b))
#define COUNTDOWN_MIN(a, b) ((a) < (b) ? (a) : (b))
#define COUNTDOWN_CLIPPED_TEXTURE(value, step)                                                     \
    ((s16)(step) < 0 ?                                                                             \
         COUNTDOWN_MAX(((s16)(value) * (s16)(step)) >> COUNTDOWN_TEXTURE_CLIP_SHIFT, 0) :          \
         COUNTDOWN_MIN(((s16)(value) * (s16)(step)) >> COUNTDOWN_TEXTURE_CLIP_SHIFT, 0))

void DrawAnimatedCountdownSprite(s32 textureIndex, s32 tickOffset, s32 x, s32 y) {
    Ci8Texture *texture;
    f32 alpha;
    f32 scale;
    f32 width;
    f32 height;

    if (tickOffset < COUNTDOWN_EARLIEST_TICK) {
        return;
    }
    texture = &g_pRaceHudTextures[textureIndex];
    if (tickOffset >= 0) {
        alpha = COUNTDOWN_OPAQUE - tickOffset * COUNTDOWN_ALPHA_STEP;
        scale = COUNTDOWN_NORMAL_SCALE;
    } else {
        scale = COUNTDOWN_NORMAL_SCALE / -(f32)tickOffset;
        alpha = tickOffset * COUNTDOWN_ALPHA_STEP + COUNTDOWN_OPAQUE;
    }
    if (alpha < 0) {
        alpha = 0;
    }
    width = (texture->width << G_TEXTURE_IMAGE_FRAC) / scale;
    height = (texture->height << G_TEXTURE_IMAGE_FRAC) / scale;
    x <<= G_TEXTURE_IMAGE_FRAC;
    y <<= G_TEXTURE_IMAGE_FRAC;
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++, 0, 0, 255, 255, 255, (u32)alpha);
    gDPLoadTLUT_pal256(g_pGraphicsCommandWriteCursor++, texture->data + texture->paletteOffset);
    gDPLoadTextureBlock(g_pGraphicsCommandWriteCursor++,
                        texture->data + texture->pixelOffset,
                        G_IM_FMT_CI,
                        G_IM_SIZ_8b,
                        texture->width,
                        texture->height,
                        0,
                        G_TX_CLAMP,
                        G_TX_CLAMP,
                        G_TX_NOMASK,
                        G_TX_NOMASK,
                        G_TX_NOLOD,
                        G_TX_NOLOD);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gSPTextureRectangle(g_pGraphicsCommandWriteCursor++,
                        COUNTDOWN_MAX((s16)(x - width * COUNTDOWN_HALF_SIZE), 0),
                        COUNTDOWN_MAX((s16)(y - height * COUNTDOWN_HALF_SIZE), 0),
                        COUNTDOWN_MAX((s16)(x + width * COUNTDOWN_HALF_SIZE), 0),
                        COUNTDOWN_MAX((s16)(y + height * COUNTDOWN_HALF_SIZE), 0),
                        G_TX_RENDERTILE,
                        (s16)(x - width * COUNTDOWN_HALF_SIZE) < 0 ?
                            -COUNTDOWN_CLIPPED_TEXTURE(x - width * COUNTDOWN_HALF_SIZE,
                                                       scale * COUNTDOWN_TEXTURE_STEP) :
                            0,
                        y - height * COUNTDOWN_HALF_SIZE < 0 ?
                            -COUNTDOWN_CLIPPED_TEXTURE(y - height * COUNTDOWN_HALF_SIZE,
                                                       scale * COUNTDOWN_TEXTURE_STEP) :
                            0,
                        (u32)(scale * COUNTDOWN_TEXTURE_STEP),
                        (u32)(scale * COUNTDOWN_TEXTURE_STEP));
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
}
