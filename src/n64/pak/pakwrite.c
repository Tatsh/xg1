#include "n64/pak/pakwrite.h"

#include "common/checksum.h"
#include "common/memfill.h"
#include "n64/pak/paklist.h"
#include "n64/resource/resource.h"

void WriteChecksummedControllerPakSave(MenuControllerInput *inputs,
                                       s32 port,
                                       u32 payloadBytes,
                                       void (*save)(void *payload)) {
    u32 fileBytes = (payloadBytes + PAK_SAVE_CHECKSUM_BYTES + PAK_SAVE_PAGE_BYTES - 1) &
                    ~(PAK_SAVE_PAGE_BYTES - 1U);
    u16 handle = AllocateMovableResourceHandle(fileBytes);
    u8 *data;
    const u8 *cursor;
    u32 *checksumWord;
    u32 checksum;
    s32 shift;
    s32 maskState;
    u8 byte;
    u32 mask;
    u32 remaining;
    s32 fileNumber;
    OSPfsState state;
    OSPfs *pfs;
    s32 error;

    FillMemoryWords(GetResourceHandlePointer(handle), PAK_SAVE_FILL_PATTERN, fileBytes >> 2);
    data = GetResourceHandlePointer(handle);
    checksumWord =
        (u32 *)((u8 *)GetResourceHandlePointer(handle) + fileBytes - PAK_SAVE_CHECKSUM_BYTES);
    save(data);
    cursor = data;
    checksum = CHECKSUM_INITIAL_VALUE;
    shift = 0;
    maskState = 0;
    remaining = fileBytes - PAK_SAVE_CHECKSUM_BYTES;
    while (remaining--) {
        byte = *cursor++;
        mask = (maskState >> CHECKSUM_MASK_BYTE_SHIFT) & 0xff;
        maskState = (s32)((u32)maskState + CHECKSUM_MASK_INCREMENT);
        maskState = (s32)((u32)maskState * CHECKSUM_MASK_MULTIPLIER);
        checksum += (byte ^ mask) << shift;
        if (++shift >= CHECKSUM_WEIGHT_PERIOD) {
            shift = 0;
        }
    }
    *checksumWord = checksum;
retry:
    g_adControllerPakDirectoryRuntime.operations.operationSucceeded = 1;
    if (g_anControllerAccessoryTypes[port] != CONTROLLER_PAK_READY) {
        InitializeControllerPakPortWithRecovery(inputs, port, PAK_RECOVERY_REQUIRE_STORAGE);
        if (g_anControllerAccessoryTypes[port] != CONTROLLER_PAK_READY) {
            g_adControllerPakDirectoryRuntime.operations.operationSucceeded = 0;
        }
    }
    if (!g_adControllerPakIoState.operationSucceeded) {
        goto finished;
    }
    pfs = &g_adControllerPakIoState.ports[port];
    error = osPfsFindFile(pfs,
                          g_wPakSaveCompanyCode,
                          g_dwPakSaveGameCode,
                          g_adPakSaveGameName,
                          g_adPakSaveExtensionName,
                          &fileNumber);
    switch (error) {
    case 0:
        error = osPfsFileState(pfs, fileNumber, &state);
        if (HandleControllerPakOperationError(error, port, fileBytes)) {
            goto retry;
        }
        if (!g_adControllerPakIoState.operationSucceeded) {
            goto finished;
        }
        if (state.file_size != fileBytes) {
            error = osPfsReSizeFile(pfs,
                                    g_wPakSaveCompanyCode,
                                    g_dwPakSaveGameCode,
                                    g_adPakSaveGameName,
                                    g_adPakSaveExtensionName,
                                    fileBytes);
            if (HandleControllerPakOperationError(error, port, fileBytes)) {
                goto retry;
            }
        }
        break;
    case PFS_ERR_INVALID:
        error = osPfsAllocateFile(pfs,
                                  g_wPakSaveCompanyCode,
                                  g_dwPakSaveGameCode,
                                  g_adPakSaveGameName,
                                  g_adPakSaveExtensionName,
                                  fileBytes,
                                  &fileNumber);
        if (HandleControllerPakOperationError(error, port, fileBytes)) {
            goto retry;
        }
        break;
    default:
        if (HandleControllerPakOperationError(error, port, fileBytes)) {
            goto retry;
        }
        g_adControllerPakIoState.operationSucceeded = 0;
        break;
    }
    if (g_adControllerPakIoState.operationSucceeded) {
        error = osPfsReadWriteFile(&g_adControllerPakIoState.ports[port],
                                   fileNumber,
                                   PFS_WRITE,
                                   0,
                                   fileBytes,
                                   GetResourceHandlePointer(handle));
        if (HandleControllerPakOperationError(error, port, fileBytes)) {
            goto retry;
        }
    }
finished:
    if (!g_adControllerPakIoState.operationSucceeded) {
        RunNestedControllerPakDialog(PAK_SAVE_WARNING_TEXT, port, 0, 0, 0, 0, 0);
    }
    FreeMovableResourceHandle(handle);
    g_adControllerPakDirectoryRuntime.operations.stackIndex--;
}
