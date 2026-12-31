#include "n64/resource/lzhuf.h"
#include "n64/resource/lzss.h"
#include "n64/resource/resource.h"
#include "n64/resource/romdma.h"

u16 LoadResourceWithMovableHandle(u32 index) {
    void *destination;
    u16 handle;
    s32 decoded;
    ResourceArchiveEntry *entry;

    if (index >= g_dwResourceArchiveEntryCount) {
        return 0;
    }
    handle = AllocateMovableResourceHandle(g_pResourceArchiveIndex[index].decodedSize);
    if (handle == 0) {
        return 0;
    }
    destination = g_pMovableResourceHandleEntries[handle].data;
    entry = g_pResourceArchiveIndex + index;
    switch (entry->compressionType) {
    default:
        decoded = 0;
        break;
    case RESOURCE_COMPRESSION_COPY:
        ReadRomWithDoubleBufferedDma(g_dwPermanentResourceArchiveRomOffset + entry->romOffset,
                                     entry->decodedSize,
                                     destination);
        decoded = 1;
        break;
    case RESOURCE_COMPRESSION_LZSS:
        DecodeLzssStream(g_dwPermanentResourceArchiveRomOffset + entry->romOffset,
                         destination,
                         (s32)entry->decodedSize,
                         entry->compressedSize);
        decoded = 1;
        break;
    case RESOURCE_COMPRESSION_LHUF:
        DecodeLzhufStream(g_dwPermanentResourceArchiveRomOffset + entry->romOffset,
                          destination,
                          entry->decodedSize);
        decoded = 1;
        break;
    }
    if (!decoded) {
        FreeMovableResourceHandle(handle);
        return 0;
    }
    return handle;
}
