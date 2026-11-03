#include "spinningeffect.h"

void AdvanceSpinningTrackEffect(SpinningTrackEffect *object, void *previous) {
    object->angle += object->angleStep;
    object->texturePhase++;
}
