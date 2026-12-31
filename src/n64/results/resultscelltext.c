#include "n64/results/raceresults.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/text/font.h"

void FinishResultsCellText(void) {
    Gfx *command;

    EndFontRendering(&g_pGraphicsCommandWriteCursor);
    command = g_pGraphicsCommandWriteCursor++;
    g_nResultsCellTextActive = 0;
    gSPPopMatrix(command, G_MTX_MODELVIEW);
}
