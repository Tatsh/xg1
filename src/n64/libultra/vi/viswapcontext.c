#include "n64/libultra/include/vi.h"
#include "n64/libultra/include/viregs.h"

void __osViSwapContext(void) {
    register OSViMode *mode;
    register OSViContext *context;
    u32 origin;
    u32 hStart;
    u32 nominalScale;
    u32 field;

    field = 0;
    context = g_pViNextContext;
    mode = context->mode;
    field = IO_READ(VI_V_CURRENT_LINE_REG) & VI_FIELD_MASK;
    origin = osVirtualToPhysical(context->frameBuffer) + mode->fldRegs[field].origin;
    if (context->state & VI_STATE_XSCALE_UPDATED) {
        context->xScale.registerValue |= mode->comRegs.xScale & ~VI_SCALE_MASK;
    } else {
        context->xScale.registerValue = mode->comRegs.xScale;
    }
    if (context->state & VI_STATE_YSCALE_UPDATED) {
        nominalScale = mode->fldRegs[field].yScale & VI_SCALE_MASK;
        context->yScale.registerValue = context->yScale.factor * nominalScale;
        context->yScale.registerValue |= mode->fldRegs[field].yScale & ~VI_SCALE_MASK;
    } else {
        context->yScale.registerValue = mode->fldRegs[field].yScale;
    }
    hStart = mode->comRegs.hStart;
    if (context->state & VI_STATE_BLACK) {
        hStart = 0;
    }
    if (context->state & VI_STATE_REPEATLINE) {
        context->yScale.registerValue = 0;
        origin = osVirtualToPhysical(context->frameBuffer);
    }
    if (context->state & VI_STATE_FADE) {
        context->yScale.registerValue =
            (context->yScale.offset << VI_SUBPIXEL_SH) & (VI_2_10_FPART_MASK << VI_SUBPIXEL_SH);
        origin = osVirtualToPhysical(context->frameBuffer);
    }
    IO_WRITE(VI_ORIGIN_REG, origin);
    IO_WRITE(VI_WIDTH_REG, mode->comRegs.width);
    IO_WRITE(VI_BURST_REG, mode->comRegs.burst);
    IO_WRITE(VI_V_SYNC_REG, mode->comRegs.vSync);
    IO_WRITE(VI_H_SYNC_REG, mode->comRegs.hSync);
    IO_WRITE(VI_LEAP_REG, mode->comRegs.leap);
    IO_WRITE(VI_H_START_REG, hStart);
    IO_WRITE(VI_V_START_REG, mode->fldRegs[field].vStart);
    IO_WRITE(VI_V_BURST_REG, mode->fldRegs[field].vBurst);
    IO_WRITE(VI_INTR_REG, mode->fldRegs[field].vIntr);
    IO_WRITE(VI_X_SCALE_REG, context->xScale.registerValue);
    IO_WRITE(VI_Y_SCALE_REG, context->yScale.registerValue);
    IO_WRITE(VI_CONTROL_REG, context->control);
    g_pViNextContext = g_pCurrentVideoContext;
    g_pCurrentVideoContext = context;
    *g_pViNextContext = *g_pCurrentVideoContext;
}
