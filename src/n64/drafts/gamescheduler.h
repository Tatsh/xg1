#ifndef XG1_GAMESCHEDULER_DRAFT_H
#define XG1_GAMESCHEDULER_DRAFT_H

#include "controller.h"
#include "gameevent.h"
#include "memory.h"
#include "raceworker.h"
#include "resource.h"
#include "vi.h"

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
    SCHEDULER_SCREENSHOT_READY_PHASE = 4,
    SCHEDULER_BLACKOUT_RETRACE = 24,
    SCHEDULER_SHUTDOWN_MUSIC_FADE = 15,
    SCHEDULER_FILL_COLOR_HALFWORD_REPEAT = 0x10001
};

/** @ghidraAddress USA: 0x80000400 */
extern u16 g_awRaceFramebuffer0[];
/** @ghidraAddress USA: 0x80025c00 */
extern u16 g_awRaceFramebuffer1[];
/** @ghidraAddress USA: 0x803da400 */
extern u16 g_awRaceDepthBuffer[];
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
/** @ghidraAddress USA: 0x8004d344 */
void ResetWorkHeap(void);
/** @ghidraAddress USA: 0x80058890 */
void InitializeGameAudioRuntime(void);
/** @ghidraAddress USA: 0x800619e8 */
void LoadAndRelocateFontDatabase(void);
/** @ghidraAddress USA: 0x8006da40 */
void BeginRaceGraphicsFrame(RaceWorkerGraphicsFrameCandidate *frame, s32 unused);
/** @ghidraAddress USA: 0x8006f170 */
void FinishMenuDisplayList(void);
/** @ghidraAddress USA: 0x80070ed4 */
void StartControllerPakWorkerThread(OSMesgQueue *replyQueue);
/** @ghidraAddress USA: 0x80058d7c */
s32 SubmitAudioFrameAndRecycleDma(s32 unused);
/** @ghidraAddress USA: 0x80058f58 */
void BuildNextAudioFrameTask(void);
/** @ghidraAddress USA: 0x8006d93c */
OSTask *SubmitGraphicsTaskWithByteCount(RaceWorkerGraphicsFrameCandidate *frame, s32 byteCount);
/** @ghidraAddress USA: 0x80051aa4 */
void RenderTopBottomScreenWipe(f32 amount);
/** @ghidraAddress USA: 0x80100560 */
void UpdateLensFlareOcclusionFromDepthBuffer(u16 *depthBuffer);
/**
 * @stub
 * @ghidraAddress USA: 0x80053978
 */
void RunGameTaskScheduler(void *argument);

#endif
