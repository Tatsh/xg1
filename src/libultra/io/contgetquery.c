#include "io.h"

void osContGetQuery(OSContStatus *status) {
    u8 presentMask;

    __osContGetInitData(&presentMask, status);
}
