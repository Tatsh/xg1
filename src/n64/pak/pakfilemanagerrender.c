#include "n64/pak/pakfilemanagerrender.h"

#include "common/widestring.h"
#include "n64/resource/localization.h"
#include "n64/results/postraceresults.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/text/font.h"

void RenderControllerPakFileManagerScreen(void *context) {
    s32 requiredBytes = 0;
    s32 reclaimableBytes = 0;
    s32 foreignFiles = 0;
    s32 index;
    u16 portNumber[PAK_FILE_PANEL_PORT_TEXT_UNITS];
    u16 *title;
    u16 *text;
    u32 color;

    for (index = g_adControllerPakOperationState.stackIndex; index >= 0; index--) {
        if (g_adControllerPakOperationState.requests[index].operation ==
            PAK_OPERATION_FILE_MANAGER) {
            requiredBytes =
                (s32)g_adControllerPakOperationState.requests[index].argument.payloadBytes;
            break;
        }
    }
    if (requiredBytes > 0) {
        for (index = 0; index < PAK_FILE_ROW_COUNT; index++) {
            if (g_adControllerPakDirectoryRuntime.rows[index].present) {
                if (g_adControllerPakDirectoryRuntime.rows[index].matchesSave) {
                    reclaimableBytes =
                        (s32)((u32)reclaimableBytes +
                              g_adControllerPakDirectoryRuntime.rows[index].state.file_size);
                } else {
                    foreignFiles++;
                }
            }
        }
    }
    DrawControllerPakFileManagerBackdrop(g_nPakFileManagerOpacity);
    FormatWideSignedInteger(portNumber, g_nPakFileManagerPort + 1);
    title = SubstituteOneWideStringArgument(ResolveLocalizedMenuText(PAK_FILE_PANEL_TITLE_TEXT),
                                            portNumber);
    BeginFontRendering(&g_pGraphicsCommandWriteCursor);
    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                              g_szPakFilePanelTitleFormat,
                              0,
                              PAK_FILE_PANEL_TITLE_Y,
                              PAK_FILE_PANEL_WIDTH,
                              PAK_FILE_PANEL_REGION_EXTENT,
                              FONT_ALIGN_CENTER,
                              PAK_FILE_PANEL_FONT_HEIGHT,
                              PAK_FILE_PANEL_DEFAULT_COLOR,
                              g_nPakFileManagerOpacity,
                              title);
    EndFontRendering(&g_pGraphicsCommandWriteCursor);
    g_dwMenuWidgetDefaultTextColorRgb = PAK_FILE_PANEL_DEFAULT_COLOR;
    g_dwMenuWidgetSecondaryTextColorRgb = PAK_FILE_PANEL_SELECTED_COLOR;
    g_nMenuWidgetFontPixelHeight = PAK_FILE_PANEL_FONT_HEIGHT;
    g_nMenuWidgetTextOpacity = g_nPakFileManagerOpacity;
    RenderMenuEntryLayers(g_adPakFileManagerFileRowDescriptors, context);
    BeginFontRendering(&g_pGraphicsCommandWriteCursor);
    color = PAK_FILE_PANEL_DEFAULT_COLOR;
    if ((s32)((u32)g_adControllerPakDirectoryRuntime.freeBytes + (u32)reclaimableBytes) <
            requiredBytes ||
        foreignFiles >= PAK_FILE_ROW_COUNT) {
        color = PAK_FILE_PANEL_WARNING_COLOR;
    }
    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                              g_szPakFileRowStyle,
                              PAK_FILE_PANEL_STATUS_FONT_HEIGHT,
                              color,
                              g_nPakFileManagerOpacity);
    text = ResolveLocalizedMenuText(PAK_FILE_PANEL_FREE_TEXT);
    RenderFormattedStyledText(
        &g_pGraphicsCommandWriteCursor,
        g_szPakFilePanelFreeFormat,
        FONT_ALIGN_RIGHT,
        PAK_FILE_PANEL_STATUS_X,
        PAK_FILE_PANEL_FREE_Y,
        PAK_FILE_PANEL_REGION_EXTENT,
        PAK_FILE_PANEL_REGION_EXTENT,
        text,
        g_szPakFilePanelSeparator,
        (s32)((u32)g_adControllerPakDirectoryRuntime.freeBytes + (u32)reclaimableBytes) /
            PAK_FILE_PANEL_PAGE_BYTES);
    if (requiredBytes > 0) {
        text = ResolveLocalizedMenuText(PAK_FILE_PANEL_REQUIRED_TEXT);
        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                  g_szPakFilePanelRequiredFormat,
                                  PAK_FILE_PANEL_STATUS_X,
                                  PAK_FILE_PANEL_REQUIRED_Y,
                                  PAK_FILE_PANEL_REGION_EXTENT,
                                  PAK_FILE_PANEL_REGION_EXTENT,
                                  text,
                                  g_szPakFilePanelSeparator,
                                  requiredBytes / PAK_FILE_PANEL_PAGE_BYTES);
    }
    EndFontRendering(&g_pGraphicsCommandWriteCursor);
}
