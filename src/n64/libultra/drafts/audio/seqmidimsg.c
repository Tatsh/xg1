#include "seqmidimsg.h"

enum {
    MIDI_META_STATUS = 0xff,
    MIDI_TEMPO_META_TYPE = 0x51,
    MIDI_TEMPO_HIGH_SHIFT = 16,
    MIDI_TEMPO_MIDDLE_SHIFT = 8
};

/** Apply a MIDI tempo meta-event to the sequence player's tick duration.
 * @ghidraAddress USA: 0x80082b4c
 */
static void __handleMetaMsg(ALSeqPlayer *player, ALAudioEvent *event) {
    ALSequenceTempoPayload *meta;
    s32 tempo;
    f32 microsecondsPerQuarterNote;

    if (event->payload.tempoEvent.status != MIDI_META_STATUS) {
        return;
    }
    meta = &event->payload.tempoEvent;
    if (meta->type == MIDI_TEMPO_META_TYPE) {
        tempo = (meta->tempoHigh << MIDI_TEMPO_HIGH_SHIFT) |
                (meta->tempoMiddle << MIDI_TEMPO_MIDDLE_SHIFT) | meta->tempoLow;
        microsecondsPerQuarterNote = tempo;
        if (player->sequence) {
            player->microsecondsPerTick =
                (f32)microsecondsPerQuarterNote * player->sequence->quarterNotesPerTick;
        } else {
            player->microsecondsPerTick = SEQP_DEFAULT_MICROSECONDS_PER_TICK;
        }
    }
}

/** Apply a MIDI channel message to the sequence player's channels and voices.
 * @ghidraAddress USA: 0x80082dec
 */
static void HandleStandardSequenceMidiMessage(ALSeqPlayer *player, ALAudioEvent *event) {
    /* IDO reserves a frame slot for every declared local. The unused locals account for the
     * retail slot layout. */
    ALVoice *synthesizerVoice;
    ALSequenceVoice *voice;
    s32 command;
    u8 status;
    u8 key;
    u8 velocity;
    u8 data1;
    u8 data2;
    ALSequenceMidiPayload *midi = &event->payload.midiEvent;
    s16 volume;
    ALAudioEvent nextEvent;
    s32 delay;
    ALSequenceVoice *state;
    u8 pan;
    ALFxRef effect;
    ALVoiceConfig configuration;
    ALSound *sound;
    s16 cents;
    f32 pitch;
    f32 oscillatorValue;
    u8 effectMix;
    void *oscillatorState;
    ALInstrument *instrument;

    command = midi->status & AL_MIDI_StatusMask;
    status = midi->status & AL_MIDI_ChannelMask;
    data1 = key = midi->data1;
    data2 = velocity = midi->data2;
    switch (command) {
    case AL_MIDI_NoteOn:
        if (velocity != 0) {
            if (player->state != AL_PLAYING) {
                break;
            }
            sound = __lookupSoundQuick(player, key, velocity, status);
            if (!sound) {
                break;
            }
            configuration.priority = player->channels[status].priority;
            configuration.effectBus = 0;
            configuration.unityPitch = 0;
            voice = __mapVoice(player, key, velocity, status);
            if (!voice) {
                break;
            }
            alSynAllocVoice(player->synthesizer, &voice->voice, &configuration);
            voice->sound = sound;
            voice->envelopePhase = SEQP_PHASE_ATTACK;
            voice->phase = player->channels[status].sustain >= SEQP_SUSTAIN_THRESHOLD ?
                               SEQP_PHASE_SUSTAIN :
                               SEQP_PHASE_NOTE_ON;
            cents =
                (key - sound->keyMap->keyBase) * SEQP_CENTS_PER_SEMITONE + sound->keyMap->detune;
            voice->basePitch = alCents2Ratio(cents);
            voice->envelopeGain = sound->envelope->attackVolume;
            voice->envelopeEndMicroseconds =
                player->currentMicroseconds + sound->envelope->attackTime;
            voice->oscillatorFlags = 0;
            instrument = player->channels[status].instrument;
            oscillatorValue = AL_VOL_FULL;
            if (instrument->tremoloType && player->initOscillator) {
                delay = player->initOscillator(&oscillatorState,
                                               &oscillatorValue,
                                               instrument->tremoloType,
                                               instrument->tremoloRate,
                                               instrument->tremoloDepth,
                                               instrument->tremoloDelay);
                if (delay) {
                    nextEvent.type = AL_TREM_OSC_EVT;
                    nextEvent.payload.oscillator.voice = voice;
                    nextEvent.payload.oscillator.state = oscillatorState;
                    alEvtqPostEvent(&player->eventQueue, &nextEvent, delay);
                    voice->oscillatorFlags |= AL_OSC_TREMOLO;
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
                    nextEvent.type = AL_VIB_OSC_EVT;
                    nextEvent.payload.oscillator.voice = voice;
                    nextEvent.payload.oscillator.state = oscillatorState;
                    nextEvent.payload.oscillator.channel = status;
                    alEvtqPostEvent(&player->eventQueue, &nextEvent, delay);
                    voice->oscillatorFlags |= AL_OSC_VIBRATO;
                }
            }
            voice->vibratoRatio = oscillatorValue;
            pitch = player->channels[status].pitchBend * voice->basePitch * voice->vibratoRatio;
            effectMix = player->channels[status].effectMix;
            pan = __vsPan(voice, player);
            volume = __vsVol(voice, player);
            delay = sound->envelope->attackTime;
            alSynStartVoiceParams(player->synthesizer,
                                  &voice->voice,
                                  sound->waveTable,
                                  pitch,
                                  volume,
                                  pan,
                                  effectMix,
                                  delay);
            nextEvent.type = AL_SEQP_ENV_EVT;
            nextEvent.payload.voiceRamp.voice = &voice->voice;
            nextEvent.payload.voiceRamp.volume = sound->envelope->decayVolume;
            nextEvent.payload.voiceRamp.rampMicroseconds = sound->envelope->decayTime;
            delay = sound->envelope->attackTime;
            alEvtqPostEvent(&player->eventQueue, &nextEvent, delay);
            break;
        }
        /* Fall through. */
    case AL_MIDI_NoteOff:
        voice = __lookupVoice(player, key, status);
        if (voice) {
            if (voice->phase == SEQP_PHASE_SUSTAIN) {
                voice->phase = SEQP_PHASE_SUSTAIN_RELEASE;
            } else {
                voice->phase = SEQP_PHASE_RELEASE;
                __seqpReleaseVoice(player, &voice->voice, voice->sound->envelope->releaseTime);
            }
        }
        break;
    case AL_MIDI_PolyKeyPressure:
        voice = __lookupVoice(player, key, status);
        if (voice) {
            voice->velocity = velocity;
            alSynSetVol(player->synthesizer,
                        &voice->voice,
                        __vsVol(voice, player),
                        __vsDelta(voice, player->currentMicroseconds));
        }
        break;
    case AL_MIDI_ChannelPressure:
        for (voice = player->activeVoiceHead; voice; voice = voice->next) {
            if (voice->channel == status) {
                voice->velocity = key;
                alSynSetVol(player->synthesizer,
                            &voice->voice,
                            __vsVol(voice, player),
                            __vsDelta(voice, player->currentMicroseconds));
            }
        }
        break;
    case AL_MIDI_ControlChange:
        switch (key) {
        case AL_MIDI_PAN_CTRL:
            player->channels[status].pan = velocity;
            for (voice = player->activeVoiceHead; voice; voice = voice->next) {
                if (voice->channel == status) {
                    pan = __vsPan(voice, player);
                    alSynSetPan(player->synthesizer, &voice->voice, pan);
                }
            }
            break;
        case AL_MIDI_VOLUME_CTRL:
            player->channels[status].volume = velocity;
            for (voice = player->activeVoiceHead; voice; voice = voice->next) {
                if (voice->channel == status && voice->envelopePhase != SEQP_PHASE_RELEASE) {
                    alSynSetVol(player->synthesizer,
                                &voice->voice,
                                __vsVol(voice, player),
                                __vsDelta(voice, player->currentMicroseconds));
                }
            }
            break;
        case AL_MIDI_PRIORITY_CTRL:
            player->channels[status].priority = velocity;
            break;
        case AL_MIDI_SUSTAIN_CTRL:
            player->channels[status].sustain = velocity;
            for (voice = player->activeVoiceHead; voice; voice = voice->next) {
                if (voice->channel == status && voice->phase != SEQP_PHASE_RELEASE) {
                    if (velocity >= SEQP_SUSTAIN_THRESHOLD) {
                        if (voice->phase == SEQP_PHASE_NOTE_ON) {
                            voice->phase = SEQP_PHASE_SUSTAIN;
                        }
                    } else if (voice->phase == SEQP_PHASE_SUSTAIN) {
                        voice->phase = SEQP_PHASE_NOTE_ON;
                    } else if (voice->phase == SEQP_PHASE_SUSTAIN_RELEASE) {
                        voice->phase = SEQP_PHASE_RELEASE;
                        __seqpReleaseVoice(
                            player, &voice->voice, voice->sound->envelope->releaseTime);
                    }
                }
            }
            break;
        case AL_MIDI_FX1_CTRL:
            player->channels[status].effectMix = velocity;
            for (voice = player->activeVoiceHead; voice; voice = voice->next) {
                if (voice->channel == status) {
                    alSynSetFXMix(player->synthesizer, &voice->voice, velocity);
                }
            }
            break;
        case AL_MIDI_FX_CTRL_0:
        case AL_MIDI_FX_CTRL_1:
        case AL_MIDI_FX_CTRL_2:
        case AL_MIDI_FX_CTRL_3:
        case AL_MIDI_FX_CTRL_4:
        case AL_MIDI_FX_CTRL_5:
        case AL_MIDI_FX_CTRL_6:
        case AL_MIDI_FX_CTRL_7:
        case AL_MIDI_FX3_CTRL:
            break;
        }
        break;
    case AL_MIDI_ProgramChange:
        if (key < player->bank->instrumentCount) {
            __setInstChanState(player, player->bank->instruments[key], status);
        }
        break;
    case AL_MIDI_PitchBendChange: {
        s32 bendValue;
        f32 bendRatio;
        s32 bendCents;
        f32 bentPitch;

        bendValue = (velocity << SEQP_PITCH_BEND_MSB_SHIFT) + key - SEQP_PITCH_BEND_CENTER;
        bendCents = bendValue * player->channels[status].pitchBendRange / SEQP_PITCH_BEND_CENTER;
        bendRatio = alCents2Ratio(bendCents);
        player->channels[status].pitchBend = bendRatio;
        for (voice = player->activeVoiceHead; voice; voice = voice->next) {
            if (voice->channel == status) {
                alSynSetPitch(player->synthesizer,
                              &voice->voice,
                              voice->basePitch * bendRatio * voice->vibratoRatio);
            }
        }
        break;
    }
    }
}

s32 __vsDelta(ALSequenceVoice *voice, s32 currentMicroseconds) {
    s32 delay = (s32)((u32)voice->envelopeEndMicroseconds - (u32)currentMicroseconds);

    if (delay >= 0) {
        return delay;
    }
    return SEQP_MINIMUM_ENVELOPE_RAMP_MICROSECONDS;
}

/** Process the next event of the bound sequence. IDO inlines this routine into the voice
 * handler and retains an empty procedure at its original address.
 * @ghidraAddress USA: 0x80083604
 */
static void __handleNextSeqEvent(ALSeqPlayer *player) {
    ALAudioEvent event;

    if (!player->sequence) {
        return;
    }
    alSeqNextEvent(player->sequence, &event);
    switch (event.type) {
    case AL_SEQ_MIDI_EVT:
        HandleStandardSequenceMidiMessage(player, &event);
        __postNextSeqEvent(player);
        break;
    case AL_TEMPO_EVT:
        __handleMetaMsg(player, &event);
        __postNextSeqEvent(player);
        break;
    case AL_SEQ_END_EVT:
        player->state = AL_STOPPING;
        event.type = AL_SEQP_STOP_EVT;
        alEvtqPostEvent(&player->eventQueue, &event, SEQP_STOP_EVENT_DELAY);
        break;
    }
}

/** Derive the tick duration from a tempo in microseconds per quarter note. IDO inlines this
 * routine into the voice handler and retains an empty procedure at its original address.
 * @ghidraAddress USA: 0x80082778
 */
static void __setUsptFromTempo(ALSeqPlayer *player, f32 tempo) {
    player->microsecondsPerTick = player->sequence ?
                                      (s32)((f32)tempo * player->sequence->quarterNotesPerTick) :
                                      SEQP_DEFAULT_MICROSECONDS_PER_TICK;
}

s32 HandleStandardSequencePlayerEvents(void *clientData) {
    ALSeqPlayer *player = clientData;
    ALAudioEvent nextEvent;
    ALVoice *voice;
    ALSequenceVoice *state;
    void *oscillatorState;
    s32 delta;
    f32 oscillatorValue;
    u8 channel;

    do {
        switch (player->nextEvent.type) {
        case AL_SEQ_REF_EVT:
            __handleNextSeqEvent(player);
            break;
        case AL_SEQP_API_EVT:
            nextEvent.type = AL_SEQP_API_EVT;
            alEvtqPostEvent(&player->eventQueue, &nextEvent, player->frameMicroseconds);
            break;
        case AL_NOTE_END_EVT:
            voice = player->nextEvent.payload.noteEndVoice;
            alSynStopVoice(player->synthesizer, voice);
            alSynFreeVoice(player->synthesizer, voice);
            state = voice->clientData;
            if (state->oscillatorFlags) {
                __seqpStopOsc(player, state);
            }
            __unmapVoice(player, voice);
            break;
        case AL_SEQP_ENV_EVT:
            voice = player->nextEvent.payload.voiceRamp.voice;
            state = voice->clientData;
            if (state->envelopePhase == SEQP_PHASE_ATTACK) {
                state->envelopePhase = SEQP_PHASE_DECAY;
            }
            delta = player->nextEvent.payload.voiceRamp.rampMicroseconds;
            state->envelopeGain = player->nextEvent.payload.voiceRamp.volume;
            state->envelopeEndMicroseconds = player->currentMicroseconds + delta;
            alSynSetVol(player->synthesizer, voice, __vsVol(state, player), delta);
            break;
        case AL_TREM_OSC_EVT:
            oscillatorState = player->nextEvent.payload.oscillator.state;
            state = player->nextEvent.payload.oscillator.voice;
            delta = player->updateOscillator(oscillatorState, &oscillatorValue);
            state->tremoloVolume = (u32)oscillatorValue;
            alSynSetVol(player->synthesizer,
                        &state->voice,
                        __vsVol(state, player),
                        __vsDelta(state, player->currentMicroseconds));
            nextEvent.type = AL_TREM_OSC_EVT;
            nextEvent.payload.oscillator.voice = state;
            nextEvent.payload.oscillator.state = oscillatorState;
            alEvtqPostEvent(&player->eventQueue, &nextEvent, delta);
            break;
        case AL_VIB_OSC_EVT:
            oscillatorState = player->nextEvent.payload.oscillator.state;
            state = player->nextEvent.payload.oscillator.voice;
            channel = player->nextEvent.payload.oscillator.channel;
            delta = player->updateOscillator(oscillatorState, &oscillatorValue);
            state->vibratoRatio = oscillatorValue;
            alSynSetPitch(player->synthesizer,
                          &state->voice,
                          state->basePitch * state->vibratoRatio *
                              player->channels[channel].pitchBend);
            nextEvent.type = AL_VIB_OSC_EVT;
            nextEvent.payload.oscillator.voice = state;
            nextEvent.payload.oscillator.state = oscillatorState;
            nextEvent.payload.oscillator.channel = channel;
            alEvtqPostEvent(&player->eventQueue, &nextEvent, delta);
            break;
        case AL_SEQP_MIDI_EVT:
            HandleStandardSequenceMidiMessage(player, &player->nextEvent);
            break;
        case AL_SEQP_META_EVT:
            __handleMetaMsg(player, &player->nextEvent);
            break;
        case AL_SEQP_PLAY_EVT:
            if (player->state != AL_PLAYING) {
                player->state = AL_PLAYING;
                __postNextSeqEvent(player);
            }
            break;
        case AL_SEQP_STOP_EVT:
            if (player->state == AL_STOPPING) {
                while ((state = player->activeVoiceHead) != 0) {
                    voice = &state->voice;
                    alSynStopVoice(player->synthesizer, voice);
                    alSynFreeVoice(player->synthesizer, voice);
                    if (state->oscillatorFlags) {
                        __seqpStopOsc(player, state);
                    }
                    __unmapVoice(player, voice);
                }
                player->currentMicroseconds = 0;
                player->state = AL_STOPPED;
            }
            break;
        case AL_SEQP_STOPPING_EVT:
            if (player->state == AL_PLAYING) {
                alEvtqFlushType(&player->eventQueue, AL_SEQ_REF_EVT);
                alEvtqFlushType(&player->eventQueue, AL_SEQP_MIDI_EVT);
                for (state = player->activeVoiceHead; state; state = state->next) {
                    voice = &state->voice;
                    if (__voiceNeedsNoteKill(player, voice, SEQP_STOP_RELEASE_MICROSECONDS)) {
                        __seqpReleaseVoice(player, voice, SEQP_STOP_RELEASE_MICROSECONDS);
                    }
                }
                player->state = AL_STOPPING;
                nextEvent.type = AL_SEQP_STOP_EVT;
                alEvtqPostEvent(&player->eventQueue, &nextEvent, SEQP_STOP_EVENT_DELAY);
            }
            break;
        case AL_SEQP_VOL_EVT:
            player->volume = player->nextEvent.payload.volume;
            for (state = player->activeVoiceHead; state; state = state->next) {
                alSynSetVol(player->synthesizer,
                            &state->voice,
                            __vsVol(state, player),
                            __vsDelta(state, player->currentMicroseconds));
            }
            break;
        case AL_SEQP_LOOP_EVT:
            player->loopStart = player->nextEvent.payload.loop.start;
            player->loopEnd = player->nextEvent.payload.loop.end;
            player->loopCount = player->nextEvent.payload.loop.count;
            break;
        case AL_SEQP_PRIORITY_EVT:
            channel = player->nextEvent.payload.channelPriority.channel;
            player->channels[channel].priority = player->nextEvent.payload.channelPriority.priority;
            break;
        case AL_SEQP_SEQ_EVT:
            player->sequence = player->nextEvent.payload.standardSequence;
            __setUsptFromTempo(player, SEQP_DEFAULT_MICROSECONDS_PER_QUARTER_NOTE);
            if (player->bank) {
                __initFromBank(player, player->bank);
            }
            break;
        case AL_SEQP_BANK_EVT:
            player->bank = player->nextEvent.payload.bank;
            __initFromBank(player, player->bank);
            break;
        }
        player->nextDeltaMicroseconds = alEvtqNextEvent(&player->eventQueue, &player->nextEvent);
    } while (player->nextDeltaMicroseconds == 0);
    player->currentMicroseconds += player->nextDeltaMicroseconds;
    return player->nextDeltaMicroseconds;
}
