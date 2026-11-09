#include "common/libultra/include/memory.h"

#define BCOPY_WORD_BYTES ((s32)sizeof(s32))
#define BCOPY_HALFWORD_BYTES ((s32)sizeof(s16))
#define BCOPY_ALIGNMENT_MASK (BCOPY_WORD_BYTES - 1)
#define BCOPY_WORD_THRESHOLD (4 * BCOPY_WORD_BYTES)
#define BCOPY_LARGE_BLOCK_BYTES (8 * BCOPY_WORD_BYTES)
#define BCOPY_MEDIUM_BLOCK_BYTES (4 * BCOPY_WORD_BYTES)

void *bcopy(const void *source, void *destination, s32 count) {
    const s8 *input = source;
    s8 *output = destination;
    const s8 *end;
    s32 alignment;
    s8 byte;
    s16 halfword;
    s32 firstWord, secondWord, thirdWord, fourthWord;
    s32 fifthWord, sixthWord, seventhWord, eighthWord;

    if (!count || input == output) {
        return destination;
    }
    if ((ptrdiff_t)output < (ptrdiff_t)input || (ptrdiff_t)output >= (ptrdiff_t)(input + count)) {
        if (count >= BCOPY_WORD_THRESHOLD &&
            ((size_t)input & BCOPY_ALIGNMENT_MASK) == ((size_t)output & BCOPY_ALIGNMENT_MASK)) {
            alignment = (size_t)input & BCOPY_ALIGNMENT_MASK;
            if (alignment) {
                if (alignment == 1) {
                    byte = input[0];
                    halfword = *(const s16 *)(input + 1);
                    input += BCOPY_WORD_BYTES - 1;
                    output += BCOPY_WORD_BYTES - 1;
                    count -= BCOPY_WORD_BYTES - 1;
                    output[-3] = byte;
                    *(s16 *)(output - 2) = halfword;
                } else if (alignment == BCOPY_HALFWORD_BYTES) {
                    halfword = *(const s16 *)input;
                    input += BCOPY_HALFWORD_BYTES;
                    output += BCOPY_HALFWORD_BYTES;
                    count -= BCOPY_HALFWORD_BYTES;
                    *(s16 *)(output - BCOPY_HALFWORD_BYTES) = halfword;
                } else {
                    byte = *input++;
                    output++;
                    count--;
                    output[-1] = byte;
                }
            }
            while (count >= BCOPY_LARGE_BLOCK_BYTES) {
                firstWord = ((const s32 *)input)[0];
                secondWord = ((const s32 *)input)[1];
                thirdWord = ((const s32 *)input)[2];
                fourthWord = ((const s32 *)input)[3];
                fifthWord = ((const s32 *)input)[4];
                sixthWord = ((const s32 *)input)[5];
                seventhWord = ((const s32 *)input)[6];
                eighthWord = ((const s32 *)input)[7];
                input += BCOPY_LARGE_BLOCK_BYTES;
                output += BCOPY_LARGE_BLOCK_BYTES;
                count -= BCOPY_LARGE_BLOCK_BYTES;
                ((s32 *)output)[-8] = firstWord;
                ((s32 *)output)[-7] = secondWord;
                ((s32 *)output)[-6] = thirdWord;
                ((s32 *)output)[-5] = fourthWord;
                ((s32 *)output)[-4] = fifthWord;
                ((s32 *)output)[-3] = sixthWord;
                ((s32 *)output)[-2] = seventhWord;
                ((s32 *)output)[-1] = eighthWord;
            }
            while (count >= BCOPY_MEDIUM_BLOCK_BYTES) {
                firstWord = ((const s32 *)input)[0];
                secondWord = ((const s32 *)input)[1];
                thirdWord = ((const s32 *)input)[2];
                fourthWord = ((const s32 *)input)[3];
                input += BCOPY_MEDIUM_BLOCK_BYTES;
                output += BCOPY_MEDIUM_BLOCK_BYTES;
                count -= BCOPY_MEDIUM_BLOCK_BYTES;
                ((s32 *)output)[-4] = firstWord;
                ((s32 *)output)[-3] = secondWord;
                ((s32 *)output)[-2] = thirdWord;
                ((s32 *)output)[-1] = fourthWord;
            }
            while (count >= BCOPY_WORD_BYTES) {
                firstWord = *(const s32 *)input;
                input += BCOPY_WORD_BYTES;
                output += BCOPY_WORD_BYTES;
                count -= BCOPY_WORD_BYTES;
                ((s32 *)output)[-1] = firstWord;
            }
        }
        if (count) {
            end = input + count;
            do {
                *output++ = *input++;
            } while (input != end);
        }
    } else {
        input += count;
        output += count;
        if (count >= BCOPY_WORD_THRESHOLD &&
            ((size_t)input & BCOPY_ALIGNMENT_MASK) == ((size_t)output & BCOPY_ALIGNMENT_MASK)) {
            alignment = (size_t)input & BCOPY_ALIGNMENT_MASK;
            if (alignment) {
                if (alignment == BCOPY_WORD_BYTES - 1) {
                    byte = input[-1];
                    halfword = *(const s16 *)(input - 3);
                    input -= BCOPY_WORD_BYTES - 1;
                    output -= BCOPY_WORD_BYTES - 1;
                    count -= BCOPY_WORD_BYTES - 1;
                    output[2] = byte;
                    *(s16 *)output = halfword;
                } else if (alignment == BCOPY_HALFWORD_BYTES) {
                    halfword = *(const s16 *)(input - BCOPY_HALFWORD_BYTES);
                    input -= BCOPY_HALFWORD_BYTES;
                    output -= BCOPY_HALFWORD_BYTES;
                    count -= BCOPY_HALFWORD_BYTES;
                    *(s16 *)output = halfword;
                } else {
                    byte = *--input;
                    output--;
                    count--;
                    *output = byte;
                }
            }
            while (count >= BCOPY_LARGE_BLOCK_BYTES) {
                firstWord = ((const s32 *)input)[-1];
                secondWord = ((const s32 *)input)[-2];
                thirdWord = ((const s32 *)input)[-3];
                fourthWord = ((const s32 *)input)[-4];
                fifthWord = ((const s32 *)input)[-5];
                sixthWord = ((const s32 *)input)[-6];
                seventhWord = ((const s32 *)input)[-7];
                eighthWord = ((const s32 *)input)[-8];
                input -= BCOPY_LARGE_BLOCK_BYTES;
                output -= BCOPY_LARGE_BLOCK_BYTES;
                count -= BCOPY_LARGE_BLOCK_BYTES;
                ((s32 *)output)[7] = firstWord;
                ((s32 *)output)[6] = secondWord;
                ((s32 *)output)[5] = thirdWord;
                ((s32 *)output)[4] = fourthWord;
                ((s32 *)output)[3] = fifthWord;
                ((s32 *)output)[2] = sixthWord;
                ((s32 *)output)[1] = seventhWord;
                ((s32 *)output)[0] = eighthWord;
            }
            while (count >= BCOPY_MEDIUM_BLOCK_BYTES) {
                firstWord = ((const s32 *)input)[-1];
                secondWord = ((const s32 *)input)[-2];
                thirdWord = ((const s32 *)input)[-3];
                fourthWord = ((const s32 *)input)[-4];
                input -= BCOPY_MEDIUM_BLOCK_BYTES;
                output -= BCOPY_MEDIUM_BLOCK_BYTES;
                count -= BCOPY_MEDIUM_BLOCK_BYTES;
                ((s32 *)output)[3] = firstWord;
                ((s32 *)output)[2] = secondWord;
                ((s32 *)output)[1] = thirdWord;
                ((s32 *)output)[0] = fourthWord;
            }
            while (count >= BCOPY_WORD_BYTES) {
                firstWord = ((const s32 *)input)[-1];
                input -= BCOPY_WORD_BYTES;
                output -= BCOPY_WORD_BYTES;
                count -= BCOPY_WORD_BYTES;
                ((s32 *)output)[0] = firstWord;
            }
        }
        if (count) {
            end = input - count;
            do {
                *--output = *--input;
            } while (input != end);
        }
    }
    return destination;
}
