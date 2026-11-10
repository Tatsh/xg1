#include "n64/libultra/audio/fxoutput.h"

#include "n64/libultra/drafts/audio/fxpull.h"
#include "os.h"

#define FX_OUTPUT_UNITY_PITCH 32768.0f
#define FX_OUTPUT_RESAMPLE_BUFFER 640
#define FX_OUTPUT_DMA_ALIGNMENT 8

Acmd *
_loadOutputBuffer(ALFx *effect, ALDelay *section, s32 destinationDmem, s32 count, Acmd *commands) {
    Acmd *next = commands;
    s32 pitch, consumed, resampleBuffer = FX_OUTPUT_RESAMPLE_BUFFER;
    s16 *source;
    f32 fractionalCount, ratio, modulation;
    s32 alignment = 0;
    s32 span;

    if (section->rs) {
        span = section->output - section->input;
        modulation = _doModFunc(section, count);
        modulation /= span;
        modulation = (s32)(modulation * FX_OUTPUT_UNITY_PITCH);
        modulation /= FX_OUTPUT_UNITY_PITCH;
        ratio = 1.0 - modulation;
        fractionalCount = section->rs->delta + ratio * (f32)count;
        consumed = (s32)fractionalCount;
        section->rs->delta = fractionalCount - (f32)consumed;
        source = &effect->input[-(section->output - section->rsdelta)];
        alignment = ((s32)(unsigned long)source & (FX_OUTPUT_DMA_ALIGNMENT - 1)) >> 1;
        next = _loadBuffer(effect, source - alignment, resampleBuffer, consumed + alignment, next);
        pitch = (s32)(ratio * FX_OUTPUT_UNITY_PITCH);
        aSetBuffer(next++,
                   A_MAIN,
                   resampleBuffer + (alignment << 1),
                   destinationDmem,
                   count * sizeof(s16));
        aResample(next++, section->rs->first, pitch, osVirtualToPhysical(section->rs->state));
        section->rs->first = A_CONTINUE;
        section->rsdelta += consumed - count;
    } else {
        source = &effect->input[-section->output];
        next = _loadBuffer(effect, source, destinationDmem, count, next);
    }
    return next;
}
