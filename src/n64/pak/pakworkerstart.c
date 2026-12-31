#include "n64/input/rumbleupdate.h"
#include "n64/pak/controllerpak.h"
#include "n64/pak/controllerpakworker.h"
#include "n64/pak/pakdispatcher.h"
#include "n64/runtime/gamescheduler.h"

enum {
    PAK_WORKER_SERIAL_MESSAGE_CAPACITY = 8,
    PAK_WORKER_NOTIFICATION_MESSAGE_CAPACITY = 1,
    PAK_WORKER_THREAD_ID = 5,
    PAK_WORKER_THREAD_PRIORITY = 5,
    PAK_WORKER_SESSION_COMPLETE = 1,
    PAK_WORKER_REQUEST_STACK_EMPTY = -1
};

void StartControllerPakWorkerThread(OSMesgQueue *replyQueue) {
    g_pPakPreviousSerialEventQueue = replyQueue;
    osCreateMesgQueue(
        &g_adPakSerialEventQueue, g_apPakSerialEventMessages, PAK_WORKER_SERIAL_MESSAGE_CAPACITY);
    osCreateMesgQueue(&g_adControllerPakNotificationQueue,
                      &g_pPakOperationCompletionMessage,
                      PAK_WORKER_NOTIFICATION_MESSAGE_CAPACITY);
    osCreateThread(&g_adPakOperationWorkerThread,
                   PAK_WORKER_THREAD_ID,
                   ControllerPakWorkerThreadMain,
                   0,
                   &g_pPakPreviousSerialEventQueue,
                   PAK_WORKER_THREAD_PRIORITY);
    g_nControllerPakSessionComplete = PAK_WORKER_SESSION_COMPLETE;
    g_nPakOperationRequestStackIndex = PAK_WORKER_REQUEST_STACK_EMPTY;
    osStartThread(&g_adPakOperationWorkerThread);
}
