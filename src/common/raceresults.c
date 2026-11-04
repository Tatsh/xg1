#include "raceresults.h"

#include "font.h"
#include "graphicsmemory.h"
#include "memory.h"
#include "menubackground.h"
#include "resource.h"

void ReleaseTournamentResultsScreen(void *context) {
    ReleaseProceduralMenuBackground();
    FreeMovableResourceHandle(g_wResultsResourceHandle);
    RestoreHeapCheckpoint();
}

void AdvanceRaceResultsSavePromptStage(void) {
    g_nRaceResultsSavePromptStage++;
}

void FinishResultsCellText(void) {
    Gfx *command;

    EndFontRendering(&g_pGraphicsCommandWriteCursor);
    command = g_pGraphicsCommandWriteCursor++;
    g_nResultsCellTextActive = 0;
    gSPPopMatrix(command, G_MTX_MODELVIEW);
}
