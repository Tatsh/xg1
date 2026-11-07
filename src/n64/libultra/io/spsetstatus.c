#include "io.h"

void __osSpSetStatus(u32 status) {
    SP_STATUS_REG = status;
}
