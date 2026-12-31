#include "n64/frontend/artworkpanel.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define ABS(a) ((a) < 0 ? -(a) : (a))

void RenderAnimatedMenuArtworkPanel(MenuEntry *panel,
                                    s32 width,
                                    s32 height,
                                    s32 overlaySprite,
                                    u32 artworkHandle,
                                    u32 overlayHandle,
                                    s32 drawBackground,
                                    s32 drawMarquee,
                                    s32 scrollPosition) {
    MenuGraphicsFrame *frame;
    Mtx *transform;
    s32 brightness;
    s32 red;
    s32 opacity;
    s32 x;
    s32 y;
    s32 scaledWidth;
    s32 scaledHeight;
    s32 cursor;
    s32 falloff;
    const u16 *text;
    s32 i;
    u16 character[2];

    frame = g_pMenuGraphicsFrame;
    transform = &frame->matrices[frame->matrixCount++];
    guPosition((u32 *)transform,
               0,
               0,
               0,
               panel->content.scale * ARTWORK_FIXED_TO_FLOAT,
               panel->animatedX * ARTWORK_FIXED_TO_FLOAT,
               panel->animatedY * ARTWORK_FIXED_TO_FLOAT,
               0);
    gSPMatrix(
        g_pGraphicsCommandWriteCursor++, transform, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    if (drawBackground && panel->display.opacity > ARTWORK_BACKGROUND_FADE_START) {
        u32 alpha;

        alpha = ((panel->display.opacity - ARTWORK_BACKGROUND_FADE_START) * 2 +
                 panel->transition.highlightOpacity) /
                3;
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_SHADE, G_CC_SHADE);
        QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                                (s16)(-width / 2),
                                (s16)(-height / 2),
                                (s16)width,
                                (s16)height,
                                0,
                                0,
                                0,
                                (alpha << 24) | ARTWORK_GRADIENT_TOP_LEFT,
                                (alpha << 24) | ARTWORK_GRADIENT_TOP_RIGHT,
                                (alpha << 24) | ARTWORK_GRADIENT_BOTTOM_RIGHT,
                                (alpha << 24) | ARTWORK_GRADIENT_BOTTOM_LEFT);
        FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
    }
    if (panel->option.spriteIndex >= 0) {
        s32 shade;

        shade = (u16)(panel->transition.highlightOpacity / 3) + ARTWORK_SPRITE_BASE_BRIGHTNESS;
        BeginSpriteRendering(&g_pGraphicsCommandWriteCursor);
        EnableBatchedSpriteQuadDrawing(&g_pGraphicsCommandWriteCursor, 0);
        gDPSetCombineMode(
            g_pGraphicsCommandWriteCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
        gDPSetPrimColor(
            g_pGraphicsCommandWriteCursor++, 0, 0, shade, shade, shade, panel->display.opacity);
        RenderSpriteWithUniformScale(&g_pGraphicsCommandWriteCursor,
                                     GetResourceHandlePointer(artworkHandle),
                                     panel->option.spriteIndex,
                                     0,
                                     0,
                                     ARTWORK_SCALE_ONE);
        EndSpriteRendering(&g_pGraphicsCommandWriteCursor);
    }
    if (panel->fade.panelTextId && panel->display.opacity >= ARTWORK_MIN_TEXT_OPACITY) {
        brightness = panel->transition.highlightOpacity / 4 + ARTWORK_TEXT_BASE_BRIGHTNESS;
        red = ARTWORK_TEXT_BASE_RED - panel->transition.highlightOpacity * 3 / 4;
        BeginFontRendering(&g_pGraphicsCommandWriteCursor);
        SetFontQuadRenderMode(&g_pGraphicsCommandWriteCursor, 0);
        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                  "/mrzcls",
                                  FONT_ALIGN_CENTER,
                                  0,
                                  ARTWORK_TEXT_Y,
                                  ARTWORK_TEXT_REGION_SIZE,
                                  ARTWORK_TEXT_REGION_SIZE,
                                  ARTWORK_TEXT_HEIGHT,
                                  (brightness | (brightness << 8)) | (red << 16) |
                                      FONT_OPAQUE_ALPHA,
                                  panel->display.opacity,
                                  ResolveLocalizedMenuText(panel->fade.panelTextId));
        EndFontRendering(&g_pGraphicsCommandWriteCursor);
    }
    if (!(panel->flags & MENU_ENTRY_DISABLED)) {
        s32 highlight;

        highlight = panel->transition.highlightOpacity;
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
        gDPSetTexturePersp(g_pGraphicsCommandWriteCursor++, G_TP_NONE);
        x = (s32)(panel->animatedX * ARTWORK_SUBPIXELS * ARTWORK_FIXED_TO_FLOAT);
        y = (s32)(panel->animatedY * ARTWORK_SUBPIXELS * ARTWORK_FIXED_TO_FLOAT);
        scaledWidth =
            (s32)(width * (f32)panel->content.scale * ARTWORK_SUBPIXELS * ARTWORK_FIXED_TO_FLOAT);
        scaledHeight =
            (s32)(height * (f32)panel->content.scale * ARTWORK_SUBPIXELS * ARTWORK_FIXED_TO_FLOAT);
        x -= scaledWidth / 2;
        y -= scaledHeight / 2;
        if (panel->transition.highlightOpacity && !(panel->flags & ARTWORK_ANIMATING)) {
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            0,
                            0,
                            0,
                            panel->display.opacity * panel->transition.highlightOpacity /
                                ARTWORK_SHADOW_OPACITY_DIVISOR);
            gSPTextureRectangle(g_pGraphicsCommandWriteCursor++,
                                x + scaledWidth + ARTWORK_SHADOW_OFFSET,
                                y + ARTWORK_SHADOW_OFFSET,
                                x + scaledWidth + ARTWORK_SHADOW_EXTENT,
                                y + ARTWORK_SHADOW_EXTENT + scaledHeight,
                                0,
                                0,
                                0,
                                0,
                                0);
            gSPTextureRectangle(g_pGraphicsCommandWriteCursor++,
                                x + ARTWORK_SHADOW_OFFSET,
                                y + scaledHeight + ARTWORK_SHADOW_OFFSET,
                                x + ARTWORK_SHADOW_OFFSET + scaledWidth,
                                y + scaledHeight + ARTWORK_SHADOW_EXTENT,
                                0,
                                0,
                                0,
                                0,
                                0);
            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        }
        gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                        0,
                        0,
                        highlight,
                        highlight,
                        highlight * ARTWORK_BORDER_BLUE_NUMERATOR / ARTWORK_BORDER_BLUE_DIVISOR,
                        panel->display.opacity);
        gSPTextureRectangle(g_pGraphicsCommandWriteCursor++,
                            x,
                            y,
                            x + scaledWidth,
                            y + ARTWORK_BORDER_THICKNESS,
                            0,
                            0,
                            0,
                            0,
                            0);
        gSPTextureRectangle(g_pGraphicsCommandWriteCursor++,
                            x,
                            y + scaledHeight,
                            x + scaledWidth,
                            y + scaledHeight + ARTWORK_BORDER_THICKNESS,
                            0,
                            0,
                            0,
                            0,
                            0);
        gSPTextureRectangle(g_pGraphicsCommandWriteCursor++,
                            x,
                            y + ARTWORK_BORDER_THICKNESS,
                            x + ARTWORK_BORDER_THICKNESS,
                            y + scaledHeight,
                            0,
                            0,
                            0,
                            0,
                            0);
        gSPTextureRectangle(g_pGraphicsCommandWriteCursor++,
                            x + scaledWidth,
                            y,
                            x + scaledWidth + ARTWORK_BORDER_THICKNESS,
                            y + (scaledHeight + ARTWORK_BORDER_THICKNESS),
                            0,
                            0,
                            0,
                            0,
                            0);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetTexturePersp(g_pGraphicsCommandWriteCursor++, G_TP_PERSP);
    }
    if (overlaySprite >= 0) {
        BeginSpriteRendering(&g_pGraphicsCommandWriteCursor);
        EnableBatchedSpriteQuadDrawing(&g_pGraphicsCommandWriteCursor, 1);
        gDPSetCombineMode(
            g_pGraphicsCommandWriteCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
        gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                        0,
                        0,
                        ARTWORK_OPACITY_MAX,
                        ARTWORK_OPACITY_MAX,
                        ARTWORK_OPACITY_MAX,
                        panel->display.opacity / 2);
        RenderSpriteWithUniformScale(&g_pGraphicsCommandWriteCursor,
                                     GetResourceHandlePointer(overlayHandle),
                                     overlaySprite,
                                     0,
                                     0,
                                     ARTWORK_SCALE_ONE);
        EndSpriteRendering(&g_pGraphicsCommandWriteCursor);
        if (drawMarquee && panel->transition.highlightOpacity) {
            text = ResolveLocalizedMenuText(ARTWORK_MARQUEE_TEXT);
            BeginFontRendering(&g_pGraphicsCommandWriteCursor);
            x = 0;
            if (panel->content.scale == ARTWORK_SCALE_ONE) {
                x = (s32)((f32)panel->animatedX * ARTWORK_FIXED_TO_FLOAT);
                y = (s32)((f32)panel->animatedY * ARTWORK_FIXED_TO_FLOAT + (f64)ARTWORK_TEXT_Y);
            } else {
                y = ARTWORK_TEXT_Y;
                SetFontQuadRenderMode(&g_pGraphicsCommandWriteCursor, 0);
            }
            RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                      "/mzc",
                                      FONT_ALIGN_LEFT,
                                      ARTWORK_MARQUEE_HEIGHT,
                                      0xffffffffU);
            cursor = width / 2 - scrollPosition % (width + (u16)CalculateFontTextWidth(text));
            for (i = 0; text[i]; i++) {
                character[0] = text[i];
                character[1] = 0;
                falloff = ABS(cursor) * ARTWORK_MARQUEE_FADE_STEP;
                opacity = MIN(ARTWORK_MARQUEE_FADE_CENTER - falloff, ARTWORK_OPACITY_MAX) > 0 ?
                              panel->display.opacity * panel->transition.highlightOpacity *
                                  MIN(ARTWORK_MARQUEE_FADE_CENTER - falloff, ARTWORK_OPACITY_MAX) /
                                  ARTWORK_MARQUEE_ALPHA_DIVISOR :
                              0;
                if (opacity > 0) {
                    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                              "rls",
                                              x + cursor,
                                              y,
                                              ARTWORK_TEXT_REGION_SIZE,
                                              ARTWORK_TEXT_REGION_SIZE,
                                              opacity,
                                              character);
                }
                cursor += (u16)CalculateFontTextWidth(character) + g_nFontCharacterSpacing;
            }
            EndFontRendering(&g_pGraphicsCommandWriteCursor);
        }
    }
}
