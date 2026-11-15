#ifndef XG1_OS_H
#define XG1_OS_H

#include "ultratypes.h"

typedef s32 OSPri;
typedef s32 OSId;
typedef u64 OSTime;

#define OS_PRIORITY_VIMGR 254
#define OS_PRIORITY_PIMGR 150
#define OS_PRIORITY_IDLE 0
#define OS_TV_PAL 0
#define OS_TV_NTSC 1
#define OS_TV_MPAL 2

/** @ghidraAddress USA: 0x80000300 */
extern u32 g_dwTvSystem;

/** @ghidraAddress USA: 0x8007fed0 */
u32 osVirtualToPhysical(void *virtualAddress);

/** @ghidraAddress USA: 0x80089090 */
s32 osAiSetNextBuffer(void *buffer, u32 size);

/** Translate a mapped virtual address through the R4300 TLB.
 * Preserve EntryHi across the probe and return the physical address only when
 * the selected even or odd entry is valid.
 * @param virtualAddress Address to translate.
 * @return Physical address, or 0xffffffff when no valid mapping exists.
 * @ghidraAddress USA: 0x8007ff50
 */
u32 __osProbeTLB(void *virtualAddress);

typedef union {
    struct {
        f32 f_odd;
        f32 f_even;
    } f;
    f64 d;
} __OSfp;

typedef struct {
    u64 at;
    u64 v0;
    u64 v1;
    u64 a0;
    u64 a1;
    u64 a2;
    u64 a3;
    u64 t0;
    u64 t1;
    u64 t2;
    u64 t3;
    u64 t4;
    u64 t5;
    u64 t6;
    u64 t7;
    u64 s0;
    u64 s1;
    u64 s2;
    u64 s3;
    u64 s4;
    u64 s5;
    u64 s6;
    u64 s7;
    u64 t8;
    u64 t9;
    u64 gp;
    u64 sp;
    u64 s8;
    u64 ra;
    u64 lo;
    u64 hi;
    u32 sr;
    u32 pc;
    u32 cause;
    u32 badvaddr;
    u32 rcp;
    u32 fpcsr;
    __OSfp fp0;
    __OSfp fp2;
    __OSfp fp4;
    __OSfp fp6;
    __OSfp fp8;
    __OSfp fp10;
    __OSfp fp12;
    __OSfp fp14;
    __OSfp fp16;
    __OSfp fp18;
    __OSfp fp20;
    __OSfp fp22;
    __OSfp fp24;
    __OSfp fp26;
    __OSfp fp28;
    __OSfp fp30;
} __OSThreadContext;

typedef struct OSThread {
    struct OSThread *next;
    OSPri priority;
    struct OSThread **queue;
    struct OSThread *tlnext;
    u16 state;
    u16 flags;
    OSId id;
    s32 fp;
    __OSThreadContext context;
} OSThread;

#define OS_STATE_STOPPED 1
#define OS_STATE_RUNNABLE 2
/** A thread blocked on a message or scheduler queue. */
#define OS_STATE_WAITING 8

typedef struct {
    OSThread *next;
    OSPri priority;
} OSThreadQueueTail;

typedef struct OSMesgQueue OSMesgQueue;

typedef void *OSMesg;
typedef u32 OSEvent;

struct OSMesgQueue {
    OSThread *mtQueue;
    OSThread *fullQueue;
    s32 validCount;
    s32 first;
    s32 msgCount;
    OSMesg *msg;
};

/** OS timer linked into the delta-ordered timer queue. */
typedef struct OSTimer {
    struct OSTimer *next; /*!< Next timer, or the list sentinel. */
    struct OSTimer *prev; /*!< Previous timer, or the list sentinel. */
    OSTime interval;      /*!< Repeat interval in counter ticks; zero selects a one-shot timer. */
    OSTime value;         /*!< Ticks remaining after the preceding timer expires. */
    OSMesgQueue *mq;      /*!< Queue receiving the expiration message. */
    OSMesg msg;           /*!< Message posted when the timer expires. */
} OSTimer;

/** @ghidraAddress USA: 0x8008ac50 */
s32 osSetTimer(
    OSTimer *timer, OSTime countdown, OSTime interval, OSMesgQueue *queue, OSMesg message);

/** Insert a timer into the delta-ordered OS timer queue under interrupt exclusion.
 * Subtract earlier timer delays from the inserted timer and the inserted delay from its successor.
 * @param timer Initialised timer whose value is its delay from the current time.
 * @return The timer's delay after insertion, relative to its predecessor.
 * @pre The timer is not linked into another queue; timer services are initialised.
 * @ghidraAddress USA: 0x8007fd38
 */
OSTime __osInsertTimer(OSTimer *timer);

/** Circular timer-list sentinel; the first timer is its next member.
 * @ghidraAddress USA: 0x8009a618
 */
extern OSTimer *g_pTimerListSentinel;

/** @ghidraAddress USA: 0x8015f634 */
extern u32 g_dwViRetraceCounter;

/** @ghidraAddress USA: 0x8007fac0 */
void __osTimerServicesInit(void);

/** Advance the delta-ordered timer queue after a CPU counter interrupt.
 * Read the counter once per due timer and subtract elapsed cycles from the head delay.
 * A head that has not expired is rearmed; an expired timer is removed, optionally sends
 * its message without blocking, and is reinserted when periodic. An empty queue clears
 * the timer compare register and saved counter.
 * @pre Timer services are initialised and queue links are valid. Message queues receiving
 * expiration events have capacity or may reject the nonblocking send.
 * @ghidraAddress USA: 0x8007fb4c
 */
void __osTimerInterrupt(void);

typedef struct __OSEventState {
    OSMesgQueue *messageQueue;
    OSMesg message;
} __OSEventState;

/** @ghidraAddress USA: 0x8015f588 */
extern __OSEventState g_adOsEventStates[];

/** @ghidraAddress USA: 0x8007f7e0 */
void osSetEventMesg(OSEvent event, OSMesgQueue *queue, OSMesg message);

/** Signal-processor task completion event. */
#define OS_EVENT_SP 4
/** Video-interface retrace event. */
#define OS_EVENT_VI 7
/** CPU counter/timer interrupt event. */
#define OS_EVENT_COUNTER 3
/** Serial-interface DMA completion event. */
#define OS_EVENT_SI 5
/** Audio-interface DMA completion event. */
#define OS_EVENT_AI 6
/** Peripheral-interface DMA completion event. */
#define OS_EVENT_PI 8
/** Display-processor task completion event. */
#define OS_EVENT_DP 9
/** Reset warning delivered before the nonmaskable interrupt. */
#define OS_EVENT_PRENMI 14

/** @ghidraAddress USA: 0x80090f9c */
void __osLeoResume(void);

/** @ghidraAddress USA: 0x8009a5f8 */
extern OSThreadQueueTail g_adOsThreadTail;

/** Initialise the retail OS before creating threads or starting device managers.
 * Enable the FPU with flush-to-zero and invalid-operation exceptions, acknowledge the PIF,
 * install and synchronise four exception vectors, and map the debugger TLB page. Derive the
 * count-register clock from the cartridge word when nonzero after masking its low four bits, then
 * scale the unsigned 64-bit clock by three quarters. Clear application NMI storage on a cold boot
 * and select the PAL, MPAL, or default NTSC video clock from the boot television identifier.
 * @pre Called once in kernel mode with boot globals and SDK storage initialised. Raw PIF I/O
 * eventually succeeds; the routine retries without a timeout. The cartridge-read status is
 * ignored, and a failed read that preserves its output uses the initial zero clock word.
 * @ghidraAddress USA: 0x8007f230
 */
void osInitialize(void);

/**
 * Initialise a stopped thread and link it into the active-thread list.
 * The initial stack pointer reserves one argument frame, and interrupts are disabled while the
 * thread joins the active list.
 * @param thread Writable thread object.
 * @param id Thread identifier.
 * @param entry Function invoked when the thread starts.
 * @param argument Initial argument passed to entry.
 * @param stack Top of the thread stack.
 * @param priority Scheduler priority.
 * @pre The thread object and stack are valid, and the OS active-thread list is initialised.
 * @ghidraAddress USA: 0x8007e550
 */
void osCreateThread(
    OSThread *thread, OSId id, void (*entry)(void *), void *argument, void *stack, OSPri priority);

/** Cleanup return address installed in newly created thread contexts.
 * @ghidraAddress USA: 0x8007efa0
 */
void __osCleanupThread(void);

/** Resume a stopped or waiting thread and yield if it outranks the running thread.
 * A stopped thread queued elsewhere wakes the head of that queue after joining it.
 * Interrupts are restored after scheduling, including when dispatch starts a thread.
 * @param thread Thread to start; its state and queue determine the scheduler path.
 * @pre The thread and scheduler queues are initialised; a runnable queue head exists
 * when comparing priorities with a running thread.
 * @ghidraAddress USA: 0x8007f930
 */
void osStartThread(OSThread *thread);

/** @ghidraAddress USA: 0x8007e520 */
void osCreateMesgQueue(OSMesgQueue *queue, OSMesg *messages, s32 count);

#define OS_MESG_NOBLOCK 0
#define OS_MESG_BLOCK 1

/** Insert a message at the front of a circular queue, waiting for space when requested.
 * A blocked sender joins the full queue; a successful insertion starts one waiting receiver.
 * @param queue Initialised message queue with a positive capacity and valid storage.
 * @param message Message value to insert.
 * @param flags OS_MESG_BLOCK waits for space; all other values return on a full queue.
 * @return Zero after insertion, or minus one when a full queue cannot block.
 * @pre The scheduler and queue sentinel threads are initialised. The queue has a
 * positive msgCount whenever space is available for the modulo operation.
 * @ghidraAddress USA: 0x80091890
 */
s32 osJamMesg(OSMesgQueue *queue, OSMesg message, s32 flags);

#define OS_MESG_PRI_NORMAL 0
#define OS_READ 0
#define OS_WRITE 1

#define OS_IM_NONE 1U

/** Set the enabled CPU and RCP interrupt sources under the global interrupt policy.
 * @param mask Combined CPU and RCP interrupt mask to install.
 * @return The previous combined CPU and RCP interrupt mask.
 * @ghidraAddress USA: 0x8007eff0
 */
u32 osSetIntMask(u32 mask);

/** Global CPU and RCP interrupt policy mask, initially 0x003fff01.
 * Bit zero enables global interrupts, bits eight through fifteen select CPU interrupt
 * sources, and bits sixteen through twenty-one select the six RCP interrupt sources.
 * Context switching intersects a thread's interrupt masks with this policy. The global
 * mask helpers modify the policy under interrupt exclusion; osInitialize preserves it.
 * @ghidraAddress USA: 0x8009a5e8
 */
extern u32 g_dwOsGlobalInterruptMask;

/** Disable CPU interrupts using the primary SDK implementation.
 * @return The previous interrupt-enable bit.
 * @ghidraAddress USA: 0x800750d0
 */
u32 __osDisableInt(void);

/** Restore the previous interrupt-enable bit using the primary SDK implementation.
 * @param mask The bit returned by __osDisableInt.
 * @ghidraAddress USA: 0x80075108
 */
void __osRestoreInt(u32 mask);

/** Disable CPU interrupts using the second embedded SDK implementation.
 * @return The previous interrupt-enable bit.
 * @ghidraAddress USA: 0x8007efb0
 */
u32 __osDisableInt_8007EFB0(void);

/** Restore the previous interrupt-enable bit using the second embedded SDK implementation.
 * @param mask The bit returned by __osDisableInt_8007EFB0.
 * @ghidraAddress USA: 0x8007efd0
 */
void __osRestoreInt_8007EFD0(u32 mask);

/** Read the CPU Count register used by the SDK timer service.
 * @return Current CP0 Count value.
 * @ghidraAddress USA: 0x8007f220
 */
u32 osGetCount(void);

/** @ghidraAddress USA: 0x8007f190 */
OSTime osGetTime(void);

/** @ghidraAddress USA: 0x8015f628 */
extern OSTime g_qwOsCurrentTime;

/** @ghidraAddress USA: 0x8015f630 */
extern u32 g_dwOsBaseCounter;

/** Set the CPU Compare register used to schedule the next timer interrupt.
 * @param value New CP0 Compare value.
 * @ghidraAddress USA: 0x8007fec0
 */
void __osSetCompare(u32 value);

/** @ghidraAddress USA: 0x8015f638 */
extern u32 g_dwOsTimerCounter;

/** @ghidraAddress USA: 0x8007fcc4 */
void __osSetTimerIntr(OSTime delay);

/** @ghidraAddress USA: 0x80091580 */
void __osSetGlobalIntMask(u32 mask);

/** @ghidraAddress USA: 0x80091520 */
void __osResetGlobalIntMask(u32 mask);

/** Yield the running thread to the scheduler while preserving its interrupt mask.
 * The thread becomes runnable and rejoins the run queue before dispatch.
 * @pre Called from a running OS thread.
 * @ghidraAddress USA: 0x800915d0
 */
void osYieldThread(void);

/** Receive the oldest message from a queue under interrupt exclusion.
 * A blocking receive sleeps the running thread while the queue is empty.
 * After removal, wake one sender waiting for space and restore interrupts.
 * @param queue Initialised message queue with a positive capacity when nonempty.
 * @param message Optional pointer receiving the dequeued message.
 * @param flags OS_MESG_NOBLOCK returns minus one when empty; other values block.
 * @return Zero after removal, or minus one for an empty nonblocking queue.
 * @pre The scheduler, queue sentinel threads, and message storage are initialised.
 * @ghidraAddress USA: 0x8007f550
 */
s32 osRecvMesg(OSMesgQueue *queue, OSMesg *message, s32 flags);

/** @ghidraAddress USA: 0x801608b0 */
extern OSMesgQueue g_siAccessQueue;

/** @ghidraAddress USA: 0x801608a8 */
extern OSMesg g_pSiAccessTokenMessage;

/** @ghidraAddress USA: 0x80162eb0 */
extern OSMesgQueue g_adPiAccessQueue;

/** @ghidraAddress USA: 0x80162ea8 */
extern OSMesg g_pPiAccessTokenMessage;

/** Insert a message at the back of a circular queue, waiting for space when requested.
 * A blocked sender joins the full queue; a successful insertion starts one waiting receiver.
 * @param queue Initialised message queue with a positive capacity and valid storage.
 * @param message Message value to insert.
 * @param flags OS_MESG_BLOCK waits for space; all other values return on a full queue.
 * @return Zero after insertion, or minus one when a full queue cannot block.
 * @pre The scheduler and queue sentinel threads are initialised. The queue has a
 * positive msgCount whenever space is available for the modulo operation.
 * @ghidraAddress USA: 0x8007f690
 */
s32 osSendMesg(OSMesgQueue *queue, OSMesg message, s32 flags);

/** PI device handle with timing parameters and disk transfer state. */
typedef struct OSPiHandle OSPiHandle;

/** Disk block DMA addresses and error-correction results for one transfer block. */
typedef struct {
    u32 errStatus;      /*!< Disk transfer result or intermediate buffer-manager status. */
    void *dramAddr;     /*!< Current data-sector buffer, advanced by sectorSize during transfers. */
    void *C2Addr;       /*!< Aligned C2 correction buffer used after the block data sectors. */
    u32 sectorSize;     /*!< Bytes per sector in data and C2 DMA requests. */
    u32 C1ErrNum;       /*!< Number of recorded C1 errors, possibly exceeding the array capacity. */
    u32 C1ErrSector[4]; /*!< Sector positions for the first four recorded C1 errors. */
} __OSBlockInfo;

/** Disk buffer-manager command and two-block transfer state shared with the interrupt handler. */
typedef struct {
    u32 cmdType;            /*!< Read, write, or completed command state. */
    u16 transferMode;       /*!< Disk block, two-block track, or individual-sector transfer mode. */
    u16 blockNum;           /*!< Active block index, zero or one. */
    s32 sectorNum;          /*!< Current sector position; minus one precedes the first sector. */
    u32 devAddr;            /*!< Device address for the active disk transfer. */
    u32 bmCtlShadow;        /*!< Saved buffer-manager control bits combined with command bits. */
    u32 seqCtlShadow;       /*!< Saved disk sequencer control register. */
    __OSBlockInfo block[2]; /*!< Data and correction results for the two possible track blocks. */
} __OSTranxInfo;

/** Linked PI device descriptor with bus timing and disk-specific transfer storage. */
struct OSPiHandle {
    OSPiHandle *next; /*!< Next registered PI device handle. */
    u8 type;          /*!< PI device type, including cartridge ROM and disk hardware. */
    u8 latency;       /*!< PI latency register value. */
    u8 pageSize;      /*!< PI page-size register value. */
    u8 relDuration;   /*!< PI release-duration register value. */
    u8 pulse;         /*!< PI pulse-width register value. */
    u8 domain;        /*!< PI timing domain selector. */
    u32 baseAddress;  /*!< Physical device base combined with request device addresses. */
    u32 speed;        /*!< Device transfer speed parameter. */
    __OSTranxInfo
        transferInfo; /*!< Disk transfer state shared by manager and interrupt routines. */
};

/** @ghidraAddress USA: 0x80161da8 */
extern OSPiHandle g_piCartridgeHandle;

/** @ghidraAddress USA: 0x8009b7f4 */
extern OSPiHandle *g_pRegisteredPiHandleList;

/** Common header for device-manager requests and completion notification. */
typedef struct {
    u16 type;                 /*!< Request type used by device-manager dispatch. */
    u8 priority;              /*!< Normal or high message priority. */
    u8 status;                /*!< Request status byte preserved by the PI manager. */
    OSMesgQueue *returnQueue; /*!< Queue receiving the request pointer on completion. */
} OSIoMesgHdr;

/** PI DMA request with optional handle-based device selection. */
typedef struct {
    OSIoMesgHdr header;   /*!< Dispatch type, priority, status, and completion queue. */
    void *dramAddress;    /*!< RDRAM source or destination for ordinary DMA. */
    u32 deviceAddress;    /*!< Device address passed to the selected DMA callback. */
    u32 size;             /*!< Transfer length in bytes. */
    OSPiHandle *piHandle; /*!< Optional PI device handle; disk requests require this handle. */
} OSIoMesg;

/** Queue an ordinary PI DMA request through the active device manager.
 * Set the request type from the direction, copy the transfer addresses, length, priority and
 * completion queue into the message, and clear its optional PI handle. High-priority requests
 * are inserted at the front of the command queue; other requests go to its back. Both sends are
 * nonblocking. An inactive manager leaves the message untouched and returns minus one.
 * @param message Writable DMA request record retained until the manager completes it.
 * @param priority One for front-of-queue dispatch; other values use normal queue order.
 * @param direction OS_READ for device-to-RDRAM transfer; other values select write.
 * @param deviceAddress Address on the PI device.
 * @param dramAddress RDRAM transfer buffer.
 * @param size Number of bytes to transfer.
 * @param returnQueue Optional completion-message queue stored in the request.
 * @return Minus one when the PI manager is inactive; otherwise the nonblocking queue-send status.
 * @pre The PI manager and its command queue are initialised when active. The message and transfer
 * buffer remain valid until the asynchronous DMA completes.
 * @ghidraAddress USA: 0x80091780
 */
s32 osPiStartDma(OSIoMesg *message,
                 s32 priority,
                 s32 direction,
                 u32 deviceAddress,
                 void *dramAddress,
                 u32 size,
                 OSMesgQueue *returnQueue);

/** Invalidate data-cache lines covering an address range.
 * Write back the first and last line when the range does not cover them in full.
 * Ranges at least as large as the cache invalidate every indexed line.
 * @param address Start of the range.
 * @param size Number of bytes; nonpositive values leave the cache unchanged.
 * @ghidraAddress USA: 0x8007e2e0
 */
void osInvalDCache(void *address, s32 size);

/** Write back data-cache lines covering an address range.
 * Ranges at least as large as the cache write back every indexed line.
 * @param address Start of the range.
 * @param size Number of bytes; nonpositive values leave the cache unchanged.
 * @ghidraAddress USA: 0x8007e470
 */
void osWritebackDCache(void *address, s32 size);

/** Device-manager thread, queues, and raw DMA entry points. */
typedef struct {
    s32 active;                /*!< Nonzero after the manager has been initialised. */
    OSThread *thread;          /*!< Thread running the device manager. */
    OSMesgQueue *commandQueue; /*!< Queue of OSIoMesg request pointers. */
    OSMesgQueue *eventQueue;   /*!< Queue receiving hardware completion events. */
    OSMesgQueue *accessQueue;  /*!< Single-token queue serialising device access. */
    s32 (*dma)(s32 direction,
               u32 deviceAddress,
               void *dramAddress,
               u32 size); /*!< Default-device DMA start; zero requests event-based completion. */
    s32 (*extendedDma)(OSPiHandle *handle,
                       s32 direction,
                       u32 deviceAddress,
                       void *dramAddress,
                       u32 size); /*!< Handle-based DMA start; zero requests event completion. */
} OSDevMgr;

/** @ghidraAddress USA: 0x8009b7d8 */
extern OSDevMgr g_adPiDeviceManager;

/** @ghidraAddress USA: 0x800919e0 */
OSMesgQueue *osPiGetCmdQueue(void);

/** @ghidraAddress USA: 0x8009a608 */
extern OSThread *g_pOsRunningThread;

/** @ghidraAddress USA: 0x8009a604 */
extern OSThread *g_pOsActiveThreadList;

/** @ghidraAddress USA: 0x8007f090 */
void osDestroyThread(OSThread *thread);

/** @ghidraAddress USA: 0x8007ee24 */
void __osDispatchThread(void);

/** @ghidraAddress USA: 0x8009a600 */
extern OSThread *g_pOsRunQueue;

/** @ghidraAddress USA: 0x8007edcc */
void __osEnqueueThread(OSThread **queue, OSThread *thread);

/** @ghidraAddress USA: 0x8007ee14 */
OSThread *__osPopThread(OSThread **queue);

/** @ghidraAddress USA: 0x8007eccc */
void __osEnqueueAndYield(OSThread **queue);

/** @ghidraAddress USA: 0x8007fa80 */
void __osDequeueThread(OSThread **queue, OSThread *thread);

/** @ghidraAddress USA: 0x80089980 */
s32 osGetThreadPri(OSThread *thread);

/** @ghidraAddress USA: 0x8007f850 */
void osSetThreadPri(OSThread *thread, OSPri priority);

#endif
