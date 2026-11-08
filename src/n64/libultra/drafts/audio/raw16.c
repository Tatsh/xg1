#include "n64/libultra/drafts/audio/raw16.h"

enum {
    RAW16_SAMPLE_SHIFT = 1,
    RAW16_DMA_ALIGNMENT = 8,
    RAW16_LOAD_COMMAND = 4,
    RAW16_MOVE_COMMAND = 10,
    RAW16_COMMAND_ADDRESS_MASK = 0xffffff,
    RAW16_COMMAND_HALF_MASK = 0xffff
};

#define RAW16_LOAD(packet, address)                                                                \
    {                                                                                              \
        Acmd *entry = (packet);                                                                    \
        entry->words.w0 = RAW16_LOAD_COMMAND << 24;                                                \
        entry->words.w1 = (u32)(address);                                                          \
    }
#define RAW16_MOVE(packet, source, destination, bytes)                                             \
    {                                                                                              \
        Acmd *entry = (packet);                                                                    \
        entry->words.w0 = (RAW16_MOVE_COMMAND << 24) | ((source) & RAW16_COMMAND_ADDRESS_MASK);    \
        entry->words.w1 = ((u32)(destination) << 16) | ((bytes) & RAW16_COMMAND_HALF_MASK);        \
    }

Acmd *alRaw16Pull(void *state, s16 *output, s32 count, s32 sampleOffset, Acmd *commands) {
    register ALLoadFilter *filter = state;
    Acmd *next = commands;
    s32 samples, bytes, overrun;
    s32 address;
    s32 offset, loadBytes;
    s32 destination, alignment, clearOffset;

    if (count == 0) {
        return next;
    }
    if (filter->loop.end < (u32)(filter->sample + count) && filter->loop.count) {
        samples = filter->loop.end - filter->sample;
        bytes = samples << RAW16_SAMPLE_SHIFT;
        if (bytes > 0) {
            address = filter->dmaProcedure(filter->inputMemory, bytes, filter->dmaState);
            offset = address & (RAW16_DMA_ALIGNMENT - 1);
            loadBytes = bytes + offset;
            loadBytes -= loadBytes & (RAW16_DMA_ALIGNMENT - 1);
            loadBytes += RAW16_DMA_ALIGNMENT;
            aSetBuffer(next++, A_MAIN, *output, 0, loadBytes);
            RAW16_LOAD(next++, address - offset);
        } else {
            offset = 0;
        }
        *output += offset;
        filter->sample = filter->loop.start;
        filter->inputMemory =
            (s32)filter->waveTable->base + (filter->loop.start << RAW16_SAMPLE_SHIFT);
        destination = *output;
        while (samples < count) {
            u32 loopSamples;

            destination += bytes;
            count -= samples;
            if (filter->loop.count != (u32)AL_LOOP_FOREVER && filter->loop.count != 0) {
                filter->loop.count--;
            }
            loopSamples = filter->loop.end - filter->loop.start;
            samples = (u32)count < loopSamples ? count : loopSamples;
            bytes = samples << RAW16_SAMPLE_SHIFT;
            address = filter->dmaProcedure(filter->inputMemory, bytes, filter->dmaState);
            offset = address & (RAW16_DMA_ALIGNMENT - 1);
            if (destination & (RAW16_DMA_ALIGNMENT - 1)) {
                alignment = RAW16_DMA_ALIGNMENT - (destination & (RAW16_DMA_ALIGNMENT - 1));
            } else {
                alignment = 0;
            }
            loadBytes = bytes + offset;
            loadBytes -= loadBytes & (RAW16_DMA_ALIGNMENT - 1);
            loadBytes += RAW16_DMA_ALIGNMENT;
            aSetBuffer(next++, A_MAIN, destination + alignment, 0, loadBytes);
            RAW16_LOAD(next++, address - offset);
            if (offset || alignment) {
                RAW16_MOVE(next++, destination + offset + alignment, destination, bytes);
            }
        }
        filter->sample += count;
        filter->inputMemory += count << RAW16_SAMPLE_SHIFT;
        return next;
    } else {
        bytes = count << RAW16_SAMPLE_SHIFT;
        overrun =
            filter->inputMemory + bytes - (s32)filter->waveTable->base - filter->waveTable->length;
        if (overrun < 0) {
            overrun = 0;
        }
        if (overrun > bytes) {
            overrun = bytes;
        }
        if (overrun < bytes) {
            if (count > 0) {
                address =
                    filter->dmaProcedure(filter->inputMemory, bytes - overrun, filter->dmaState);
                offset = address & (RAW16_DMA_ALIGNMENT - 1);
                loadBytes = bytes - overrun + offset;
                loadBytes -= loadBytes & (RAW16_DMA_ALIGNMENT - 1);
                loadBytes += RAW16_DMA_ALIGNMENT;
                aSetBuffer(next++, A_MAIN, *output, 0, loadBytes);
                RAW16_LOAD(next++, address - offset);
            } else {
                offset = 0;
            }
            *output += offset;
            filter->sample += count;
            filter->inputMemory += bytes;
        } else {
            filter->inputMemory += bytes;
        }
        if (overrun) {
            clearOffset = bytes - overrun;
            if (clearOffset < 0) {
                clearOffset = 0;
            }
            aClearBuffer(next++, *output + clearOffset, overrun);
        }
    }
    return next;
}
