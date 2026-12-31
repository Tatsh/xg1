#include "n64/pak/pakdialogrender.h"

#include "common/widestring.h"
#include "n64/graphics/sprite.h"
#include "n64/pak/pakdialogframe.h"
#include "n64/pak/pakdispatcher.h"
#include "n64/resource/localization.h"
#include "n64/resource/resource.h"
#include "n64/results/postraceresults.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/text/font.h"

enum {
    PAK_DIALOG_DISCONNECTED_TEXT = 29,
    PAK_DIALOG_PORT_TEXT_UNITS = 8,
    PAK_DIALOG_SECOND_BUTTON = 1,
    PAK_DIALOG_THIRD_BUTTON = 2,
    PAK_DIALOG_SPRITE_LEFT = 360,
    PAK_DIALOG_SPRITE_RIGHT = 920,
    PAK_DIALOG_SPRITE_COMPACT_Y = 520,
    PAK_DIALOG_SPRITE_STANDARD_Y = 640,
    PAK_DIALOG_SPRITE_EXPANDED_Y = 700,
    PAK_DIALOG_SPRITE_SCALE = 0x10000,
    PAK_DIALOG_SPRITE_ALPHA_DIVISOR = 8,
    PAK_DIALOG_MESSAGE_FONT_HEIGHT = 5,
    PAK_DIALOG_MESSAGE_X = 60,
    PAK_DIALOG_MESSAGE_Y = 72,
    PAK_DIALOG_MESSAGE_WIDTH = 200,
    PAK_DIALOG_MESSAGE_HEIGHT = 240,
    PAK_DIALOG_WIDGET_FONT_HEIGHT = 16,
    PAK_DIALOG_DEFAULT_COLOR = 0xc0c0c0,
    PAK_DIALOG_COLOR_MAX = 255
};

#define PAK_DIALOG_SELECTED_COLOR 0xff00ffffU
#define PAK_DIALOG_SPRITE_Y                                                                        \
    ((g_adPakDialogButtonDescriptors[PAK_DIALOG_THIRD_BUTTON].flags & MENU_ENTRY_HIDDEN) ?         \
         ((g_adPakDialogButtonDescriptors[PAK_DIALOG_SECOND_BUTTON].flags & MENU_ENTRY_HIDDEN) ?   \
              PAK_DIALOG_SPRITE_COMPACT_Y :                                                        \
              PAK_DIALOG_SPRITE_STANDARD_Y) :                                                      \
         PAK_DIALOG_SPRITE_EXPANDED_Y)

void RenderControllerPakDialogScreen(void *context) {
    ControllerPakOperation *request =
        &g_adControllerPakOperations[g_nPakOperationRequestStackIndex];
    u16 portNumber[PAK_DIALOG_PORT_TEXT_UNITS];
    u16 *text;

    DrawControllerPakDialogFrame(g_nPakDialogOpacity);
    if (request->argument.textId != PAK_DIALOG_DISCONNECTED_TEXT) {
        BeginSpriteRendering(&g_pGraphicsCommandWriteCursor);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
        gDPSetCombineMode(
            g_pGraphicsCommandWriteCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
        gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                        0,
                        0,
                        PAK_DIALOG_COLOR_MAX,
                        PAK_DIALOG_COLOR_MAX,
                        PAK_DIALOG_COLOR_MAX,
                        g_nPakDialogOpacity / PAK_DIALOG_SPRITE_ALPHA_DIVISOR);
        RenderSpriteWithUniformScale(&g_pGraphicsCommandWriteCursor,
                                     GetResourceHandlePointer(g_wPakDialogBackgroundResourceHandle),
                                     0,
                                     PAK_DIALOG_SPRITE_LEFT,
                                     PAK_DIALOG_SPRITE_Y,
                                     PAK_DIALOG_SPRITE_SCALE);
        RenderSpriteWithUniformScale(&g_pGraphicsCommandWriteCursor,
                                     GetResourceHandlePointer(g_wPakDialogBackgroundResourceHandle),
                                     0,
                                     PAK_DIALOG_SPRITE_RIGHT,
                                     PAK_DIALOG_SPRITE_Y,
                                     PAK_DIALOG_SPRITE_SCALE);
        EndSpriteRendering(&g_pGraphicsCommandWriteCursor);
    }
    FormatWideSignedInteger(portNumber, (s32)((u32)request->port + 1));
    text = SubstituteThreeWideStringArguments(ResolveLocalizedMenuText(request->argument.textId),
                                              portNumber,
                                              request->callback.text,
                                              request->thirdTextArgument);
    BeginFontRendering(&g_pGraphicsCommandWriteCursor);
    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                              g_szPakDialogMessageFormat,
                              FONT_LAYOUT_WRAP | FONT_ALIGN_CENTER,
                              PAK_DIALOG_MESSAGE_FONT_HEIGHT,
                              PAK_DIALOG_DEFAULT_COLOR,
                              g_nPakDialogOpacity,
                              PAK_DIALOG_MESSAGE_X,
                              PAK_DIALOG_MESSAGE_Y,
                              PAK_DIALOG_MESSAGE_WIDTH,
                              PAK_DIALOG_MESSAGE_HEIGHT,
                              text);
    EndFontRendering(&g_pGraphicsCommandWriteCursor);
    g_dwMenuWidgetSecondaryTextColorRgb = PAK_DIALOG_SELECTED_COLOR;
    g_dwMenuWidgetDefaultTextColorRgb = PAK_DIALOG_DEFAULT_COLOR;
    g_nMenuWidgetFontPixelHeight = PAK_DIALOG_WIDGET_FONT_HEIGHT;
    g_nMenuWidgetTextOpacity = g_nPakDialogOpacity;
    RenderMenuEntryLayers(g_adPakDialogButtonDescriptors, context);
}
