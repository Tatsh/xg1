#include "audio.h"

void alSeqFileNew(ALSeqFile *file, u32 romBase) {
    s32 index;

    for (index = 0; index < file->sequenceCount; index++) {
        file->sequences[index].romAddress += romBase;
    }
}
