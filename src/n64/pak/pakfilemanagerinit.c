#include "n64/pak/pakfilemanagerinit.h"

#include "n64/pak/pakfilemanager.h"
#include "n64/pak/paklist.h"
#include "n64/resource/localization.h"
#include "n64/text/font.h"

enum {
    PAK_FILE_MANAGER_INIT_FONT_HEIGHT = 16,
    PAK_FILE_MANAGER_FADE_IN_STEP = 16,
    PAK_FILE_MANAGER_GERMAN_REFRESH_X = 28,
    PAK_FILE_MANAGER_DEFAULT_REFRESH_X = 32,
    PAK_FILE_MANAGER_GERMAN_BUTTON_GAP = 10,
    PAK_FILE_MANAGER_FRENCH_BUTTON_GAP = 12,
    PAK_FILE_MANAGER_DEFAULT_BUTTON_GAP = 16
};

void InitializeControllerPakFileManagerScreen(void *context) {
    ControllerPakOperation *request =
        &g_adControllerPakDirectoryRuntime.operations
             .requests[g_adControllerPakDirectoryRuntime.operations.stackIndex];
    s32 german = GetMenuLocalizationIdentifier() == MENU_LOCALIZATION_GERMAN;
    s32 french = GetMenuLocalizationIdentifier() == MENU_LOCALIZATION_FRENCH;
    s32 i;
    s32 port;

    for (i = PAK_FILE_ROW_COUNT - 1; i >= 0; i--) {
        g_adControllerPakDirectoryRuntime.rows[i].present = 0;
    }
    SetFontPixelHeight(PAK_FILE_MANAGER_INIT_FONT_HEIGHT);
    g_adPakFileManagerFileRowDescriptors[PAK_FILE_MANAGER_REFRESH_ENTRY].width =
        CalculateFontTextWidth(ResolveLocalizedMenuText(
            g_adPakFileManagerFileRowDescriptors[PAK_FILE_MANAGER_REFRESH_ENTRY].content.textId));
    g_adPakFileManagerFileRowDescriptors[PAK_FILE_MANAGER_EXIT_ENTRY].width =
        CalculateFontTextWidth(ResolveLocalizedMenuText(
            g_adPakFileManagerFileRowDescriptors[PAK_FILE_MANAGER_EXIT_ENTRY].content.textId));
    g_adPakFileManagerFileRowDescriptors[PAK_FILE_MANAGER_REFRESH_ENTRY].x =
        german ? PAK_FILE_MANAGER_GERMAN_REFRESH_X : PAK_FILE_MANAGER_DEFAULT_REFRESH_X;
    g_adPakFileManagerFileRowDescriptors[PAK_FILE_MANAGER_EXIT_ENTRY].x =
        g_adPakFileManagerFileRowDescriptors[PAK_FILE_MANAGER_REFRESH_ENTRY].x +
        g_adPakFileManagerFileRowDescriptors[PAK_FILE_MANAGER_REFRESH_ENTRY].width +
        (german ? PAK_FILE_MANAGER_GERMAN_BUTTON_GAP :
         french ? PAK_FILE_MANAGER_FRENCH_BUTTON_GAP :
                  PAK_FILE_MANAGER_DEFAULT_BUTTON_GAP);
    InitializeMenuSelectionCallbacks(g_adPakFileManagerFileRowDescriptors, context);
    SelectMenuEntryByIndex(g_adPakFileManagerFileRowDescriptors, PAK_FILE_MANAGER_EXIT_ENTRY);
    port = request->port;
    g_adControllerPakDirectoryRuntime.operations
        .requests[g_adControllerPakDirectoryRuntime.operations.stackIndex + 1]
        .operation = PAK_OPERATION_LIST;
    g_adControllerPakDirectoryRuntime.operations
        .requests[g_adControllerPakDirectoryRuntime.operations.stackIndex + 1]
        .port = port;
    g_adControllerPakDirectoryRuntime.operations
        .requests[g_adControllerPakDirectoryRuntime.operations.stackIndex + 1]
        .dialogResult = PAK_FILE_MANAGER_NO_RESPONSE;
    g_nPakFileManagerOpacity = 0;
    g_nPakFileManagerPort = port;
    g_nPakFileManagerOpacityStep = PAK_FILE_MANAGER_FADE_IN_STEP;
    g_adControllerPakDirectoryRuntime.operations.stackIndex++;
}
