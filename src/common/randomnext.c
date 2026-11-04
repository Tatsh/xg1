#include "random.h"

enum { RANDOM_MULTIPLIER = 1103515245, RANDOM_INCREMENT = 12345 };

u32 NextMixed64RandomValue(void) {
    g_qwGameRandomState = g_qwGameRandomState * RANDOM_MULTIPLIER + RANDOM_INCREMENT;
    g_qwGameRandomState = (g_qwGameRandomState << 15) ^ (g_qwGameRandomState >> 27);
    return g_qwGameRandomState >> 4;
}
