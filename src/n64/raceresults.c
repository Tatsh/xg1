#include "raceresults.h"

#include "common/memory.h"
#include "font.h"
#include "graphicsmemory.h"
#include "menubackground.h"
#include "resource.h"
#include "sceneanimation.h"

void ReleasePostRaceResultsScreen(void *context) {
    ReleaseMenuEntryCallbacks(g_adPostRaceResultsMenuEntries, context);
    FreeMovableResourceHandle(g_wPostRaceResultsRowsHandle);
    FreeMovableResourceHandle(g_wPostRaceResultsSpriteHandle);
    FreeMovableResourceHandle(g_wResultsResourceHandle);
    StopStandaloneSceneAnimationPlayback();
    RestoreHeapCheckpoint();
}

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
