#ifndef XG1_AUDIO_H
#define XG1_AUDIO_H

#include "ultratypes.h"

/* shortcut: only accessed prefixes are recovered, extend these types before allocating objects. */
typedef struct {
    u8 unknown[12]; /* +0x00 */
    u32 ticks;
} ALCSeq;

typedef struct {
    u8 unknown[12]; /* +0x00 */
    u32 ticks;
} ALSeq;

typedef struct {
    u8 unknown[44]; /* +0x00 */
    s32 state;
} ALSeqPlayer;

typedef struct ALPlayer ALPlayer;

typedef struct {
    u8 unknown[60]; /* +0x00 */
    s32 currentSound;
} ALSndPlayer;

typedef struct {
    u8 unknown[22]; /* +0x00 */
    s16 priority;
} ALVoice;

typedef struct {
    ALPlayer *head;
} ALSynth;

/** @ghidraAddress USA: 0x80080b3c */
u32 alCSeqGetTicks(ALCSeq *sequence);

/** @ghidraAddress USA: 0x80080e20 */
s32 GetSequencePlayerState(ALSeqPlayer *player);

/** @ghidraAddress USA: 0x80083f68 */
u32 alSeqGetTicks(ALSeq *sequence);

/** @ghidraAddress USA: 0x800888c0 */
void ClearAudioSynthPlayers(ALSynth *synthesizer);

/** @ghidraAddress USA: 0x80088e30 */
void alSynSetPriority(ALSynth *synthesizer, ALVoice *voice, s16 priority);

/** @ghidraAddress USA: 0x80084d50 */
void alSndpSetSound(ALSndPlayer *player, s16 sound);

#endif
