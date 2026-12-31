#include "n64/frontend/localizedbanner.h"

#include "n64/frontend/menu.h"
#include "n64/libultra/include/gu.h"
#include "n64/resource/localization.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/text/font.h"
#include "n64/transition/framebuffertiles.h"

enum {
    BANNER_TEXT_X = 0,
    BANNER_TEXT_Y = -4,
    BANNER_TEXT_WIDTH = 1,
    BANNER_TEXT_HEIGHT = 240,
    BANNER_FONT_HEIGHT = 16,
    BANNER_GREEN_SHIFT = 8,
    BANNER_BLUE_SHIFT = 16,
    BANNER_OPACITY_SHIFT = 24
};

void DrawAnimatedLocalizedTextBanner(void) {
    f32 phase;
    f32 fade;
    s32 red;
    s32 green;
    s32 blue;
    s32 opacity;
    MenuGraphicsFrame *frame;
    Mtx *transform;
    u16 *text;

    phase = g_flLocalizedTextBannerPhase;
    frame = g_pMenuGraphicsFrame;
    transform = &frame->matrices[frame->matrixCount++];
    fade = g_flLocalizedTextBannerPeakOpacity -
           __builtin_fabsf(phase * g_flLocalizedTextBannerOpacitySlope -
                           g_flLocalizedTextBannerOpacityOffset);
    if (!(fade >= 0)) {
        fade = 0;
    }
    opacity = fade;
    red = (f32)g_bLocalizedTextBannerFromRed * (g_dLocalizedTextBannerPhaseComplement - phase) +
          (f32)g_bLocalizedTextBannerToRed * phase;
    green = (f32)g_bLocalizedTextBannerFromGreen * (g_dLocalizedTextBannerPhaseComplement - phase) +
            (f32)g_bLocalizedTextBannerToGreen * phase;
    blue = (f32)g_bLocalizedTextBannerFromBlue * (g_dLocalizedTextBannerPhaseComplement - phase) +
           (f32)g_bLocalizedTextBannerToBlue * phase;
    guPosition((u32 *)transform,
               0,
               0,
               0,
               g_flLocalizedTextBannerScale,
               g_flLocalizedTextBannerCenterX,
               g_flLocalizedTextBannerCenterY,
               (phase - g_dLocalizedTextBannerDepthOrigin) * g_dLocalizedTextBannerDepthScale);
    gSPMatrix(
        g_pGraphicsCommandWriteCursor++, transform, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_sMenuPerspectiveViewProjection,
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    BeginFontRendering(&g_pGraphicsCommandWriteCursor);
    SetFontQuadRenderMode(&g_pGraphicsCommandWriteCursor, 0);
    text = ResolveLocalizedMenuText(g_nLocalizedTextBannerTextId);
    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                              g_szLocalizedTextBannerFormat,
                              FONT_ALIGN_CENTER,
                              BANNER_TEXT_X,
                              BANNER_TEXT_Y,
                              BANNER_TEXT_WIDTH,
                              BANNER_TEXT_HEIGHT,
                              BANNER_FONT_HEIGHT,
                              (u32)red | ((u32)green << BANNER_GREEN_SHIFT) |
                                  ((u32)blue << BANNER_BLUE_SHIFT) |
                                  ((u32)opacity << BANNER_OPACITY_SHIFT),
                              opacity,
                              text);
    EndFontRendering(&g_pGraphicsCommandWriteCursor);
}
