#include "n64/pakdelete.h"

#include "n64/controllerpak.h"
#include "n64/drafts/pakdispatcher.h"
#include "n64/drafts/pakfilerow.h"
#include "n64/drafts/paklist.h"
#include "n64/libultra/include/pfsdeletefile.h"

enum {
    PAK_DELETE_CONFIRM_TEXT = 16,
    PAK_DELETE_BUTTON_TEXT = 18,
    PAK_DELETE_CANCEL_TEXT = 11,
    PAK_DELETE_ERROR_TEXT = 19,
    PAK_DELETE_RETRY_TEXT = 36
};

void DeleteControllerPakFileWithPrompt(MenuControllerInput *inputs,
                                       s32 port,
                                       s32 fileIndex,
                                       s32 confirm) {
    ControllerPakFileRow *file = &g_adControllerPakDirectoryRuntime.rows[fileIndex];
    u16 nameStorage[PAK_FILE_ROW_NAME_CHARACTERS + 1];
    s32 fileNumber;
    s32 character;

    if (!file->present) {
        g_adControllerPakDirectoryRuntime.operations.stackIndex =
            (s32)((u32)g_adControllerPakDirectoryRuntime.operations.stackIndex - 1);
        return;
    }
    character = 0;
    if (confirm) {
        u16 *name = nameStorage;
        u16 *destination = name;
        const u8 *source = file->state.game_name;

        for (; character < PAK_FILE_ROW_NAME_CHARACTERS; character++, source++) {
            *destination = DecodeControllerPakFontCharacter(*source);
            if (*destination++ == '~') {
                name[0] = 'O';
                name[1] = 'T';
                name[2] = 'H';
                name[3] = 'E';
                name[4] = 'R';
                name[5] = ' ';
                name[6] = 'G';
                name[7] = 'A';
                name[8] = 'M';
                name[9] = 'E';
                name[10] = '.';
                name[11] = 0;
                name[12] = 0;
                name[13] = 0;
                name[14] = 0;
                name[15] = 0;
                name[16] = 0;
            }
        }
        name[character] = 0;
        if (RunNestedControllerPakDialog(PAK_DELETE_CONFIRM_TEXT,
                                         port,
                                         PAK_DELETE_BUTTON_TEXT,
                                         PAK_DELETE_CANCEL_TEXT,
                                         0,
                                         nameStorage,
                                         0) > 0) {
            g_adControllerPakDirectoryRuntime.operations.stackIndex =
                (s32)((u32)g_adControllerPakDirectoryRuntime.operations.stackIndex - 1);
            return;
        }
    }
retry:
    if (osPfsDeleteFile(&g_adControllerPakDirectoryRuntime.ports[port],
                        file->state.company_code,
                        file->state.game_code,
                        file->state.game_name,
                        file->state.ext_name)) {
        if (!RunNestedControllerPakDialog(PAK_DELETE_ERROR_TEXT,
                                          port,
                                          PAK_DELETE_RETRY_TEXT,
                                          PAK_DELETE_CANCEL_TEXT,
                                          0,
                                          0,
                                          0)) {
            goto retry;
        }
    }
    if (!osPfsFindFile(&g_adControllerPakDirectoryRuntime.ports[port],
                       file->state.company_code,
                       file->state.game_code,
                       file->state.game_name,
                       file->state.ext_name,
                       &fileNumber)) {
        if (!RunNestedControllerPakDialog(PAK_DELETE_ERROR_TEXT,
                                          port,
                                          PAK_DELETE_RETRY_TEXT,
                                          PAK_DELETE_CANCEL_TEXT,
                                          0,
                                          0,
                                          0)) {
            goto retry;
        }
    }
    ListControllerPakFiles(inputs, port);
}
