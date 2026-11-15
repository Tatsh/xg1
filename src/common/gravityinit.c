#include "common/vector.h"

void InitializeGravityVector(GravityVectorCandidate *gravity) {
    gravity->unrecoveredLightingTail[0] = GRAVITY_VECTOR_INITIAL_WORD;
    gravity->acceleration[0] = 0.0f;
    gravity->acceleration[2] = 0.0f;
    gravity->acceleration[1] = g_flInitialGravityY;
}
