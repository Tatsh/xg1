#include "n64/libultra/include/audioinit.h"
#include "n64/libultra/include/wavetable.h"

void _bnkfPatchInst(ALInstrument *instrument, u8 *bankBase, s32 unused, u32 sampleRomAddress) {
    ALSound *sound;
    ALWaveTable *wave;
    s32 soundIndex;

    if (instrument->flags) {
        return;
    }
    instrument->flags = AL_BANK_POINTERS_PATCHED;

    for (soundIndex = 0; soundIndex < instrument->soundCount; soundIndex++) {
        sound = (ALSound *)(bankBase + (u32)instrument->sounds[soundIndex]);
        instrument->sounds[soundIndex] = sound;
        if (sound->flags) {
            continue;
        }
        sound->flags = AL_BANK_POINTERS_PATCHED;
        sound->envelope = (ALEnvelope *)(bankBase + (u32)sound->envelope);
        sound->keyMap = (ALKeyMap *)(bankBase + (u32)sound->keyMap);
        wave = (ALWaveTable *)(bankBase + (u32)sound->waveTable);
        sound->waveTable = wave;
        if (wave->flags) {
            continue;
        }
        wave->flags = AL_BANK_POINTERS_PATCHED;
        wave->base += sampleRomAddress;
        if (wave->type == AL_WAVE_ADPCM) {
            wave->waveInfo.adpcm.book = (ALADPCMBook *)(bankBase + (u32)wave->waveInfo.adpcm.book);
            if (wave->waveInfo.adpcm.loop) {
                wave->waveInfo.adpcm.loop =
                    (ALADPCMloop *)(bankBase + (u32)wave->waveInfo.adpcm.loop);
            }
        } else if (wave->type == AL_WAVE_RAW16 && wave->waveInfo.raw.loop) {
            wave->waveInfo.raw.loop = (ALRawLoop *)(bankBase + (u32)wave->waveInfo.raw.loop);
        }
    }
}
