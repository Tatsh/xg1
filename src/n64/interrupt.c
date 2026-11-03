#include "interrupt.h"

void __osRestoreInt_80075108(u32 mask) {
    __osSetSR_mfs(__osGetSR_800762DC() | mask);
}
