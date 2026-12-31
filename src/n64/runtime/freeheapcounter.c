#include "common/memory.h"
#include "n64/race/racegraphicsbegin.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/text/font.h"

enum {
    FREE_HEAP_COUNTER_EDGE_OFFSET = 1,
    FREE_HEAP_COUNTER_REGION_SIZE = 2,
    FREE_HEAP_COUNTER_FONT_HEIGHT = 5,
    FREE_HEAP_COUNTER_RGB = 0x00ffffff
};

void DrawFreeHeapByteCounter(s32 x, s32 y) {
    BeginFontRendering(&g_pGraphicsCommandWriteCursor);
    SetFontBatchingEnabled(0);
    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                              g_szFreeHeapByteCounterFormat,
                              FONT_ALIGN_CENTER,
                              x - FREE_HEAP_COUNTER_EDGE_OFFSET,
                              y - FREE_HEAP_COUNTER_EDGE_OFFSET,
                              FREE_HEAP_COUNTER_REGION_SIZE,
                              FREE_HEAP_COUNTER_REGION_SIZE,
                              FREE_HEAP_COUNTER_RGB,
                              FREE_HEAP_COUNTER_FONT_HEIGHT,
                              (s32)((u8 *)g_awRaceDepthBuffer - (u8 *)g_pWorkHeapCursor));
    EndFontRendering(&g_pGraphicsCommandWriteCursor);
}
