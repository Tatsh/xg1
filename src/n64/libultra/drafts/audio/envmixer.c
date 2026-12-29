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

static s16 CalculateEnvelopeRateFixed16(f64 initial, f64 target, s32 count, u16 *fraction);
static Acmd *AppendEnvelopeMixCommands(ALEnvMixer *mixer,
                                       s16 *inputOffset,
                                       s16 *outputOffset,
                                       s32 count,
                                       s32 sampleOffset,
                                       Acmd *commands);
static f32 ScaleEnvelopeGainForSamples(f32 gain, s32 count, s16 integral, u16 fraction);

Acmd *alEnvmixerPull(void *filter, s16 *output, s32 count, s32 sampleOffset, Acmd *commands) {
    Acmd *next = commands;
    ALEnvMixer *mixer = filter;
    s16 inputOffset;
    ALVoiceUpdate *startWithRamp;
    s32 currentTime = sampleOffset;
    ALSynth *driver;
    s16 outputOffset;
    ALVoiceUpdate *start;
    ALVoiceUpdate *release;
    s32 volume;
    ALVoiceUpdate *control;
    s32 previousTime;
    f32 pitch;
    ALVoiceUpdate *change;
    s32 gain;
    s32 samples;

    outputOffset = 0;
    inputOffset = 0;

    while (mixer->controlList) {
        control = mixer->controlList;
        previousTime = currentTime;
        currentTime = control->sampleTime;
        samples = currentTime - previousTime;
        if (samples > count) {
            break;
        }
        switch (control->type) {
        case AL_FILTER_START_VOICE_ALT:
            startWithRamp = mixer->controlList;
            if (startWithRamp->unityPitch) {
                mixer->filter.parameterHandler(mixer, AL_FILTER_SET_UNITY_PITCH, 0);
            }
            mixer->filter.parameterHandler(
                mixer, ENVMIX_SET_WAVETABLE, startWithRamp->payload.start.waveTable);
            mixer->filter.parameterHandler(mixer, AL_FILTER_START, 0);
            mixer->first = A_INIT;
            mixer->delta = 0;
            mixer->segmentEnd = startWithRamp->payload.start.rampSamples;
            volume = startWithRamp->payload.start.volume * startWithRamp->payload.start.volume;
            mixer->volume = volume >> ENVMIX_GAIN_BITS;
            mixer->pan = startWithRamp->payload.start.pan;
            mixer->dryAmount = g_asAudioEqualPowerTable[startWithRamp->payload.start.effectMix];
            mixer->wetAmount =
                g_asAudioEqualPowerTable[AL_PAN_RIGHT - startWithRamp->payload.start.effectMix];
            if (startWithRamp->payload.start.rampSamples) {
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
                pitch = startWithRamp->payload.start.pitch;
                mixer->filter.source->parameterHandler(
                    mixer->filter.source, AL_FILTER_SET_PITCH, *(void **)&pitch);
            }
            break;
        case AL_FILTER_SET_VOLUME:
        case AL_FILTER_SET_PAN:
        case AL_FILTER_SET_FXAMT:
            next = AppendEnvelopeMixCommands(
                mixer, &inputOffset, &outputOffset, samples, sampleOffset, next);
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
            change = mixer->controlList;
            if (change->type == AL_FILTER_SET_PAN) {
                mixer->pan = change->payload.pan;
            }
            if (change->type == AL_FILTER_SET_VOLUME) {
                mixer->delta = 0;
                gain = change->payload.volumeRamp.volume;
                gain *= gain;
                mixer->volume = gain >> ENVMIX_GAIN_BITS;
                mixer->segmentEnd = change->payload.volumeRamp.rampSamples;
            }
            if (change->type == AL_FILTER_SET_FXAMT) {
                mixer->dryAmount = g_asAudioEqualPowerTable[change->payload.effectMix];
                mixer->wetAmount =
                    g_asAudioEqualPowerTable[AL_PAN_RIGHT - change->payload.effectMix];
            }
            mixer->first = A_INIT;
            break;
        case AL_FILTER_START_VOICE:
            start = mixer->controlList;
            if (start->unityPitch) {
                mixer->filter.parameterHandler(mixer, AL_FILTER_SET_UNITY_PITCH, 0);
            }
            mixer->filter.parameterHandler(mixer, ENVMIX_SET_WAVETABLE, start->payload.waveTable);
            mixer->filter.parameterHandler(mixer, AL_FILTER_START, 0);
            break;
        case AL_FILTER_STOP_VOICE:
            next = AppendEnvelopeMixCommands(
                mixer, &inputOffset, &outputOffset, samples, sampleOffset, next);
            mixer->filter.parameterHandler(mixer, AL_FILTER_RESET, 0);
            break;
        case AL_FILTER_FREE_VOICE:
            driver = g_pAudioDriver;
            release = mixer->controlList;
            release->payload.physicalVoice->sampleOffset = 0;
            _freePVoice(driver, release->payload.physicalVoice);
            break;
        default:
            next = AppendEnvelopeMixCommands(
                mixer, &inputOffset, &outputOffset, samples, sampleOffset, next);
            mixer->filter.parameterHandler(
                mixer, mixer->controlList->type, mixer->controlList->payload.waveTable);
            break;
        }
        outputOffset += samples * sizeof(s16);
        count -= samples;
        control = mixer->controlList;
        mixer->controlList = control->next;
        if (!mixer->controlList) {
            mixer->controlTail = 0;
        }
        __freeParam(control);
    }
    next = AppendEnvelopeMixCommands(mixer, &inputOffset, &outputOffset, count, sampleOffset, next);
    if (mixer->delta > mixer->segmentEnd) {
        mixer->delta = mixer->segmentEnd;
    }
    return next;
}

s32 alEnvmixerParam(void *state, s32 parameter, void *value) {
    ALEnvMixer *mixer = state;

    switch (parameter) {
    case AL_FILTER_ADD_UPDATE:
        if (mixer->controlTail) {
            mixer->controlTail->next = value;
        } else {
            mixer->controlList = value;
        }
        mixer->controlTail = value;
        break;
    case AL_FILTER_RESET:
        mixer->first = A_INIT;
        mixer->motion = AL_STOPPED;
        mixer->volume = 1;
        if (mixer->filter.source) {
            mixer->filter.source->parameterHandler(mixer->filter.source, AL_FILTER_RESET, value);
        }
        break;
    case AL_FILTER_START:
        mixer->motion = AL_PLAYING;
        if (mixer->filter.source) {
            mixer->filter.source->parameterHandler(mixer->filter.source, AL_FILTER_START, value);
        }
        break;
    case AL_FILTER_SET_SOURCE:
        mixer->filter.source = value;
        break;
    default:
        if (mixer->filter.source) {
            mixer->filter.source->parameterHandler(mixer->filter.source, parameter, value);
        }
        break;
    }
    return 0;
}

static Acmd *AppendEnvelopeMixCommands(ALEnvMixer *mixer,
                                       s16 *inputOffset,
                                       s16 *outputOffset,
                                       s32 count,
                                       s32 sampleOffset,
                                       Acmd *commands) {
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

f64 ExtractDoubleMantissaExponent(f64 value, s32 *exponent) {
    f64 magnitude;

    *exponent = 0;
    if (value == 0.0) {
        return value;
    }

    magnitude = value > 0.0 ? value : -value;
    if (magnitude >= 1.0) {
        do {
            magnitude *= 0.5;
            ++*exponent;
        } while (magnitude >= 1.0);
    }
    while (magnitude < 0.5) {
        magnitude *= 2.0;
        --*exponent;
    }
    return value > 0.0 ? magnitude : -magnitude;
}

f64 ScaleDoubleByIntegerPowerOfTwo(f64 value, s32 exponent) {
    s32 multiplier;

    if (exponent != 0) {
        multiplier = 1 << exponent;
        value *= (f64)multiplier;
    }
    return value;
}

static s16 CalculateEnvelopeRateFixed16(f64 initial, f64 target, s32 count, u16 *fraction) {
    s16 integral;
    f64 reciprocal = 1.0 / count, logarithm, power, squared, mantissa;
    s32 steps, exponent, index;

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
        initial = 1.0f;
    }
    {
        f64 logarithms[ENVMIX_LOG_BINS] = {
            -0.912537, -0.752072, -0.607683, -0.476438, -0.356144, -0.245112, -0.142019, -0.045804};
        f64 rate;
        f64 fourthPower;

        steps = (s32)ScaleDoubleByIntegerPowerOfTwo(reciprocal, ENVMIX_ROOT_FRACTION_BITS);
        mantissa = ExtractDoubleMantissaExponent(target / initial, &exponent);
        index = (s32)ScaleDoubleByIntegerPowerOfTwo(mantissa, ENVMIX_LOG_INDEX_BITS);
        logarithm = (logarithms[index - ENVMIX_LOG_BINS] + exponent) * 0.6931471805599453;
        logarithm = logarithm / ScaleDoubleByIntegerPowerOfTwo(1.0f, ENVMIX_ROOT_FRACTION_BITS);
        power = 1.0 + logarithm;
        for (rate = 1.0; steps; steps >>= 1) {
            if (steps & 1) {
                rate *= power;
            }
            power *= power;
        }
        squared = rate * rate;
        fourthPower = squared * squared;
        rate = fourthPower * fourthPower;
        integral = (s32)rate;
        *fraction = (s32)((rate - (f32)integral) * ENVMIX_FRACTION_MAXIMUM);
    }
    return integral;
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
