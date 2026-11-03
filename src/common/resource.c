#include "resource.h"

void *GetResourceHandlePointer(u16 handle) {
    return g_pMovableResourceHandleEntries[handle].data;
}

u32 GetResourceHandleAllocationSize(u16 handle) {
    if (g_pMovableResourceHandleEntries[handle].data) {
        return g_pMovableResourceHandleEntries[handle].state.allocationSize;
    }
    return 0;
}

u32 GetResourceDecodedSize(u32 index) {
    return g_pResourceArchiveIndex[index].decodedSize;
}
