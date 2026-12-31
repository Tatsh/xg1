#include "n64/runtime/taskthread.h"

void StartMenuTaskThread(OSMesgQueue *replyQueue) {
    osCreateMesgQueue(
        &g_adMenuTaskCommandQueue, g_apMenuTaskCommandMessages, TASK_THREAD_MESSAGE_CAPACITY);
    g_adMenuTaskThreadContext.replyQueue = replyQueue;
    g_adMenuTaskThreadContext.commandQueue = &g_adMenuTaskCommandQueue;
    osCreateThread(&g_adMenuTaskThread,
                   MENU_TASK_THREAD_ID,
                   MenuTaskThreadMain,
                   &g_adMenuTaskThreadContext,
                   g_abMenuTaskThreadStackEnd,
                   MENU_TASK_THREAD_PRIORITY);
    osStartThread(&g_adMenuTaskThread);
}
