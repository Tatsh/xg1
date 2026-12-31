#include "n64/frontend/modecategory.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))

void RenderModeCategoryPanel(MenuEntry *panel, s32 category) {
    ModeCategoryDecoration *decoration;
    MenuGraphicsFrame *frame;
    MenuGraphicsFrame *spriteFrame;
    Mtx *transform;
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    s32 centerX;
    s32 centerY;
    s32 level;
    s32 scaledWidth;
    s32 scaledHeight;
    s32 opacity;
    s32 red;
    s32 brightness;
    s32 textY;
    const u16 *text;
    s32 i;

    frame = g_pMenuGraphicsFrame;
    decoration = g_apModeCategoryDecorations[category];
    transform = &frame->matrices[frame->matrixCount++];
    centerX = (s32)(panel->animatedX * MODE_PANEL_SUBPIXELS * MODE_PANEL_FIXED_TO_FLOAT);
    centerY = (s32)(panel->animatedY * MODE_PANEL_SUBPIXELS * MODE_PANEL_FIXED_TO_FLOAT);
    scaledWidth = (s32)(panel->content.scale * (f32)MODE_PANEL_WIDTH * MODE_PANEL_FIXED_TO_FLOAT);
    scaledHeight = (s32)(panel->content.scale * (f32)MODE_PANEL_HEIGHT * MODE_PANEL_FIXED_TO_FLOAT);
    centerX -= scaledWidth / 2;
    centerY -= scaledHeight / 2;
    x = (centerX + 1) & MODE_PANEL_QUARTER_PIXEL_MASK;
    y = (centerY + 1) & MODE_PANEL_QUARTER_PIXEL_MASK;
    width = (scaledWidth + 1) & MODE_PANEL_QUARTER_PIXEL_MASK;
    height = (scaledHeight + 1) & MODE_PANEL_QUARTER_PIXEL_MASK;
    if (panel->display.opacity > MODE_PANEL_BACKGROUND_FADE_START) {
        level = ((panel->display.opacity - MODE_PANEL_BACKGROUND_FADE_START) * 2 +
                 panel->transition.highlightOpacity) /
                3;
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  &g_sMenuIdentityMatrix,
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_SHADE, G_CC_SHADE);
        QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                                (s16)(x / 4),
                                (s16)(y / 4),
                                (s16)(width / 4),
                                (s16)(height / 4),
                                0,
                                0,
                                0,
                                ((u32)level << 24) | MODE_PANEL_GRADIENT_TOP_LEFT,
                                ((u32)level << 24) | MODE_PANEL_GRADIENT_TOP_RIGHT,
                                ((u32)level << 24) | MODE_PANEL_GRADIENT_BOTTOM_RIGHT,
                                ((u32)level << 24) | MODE_PANEL_GRADIENT_BOTTOM_LEFT);
        FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
    }
    guPosition((u32 *)transform,
               0,
               0,
               0,
               panel->content.scale * MODE_PANEL_FIXED_TO_FLOAT,
               panel->animatedX * MODE_PANEL_FIXED_TO_FLOAT,
               panel->animatedY * MODE_PANEL_FIXED_TO_FLOAT,
               0);
    gSPMatrix(
        g_pGraphicsCommandWriteCursor++, transform, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    level = (u16)(panel->transition.highlightOpacity / 3) + MODE_PANEL_SPRITE_BASE_BRIGHTNESS;
    BeginSpriteRendering(&g_pGraphicsCommandWriteCursor);
    EnableBatchedSpriteQuadDrawing(&g_pGraphicsCommandWriteCursor, 0);
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    for (; decoration->spriteIndex >= 0; decoration++) {
        if (decoration->age >= 0) {
            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            level,
                            level,
                            level,
                            panel->display.opacity * decoration->opacity / MODE_PANEL_FULL_OPACITY);
            if (panel->display.opacity > MODE_PANEL_SPRITE_CLIP_THRESHOLD ||
                g_nExpandedModeCategory != panel->value.index) {
                gDPSetScissor(g_pGraphicsCommandWriteCursor++,
                              G_SC_NON_INTERLACE,
                              x / 4,
                              y / 4,
                              (x + width) / 4,
                              (y + height) / 4);
            }
            spriteFrame = g_pMenuGraphicsFrame;
            transform = &spriteFrame->matrices[spriteFrame->matrixCount++];
            guPosition(
                (u32 *)transform, 0, 0, 0, decoration->scale, decoration->x, decoration->y, 0);
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      transform,
                      G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
            RenderSpriteWithUniformScale(
                &g_pGraphicsCommandWriteCursor,
                GetResourceHandlePointer(g_wRaceModeSelectionItemSpriteHandle),
                decoration->spriteIndex,
                0,
                0,
                MODE_PANEL_SPRITE_SCALE);
            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
            gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
            gDPSetScissor(g_pGraphicsCommandWriteCursor++,
                          G_SC_NON_INTERLACE,
                          0,
                          0,
                          MODE_PANEL_SCREEN_WIDTH,
                          MODE_PANEL_SCREEN_HEIGHT);
        }
    }
    EndSpriteRendering(&g_pGraphicsCommandWriteCursor);
    opacity =
        MIN((panel->display.opacity - MODE_PANEL_TEXT_FADE_START) * 2, MODE_PANEL_FULL_OPACITY);
    opacity = opacity * (MIN((panel->display.opacity - MODE_PANEL_TEXT_FADE_START) * 2,
                             MODE_PANEL_FULL_OPACITY) > 0);
    if ((panel->fade.panelTextId > 0) & (opacity >= MODE_PANEL_MIN_TEXT_OPACITY)) {
        brightness = panel->transition.highlightOpacity / 4 + MODE_PANEL_TEXT_BASE_BRIGHTNESS;
        red = MODE_PANEL_TEXT_BASE_RED - panel->transition.highlightOpacity * 3 / 4;
        text = ResolveLocalizedMenuText(panel->fade.panelTextId);
        textY = MODE_PANEL_TEXT_SINGLE_LINE_Y;
        for (i = 0; text[i]; i++) {
            if (text[i] == '\r' || text[i] == '\n') {
                textY = MODE_PANEL_TEXT_MULTILINE_Y;
                break;
            }
        }
        BeginFontRendering(&g_pGraphicsCommandWriteCursor);
        SetFontQuadRenderMode(&g_pGraphicsCommandWriteCursor, 0);
        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                  "/mrzphcls",
                                  FONT_ALIGN_CENTER,
                                  0,
                                  textY,
                                  MODE_PANEL_TEXT_REGION_WIDTH,
                                  MODE_PANEL_TEXT_REGION_HEIGHT,
                                  MODE_PANEL_TEXT_HEIGHT,
                                  FONT_DEFAULT_CHARACTER_SPACING,
                                  MODE_PANEL_TEXT_LINE_SPACING,
                                  (brightness | (brightness << 8)) | (red << 16) | 0xff000000U,
                                  opacity,
                                  text);
        EndFontRendering(&g_pGraphicsCommandWriteCursor);
    }
    if (!(panel->flags & MENU_ENTRY_DISABLED)) {
        level = panel->transition.highlightOpacity;
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
        gDPSetTexturePersp(g_pGraphicsCommandWriteCursor++, G_TP_NONE);
        if (panel->transition.highlightOpacity && !(panel->flags & MODE_PANEL_ANIMATING)) {
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            0,
                            0,
                            0,
                            panel->display.opacity * panel->transition.highlightOpacity /
                                MODE_PANEL_SHADOW_OPACITY_DIVISOR);
            gSPTextureRectangle(g_pGraphicsCommandWriteCursor++,
                                x + width + MODE_PANEL_SHADOW_OFFSET,
                                y + MODE_PANEL_SHADOW_OFFSET,
                                x + width + MODE_PANEL_SHADOW_EXTENT,
                                y + MODE_PANEL_SHADOW_EXTENT + height,
                                0,
                                0,
                                0,
                                0,
                                0);
            gSPTextureRectangle(g_pGraphicsCommandWriteCursor++,
                                x + MODE_PANEL_SHADOW_OFFSET,
                                y + height + MODE_PANEL_SHADOW_OFFSET,
                                x + MODE_PANEL_SHADOW_OFFSET + width,
                                y + height + MODE_PANEL_SHADOW_EXTENT,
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
                        level,
                        level,
                        level * MODE_PANEL_BORDER_BLUE_NUMERATOR / MODE_PANEL_BORDER_BLUE_DIVISOR,
                        panel->display.opacity);
        gSPTextureRectangle(g_pGraphicsCommandWriteCursor++,
                            x,
                            y,
                            x + width,
                            y + MODE_PANEL_BORDER_THICKNESS,
                            0,
                            0,
                            0,
                            0,
                            0);
        gSPTextureRectangle(g_pGraphicsCommandWriteCursor++,
                            x,
                            y + height,
                            x + width,
                            y + height + MODE_PANEL_BORDER_THICKNESS,
                            0,
                            0,
                            0,
                            0,
                            0);
        gSPTextureRectangle(g_pGraphicsCommandWriteCursor++,
                            x,
                            y + MODE_PANEL_BORDER_THICKNESS,
                            x + MODE_PANEL_BORDER_THICKNESS,
                            y + height,
                            0,
                            0,
                            0,
                            0,
                            0);
        gSPTextureRectangle(g_pGraphicsCommandWriteCursor++,
                            x + width,
                            y,
                            x + width + MODE_PANEL_BORDER_THICKNESS,
                            y + (height + MODE_PANEL_BORDER_THICKNESS),
                            0,
                            0,
                            0,
                            0,
                            0);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetTexturePersp(g_pGraphicsCommandWriteCursor++, G_TP_PERSP);
    }
}
