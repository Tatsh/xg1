#include "audio.h"
#include "os.h"

Acmd *AppendEffectLowPassCommands(ALLowPass *filter, s32 buffer, s32 sampleCount, Acmd *commands) {
    Acmd *next = commands;

    aSetBuffer(next++, A_MAIN, buffer, buffer, sampleCount * sizeof(s16));
    aLoadADPCM(next++, sizeof(filter->fcvec), osVirtualToPhysical(&filter->fcvec));
    aPoleFilter(next++, filter->first, filter->fgain, osVirtualToPhysical(filter->fstate));
    filter->first = A_CONTINUE;
    return next;
}
