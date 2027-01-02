#ifndef XG1_N64_GAMESCHEDULER_H
#define XG1_N64_GAMESCHEDULER_H

/**
 * @file
 * The game task scheduler that paces the race and menu workers, dispatches the graphics and
 * audio RSP tasks, shares the controller bus with the Pak worker, and handles screenshots and
 * reset, with the state and messages it uses.
 */

#include "common/memory.h"
#include "n64/audio/audioframetask.h"
#include "n64/audio/audiosubmit.h"
#include "n64/input/controller.h"
#include "n64/libultra/include/vi.h"
#include "n64/pak/controllerpakworker.h"
#include "n64/race/racegraphicsbegin.h"
#include "n64/resource/resource.h"
#include "n64/runtime/gameevent.h"
#include "n64/runtime/raceworker.h"
#include "n64/scene/lensflareocclusion.h"
#include "n64/text/fontload.h"

/** Worker state bits, pacing limits, screenshot phases, and reset timing of the scheduler. */
enum {
    SCHEDULER_WORKER_NEEDS_INITIALIZATION = 1, /*!< Worker waits for an initialisation request. */
    SCHEDULER_WORKER_INITIALIZING = 2,         /*!< Worker is initialising its session. */
    SCHEDULER_WORKER_SUSPENDED = 4,            /*!< Race worker is initialised but not resumed. */
    SCHEDULER_WORKER_RENDERING = 8,            /*!< Worker is rendering a frame. */
    SCHEDULER_WORKER_UPDATING = 16,            /*!< Worker is updating. */
    SCHEDULER_WORKER_UPDATE_BLOCKED = SCHEDULER_WORKER_NEEDS_INITIALIZATION |
        SCHEDULER_WORKER_INITIALIZING |
        SCHEDULER_WORKER_SUSPENDED, /*!< States in which a worker is not updated. */
    SCHEDULER_WORKER_RENDER_BLOCKED = SCHEDULER_WORKER_RENDERING |
        SCHEDULER_WORKER_UPDATING,        /*!< Menu states that delay a new frame. */
    SCHEDULER_GRAPHICS_BUFFER_COUNT = 2,  /*!< Graphics frames in the task memory. */
    SCHEDULER_MAX_PENDING_UPDATES = 3,    /*!< Race updates allowed in flight at once. */
    SCHEDULER_MIN_RENDER_RETRACES = 2,    /*!< Minimum retraces per frame and backlog limit. */
    SCHEDULER_SCREENSHOT_FILL_PHASE = 2,  /*!< Append the full-screen capture fill list. */
    SCHEDULER_SCREENSHOT_READY_PHASE = 4, /*!< Phase that sends the export command. */
    SCHEDULER_SCREENSHOT_FILL_COMMAND_COUNT = 9, /*!< Commands in the static capture fill list. */
    SCHEDULER_BLACKOUT_RETRACE = 24,   /*!< Retraces after reset before the screen is blanked. */
    SCHEDULER_SHUTDOWN_MUSIC_FADE = 15 /*!< Music fade duration after the reset button. */
};

/**
 * First frame buffer, in low RDRAM.
 *
 * @ghidraAddress USA: 0x80000400
 */
extern u16 g_awRaceFramebuffer0[];
/**
 * Second frame buffer, following the first.
 *
 * @ghidraAddress USA: 0x80025c00
 */
extern u16 g_awRaceFramebuffer1[];
/**
 * Nonzero while the Pak worker waits to use the controller bus. The scheduler then stops its
 * controller reads.
 *
 * @ghidraAddress USA: 0x80095698
 */
extern s32 g_bControllerPakOperationNeedsControllerBus;
/**
 * Nonzero after the scheduler yields the controller bus to the Pak worker, until the bus
 * returns.
 *
 * @ghidraAddress USA: 0x8009569c
 */
extern s32 g_bSchedulerControllerBusYieldAcknowledged;
/**
 * Graphics RSP task that is running or yielded, or null.
 *
 * @ghidraAddress USA: 0x80095a9c
 */
extern OSTask *g_pCurrentRspGraphicsTask;
/**
 * Retraces since the last frame was dispatched.
 *
 * @ghidraAddress USA: 0x80095aa8
 */
extern s32 g_nGraphicsDispatchTickCounter;
/**
 * Nonzero when the scheduler interleaves audio frames with graphics tasks. The initial value is
 * one; no recovered routine writes it.
 *
 * @ghidraAddress USA: 0x80095af0
 */
extern s32 g_bGraphicsRspTaskDispatchEnabled;
/**
 * Nonzero while the Pak worker waits for an operation request.
 *
 * @ghidraAddress USA: 0x80097594
 */
extern volatile s32 g_bControllerPakWorkerWaitingForOperation;
/**
 * Nonzero while the Pak worker blocks on its notification queue.
 *
 * @ghidraAddress USA: 0x80097598
 */
extern volatile s32 g_bControllerPakWorkerWaitingForNotification;
/**
 * Word that the scheduler clears after each controller read. No recovered routine reads it,
 * and its meaning is unrecovered.
 *
 * @ghidraAddress USA: 0x80106ee0
 */
extern s32 g_nSchedulerShutdownState;
/**
 * Screenshot capture phase, zero when no capture is in progress.
 *
 * @ghidraAddress USA: 0x80167664
 */
extern s32 g_nScreenshotCapturePhase;
/**
 * Retraces since the reset button, or zero before it. The screen wipes and then blanks.
 *
 * @ghidraAddress USA: 0x801676ac
 */
extern s32 g_nSchedulerBlackoutRetraces;
/**
 * Controller port that the scheduler reads, or negative for none.
 *
 * @ghidraAddress USA: 0x801676b8
 */
extern s32 g_nSchedulerControllerPort;
/**
 * First connected controller port found at start-up, or negative for none.
 *
 * @ghidraAddress USA: 0x80169cd0
 */
extern s32 g_nSelectedControllerPort;
/**
 * Number of local players in the race being set up.
 *
 * @ghidraAddress USA: 0x801687b0
 */
extern s32 g_nRaceSetupLocalPlayerCount;
/**
 * Nonzero when the scheduler starts a controller read each retrace.
 *
 * @ghidraAddress USA: 0x80168810
 */
extern s32 g_bSchedulerControllerReadEnabled;
/**
 * Number of vertical retraces since start-up.
 *
 * @ghidraAddress USA: 0x80168a88
 */
extern s32 g_nSchedulerRetraceCounter;
/**
 * Second scheduler queue, drained at start-up. No recovered routine sends to it.
 *
 * @ghidraAddress USA: 0x80168a10
 */
extern OSMesgQueue g_adSchedulerAuxiliaryQueue;
/**
 * Queue that wakes the Pak worker.
 *
 * @ghidraAddress USA: 0x8016a598
 */
extern OSMesgQueue g_adControllerPakNotificationQueue;
/**
 * Message storage of the PI DMA completion queue.
 *
 * @ghidraAddress USA: 0x8016a5b0
 */
extern OSMesg g_apPiDmaMessages[TASK_THREAD_MESSAGE_CAPACITY];
/**
 * Last message received by the scheduler.
 *
 * @ghidraAddress USA: 0x8016f2a0
 */
extern OSMesg g_pMainSchedulerReceivedMessage;
/**
 * Message commanding a worker to initialise its session.
 *
 * @ghidraAddress USA: 0x8016a568
 */
extern s32 g_nInitializeSessionMessage;
/**
 * Message commanding a worker update, also sent to wake the Pak worker.
 *
 * @ghidraAddress USA: 0x801771a8
 */
extern s32 g_nUpdateMessage;
/**
 * Message commanding a race update that marks the simulation active.
 *
 * @ghidraAddress USA: 0x8016a558
 */
extern s32 g_nUpdateRaceAndMarkActiveMessage;
/**
 * Message commanding a worker to render a frame.
 *
 * @ghidraAddress USA: 0x8016a548
 */
extern s32 g_nRenderMessage;
/**
 * Message telling the menu worker that new controller input is ready.
 *
 * @ghidraAddress USA: 0x80168a80
 */
extern s32 g_nControllerReadCompleteMessage;
/**
 * Message telling the scheduler that the Pak worker released the controller bus.
 *
 * @ghidraAddress USA: 0x80175570
 */
extern s32 g_nControllerBusAvailableMessage;
/**
 * Message requesting a controller read from the serial relay.
 *
 * @ghidraAddress USA: 0x8016a638
 */
extern s32 g_nControllerReadRequestMessage;
/**
 * Message sent after the RDP finishes a frame and the buffers swap.
 *
 * @ghidraAddress USA: 0x801771c0
 */
extern s32 g_nGraphicsFrameAvailableMessage;
/**
 * Message of the RSP completion event, also sent to start an audio frame.
 *
 * @ghidraAddress USA: 0x801775b0
 */
extern u32 g_dwSpCompleteMessage;
/**
 * Message commanding the race worker to export a screenshot.
 *
 * @ghidraAddress USA: 0x80177280
 */
extern s32 g_nExportScreenshotMessage;

/**
 * Reset the live save to its defaults: track unlocks, lap and score records, and the other
 * settings.
 *
 * @ghidraAddress USA: 0x800662e0
 */
void InitializeDefaultGameSettings(void);
/**
 * Create the audio DMA queues, the sample heap, and the audio tasks and buffers.
 *
 * @ghidraAddress USA: 0x80058890
 */
void InitializeGameAudioRuntime(void);
/** Full-screen fill display list appended during screenshot capture phase two.
 * Nine commands draw a viewport-sized rectangle and terminate the list.
 * @ghidraAddress USA: 0x80097528
 */
extern const Gfx g_adScreenshotCaptureFullScreenFill[SCHEDULER_SCREENSHOT_FILL_COMMAND_COUNT];

/** Terminate the current graphics command list and flush CPU cache writes.
 * During screenshot capture phase two, first append the full-screen fill list.
 * @ghidraAddress USA: 0x8006f170
 */
void FinishMenuDisplayList(void);
/** Build and start an RSP graphics task using the frame's embedded display list.
 * The second argument is passed by the scheduler but the ROM routine does not read it;
 * the task data-size field is zeroed. The task descriptor begins at frame offset 0x10.
 * @param frame Writable graphics frame with resident microcode and task buffers.
 * @param byteCount Unused byte count passed by the scheduler.
 * @return Pointer to the frame's task descriptor.
 * @pre The frame and all RSP buffers remain valid until task completion.
 * @ghidraAddress USA: 0x8006d93c
 */
OSTask *SubmitGraphicsTaskFromFrame(RaceWorkerGraphicsFrameCandidate *frame, s32 byteCount);
/**
 * Initialise the game runtime and start the workers, then schedule forever. Each retrace
 * paces controller reads, audio frames, rendering into alternating graphics frames, and worker
 * updates; worker replies and interrupt events advance the race and menu worker states.
 *
 * @param argument Unused by the routine.
 * @ghidraAddress USA: 0x80053978
 */
void RunGameTaskScheduler(void *argument);

#endif
