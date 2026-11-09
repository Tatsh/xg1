#include "n64/drafts/paklist.h"

#include "common/memory.h"

void ListControllerPakFiles(MenuControllerInput *inputs, s32 port) {
    s32 displayed, result, slot, matchesSave;
    OSPfsState *state;

retry:
    displayed = 0;
    g_adControllerPakDirectoryRuntime.operations.operationSucceeded = 1;
    for (slot = PAK_FILE_ROW_COUNT - 1; slot >= 0; slot--) {
        g_adControllerPakDirectoryRuntime.rows[slot].present = 0;
    }
    if (g_adControllerPakDirectoryRuntime.accessoryTypes[port] != CONTROLLER_PAK_READY) {
        InitializeControllerPakPortWithRecovery(inputs, port, PAK_RECOVERY_REQUIRE_STORAGE);
        if (g_adControllerPakDirectoryRuntime.accessoryTypes[port] != CONTROLLER_PAK_READY) {
            g_adControllerPakDirectoryRuntime.operations.operationSucceeded = 0;
        }
    }
    if (g_adControllerPakDirectoryRuntime.operations.operationSucceeded) {
        s32 capacityResult;

        capacityResult = osPfsFreeBlocks(&g_adControllerPakDirectoryRuntime.ports[port],
                                         &g_adControllerPakDirectoryRuntime.freeBytes);
        if (capacityResult) {
            if (capacityResult == PFS_ERR_NEW_PACK) {
                g_adControllerPakDirectoryRuntime.accessoryTypes[port] = PAK_PORT_CHANGED;
                InitializeControllerPakPortWithRecovery(inputs, port, PAK_RECOVERY_REQUIRE_STORAGE);
                if (g_adControllerPakDirectoryRuntime.accessoryTypes[port] ==
                    CONTROLLER_PAK_READY) {
                    goto retry;
                }
                g_adControllerPakDirectoryRuntime.operations.operationSucceeded = 0;
            } else {
                if (!RunNestedControllerPakDialog(PAK_PORT_ACCESS_ERROR_TEXT,
                                                  port,
                                                  PAK_PORT_RETRY_TEXT,
                                                  PAK_PORT_CANCEL_TEXT,
                                                  0,
                                                  0,
                                                  0)) {
                    goto retry;
                }
                g_adControllerPakDirectoryRuntime.accessoryTypes[port] = PAK_PORT_ACCESS_ERROR;
                g_adControllerPakDirectoryRuntime.operations.operationSucceeded = 0;
            }
        }
    }
    for (slot = 0; slot < PAK_FILE_ROW_COUNT; slot++) {
        if (!g_adControllerPakDirectoryRuntime.operations.operationSucceeded) {
            break;
        }
        state = &g_adControllerPakDirectoryRuntime.rows[displayed].state;
        result = osPfsFileState(&g_adControllerPakDirectoryRuntime.ports[port], slot, state);
        switch (result) {
        case 0:
            matchesSave = 0;
            if (g_adControllerPakDirectoryRuntime.rows[displayed].state.company_code ==
                    g_wPakSaveCompanyCode &&
                g_adControllerPakDirectoryRuntime.rows[displayed].state.game_code ==
                    g_dwPakSaveGameCode &&
                !g_adControllerPakDirectoryRuntime.rows[displayed].state.ext_name[0]) {
                matchesSave = !CompareMemoryBytes(
                    state->game_name, g_adPakSaveGameName, PAK_FILE_ROW_NAME_CHARACTERS);
            }
            g_adControllerPakDirectoryRuntime.rows[displayed].directorySlot = slot;
            g_adControllerPakDirectoryRuntime.rows[displayed].matchesSave = matchesSave;
            g_adControllerPakDirectoryRuntime.rows[displayed].present = 1;
            displayed++;
            break;
        case PFS_ERR_NEW_PACK:
            g_adControllerPakDirectoryRuntime.accessoryTypes[port] = PAK_PORT_CHANGED;
            InitializeControllerPakPortWithRecovery(inputs, port, PAK_RECOVERY_REQUIRE_STORAGE);
            if (g_adControllerPakDirectoryRuntime.accessoryTypes[port] == CONTROLLER_PAK_READY) {
                goto retry;
            }
            g_adControllerPakDirectoryRuntime.operations.operationSucceeded = 0;
            break;
        case PFS_ERR_INVALID:
            break;
        default:
            if (!RunNestedControllerPakDialog(PAK_PORT_ACCESS_ERROR_TEXT,
                                              port,
                                              PAK_PORT_RETRY_TEXT,
                                              PAK_PORT_CANCEL_TEXT,
                                              0,
                                              0,
                                              0)) {
                goto retry;
            }
            g_adControllerPakDirectoryRuntime.accessoryTypes[port] = PAK_PORT_ACCESS_ERROR;
            g_adControllerPakDirectoryRuntime.operations.operationSucceeded = 0;
            break;
        }
    }
    g_adControllerPakDirectoryRuntime.operations.stackIndex--;
}
