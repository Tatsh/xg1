#include "n64/scene/texturescroll.h"

void AdvanceTwoLayerDecorationScroll(DecorationScroll *object, void *previous) {
    object->firstPhase++;
    object->secondPhase++;
}
