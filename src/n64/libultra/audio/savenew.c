#include "audio.h"

void alSaveNew(ALSaveFilter *filter) {
    alFilterNew(&filter->filter, alSavePull, alSaveParam, AL_SAVE);
    filter->outputAddress = 0;
    filter->firstFrame = 1;
}
