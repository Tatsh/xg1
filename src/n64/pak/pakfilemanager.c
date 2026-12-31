#include "n64/pak/pakfilemanager.h"

#include "n64/audio/sound.h"
#include "n64/frontend/menufade.h"
#include "n64/libultra/include/io.h"

void UpdateControllerPakFileManagerScreen(MenuControllerInput *inputs, s32 active) {
    s32 selected;

    if (g_adControllerPakOperationState.requests[g_nPakOperationRequestStackIndex].operation !=
            PAK_OPERATION_FILE_MANAGER ||
        g_nPakFileManagerOpacityStep < 0) {
        active = 0;
    }
    selected = UpdateMenuEntryInput(g_adPakFileManagerFileRowDescriptors, inputs, active);
    if (GetSelectedMenuEntryIndex(g_adPakFileManagerFileRowDescriptors) < 0) {
        SelectMenuEntryByIndex(g_adPakFileManagerFileRowDescriptors, PAK_FILE_MANAGER_EXIT_ENTRY);
    }
    if (active) {
        if (selected < 0) {
            MenuControllerInput *input = &inputs[g_nFrontendActiveControllerPort];

            if (input->pressedButtons & CONT_B) {
                goto exitManager;
            }
            if (input->pressedButtons & CONT_G) {
            exitManager:
                QueueSoundEffectWithControls(SOUND_EFFECT_MENU_ACCEPT,
                                             1.0f,
                                             PAK_FILE_MANAGER_SOUND_VOLUME,
                                             PAK_FILE_MANAGER_SOUND_PAN,
                                             0);
                selected = PAK_FILE_MANAGER_EXIT_ENTRY;
            }
        }
        switch (selected) {
        case PAK_FILE_MANAGER_REFRESH_ENTRY:
            g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex + 1]
                .operation = PAK_OPERATION_LIST;
            g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex + 1]
                .port = g_nPakFileManagerPort;
            g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex + 1]
                .dialogResult = PAK_FILE_MANAGER_NO_RESPONSE;
            g_adControllerPakOperationState.stackIndex++;
            break;
        case PAK_FILE_MANAGER_EXIT_ENTRY:
            g_nPakFileManagerOpacityStep = PAK_FILE_MANAGER_CLOSE_STEP;
            break;
        default:
            if ((u32)selected < PAK_FILE_MANAGER_FILE_COUNT) {
                s32 confirmDeletion = PAK_FILE_MANAGER_CONFIRM_DELETE;

                g_adControllerPakOperationState
                    .requests[g_adControllerPakOperationState.stackIndex + 1]
                    .operation = PAK_OPERATION_DELETE;
                g_adControllerPakOperationState
                    .requests[g_adControllerPakOperationState.stackIndex + 1]
                    .port = g_nPakFileManagerPort;
                g_adControllerPakOperationState
                    .requests[g_adControllerPakOperationState.stackIndex + 1]
                    .argument.fileIndex = selected;
                g_adControllerPakOperationState
                    .requests[g_adControllerPakOperationState.stackIndex + 1]
                    .prompt.confirmDeletion = confirmDeletion;
                g_adControllerPakOperationState
                    .requests[g_adControllerPakOperationState.stackIndex + 1]
                    .dialogResult = PAK_FILE_MANAGER_NO_RESPONSE;
                g_adControllerPakOperationState.stackIndex++;
            }
            break;
        }
    }
    g_nPakFileManagerOpacity =
        (s32)((u32)g_nPakFileManagerOpacity + (u32)g_nPakFileManagerOpacityStep);
    if (g_nPakFileManagerOpacity >= PAK_FILE_MANAGER_FULL_OPACITY) {
        g_nPakFileManagerOpacity = PAK_FILE_MANAGER_FULL_OPACITY;
        g_nPakFileManagerOpacityStep = 0;
    } else if (g_nPakFileManagerOpacity <= 0) {
        g_nPakFileManagerOpacity = 0;
        g_nPakFileManagerOpacityStep = 0;
        if (active) {
            g_adControllerPakOperationState.stackIndex--;
            RequestMenuScreenClose(GetCurrentMenuScreen());
            FocusMenuScreen(g_apfnPakOperationCallbacks);
        }
    }
}
