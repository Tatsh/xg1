#include "resource.h"

void *GetResourceHandlePointer(u16 handle) {
    return g_pMovableResourceHandleEntries[handle].data;
}

u32 GetResourceDecodedSize(u32 index) {
    return g_pResourceArchiveIndex[index].decodedSize;
}
