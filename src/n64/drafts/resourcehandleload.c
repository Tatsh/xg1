#include "n64/lzhuf.h"
#include "n64/lzss.h"
#include "n64/resource.h"
#include "n64/romdma.h"

u16 LoadResourceWithMovableHandle(u32 index) {
    void *destination;
    u16 handle;
    s32 decoded;

    if (index >= g_dwResourceArchiveEntryCount) {
        return 0;
    }
    handle = AllocateMovableResourceHandle(g_pResourceArchiveIndex[index].decodedSize);
    if (handle == 0) {
        return 0;
    }
    destination = g_pMovableResourceHandleEntries[handle].data;
    switch (g_pResourceArchiveIndex[index].compressionType) {
    case RESOURCE_COMPRESSION_COPY:
        ReadRomWithDoubleBufferedDma(g_dwPermanentResourceArchiveRomOffset +
                                         g_pResourceArchiveIndex[index].romOffset,
                                     g_pResourceArchiveIndex[index].decodedSize,
                                     destination);
        decoded = 1;
        break;
    case RESOURCE_COMPRESSION_LZSS:
        DecodeLzssStream(g_dwPermanentResourceArchiveRomOffset +
                             g_pResourceArchiveIndex[index].romOffset,
                         destination,
                         (s32)g_pResourceArchiveIndex[index].decodedSize,
                         g_pResourceArchiveIndex[index].compressedSize);
        decoded = 1;
        break;
    case RESOURCE_COMPRESSION_LHUF:
        DecodeLzhufStream(g_dwPermanentResourceArchiveRomOffset +
                              g_pResourceArchiveIndex[index].romOffset,
                          destination,
                          g_pResourceArchiveIndex[index].decodedSize);
        decoded = 1;
        break;
    default:
        decoded = 0;
        break;
    }
    if (!decoded) {
        FreeMovableResourceHandle(handle);
        return 0;
    }
    return handle;
}
