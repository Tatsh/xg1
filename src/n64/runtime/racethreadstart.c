#include "n64/runtime/taskthread.h"

#ifndef XG1_RACE_SIMULATION_THREAD_START_DEFINITION
#define XG1_RACE_SIMULATION_THREAD_START_DEFINITION
#endif

XG1_RACE_SIMULATION_THREAD_START_DEFINITION void
StartRaceSimulationThread(OSMesgQueue *replyQueue) {
    osCreateMesgQueue(&g_adRaceSimulationCommandQueue,
                      g_apRaceSimulationCommandMessages,
                      TASK_THREAD_MESSAGE_CAPACITY);
    g_adRaceSimulationThreadContext.replyQueue = replyQueue;
    g_adRaceSimulationThreadContext.commandQueue = &g_adRaceSimulationCommandQueue;
    osCreateThread(&g_adRaceSimulationThread,
                   RACE_SIMULATION_THREAD_ID,
                   RunRaceSimulationWorkerThread,
                   &g_adRaceSimulationThreadContext,
                   g_abRaceSimulationThreadStackEnd,
                   RACE_SIMULATION_THREAD_PRIORITY);
    osStartThread(&g_adRaceSimulationThread);
}
