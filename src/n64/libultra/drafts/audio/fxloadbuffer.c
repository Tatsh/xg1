#include "n64/libultra/drafts/audio/fxpull.h"
#include "n64/libultra/include/os.h"

Acmd *_loadBuffer(ALFx *effect, s16 *source, s32 destinationDmem, s32 count, Acmd *commands) {
    s16 *end = effect->base + effect->length;
    s16 *readEnd;
    s32 byteCount = count * sizeof(s16);
    s32 firstBytes;
    s32 secondBytes;
    Acmd *next = commands;

    if (source < effect->base) {
        source += effect->length;
    }
    readEnd = (s16 *)((u8 *)source + byteCount);
    if (end < readEnd) {
        firstBytes = (end - source) * sizeof(s16);
        secondBytes = (readEnd - end) * sizeof(s16);
        aSetBuffer(next++, A_MAIN, destinationDmem, 0, firstBytes);
        aLoadBuffer(next++, osVirtualToPhysical(source));
        aSetBuffer(next++, A_MAIN, destinationDmem + firstBytes, 0, secondBytes);
        aLoadBuffer(next++, osVirtualToPhysical(effect->base));
    } else {
        aSetBuffer(next++, A_MAIN, destinationDmem, 0, byteCount);
        aLoadBuffer(next++, osVirtualToPhysical(source));
    }
    aSetBuffer(next++, A_MAIN, 0, 0, byteCount);
    return next;
}
