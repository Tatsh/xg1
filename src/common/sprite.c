#include "sprite.h"

void EndSpriteRendering(Gfx **displayList) {
    gDPPipeSync((*displayList)++);
    gDPSetTexturePersp((*displayList)++, G_TP_PERSP);
}
