#include "n64/libultra/audio/sndplayer.h"

#include "n64/libultra/include/os.h"

static void RemoveAudioEventsForVoice(ALEventQueue *queue, ALSoundState *state) {
    ALEventListItem *item, *next;
    u32 mask;

    mask = osSetIntMask(OS_IM_NONE);
    item = (ALEventListItem *)queue->allocList.next;
    while (item) {
        next = (ALEventListItem *)item->node.next;
        if (item->event.payload.sound.state == state) {
            if (next) {
                next->delta += item->delta;
            }
            alUnlink(&item->node);
            alLink(&item->node, &queue->freeList);
        }
        item = next;
    }
    osSetIntMask(mask);
}

static s32 ScaleSoundEnvelopeTime(s32 time, f32 pitch) {
    f64 scaled = time / pitch;

    return scaled > SNDP_MAXIMUM_EVENT_TIME ? SNDP_MAXIMUM_EVENT_TIME : (s32)scaled;
}

static void HandleSoundPlayerEvent(ALSndPlayer *player, ALAudioEvent *event) {
    ALVoiceConfig configuration;
    ALSoundState *state = event->payload.sound.state;
    ALSound *sound = state->sound;
    u8 pan;
    f32 pitch;
    ALAudioEvent nextEvent;
    s32 volume;
    s16 attackVolume;
    s16 panValue;
    s32 time;
    s32 releaseTime;

    switch (event->type) {
    case AL_SOUND_PLAY_EVT:
        if (state->state != AL_STOPPED || !sound) {
            break;
        }
        configuration.effectBus = 0;
        configuration.priority = state->priority;
        configuration.unityPitch = 0;
        alSynAllocVoice(player->synthesizer, &state->voice, &configuration);
        attackVolume = sound->envelope->attackVolume * state->volume / AL_VOL_FULL;
        panValue = state->pan + sound->pan - AL_PAN_CENTER;
        if (panValue <= AL_PAN_LEFT) {
            panValue = AL_PAN_LEFT;
        }
        pan = panValue < AL_PAN_RIGHT ? panValue : AL_PAN_RIGHT;
        pitch = state->pitch;
        time = sound->envelope->attackTime;
        alSynStartVoice(player->synthesizer, &state->voice, sound->waveTable);
        state->state = AL_PLAYING;
        alSynSetPan(player->synthesizer, &state->voice, pan);
        alSynSetVol(player->synthesizer, &state->voice, attackVolume, time);
        alSynSetPitch(player->synthesizer, &state->voice, pitch);
        alSynSetFXMix(player->synthesizer, &state->voice, state->effectMix);
        nextEvent.type = SNDP_DECAY_EVENT;
        nextEvent.payload.sound.state = state;
        time = ScaleSoundEnvelopeTime(sound->envelope->attackTime, state->pitch);
        alEvtqPostEvent(&player->eventQueue, &nextEvent, time);
        break;
    case AL_SOUND_STOP_EVT:
        if (state->state != AL_PLAYING || !sound) {
            break;
        }
        releaseTime = ScaleSoundEnvelopeTime(sound->envelope->releaseTime, state->pitch);
        alSynSetVol(player->synthesizer, &state->voice, 0, releaseTime);
        if (releaseTime) {
            nextEvent.type = SNDP_END_EVENT;
            nextEvent.payload.sound.state = state;
            alEvtqPostEvent(&player->eventQueue, &nextEvent, releaseTime);
            state->state = AL_STOPPING;
        } else {
            alSynStopVoice(player->synthesizer, &state->voice);
            alSynFreeVoice(player->synthesizer, &state->voice);
            RemoveAudioEventsForVoice(&player->eventQueue, state);
            state->state = AL_STOPPED;
        }
        break;
    case AL_SOUND_PAN_EVT:
        state->pan = event->payload.sound.value.pan;
        if (state->state != AL_PLAYING || !sound) {
            break;
        }
        panValue = state->pan + sound->pan - AL_PAN_CENTER;
        if (panValue <= AL_PAN_LEFT) {
            panValue = AL_PAN_LEFT;
        }
        pan = panValue < AL_PAN_RIGHT ? panValue : AL_PAN_RIGHT;
        alSynSetPan(player->synthesizer, &state->voice, pan);
        break;
    case AL_SOUND_PITCH_EVT:
        if ((state->pitch = event->payload.sound.value.pitch) < SNDP_MINIMUM_PITCH) {
            state->pitch = SNDP_MINIMUM_PITCH_FLOAT;
        }
        if (state->state == AL_PLAYING) {
            alSynSetPitch(player->synthesizer, &state->voice, state->pitch);
        }
        break;
    case AL_SOUND_EFFECT_MIX_EVT:
        state->effectMix = event->payload.sound.value.effectMix;
        if (state->state == AL_PLAYING) {
            alSynSetFXMix(player->synthesizer, &state->voice, state->effectMix);
        }
        break;
    case AL_SOUND_VOLUME_EVT:
        state->volume = event->payload.sound.value.volume;
        if (state->state == AL_PLAYING && sound) {
            volume = sound->envelope->decayVolume * state->volume / AL_VOL_FULL;
            alSynSetVol(player->synthesizer, &state->voice, volume, SNDP_VOLUME_RAMP_MICROSECONDS);
        }
        break;
    case SNDP_DECAY_EVENT:
        if (sound->envelope->decayTime == SNDP_INDEFINITE_DECAY) {
            break;
        }
        volume = sound->envelope->decayVolume * state->volume / AL_VOL_FULL;
        time = ScaleSoundEnvelopeTime(sound->envelope->decayTime, state->pitch);
        alSynSetVol(player->synthesizer, &state->voice, volume, time);
        nextEvent.type = AL_SOUND_STOP_EVT;
        nextEvent.payload.sound.state = state;
        alEvtqPostEvent(&player->eventQueue, &nextEvent, time);
        break;
    case SNDP_END_EVENT:
        alSynStopVoice(player->synthesizer, &state->voice);
        alSynFreeVoice(player->synthesizer, &state->voice);
        RemoveAudioEventsForVoice(&player->eventQueue, state);
        state->state = AL_STOPPED;
        break;
    }
}

s32 ProcessSoundPlayerEvents(void *clientData) {
    ALSndPlayer *player = clientData;
    ALAudioEvent event;

    do {
        if (player->nextEvent.type == SNDP_FRAME_EVENT) {
            event.type = SNDP_FRAME_EVENT;
            alEvtqPostEvent(&player->eventQueue, &event, player->frameMicroseconds);
        } else {
            HandleSoundPlayerEvent(player, &player->nextEvent);
        }
        player->nextDeltaMicroseconds = alEvtqNextEvent(&player->eventQueue, &player->nextEvent);
    } while (player->nextDeltaMicroseconds == 0);
    player->currentMicroseconds += player->nextDeltaMicroseconds;
    return player->nextDeltaMicroseconds;
}
