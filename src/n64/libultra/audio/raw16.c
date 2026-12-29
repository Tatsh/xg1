#include "n64/libultra/audio/raw16.h"

enum { RAW16_SAMPLE_SHIFT = 1, RAW16_DMA_ALIGNMENT = 8 };

Acmd *alRaw16Pull(void *state, s16 *output, s32 count, s32 sampleOffset, Acmd *commands) {
    Acmd *next = commands;
    s32 bytes;
    s32 address;
    s32 sourceAlignment;
    s32 destinationAlignment;
    s32 overflow;
    s32 clearOffset;
    s32 samples;
    s32 destination;
    ALLoadFilter *filter = state;

    if (count == 0) {
        return next;
    }
    if (filter->loop.end < (u32)(filter->sample + count) && filter->loop.count) {
        samples = filter->loop.end - filter->sample;
        bytes = samples << RAW16_SAMPLE_SHIFT;
        if (samples > 0) {
            address = filter->dmaProcedure(filter->inputMemory, bytes, filter->dmaState);
            sourceAlignment = address & (RAW16_DMA_ALIGNMENT - 1);
            bytes += sourceAlignment;
            aSetBuffer(next++,
                       A_MAIN,
                       *output,
                       0,
                       bytes - (bytes & (RAW16_DMA_ALIGNMENT - 1)) + RAW16_DMA_ALIGNMENT);
            aLoadBuffer(next++, address - sourceAlignment);
        } else {
            sourceAlignment = 0;
        }
        *output += sourceAlignment;
        filter->inputMemory =
            (s32)filter->waveTable->base + (filter->loop.start << RAW16_SAMPLE_SHIFT);
        filter->sample = filter->loop.start;
        destination = *output;
        while (samples < count) {
            destination += samples << RAW16_SAMPLE_SHIFT;
            count -= samples;
            if (filter->loop.count != (u32)AL_LOOP_FOREVER && filter->loop.count != 0) {
                filter->loop.count--;
            }
            samples = (u32)count < filter->loop.end - filter->loop.start ?
                          count :
                          filter->loop.end - filter->loop.start;
            bytes = samples << RAW16_SAMPLE_SHIFT;
            address = filter->dmaProcedure(filter->inputMemory, bytes, filter->dmaState);
            sourceAlignment = address & (RAW16_DMA_ALIGNMENT - 1);
            bytes += sourceAlignment;
            if (destination & (RAW16_DMA_ALIGNMENT - 1)) {
                destinationAlignment =
                    RAW16_DMA_ALIGNMENT - (destination & (RAW16_DMA_ALIGNMENT - 1));
            } else {
                destinationAlignment = 0;
            }
            aSetBuffer(next++,
                       A_MAIN,
                       destination + destinationAlignment,
                       0,
                       bytes - (bytes & (RAW16_DMA_ALIGNMENT - 1)) + RAW16_DMA_ALIGNMENT);
            aLoadBuffer(next++, address - sourceAlignment);
            if (sourceAlignment || destinationAlignment) {
                aDMEMMove(next++,
                          destination + sourceAlignment + destinationAlignment,
                          destination,
                          samples << RAW16_SAMPLE_SHIFT);
            }
        }
        filter->sample += count;
        filter->inputMemory += count << RAW16_SAMPLE_SHIFT;
        return next;
    }

    bytes = count << RAW16_SAMPLE_SHIFT;
    overflow =
        filter->inputMemory + bytes - ((s32)filter->waveTable->base + filter->waveTable->length);
    if (overflow < 0) {
        overflow = 0;
    }
    if (overflow > bytes) {
        overflow = bytes;
    }
    if (overflow < bytes) {
        if (count > 0) {
            bytes -= overflow;
            address = filter->dmaProcedure(filter->inputMemory, bytes, filter->dmaState);
            sourceAlignment = address & (RAW16_DMA_ALIGNMENT - 1);
            bytes += sourceAlignment;
            aSetBuffer(next++,
                       A_MAIN,
                       *output,
                       0,
                       bytes - (bytes & (RAW16_DMA_ALIGNMENT - 1)) + RAW16_DMA_ALIGNMENT);
            aLoadBuffer(next++, address - sourceAlignment);
        } else {
            sourceAlignment = 0;
        }
        *output += sourceAlignment;
        filter->sample += count;
        filter->inputMemory += count << RAW16_SAMPLE_SHIFT;
    } else {
        filter->inputMemory += count << RAW16_SAMPLE_SHIFT;
    }
    if (overflow) {
        clearOffset = (count << RAW16_SAMPLE_SHIFT) - overflow;
        if (clearOffset < 0) {
            clearOffset = 0;
        }
        aClearBuffer(next++, clearOffset + *output, overflow);
    }
    return next;
}
