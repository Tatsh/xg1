#include "n64/drafts/pakdispatcher.h"
#include "n64/drafts/pakfilemanager.h"
#include "n64/drafts/paklist.h"
#include "n64/libultra/include/pfsnumfiles.h"

enum {
    PAK_CAPACITY_DIRECTORY_SLOTS = 16,
    PAK_CAPACITY_DIRECTORY_FULL_TEXT = 30,
    PAK_CAPACITY_BYTES_FULL_TEXT = 32,
    PAK_CAPACITY_CHANGE_PAK_TEXT = 15,
    PAK_CAPACITY_DELETE_NOTES_TEXT = 27,
    PAK_CAPACITY_IGNORE_TEXT = 118,
    PAK_CAPACITY_CHANGE_PAK_RESPONSE = 0,
    PAK_CAPACITY_DELETE_NOTES_RESPONSE = 1,
    PAK_CAPACITY_IGNORE_RESPONSE = 2
};

void EnsureControllerPakSaveCapacity(MenuControllerInput *inputs, s32 port, u32 payloadBytes) {
    s32 freeBytes;
    s32 maximumFiles;
    s32 usedFiles;
    s32 fileNumber;
    s32 existingBytes;
    s32 error;
    s32 response;

retry:
    g_adControllerPakDirectoryRuntime.operations.operationSucceeded = 1;
    if (g_adControllerPakDirectoryRuntime.accessoryTypes[port] != CONTROLLER_PAK_READY) {
        InitializeControllerPakPortWithRecovery(inputs, port, PAK_RECOVERY_REQUIRE_STORAGE);
        if (g_adControllerPakDirectoryRuntime.accessoryTypes[port] != CONTROLLER_PAK_READY) {
            g_adControllerPakDirectoryRuntime.operations.operationSucceeded = 0;
        }
    }
    freeBytes = 0;
    if (g_adControllerPakDirectoryRuntime.operations.operationSucceeded) {
        error = osPfsFreeBlocks(&g_adControllerPakDirectoryRuntime.ports[port], &freeBytes);
        if (HandleControllerPakOperationError(error, port, PAK_LOAD_NO_SIZE_HINT)) {
            goto retry;
        }
        if (g_adControllerPakDirectoryRuntime.operations.operationSucceeded) {
            error = osPfsNumFiles(
                &g_adControllerPakDirectoryRuntime.ports[port], &maximumFiles, &usedFiles);
            if (HandleControllerPakOperationError(error, port, PAK_LOAD_NO_SIZE_HINT)) {
                goto retry;
            }
        }
    }
    existingBytes = 0;
    if (g_adControllerPakDirectoryRuntime.operations.operationSucceeded) {
        OSPfsState state;

        if (!osPfsFindFile(&g_adControllerPakDirectoryRuntime.ports[port],
                           g_wPakSaveCompanyCode,
                           g_dwPakSaveGameCode,
                           g_adPakSaveGameName,
                           g_adPakSaveExtensionName,
                           &fileNumber)) {
            if (!osPfsFileState(
                    &g_adControllerPakDirectoryRuntime.ports[port], fileNumber, &state)) {
                existingBytes = state.file_size;
                usedFiles--;
            }
        }
        if (g_adControllerPakDirectoryRuntime.operations.operationSucceeded &&
            ((s32)((u32)freeBytes + (u32)existingBytes) < (s32)payloadBytes ||
             usedFiles >= PAK_CAPACITY_DIRECTORY_SLOTS)) {
            response = RunNestedControllerPakDialog(usedFiles >= PAK_CAPACITY_DIRECTORY_SLOTS ?
                                                        PAK_CAPACITY_DIRECTORY_FULL_TEXT :
                                                        PAK_CAPACITY_BYTES_FULL_TEXT,
                                                    port,
                                                    PAK_CAPACITY_CHANGE_PAK_TEXT,
                                                    PAK_CAPACITY_DELETE_NOTES_TEXT,
                                                    PAK_CAPACITY_IGNORE_TEXT,
                                                    0,
                                                    0);
            switch (response) {
            case PAK_CAPACITY_CHANGE_PAK_RESPONSE:
                goto retry;
            case PAK_CAPACITY_DELETE_NOTES_RESPONSE:
                RunNestedControllerPakFileManager(port, payloadBytes);
                goto retry;
            case PAK_CAPACITY_IGNORE_RESPONSE:
                g_adControllerPakDirectoryRuntime.accessoryTypes[port] =
                    CONTROLLER_PAK_SAVE_CAPACITY_REJECTED;
                g_adControllerPakDirectoryRuntime.operations.operationSucceeded = 0;
                break;
            }
        }
    }
    g_adControllerPakDirectoryRuntime.operations.stackIndex =
        (s32)((u32)g_adControllerPakDirectoryRuntime.operations.stackIndex - 1);
}
