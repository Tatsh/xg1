#include "n64/drafts/graphicstasksubmit.h"

#include "n64/audioframetask.h"
#include "n64/drafts/racerphysics.h"
#include "n64/graphicsmemory.h"
#include "n64/libultra/include/sptask.h"

enum {
    RACE_OPTION_ALTERNATE_RSP_GRAPHICS_MICROCODE = 0x10,
    GRAPHICS_MICROCODE_DATA_BYTES = 2048,
    GRAPHICS_DRAM_STACK_BYTES = 1024
};

OSTask *SubmitGraphicsTaskFromDisplayList(RaceWorkerGraphicsFrameCandidate *frame) {
    OSTask *task;
    Gfx *commands = frame->commands;

    frame->task.t.type = M_GFXTASK;
    frame->task.t.flags = 0;
    frame->task.t.ucode_boot_size =
        (u8 *)g_adRspDefaultGraphicsTextMicrocode - (u8 *)g_adRspBootMicrocode;
    frame->task.t.ucode_boot = g_adRspBootMicrocode;
    if (g_dwRacerInputOptions & RACE_OPTION_ALTERNATE_RSP_GRAPHICS_MICROCODE) {
        frame->task.t.ucode = g_RspAlternateGraphicsTextMicrocode;
        frame->task.t.ucode_data = g_RspAlternateGraphicsDataMicrocode;
    } else {
        frame->task.t.ucode = g_adRspDefaultGraphicsTextMicrocode;
        frame->task.t.ucode_data = g_adRspDefaultGraphicsDataMicrocode;
    }
    frame->task.t.ucode_size = SP_UCODE_SIZE;
    frame->task.t.ucode_data_size = GRAPHICS_MICROCODE_DATA_BYTES;
    frame->task.t.dram_stack = g_RspGraphicsDramStack;
    frame->task.t.dram_stack_size = GRAPHICS_DRAM_STACK_BYTES;
    frame->task.t.output_buff = g_RspGraphicsOutputBuffer;
    frame->task.t.output_buff_size = g_RspGraphicsOutputBufferEnd;
    frame->task.t.yield_data_ptr = g_RspGraphicsYieldBuffer;
    frame->task.t.data_ptr = (u64 *)commands;
    frame->task.t.yield_data_size = OS_YIELD_DATA_SIZE;
    frame->task.t.data_size = (g_pGraphicsCommandWriteCursor - commands) * sizeof(Gfx);
    task = &frame->task;
    osSpTaskLoad(task);
    osSpTaskStartGo(task);
    return task;
}
