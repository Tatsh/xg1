#include "n64/libultra/drafts/audio/fxpull.h"
#include "n64/libultra/include/os.h"

Acmd *_loadBuffer(ALFx *effect, s16 *source, s32 destinationDmem, s32 count, Acmd *commands) {
    Acmd *next = commands;
    s16 *readEnd;
    s32 firstBytes;
    s32 secondBytes;
    s16 *end = effect->base + effect->length;

    if (source < effect->base) {
        source += effect->length;
    }
    readEnd = count + source;
    if (end < readEnd) {
        firstBytes = (end - source) * sizeof(s16);
        secondBytes = (readEnd - end) * sizeof(s16);
        aSetBuffer(next++, A_MAIN, destinationDmem, 0, firstBytes);
        aLoadBuffer(next++, osVirtualToPhysical(source));
        aSetBuffer(next++, A_MAIN, firstBytes + destinationDmem, 0, secondBytes);
        aLoadBuffer(next++, osVirtualToPhysical(effect->base));
    } else {
        aSetBuffer(next++, A_MAIN, destinationDmem, 0, count << 1);
        aLoadBuffer(next++, osVirtualToPhysical(source));
    }
    aSetBuffer(next++, A_MAIN, 0, 0, count << 1);
    return next;
}
