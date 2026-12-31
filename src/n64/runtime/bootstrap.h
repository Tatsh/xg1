#ifndef XG1_BOOTSTRAP_H
#define XG1_BOOTSTRAP_H

#include "os.h"

enum {
    BOOTSTRAP_THREAD_ID = 1,
    MAIN_GAME_THREAD_ID = 3,
    GAME_THREAD_PRIORITY = 10,
    PI_COMMAND_MESSAGE_CAPACITY = 200
};

/** @ghidraAddress USA: 0x80162ef8 */
extern OSThread g_adBootstrapThread;

/** @ghidraAddress USA: 0x801569c0 */
extern u8 g_abBootstrapThreadStackEnd[];

/** @ghidraAddress USA: 0x80175fe0 */
extern OSMesgQueue g_adPiCommandQueue;

/** @ghidraAddress USA: 0x80177290 */
extern OSMesg g_apPiCommandMessages[PI_COMMAND_MESSAGE_CAPACITY];

/** @ghidraAddress USA: 0x801775b8 */
extern OSThread g_adMainGameThread;

/** @ghidraAddress USA: 0x801559c0 */
extern u8 g_abMainGameThreadStackEnd[];

/** @ghidraAddress USA: 0x8004dc8c */
void StartBootstrapThread(void);

/** @ghidraAddress USA: 0x8004dcec */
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
