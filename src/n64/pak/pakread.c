#include "n64/pak/pakread.h"

#include "common/checksum.h"
#include "common/memfill.h"
#include "n64/pak/paklist.h"
#include "n64/pak/pakwrite.h"
#include "n64/resource/resource.h"

void LoadChecksummedControllerPakSave(MenuControllerInput *inputs,
                                      s32 port,
                                      ControllerPakLoadPayload load) {
    s32 fileNumber;
    OSPfsState state;
    OSPfs *pfs;
    s32 error;
    s32 fileBytes;
    u16 handle;
    u8 *data;
    const u8 *cursor;
    u32 *checksumWord;
    u32 checksum;
    s32 shift;
    s32 maskState;
    u32 mask;
    u8 byte;
    u32 remaining;

retry:
    g_adControllerPakDirectoryRuntime.operations.operationSucceeded = 1;
    fileNumber = PAK_LOAD_NO_FILE;
    if (g_anControllerAccessoryTypes[port] != CONTROLLER_PAK_READY) {
        InitializeControllerPakPortWithRecovery(inputs, port, PAK_RECOVERY_REQUIRE_STORAGE);
        if (g_anControllerAccessoryTypes[port] != CONTROLLER_PAK_READY) {
            g_adControllerPakDirectoryRuntime.operations.operationSucceeded = 0;
        }
    }
    if (!g_adControllerPakIoState.operationSucceeded) {
        goto finished;
    }
    error = osPfsFindFile(&g_adControllerPakIoState.ports[port],
                          g_wPakSaveCompanyCode,
                          g_dwPakSaveGameCode,
                          g_adPakSaveGameName,
                          g_adPakSaveExtensionName,
                          &fileNumber);
    if (error) {
        if (error == PFS_ERR_INVALID) {
            fileNumber = PAK_LOAD_NO_FILE;
        } else {
            if (HandleControllerPakOperationError(error, port, PAK_LOAD_NO_SIZE_HINT)) {
                goto retry;
            }
            g_adControllerPakIoState.operationSucceeded = 0;
        }
    }
    if (!g_adControllerPakIoState.operationSucceeded || fileNumber < 0) {
        goto finished;
    }
    pfs = &g_adControllerPakIoState.ports[port];
    error = osPfsFileState(pfs, fileNumber, &state);
    if (HandleControllerPakOperationError(error, port, PAK_LOAD_NO_SIZE_HINT)) {
        goto retry;
    }
    if (!g_adControllerPakIoState.operationSucceeded) {
        goto finished;
    }
    fileBytes = state.file_size;
    if (fileBytes <= 0) {
        if (RunNestedControllerPakDialog(
                PAK_LOAD_CORRUPT_TEXT, port, PAK_LOAD_RETRY_TEXT, PAK_LOAD_IGNORE_TEXT, 0, 0, 0) ==
            PAK_LOAD_RETRY_RESPONSE) {
            goto retry;
        }
        g_adControllerPakIoState.operationSucceeded = 0;
        goto finished;
    }
    handle = AllocateMovableResourceHandle(fileBytes);
    FillMemoryWithByte_8005DC08(GetResourceHandlePointer(handle), 0, fileBytes);
    data = GetResourceHandlePointer(handle);
    checksumWord = (u32 *)(data + fileBytes - PAK_SAVE_CHECKSUM_BYTES);
    error = osPfsReadWriteFile(pfs, fileNumber, PFS_READ, 0, fileBytes, data);
    if (HandleControllerPakOperationError(error, port, PAK_LOAD_NO_SIZE_HINT)) {
        FreeMovableResourceHandle(handle);
        goto retry;
    }
    if (g_adControllerPakIoState.operationSucceeded) {
        cursor = data;
        checksum = CHECKSUM_INITIAL_VALUE;
        shift = 0;
        maskState = 0;
        remaining = fileBytes - PAK_SAVE_CHECKSUM_BYTES;
        while (remaining--) {
            byte = *cursor++;
            mask = (u8)(maskState >> CHECKSUM_MASK_BYTE_SHIFT);
            maskState = (s32)((u32)maskState + CHECKSUM_MASK_INCREMENT);
            maskState = (s32)((u32)maskState * CHECKSUM_MASK_MULTIPLIER);
            checksum += (byte ^ mask) << shift;
            if (++shift >= CHECKSUM_WEIGHT_PERIOD) {
                shift = 0;
            }
        }
        if (*checksumWord != checksum || !load(data, fileBytes - PAK_SAVE_CHECKSUM_BYTES)) {
            if (RunNestedControllerPakDialog(PAK_LOAD_CORRUPT_TEXT,
                                             port,
                                             PAK_LOAD_RETRY_TEXT,
                                             PAK_LOAD_IGNORE_TEXT,
                                             0,
                                             0,
                                             0) == PAK_LOAD_RETRY_RESPONSE) {
                FreeMovableResourceHandle(handle);
                goto retry;
            }
            g_adControllerPakIoState.operationSucceeded = 0;
        }
    }
    FreeMovableResourceHandle(handle);
finished:
    g_adControllerPakDirectoryRuntime.operations.stackIndex--;
}
