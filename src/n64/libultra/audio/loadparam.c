#include "n64/libultra/audio/loadparam.h"

#include "n64/libultra/drafts/audio/raw16.h"

enum { LOAD_ADPCM_FRAME_BYTES = 9, LOAD_ADPCM_BOOK_SHIFT = 4 };

s32 alLoadParam(void *state, s32 parameter, void *value) {
    ALLoadFilter *filter = state;

    switch (parameter) {
    case AL_FILTER_SET_WAVETABLE:
        filter->waveTable = value;
        filter->inputMemory = (s32)filter->waveTable->base;
        filter->sample = 0;
        switch (filter->waveTable->type) {
        case AL_WAVE_ADPCM:
            filter->filter.pullHandler = alAdpcmPull;
            filter->waveTable->length =
                (filter->waveTable->length / LOAD_ADPCM_FRAME_BYTES) * LOAD_ADPCM_FRAME_BYTES;
            filter->bookSize =
                (filter->waveTable->waveInfo.adpcm.book->order << LOAD_ADPCM_BOOK_SHIFT) *
                filter->waveTable->waveInfo.adpcm.book->predictorCount;
            if (filter->waveTable->waveInfo.adpcm.loop) {
                filter->loop.start = filter->waveTable->waveInfo.adpcm.loop->start;
                filter->loop.end = filter->waveTable->waveInfo.adpcm.loop->end;
                filter->loop.count = filter->waveTable->waveInfo.adpcm.loop->count;
                alCopy(filter->waveTable->waveInfo.adpcm.loop->state,
                       filter->loopState,
                       sizeof(ADPCM_STATE));
            } else {
                filter->loop.count = 0;
                filter->loop.end = 0;
                filter->loop.start = 0;
            }
            break;
        case AL_WAVE_RAW16:
            filter->filter.pullHandler = alRaw16Pull;
            if (filter->waveTable->waveInfo.raw.loop) {
                filter->loop.start = filter->waveTable->waveInfo.raw.loop->start;
                filter->loop.end = filter->waveTable->waveInfo.raw.loop->end;
                filter->loop.count = filter->waveTable->waveInfo.raw.loop->count;
            } else {
                filter->loop.count = 0;
                filter->loop.end = 0;
                filter->loop.start = 0;
            }
            break;
        }
        break;
    case AL_FILTER_RESET:
        filter->lastSample = 0;
        filter->first = A_INIT;
        filter->sample = 0;
        if (filter->waveTable) {
            filter->inputMemory = (s32)filter->waveTable->base;
            if (filter->waveTable->type == AL_WAVE_ADPCM) {
                if (filter->waveTable->waveInfo.adpcm.loop) {
                    filter->loop.count = filter->waveTable->waveInfo.adpcm.loop->count;
                }
            } else if (filter->waveTable->type == AL_WAVE_RAW16) {
                if (filter->waveTable->waveInfo.raw.loop) {
                    filter->loop.count = filter->waveTable->waveInfo.raw.loop->count;
                }
            }
        }
        break;
    }
}
