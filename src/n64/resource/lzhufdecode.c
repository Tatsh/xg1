#include "n64/resource/lzhufbits.h"

static __inline__ s32 DecodeLzhufCharacter(void) {
    u16 node;
    s16 symbol;
    s16 updateNode;
    s16 frequency;
    s16 swapNode;
    s16 oldChild;
    u16 newChild;
    u32 inputByte;

    node = g_awLzhufNodeChildren[LZHUF_ROOT];
    while (node < LZHUF_TREE_SIZE) {
        REFILL_LZHUF_BITS(s32);
        inputByte = g_wLzhufInputBitBuffer;
        node += inputByte >> 15;
        node = g_awLzhufNodeChildren[node];
        g_wLzhufInputBitBuffer = inputByte << 1;
        g_bLzhufInputBitCount--;
    }
    node -= LZHUF_TREE_SIZE;
    symbol = node;
    if (g_awLzhufNodeFrequencies[LZHUF_ROOT] == LZHUF_REBUILD_FREQUENCY) {
        RebuildLzhufTree();
    }
    updateNode = g_anLzhufNodeParents[symbol + LZHUF_TREE_SIZE];
    do {
        frequency = ++g_awLzhufNodeFrequencies[updateNode];
        if (frequency > g_awLzhufNodeFrequencies[swapNode = updateNode + 1]) {
            while (g_awLzhufNodeFrequencies[++swapNode] < frequency) {
            }
            swapNode--;
            g_awLzhufNodeFrequencies[updateNode] = g_awLzhufNodeFrequencies[swapNode];
            g_awLzhufNodeFrequencies[swapNode] = frequency;
            oldChild = g_awLzhufNodeChildren[updateNode];
            g_anLzhufNodeParents[oldChild] = swapNode;
            if (oldChild < LZHUF_TREE_SIZE) {
                g_anLzhufNodeParents[oldChild + 1] = swapNode;
            }
            newChild = g_awLzhufNodeChildren[swapNode];
            g_awLzhufNodeChildren[swapNode] = oldChild;
            g_anLzhufNodeParents[(s16)newChild] = updateNode;
            if ((s16)newChild < LZHUF_TREE_SIZE) {
                g_anLzhufNodeParents[(s16)newChild + 1] = updateNode;
            }
            g_awLzhufNodeChildren[updateNode] = newChild;
            updateNode = swapNode;
        }
        updateNode = g_anLzhufNodeParents[updateNode];
    } while (updateNode != 0);
    return (s16)node;
}

static __inline__ s32 DecodeLzhufByte(void) {
    s32 inputBits;

    while (g_bLzhufInputBitCount <= 8) {
        s32 positionByte;
        ResourceStreamState *input = g_pLzhufStreamTransferState;
        if (input->cursor >= input->availableSize) {
            positionByte = ReadLzssStreamByte(input);
        } else {
            positionByte = g_abResourceStreamDmaBuffers[input->bank][input->cursor++];
        }
        inputBits = (s16)positionByte;
        inputBits = inputBits == RESOURCE_STREAM_END ? 0 : inputBits;
        g_wLzhufInputBitBuffer |= inputBits << (8 - g_bLzhufInputBitCount);
        g_bLzhufInputBitCount += 8;
    }
    inputBits = g_wLzhufInputBitBuffer >> 8;
    g_wLzhufInputBitBuffer <<= 8;
    g_bLzhufInputBitCount -= 8;
    return inputBits;
}

void DecodeLzhufStream(u32 romAddress, void *destination, u32 decodedSize) {
    u8 window[LZHUF_WINDOW_SIZE + LZHUF_MAX_MATCH - 1];
    ResourceStreamState stream;
    OSMesg message;
    u8 *output = destination;
    u8 *dmaBanks = g_abResourceStreamDmaBuffers[0];
    u32 dmaAddress;
    s16 index;
    u16 writePosition;
    u32 produced;
    s16 character;
    u16 prefix;
    u16 remainingBits;
    u16 highDistance;
    s16 sourcePosition;
    s16 length;
    u32 inputByte;

    stream.nextRomAddress = romAddress;
    g_pLzhufStreamTransferState = &stream;
    stream.remainingSize = (u32)-1;
    stream.bank = 0;
    stream.cursor = 0;
    stream.availableSize = 0;
    g_nPendingResourceStreamDmaTransfers = 0;
    stream.prefetchSize = RESOURCE_STREAM_BANK_SIZE;
    osInvalDCache(dmaBanks + RESOURCE_STREAM_BANK_SIZE, RESOURCE_STREAM_BANK_SIZE);
    dmaAddress = stream.nextRomAddress;
    osPiStartDma(&g_adResourceStreamIoMessage,
                 OS_MESG_PRI_NORMAL,
                 OS_READ,
                 dmaAddress,
                 dmaBanks + (1 - stream.bank) * RESOURCE_STREAM_BANK_SIZE,
                 RESOURCE_STREAM_BANK_SIZE,
                 &g_adPiDmaCompletionQueue);
    g_nPendingResourceStreamDmaTransfers++;
    stream.nextRomAddress += stream.prefetchSize;
    stream.remainingSize -= stream.prefetchSize;
    InitializeLzhufTree();
    g_wLzhufInputBitBuffer = 0;
    g_bLzhufInputBitCount = 0;
    {
        s16 clearIndex;

        for (clearIndex = 0; clearIndex < LZHUF_WINDOW_SIZE - LZHUF_MAX_MATCH; clearIndex++) {
            window[clearIndex] = 0;
        }
    }
    writePosition = LZHUF_WINDOW_SIZE - LZHUF_MAX_MATCH;
    produced = 0;
    while (produced < decodedSize) {
        character = DecodeLzhufCharacter();
        if (character < LZHUF_LITERAL_COUNT) {
            *output++ = character;
            window[writePosition++] = character;
            writePosition &= LZHUF_WINDOW_SIZE - 1;
            produced++;
        } else {
            prefix = DecodeLzhufByte();
            highDistance = g_abLzhufPositionCodes[prefix] << LZHUF_POSITION_LOW_BITS;
            remainingBits = g_abLzhufPositionLengths[prefix];
            remainingBits -= 2;
            while (remainingBits--) {
                REFILL_LZHUF_BITS(s32);
                inputByte = g_wLzhufInputBitBuffer;
                g_wLzhufInputBitBuffer = inputByte << 1;
                g_bLzhufInputBitCount--;
                prefix = (inputByte >> 15) | (prefix << 1);
            }
            sourcePosition =
                (writePosition - (highDistance | (prefix & LZHUF_POSITION_LOW_MASK)) - 1) &
                (LZHUF_WINDOW_SIZE - 1);
            length = character - (LZHUF_LITERAL_COUNT - LZHUF_MATCH_THRESHOLD - 1);
            /* The original copies complete matches even beyond decodedSize. */
            for (index = 0; index < length; index++) {
                character = window[(sourcePosition + index) & (LZHUF_WINDOW_SIZE - 1)];
                *output++ = character;
                window[writePosition++] = character;
                writePosition &= LZHUF_WINDOW_SIZE - 1;
                produced++;
            }
        }
    }
    while (g_nPendingResourceStreamDmaTransfers > 0) {
        osRecvMesg(&g_adPiDmaCompletionQueue, &message, OS_MESG_BLOCK);
        g_nPendingResourceStreamDmaTransfers--;
    }
}
