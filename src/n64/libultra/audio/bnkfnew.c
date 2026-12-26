#include "n64/libultra/include/audioinit.h"
#include "n64/libultra/include/wavetable.h"

/* IDO inlines the wave, sound, and bank helpers but retains their empty entry points. */
static void patchBankWaveTable(ALWaveTable *wave, u8 *base, u32 sampleRomAddress) {
    if (wave->flags) {
        return;
    }
    wave->flags = AL_BANK_POINTERS_PATCHED;
    wave->base += sampleRomAddress;
    if (wave->type == AL_WAVE_ADPCM) {
        wave->waveInfo.adpcm.book = (ALADPCMBook *)(base + (u32)wave->waveInfo.adpcm.book);
        if (wave->waveInfo.adpcm.loop) {
            wave->waveInfo.adpcm.loop = (ALADPCMloop *)(base + (u32)wave->waveInfo.adpcm.loop);
        }
    } else if (wave->type == AL_WAVE_RAW16 && wave->waveInfo.raw.loop) {
        wave->waveInfo.raw.loop = (ALRawLoop *)(base + (u32)wave->waveInfo.raw.loop);
    }
}

static void patchBankSound(ALSound *sound, u8 *base, u32 sampleRomAddress) {
    if (sound->flags) {
        return;
    }
    sound->flags = AL_BANK_POINTERS_PATCHED;
    sound->envelope = (ALEnvelope *)(base + (u32)sound->envelope);
    sound->keyMap = (ALKeyMap *)(base + (u32)sound->keyMap);
    sound->waveTable = (ALWaveTable *)(base + (u32)sound->waveTable);
    patchBankWaveTable(sound->waveTable, base, sampleRomAddress);
}

/* IDO passes the sample address in a3 at both call sites, leaving a2 free. */
static void _bnkfPatchInst(ALInstrument *instrument, u8 *base, u32 sampleRomAddress) {
    s32 soundIndex;

    if (instrument->flags) {
        return;
    }
    instrument->flags = AL_BANK_POINTERS_PATCHED;

    for (soundIndex = 0; soundIndex < instrument->soundCount; soundIndex++) {
        instrument->sounds[soundIndex] = (ALSound *)(base + (u32)instrument->sounds[soundIndex]);
        patchBankSound(instrument->sounds[soundIndex], base, sampleRomAddress);
    }
}

static void patchAudioBank(ALBank *bank, u8 *base, u32 sampleRomAddress) {
    s32 instrumentIndex;

    if (bank->flags) {
        return;
    }
    bank->flags = AL_BANK_POINTERS_PATCHED;
    if (bank->percussion) {
        bank->percussion = (ALInstrument *)(base + (u32)bank->percussion);
        _bnkfPatchInst(bank->percussion, base, sampleRomAddress);
    }
    for (instrumentIndex = 0; instrumentIndex < bank->instrumentCount; instrumentIndex++) {
        bank->instruments[instrumentIndex] =
            (ALInstrument *)(base + (u32)bank->instruments[instrumentIndex]);
        if (bank->instruments[instrumentIndex]) {
            _bnkfPatchInst(bank->instruments[instrumentIndex], base, sampleRomAddress);
        }
    }
}

void alBnkfNew(ALBankFile *file, u32 sampleRomAddress) {
    s32 bankIndex;
    u8 *base = (u8 *)file;

    if (file->revision != AL_BANK_FILE_REVISION) {
        return;
    }
    for (bankIndex = 0; bankIndex < file->bankCount; bankIndex++) {
        file->banks[bankIndex] = (ALBank *)(base + (u32)file->banks[bankIndex]);
        if (file->banks[bankIndex]) {
            patchAudioBank(file->banks[bankIndex], base, sampleRomAddress);
        }
    }
}
