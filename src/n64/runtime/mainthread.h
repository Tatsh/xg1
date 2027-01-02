#ifndef XG1_N64_MAINTHREAD_H
#define XG1_N64_MAINTHREAD_H

/**
 * @file
 * Dispatch phases of the main game thread and the queues, messages, and start-up words it
 * initialises.
 */

#include "n64/libultra/include/os.h"
#include "n64/runtime/taskthread.h"

/** Main dispatch phases and serial relay scheduling parameters. */
enum {
    MAIN_THREAD_ADVANCE = 0,             /*!< Increment the dispatch phase before calling hooks. */
    MAIN_THREAD_FIRST_HOOK = 1,          /*!< Invoke the first empty hook repeatedly. */
    MAIN_THREAD_SECOND_HOOK = 2,         /*!< Invoke the second empty hook repeatedly. */
    MAIN_THREAD_THIRD_HOOK = 3,          /*!< Invoke the third empty hook repeatedly. */
    MAIN_THREAD_SCHEDULER = 4,           /*!< Invoke the game task scheduler. */
    MAIN_THREAD_RELAY_ID = 9,            /*!< OS thread identifier for serial-event forwarding. */
    MAIN_THREAD_RELAY_PRIORITY = 14,     /*!< Priority passed to the serial relay thread. */
    MAIN_THREAD_RETRACE_INTERVAL = 1,    /*!< Send a game event every video retrace. */
    MAIN_THREAD_INITIAL_WORD_COUNT = 10, /*!< Written words whose consumers remain unrecovered. */
    MAIN_THREAD_UNBOUND_EVENT = 5,       /*!< Initialised token without a verified event binding. */
    MAIN_THREAD_AUDIO_EVENT = 6          /*!< Token registered for AI completion. */
};

/** Default work-heap start used when the saved reset pointer is null.
 * The allocation extent is unrecovered; only the start address is verified.
 * @ghidraAddress USA: 0x801a7000
 */
extern u8 g_abDefaultWorkHeap[];
/** Thirty-two message slots backing the main game event queue.
 * @ghidraAddress USA: 0x801755c0
 */
extern OSMesg g_apMainEventMessages[TASK_THREAD_MESSAGE_CAPACITY];
/** Thirty-two message slots backing the serial relay queue.
 * @ghidraAddress USA: 0x8016f220
 */
extern OSMesg g_apSerialEventMessages[TASK_THREAD_MESSAGE_CAPACITY];
/** Serial relay thread control block, initialised before the first dispatch.
 * @ghidraAddress USA: 0x80169ae0
 */
extern OSThread g_adSerialRelayThread;
/** Initial serial relay stack pointer; the stack allocation extent is unrecovered.
 * The endpoint also has a race-runtime pointer alias; neither alias defines stack storage.
 * @ghidraAddress USA: 0x80169ad8
 */
extern u8 g_abSerialRelayThreadStackEnd[];
/** Dispatch phase; values outside zero through four reset to zero.
 * @ghidraAddress USA: 0x80094b78
 */
extern s32 g_nMainGameState;
/** Ten startup words with unrecovered consumers and grouping.
 * Written values are two zero-through-three sequences followed by zero and one.
 * The flat view describes only verified writes and does not establish an original array type.
 * @ghidraAddress USA: 0x80168958
 */
extern s32 g_anMainThreadInitialWords[MAIN_THREAD_INITIAL_WORD_COUNT];
/** DP completion token; its address is registered with the main event queue.
 * @ghidraAddress USA: 0x80177268
 */
extern u32 g_dwDpCompleteMessage;
/** VI retrace token; its address is registered with the main event queue.
 * @ghidraAddress USA: 0x80177270
 */
extern u32 g_dwVideoRetraceMessage;
/** Startup token with value five; its binding and consumers remain unrecovered.
 * @ghidraAddress USA: 0x8016aa08
 */
extern u32 g_dwUnboundMainEventMessage;
/** AI completion token; its address is registered with the main event queue.
 * @ghidraAddress USA: 0x80177278
 */
extern u32 g_dwAudioInterruptMessage;
/** Pre-NMI token; its address is registered with the main event queue.
 * @ghidraAddress USA: 0x801712f0
 */
extern u32 g_dwPreNmiMessage;

#endif
