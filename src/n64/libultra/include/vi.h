#ifndef XG1_VI_H
#define XG1_VI_H

/**
 * @file
 * The SDK video-interface manager: its thread, queues, and contexts, the video mode records,
 * and the routines that set the mode, scale, frame buffer, and retrace events.
 */

#include "os.h"

/** VI-manager event message types delivered by the hardware event dispatcher. */
enum {
    VI_MANAGER_RETRACE_MESSAGE = 13, /*!< Vertical retrace interrupt message. */
    VI_MANAGER_TIMER_MESSAGE = 14    /*!< Counter/timer interrupt message. */
};

/** VI manager startup constants recovered from its thread and queue setup. */
enum {
    VI_MANAGER_EVENT_MESSAGE_CAPACITY = 5, /*!< Number of pending VI or counter messages. */
    VI_MANAGER_THREAD_ID = 0,              /*!< Thread identifier passed to osCreateThread. */
    VI_MANAGER_THREAD_STACK_BYTES = 4096,  /*!< Allocated VI manager thread stack size. */
    VI_MANAGER_PRIORITY_UNCHANGED = -1     /*!< No previous priority to restore. */
};

/** VI manager state used by the retrace thread.
 * @ghidraAddress USA: 0x8009a918
 */
extern OSDevMgr g_adViDeviceManager;

/** Queue receiving retrace and counter events.
 * @ghidraAddress USA: 0x80160838
 */
extern OSMesgQueue g_adViManagerEventQueue;

/** Five slots backing the VI manager event queue.
 * @ghidraAddress USA: 0x80160850
 */
extern OSMesg g_apViManagerEventMessages[VI_MANAGER_EVENT_MESSAGE_CAPACITY];

/** Retrace event delivered to the VI manager thread.
 * @ghidraAddress USA: 0x80160868
 */
extern OSIoMesg g_adViRetraceEventMessage;

/** Counter event delivered to the VI manager thread.
 * @ghidraAddress USA: 0x80160880
 */
extern OSIoMesg g_adViCounterEventMessage;

/** Thread running the VI manager event loop.
 * @ghidraAddress USA: 0x8015f688
 */
extern OSThread g_adViManagerThread;

/** Four-KiB stack for the VI manager thread.
 * @ghidraAddress USA: 0x8015f838
 */
extern u8 g_abViManagerThreadStack[VI_MANAGER_THREAD_STACK_BYTES];

/** Initialise the two VI contexts and initial video mode.
 * Select the default mode for the TV system, wait for a safe scanline,
 * then clear the VI control register and swap the prepared context.
 * @pre The VI register block is accessible and the video modes are initialised.
 * @ghidraAddress USA: 0x800899a0
 */
void __osViInit(void);

/** Remaining retraces before the current VI context event is sent.
 * @ghidraAddress USA: 0x80160898
 */
extern u16 g_wViRetracesUntilNotification;

/** Run the VI manager thread, dispatching retrace and timer events indefinitely.
 * On each retrace, swap contexts, notify a registered client at its interval, advance the
 * global retrace counter, and accumulate elapsed counter ticks into system time. A zero
 * initial notification interval becomes one; later context intervals are copied directly.
 * @param manager Initialised VI device manager whose event queue receives event messages.
 * @pre VI contexts, event routing, timer services, and the manager queue are initialised.
 * The queue supplies valid OSIoMesg pointers and calls never overlap another VI manager.
 * @ghidraAddress USA: 0x800897a8
 */
void viMgrMain(OSDevMgr *manager);

/** Common VI register values shared by both interlaced fields. */
typedef struct {
    u32 ctrl;     /*!< Control bits selecting pixel format and filtering. */
    u32 width;    /*!< Frame-buffer width in pixels. */
    u32 burst;    /*!< Packed horizontal colour-burst timing. */
    u32 vSync;    /*!< Number of half-lines per field. */
    u32 hSync;    /*!< Packed horizontal line timing. */
    u32 leap;     /*!< Alternating horizontal line lengths. */
    u32 hStart;   /*!< Packed horizontal active-video start and end. */
    u32 xScale;   /*!< Horizontal 2.10 scale and upper subpixel-offset bits. */
    u32 vCurrent; /*!< Mode's current-line register value. */
} OSViCommonRegs;

/** VI register values selected by the current field's low line-counter bit. */
typedef struct {
    u32 origin; /*!< Byte offset added to the physical frame-buffer address. */
    u32 yScale; /*!< Vertical 2.10 scale and upper subpixel-offset bits. */
    u32 vStart; /*!< Packed vertical active-video start and end. */
    u32 vBurst; /*!< Packed vertical colour-burst timing. */
    u32 vIntr;  /*!< Half-line at which the retrace interrupt is generated. */
} OSViFieldRegs;

/** Complete 80-byte N64 video mode; native alignment follows the type byte. */
typedef struct OSViMode {
    u8 type;                  /*!< SDK video-mode identifier. */
    OSViCommonRegs comRegs;   /*!< Common timing and horizontal-scale values. */
    OSViFieldRegs fldRegs[2]; /*!< Even- and odd-field register values. */
} OSViMode;

/** Software scaling state and the complete packed register value. */
typedef struct {
    f32 factor;        /*!< Multiplier applied to the mode's nominal scale. */
    u16 offset;        /*!< Subpixel offset; fade mode uses its low ten bits. */
    u32 registerValue; /*!< Packed scale register written at the next context swap. */
} OSViScale;

/** Complete 48-byte VI context, copied to the next context after every swap. */
typedef struct OSViContext {
    u16 state;               /*!< VI_STATE_* pending changes and display overrides. */
    u16 retraceCount;        /*!< Retrace interval between registered event messages. */
    void *frameBuffer;       /*!< Virtual address of the frame buffer to display. */
    OSViMode *mode;          /*!< Mode supplying common and per-field register values. */
    u32 control;             /*!< VI control value after special-feature adjustments. */
    OSMesgQueue *eventQueue; /*!< Optional queue receiving retrace event messages. */
    OSMesg eventMessage;     /*!< Message sent to the registered event queue. */
    OSViScale xScale;        /*!< Pending horizontal scaling state. */
    OSViScale yScale;        /*!< Pending vertical scaling and fade state. */
} OSViContext;

/** Two 48-byte contexts cleared before VI startup.
 * @ghidraAddress USA: 0x8009a938
 */
extern OSViContext g_adViContexts[2];

/** The next context supplies a newly selected mode. */
#define VI_STATE_MODE_UPDATED 0x0001
/** Preserve a caller-supplied horizontal scale and add the mode's upper bits. */
#define VI_STATE_XSCALE_UPDATED 0x0002
/** Multiply the selected field's nominal vertical scale by yScale.factor. */
#define VI_STATE_YSCALE_UPDATED 0x0004
/** Special-feature changes have updated the pending VI control word. */
#define VI_STATE_CTRL_UPDATED 0x0008
/** The next context supplies a newly selected frame buffer. */
#define VI_STATE_BUFFER_UPDATED 0x0010
/** Disable active horizontal video by writing a zero horizontal start/end word. */
#define VI_STATE_BLACK 0x0020
/** Repeat the first line by zeroing vertical scale and using the frame-buffer base. */
#define VI_STATE_REPEATLINE 0x0040
/** Override vertical scale with the subpixel offset and use the frame-buffer base. */
#define VI_STATE_FADE 0x0080

/** Special-feature request that enables gamma correction. */
#define OS_VI_GAMMA_ON 0x0001
/** Special-feature request that disables gamma correction. */
#define OS_VI_GAMMA_OFF 0x0002
/** Special-feature request that enables gamma dithering. */
#define OS_VI_GAMMA_DITHER_ON 0x0004
/** Special-feature request that disables gamma dithering. */
#define OS_VI_GAMMA_DITHER_OFF 0x0008
/** Special-feature request that enables divot removal. */
#define OS_VI_DIVOT_ON 0x0010
/** Special-feature request that disables divot removal. */
#define OS_VI_DIVOT_OFF 0x0020
/** Special-feature request that enables the VI dither filter. */
#define OS_VI_DITHER_FILTER_ON 0x0040
/** Special-feature request that disables the VI dither filter. */
#define OS_VI_DITHER_FILTER_OFF 0x0080

/** Control-register bit enabling gamma dithering. */
#define VI_CTRL_GAMMA_DITHER_ON 0x00004
/** Control-register bit enabling gamma correction. */
#define VI_CTRL_GAMMA_ON 0x00008
/** Control-register bit enabling divot removal. */
#define VI_CTRL_DIVOT_ON 0x00010
/** Control-register bits selecting antialiasing mode. */
#define VI_CTRL_ANTIALIAS_MASK 0x00300
/** Control-register bit enabling dither filtering. */
#define VI_CTRL_DITHER_FILTER_ON 0x10000

/** Initial NTSC mode used by VI startup. @ghidraAddress USA: 0x8009aa48 */
extern OSViMode g_adViNtscBootstrapMode;

/** Initial PAL mode used by VI startup. @ghidraAddress USA: 0x8009aea8 */
extern OSViMode g_adViPalBootstrapMode;

/** Initial MPAL mode used by VI startup. @ghidraAddress USA: 0x8009b308 */
extern OSViMode g_adViMpalBootstrapMode;

/** Default NTSC low-resolution mode used at VI startup.
 * @ghidraAddress USA: 0x8009b6e8
 */
extern OSViMode g_adViNtscLan1Mode;
/** Default PAL low-resolution mode used at VI startup.
 * @ghidraAddress USA: 0x8009b738
 */
extern OSViMode g_adViPalLan1Mode;
/** Default MPAL low-resolution mode used at VI startup.
 * @ghidraAddress USA: 0x8009b788
 */
extern OSViMode g_adViMpalLan1Mode;

/** Currently displayed context. @ghidraAddress USA: 0x8009a998 */
extern OSViContext *g_pCurrentVideoContext;

/** Pending context, copied from the displayed context after swapping.
 * @ghidraAddress USA: 0x8009a99c
 */
extern OSViContext *g_pViNextContext;

/** Start the VI manager and its retrace-event service.
 * @param priority Scheduler priority of the VI manager thread.
 * @pre Thread and event services are available.
 * @ghidraAddress USA: 0x80089620
 */
void osCreateViManager(OSPri priority);

/** Adjust pending VI filtering and gamma control bits.
 * @param features SDK special-feature request bits.
 * @pre The pending context and its mode are initialised.
 * @ghidraAddress USA: 0x80089bd0
 */
void osViSetSpecialFeatures(u32 features);

/** Return the currently displayed VI context.
 * @return Current context pointer; the caller does not acquire synchronisation.
 * @ghidraAddress USA: 0x80089ae0
 */
OSViContext *__osViGetCurrentContext(void);

/** Register a retrace event on the pending context while interrupts are disabled.
 * @param queue Message queue receiving retrace notifications, or null to disable them.
 * @param message Message value passed to the queue.
 * @param retraceCount Retrace interval, narrowed to sixteen bits.
 * @pre VI manager and pending context are initialised.
 * @ghidraAddress USA: 0x80089af0
 */
void osViSetEvent(OSMesgQueue *queue, OSMesg message, u32 retraceCount);

/** Select a pending video mode and its control word while interrupts are disabled.
 * @param mode Readable complete video mode retained until the next mode change.
 * @pre The pending context is initialised.
 * @ghidraAddress USA: 0x80089b60
 */
void osViSetMode(OSViMode *mode);

/** Set the pending vertical scale multiplier while interrupts are disabled.
 * @param scale Multiplier applied to the mode's nominal vertical scale at the next swap.
 * @pre Pending context is initialised; the scaled result fits the VI register representation.
 * @ghidraAddress USA: 0x80089ec0
 */
void osViSetYScale(f32 scale);

/** Set the pending horizontal scale multiplier and packed scale value.
 * @param scale Multiplier applied to the mode's nominal horizontal scale.
 * @pre Pending context and mode are initialised; the result fits the VI scale representation.
 * @ghidraAddress USA: 0x80089d90
 */
void osViSetXScale(f32 scale);

/** Queue a frame-buffer address while interrupts are disabled.
 * @param frameBuffer Frame-buffer virtual address, valid for the selected video mode.
 * @pre The pending context is initialised.
 * @ghidraAddress USA: 0x80089f20
 */
void osViSwapBuffer(void *frameBuffer);

/** Enable or disable pending horizontal-video blanking while interrupts are disabled.
 * @param active Nonzero blanks the display at the next context swap.
 * @pre The pending context is initialised.
 * @ghidraAddress USA: 0x8008a2d0
 */
void osViBlack(u8 active);

/**
 * Apply the pending context to VI hardware, then swap and copy the context records.
 * Select the field from the current-line register's low bit. Apply pending horizontal and
 * vertical scales, then black, repeat-line, and fade overrides in that order. Fade wins over
 * repeat-line when both are set. Write all thirteen VI registers in SDK order, with control
 * last. Make the pending context current and copy all 48 bytes to the previous context.
 * @pre Both contexts and the pending mode are valid. The caller serialises context updates.
 * Frame-buffer translation is valid. Vertical scaling uses the original unsigned float
 * conversion, including its out-of-range sentinel behaviour.
 * @ghidraAddress USA: 0x80089f70
 */
void __osViSwapContext(void);

#endif
