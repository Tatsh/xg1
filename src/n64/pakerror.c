#include "n64/drafts/pakfilemanager.h"
#include "n64/drafts/pakport.h"
#include "n64/drafts/pakwrite.h"
#include "n64/libultra/include/pfsidentify.h"

s32 HandleControllerPakOperationError(s32 error, s32 port, s32 requiredBytes) {
    s32 response;
    u32 textId;

    switch (error) {
    case 0:
        return 0;
    case PFS_ERR_NEW_PACK:
        g_anControllerAccessoryTypes[port] = PAK_PORT_CHANGED;
        return 1;
    case PFS_ERR_INCONSISTENT:
        response = RunNestedControllerPakDialog(PAK_PORT_ABNORMAL_TEXT,
                                                port,
                                                PAK_PORT_RETRY_TEXT,
                                                PAK_PORT_REPAIR_TEXT,
                                                PAK_PORT_IGNORE_TEXT,
                                                0,
                                                0);
        if (response == PAK_PORT_RETRY_RESPONSE) {
            return 1;
        }
        if (response == PAK_PORT_REPAIR_RESPONSE) {
            osPfsRepairId(&g_adControllerPakIoState.ports[port]);
            return 1;
        }
        g_anControllerAccessoryTypes[port] = PAK_PORT_ACCESS_ERROR;
        break;
    case PFS_DATA_FULL:
    case PFS_DIR_FULL:
        textId = error == PFS_DATA_FULL ? PAK_CAPACITY_BYTES_FULL_TEXT :
                                          PAK_CAPACITY_DIRECTORY_FULL_TEXT;
        response = RunNestedControllerPakDialog(textId,
                                                port,
                                                PAK_CAPACITY_CHANGE_PAK_TEXT,
                                                PAK_CAPACITY_DELETE_NOTES_TEXT,
                                                PAK_CAPACITY_IGNORE_TEXT,
                                                0,
                                                0);
        switch (response) {
        case PAK_CAPACITY_CHANGE_PAK_RESPONSE:
            return 1;
        case PAK_CAPACITY_DELETE_NOTES_RESPONSE:
            RunNestedControllerPakFileManager(port, requiredBytes);
            return 1;
        case PAK_CAPACITY_IGNORE_RESPONSE:
            g_anControllerAccessoryTypes[port] = CONTROLLER_PAK_SAVE_CAPACITY_REJECTED;
            break;
        default:
            return 0;
        }
        break;
    default:
        response = RunNestedControllerPakDialog(
            PAK_PORT_ACCESS_ERROR_TEXT, port, PAK_PORT_RETRY_TEXT, PAK_PORT_CANCEL_TEXT, 0, 0, 0);
        if (response == PAK_PORT_RETRY_RESPONSE) {
            return 1;
        }
        g_anControllerAccessoryTypes[port] = PAK_PORT_ACCESS_ERROR;
        break;
    }
    g_adControllerPakIoState.operationSucceeded = 0;
    return 0;
}
