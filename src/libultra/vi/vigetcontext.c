#include "vi.h"

OSViContext *__osViGetCurrentContext(void) {
    return g_pCurrentVideoContext;
}
