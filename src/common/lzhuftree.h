#ifndef XG1_COMMON_LZHUFTREE_H
#define XG1_COMMON_LZHUFTREE_H

/**
 * @file
 * Adaptive Huffman tree of the LZHUF decoder and the routines that initialise and rebuild it.
 */

#include "ultratypes.h"

/** Sliding dictionary, symbol alphabet, and adaptive Huffman tree dimensions. */
enum {
    LZHUF_WINDOW_SIZE = 4096,  /*!< Bytes retained in the circular match dictionary. */
    LZHUF_MAX_MATCH = 60,      /*!< Maximum bytes represented by a match symbol. */
    LZHUF_MATCH_THRESHOLD = 2, /*!< Lengths above two encode dictionary matches. */
    LZHUF_LITERAL_COUNT = 256, /*!< Literal byte symbols preceding match-length symbols. */
    LZHUF_SYMBOL_COUNT = LZHUF_LITERAL_COUNT - LZHUF_MATCH_THRESHOLD +
        LZHUF_MAX_MATCH,                          /*!< Alphabet leaves. */
    LZHUF_TREE_SIZE = LZHUF_SYMBOL_COUNT * 2 - 1, /*!< Total leaf and internal nodes, 627. */
    LZHUF_ROOT = LZHUF_TREE_SIZE - 1,  /*!< Root index in the frequency and child arrays. */
    LZHUF_INITIAL_FREQUENCY = 1,       /*!< Unit frequency assigned to every leaf. */
    LZHUF_REBUILD_FREQUENCY = 0x8000,  /*!< Root frequency that triggers frequency rescaling. */
    LZHUF_FREQUENCY_SENTINEL = 0xffff, /*!< Terminal frequency beyond the tree root. */
    LZHUF_CHILD_PAIR_SIZE = 2,         /*!< Adjacent children consumed per internal node. */
    LZHUF_POSITION_LOW_BITS = 6,       /*!< Uncoded low bits following a distance prefix. */
    LZHUF_POSITION_LOW_MASK = (1 << LZHUF_POSITION_LOW_BITS) - 1 /*!< Low distance-bit mask. */
};

/** Nondecreasing node frequencies followed by an untouched 65535 sentinel.
 * @ghidraAddress USA: 0x80157a20
 */
extern u16 g_awLzhufNodeFrequencies[LZHUF_TREE_SIZE + 1];
/** Parent indices for tree nodes and external symbol references; the root parent is zero.
 * @ghidraAddress USA: 0x80157f10
 */
extern s16 g_anLzhufNodeParents[LZHUF_TREE_SIZE + LZHUF_SYMBOL_COUNT];
/** First child of each internal node, or LZHUF_TREE_SIZE plus the symbol for a leaf.
 * Internal children are adjacent nodes. Stored references are nonnegative signed 16-bit values.
 * @ghidraAddress USA: 0x80158670
 */
extern u16 g_awLzhufNodeChildren[LZHUF_TREE_SIZE];

/** Initialise the adaptive Huffman tree with unit-frequency leaves and paired children.
 * Set the frequency sentinel to 65535 and the root parent to zero.
 * @pre The shared tree arrays are writable and exclusively owned for the call.
 * @ghidraAddress USA: 0x80057324
 */
void InitializeLzhufTree(void);

/** Compact leaves, rescale frequencies, rebuild internal nodes, and repair parent links.
 * Each leaf frequency becomes (oldFrequency+1)/2, rounded down.
 * Rebuild internal nodes from consecutive pairs, inserting after existing equal frequencies.
 * Preserve symbol references, the frequency sentinel, and the root-parent slot. The new root
 * frequency is the sum of the rescaled leaf frequencies. Other parent slots are reconstructed.
 * @pre The three arrays contain a complete nondecreasing positive-frequency Huffman tree with
 * exactly LZHUF_SYMBOL_COUNT leaves. References and adjacent child pairs are valid. The root
 * frequency does not exceed 65535. Shared tree storage is exclusively owned for the call.
 * @ghidraAddress USA: 0x80057428
 */
void RebuildLzhufTree(void);

#endif
