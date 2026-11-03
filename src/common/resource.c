#include "resource.h"

u32 GetResourceDecodedSize(u32 index) {
    return g_pResourceArchiveIndex[index].decodedSize;
}
