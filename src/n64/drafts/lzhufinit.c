#include "n64/drafts/lzhufbyte.h"

void InitializeLzhufByteStream(u32 romAddress) {
    u8 *dmaBanks = g_abResourceStreamDmaBuffers[0];
    u8 *dictionaryByte;
    s32 remaining;

    g_sLzhufByteStreamState.nextRomAddress = romAddress;
    g_pLzhufStreamTransferState = &g_sLzhufByteStreamState;
    g_sLzhufByteStreamState.remainingSize = (u32)-1;
    g_sLzhufByteStreamState.bank = 0;
    g_sLzhufByteStreamState.cursor = 0;
    g_sLzhufByteStreamState.availableSize = 0;
    g_nPendingResourceStreamDmaTransfers = 0;
    g_sLzhufByteStreamState.prefetchSize = RESOURCE_STREAM_BANK_SIZE;
    osInvalDCache(dmaBanks + RESOURCE_STREAM_BANK_SIZE, RESOURCE_STREAM_BANK_SIZE);
    osPiStartDma(&g_adResourceStreamIoMessage,
                 OS_MESG_PRI_NORMAL,
                 OS_READ,
                 g_sLzhufByteStreamState.nextRomAddress,
                 dmaBanks + (1 - g_sLzhufByteStreamState.bank) * RESOURCE_STREAM_BANK_SIZE,
                 RESOURCE_STREAM_BANK_SIZE,
                 &g_adPiDmaCompletionQueue);
    g_nPendingResourceStreamDmaTransfers++;
    g_sLzhufByteStreamState.nextRomAddress += g_sLzhufByteStreamState.prefetchSize;
    g_sLzhufByteStreamState.remainingSize -= g_sLzhufByteStreamState.prefetchSize;
    InitializeLzhufTree();
    g_wLzhufInputBitBuffer = 0;
    g_bLzhufInputBitCount = 0;
    remaining = LZHUF_WINDOW_SIZE - LZHUF_MAX_MATCH - 1;
    dictionaryByte = &g_abLzhufByteWindow[LZHUF_WINDOW_SIZE - LZHUF_MAX_MATCH - 1];
    while (remaining >= 0) {
        *dictionaryByte-- = 0;
        remaining--;
    }
    g_nLzhufDictionaryWriteIndex = LZHUF_WINDOW_SIZE - LZHUF_MAX_MATCH;
    g_nLzhufMatchLength = 0;
    g_nLzhufMatchBytesEmitted = 0;
}
