#include "n64/libultra/include/wavetable.h"

enum {
    ADPCM_FRAME_SAMPLES = 16,
    ADPCM_FRAME_BYTES = 9,
    ADPCM_FRAME_SHIFT = 4,
    ADPCM_SAMPLE_BYTES = 2,
    ADPCM_DMA_ALIGNMENT = 8,
    ADPCM_DMEM_ALIGNMENT = 32,
    ADPCM_LOOP_FLAG = 2,
    ADPCM_LOAD_COMMAND = 4,
    ADPCM_MOVE_COMMAND = 10,
    ADPCM_LOOP_COMMAND = 15,
    ADPCM_DECODE_COMMAND = 1,
    ADPCM_PHYSICAL_MASK = 0x1fffffff,
    ADPCM_COMMAND_ADDRESS_MASK = 0xffffff,
    ADPCM_COMMAND_HALF_MASK = 0xffff
};

#define ADPCM_PHYSICAL(address) ((u32)(address) & ADPCM_PHYSICAL_MASK)
#define ADPCM_LOAD(packet, address)                                                                \
    {                                                                                              \
        Acmd *entry = (packet);                                                                    \
        entry->words.w0 = ADPCM_LOAD_COMMAND << 24;                                                \
        entry->words.w1 = (u32)(address);                                                          \
    }
#define ADPCM_SET_LOOP(packet, address)                                                            \
    {                                                                                              \
        Acmd *entry = (packet);                                                                    \
        entry->words.w0 = ADPCM_LOOP_COMMAND << 24;                                                \
        entry->words.w1 = (u32)(address);                                                          \
    }
#define ADPCM_RUN(packet, flags, address)                                                          \
    {                                                                                              \
        Acmd *entry = (packet);                                                                    \
        entry->words.w0 = (ADPCM_DECODE_COMMAND << 24) | (((flags) & 255) << 16);                  \
        entry->words.w1 = (u32)(address);                                                          \
    }
#define ADPCM_MOVE(packet, source, destination, bytes)                                             \
    {                                                                                              \
        Acmd *entry = (packet);                                                                    \
        entry->words.w0 = (ADPCM_MOVE_COMMAND << 24) | ((source) & ADPCM_COMMAND_ADDRESS_MASK);    \
        entry->words.w1 = ((destination) << 16) | ((bytes) & ADPCM_COMMAND_HALF_MASK);             \
    }

static Acmd *AppendAdpcmDecodeCommands(Acmd *commands,
                                       s32 byteCount,
                                       ALLoadFilter *filter,
                                       s32 flags,
                                       s16 output,
                                       s16 input,
                                       s32 sampleCount) {
    s32 address, offset;

    if (byteCount > 0) {
        address = filter->dmaProcedure(filter->inputMemory, byteCount, filter->dmaState);
        offset = address & (ADPCM_DMA_ALIGNMENT - 1);
        byteCount += offset;
        aSetBuffer(commands++,
                   A_MAIN,
                   input,
                   0,
                   byteCount - (byteCount & (ADPCM_DMA_ALIGNMENT - 1)) + ADPCM_DMA_ALIGNMENT);
        ADPCM_LOAD(commands++, address - offset);
    } else {
        offset = 0;
    }
    if (flags & ADPCM_LOOP_FLAG) {
        ADPCM_SET_LOOP(commands++, ADPCM_PHYSICAL(filter->loopState));
    }
    aSetBuffer(commands++, A_MAIN, input + offset, output, sampleCount * ADPCM_SAMPLE_BYTES);
    ADPCM_RUN(commands++, flags, ADPCM_PHYSICAL(filter->state));
    filter->first = A_CONTINUE;
    return commands;
}

Acmd *alAdpcmPull(void *state, s16 *output, s32 count, s32 sampleOffset, Acmd *commands) {
    ALLoadFilter *filter = state;
    Acmd *next = commands;
    s32 looping, samples;
    s32 cached;
    s32 decodeCount, frames, bytes;
    s32 destination, scratch;
    s32 remaining, overrun, extra, availableBytes, clearOffset;
    s32 restarted = 0;

    if (count == 0) {
        return next;
    }
    aLoadADPCM(next++,
               filter->bookSize,
               ADPCM_PHYSICAL(filter->waveTable->waveInfo.adpcm.book->coefficients));
    cached = 0;
    looping = filter->loop.end < (u32)(filter->sample + count) && filter->loop.count != 0;
    samples = looping ? filter->loop.end - filter->sample : count;
    if (filter->lastSample) {
        cached = ADPCM_FRAME_SAMPLES - filter->lastSample;
    }
    decodeCount = samples - cached;
    if (decodeCount < 0) {
        decodeCount = 0;
    }
    if (looping) {
        frames = (decodeCount + ADPCM_FRAME_SAMPLES - 1) >> ADPCM_FRAME_SHIFT;
        bytes = frames * ADPCM_FRAME_BYTES;
        next =
            AppendAdpcmDecodeCommands(next, bytes, filter, filter->first, *output, 0, decodeCount);
        if (filter->lastSample) {
            *output += filter->lastSample * ADPCM_SAMPLE_BYTES;
        } else {
            *output += ADPCM_FRAME_SAMPLES * ADPCM_SAMPLE_BYTES;
        }
        filter->lastSample = filter->loop.start & (ADPCM_FRAME_SAMPLES - 1);
        filter->inputMemory = (s32)filter->waveTable->base +
                              (filter->loop.start >> ADPCM_FRAME_SHIFT) * ADPCM_FRAME_BYTES +
                              ADPCM_FRAME_BYTES;
        filter->sample = filter->loop.start;
        destination = *output;
        while (samples < count) {
            scratch = (destination + (frames + 1) * ADPCM_FRAME_SAMPLES * ADPCM_SAMPLE_BYTES) &
                      ~(ADPCM_DMEM_ALIGNMENT - 1);
            count -= samples;
            destination += samples * ADPCM_SAMPLE_BYTES;
            if (filter->loop.count != (u32)AL_LOOP_FOREVER && filter->loop.count != 0) {
                filter->loop.count--;
            }
            samples = (u32)count < filter->loop.end - filter->loop.start ?
                          count :
                          filter->loop.end - filter->loop.start;
            decodeCount = samples + filter->lastSample - ADPCM_FRAME_SAMPLES;
            if (decodeCount < 0) {
                decodeCount = 0;
            }
            frames = (decodeCount + ADPCM_FRAME_SAMPLES - 1) >> ADPCM_FRAME_SHIFT;
            bytes = frames * ADPCM_FRAME_BYTES;
            next = AppendAdpcmDecodeCommands(
                next, bytes, filter, filter->first | ADPCM_LOOP_FLAG, scratch, 0, decodeCount);
            ADPCM_MOVE(next++,
                       scratch + filter->lastSample * ADPCM_SAMPLE_BYTES,
                       destination,
                       samples * ADPCM_SAMPLE_BYTES);
        }
        filter->lastSample = (filter->lastSample + count) & (ADPCM_FRAME_SAMPLES - 1);
        filter->sample += count;
        filter->inputMemory += bytes;
    } else {
        frames = (decodeCount + ADPCM_FRAME_SAMPLES - 1) >> ADPCM_FRAME_SHIFT;
        bytes = frames * ADPCM_FRAME_BYTES;
        remaining = filter->inputMemory + bytes;
        overrun = remaining - (s32)filter->waveTable->base - filter->waveTable->length;
        if (overrun < 0) {
            overrun = 0;
        }
        extra = overrun / ADPCM_FRAME_BYTES * ADPCM_FRAME_SAMPLES;
        if (frames * ADPCM_FRAME_SAMPLES + cached < extra) {
            extra = frames * ADPCM_FRAME_SAMPLES + cached;
        }
        availableBytes = bytes - overrun;
        if (extra - (extra & (ADPCM_FRAME_SAMPLES - 1)) < count) {
            restarted = 1;
            next = AppendAdpcmDecodeCommands(next,
                                             availableBytes,
                                             filter,
                                             filter->first,
                                             *output,
                                             0,
                                             frames * ADPCM_FRAME_SAMPLES - extra);
            if (filter->lastSample) {
                *output += filter->lastSample * ADPCM_SAMPLE_BYTES;
            } else {
                *output += ADPCM_FRAME_SAMPLES * ADPCM_SAMPLE_BYTES;
            }
            filter->lastSample = (filter->lastSample + count) & (ADPCM_FRAME_SAMPLES - 1);
            filter->sample += count;
            filter->inputMemory += bytes;
        } else {
            filter->lastSample = 0;
            filter->inputMemory = remaining;
        }
        if (extra) {
            filter->lastSample = 0;
            clearOffset = restarted ?
                              (frames * ADPCM_FRAME_SAMPLES + cached - extra) * ADPCM_SAMPLE_BYTES :
                              0;
            aClearBuffer(next++, *output + clearOffset, extra * ADPCM_SAMPLE_BYTES);
        }
    }
    return next;
}
