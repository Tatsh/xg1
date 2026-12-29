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
    ADPCM_LOOP_COMMAND = 15,
    ADPCM_DECODE_COMMAND = 1,
    ADPCM_PHYSICAL_MASK = 0x1fffffff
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

static Acmd *AppendAdpcmDecodeCommands(Acmd *commands,
                                       ALLoadFilter *filter,
                                       s32 sampleCount,
                                       s32 byteCount,
                                       s16 output,
                                       s16 input,
                                       s32 flags) {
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
    s32 cached;
    s32 decodeCount;
    s32 frames;
    s32 bytes;
    s32 overrun;
    s32 extra;
    s32 samples;
    s32 scratch;
    s32 looping;
    s32 destination;
    s32 restarted = 0;
    s32 nextDestination;
    s32 clearOffset;

    if (count == 0) {
        return next;
    }
    aLoadADPCM(next++,
               filter->bookSize,
               ADPCM_PHYSICAL(filter->waveTable->waveInfo.adpcm.book->coefficients));
    looping = filter->loop.end < (u32)(filter->sample + count) && filter->loop.count != 0;
    samples = looping ? filter->loop.end - filter->sample : count;
    cached = filter->lastSample ? ADPCM_FRAME_SAMPLES - filter->lastSample : 0;
    decodeCount = samples - cached;
    if (decodeCount < 0) {
        decodeCount = 0;
    }
    frames = (decodeCount + ADPCM_FRAME_SAMPLES - 1) >> ADPCM_FRAME_SHIFT;
    bytes = frames * ADPCM_FRAME_BYTES;
    if (looping) {
        next =
            AppendAdpcmDecodeCommands(next, filter, decodeCount, bytes, *output, 0, filter->first);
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
            count -= samples;
            nextDestination = destination + (u32)samples * ADPCM_SAMPLE_BYTES;
            scratch = (destination + ((frames + 1) << (ADPCM_FRAME_SHIFT + 1))) &
                      ~(ADPCM_DMEM_ALIGNMENT - 1);
            destination = nextDestination;
            if (filter->loop.count != (u32)AL_LOOP_FOREVER && filter->loop.count != 0) {
                filter->loop.count--;
            }
            samples = (u32)count < filter->loop.end - filter->loop.start ?
                          count :
                          filter->loop.end - filter->loop.start;
            decodeCount = samples - (ADPCM_FRAME_SAMPLES - filter->lastSample);
            if (decodeCount < 0) {
                decodeCount = 0;
            }
            frames = (decodeCount + ADPCM_FRAME_SAMPLES - 1) >> ADPCM_FRAME_SHIFT;
            bytes = frames * ADPCM_FRAME_BYTES;
            next = AppendAdpcmDecodeCommands(
                next, filter, decodeCount, bytes, scratch, 0, filter->first | ADPCM_LOOP_FLAG);
            aDMEMMove(next++,
                      scratch + filter->lastSample * ADPCM_SAMPLE_BYTES,
                      (u16)destination,
                      samples * ADPCM_SAMPLE_BYTES);
        }
        filter->lastSample = (filter->lastSample + count) & (ADPCM_FRAME_SAMPLES - 1);
        filter->sample += count;
        filter->inputMemory += bytes;
        return next;
    }

    overrun =
        filter->inputMemory + bytes - (s32)filter->waveTable->base - filter->waveTable->length;
    if (overrun < 0) {
        overrun = 0;
    }
    extra = overrun / ADPCM_FRAME_BYTES * ADPCM_FRAME_SAMPLES;
    if (frames * ADPCM_FRAME_SAMPLES + cached < extra) {
        extra = frames * ADPCM_FRAME_SAMPLES + cached;
    }
    bytes -= overrun;
    if (extra - (extra & (ADPCM_FRAME_SAMPLES - 1)) < count) {
        restarted = 1;
        next = AppendAdpcmDecodeCommands(
            next, filter, frames * ADPCM_FRAME_SAMPLES - extra, bytes, *output, 0, filter->first);
        if (filter->lastSample) {
            *output += filter->lastSample * ADPCM_SAMPLE_BYTES;
        } else {
            *output += ADPCM_FRAME_SAMPLES * ADPCM_SAMPLE_BYTES;
        }
        filter->lastSample = (filter->lastSample + count) & (ADPCM_FRAME_SAMPLES - 1);
        filter->sample += count;
        filter->inputMemory += frames * ADPCM_FRAME_BYTES;
    } else {
        filter->lastSample = 0;
        filter->inputMemory += frames * ADPCM_FRAME_BYTES;
    }
    if (extra) {
        filter->lastSample = 0;
        clearOffset =
            restarted ? (frames * ADPCM_FRAME_SAMPLES + cached - extra) * ADPCM_SAMPLE_BYTES : 0;
        aClearBuffer(next++, *output + clearOffset, extra * ADPCM_SAMPLE_BYTES);
    }
    return next;
}
