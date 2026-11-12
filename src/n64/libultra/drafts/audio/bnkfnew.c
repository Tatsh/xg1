#include "n64/libultra/include/audioinit.h"

void alBnkfNew(ALBankFile *file, u32 sampleRomAddress) {
    ALBank *bank;
    ALInstrument *instrument;
    s32 bankIndex;
    s32 instrumentIndex;
    u8 *base = (u8 *)file;

    if (file->revision != AL_BANK_FILE_REVISION) {
        return;
    }

    for (bankIndex = 0; bankIndex < file->bankCount; bankIndex++) {
        bank = (ALBank *)(base + (u32)file->banks[bankIndex]);
        file->banks[bankIndex] = bank;
        if (!bank || bank->flags) {
            continue;
        }

        bank->flags = AL_BANK_POINTERS_PATCHED;
        instrument = bank->percussion;
        if (instrument) {
            instrument = (ALInstrument *)(base + (u32)instrument);
            bank->percussion = instrument;
            _bnkfPatchInst(instrument, base, 0, sampleRomAddress);
        }

        for (instrumentIndex = 0; instrumentIndex < bank->instrumentCount; instrumentIndex++) {
            instrument = (ALInstrument *)(base + (u32)bank->instruments[instrumentIndex]);
            bank->instruments[instrumentIndex] = instrument;
            if (instrument) {
                _bnkfPatchInst(instrument, base, 0, sampleRomAddress);
            }
        }
    }
}
