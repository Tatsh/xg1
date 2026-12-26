#include "n64/libultra/drafts/audio/fxpull.h"
#include "n64/libultra/include/os.h"

Acmd *_saveBuffer(ALFx *effect, s16 *destination, s32 sourceDmem, s32 count, Acmd *commands) {
    s16 *writeEnd;
    s32 firstBytes;
    s32 secondBytes;
    Acmd *next = commands;
    s16 *end = effect->base + effect->length;

    if (destination < effect->base) {
        destination += effect->length;
    }
    writeEnd = count + destination;
    if (end < writeEnd) {
        firstBytes = (end - destination) * sizeof(s16);
        secondBytes = (writeEnd - end) * sizeof(s16);
        aSetBuffer(next++, A_MAIN, 0, sourceDmem, firstBytes);
        aSaveBuffer(next++, osVirtualToPhysical(destination));
        aSetBuffer(next++, A_MAIN, 0, firstBytes + sourceDmem, secondBytes);
        aSaveBuffer(next++, osVirtualToPhysical(effect->base));
        aSetBuffer(next++, A_MAIN, 0, 0, count << 1);
    } else {
        aSetBuffer(next++, A_MAIN, 0, sourceDmem, count << 1);
        aSaveBuffer(next++, osVirtualToPhysical(destination));
    }
    return next;
}
