#ifndef XG1_TASKTHREAD_H
#define XG1_TASKTHREAD_H

#include "os.h"

enum {
    TASK_THREAD_MESSAGE_CAPACITY = 32,
    RACE_SIMULATION_THREAD_ID = 4,
    MENU_TASK_THREAD_ID = 5,
    RACE_SIMULATION_THREAD_PRIORITY = 7,
    MENU_TASK_THREAD_PRIORITY = 8
};

typedef struct {
    OSMesgQueue *replyQueue;
    OSMesgQueue *commandQueue;
} TaskThreadContext;

/** @ghidraAddress USA: 0x80157a08 */
extern TaskThreadContext g_adRaceSimulationThreadContext;

/** @ghidraAddress USA: 0x8015c038 */
extern TaskThreadContext g_adMenuTaskThreadContext;

/** @ghidraAddress USA: 0x8016a508 */
extern OSMesgQueue g_adRaceSimulationCommandQueue;

/** @ghidraAddress USA: 0x8016a0d8 */
extern OSMesgQueue g_adMenuTaskCommandQueue;

/** @ghidraAddress USA: 0x80175f50 */
extern OSMesg g_apRaceSimulationCommandMessages[TASK_THREAD_MESSAGE_CAPACITY];

/** @ghidraAddress USA: 0x80175ca0 */
extern OSMesg g_apMenuTaskCommandMessages[TASK_THREAD_MESSAGE_CAPACITY];

/** @ghidraAddress USA: 0x801753c0 */
extern OSThread g_adRaceSimulationThread;

/** @ghidraAddress USA: 0x8016ea78 */
extern OSThread g_adMenuTaskThread;

/** @ghidraAddress USA: 0x80175390 */
extern u8 g_abRaceSimulationThreadStackEnd[];

/** @ghidraAddress USA: 0x8016ea60 */
extern u8 g_abMenuTaskThreadStackEnd[];

/** @ghidraAddress USA: 0x800538dc */
void StartRaceSimulationThread(OSMesgQueue *replyQueue);

/** @ghidraAddress USA: 0x8005c714 */
void StartMenuTaskThread(OSMesgQueue *replyQueue);

/**
 * @stub
 * @ghidraAddress USA: 0x800524e8
 */
void RunRaceSimulationWorkerThread(void *argument);

/** @ghidraAddress USA: 0x8005c2e4 */
void MenuTaskThreadMain(void *argument);

#endif
