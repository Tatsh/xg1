#include "font.h"
#include "graphicsmemory.h"
#include "raceresults.h"

void FinishResultsCellText(void) {
    Gfx *command;

    EndFontRendering(&g_pGraphicsCommandWriteCursor);
    command = g_pGraphicsCommandWriteCursor++;
    g_nResultsCellTextActive = 0;
    gSPPopMatrix(command, G_MTX_MODELVIEW);
}
