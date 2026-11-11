#include "common/libultra/include/memory.h"
#include "n64/libultra/include/io.h"

OSTask *_VirtualToPhysicalTask(OSTask *task) {
    OSTask *physicalTask = &g_spPhysicalTaskDescriptor;

    bcopy(task, physicalTask, sizeof(OSTask));
    if (physicalTask->t.ucode != 0) {
        physicalTask->t.ucode = (u64 *)osVirtualToPhysical(physicalTask->t.ucode);
    }
    if (physicalTask->t.ucode_data != 0) {
        physicalTask->t.ucode_data = (u64 *)osVirtualToPhysical(physicalTask->t.ucode_data);
    }
    if (physicalTask->t.dram_stack != 0) {
        physicalTask->t.dram_stack = (u64 *)osVirtualToPhysical(physicalTask->t.dram_stack);
    }
    if (physicalTask->t.output_buff != 0) {
        physicalTask->t.output_buff = (u64 *)osVirtualToPhysical(physicalTask->t.output_buff);
    }
    if (physicalTask->t.output_buff_size != 0) {
        physicalTask->t.output_buff_size =
            (u64 *)osVirtualToPhysical(physicalTask->t.output_buff_size);
    }
    if (physicalTask->t.data_ptr != 0) {
        physicalTask->t.data_ptr = (u64 *)osVirtualToPhysical(physicalTask->t.data_ptr);
    }
    if (physicalTask->t.yield_data_ptr != 0) {
        physicalTask->t.yield_data_ptr = (u64 *)osVirtualToPhysical(physicalTask->t.yield_data_ptr);
    }
    return physicalTask;
}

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
