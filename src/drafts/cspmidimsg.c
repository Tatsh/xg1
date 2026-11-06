#include "cspmidimsg.h"

void HandleCompressedSequenceMidiMessage(ALCSPlayer *player, ALAudioEvent *event) {
    u8 status = event->payload.midiEvent.status;
    u8 key = event->payload.midiEvent.data1;
    u8 velocity = event->payload.midiEvent.data2;
    u8 command = status & CSP_MIDI_COMMAND_MASK;
    u8 channel = status & CSP_MIDI_CHANNEL_MASK;
    ALSequenceVoice *voice;
    ALSound *sound;
    ALInstrument *instrument;
    ALVoiceConfig configuration;
    ALAudioEvent nextEvent;
    void *oscillatorState;
    f32 oscillatorValue;
    f32 pitch;
    s32 delay;
    s32 attackTime;
    s16 volume;
    s16 cents;
    u8 pan;
    u8 effectMix;

    switch (command) {
    case CSP_MIDI_NOTE_ON:
        if (velocity != 0) {
            if (player->state != AL_PLAYING) {
                break;
            }
            sound = __lookupSoundQuick((ALSeqPlayer *)player, key, velocity, channel);
            if (!sound) {
                break;
            }
            configuration.priority = player->channels[channel].priority;
            configuration.effectBus = 0;
            configuration.unityPitch = 0;
            voice = __mapVoice((ALSeqPlayer *)player, key, velocity, channel);
            if (!voice) {
                break;
            }
            alSynAllocVoice(player->synthesizer, &voice->voice, &configuration);
            voice->sound = sound;
            voice->envelopePhase = CSP_PHASE_ATTACK;
            voice->phase = player->channels[channel].sustain >= CSP_SUSTAIN_THRESHOLD ?
                               CSP_PHASE_SUSTAIN :
                               CSP_PHASE_NOTE_ON;
            cents = (key - sound->keyMap->keyBase) * CSP_CENTS_PER_SEMITONE + sound->keyMap->detune;
            voice->basePitch = alCents2Ratio(cents);
            voice->envelopeGain = sound->envelope->attackVolume;
            voice->envelopeEndMicroseconds =
                player->currentMicroseconds + sound->envelope->attackTime;
            voice->oscillatorFlags = 0;
            instrument = player->channels[channel].instrument;
            oscillatorValue = AL_VOL_FULL;
            if (instrument->tremoloType && player->initOscillator) {
                delay = player->initOscillator(&oscillatorState,
                                               &oscillatorValue,
                                               instrument->tremoloType,
                                               instrument->tremoloRate,
                                               instrument->tremoloDepth,
                                               instrument->tremoloDelay);
                if (delay) {
                    nextEvent.type = CSP_TREMOLO_EVENT;
                    nextEvent.payload.oscillator.voice = voice;
                    nextEvent.payload.oscillator.state = oscillatorState;
                    alEvtqPostEvent(&player->eventQueue, &nextEvent, delay);
                    voice->oscillatorFlags |= CSP_TREMOLO_ACTIVE;
                }
            }
            voice->tremoloVolume = (u32)oscillatorValue;
            oscillatorValue = 1.0f;
            if (instrument->vibratoType && player->initOscillator) {
                delay = player->initOscillator(&oscillatorState,
                                               &oscillatorValue,
                                               instrument->vibratoType,
                                               instrument->vibratoRate,
                                               instrument->vibratoDepth,
                                               instrument->vibratoDelay);
                if (delay) {
                    nextEvent.type = CSP_VIBRATO_EVENT;
                    nextEvent.payload.oscillator.voice = voice;
                    nextEvent.payload.oscillator.state = oscillatorState;
                    nextEvent.payload.oscillator.channel = channel;
                    alEvtqPostEvent(&player->eventQueue, &nextEvent, delay);
                    voice->oscillatorFlags |= CSP_VIBRATO_ACTIVE;
                }
            }
            voice->vibratoRatio = oscillatorValue;
            pitch = player->channels[channel].pitchBend * voice->basePitch * voice->vibratoRatio;
            effectMix = player->channels[channel].effectMix;
            pan = __vsPan(voice, (ALSeqPlayer *)player);
            volume = __vsVol(voice, (ALSeqPlayer *)player);
            attackTime = sound->envelope->attackTime;
            alSynStartVoiceParams(player->synthesizer,
                                  &voice->voice,
                                  sound->waveTable,
                                  pitch,
                                  volume,
                                  pan,
                                  effectMix,
                                  attackTime);
            nextEvent.type = CSP_ENVELOPE_EVENT;
            nextEvent.payload.voiceRamp.voice = &voice->voice;
            nextEvent.payload.voiceRamp.volume = sound->envelope->decayVolume;
            nextEvent.payload.voiceRamp.rampMicroseconds = sound->envelope->decayTime;
            alEvtqPostEvent(&player->eventQueue, &nextEvent, attackTime);
            if (event->payload.midiEvent.durationTicks) {
                nextEvent.type = CSP_DURATION_NOTE_OFF_EVENT;
                nextEvent.payload.midiEvent.status = channel | CSP_MIDI_NOTE_OFF;
                nextEvent.payload.midiEvent.data1 = key;
                nextEvent.payload.midiEvent.data2 = 0;
                delay = (u32)player->microsecondsPerTick * event->payload.midiEvent.durationTicks;
                alEvtqPostEvent(&player->eventQueue, &nextEvent, delay);
            }
            break;
        }
        /* Fall through. */
    case CSP_MIDI_NOTE_OFF:
        voice = __lookupVoice((ALSeqPlayer *)player, key, channel);
        if (voice) {
            if (voice->phase == CSP_PHASE_SUSTAIN) {
                voice->phase = CSP_PHASE_SUSTAIN_RELEASE;
            } else {
                voice->phase = CSP_PHASE_RELEASE;
                __seqpReleaseVoice(
                    (ALSeqPlayer *)player, &voice->voice, voice->sound->envelope->releaseTime);
            }
        }
        break;
    case CSP_MIDI_KEY_PRESSURE:
        voice = __lookupVoice((ALSeqPlayer *)player, key, channel);
        if (voice) {
            voice->velocity = velocity;
            volume = __vsVol(voice, (ALSeqPlayer *)player);
            delay = __vsDelta(voice, player->currentMicroseconds);
            alSynSetVol(player->synthesizer, &voice->voice, volume, delay);
        }
        break;
    case CSP_MIDI_CHANNEL_PRESSURE:
        for (voice = player->activeVoiceHead; voice; voice = voice->next) {
            if (voice->channel == channel) {
                voice->velocity = key;
                volume = __vsVol(voice, (ALSeqPlayer *)player);
                delay = __vsDelta(voice, player->currentMicroseconds);
                alSynSetVol(player->synthesizer, &voice->voice, volume, delay);
            }
        }
        break;
    case CSP_MIDI_CONTROL_CHANGE:
        switch (key) {
        case CSP_MIDI_PAN:
            player->channels[channel].pan = velocity;
            for (voice = player->activeVoiceHead; voice; voice = voice->next) {
                if (voice->channel == channel) {
                    pan = __vsPan(voice, (ALSeqPlayer *)player);
                    alSynSetPan(player->synthesizer, &voice->voice, pan);
                }
            }
            break;
        case CSP_MIDI_VOLUME:
            player->channels[channel].volume = velocity;
            for (voice = player->activeVoiceHead; voice; voice = voice->next) {
                if (voice->channel == channel && voice->envelopePhase != CSP_PHASE_RELEASE) {
                    volume = __vsVol(voice, (ALSeqPlayer *)player);
                    delay = __vsDelta(voice, player->currentMicroseconds);
                    alSynSetVol(player->synthesizer, &voice->voice, volume, delay);
                }
            }
            break;
        case CSP_MIDI_PRIORITY:
            player->channels[channel].priority = velocity;
            break;
        case CSP_MIDI_SUSTAIN:
            player->channels[channel].sustain = velocity;
            for (voice = player->activeVoiceHead; voice; voice = voice->next) {
                if (voice->channel == channel && voice->phase != CSP_PHASE_RELEASE) {
                    if (velocity >= CSP_SUSTAIN_THRESHOLD) {
                        if (voice->phase == CSP_PHASE_NOTE_ON) {
                            voice->phase = CSP_PHASE_SUSTAIN;
                        }
                    } else if (voice->phase == CSP_PHASE_SUSTAIN) {
                        voice->phase = CSP_PHASE_NOTE_ON;
                    } else if (voice->phase == CSP_PHASE_SUSTAIN_RELEASE) {
                        voice->phase = CSP_PHASE_RELEASE;
                        __seqpReleaseVoice((ALSeqPlayer *)player,
                                           &voice->voice,
                                           voice->sound->envelope->releaseTime);
                    }
                }
            }
            break;
        case CSP_MIDI_EFFECT_MIX:
            player->channels[channel].effectMix = velocity;
            for (voice = player->activeVoiceHead; voice; voice = voice->next) {
                if (voice->channel == channel) {
                    alSynSetFXMix(player->synthesizer, &voice->voice, velocity);
                }
            }
            break;
        }
        break;
    case CSP_MIDI_PROGRAM_CHANGE:
        if (key < player->bank->instrumentCount) {
            __setInstChanState((ALSeqPlayer *)player, player->bank->instruments[key], channel);
        }
        break;
    case CSP_MIDI_PITCH_BEND:
        pitch =
            alCents2Ratio(player->channels[channel].pitchBendRange *
                          ((velocity << CSP_PITCH_BEND_MSB_SHIFT) + key - CSP_PITCH_BEND_CENTER) /
                          CSP_PITCH_BEND_CENTER);
        player->channels[channel].pitchBend = pitch;
        for (voice = player->activeVoiceHead; voice; voice = voice->next) {
            if (voice->channel == channel) {
                alSynSetPitch(player->synthesizer,
                              &voice->voice,
                              voice->basePitch * pitch * voice->vibratoRatio);
            }
        }
        break;
    }
}
