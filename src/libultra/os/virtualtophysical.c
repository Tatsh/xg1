#include "io.h"

u32 osVirtualToPhysical(void *virtualAddress) {
    if ((u32)(unsigned long)virtualAddress >= K0BASE &&
        (u32)(unsigned long)virtualAddress < K1BASE) {
        return KDM_TO_PHYS(virtualAddress);
    }
    if ((u32)(unsigned long)virtualAddress >= K1BASE &&
        (u32)(unsigned long)virtualAddress < K2BASE) {
        return KDM_TO_PHYS(virtualAddress);
    }
    return __osProbeTLB(virtualAddress);
}
