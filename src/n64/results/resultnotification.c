#include "n64/results/resultnotification.h"

void RenderResultNotificationPresentation(void) {
    u16 lines[RESULT_NOTIFICATION_LINE_COUNT][RESULT_NOTIFICATION_LINE_UNITS];
    u16 character[2];
    s32 opacity;
    s32 scale;
    s32 line;
    s32 characterIndex;
    s32 x;
    s32 width;
    u16 first;
    s32 y;
    u16 *text;
    u16 *cursor;
    u16 *lineStart;
    SceneAnimationState *state = GetResourceHandlePointer(g_wResultPresentationStateHandle);

    UpdateAndDrawSceneAnimationSlots(state);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gSPTexture(g_pGraphicsCommandWriteCursor++,
               RESULT_NOTIFICATION_TEXTURE_SCALE,
               RESULT_NOTIFICATION_TEXTURE_SCALE,
               0,
               G_TX_RENDERTILE,
               G_ON);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_1CYCLE);
    gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++, G_FOG | G_LIGHTING);
    BeginFontRendering(&g_pGraphicsCommandWriteCursor);
    opacity =
        RESULT_NOTIFICATION_MAX(RESULT_NOTIFICATION_MIN(RESULT_NOTIFICATION_HEADING_OPACITY(state),
                                                        RESULT_NOTIFICATION_OPACITY_MAX),
                                0);
    if (opacity > 0) {
        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                  g_szResultNotificationHeadingFormat,
                                  RESULT_NOTIFICATION_CENTER_LAYOUT,
                                  RESULT_NOTIFICATION_FONT_HEIGHT,
                                  RESULT_NOTIFICATION_TEXT_WHITE,
                                  opacity,
                                  0,
                                  RESULT_NOTIFICATION_HEADING_Y,
                                  RESULT_NOTIFICATION_SCREEN_WIDTH,
                                  1,
                                  ResolveLocalizedMenuText(RESULT_NOTIFICATION_HEADING_TEXT));
    }
    if (g_nPostRaceUnlockTextId) {
        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                  g_szResultNotificationMessageStyle,
                                  RESULT_NOTIFICATION_LEFT_LAYOUT,
                                  RESULT_NOTIFICATION_FONT_HEIGHT,
                                  RESULT_NOTIFICATION_TEXT_WHITE);
        text = ResolveLocalizedMenuText(g_nPostRaceUnlockTextId);
        for (line = 0; line < RESULT_NOTIFICATION_LINE_COUNT; line++) {
            characterIndex = 0;
            while (*text && *text != '\r' && *text != '\n') {
                lines[line][characterIndex++] = *text++;
            }
            lines[line][characterIndex] = 0;
            while (*text == '\r' || *text == '\n') {
                text++;
            }
        }
        characterIndex = 0;
        scale = 1;
        for (lineStart = lines[0], y = RESULT_NOTIFICATION_LINE_Y;
             y < RESULT_NOTIFICATION_LINE_Y +
                     RESULT_NOTIFICATION_LINE_COUNT * RESULT_NOTIFICATION_LINE_STEP;
             lineStart += RESULT_NOTIFICATION_LINE_UNITS, y += RESULT_NOTIFICATION_LINE_STEP) {
            width = CalculateFontTextWidth(lineStart);
            first = *lineStart;
            x = (RESULT_NOTIFICATION_SCREEN_WIDTH - width) / 2;
            /* The separate entry keeps the character buffer address local to the draw call. */
            if (first) {
                cursor = lineStart;
                goto drawCharacter;
            }
            for (cursor = lineStart; *cursor; cursor++) {
            drawCharacter:
                character[0] = *cursor;
                character[1] = 0;
                if (g_nResultNotificationTextFullyVisible) {
                    opacity = RESULT_NOTIFICATION_OPACITY_MAX;
                } else {
                    opacity = ((s32)state->frame - characterIndex) * RESULT_NOTIFICATION_FADE_STEP -
                              RESULT_NOTIFICATION_REVEAL_DELAY * RESULT_NOTIFICATION_FADE_STEP;
                    if (opacity > RESULT_NOTIFICATION_OPACITY_MAX) {
                        opacity = RESULT_NOTIFICATION_OPACITY_MAX;
                    }
                    opacity = RESULT_NOTIFICATION_MAX(opacity, 0);
                }
                if (opacity > 0) {
                    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                              g_szResultNotificationCharacterFormat,
                                              opacity,
                                              x,
                                              y,
                                              scale,
                                              scale,
                                              character);
                }
                x += CalculateFontTextWidth(character) + g_nFontCharacterSpacing;
                characterIndex++;
            }
        }
    }
    EndFontRendering(&g_pGraphicsCommandWriteCursor);
    g_dwRaceHudRenderFrameCounter++;
}
