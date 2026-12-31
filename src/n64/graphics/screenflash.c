#include "n64/graphics/screenflash.h"

#include "n64/graphics/raceviewport.h"
#include "n64/race/racerphysics.h"
#include "n64/runtime/graphicsmemory.h"

#define SCREEN_FLASH_ALPHA_SCALE 255.0f

void DrawRacerScreenFlash(s32 racerIndex) {
    s32 racerOffset = racerIndex * sizeof(RacerPhysicsStateCandidate);
    RacerPhysicsStateCandidate *racer =
        (RacerPhysicsStateCandidate *)((u8 *)g_adRacerPhysicsStates + racerOffset);
    RaceViewportRectangleCandidate *rectangle;

    if (racer->screenFlashIntensity == 0.0f) {
        return;
    }
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adRacerScreenFlashSetup);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                    0,
                    0,
                    racer->screenFlashColor[0],
                    racer->screenFlashColor[1],
                    racer->screenFlashColor[2],
                    (u32)(racer->screenFlashIntensity * SCREEN_FLASH_ALPHA_SCALE));
    rectangle = &g_adRaceViewportRectangles[racerIndex];
    gSPTextureRectangle(g_pGraphicsCommandWriteCursor++,
                        rectangle->left,
                        rectangle->top,
                        (rectangle->width + rectangle->left) << G_TEXTURE_IMAGE_FRAC,
                        (rectangle->height + rectangle->top) << G_TEXTURE_IMAGE_FRAC,
                        G_TX_RENDERTILE,
                        0,
                        0,
                        0,
                        0);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
}
