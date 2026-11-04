#include "audio.h"

void alSaveNew(ALSaveFilter *filter) {
    alFilterNew(&filter->filter,
                (ALFilterPullHandler *)alSavePull,
                (ALFilterParameterHandler *)alSaveParam,
                3);
    filter->outputBuffer = 0;
    filter->firstFrame = 1;
}
