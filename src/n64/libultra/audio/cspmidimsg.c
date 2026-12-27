#include "cspmidimsg.h"

#include "cseqnext.h"
#include "os.h"

/** @ghidraAddress USA: 0x800813d0 */
static void SetSequencePlayerTempo(ALCSPlayer *player, f32 microsecondsPerQuarterNote) {
    if (player->sequence) {
        player->microsecondsPerTick =
            (f32)microsecondsPerQuarterNote * player->sequence->quarterNotesPerTick;
    } else {
        player->microsecondsPerTick = CSP_DEFAULT_MICROSECONDS_PER_TICK;
    }
}

/** The original routine returns immediately. The call site is provisional.
 * @ghidraAddress USA: 0x80081404
 */
static void SkipCompressedSequenceMetaHook(void) {
}

/** @ghidraAddress USA: 0x8008140c */
static void HandleCompressedSequenceTempoEvent(ALCSPlayer *player, ALAudioEvent *event) {
    ALSequenceTempoPayload *tempoEvent = &event->payload.tempoEvent;
    ALEventQueue *queue = &player->eventQueue;
    ALEventListItem *item;
    ALEventListItem *next;
    s32 absolute = 0;
    ALEventListItem *pending = 0;
    ALEventListItem *following;
    ALLink *previous;
    s32 eventTime;
    s32 oldMicrosecondsPerTick;
    s32 tempo;
    s32 ticks;
    u32 interruptMask;

    if (event->payload.tempoEvent.status != CSP_META_STATUS ||
        event->payload.tempoEvent.type != CSP_TEMPO_META_TYPE) {
        SkipCompressedSequenceMetaHook();
        return;
    }
    oldMicrosecondsPerTick = player->microsecondsPerTick;
    tempo = (tempoEvent->tempoHigh << CSP_TEMPO_HIGH_SHIFT) |
            (tempoEvent->tempoMiddle << CSP_TEMPO_MIDDLE_SHIFT) | tempoEvent->tempoLow;
    SetSequencePlayerTempo(player, tempo);
    item = (ALEventListItem *)player->eventQueue.allocList.next;
    while (item) {
        next = (ALEventListItem *)item->node.next;
        absolute += item->delta;
        if (item->event.type == AL_CSP_NOTEOFF_EVT) {
            alUnlink(&item->node);
            if (pending) {
                alLink(&item->node, &pending->node);
            } else {
                item->node.next = 0;
                item->node.previous = 0;
                pending = item;
            }
            eventTime = absolute;
            if (next) {
                absolute -= item->delta;
                next->delta += item->delta;
            }
            item->delta = eventTime;
        }
        item = next;
    }
    item = pending;
    while (item) {
        next = (ALEventListItem *)item->node.next;
        ticks = item->delta / oldMicrosecondsPerTick;
        item->delta = ticks * player->microsecondsPerTick;
        interruptMask = osSetIntMask(OS_IM_NONE);
        for (previous = &queue->allocList; previous != 0; previous = previous->next) {
            if (!previous->next) {
                alLink(&item->node, previous);
                break;
            } else {
                following = (ALEventListItem *)previous->next;
                if (item->delta < following->delta) {
                    following->delta -= item->delta;
                    alLink(&item->node, previous);
                    break;
                }
                item->delta -= following->delta;
            }
        }
        osSetIntMask(interruptMask);
        item = next;
    }
}

/** @ghidraAddress USA: 0x800815dc */
static void HandleCompressedSequenceMidiMessage(ALCSPlayer *player, ALAudioEvent *event) {
    const ALSequenceMidiPayload *midi = &event->payload.midiEvent;
    u8 channel = midi->status;
    u8 key = midi->data1;
    u8 velocity = midi->data2;
    s32 command = midi->status & CSP_MIDI_COMMAND_MASK;
    ALSequenceVoice *voice;
    ALSound *sound;
    ALInstrument *instrument;
    s32 bend;
    ALAudioEvent nextEvent;
    s32 bendCents;
    f32 ratio;
    u8 program;
    s32 controllerDelay;
    ALVoiceConfig configuration;
    u8 controller;
    u8 value;
    s32 pressureDelay;
    s16 pressureVolume;
    f32 oscillatorValue;
    s16 channelVolume;
    void *oscillatorState;
    s32 channelDelay;
    s16 controllerVolume;
    u8 newPan;
    f32 pitch;
    s32 delay;
    s16 volume;
    s16 cents;
    u8 pan;
    u8 effectMix;

    channel &= CSP_MIDI_CHANNEL_MASK;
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
            delay = sound->envelope->attackTime;
            alSynStartVoiceParams(player->synthesizer,
                                  &voice->voice,
                                  sound->waveTable,
                                  pitch,
                                  volume,
                                  pan,
                                  effectMix,
                                  delay);
            nextEvent.type = CSP_ENVELOPE_EVENT;
            nextEvent.payload.voiceRamp.voice = &voice->voice;
            nextEvent.payload.voiceRamp.volume = sound->envelope->decayVolume;
            nextEvent.payload.voiceRamp.rampMicroseconds = sound->envelope->decayTime;
            alEvtqPostEvent(&player->eventQueue, &nextEvent, delay);
            if (midi->durationTicks) {
                nextEvent.type = CSP_DURATION_NOTE_OFF_EVENT;
                nextEvent.payload.midiEvent.status = channel | CSP_MIDI_NOTE_OFF;
                nextEvent.payload.midiEvent.data1 = key;
                nextEvent.payload.midiEvent.data2 = 0;
                delay = (u32)player->microsecondsPerTick * midi->durationTicks;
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
            pressureVolume = __vsVol(voice, (ALSeqPlayer *)player);
            pressureDelay = __vsDelta(voice, player->currentMicroseconds);
            alSynSetVol(player->synthesizer, &voice->voice, pressureVolume, pressureDelay);
        }
        break;
    case CSP_MIDI_CHANNEL_PRESSURE:
        for (voice = player->activeVoiceHead; voice; voice = voice->next) {
            if (voice->channel == channel) {
                voice->velocity = key;
                channelVolume = __vsVol(voice, (ALSeqPlayer *)player);
                channelDelay = __vsDelta(voice, player->currentMicroseconds);
                alSynSetVol(player->synthesizer, &voice->voice, channelVolume, channelDelay);
            }
        }
        break;
    case CSP_MIDI_CONTROL_CHANGE:
        controller = key;
        value = velocity;
        switch (controller) {
        case CSP_MIDI_PAN:
            player->channels[channel].pan = value;
            for (voice = player->activeVoiceHead; voice; voice = voice->next) {
                if (voice->channel == channel) {
                    newPan = __vsPan(voice, (ALSeqPlayer *)player);
                    alSynSetPan(player->synthesizer, &voice->voice, newPan);
                }
            }
            break;
        case CSP_MIDI_VOLUME:
            player->channels[channel].volume = value;
            for (voice = player->activeVoiceHead; voice; voice = voice->next) {
                if (voice->channel == channel && voice->envelopePhase != CSP_PHASE_RELEASE) {
                    controllerVolume = __vsVol(voice, (ALSeqPlayer *)player);
                    controllerDelay = __vsDelta(voice, player->currentMicroseconds);
                    alSynSetVol(
                        player->synthesizer, &voice->voice, controllerVolume, controllerDelay);
                }
            }
            break;
        case CSP_MIDI_PRIORITY:
            player->channels[channel].priority = value;
            break;
        case CSP_MIDI_SUSTAIN:
            player->channels[channel].sustain = value;
            for (voice = player->activeVoiceHead; voice; voice = voice->next) {
                if (voice->channel == channel && voice->phase != CSP_PHASE_RELEASE) {
                    if (value >= CSP_SUSTAIN_THRESHOLD) {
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
            player->channels[channel].effectMix = value;
            for (voice = player->activeVoiceHead; voice; voice = voice->next) {
                if (voice->channel == channel) {
                    alSynSetFXMix(player->synthesizer, &voice->voice, value);
                }
            }
            break;
        }
        break;
    case CSP_MIDI_PROGRAM_CHANGE:
        program = key;
        if (program < player->bank->instrumentCount) {
            __setInstChanState((ALSeqPlayer *)player, player->bank->instruments[program], channel);
        }
        break;
    case CSP_MIDI_PITCH_BEND:
        bend = (velocity << CSP_PITCH_BEND_MSB_SHIFT) + key - CSP_PITCH_BEND_CENTER;
        bendCents = player->channels[channel].pitchBendRange * bend / CSP_PITCH_BEND_CENTER;
        ratio = alCents2Ratio(bendCents);
        player->channels[channel].pitchBend = ratio;
        for (voice = player->activeVoiceHead; voice; voice = voice->next) {
            if (voice->channel == channel) {
                alSynSetPitch(player->synthesizer,
                              &voice->voice,
                              voice->basePitch * ratio * voice->vibratoRatio);
            }
        }
        break;
    }
}

/** IDO inlines sequence dispatch and emits only a return at the hook address.
 * @ghidraAddress USA: 0x80081e04
 */
static void SkipCompressedVoiceEventHook(ALCSPlayer *player) {
    ALAudioEvent event;

    if (!player->sequence) {
        return;
    }
    alCSeqNextEvent(player->sequence, &event);
    switch (event.type) {
    case AL_SEQ_MIDI_EVT:
        HandleCompressedSequenceMidiMessage(player, &event);
        __CSPPostNextSeqEvent(player);
        break;
    case AL_TEMPO_EVT:
        HandleCompressedSequenceTempoEvent(player, &event);
        __CSPPostNextSeqEvent(player);
        break;
    case AL_SEQ_END_EVT:
        player->state = AL_STOPPING;
        event.type = AL_SEQP_STOP_EVT;
        alEvtqPostEvent(&player->eventQueue, &event, CSP_STOP_EVENT_DELAY);
        break;
    case AL_TRACK_END:
    case AL_CSP_LOOPSTART:
    case AL_CSP_LOOPEND:
        __CSPPostNextSeqEvent(player);
        break;
    }
}

s32 HandleCompressedSequencePlayerEvents(void *clientData) {
    ALCSPlayer *player = clientData;
    ALAudioEvent nextEvent;
    ALVoice *voice;
    ALSequenceVoice *state;
    void *oscillatorState;
    u8 channel;
    f32 oscillatorValue;
    s32 delay;
    s32 ramp;
    s16 volume;

    do {
        switch (player->nextEvent.type) {
        case AL_SEQ_REF_EVT:
            SkipCompressedVoiceEventHook(player);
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
                __seqpStopOsc((ALSeqPlayer *)player, state);
            }
            __unmapVoice((ALSeqPlayer *)player, voice);
            break;
        case AL_SEQP_ENV_EVT:
            voice = player->nextEvent.payload.voiceRamp.voice;
            state = voice->clientData;
            if (state->envelopePhase == CSP_PHASE_ATTACK) {
                state->envelopePhase = CSP_PHASE_DECAY;
            }
            delay = player->nextEvent.payload.voiceRamp.rampMicroseconds;
            state->envelopeEndMicroseconds = player->currentMicroseconds + delay;
            state->envelopeGain = player->nextEvent.payload.voiceRamp.volume;
            volume = __vsVol(state, (ALSeqPlayer *)player);
            alSynSetVol(player->synthesizer, voice, volume, delay);
            break;
        case AL_TREM_OSC_EVT:
            oscillatorState = player->nextEvent.payload.oscillator.state;
            state = player->nextEvent.payload.oscillator.voice;
            delay = player->updateOscillator(oscillatorState, &oscillatorValue);
            state->tremoloVolume = (u32)oscillatorValue;
            volume = __vsVol(state, (ALSeqPlayer *)player);
            ramp = __vsDelta(state, player->currentMicroseconds);
            alSynSetVol(player->synthesizer, &state->voice, volume, ramp);
            nextEvent.type = AL_TREM_OSC_EVT;
            nextEvent.payload.oscillator.voice = state;
            nextEvent.payload.oscillator.state = oscillatorState;
            alEvtqPostEvent(&player->eventQueue, &nextEvent, delay);
            break;
        case AL_VIB_OSC_EVT:
            oscillatorState = player->nextEvent.payload.oscillator.state;
            state = player->nextEvent.payload.oscillator.voice;
            channel = player->nextEvent.payload.oscillator.channel;
            delay = player->updateOscillator(oscillatorState, &oscillatorValue);
            state->vibratoRatio = oscillatorValue;
            alSynSetPitch(player->synthesizer,
                          &state->voice,
                          player->channels[channel].pitchBend *
                              (state->basePitch * state->vibratoRatio));
            nextEvent.type = AL_VIB_OSC_EVT;
            nextEvent.payload.oscillator.voice = state;
            nextEvent.payload.oscillator.state = oscillatorState;
            nextEvent.payload.oscillator.channel = channel;
            alEvtqPostEvent(&player->eventQueue, &nextEvent, delay);
            break;
        case AL_SEQP_MIDI_EVT:
        case AL_CSP_NOTEOFF_EVT:
            HandleCompressedSequenceMidiMessage(player, &player->nextEvent);
            break;
        case AL_SEQP_META_EVT:
            HandleCompressedSequenceTempoEvent(player, &player->nextEvent);
            break;
        case AL_SEQP_VOL_EVT:
            player->volume = player->nextEvent.payload.volume;
            for (state = player->activeVoiceHead; state; state = state->next) {
                volume = __vsVol(state, (ALSeqPlayer *)player);
                ramp = __vsDelta(state, player->currentMicroseconds);
                alSynSetVol(player->synthesizer, &state->voice, volume, ramp);
            }
            break;
        case AL_SEQP_PLAY_EVT:
            if (player->state != AL_PLAYING) {
                player->state = AL_PLAYING;
                __CSPPostNextSeqEvent(player);
            }
            break;
        case AL_SEQP_STOP_EVT:
            if (player->state == AL_STOPPING) {
                while ((state = player->activeVoiceHead) != 0) {
                    voice = &state->voice;
                    alSynStopVoice(player->synthesizer, voice);
                    alSynFreeVoice(player->synthesizer, voice);
                    if (state->oscillatorFlags) {
                        __seqpStopOsc((ALSeqPlayer *)player, state);
                    }
                    __unmapVoice((ALSeqPlayer *)player, voice);
                }
                player->state = AL_STOPPED;
            }
            break;
        case AL_SEQP_STOPPING_EVT:
            if (player->state == AL_PLAYING) {
                alEvtqFlushType(&player->eventQueue, AL_SEQ_REF_EVT);
                alEvtqFlushType(&player->eventQueue, AL_CSP_NOTEOFF_EVT);
                alEvtqFlushType(&player->eventQueue, AL_SEQP_MIDI_EVT);
                for (state = player->activeVoiceHead; state; state = state->next) {
                    voice = &state->voice;
                    if (__voiceNeedsNoteKill(
                            (ALSeqPlayer *)player, voice, CSP_STOP_RELEASE_MICROSECONDS)) {
                        __seqpReleaseVoice(
                            (ALSeqPlayer *)player, voice, CSP_STOP_RELEASE_MICROSECONDS);
                    }
                }
                player->state = AL_STOPPING;
                nextEvent.type = AL_SEQP_STOP_EVT;
                alEvtqPostEvent(&player->eventQueue, &nextEvent, CSP_STOP_EVENT_DELAY);
            }
            break;
        case AL_SEQP_PRIORITY_EVT:
            channel = player->nextEvent.payload.channelPriority.channel;
            player->channels[channel].priority = player->nextEvent.payload.channelPriority.priority;
            break;
        case AL_SEQP_SEQ_EVT:
            player->sequence = player->nextEvent.payload.sequence;
            SetSequencePlayerTempo(player, CSP_DEFAULT_MICROSECONDS_PER_QUARTER_NOTE);
            if (player->bank) {
                __initFromBank((ALSeqPlayer *)player, player->bank);
            }
            break;
        case AL_SEQP_BANK_EVT:
            player->bank = player->nextEvent.payload.bank;
            __initFromBank((ALSeqPlayer *)player, player->bank);
            break;
        }
        player->nextDeltaMicroseconds = alEvtqNextEvent(&player->eventQueue, &player->nextEvent);
    } while (player->nextDeltaMicroseconds == 0);
    player->currentMicroseconds += player->nextDeltaMicroseconds;
    return player->nextDeltaMicroseconds;
}
