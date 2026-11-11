#include "n64/libultra/include/io.h"

void osSpTaskLoad(OSTask *task) {
    OSTask *physicalTask = _VirtualToPhysicalTask(task);

    if (physicalTask->t.flags & OS_TASK_YIELDED) {
        physicalTask->t.ucode_data = physicalTask->t.yield_data_ptr;
        physicalTask->t.ucode_data_size = physicalTask->t.yield_data_size;
        task->t.flags &= ~OS_TASK_YIELDED;
        if (physicalTask->t.flags & OS_TASK_LOADABLE) {
            physicalTask->t.ucode =
                (u64 *)(*(volatile u32 *)(K1BASE | ((u32)task->t.yield_data_ptr +
                                                    OS_YIELD_DATA_SIZE - sizeof(u32))));
        }
    }
    osWritebackDCache(physicalTask, sizeof(OSTask));
    __osSpSetStatus(SP_CLR_YIELD | SP_CLR_YIELDED | SP_CLR_TASKDONE | SP_SET_INTR_BREAK);
    while (__osSpSetPc(SP_IMEM_START) == -1) {
    }
    while (__osSpRawStartDma(
               OS_WRITE, SP_IMEM_START - sizeof(OSTask), physicalTask, sizeof(OSTask)) == -1) {
    }
    while (__osSpDeviceBusy()) {
    }
    while (__osSpRawStartDma(OS_WRITE,
                             SP_IMEM_START,
                             physicalTask->t.ucode_boot,
                             physicalTask->t.ucode_boot_size) == -1) {
    }
}
