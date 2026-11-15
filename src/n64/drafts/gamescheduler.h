#ifndef XG1_N64_DRAFTS_GAMESCHEDULER_H
#define XG1_N64_DRAFTS_GAMESCHEDULER_H

#include "common/memory.h"
#include "n64/audioframetask.h"
#include "n64/audiosubmit.h"
#include "n64/controller.h"
#include "n64/controllerpakworker.h"
#include "n64/drafts/raceworker.h"
#include "n64/fontload.h"
#include "n64/gameevent.h"
#include "n64/lensflareocclusion.h"
#include "n64/libultra/include/vi.h"
#include "n64/racegraphicsbegin.h"
#include "n64/resource.h"

enum {
    SCHEDULER_WORKER_NEEDS_INITIALIZATION = 1,
    SCHEDULER_WORKER_INITIALIZING = 2,
    SCHEDULER_WORKER_SUSPENDED = 4,
    SCHEDULER_WORKER_RENDERING = 8,
    SCHEDULER_WORKER_UPDATING = 16,
    SCHEDULER_WORKER_UPDATE_BLOCKED = SCHEDULER_WORKER_NEEDS_INITIALIZATION |
        SCHEDULER_WORKER_INITIALIZING | SCHEDULER_WORKER_SUSPENDED,
    SCHEDULER_WORKER_RENDER_BLOCKED = SCHEDULER_WORKER_RENDERING | SCHEDULER_WORKER_UPDATING,
    SCHEDULER_SCREEN_WIDTH = 320,
    SCHEDULER_SCREEN_HEIGHT = 240,
    SCHEDULER_GRAPHICS_BUFFER_COUNT = 2,
    SCHEDULER_MAX_PENDING_UPDATES = 3,
    SCHEDULER_MIN_RENDER_RETRACES = 2,
    SCHEDULER_SCREENSHOT_FILL_PHASE = 2, /*!< Append the full-screen capture fill list. */
    SCHEDULER_SCREENSHOT_READY_PHASE = 4,
    SCHEDULER_SCREENSHOT_FILL_COMMAND_COUNT = 9, /*!< Commands in the static capture fill list. */
    SCHEDULER_BLACKOUT_RETRACE = 24,
    SCHEDULER_SHUTDOWN_MUSIC_FADE = 15,
    SCHEDULER_FILL_COLOR_HALFWORD_REPEAT = 0x10001
};

/** @ghidraAddress USA: 0x80000400 */
extern u16 g_awRaceFramebuffer0[];
/** @ghidraAddress USA: 0x80025c00 */
extern u16 g_awRaceFramebuffer1[];
/** @ghidraAddress USA: 0x80094b70 */
extern void *g_pHeapResetBase;
/** @ghidraAddress USA: 0x80095698 */
extern s32 g_bControllerPakOperationNeedsControllerBus;
/** @ghidraAddress USA: 0x8009569c */
extern s32 g_bSchedulerControllerBusYieldAcknowledged;
/** @ghidraAddress USA: 0x80095a9c */
extern OSTask *g_pCurrentRspGraphicsTask;
/** @ghidraAddress USA: 0x80095aa8 */
extern s32 g_nGraphicsDispatchTickCounter;
/** @ghidraAddress USA: 0x80095af0 */
extern s32 g_bGraphicsRspTaskDispatchEnabled;
/** @ghidraAddress USA: 0x80097594 */
extern volatile s32 g_bControllerPakWorkerWaitingForOperation;
/** @ghidraAddress USA: 0x80097598 */
extern volatile s32 g_bControllerPakWorkerWaitingForNotification;
/** @ghidraAddress USA: 0x80106ee0 */
extern s32 g_nSchedulerShutdownState;
/** @ghidraAddress USA: 0x80167664 */
extern s32 g_nScreenshotCapturePhase;
/** @ghidraAddress USA: 0x801676ac */
extern s32 g_nSchedulerBlackoutRetraces;
/** @ghidraAddress USA: 0x801676b8 */
extern s32 g_nSchedulerControllerPort;
/** @ghidraAddress USA: 0x80169cd0 */
extern s32 g_nSelectedControllerPort;
/** @ghidraAddress USA: 0x801687b0 */
extern s32 g_nRaceSetupLocalPlayerCount;
/** @ghidraAddress USA: 0x80168810 */
extern s32 g_bSchedulerControllerReadEnabled;
/** @ghidraAddress USA: 0x80168a88 */
extern s32 g_nSchedulerRetraceCounter;
/** @ghidraAddress USA: 0x80168a10 */
extern OSMesgQueue g_adSchedulerAuxiliaryQueue;
/** @ghidraAddress USA: 0x8016a598 */
extern OSMesgQueue g_adControllerPakNotificationQueue;
/** @ghidraAddress USA: 0x8016a5b0 */
extern OSMesg g_apPiDmaMessages[TASK_THREAD_MESSAGE_CAPACITY];
/** @ghidraAddress USA: 0x8016f2a0 */
extern OSMesg g_pMainSchedulerReceivedMessage;
/** @ghidraAddress USA: 0x8016a568 */
extern s32 g_nInitializeSessionMessage;
/** @ghidraAddress USA: 0x801771a8 */
extern s32 g_nUpdateMessage;
/** @ghidraAddress USA: 0x8016a558 */
extern s32 g_nUpdateRaceAndMarkActiveMessage;
/** @ghidraAddress USA: 0x8016a548 */
extern s32 g_nRenderMessage;
/** @ghidraAddress USA: 0x80168a80 */
extern s32 g_nControllerReadCompleteMessage;
/** @ghidraAddress USA: 0x80175570 */
extern s32 g_nControllerBusAvailableMessage;
/** @ghidraAddress USA: 0x8016a638 */
extern s32 g_nControllerReadRequestMessage;
/** @ghidraAddress USA: 0x801771c0 */
extern s32 g_nGraphicsFrameAvailableMessage;
/** @ghidraAddress USA: 0x801775b0 */
extern u32 g_dwSpCompleteMessage;
/** @ghidraAddress USA: 0x80177280 */
extern s32 g_nExportScreenshotMessage;

/** @ghidraAddress USA: 0x800662e0 */
void InitializeDefaultGameSettings(void);
/** Reset the work-heap cursor to its saved base, or the default heap before one is saved.
 * @ghidraAddress USA: 0x8004d344
 */
void ResetWorkHeap(void);
/** @ghidraAddress USA: 0x80058890 */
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
/** Draw matching top and bottom fill rectangles over the active framebuffer.
 * Clamp the extent to half the screen and the red fill component to zero;
 * negative extents and overflow of the RGBA5551 conversion follow the ROM.
 * @param amount Fraction of screen closure supplied by the scheduler.
 * @pre The full-viewport setup list and display-list cursor are valid.
 * @ghidraAddress USA: 0x80051aa4
 */
void RenderTopBottomScreenWipe(f32 amount);
/**
 * @stub
 * @ghidraAddress USA: 0x80053978
 */
void RunGameTaskScheduler(void *argument);

#endif
