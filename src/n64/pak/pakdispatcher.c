#include "n64/pak/pakdispatcher.h"

#define CURRENT_REQUEST                                                                            \
    (g_adControllerPakOperationState.requests[g_adControllerPakOperationState.stackIndex])

void ProcessControllerPakOperations(void *screen) {
    s32 initialIndex = g_nControllerPakRestartOperationScan ? -1 : g_nPakOperationRequestStackIndex;
    s32 finished;

    g_nControllerPakRestartOperationScan = 0;
    finished = 0;
    do {
        osSetEventMesg(OS_EVENT_SI, g_pPakPreviousSerialEventQueue, &g_dwSerialInterruptMessage);
        g_bControllerPakOperationNeedsControllerBus = 1;
        while (g_adControllerPakOperationState.stackIndex < 0 ||
               (u32)g_nFrontendInputUpdateCount < PAK_OPERATION_INPUT_SETTLE_UPDATES ||
               (u32)CURRENT_REQUEST.operation < PAK_OPERATION_FIRST_IO ||
               (u32)CURRENT_REQUEST.operation >= PAK_OPERATION_IO_LIMIT ||
               (g_adControllerPakOperationState.stackIndex < initialIndex &&
                IsMenuScreenPresent(screen))) {
            g_bControllerPakWorkerWaitingForOperation = 1;
            g_bControllerPakWorkerWaitingForNotification = 1;
            osRecvMesg(&g_adControllerPakNotificationQueue, 0, OS_MESG_BLOCK);
            g_bControllerPakWorkerWaitingForOperation = 0;
            g_bControllerPakWorkerWaitingForNotification = 0;
        }
        g_bControllerPakOperationNeedsControllerBus = 0;
        while (g_bSchedulerControllerBusYieldAcknowledged) {
            g_bControllerPakWorkerWaitingForNotification = 1;
            osRecvMesg(&g_adControllerPakNotificationQueue, 0, OS_MESG_BLOCK);
            g_bControllerPakWorkerWaitingForNotification = 0;
        }
        osSetEventMesg(OS_EVENT_SI, &g_adPakSerialEventQueue, &g_dwSerialInterruptMessage);
        if (g_adControllerPakOperationState.stackIndex > initialIndex) {
            if (!g_adControllerPakOperationState.sessionComplete &&
                g_adControllerPakOperationState.stackIndex >= 0 &&
                (u32)CURRENT_REQUEST.operation >= PAK_OPERATION_FIRST_IO &&
                (u32)CURRENT_REQUEST.operation < PAK_OPERATION_IO_LIMIT) {
                switch (CURRENT_REQUEST.operation) {
                case PAK_OPERATION_SCAN:
                    ScanControllerPakPorts(g_adFrontendControllerInputs);
                    break;
                case PAK_OPERATION_POLL:
                    PollControllerPakPortStatus(g_adFrontendControllerInputs);
                    break;
                case PAK_OPERATION_LIST:
                    ListControllerPakFiles(g_adFrontendControllerInputs, CURRENT_REQUEST.port);
                    break;
                case PAK_OPERATION_DELETE:
                    DeleteControllerPakFileWithPrompt(g_adFrontendControllerInputs,
                                                      CURRENT_REQUEST.port,
                                                      CURRENT_REQUEST.argument.fileIndex,
                                                      CURRENT_REQUEST.prompt.confirmDeletion);
                    break;
                case PAK_OPERATION_CAPACITY:
                    EnsureControllerPakSaveCapacity(g_adFrontendControllerInputs,
                                                    CURRENT_REQUEST.port,
                                                    CURRENT_REQUEST.argument.payloadBytes);
                    break;
                case PAK_OPERATION_LOAD:
                    LoadChecksummedControllerPakSave(g_adFrontendControllerInputs,
                                                     CURRENT_REQUEST.port,
                                                     CURRENT_REQUEST.callback.load);
                    break;
                case PAK_OPERATION_WRITE:
                    WriteChecksummedControllerPakSave(g_adFrontendControllerInputs,
                                                      CURRENT_REQUEST.port,
                                                      CURRENT_REQUEST.argument.payloadBytes,
                                                      CURRENT_REQUEST.callback.save);
                    break;
                }
            }
        } else {
            finished = 1;
        }
    } while (!finished);
}
