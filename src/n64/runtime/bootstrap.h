#ifndef XG1_BOOTSTRAP_H
#define XG1_BOOTSTRAP_H

/**
 * @file
 * Start-up of the operating system threads: the bootstrap thread, the video and PI managers,
 * and the main game thread with its dispatch loop.
 */

#include "os.h"

/** Thread identifiers, priority, and PI queue size of the start-up threads. */
enum {
    BOOTSTRAP_THREAD_ID = 1,          /*!< Thread identifier of the bootstrap thread. */
    MAIN_GAME_THREAD_ID = 3,          /*!< Thread identifier of the main game thread. */
    GAME_THREAD_PRIORITY = 10,        /*!< Priority of the bootstrap and main game threads. */
    PI_COMMAND_MESSAGE_CAPACITY = 200 /*!< Message slots of the PI manager command queue. */
};

/**
 * Thread control block of the bootstrap thread.
 *
 * @ghidraAddress USA: 0x80162ef8
 */
extern OSThread g_adBootstrapThread;

/**
 * Top of the 4 KiB stack of the bootstrap thread.
 *
 * @ghidraAddress USA: 0x801569c0
 */
extern u8 g_abBootstrapThreadStackEnd[];

/**
 * Command queue of the PI manager.
 *
 * @ghidraAddress USA: 0x80175fe0
 */
extern OSMesgQueue g_adPiCommandQueue;

/**
 * Message storage of the PI manager command queue.
 *
 * @ghidraAddress USA: 0x80177290
 */
extern OSMesg g_apPiCommandMessages[PI_COMMAND_MESSAGE_CAPACITY];

/**
 * Thread control block of the main game thread.
 *
 * @ghidraAddress USA: 0x801775b8
 */
extern OSThread g_adMainGameThread;

/**
 * Top of the 4 KiB stack of the main game thread.
 *
 * @ghidraAddress USA: 0x801559c0
 */
extern u8 g_abMainGameThreadStackEnd[];

/**
 * Initialise the operating system, then create and start the bootstrap thread.
 *
 * @ghidraAddress USA: 0x8004dc8c
 */
void StartBootstrapThread(void);

/**
 * Start the video manager in the mode of the television standard, blank the screen, start the
 * PI manager, and start the main game thread. The thread then lowers itself to the idle
 * priority and spins forever.
 *
 * @param argument Unused by the routine.
 * @ghidraAddress USA: 0x8004dcec
 */
void BootstrapGameThreads(void *argument);

/** Initialise event queues, message tokens, and the serial relay, then dispatch indefinitely.
 * Select the saved work heap or the default heap before controller detection. Register SP,
 * DP, AI, pre-NMI, and retrace messages with the game queue and SI with the serial queue.
 * Dispatch phases one through three call empty hooks; phase four calls the scheduler.
 * Phase zero increments; other values reset to zero. Hooks receive the original argument.
 * Startup word consumers and one unbound event token remain unrecovered in the C draft.
 * @param argument Opaque argument forwarded unchanged to every dispatch callback; may be null.
 * @pre Queue slots, event tokens, heap state, relay control block, and stack are writable.
 * The relay has not started. Queue and thread SDK calls meet their platform requirements.
 * This thread does not return, and dispatch callbacks may change the next phase.
 * @ghidraAddress USA: 0x8004de78
 */
void RunMainGameStateThread(void *argument);

#endif
