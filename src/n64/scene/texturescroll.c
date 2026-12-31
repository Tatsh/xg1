#include "n64/scene/texturescroll.h"

void AdvanceTrackEffectTextureScroll(TrackEffectScroll *object, void *previous) {
    object->firstPhase++;
    object->secondPhase--;
}
