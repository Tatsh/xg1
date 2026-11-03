#include "vi.h"

OSViContext *__osViGetCurrentContext(void) {
    return gCurrentVideoContext;
}
