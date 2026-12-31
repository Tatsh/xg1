#include "n64/scene/lensflareghost.h"

#include "n64/graphics/raceviewport.h"
#include "n64/runtime/graphicsmemory.h"

void RenderLensFlareGhostSprite(f32 axisPosition,
                                const u8 *pixels,
                                f32 projectedX,
                                f32 projectedY,
                                s32 opacity,
                                s32 width,
                                s32 height,
                                s32 viewIndex) {
    RaceViewportRectangleCandidate *viewport = &g_adRaceViewportRectangles[viewIndex];
    f32 x = projectedX - projectedX * axisPosition;
    f32 screenX = viewport->projectionOffset[0] + x * viewport->projectionScale[0];
    f32 y = projectedY - projectedY * axisPosition;
    f32 screenY = viewport->projectionOffset[1] - y * viewport->projectionScale[1];
    Gfx *command;
    u32 *origin;
    u32 textureOrigin;
    s16 left;
    f32 upperY, radialDistance;

    if (screenX < viewport->left - LENS_GHOST_CULL_MARGIN ||
        screenX > viewport->left + viewport->width + LENS_GHOST_CULL_MARGIN ||
        screenY < viewport->top - LENS_GHOST_CULL_MARGIN ||
        screenY > viewport->top + viewport->height + LENS_GHOST_CULL_MARGIN) {
        return;
    }
    radialDistance = LENS_GHOST_RADIAL_DISTANCE(LENS_GHOST_ABS(x), LENS_GHOST_ABS(y));
    if (0.0f <= LENS_GHOST_RADIAL_MAXIMUM - radialDistance * LENS_GHOST_RADIAL_FALLOFF) {
        f32 distance;

        projectedX = LENS_GHOST_ABS(x);
        distance = LENS_GHOST_RADIAL_DISTANCE(projectedX, LENS_GHOST_ABS(y));
        opacity = (LENS_GHOST_RADIAL_MAXIMUM - distance * LENS_GHOST_RADIAL_FALLOFF) * opacity *
                  LENS_GHOST_OPACITY_SCALE;
    } else {
        opacity = 0;
    }
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                    0,
                    0,
                    LENS_GHOST_COLOR_MAX,
                    LENS_GHOST_COLOR_MAX,
                    LENS_GHOST_COLOR_MAX,
                    opacity);
    gDPLoadTextureBlock_4b(g_pGraphicsCommandWriteCursor++,
                           pixels,
                           G_IM_FMT_CI,
                           width,
                           height,
                           0,
                           G_TX_CLAMP,
                           G_TX_CLAMP,
                           G_TX_NOMASK,
                           G_TX_NOMASK,
                           G_TX_NOLOD,
                           G_TX_NOLOD);
    command = g_pGraphicsCommandWriteCursor++;
    command->words.w0 =
        ((u32)G_TEXRECT << 24) |
        ((LENS_GHOST_MAX((s16)((screenX + width / 2) * LENS_GHOST_SCREEN_SCALE), 0) &
          LENS_GHOST_COMMAND_COORD_MASK)
         << LENS_GHOST_COMMAND_COORD_BITS) |
        (LENS_GHOST_MAX((s16)((screenY + height / 2) * LENS_GHOST_SCREEN_SCALE), 0) &
         LENS_GHOST_COMMAND_COORD_MASK);
    left = (screenX - width / 2) * LENS_GHOST_SCREEN_SCALE;
    command->words.w1 = (G_TX_RENDERTILE << 24) |
                        ((LENS_GHOST_MAX(left, 0) & LENS_GHOST_COMMAND_COORD_MASK)
                         << LENS_GHOST_COMMAND_COORD_BITS) |
                        (LENS_GHOST_MAX((s16)((screenY - width / 2) * LENS_GHOST_SCREEN_SCALE), 0) &
                         LENS_GHOST_COMMAND_COORD_MASK);
    g_pGraphicsCommandWriteCursor++->words.w0 = (u32)G_RDPHALF_1 << 24;
    origin = &g_pGraphicsCommandWriteCursor[-1].words.w1;
    if (left < 0) {
        textureOrigin = -LENS_GHOST_MIN(left << LENS_GHOST_TEXTURE_SHIFT, 0)
                        << LENS_GHOST_TEXTURE_COORD_BITS;
    } else {
        textureOrigin = 0;
    }
    *origin = textureOrigin;
    upperY = (screenY - width / 2) * LENS_GHOST_SCREEN_SCALE;
    if (upperY < 0.0f) {
        *origin = textureOrigin | (-LENS_GHOST_MIN((s16)upperY << LENS_GHOST_TEXTURE_SHIFT, 0) &
                                   LENS_GHOST_TEXTURE_COORD_MASK);
    }
    gDisplayListWords(g_pGraphicsCommandWriteCursor++,
                      (u32)G_RDPHALF_2 << 24,
                      (LENS_GHOST_TEXTURE_STEP << LENS_GHOST_TEXTURE_COORD_BITS) |
                          LENS_GHOST_TEXTURE_STEP);
}
