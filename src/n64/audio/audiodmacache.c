#include "n64/audio/audioinit.h"
#include "n64/audio/audiosubmit.h"
#include "n64/libultra/include/os.h"

enum { AUDIO_SAMPLE_DMA_BLOCK_BYTES = 1024, AUDIO_SAMPLE_DMA_ADDRESS_ALIGNMENT = 2 };

s32 GetCachedAudioSampleDmaAddress(s32 romAddress, s32 byteCount, void *state) {
    AudioDmaCacheBlock *block;
    AudioDmaCacheBlock *insertion;
    AudioDmaCacheBlock *head;
    AudioDmaCacheBlock **freeList;
    OSIoMesg *message;
    u8 *data;
    s32 endAddress;
    s32 offset;
    s32 *outstanding;

    block = g_pActiveAudioDmaBlocks;
    insertion = 0;
    endAddress = (s32)((u32)romAddress + (u32)byteCount);
    while (block) {
        s32 blockEnd = (s32)(block->romStart + AUDIO_SAMPLE_DMA_BLOCK_BYTES);

        if (romAddress < (s32)block->romStart) {
            break;
        }
        insertion = block;
        if (blockEnd >= endAddress) {
            block->lastUsedFrame = g_dwAudioDmaFrameCounter;
            data = (u8 *)((unsigned long)block->data + (u32)romAddress - block->romStart);
            return osVirtualToPhysical(data);
        }
        block = (AudioDmaCacheBlock *)block->node.next;
    }

    freeList = &g_pFreeAudioDmaBlocks;
    block = *freeList;
    *freeList = (AudioDmaCacheBlock *)block->node.next;
    alUnlink(&block->node);
    if (insertion) {
        alLink(&block->node, &insertion->node);
    } else {
        head = g_pActiveAudioDmaBlocks;
        if (head) {
            insertion = head;
            g_pActiveAudioDmaBlocks = block;
            block->node.next = &insertion->node;
            block->node.previous = 0;
            insertion->node.previous = &block->node;
        } else {
            g_pActiveAudioDmaBlocks = block;
            block->node.next = 0;
            block->node.previous = 0;
        }
    }

    offset = romAddress & (AUDIO_SAMPLE_DMA_ADDRESS_ALIGNMENT - 1);
    romAddress -= offset;
    block->romStart = romAddress;
    block->lastUsedFrame = g_dwAudioDmaFrameCounter;
    data = block->data;
    outstanding = &g_nOutstandingAudioSampleDmaCount;
    message = &g_adAudioSampleDmaMessages[(*outstanding)++];
    osPiStartDma(message,
                 OS_MESG_PRI_NORMAL,
                 OS_READ,
                 romAddress,
                 data,
                 AUDIO_SAMPLE_DMA_BLOCK_BYTES,
                 &g_sAudioDmaCompletionQueue);
    return osVirtualToPhysical(data) + offset;
}
