#include "n64/libultra/drafts/audio/fxpull.h"
#include "n64/libultra/include/os.h"

Acmd *_saveBuffer(ALFx *effect, s16 *destination, s32 sourceDmem, s32 count, Acmd *commands) {
    s16 *end = effect->base + effect->length;
    s16 *writeEnd;
    s32 byteCount = count * sizeof(s16);
    s32 firstBytes;
    s32 secondBytes;
    Acmd *next = commands;

    if (destination < effect->base) {
        destination += effect->length;
    }
    writeEnd = (s16 *)((u8 *)destination + byteCount);
    if (end < writeEnd) {
        firstBytes = (end - destination) * sizeof(s16);
        secondBytes = (writeEnd - end) * sizeof(s16);
        aSetBuffer(next++, A_MAIN, 0, sourceDmem, firstBytes);
        aSaveBuffer(next++, osVirtualToPhysical(destination));
        aSetBuffer(next++, A_MAIN, 0, sourceDmem + firstBytes, secondBytes);
        aSaveBuffer(next++, osVirtualToPhysical(effect->base));
        aSetBuffer(next++, A_MAIN, 0, 0, byteCount);
    } else {
        aSetBuffer(next++, A_MAIN, 0, sourceDmem, byteCount);
        aSaveBuffer(next++, osVirtualToPhysical(destination));
    }
    return next;
}
