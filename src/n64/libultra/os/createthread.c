#include "n64/libultra/include/os.h"

enum {
    OS_THREAD_INITIAL_STACK_FRAME_BYTES = 16,
    OS_THREAD_STATUS_INTERRUPT_MASK = 0x0000ff00,
    OS_THREAD_STATUS_EXCEPTION_LEVEL = 0x00000002,
    OS_THREAD_STATUS_INTERRUPT_ENABLE = 0x00000001,
    OS_THREAD_RCP_INTERRUPT_MASK = 0x003f0000,
    OS_THREAD_FPCSR_FLUSH_SUBNORMALS = 0x01000000,
    OS_THREAD_FPCSR_INVALID_EXCEPTION = 0x00000800,
    OS_THREAD_ALL_INTERRUPTS = 0x003fff01
};

void osCreateThread(
    OSThread *thread, OSId id, void (*entry)(void *), void *argument, void *stack, OSPri priority) {
    register u32 savedMask;
    u32 mask;

    thread->id = id;
    thread->priority = priority;
    thread->next = 0;
    thread->queue = 0;
    thread->context.pc = (u32)entry;
    thread->context.a0 = (s64)(s32)argument;
    thread->context.sp = (s64)(s32)stack - OS_THREAD_INITIAL_STACK_FRAME_BYTES;
    thread->context.ra = (s64)(s32)__osCleanupThread;
    mask = OS_THREAD_ALL_INTERRUPTS;
    thread->context.sr = OS_THREAD_STATUS_INTERRUPT_MASK | OS_THREAD_STATUS_EXCEPTION_LEVEL |
                         OS_THREAD_STATUS_INTERRUPT_ENABLE;
    thread->context.rcp = (mask & OS_THREAD_RCP_INTERRUPT_MASK) >> 16;
    thread->context.fpcsr = OS_THREAD_FPCSR_FLUSH_SUBNORMALS | OS_THREAD_FPCSR_INVALID_EXCEPTION;
    thread->fp = 0;
    thread->state = OS_STATE_STOPPED;
    thread->flags = 0;
    savedMask = __osDisableInt_8007EFB0();
    thread->tlnext = g_pOsActiveThreadList;
    g_pOsActiveThreadList = thread;
    __osRestoreInt_8007EFD0(savedMask);
}
