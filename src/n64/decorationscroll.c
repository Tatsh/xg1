#include "texturescroll.h"

void AdvanceTwoLayerDecorationScroll(DecorationScroll *object, void *previous) {
    object->firstPhase++;
    object->secondPhase++;
}
