#include "texturescroll.h"

void AdvanceTrackEffectTextureScroll(TrackEffectScroll *object, void *previous) {
    object->firstPhase++;
    object->secondPhase--;
}
