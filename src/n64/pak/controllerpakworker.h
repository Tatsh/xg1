#ifndef XG1_N64_CONTROLLERPAKWORKER_H
#define XG1_N64_CONTROLLERPAKWORKER_H

/**
 * @file
 * Controller Pak worker thread, its message queues, and its startup routine.
 */

#include "n64/libultra/include/os.h"

/** Controller Pak operation worker thread record.
 * @ghidraAddress USA: 0x8015d7f8
 */
extern OSThread g_adPakOperationWorkerThread;

/** Eight SI completion messages queued while the Pak worker runs.
 * @ghidraAddress USA: 0x8015e9b8
 */
extern OSMesg g_apPakSerialEventMessages[8];

/** Single completion message storage for the Pak operation notification queue.
 * @ghidraAddress USA: 0x8015e9ac
 */
extern OSMesg g_pPakOperationCompletionMessage;

/** Create the Pak worker queues and thread, then start the worker.
 * @param replyQueue Previous SI event queue, retained for restoring SI routing.
 * @pre The worker thread storage and its stack below g_pPakPreviousSerialEventQueue are free.
 * @ghidraAddress USA: 0x80070ed4
 */
void StartControllerPakWorkerThread(OSMesgQueue *replyQueue);

#endif
