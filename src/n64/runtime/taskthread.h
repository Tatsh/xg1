#ifndef XG1_TASKTHREAD_H
#define XG1_TASKTHREAD_H

/**
 * @file
 * The race simulation and menu worker threads: their queues, stacks, start routines, and
 * entry points.
 */

#include "os.h"

/** Worker queue capacity and scheduler thread identifiers and priorities. */
enum {
    TASK_THREAD_MESSAGE_CAPACITY = 32,   /*!< Message slots allocated to each worker queue. */
    RACE_SIMULATION_THREAD_ID = 4,       /*!< Identifier assigned to the race simulation thread. */
    MENU_TASK_THREAD_ID = 5,             /*!< Identifier assigned to the menu thread. */
    RACE_SIMULATION_THREAD_PRIORITY = 7, /*!< Race worker scheduling priority. */
    MENU_TASK_THREAD_PRIORITY = 8        /*!< Menu worker scheduling priority. */
};

/** Queue pointers copied by a worker before processing its first command. */
typedef struct {
    OSMesgQueue *replyQueue;   /*!< Scheduler queue receiving nonblocking replies. */
    OSMesgQueue *commandQueue; /*!< Worker queue receiving blocking commands. */
} TaskThreadContext;

/** Race worker queue context, initialised before thread start.
 * @ghidraAddress USA: 0x80157a08
 */
extern TaskThreadContext g_adRaceSimulationThreadContext;

/** Menu worker queue context, initialised before thread start.
 * @ghidraAddress USA: 0x8015c038
 */
extern TaskThreadContext g_adMenuTaskThreadContext;

/** Race worker command queue with TASK_THREAD_MESSAGE_CAPACITY slots.
 * @ghidraAddress USA: 0x8016a508
 */
extern OSMesgQueue g_adRaceSimulationCommandQueue;

/** Menu worker command queue with TASK_THREAD_MESSAGE_CAPACITY slots.
 * @ghidraAddress USA: 0x8016a0d8
 */
extern OSMesgQueue g_adMenuTaskCommandQueue;

/** Backing message slots for the race command queue.
 * @ghidraAddress USA: 0x80175f50
 */
extern OSMesg g_apRaceSimulationCommandMessages[TASK_THREAD_MESSAGE_CAPACITY];

/** Backing message slots for the menu command queue.
 * @ghidraAddress USA: 0x80175ca0
 */
extern OSMesg g_apMenuTaskCommandMessages[TASK_THREAD_MESSAGE_CAPACITY];

/** Race worker thread control block.
 * @ghidraAddress USA: 0x801753c0
 */
extern OSThread g_adRaceSimulationThread;

/** Menu worker thread control block.
 * @ghidraAddress USA: 0x8016ea78
 */
extern OSThread g_adMenuTaskThread;

/** Initial race worker stack pointer; the complete stack allocation extent is unrecovered.
 * @ghidraAddress USA: 0x80175390
 */
extern u8 g_abRaceSimulationThreadStackEnd[];

/** Initial menu worker stack pointer; the complete stack allocation extent is unrecovered.
 * @ghidraAddress USA: 0x8016ea60
 */
extern u8 g_abMenuTaskThreadStackEnd[];

/** Initialise and start the race worker at its fixed identifier and priority.
 * @param replyQueue Nonnull initialised scheduler queue for worker replies.
 * @pre The worker has not started; thread, stack, context, and queue storage are writable.
 * @ghidraAddress USA: 0x800538dc
 */
void StartRaceSimulationThread(OSMesgQueue *replyQueue);

/** Initialise and start the menu worker at its fixed identifier and priority.
 * @param replyQueue Nonnull initialised scheduler queue for worker replies.
 * @pre The worker has not started; thread, stack, context, and queue storage are writable.
 * @ghidraAddress USA: 0x8005c714
 */
void StartMenuTaskThread(OSMesgQueue *replyQueue);

/**
 * Process race simulation, render, controller, and session commands indefinitely.
 * @param argument Nonnull TaskThreadContext with valid initialised command and reply queues.
 * @pre Race resources and scheduler message tokens satisfy each command's requirements.
 * Replies are nonblocking and their failures are ignored; this thread does not return.
 * @ghidraAddress USA: 0x800524e8
 */
void RunRaceSimulationWorkerThread(void *argument);

/**
 * Process frontend initialisation, updates, rendering, and race transition messages indefinitely.
 * Copy both queue pointers on entry. Initial setup differs from subsequent resource resets;
 * later resets wait for a complete fade and six renders. Race resume requires both the race
 * acknowledgement and shared visual completion. Unknown commands do not receive replies.
 * Every update sends an update-complete token, including otherwise inactive phases.
 * @param argument Nonnull TaskThreadContext with valid initialised command and reply queues.
 * @pre Messages point to readable signed event types. Shared menu, audio, and race data meet
 * each command's requirements. Queue replies are nonblocking and send failures are ignored.
 * This thread does not return and does not validate null message pointers.
 * @ghidraAddress USA: 0x8005c2e4
 */
void MenuTaskThreadMain(void *argument);

#endif
