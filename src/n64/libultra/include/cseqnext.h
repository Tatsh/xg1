#ifndef XG1_N64_LIBULTRA_CSEQNEXT_H
#define XG1_N64_LIBULTRA_CSEQNEXT_H

/**
 * @file
 * Byte-stream encodings of compressed MIDI sequences and the SDK routine that decodes the next
 * event of a sequence.
 */

#include "audio.h"

/** Compressed sequence byte-stream commands and encodings. */
enum {
    AL_CSEQ_BACK_REFERENCE = 0xfe,    /*!< Back-reference command, doubled for a literal byte. */
    AL_CSEQ_BACK_REFERENCE_BYTES = 4, /*!< Command, two distance bytes, and one length byte. */
    AL_CSEQ_META = 0xff,              /*!< Prefix for compressed sequence meta events. */
    AL_CSEQ_TEMPO = 0x51,             /*!< Three-byte microseconds-per-quarter-note meta event. */
    AL_CSEQ_TRACK_END = 0x2f,         /*!< End of the selected track. */
    AL_CSEQ_LOOP_START = 0x2e,        /*!< Loop start with two discarded operand bytes. */
    AL_CSEQ_LOOP_END = 0x2d,          /*!< Loop end with mutable counts and a backward distance. */
    AL_CSEQ_LOOP_FOREVER = 0xff,      /*!< Repeat without decrementing the current loop count. */
    AL_CSEQ_LOOP_TAIL_BYTES = 5,      /*!< Current count followed by four distance bytes. */
    AL_CSEQ_CONTINUATION = 0x80,      /*!< Variable-length continuation or MIDI status flag. */
    AL_CSEQ_VALUE_MASK = 0x7f,        /*!< Payload bits of a variable-length byte. */
    AL_CSEQ_VALUE_BITS = 7            /*!< Payload bits appended per variable-length byte. */
};

/**
 * Decode the earliest event among active compressed sequence tracks.
 *
 * Ties select the lowest track index. Tick arithmetic wraps modulo 2^32. Track-end events skip
 * the following delta only while other tracks remain. Meta events other than tempo and loop
 * boundaries preserve running status. Unrecognised meta types preserve the previous event type
 * and payload. Only fields required by the decoded event are overwritten.
 *
 * @param[in,out] sequence Writable sequence with at least one active track whose residual delta,
 * after any previous-delta subtraction, is less than UINT32_MAX. Stream and back-reference
 * pointers must provide every encoded byte read. Loop-end operands require writable storage.
 * @param[in,out] event Non-null writable output, distinct from sequence and its stream storage.
 * Existing fields must be initialised if unrecognised meta events can occur.
 * @ghidraAddress USA: 0x800805c4
 */
void alCSeqNextEvent(ALCSeq *sequence, ALAudioEvent *event);

#endif
