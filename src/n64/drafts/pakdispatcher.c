#include "n64/drafts/pakdispatcher.h"

void ProcessControllerPakOperations(void *screen) {
    s32 initialIndex = g_nControllerPakRestartOperationScan ? -1 : g_nPakOperationRequestStackIndex;
    ControllerPakOperation *requests = g_adControllerPakOperations;
    s32 *stackIndex = &g_nPakOperationRequestStackIndex;
    s32 finished;

    finished = 0;
    g_nControllerPakRestartOperationScan = 0;
    do {
        osSetEventMesg(OS_EVENT_SI, g_pPakPreviousSerialEventQueue, &g_dwSerialInterruptMessage);
        g_bControllerPakOperationNeedsControllerBus = 1;
        while ((*stackIndex) < 0 ||
               (u32)g_nFrontendInputUpdateCount < PAK_OPERATION_INPUT_SETTLE_UPDATES ||
               (u32)requests[(*stackIndex)].operation < PAK_OPERATION_FIRST_IO ||
               (u32)requests[(*stackIndex)].operation >= PAK_OPERATION_IO_LIMIT ||
               ((*stackIndex) < initialIndex && IsMenuScreenPresent(screen))) {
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
        if ((*stackIndex) <= initialIndex) {
            finished = 1;
        } else if (!g_nControllerPakSessionComplete && (*stackIndex) >= 0 &&
                   (u32)requests[(*stackIndex)].operation >= PAK_OPERATION_FIRST_IO &&
                   (u32)requests[(*stackIndex)].operation < PAK_OPERATION_IO_LIMIT) {
            switch (requests[(*stackIndex)].operation) {
            case PAK_OPERATION_SCAN:
                ScanControllerPakPorts(g_adFrontendControllerInputs);
                break;
            case PAK_OPERATION_POLL:
                PollControllerPakPortStatus(g_adFrontendControllerInputs);
                break;
            case PAK_OPERATION_LIST:
                ListControllerPakFiles(g_adFrontendControllerInputs, requests[(*stackIndex)].port);
                break;
            case PAK_OPERATION_DELETE:
                DeleteControllerPakFileWithPrompt(g_adFrontendControllerInputs,
                                                  requests[(*stackIndex)].port,
                                                  requests[(*stackIndex)].argument.fileIndex,
                                                  requests[(*stackIndex)].prompt.confirmDeletion);
                break;
            case PAK_OPERATION_CAPACITY:
                EnsureControllerPakSaveCapacity(g_adFrontendControllerInputs,
                                                requests[(*stackIndex)].port,
                                                requests[(*stackIndex)].argument.payloadBytes);
                break;
            case PAK_OPERATION_LOAD:
                LoadChecksummedControllerPakSave(g_adFrontendControllerInputs,
                                                 requests[(*stackIndex)].port,
                                                 requests[(*stackIndex)].callback.load);
                break;
            case PAK_OPERATION_WRITE:
                WriteChecksummedControllerPakSave(g_adFrontendControllerInputs,
                                                  requests[(*stackIndex)].port,
                                                  requests[(*stackIndex)].argument.payloadBytes,
                                                  requests[(*stackIndex)].callback.save);
                break;
            }
        }
    } while (!finished);
}
