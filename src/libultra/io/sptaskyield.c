#include "io.h"

void osSpTaskYield(void) {
    __osSpSetStatus(SP_SET_YIELD);
}
