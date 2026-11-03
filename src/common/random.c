#include "random.h"

void SeedMixed64RandomGenerator(u32 seed) {
    g_qwGameRandomState = seed;
}
