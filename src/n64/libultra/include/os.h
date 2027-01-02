#ifndef XG1_OS_H
#define XG1_OS_H

/**
 * @file
 * SDK kernel interface (threads, message queues, events, timers, interrupt masks, PI device
 * management, and cache maintenance).
 */

#include "ultratypes.h"

/** Thread scheduling priority; a higher value runs first. */
typedef s32 OSPri;
/** Thread identifier supplied to osCreateThread. */
typedef s32 OSId;
/** Time in CPU counter ticks, extended to 64 bits. */
typedef u64 OSTime;

/** Priority of the VI manager thread. */
#define OS_PRIORITY_VIMGR 254
/** Priority of the PI manager thread. */
#define OS_PRIORITY_PIMGR 150
/** Priority of the idle thread. */
#define OS_PRIORITY_IDLE 0
/** Television system identifier of PAL consoles. */
#define OS_TV_PAL 0
/** Television system identifier of NTSC consoles. */
#define OS_TV_NTSC 1
/** Television system identifier of MPAL consoles. */
#define OS_TV_MPAL 2

/** Television system identifier that the IPL3 stores at boot, one of the OS_TV values.
 * @ghidraAddress USA: 0x80000300
 */
extern u32 g_dwTvSystem;

/** Translate a virtual address to a physical address.
 * Addresses from K0BASE to below K2BASE drop their segment bits; other addresses go through
 * __osProbeTLB.
 * @param virtualAddress Address to translate.
 * @return Physical address, or 0xffffffff when a mapped address lacks a valid TLB entry.
 * @ghidraAddress USA: 0x8007fed0
 */
u32 osVirtualToPhysical(void *virtualAddress);

/** Program the AI DMA address and length registers with the next audio buffer.
 * A buffer that follows one ending at 0x2000 modulo 0x4000 starts 0x2000 bytes lower, and the
 * adjustment flag is updated before the busy check.
 * @param buffer RDRAM buffer of 16-bit stereo samples.
 * @param size Number of bytes in the buffer.
 * @return Zero after programming the registers, or minus one when the AI reports busy.
 * @ghidraAddress USA: 0x80089090
 */
s32 osAiSetNextBuffer(void *buffer, u32 size);

/** Translate a mapped virtual address through the R4300 TLB.
 * Preserve EntryHi across the probe and return the physical address only when
 * the selected even or odd entry is valid.
 * @param virtualAddress Address to translate.
 * @return Physical address, or 0xffffffff when no valid mapping exists.
 * @ghidraAddress USA: 0x8007ff50
 */
u32 __osProbeTLB(void *virtualAddress);

/** Saved floating-point register pair, as one double or as two singles. */
typedef union {
    /** Single-precision view of the register pair. */
    struct {
        f32 f_odd;  /*!< Odd-numbered register of the pair. */
        f32 f_even; /*!< Even-numbered register of the pair. */
    } f;            /*!< Single-precision view. */
    f64 d;          /*!< Double-precision view. */
} __OSfp;

/** CPU state saved when a thread stops running and restored when it resumes.
 * General registers are saved as 64-bit values in register order, omitting zero, k0, and k1.
 */
typedef struct {
    u64 at;       /*!< Assembler temporary register. */
    u64 v0;       /*!< First result register. */
    u64 v1;       /*!< Second result register. */
    u64 a0;       /*!< First argument register; osCreateThread stores the entry argument. */
    u64 a1;       /*!< Second argument register. */
    u64 a2;       /*!< Third argument register. */
    u64 a3;       /*!< Fourth argument register. */
    u64 t0;       /*!< Temporary register t0. */
    u64 t1;       /*!< Temporary register t1. */
    u64 t2;       /*!< Temporary register t2. */
    u64 t3;       /*!< Temporary register t3. */
    u64 t4;       /*!< Temporary register t4. */
    u64 t5;       /*!< Temporary register t5. */
    u64 t6;       /*!< Temporary register t6. */
    u64 t7;       /*!< Temporary register t7. */
    u64 s0;       /*!< Saved register s0. */
    u64 s1;       /*!< Saved register s1. */
    u64 s2;       /*!< Saved register s2. */
    u64 s3;       /*!< Saved register s3. */
    u64 s4;       /*!< Saved register s4. */
    u64 s5;       /*!< Saved register s5. */
    u64 s6;       /*!< Saved register s6. */
    u64 s7;       /*!< Saved register s7. */
    u64 t8;       /*!< Temporary register t8. */
    u64 t9;       /*!< Temporary register t9. */
    u64 gp;       /*!< Global pointer register. */
    u64 sp;       /*!< Stack pointer register. */
    u64 s8;       /*!< Saved register s8, also the frame pointer. */
    u64 ra;       /*!< Return address; osCreateThread stores __osCleanupThread. */
    u64 lo;       /*!< Multiply and divide LO register. */
    u64 hi;       /*!< Multiply and divide HI register. */
    u32 sr;       /*!< CP0 Status register, including the CPU interrupt mask. */
    u32 pc;       /*!< Resume address; osCreateThread stores the entry point. */
    u32 cause;    /*!< CP0 Cause register at the last exception. */
    u32 badvaddr; /*!< CP0 BadVAddr register at the last address exception. */
    u32 rcp;      /*!< RCP interrupt mask of the thread, in bits zero through five. */
    u32 fpcsr;    /*!< Floating-point control and status register. */
    __OSfp fp0;   /*!< Floating-point register pair f0 and f1. */
    __OSfp fp2;   /*!< Floating-point register pair f2 and f3. */
    __OSfp fp4;   /*!< Floating-point register pair f4 and f5. */
    __OSfp fp6;   /*!< Floating-point register pair f6 and f7. */
    __OSfp fp8;   /*!< Floating-point register pair f8 and f9. */
    __OSfp fp10;  /*!< Floating-point register pair f10 and f11. */
    __OSfp fp12;  /*!< Floating-point register pair f12 and f13. */
    __OSfp fp14;  /*!< Floating-point register pair f14 and f15. */
    __OSfp fp16;  /*!< Floating-point register pair f16 and f17. */
    __OSfp fp18;  /*!< Floating-point register pair f18 and f19. */
    __OSfp fp20;  /*!< Floating-point register pair f20 and f21. */
    __OSfp fp22;  /*!< Floating-point register pair f22 and f23. */
    __OSfp fp24;  /*!< Floating-point register pair f24 and f25. */
    __OSfp fp26;  /*!< Floating-point register pair f26 and f27. */
    __OSfp fp28;  /*!< Floating-point register pair f28 and f29. */
    __OSfp fp30;  /*!< Floating-point register pair f30 and f31. */
} __OSThreadContext;

/** Kernel thread record. */
typedef struct OSThread {
    struct OSThread *next;     /*!< Next thread in the queue of this thread, by priority. */
    OSPri priority;            /*!< Scheduling priority. */
    struct OSThread **queue;   /*!< Queue of this thread while it waits or is runnable. */
    struct OSThread *tlnext;   /*!< Next thread in the active-thread list. */
    u16 state;                 /*!< Scheduling state, one of the OS_STATE values. */
    u16 flags;                 /*!< Fault flags; the exception handler sets 2 for a fault. */
    OSId id;                   /*!< Identifier supplied at creation. */
    s32 fp;                    /*!< Nonzero once the thread has used the floating-point unit. */
    __OSThreadContext context; /*!< Saved CPU state. */
} OSThread;

/** Thread state of a created or stopped thread. */
#define OS_STATE_STOPPED 1
/** Thread state of a thread in the run queue. */
#define OS_STATE_RUNNABLE 2
/** A thread blocked on a message or scheduler queue. */
#define OS_STATE_WAITING 8

/** Sentinel that ends every thread queue, with a priority of minus one. */
typedef struct {
    OSThread *next; /*!< Always null. */
    OSPri priority; /*!< Lowest priority, below every thread. */
} OSThreadQueueTail;

/** Circular message queue; see struct OSMesgQueue. */
typedef struct OSMesgQueue OSMesgQueue;

/** Message value passed through a queue. */
typedef void *OSMesg;
/** Event identifier, one of the OS_EVENT values. */
typedef u32 OSEvent;

/** Circular message queue with queues of waiting receivers and senders. */
struct OSMesgQueue {
    OSThread *mtQueue;   /*!< Threads waiting for a message while the queue is empty. */
    OSThread *fullQueue; /*!< Threads waiting for space while the queue is full. */
    s32 validCount;      /*!< Number of messages in the queue. */
    s32 first;           /*!< Index of the oldest message in msg. */
    s32 msgCount;        /*!< Capacity of msg in messages. */
    OSMesg *msg;         /*!< Message storage of msgCount entries. */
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

/** Start a timer that posts a message to a queue when it expires.
 * A zero countdown uses the interval as the first delay. Inserting the timer at the head of
 * the timer queue reprograms the timer interrupt.
 * @param timer Writable timer record, not linked into the timer queue.
 * @param countdown First delay in counter ticks, or zero to use interval.
 * @param interval Repeat interval in counter ticks, or zero for a one-shot timer.
 * @param queue Queue receiving the expiration message, or null for none.
 * @param message Message posted on each expiration.
 * @return Zero.
 * @ghidraAddress USA: 0x8008ac50
 */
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

/** Number of VI retraces that the VI manager has handled since timer services started.
 * @ghidraAddress USA: 0x8015f634
 */
extern u32 g_dwViRetraceCounter;

/** Clear the OS time, base counter, and retrace counter, and empty the timer queue.
 * @ghidraAddress USA: 0x8007fac0
 */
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

/** Queue and message registered for one OS event. */
typedef struct __OSEventState {
    OSMesgQueue *messageQueue; /*!< Queue receiving the event message, or null for none. */
    OSMesg message;            /*!< Message posted when the event occurs. */
} __OSEventState;

/** Registered queue and message of each event, indexed by OSEvent.
 * @ghidraAddress USA: 0x8015f588
 */
extern __OSEventState g_adOsEventStates[];

/** Register the queue and message that an event posts, under interrupt exclusion.
 * @param event Event identifier, one of the OS_EVENT values.
 * @param queue Queue receiving the message, or null to disable the event message.
 * @param message Message posted when the event occurs.
 * @ghidraAddress USA: 0x8007f7e0
 */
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

/** Post the PI event message from the disk interrupt path without calling osSendMesg.
 * The message is appended when a queue is registered and has space, and the first thread
 * waiting on the queue moves to the run queue. The running thread is not rescheduled.
 * @ghidraAddress USA: 0x80090f9c
 */
void __osLeoResume(void);

/** Sentinel that ends every thread queue, with a null next pointer and priority minus one.
 * @ghidraAddress USA: 0x8009a5f8
 */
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

/** Initialise an empty message queue over caller storage.
 * Both waiting-thread queues start at the thread queue sentinel.
 * @param queue Writable queue record.
 * @param messages Storage of count messages.
 * @param count Capacity of the queue in messages.
 * @ghidraAddress USA: 0x8007e520
 */
void osCreateMesgQueue(OSMesgQueue *queue, OSMesg *messages, s32 count);

/** Queue operation flag that returns at once when the operation cannot proceed. */
#define OS_MESG_NOBLOCK 0
/** Queue operation flag that waits until the operation can proceed. */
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

/** Device request priority that appends the request to the command queue. */
#define OS_MESG_PRI_NORMAL 0
/** DMA direction from the device to RDRAM. */
#define OS_READ 0
/** DMA direction from RDRAM to the device. */
#define OS_WRITE 1

/** Interrupt mask that disables every CPU and RCP interrupt source. */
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

/** Disable CPU interrupts.
 * @return The previous interrupt-enable bit.
 * @ghidraAddress USA: 0x8007efb0
 */
u32 __osDisableInt(void);

/** Restore the previous interrupt-enable bit.
 * @param mask The bit returned by __osDisableInt.
 * @ghidraAddress USA: 0x8007efd0
 */
void __osRestoreInt(u32 mask);

/** Read the CPU Count register used by the SDK timer service.
 * @return Current CP0 Count value.
 * @ghidraAddress USA: 0x8007f220
 */
u32 osGetCount(void);

/** Read the time since timer services started, in counter ticks.
 * @return g_qwOsCurrentTime plus the counter ticks since g_dwOsBaseCounter, read under
 * interrupt exclusion.
 * @ghidraAddress USA: 0x8007f190
 */
OSTime osGetTime(void);

/** 64-bit time in counter ticks, advanced by the VI manager at each retrace.
 * @ghidraAddress USA: 0x8015f628
 */
extern OSTime g_qwOsCurrentTime;

/** CPU counter value at the retrace that last advanced g_qwOsCurrentTime.
 * @ghidraAddress USA: 0x8015f630
 */
extern u32 g_dwOsBaseCounter;

/** Set the CPU Compare register used to schedule the next timer interrupt.
 * @param value New CP0 Compare value.
 * @ghidraAddress USA: 0x8007fec0
 */
void __osSetCompare(u32 value);

/** CPU counter value when the timer interrupt was last programmed or serviced.
 * @ghidraAddress USA: 0x8015f638
 */
extern u32 g_dwOsTimerCounter;

/** Program the timer interrupt to fire a delay after the current counter value.
 * The counter value is recorded in g_dwOsTimerCounter under interrupt exclusion.
 * @param delay Counter ticks until the interrupt; only the low 32 bits of the sum are used.
 * @ghidraAddress USA: 0x8007fcc4
 */
void __osSetTimerIntr(OSTime delay);

/** Add interrupt sources to g_dwOsGlobalInterruptMask under interrupt exclusion.
 * @param mask Bits to set in the global interrupt policy.
 * @ghidraAddress USA: 0x80091580
 */
void __osSetGlobalIntMask(u32 mask);

/** Remove interrupt sources from g_dwOsGlobalInterruptMask under interrupt exclusion.
 * The global enable bit and bit 0x400 of the mask are never cleared.
 * @param mask Bits to clear in the global interrupt policy.
 * @ghidraAddress USA: 0x80091520
 */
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

/** Single-message queue whose token serialises SI access.
 * @ghidraAddress USA: 0x801608b0
 */
extern OSMesgQueue g_siAccessQueue;

/** Storage of the SI access token message.
 * @ghidraAddress USA: 0x801608a8
 */
extern OSMesg g_pSiAccessTokenMessage;

/** Single-message queue whose token serialises PI access.
 * @ghidraAddress USA: 0x80162eb0
 */
extern OSMesgQueue g_adPiAccessQueue;

/** Storage of the PI access token message.
 * @ghidraAddress USA: 0x80162ea8
 */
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

/** PI handle of cartridge ROM, filled by the cartridge ROM initialisation.
 * @ghidraAddress USA: 0x80161da8
 */
extern OSPiHandle g_piCartridgeHandle;

/** Head of the linked list of registered PI handles.
 * @ghidraAddress USA: 0x8009b7f4
 */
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

/** PI device manager.
 * @ghidraAddress USA: 0x8009b7d8
 */
extern OSDevMgr g_adPiDeviceManager;

/** Return the command queue of the PI device manager.
 * @return The command queue, or null when the manager is inactive.
 * @ghidraAddress USA: 0x800919e0
 */
OSMesgQueue *osPiGetCmdQueue(void);

/** Thread that is running, or null before the first dispatch.
 * @ghidraAddress USA: 0x8009a608
 */
extern OSThread *g_pOsRunningThread;

/** Head of the list of created threads, linked through tlnext and ended by g_adOsThreadTail.
 * @ghidraAddress USA: 0x8009a604
 */
extern OSThread *g_pOsActiveThreadList;

/** Remove a thread from its queue and the active-thread list under interrupt exclusion.
 * Destroying the running thread dispatches the next runnable thread.
 * @param thread Thread to destroy, or null for the running thread.
 * @ghidraAddress USA: 0x8007f090
 */
void osDestroyThread(OSThread *thread);

/** Pop the highest-priority runnable thread and resume it.
 * The thread becomes running, and its saved CPU interrupt mask and RCP interrupt mask are each
 * intersected with g_dwOsGlobalInterruptMask before its context is restored.
 * @ghidraAddress USA: 0x8007ee24
 */
void __osDispatchThread(void);

/** Queue of runnable threads in descending priority order.
 * @ghidraAddress USA: 0x8009a600
 */
extern OSThread *g_pOsRunQueue;

/** Insert a thread into a priority queue after every thread of equal or higher priority.
 * @param queue Queue head.
 * @param thread Thread to insert; its queue member is set to the queue.
 * @ghidraAddress USA: 0x8007edcc
 */
void __osEnqueueThread(OSThread **queue, OSThread *thread);

/** Remove and return the first thread of a queue.
 * @param queue Queue head.
 * @return The first thread, or the queue sentinel when the queue is empty.
 * @ghidraAddress USA: 0x8007ee14
 */
OSThread *__osPopThread(OSThread **queue);

/** Save the running thread, insert it into a queue, and dispatch the next runnable thread.
 * @param queue Queue that receives the running thread, or null to save without queueing.
 * @ghidraAddress USA: 0x8007eccc
 */
void __osEnqueueAndYield(OSThread **queue);

/** Unlink a thread from a queue; a thread absent from the queue is ignored.
 * @param queue Queue head.
 * @param thread Thread to remove.
 * @ghidraAddress USA: 0x8007fa80
 */
void __osDequeueThread(OSThread **queue, OSThread *thread);

/** Read the priority of a thread.
 * @param thread Thread to query, or null for the running thread.
 * @return The priority of the thread.
 * @ghidraAddress USA: 0x80089980
 */
s32 osGetThreadPri(OSThread *thread);

/** Change the priority of a thread under interrupt exclusion.
 * A queued thread other than the running thread is reinserted into its queue. The running
 * thread yields when the run queue then has a higher-priority thread.
 * @param thread Thread to change, or null for the running thread.
 * @param priority New priority.
 * @ghidraAddress USA: 0x8007f850
 */
void osSetThreadPri(OSThread *thread, OSPri priority);

#endif
