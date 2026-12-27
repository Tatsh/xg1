#include "n64/libultra/drafts/audio/envmixer.h"

#include "n64/libultra/include/os.h"

#define ENVMIX_SET_VOLUME(packet, flags, gain, high, low)                                          \
    {                                                                                              \
        Acmd *entry = (packet);                                                                    \
        entry->words.w0 =                                                                          \
            (ENVMIX_VOLUME_COMMAND << 24) | ((flags) << 16) | ((gain) & ENVMIX_FRACTION_MAXIMUM);  \
        entry->words.w1 = (((u32)(high) & ENVMIX_FRACTION_MAXIMUM) << ENVMIX_FRACTION_BITS) |      \
                          ((low) & ENVMIX_FRACTION_MAXIMUM);                                       \
    }

#define ENVMIX_RUN(packet, flags, state)                                                           \
    {                                                                                              \
        Acmd *entry = (packet);                                                                    \
        entry->words.w0 = (ENVMIX_COMMAND << 24) | ((flags) << 16);                                \
        entry->words.w1 = osVirtualToPhysical(state);                                              \
    }

static s16 CalculateEnvelopeRateFixed16(f64 initial, f64 target, s32 count, u16 *fraction) {
    f64 mantissa, logarithm, step, power, rate;
    s32 steps = count;
    s32 exponent;
    s32 scale = ENVMIX_ROOT_SCALE;
    s32 bins = ENVMIX_LOG_SCALE;
    s16 integral;
    if (count == 0) {
        if (initial <= target) {
            *fraction = ENVMIX_FRACTION_MAXIMUM;
            return ENVMIX_GAIN_MAXIMUM;
        }
        *fraction = 0;
        return 0;
    }
    if (target < 1.0) {
        target = 1.0;
    }
    if (initial <= 0.0) {
        initial = 1.0;
    }
    {
        f64 logarithms[ENVMIX_LOG_BINS] = {
            -0.912537, -0.752072, -0.607683, -0.476438, -0.356144, -0.245112, -0.142019, -0.045804};
        steps = (1.0 / steps) * scale;
        mantissa = ExtractDoubleMantissaExponent(target / initial, &exponent);
        logarithm =
            (logarithms[(s32)(mantissa * bins) - ENVMIX_LOG_BINS] + exponent) * 0.6931471805599453;
        step = logarithm / (1.0 * scale);
        power = 1.0 + step;
        rate = 1.0;
        for (; steps; steps >>= 1) {
            if (steps & 1) {
                rate *= power;
            }
            power *= power;
        }
        power = rate * rate;
        step = power * power;
        rate = step * step;
        integral = (s32)rate;
        *fraction = (s32)((rate - (f32)integral) * ENVMIX_FRACTION_MAXIMUM);
        return integral;
    }
}

static Acmd *AppendEnvelopeMixCommands(ALEnvMixer *mixer,
                                       s16 *inputOffset,
                                       s32 count,
                                       s32 sampleOffset,
                                       Acmd *commands,
                                       s16 *outputOffset) {
    Acmd *next = commands;
    ALFilter *source = mixer->filter.source;
    s32 bytes;

    if (mixer->motion != AL_PLAYING || count == 0) {
        return next;
    }
    next = source->pullHandler(source, inputOffset, count, sampleOffset, next);
    bytes = count * sizeof(s16);
    aSetBuffer(next++, A_MAIN, *inputOffset, ENVMIX_DMEM_LEFT + *outputOffset, bytes);
    aSetBuffer(next++,
               ENVMIX_AUX,
               ENVMIX_DMEM_RIGHT + *outputOffset,
               ENVMIX_DMEM_AUX_LEFT + *outputOffset,
               ENVMIX_DMEM_AUX_RIGHT + *outputOffset);
    if (mixer->first) {
        mixer->first = A_CONTINUE;
        mixer->leftTarget =
            (g_asAudioEqualPowerTable[mixer->pan] * mixer->volume) >> ENVMIX_GAIN_BITS;
        mixer->leftRateHigh = CalculateEnvelopeRateFixed16(
            mixer->currentVolumeLeft, mixer->leftTarget, mixer->segmentEnd, &mixer->leftRateLow);
        mixer->rightTarget =
            (g_asAudioEqualPowerTable[AL_PAN_RIGHT - mixer->pan] * mixer->volume) >>
            ENVMIX_GAIN_BITS;
        mixer->rightRateHigh = CalculateEnvelopeRateFixed16(
            mixer->currentVolumeRight, mixer->rightTarget, mixer->segmentEnd, &mixer->rightRateLow);
        ENVMIX_SET_VOLUME(
            next++, ENVMIX_CURRENT_VOLUME | ENVMIX_LEFT, mixer->currentVolumeLeft, 0, 0);
        ENVMIX_SET_VOLUME(next++, ENVMIX_CURRENT_VOLUME, mixer->currentVolumeRight, 0, 0);
        ENVMIX_SET_VOLUME(
            next++, ENVMIX_LEFT, mixer->leftTarget, mixer->leftRateHigh, mixer->leftRateLow);
        ENVMIX_SET_VOLUME(
            next++, A_MAIN, mixer->rightTarget, mixer->rightRateHigh, mixer->rightRateLow);
        ENVMIX_SET_VOLUME(next++, ENVMIX_AUX, mixer->dryAmount, 0, mixer->wetAmount);
        ENVMIX_RUN(next++, A_INIT | ENVMIX_AUX, mixer->state);
    } else {
        ENVMIX_RUN(next++, ENVMIX_AUX, mixer->state);
    }
    *inputOffset += bytes;
    mixer->delta += count;
    return next;
}

static f32 ScaleEnvelopeGainForSamples(f32 gain, s32 count, s16 integral, u16 fraction) {
    f32 rate, power;
    s32 i;

    count >>= ENVMIX_RATE_BLOCK_SHIFT;
    if (count == 0) {
        return gain;
    }
    rate = ((f32)(integral << ENVMIX_FRACTION_BITS) + (u32)fraction) / 65536.0f;
    power = 1.0f;
    for (i = 0; i < ENVMIX_RATE_STEPS; i++) {
        if (count & 1) {
            power *= rate;
        }
        count >>= 1;
        if (count == 0) {
            break;
        }
        rate *= rate;
    }
    return gain * power;
}

Acmd *alEnvmixerPull(void *filter, s16 *output, s32 count, s32 sampleOffset, Acmd *commands) {
    ALEnvMixer *mixer = filter;
    Acmd *next = commands;
    ALVoiceUpdate *update;
    s32 previousTime = sampleOffset;
    f32 pitch;
    s32 samples, volume;
    s16 inputOffset = 0;
    s16 outputOffset = 0;

    while (mixer->controlList) {
        samples = mixer->controlList->sampleTime - previousTime;
        previousTime = mixer->controlList->sampleTime;
        if (samples > count) {
            break;
        }
        switch (mixer->controlList->type) {
        case AL_FILTER_START_VOICE_ALT:
            update = mixer->controlList;
            if (update->unityPitch) {
                mixer->filter.parameterHandler(mixer, AL_FILTER_SET_UNITY_PITCH, 0);
            }
            mixer->filter.parameterHandler(
                mixer, ENVMIX_SET_WAVETABLE, update->payload.start.waveTable);
            mixer->filter.parameterHandler(mixer, AL_FILTER_START, 0);
            mixer->first = A_INIT;
            mixer->delta = 0;
            mixer->segmentEnd = update->payload.start.rampSamples;
            mixer->volume =
                (update->payload.start.volume * update->payload.start.volume) >> ENVMIX_GAIN_BITS;
            mixer->pan = update->payload.start.pan;
            mixer->dryAmount = g_asAudioEqualPowerTable[update->payload.start.effectMix];
            mixer->wetAmount =
                g_asAudioEqualPowerTable[AL_PAN_RIGHT - update->payload.start.effectMix];
            if (update->payload.start.rampSamples) {
                mixer->currentVolumeLeft = ENVMIX_GAIN_MINIMUM;
                mixer->currentVolumeRight = ENVMIX_GAIN_MINIMUM;
            } else {
                mixer->currentVolumeLeft =
                    (g_asAudioEqualPowerTable[mixer->pan] * mixer->volume) >> ENVMIX_GAIN_BITS;
                mixer->currentVolumeRight =
                    (g_asAudioEqualPowerTable[AL_PAN_RIGHT - mixer->pan] * mixer->volume) >>
                    ENVMIX_GAIN_BITS;
            }
            if (mixer->filter.source) {
                pitch = update->payload.start.pitch;
                mixer->filter.source->parameterHandler(
                    mixer->filter.source, AL_FILTER_SET_PITCH, *(void **)&pitch);
            }
            break;
        case AL_FILTER_SET_VOLUME:
        case AL_FILTER_SET_PAN:
        case AL_FILTER_SET_FXAMT:
            next = AppendEnvelopeMixCommands(
                mixer, &inputOffset, samples, sampleOffset, next, &outputOffset);
            if (mixer->delta >= mixer->segmentEnd) {
                mixer->leftTarget =
                    (g_asAudioEqualPowerTable[mixer->pan] * mixer->volume) >> ENVMIX_GAIN_BITS;
                mixer->rightTarget =
                    (g_asAudioEqualPowerTable[AL_PAN_RIGHT - mixer->pan] * mixer->volume) >>
                    ENVMIX_GAIN_BITS;
                mixer->delta = mixer->segmentEnd;
                mixer->currentVolumeLeft = mixer->leftTarget;
                mixer->currentVolumeRight = mixer->rightTarget;
            } else {
                mixer->currentVolumeLeft = ScaleEnvelopeGainForSamples(mixer->currentVolumeLeft,
                                                                       mixer->delta,
                                                                       mixer->leftRateHigh,
                                                                       mixer->leftRateLow);
                mixer->currentVolumeRight = ScaleEnvelopeGainForSamples(mixer->currentVolumeRight,
                                                                        mixer->delta,
                                                                        mixer->rightRateHigh,
                                                                        mixer->rightRateLow);
            }
            if (mixer->currentVolumeLeft == 0) {
                mixer->currentVolumeLeft = ENVMIX_GAIN_MINIMUM;
            }
            if (mixer->currentVolumeRight == 0) {
                mixer->currentVolumeRight = ENVMIX_GAIN_MINIMUM;
            }
            if (mixer->controlList->type == AL_FILTER_SET_PAN) {
                mixer->pan = mixer->controlList->payload.pan;
            }
            if (mixer->controlList->type == AL_FILTER_SET_VOLUME) {
                mixer->delta = 0;
                volume = mixer->controlList->payload.volumeRamp.volume;
                mixer->volume = (volume * volume) >> ENVMIX_GAIN_BITS;
                mixer->segmentEnd = mixer->controlList->payload.volumeRamp.rampSamples;
            }
            if (mixer->controlList->type == AL_FILTER_SET_FXAMT) {
                mixer->dryAmount = g_asAudioEqualPowerTable[mixer->controlList->payload.effectMix];
                mixer->wetAmount =
                    g_asAudioEqualPowerTable[AL_PAN_RIGHT - mixer->controlList->payload.effectMix];
            }
            mixer->first = A_INIT;
            break;
        case AL_FILTER_START_VOICE:
            update = mixer->controlList;
            if (update->unityPitch) {
                mixer->filter.parameterHandler(mixer, AL_FILTER_SET_UNITY_PITCH, 0);
            }
            mixer->filter.parameterHandler(mixer, ENVMIX_SET_WAVETABLE, update->payload.waveTable);
            mixer->filter.parameterHandler(mixer, AL_FILTER_START, 0);
            break;
        case AL_FILTER_STOP_VOICE:
            next = AppendEnvelopeMixCommands(
                mixer, &inputOffset, samples, sampleOffset, next, &outputOffset);
            mixer->filter.parameterHandler(mixer, AL_FILTER_RESET, 0);
            break;
        case AL_FILTER_FREE_VOICE:
            mixer->controlList->payload.physicalVoice->sampleOffset = 0;
            _freePVoice(g_pAudioDriver, mixer->controlList->payload.physicalVoice);
            break;
        default:
            next = AppendEnvelopeMixCommands(
                mixer, &inputOffset, samples, sampleOffset, next, &outputOffset);
            mixer->filter.parameterHandler(
                mixer, mixer->controlList->type, mixer->controlList->payload.waveTable);
            break;
        }
        outputOffset += samples * sizeof(s16);
        count -= samples;
        update = mixer->controlList;
        mixer->controlList = update->next;
        if (!mixer->controlList) {
            mixer->controlTail = 0;
        }
        __freeParam(update);
    }
    next = AppendEnvelopeMixCommands(mixer, &inputOffset, count, sampleOffset, next, &outputOffset);
    if (mixer->delta > mixer->segmentEnd) {
        mixer->delta = mixer->segmentEnd;
    }
    return next;
}
