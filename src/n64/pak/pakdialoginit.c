#include "n64/pak/controllerpak.h"
#include "n64/pak/pakdialogrender.h"
#include "n64/pak/pakdispatcher.h"
#include "n64/resource/resource.h"

enum {
    PAK_DIALOG_DISCONNECTED_TEXT = 29,
    PAK_DIALOG_DEFAULT_FIRST_BUTTON_TEXT = 125,
    PAK_DIALOG_ARTWORK_RESOURCE = 29,
    PAK_DIALOG_BUTTON_WIDTH = 320,
    PAK_DIALOG_FADE_IN_STEP = 32,
    PAK_DIALOG_FIRST_BUTTON = 0,
    PAK_DIALOG_SECOND_BUTTON = 1,
    PAK_DIALOG_THIRD_BUTTON = 2
};

/* The flag aliases preserve the ROM's direct halfword accesses to each menu entry. */
extern u16 g_wPakDialogFirstButtonFlags;
extern u16 g_wPakDialogSecondButtonFlags;
extern u16 g_wPakDialogThirdButtonFlags;

void InitializeControllerPakDialogScreen(void *context) {
    ControllerPakOperation *operations = g_adControllerPakOperations;
    ControllerPakOperation *request = &operations[g_nPakOperationRequestStackIndex];
    u32 textId;
    u32 button;
#if defined(__mips__) && !defined(XG1_LIBDRAGON_BUILD)
    register u32 label __asm__("$4");
#else
    u32 label;
#endif

    textId = request->prompt.buttonTextId;
    if (textId == 0) {
        goto firstButtonDefault;
    }
    if (textId != PAK_DIALOG_DISCONNECTED_TEXT) {
        goto firstButtonVisible;
    }
    g_wPakDialogFirstButtonFlags |= MENU_ENTRY_DISABLED | MENU_ENTRY_HIDDEN;
    goto secondButton;
firstButtonDefault:
    textId = PAK_DIALOG_DEFAULT_FIRST_BUTTON_TEXT;
firstButtonVisible:
    g_adPakDialogButtonDescriptors[PAK_DIALOG_FIRST_BUTTON].content.textId = textId;
    g_adPakDialogButtonDescriptors[PAK_DIALOG_FIRST_BUTTON].x = 0;
    g_adPakDialogButtonDescriptors[PAK_DIALOG_FIRST_BUTTON].width = PAK_DIALOG_BUTTON_WIDTH;
    g_wPakDialogFirstButtonFlags &= ~(MENU_ENTRY_DISABLED | MENU_ENTRY_HIDDEN);

secondButton:
    button = request->secondButtonTextId;
    label = button;
    if (button == 0) {
        goto hideSecondButton;
    }
    if (button != PAK_DIALOG_DISCONNECTED_TEXT) {
        goto secondButtonVisible;
    }
hideSecondButton:
    g_wPakDialogSecondButtonFlags |= MENU_ENTRY_DISABLED | MENU_ENTRY_HIDDEN;
    goto thirdButton;
secondButtonVisible:
    g_adPakDialogButtonDescriptors[PAK_DIALOG_SECOND_BUTTON].content.textId = label;
    g_adPakDialogButtonDescriptors[PAK_DIALOG_SECOND_BUTTON].x = 0;
    g_adPakDialogButtonDescriptors[PAK_DIALOG_SECOND_BUTTON].width = PAK_DIALOG_BUTTON_WIDTH;
    g_wPakDialogSecondButtonFlags &= ~(MENU_ENTRY_DISABLED | MENU_ENTRY_HIDDEN);

thirdButton:
    button = request->thirdButtonTextId;
    label = button;
    if (button == 0) {
        goto hideThirdButton;
    }
    if (button != PAK_DIALOG_DISCONNECTED_TEXT) {
        goto thirdButtonVisible;
    }
hideThirdButton:
    g_wPakDialogThirdButtonFlags |= MENU_ENTRY_DISABLED | MENU_ENTRY_HIDDEN;
    goto initializeSelection;
thirdButtonVisible:
    g_adPakDialogButtonDescriptors[PAK_DIALOG_THIRD_BUTTON].content.textId = label;
    g_adPakDialogButtonDescriptors[PAK_DIALOG_THIRD_BUTTON].x = 0;
    g_adPakDialogButtonDescriptors[PAK_DIALOG_THIRD_BUTTON].width = PAK_DIALOG_BUTTON_WIDTH;
    g_wPakDialogThirdButtonFlags &= ~(MENU_ENTRY_DISABLED | MENU_ENTRY_HIDDEN);

initializeSelection:
    InitializeMenuSelectionCallbacks(g_adPakDialogButtonDescriptors, context);
    SelectMenuEntryByIndex(g_adPakDialogButtonDescriptors, PAK_DIALOG_FIRST_BUTTON);
    g_nPakDialogOpacity = 0;
    g_nPakDialogOpacityStep = PAK_DIALOG_FADE_IN_STEP;
    g_nPakDialogElapsedFrames = 0;
    g_wPakDialogBackgroundResourceHandle =
        LoadResourceWithMovableHandle(PAK_DIALOG_ARTWORK_RESOURCE);
}
