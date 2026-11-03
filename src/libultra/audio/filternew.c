#include "audio.h"

void alFilterNew(ALFilter *filter,
                 ALFilterPullHandler *pullHandler,
                 ALFilterParameterHandler *parameterHandler,
                 u32 type) {
    filter->source = 0;
    filter->pullHandler = pullHandler;
    filter->parameterHandler = parameterHandler;
    filter->inputDmem = 0;
    filter->outputDmem = 0;
    filter->type = type;
}
