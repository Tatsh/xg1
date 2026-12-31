#include "n64/pak/pakverify.h"

#include "common/libultra/include/memory.h"
#include "common/memory.h"
#include "n64/libultra/include/pfsdeletefile.h"
#include "n64/pak/paklist.h"
#include "n64/pak/pakwrite.h"

s32 VerifyControllerPakFileReadWrite(s32 port) {
    u8 original[PAK_VERIFY_TRANSFER_BYTES];
    u8 modified[PAK_VERIFY_TRANSFER_BYTES];
    u8 extension[PAK_VERIFY_EXTENSION_BYTES];
    s32 file;
    s32 result;
    s32 succeeded;
    s32 index;

    memcpy(extension, g_abPakVerificationExtension, sizeof(extension));
    result = osPfsAllocateFile(&g_adControllerPakDirectoryRuntime.ports[port],
                               g_wPakSaveCompanyCode,
                               g_dwPakSaveGameCode,
                               g_adPakSaveGameName,
                               extension,
                               PAK_VERIFY_FILE_BYTES,
                               &file);
    switch (result) {
    case 0:
    case PFS_ERR_EXIST:
        succeeded = osPfsFindFile(&g_adControllerPakDirectoryRuntime.ports[port],
                                  g_wPakSaveCompanyCode,
                                  g_dwPakSaveGameCode,
                                  g_adPakSaveGameName,
                                  extension,
                                  &file);
        osPfsDeleteFile(&g_adControllerPakDirectoryRuntime.ports[port],
                        g_wPakSaveCompanyCode,
                        g_dwPakSaveGameCode,
                        g_adPakSaveGameName,
                        extension);
        return !succeeded;
    case PFS_DATA_FULL:
    case PFS_DIR_FULL:
        if (osPfsFindFile(&g_adControllerPakDirectoryRuntime.ports[port],
                          g_wPakSaveCompanyCode,
                          g_dwPakSaveGameCode,
                          g_adPakSaveGameName,
                          g_adPakSaveExtensionName,
                          &file)) {
            return 1;
        }
        succeeded = osPfsReadWriteFile(&g_adControllerPakDirectoryRuntime.ports[port],
                                       file,
                                       PFS_READ,
                                       0,
                                       sizeof(original),
                                       original);
        if (succeeded == PFS_ERR_BAD_DATA) {
            return 1;
        }
        if (succeeded) {
            return 0;
        }
        succeeded = 1;
        for (index = 0; index < PAK_VERIFY_TRANSFER_BYTES; index++) {
            modified[index] = original[index] + index;
        }
        if (osPfsReadWriteFile(&g_adControllerPakDirectoryRuntime.ports[port],
                               file,
                               PFS_WRITE,
                               0,
                               sizeof(modified),
                               modified)) {
            succeeded = 0;
        }
        if (osPfsReadWriteFile(&g_adControllerPakDirectoryRuntime.ports[port],
                               file,
                               PFS_READ,
                               0,
                               sizeof(modified),
                               modified)) {
            succeeded = 0;
        }
        if (osPfsReadWriteFile(&g_adControllerPakDirectoryRuntime.ports[port],
                               file,
                               PFS_WRITE,
                               0,
                               sizeof(original),
                               original)) {
            succeeded = 0;
        }
        for (index = 0; index < PAK_VERIFY_TRANSFER_BYTES; index++) {
            original[index] += index;
        }
        if (CompareMemoryBytes(original, modified, sizeof(original))) {
            succeeded = 0;
        }
        return succeeded;
    default:
        return 0;
    }
}
