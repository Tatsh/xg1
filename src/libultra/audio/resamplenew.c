#include "audio.h"

void alResampleNew(ALResampler *resampler, ALHeap *heap) {
    alFilterNew(&resampler->filter, alResamplePull, alResampleParam, AL_RESAMPLE);
    resampler->state = alHeapDBAlloc(0, 0, heap, 1, sizeof(RESAMPLE_STATE));
    resampler->first = A_INIT;
    resampler->motion = AL_STOPPED;
    resampler->unityPitch = 0;
    resampler->controlList = 0;
    resampler->controlTail = 0;
    resampler->delta = 0.0f;
    resampler->ratio = 1.0f;
}
