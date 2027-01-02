#ifndef XG1_N64_LIBULTRA_ABI_H
#define XG1_N64_LIBULTRA_ABI_H

/**
 * @file
 * Audio binary interface of the SDK: the RSP audio command record, its opcodes and flags, and
 * the macros that encode each command.
 */

#include "ultratypes.h"

/** Two consecutive words of an RSP audio command, in N64 memory order. */
typedef struct {
    u32 w0; /*!< Opcode in the high byte and packed arguments defined by that opcode. */
    u32 w1; /*!< Address, count, or packed arguments defined by the opcode. */
} Awords;

/** Eight-byte RSP audio packet with the N64 ABI's eight-byte alignment. */
typedef union Acmd {
    Awords words;            /*!< Command words consumed by the selected audio microcode. */
    s64 forceUnionAlignment; /*!< Alignment alternative required by the audio command ABI. */
} Acmd;

/** Opcode for clearing a DMEM byte interval. */
#define A_CLEARBUFF 2
/** Opcode for transferring the selected input buffer from RDRAM to DMEM. */
#define A_LOADBUFF 4
/** Opcode for resampling the selected audio buffer with persistent history. */
#define A_RESAMPLE 5
/** Opcode for transferring the selected output buffer from DMEM to RDRAM. */
#define A_SAVEBUFF 6
/** Opcode for assigning an RSP audio segment base address. */
#define A_SEGMENT 7
/** Opcode for selecting audio buffer offsets and transfer byte counts. */
#define A_SETBUFF 8
/** Opcode for moving a byte interval within DMEM. */
#define A_DMEMMOVE 10
/** Opcode for accumulating a signed Q15-scaled audio buffer into another buffer. */
#define A_MIXER 12
/** Opcode for loading ADPCM predictor coefficients. */
#define A_LOADADPCM 11
/** Opcode for applying the pole filter to the selected buffers. */
#define A_POLEF 14
/** Opcode for interleaving left and right channel samples. */
#define A_INTERLEAVE 13
/** Flags selecting the normal input and output buffers. */
#define A_MAIN 0
/** Filter flag requesting initialisation of persistent processing history. */
#define A_INIT 0x01
/** Filter flag requesting continuation with persistent processing history. */
#define A_CONTINUE 0x00

/**
 * Encode one command to clear an interval in RSP DMEM.
 * @param packet Writable command entry, evaluated once.
 * @param destination DMEM byte offset encoded in the low twenty-four bits.
 * @param count Byte count stored in the second command word.
 */
#define aClearBuffer(packet, destination, count)                                                   \
    {                                                                                              \
        Acmd *_a = (packet);                                                                       \
        _a->words.w0 = ((u32)A_CLEARBUFF << 24) | ((u32)(destination) & 0xffffff);                 \
        _a->words.w1 = (u32)(count);                                                               \
    }

/**
 * Encode one command selecting the buffers and byte count for subsequent processing.
 * @param packet Writable command entry, evaluated once.
 * @param flags Buffer-selection flags encoded in eight bits; A_MAIN selects normal buffers.
 * @param input Input DMEM byte offset encoded in sixteen bits.
 * @param output Output DMEM byte offset encoded in sixteen bits.
 * @param count Buffer or transfer byte count encoded in sixteen bits.
 */
#define aSetBuffer(packet, flags, input, output, count)                                            \
    {                                                                                              \
        Acmd *_a = (packet);                                                                       \
        _a->words.w0 =                                                                             \
            ((u32)A_SETBUFF << 24) | (((u32)(flags) & 255) << 16) | ((u32)(input) & 65535);        \
        _a->words.w1 = (((u32)(output) & 65535) << 16) | ((u32)(count) & 65535);                   \
    }

/**
 * Encode one RDRAM transfer into the input DMEM buffer selected by aSetBuffer.
 * @param packet Writable command entry, evaluated once.
 * @param address Address word supplied in the encoding required by the active microcode.
 */
#define aLoadBuffer(packet, address)                                                               \
    {                                                                                              \
        Acmd *_a = (packet);                                                                       \
        _a->words.w0 = A_LOADBUFF << 24;                                                           \
        _a->words.w1 = (u32)(address);                                                             \
    }

/**
 * Encode one move between byte intervals in RSP DMEM.
 * @param packet Writable command entry, evaluated once.
 * @param source Source DMEM byte offset encoded in the low twenty-four bits.
 * @param destination Destination DMEM byte offset encoded in sixteen bits.
 * @param count Transfer byte count encoded in sixteen bits.
 */
#define aDMEMMove(packet, source, destination, count)                                              \
    {                                                                                              \
        Acmd *_a = (packet);                                                                       \
        _a->words.w0 = (A_DMEMMOVE << 24) | ((source) & 0xffffff);                                 \
        _a->words.w1 = (((u32)(destination) & 65535) << 16) | ((count) & 65535);                   \
    }

/**
 * Encode one transfer of ADPCM predictor coefficients into RSP working storage.
 * @param packet Writable command entry, evaluated once.
 * @param count Coefficient byte count encoded in the low twenty-four bits.
 * @param address Coefficient address word in the encoding required by the active microcode.
 */
#define aLoadADPCM(packet, count, address)                                                         \
    {                                                                                              \
        Acmd *_a = (packet);                                                                       \
        _a->words.w0 = ((u32)A_LOADADPCM << 24) | ((u32)(count) & 0xffffff);                       \
        _a->words.w1 = (u32)(address);                                                             \
    }

/**
 * Encode one pole-filter operation over the selected audio buffers.
 * @param packet Writable command entry, evaluated once.
 * @param flags Filter control flags encoded in eight bits, including A_INIT or A_CONTINUE.
 * @param gain Gain coefficient encoded in sixteen bits.
 * @param state Address of persistent filter history in the active microcode's encoding.
 */
#define aPoleFilter(packet, flags, gain, state)                                                    \
    {                                                                                              \
        Acmd *_a = (packet);                                                                       \
        _a->words.w0 =                                                                             \
            ((u32)A_POLEF << 24) | (((u32)(flags) & 255) << 16) | ((u32)(gain) & 65535);           \
        _a->words.w1 = (u32)(state);                                                               \
    }

/**
 * Encode one scaled accumulation over the byte count selected by aSetBuffer.
 * @param packet Writable command entry, evaluated once.
 * @param flags Mixer flags encoded in eight bits; A_MAIN selects normal processing.
 * @param gain Signed Q15 gain encoded in sixteen bits.
 * @param input Source DMEM byte offset encoded in sixteen bits.
 * @param output Destination DMEM byte offset encoded in sixteen bits.
 */
#define aMix(packet, flags, gain, input, output)                                                   \
    {                                                                                              \
        Acmd *_a = (packet);                                                                       \
        _a->words.w0 =                                                                             \
            ((u32)A_MIXER << 24) | (((u32)(flags) & 255) << 16) | ((u32)(gain) & 65535);           \
        _a->words.w1 = (((u32)(input) & 65535) << 16) | ((u32)(output) & 65535);                   \
    }

/**
 * Encode one stereo interleave into the output buffer selected by aSetBuffer.
 * @param packet Writable command entry, evaluated once.
 * @param left Left-channel DMEM byte offset encoded in sixteen bits.
 * @param right Right-channel DMEM byte offset encoded in sixteen bits.
 */
#define aInterleave(packet, left, right)                                                           \
    {                                                                                              \
        Acmd *_a = (packet);                                                                       \
        _a->words.w0 = (u32)A_INTERLEAVE << 24;                                                    \
        _a->words.w1 = (((u32)(left) & 65535) << 16) | ((u32)(right) & 65535);                     \
    }

/**
 * Encode one transfer from the selected output DMEM buffer to RDRAM.
 * @param packet Writable command entry, evaluated once.
 * @param address Destination address in the encoding required by the active microcode.
 */
#define aSaveBuffer(packet, address)                                                               \
    {                                                                                              \
        Acmd *_a = (packet);                                                                       \
        _a->words.w0 = (u32)A_SAVEBUFF << 24;                                                      \
        _a->words.w1 = (u32)(address);                                                             \
    }

/**
 * Encode one resampling operation over the selected audio buffers.
 * @param packet Writable command entry, evaluated once.
 * @param flags Initialisation control encoded in eight bits.
 * @param pitch Unsigned Q15 pitch encoded in the low sixteen bits.
 * @param state Physical address of writable persistent resampling history.
 */
#define aResample(packet, flags, pitch, state)                                                     \
    {                                                                                              \
        Acmd *_a = (packet);                                                                       \
        _a->words.w0 =                                                                             \
            ((u32)A_RESAMPLE << 24) | (((u32)(flags) & 255) << 16) | ((u32)(pitch) & 65535);       \
        _a->words.w1 = (u32)(state);                                                               \
    }

#endif
