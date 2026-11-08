#include "n64/libultra/drafts/audio/raw16.h"

enum { RAW16_SAMPLE_SHIFT = 1, RAW16_DMA_ALIGNMENT = 8 };

Acmd *alRaw16Pull(void *state, s16 *output, s32 count, s32 sampleOffset, Acmd *commands) {
    register ALLoadFilter *filter = state;
    Acmd *next = commands;
    s32 remaining, bytes;
    s32 address;
    s32 offset, loadBytes;
    s32 destination, alignment, clearOffset;

    if (count == 0) {
        return next;
    }
    if (filter->loop.end < (u32)(filter->sample + count) && filter->loop.count) {
        remaining = filter->loop.end - filter->sample;
        bytes = remaining << RAW16_SAMPLE_SHIFT;
        if (remaining > 0) {
            address = filter->dmaProcedure(filter->inputMemory, bytes, filter->dmaState);
            offset = address & (RAW16_DMA_ALIGNMENT - 1);
            loadBytes = bytes + offset;
            loadBytes -= loadBytes & (RAW16_DMA_ALIGNMENT - 1);
            loadBytes += RAW16_DMA_ALIGNMENT;
            aSetBuffer(next++, A_MAIN, *output, 0, loadBytes);
            aLoadBuffer(next++, address - offset);
        } else {
            offset = 0;
        }
        *output += offset;
        filter->inputMemory =
            (s32)filter->waveTable->base + (filter->loop.start << RAW16_SAMPLE_SHIFT);
        filter->sample = filter->loop.start;
        destination = *output;
        while (remaining < count) {
            u32 loopSamples;

            destination += bytes;
            count -= remaining;
            if (filter->loop.count != (u32)AL_LOOP_FOREVER && filter->loop.count != 0) {
                filter->loop.count--;
            }
            loopSamples = filter->loop.end - filter->loop.start;
            remaining = (u32)count < loopSamples ? count : loopSamples;
            bytes = remaining << RAW16_SAMPLE_SHIFT;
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
            aLoadBuffer(next++, address - offset);
            if (offset || alignment) {
                aDMEMMove(next++, destination + offset + alignment, destination, bytes);
            }
        }
        filter->sample += count;
        filter->inputMemory += count << RAW16_SAMPLE_SHIFT;
        return next;
    } else {
        bytes = count << RAW16_SAMPLE_SHIFT;
        remaining =
            filter->inputMemory + bytes - (s32)filter->waveTable->base - filter->waveTable->length;
        if (remaining < 0) {
            remaining = 0;
        }
        if (remaining > bytes) {
            remaining = bytes;
        }
        if (remaining < bytes) {
            if (count > 0) {
                loadBytes = bytes - remaining;
                address = filter->dmaProcedure(filter->inputMemory, loadBytes, filter->dmaState);
                offset = address & (RAW16_DMA_ALIGNMENT - 1);
                loadBytes += offset;
                loadBytes -= loadBytes & (RAW16_DMA_ALIGNMENT - 1);
                loadBytes += RAW16_DMA_ALIGNMENT;
                aSetBuffer(next++, A_MAIN, *output, 0, loadBytes);
                aLoadBuffer(next++, address - offset);
            } else {
                offset = 0;
            }
            *output += offset;
            filter->sample += count;
            filter->inputMemory += bytes;
        } else {
            filter->inputMemory += bytes;
        }
        if (remaining) {
            clearOffset = bytes - remaining;
            if (clearOffset < 0) {
                clearOffset = 0;
            }
            aClearBuffer(next++, *output + clearOffset, remaining);
        }
    }
    return next;
}
