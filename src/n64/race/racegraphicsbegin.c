#include "n64/race/racegraphicsbegin.h"

#include "n64/graphics/raceviewport.h"
#include "n64/graphics/raceviewportcamera.h"
#include "n64/runtime/graphicsmemory.h"

#define RACE_GRAPHICS_MAX_DEPTH 0x3fffU
#define RACE_GRAPHICS_ADDRESS_SEGMENT 1

void BeginRaceGraphicsFrame(RaceWorkerGraphicsFrameCandidate *frame, s32 unused) {
    Gfx *commands = frame->commands;

    g_pGraphicsCommandWriteCursor = commands;
    g_nViewportMatrixBank ^= 1;
    g_pRaceFrameCommandStart = commands;
    g_pRaceFrameScratchBase = frame->renderScratch;
    g_pAlternateDisplayListCursor = (Gfx *)frame->renderScratch;
    g_nSceneMatrixCount = 0;
    g_nViewportReflectionCount = 0;
    g_pRaceDepthBuffer = g_awRaceDepthBuffer;
    g_pRaceColorBuffer = frame->framebuffer;

    gSPSegment(g_pGraphicsCommandWriteCursor++, 0, 0);
    gSPSegment(g_pGraphicsCommandWriteCursor++,
               RACE_GRAPHICS_ADDRESS_SEGMENT,
               osVirtualToPhysical(g_pRaceGraphicsSegmentBase));
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adRaceGraphicsRspSetup);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adRaceGraphicsRdpSetup);
    gDPSetDepthImage(g_pGraphicsCommandWriteCursor++, osVirtualToPhysical(g_awRaceDepthBuffer));
    if (g_nClearDepthBufferAtFrameStart) {
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_FILL);
        gDPSetColorImage(g_pGraphicsCommandWriteCursor++,
                         G_IM_FMT_RGBA,
                         G_IM_SIZ_16b,
                         RACE_GRAPHICS_SCREEN_WIDTH,
                         osVirtualToPhysical(g_awRaceDepthBuffer));
        gDPSetFillColor(g_pGraphicsCommandWriteCursor++,
                        (GPACK_ZDZ(RACE_GRAPHICS_MAX_DEPTH, 0) << 16) |
                            GPACK_ZDZ(RACE_GRAPHICS_MAX_DEPTH, 0));
        gDPFillRectangle(g_pGraphicsCommandWriteCursor++,
                         0,
                         0,
                         RACE_GRAPHICS_SCREEN_WIDTH - 1,
                         RACE_GRAPHICS_SCREEN_HEIGHT - 1);
    }
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetColorImage(g_pGraphicsCommandWriteCursor++,
                     G_IM_FMT_RGBA,
                     G_IM_SIZ_16b,
                     RACE_GRAPHICS_SCREEN_WIDTH,
                     osVirtualToPhysical(frame->framebuffer));
}
