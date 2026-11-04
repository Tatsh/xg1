#include "audio.h"

void alEnvmixerNew(ALEnvMixer *mixer, ALHeap *heap) {
    alFilterNew(&mixer->filter, alEnvmixerPull, alEnvmixerParam, AL_ENVMIX);
    mixer->state = alHeapDBAlloc(0, 0, heap, 1, sizeof(ENVMIX_STATE));
    mixer->first = A_INIT;
    mixer->motion = AL_STOPPED;
    mixer->volume = 1;
    mixer->leftTarget = 1;
    mixer->rightTarget = 1;
    mixer->currentVolumeLeft = 1;
    mixer->currentVolumeRight = 1;
    mixer->dryAmount = 0;
    mixer->wetAmount = 0;
    mixer->leftRateHigh = 1;
    mixer->leftRateLow = 0;
    mixer->delta = 0;
    mixer->segmentEnd = 0;
    mixer->pan = 0;
    mixer->controlList = 0;
    mixer->controlTail = 0;
    mixer->sources = 0;
}
