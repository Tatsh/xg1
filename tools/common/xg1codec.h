#pragma once

/**
 * @file
 * LZSS and LZHUF codecs of the USA cartridge, and big-endian word access.
 */

#include <algorithm>
#include <array>
#include <cstdint>
#include <stdexcept>
#include <vector>

/** Codecs of the USA cartridge and big-endian word access. */
namespace Xg1 {

/** Byte buffer of a cartridge, a code image, or a compressed stream. */
using Bytes = std::vector<std::uint8_t>;

/**
 * Read a big-endian 32-bit word.
 *
 * @param data Byte buffer.
 * @param offset Offset of the word.
 * @return The word in host byte order.
 * @throws std::runtime_error The word does not fit inside `data`.
 */
inline std::uint32_t readWord(const Bytes &data, std::size_t offset) {
    if (offset > data.size() || data.size() - offset < 4) {
        throw std::runtime_error("word outside input");
    }
    return (std::uint32_t(data[offset]) << 24) | (std::uint32_t(data[offset + 1]) << 16) |
           (std::uint32_t(data[offset + 2]) << 8) | data[offset + 3];
}

/**
 * Write a big-endian 32-bit word.
 *
 * @param data Byte buffer to change.
 * @param offset Offset of the word.
 * @param value Word in host byte order.
 * @throws std::out_of_range The word does not fit inside `data`.
 */
inline void writeWord(Bytes &data, std::size_t offset, std::uint32_t value) {
    for (int shift = 24; shift >= 0; shift -= 8) {
        data.at(offset++) = (value >> shift) & 0xff;
    }
}

/** Result of a decompression. */
struct Decoded {
    Bytes bytes;          /*!< Decompressed bytes. */
    std::size_t consumed; /*!< Bytes of compressed input read. */
};

/**
 * Decompress an Okumura LZSS stream with a zero-filled 4 KiB ring starting at 0xfee and
 * least-significant-bit-first control bytes.
 *
 * @param input Buffer with the stream.
 * @param start Offset of the stream in `input`.
 * @param size Decompressed size in bytes.
 * @return The `size` decompressed bytes and the compressed bytes read.
 * @throws std::runtime_error The size exceeds 64 MiB or the stream ends early.
 */
inline Decoded decompressLzss(const Bytes &input, std::size_t start, std::size_t size) {
    if (size > 64 * 1024 * 1024) {
        throw std::runtime_error("unreasonable decoded size");
    }
    std::array<std::uint8_t, 4096> ring{};
    std::size_t cursor = 0xfee;
    std::size_t position = start;
    unsigned control = 0;
    Bytes output;
    output.reserve(size);
    while (output.size() < size) {
        if (!(control & 0x100)) {
            if (position >= input.size()) {
                throw std::runtime_error("truncated LZSS control");
            }
            control = input[position++] | 0xff00;
        }
        if (control & 1) {
            if (position >= input.size()) {
                throw std::runtime_error("truncated LZSS literal");
            }
            auto byte = input[position++];
            ring[cursor++ & 0xfff] = byte;
            output.push_back(byte);
        } else {
            if (position > input.size() || input.size() - position < 2) {
                throw std::runtime_error("truncated LZSS reference");
            }
            auto first = input[position++];
            auto second = input[position++];
            std::size_t source = first | ((second & 0xf0) << 4);
            std::size_t length = (second & 0x0f) + 3;
            for (std::size_t i = 0; i < length; ++i) {
                auto byte = ring[(source + i) & 0xfff];
                ring[cursor++ & 0xfff] = byte;
                if (output.size() < size) {
                    output.push_back(byte);
                }
            }
        }
        control >>= 1;
    }
    return {std::move(output), position - start};
}

/**
 * Compress with the encoder of Okumura's LZSS.C (1989) and a zero-filled ring. The encoder has an
 * 18-byte lookahead and a binary search tree per first byte, and it takes the first longest match
 * that the tree walk finds.
 *
 * @param input Bytes to compress.
 * @return The stream that `decompressLzss` reads.
 */
inline Bytes compressLzss(const Bytes &input) {
    constexpr int kRing = 4096;
    constexpr int kLookahead = 18;
    constexpr int kThreshold = 2;
    constexpr int kNil = kRing;
    std::vector<std::uint8_t> text(kRing + kLookahead - 1);
    std::vector<int> left(kRing + 1), right(kRing + 257, kNil), dad(kRing + 1, kNil);
    int matchPosition = 0;
    int matchLength = 0;
    auto insert = [&](int r) {
        int compare = 1;
        const std::uint8_t *key = &text[r];
        int p = kRing + 1 + key[0];
        right[r] = left[r] = kNil;
        matchLength = 0;
        for (;;) {
            if (compare >= 0) {
                if (right[p] != kNil) {
                    p = right[p];
                } else {
                    right[p] = r;
                    dad[r] = p;
                    return;
                }
            } else if (left[p] != kNil) {
                p = left[p];
            } else {
                left[p] = r;
                dad[r] = p;
                return;
            }
            int i = 1;
            for (; i < kLookahead; ++i) {
                if ((compare = key[i] - text[p + i]) != 0) {
                    break;
                }
            }
            if (i > matchLength) {
                matchPosition = p;
                if ((matchLength = i) >= kLookahead) {
                    break;
                }
            }
        }
        dad[r] = dad[p];
        left[r] = left[p];
        right[r] = right[p];
        dad[left[p]] = r;
        dad[right[p]] = r;
        if (right[dad[p]] == p) {
            right[dad[p]] = r;
        } else {
            left[dad[p]] = r;
        }
        dad[p] = kNil;
    };
    auto remove = [&](int p) {
        if (dad[p] == kNil) {
            return;
        }
        int q;
        if (right[p] == kNil) {
            q = left[p];
        } else if (left[p] == kNil) {
            q = right[p];
        } else {
            q = left[p];
            if (right[q] != kNil) {
                do {
                    q = right[q];
                } while (right[q] != kNil);
                right[dad[q]] = left[q];
                dad[left[q]] = dad[q];
                left[q] = left[p];
                dad[left[p]] = q;
            }
            right[q] = right[p];
            dad[right[p]] = q;
        }
        dad[q] = dad[p];
        if (right[dad[p]] == p) {
            right[dad[p]] = q;
        } else {
            left[dad[p]] = q;
        }
        dad[p] = kNil;
    };

    Bytes output;
    std::array<std::uint8_t, 17> code{};
    int codeLength = 1;
    unsigned mask = 1;
    std::size_t next = 0;
    int s = 0;
    int r = kRing - kLookahead;
    int length = 0;
    for (; length < kLookahead && next < input.size(); ++length) {
        text[r + length] = input[next++];
    }
    for (int i = 1; i <= kLookahead; ++i) {
        insert(r - i);
    }
    insert(r);
    while (length > 0) {
        if (matchLength > length) {
            matchLength = length;
        }
        if (matchLength <= kThreshold) {
            matchLength = 1;
            code[0] |= mask;
            code[codeLength++] = text[r];
        } else {
            code[codeLength++] = matchPosition & 0xff;
            code[codeLength++] = ((matchPosition >> 4) & 0xf0) | (matchLength - (kThreshold + 1));
        }
        if ((mask = (mask << 1) & 0xff) == 0) {
            output.insert(output.end(), code.begin(), code.begin() + codeLength);
            code[0] = 0;
            codeLength = 1;
            mask = 1;
        }
        int last = matchLength;
        int i = 0;
        for (; i < last && next < input.size(); ++i) {
            remove(s);
            auto byte = input[next++];
            text[s] = byte;
            if (s < kLookahead - 1) {
                text[s + kRing] = byte;
            }
            s = (s + 1) & (kRing - 1);
            r = (r + 1) & (kRing - 1);
            insert(r);
        }
        for (; i < last; ++i) {
            remove(s);
            s = (s + 1) & (kRing - 1);
            r = (r + 1) & (kRing - 1);
            if (--length) {
                insert(r);
            }
        }
    }
    if (codeLength > 1) {
        output.insert(output.end(), code.begin(), code.begin() + codeLength);
    }
    return output;
}

/**
 * Okumura and Yoshizaki LZHUF. The codec is LZSS over a zero-filled 4 KiB ring, with literals and
 * match lengths under an adaptive Huffman tree and match offsets under a static code whose low six
 * bits are raw.
 */
namespace Lzhuf {

/** Size of the ring of previous bytes. */
constexpr int kRingSize = 4096;
/** Longest match in bytes. */
constexpr int kLookahead = 60;
/** Longest match that is written as literals instead. */
constexpr int kThreshold = 2;
/** Number of Huffman symbols, one per literal byte and one per match length. */
constexpr int kSymbols = 256 - kThreshold + kLookahead;
/** Number of Huffman tree nodes. */
constexpr int kTableSize = kSymbols * 2 - 1;
/** Index of the root node of the Huffman tree. */
constexpr int kRoot = kTableSize - 1;
/** Root frequency at which the tree halves every frequency and rebuilds itself. */
constexpr unsigned kMaxFrequency = 0x8000;

/** Static code of the top six bits of an offset, three to eight bits long. */
struct PositionTables {
    std::array<std::uint8_t, 256> code{};     /*!< Top six offset bits, by first eight code bits. */
    std::array<std::uint8_t, 256> length{};   /*!< Code length in bits, by first eight code bits. */
    std::array<std::uint8_t, 64> firstByte{}; /*!< Code of the top six offset bits, left-aligned. */
    std::array<std::uint8_t, 64> codeLength{}; /*!< Code length in bits, by top six offset bits. */

    /** Fill the decoding and encoding tables. */
    PositionTables() {
        constexpr int runs[][3] = {
            {1, 32, 3}, {3, 16, 4}, {8, 8, 5}, {12, 4, 6}, {24, 2, 7}, {16, 1, 8}};
        int byte = 0;
        int value = 0;
        for (const auto &run : runs) {
            for (int i = 0; i < run[0]; ++i, ++value) {
                firstByte[value] = byte;
                codeLength[value] = run[2];
                for (int j = 0; j < run[1]; ++j, ++byte) {
                    code[byte] = value;
                    length[byte] = run[2];
                }
            }
        }
    }
};

/** Adaptive Huffman tree of the literals and match lengths. */
class Tree {
public:
    /** Frequency of each node, ordered ascending, then a 0xffff sentinel. */
    std::array<unsigned, kTableSize + 1> frequency{};
    /** Parent of each node, then the parent of each symbol at the symbol plus `kTableSize`. */
    std::array<int, kTableSize + kSymbols> parent{};
    /**
     * Left child of each node, whose right child follows it, or a symbol plus `kTableSize` for a
     * leaf.
     */
    std::array<int, kTableSize> child{};

    /** Build the tree with a frequency of one for every symbol. */
    Tree() {
        for (int i = 0; i < kSymbols; ++i) {
            frequency[i] = 1;
            child[i] = i + kTableSize;
            parent[i + kTableSize] = i;
        }
        int next = 0;
        for (int i = kSymbols; i < kTableSize; ++i) {
            frequency[i] = frequency[next] + frequency[next + 1];
            child[i] = next;
            parent[next] = parent[next + 1] = i;
            next += 2;
        }
        frequency[kTableSize] = 0xffff;
        parent[kRoot] = 0;
    }

    /**
     * Count one occurrence of a symbol and restore the frequency order. At `kMaxFrequency`, the
     * tree first halves every frequency and rebuilds itself.
     *
     * @param symbol Literal byte, or a match length plus 253.
     */
    void update(int symbol) {
        if (frequency[kRoot] == kMaxFrequency) {
            rebuild();
        }
        int node = parent[symbol + kTableSize];
        do {
            unsigned weight = ++frequency[node];
            if (weight > frequency[node + 1]) {
                int ahead = node + 2;
                while (weight > frequency[ahead]) {
                    ++ahead;
                }
                --ahead;
                frequency[node] = frequency[ahead];
                frequency[ahead] = weight;
                int left = child[node];
                parent[left] = ahead;
                if (left < kTableSize) {
                    parent[left + 1] = ahead;
                }
                int right = child[ahead];
                child[ahead] = left;
                parent[right] = node;
                if (right < kTableSize) {
                    parent[right + 1] = node;
                }
                child[node] = right;
                node = ahead;
            }
            node = parent[node];
        } while (node != 0);
    }

private:
    void rebuild() {
        int leaf = 0;
        for (int i = 0; i < kTableSize; ++i) {
            if (child[i] >= kTableSize) {
                frequency[leaf] = (frequency[i] + 1) >> 1;
                child[leaf] = child[i];
                ++leaf;
            }
        }
        int next = 0;
        for (int i = kSymbols; i < kTableSize; ++i, next += 2) {
            unsigned weight = frequency[next] + frequency[next + 1];
            frequency[i] = weight;
            int at = i - 1;
            while (weight < frequency[at]) {
                --at;
            }
            ++at;
            std::copy_backward(
                frequency.begin() + at, frequency.begin() + i, frequency.begin() + i + 1);
            frequency[at] = weight;
            std::copy_backward(child.begin() + at, child.begin() + i, child.begin() + i + 1);
            child[at] = next;
        }
        for (int i = 0; i < kTableSize; ++i) {
            int node = child[i];
            parent[node] = i;
            if (node < kTableSize) {
                parent[node + 1] = i;
            }
        }
    }
};

/**
 * Decompress an LZHUF stream. Bits after the end of `input` read as zero.
 *
 * @param input Buffer with the stream.
 * @param start Offset of the stream in `input`.
 * @param size Decompressed size in bytes.
 * @return The `size` decompressed bytes and the compressed bytes read.
 * @throws std::runtime_error The stream ends before the next symbol.
 */
inline Decoded decompress(const Bytes &input, std::size_t start, std::size_t size) {
    static const PositionTables tables;
    Tree tree;
    std::array<std::uint8_t, kRingSize> ring{};
    int cursor = kRingSize - kLookahead;
    std::size_t position = start;
    unsigned held = 0;
    int bits = 0;
    auto bit = [&]() {
        if (!bits) {
            held = position < input.size() ? input[position] : 0;
            ++position;
            bits = 8;
        }
        return (held >> --bits) & 1;
    };
    Bytes output;
    output.reserve(size);
    while (output.size() < size) {
        if (position > input.size()) {
            throw std::runtime_error("truncated LZHUF stream");
        }
        int node = tree.child[kRoot];
        while (node < kTableSize) {
            node = tree.child[node + bit()];
        }
        int symbol = node - kTableSize;
        tree.update(symbol);
        if (symbol < 256) {
            output.push_back(symbol);
            ring[cursor] = symbol;
            cursor = (cursor + 1) & (kRingSize - 1);
            continue;
        }
        int length = symbol - 255 + kThreshold;
        unsigned byte = 0;
        for (int i = 0; i < 8; ++i) {
            byte = (byte << 1) | bit();
        }
        unsigned offset = unsigned(tables.code[byte]) << 6;
        for (int extra = tables.length[byte] - 2; extra > 0; --extra) {
            byte = ((byte << 1) | bit()) & 0xffff;
        }
        int source = (cursor - int(offset | (byte & 0x3f)) - 1) & (kRingSize - 1);
        for (int i = 0; i < length && output.size() < size; ++i) {
            auto value = ring[source];
            output.push_back(value);
            ring[cursor] = value;
            source = (source + 1) & (kRingSize - 1);
            cursor = (cursor + 1) & (kRingSize - 1);
        }
    }
    return {std::move(output), position - start};
}

/** Binary-tree match finder of the original LZHUF encoder. */
class Matcher {
public:
    /** Ring of previous bytes, then a copy of its first `kLookahead - 1` bytes. */
    std::array<std::uint8_t, kRingSize + kLookahead - 1> text{};
    /** Distance minus one of the longest match that `insert` found. */
    int matchPosition = 0;
    /** Length in bytes of the longest match that `insert` found. */
    int matchLength = 0;

    /** Create a match finder with empty trees. */
    Matcher() {
        std::fill(right.begin() + kRingSize + 1, right.end(), kNil);
        std::fill(dad.begin(), dad.begin() + kRingSize, kNil);
    }

    /**
     * Add the string at a ring position to its tree and record the longest match among the
     * strings already there, the nearest one when several have that length. A string equal over
     * `kLookahead` bytes replaces its match in the tree.
     *
     * @param r Ring position of the string.
     */
    void insert(int r) {
        int compare = 1;
        const std::uint8_t *key = &text[r];
        int p = kRingSize + 1 + key[0];
        right[r] = left[r] = kNil;
        matchLength = 0;
        for (;;) {
            if (compare >= 0) {
                if (right[p] != kNil) {
                    p = right[p];
                } else {
                    right[p] = r;
                    dad[r] = p;
                    return;
                }
            } else if (left[p] != kNil) {
                p = left[p];
            } else {
                left[p] = r;
                dad[r] = p;
                return;
            }
            int i = 1;
            for (; i < kLookahead; ++i) {
                if ((compare = key[i] - text[p + i]) != 0) {
                    break;
                }
            }
            if (i > kThreshold) {
                int distance = ((r - p) & (kRingSize - 1)) - 1;
                if (i > matchLength) {
                    matchPosition = distance;
                    if ((matchLength = i) >= kLookahead) {
                        break;
                    }
                } else if (i == matchLength && distance < matchPosition) {
                    matchPosition = distance;
                }
            }
        }
        dad[r] = dad[p];
        left[r] = left[p];
        right[r] = right[p];
        dad[left[p]] = r;
        dad[right[p]] = r;
        if (right[dad[p]] == p) {
            right[dad[p]] = r;
        } else {
            left[dad[p]] = r;
        }
        dad[p] = kNil;
    }

    /**
     * Remove the string at a ring position from its tree, if present.
     *
     * @param p Ring position of the string.
     */
    void remove(int p) {
        if (dad[p] == kNil) {
            return;
        }
        int q;
        if (right[p] == kNil) {
            q = left[p];
        } else if (left[p] == kNil) {
            q = right[p];
        } else {
            q = left[p];
            if (right[q] != kNil) {
                do {
                    q = right[q];
                } while (right[q] != kNil);
                right[dad[q]] = left[q];
                dad[left[q]] = dad[q];
                left[q] = left[p];
                dad[left[p]] = q;
            }
            right[q] = right[p];
            dad[right[p]] = q;
        }
        dad[q] = dad[p];
        if (right[dad[p]] == p) {
            right[dad[p]] = q;
        } else {
            left[dad[p]] = q;
        }
        dad[p] = kNil;
    }

private:
    static constexpr int kNil = kRingSize;
    std::array<int, kRingSize + 1> left{};
    std::array<int, kRingSize + 257> right{};
    std::array<int, kRingSize + 1> dad{};
};

/**
 * Compress with the LZHUF encoder.
 *
 * @param input Bytes to compress.
 * @return The stream that `decompress` reads, padded with zero bits to a whole byte.
 */
inline Bytes compress(const Bytes &input) {
    static const PositionTables tables;
    Tree tree;
    Matcher matcher;
    Bytes output;
    unsigned pending = 0;
    int pendingBits = 0;
    auto put = [&](unsigned value, int count) {
        while (count--) {
            pending = (pending << 1) | ((value >> count) & 1);
            if (++pendingBits == 8) {
                output.push_back(pending);
                pending = 0;
                pendingBits = 0;
            }
        }
    };
    auto putSymbol = [&](int symbol) {
        std::vector<int> path;
        for (int k = tree.parent[symbol + kTableSize]; k != kRoot; k = tree.parent[k]) {
            path.push_back(k & 1);
        }
        for (auto bit = path.rbegin(); bit != path.rend(); ++bit) {
            put(*bit, 1);
        }
        tree.update(symbol);
    };

    auto &text = matcher.text;
    std::size_t next = 0;
    int s = 0;
    int r = kRingSize - kLookahead;
    int length = 0;
    for (; length < kLookahead && next < input.size(); ++length) {
        text[r + length] = input[next++];
    }
    for (int i = 1; i <= kLookahead; ++i) {
        matcher.insert(r - i);
    }
    matcher.insert(r);
    while (length > 0) {
        if (matcher.matchLength > length) {
            matcher.matchLength = length;
        }
        if (matcher.matchLength <= kThreshold) {
            matcher.matchLength = 1;
            putSymbol(text[r]);
        } else {
            putSymbol(255 - kThreshold + matcher.matchLength);
            int distance = matcher.matchPosition;
            put(tables.firstByte[distance >> 6] >> (8 - tables.codeLength[distance >> 6]),
                tables.codeLength[distance >> 6]);
            put(distance & 0x3f, 6);
        }
        int last = matcher.matchLength;
        int i = 0;
        for (; i < last && next < input.size(); ++i) {
            matcher.remove(s);
            auto byte = input[next++];
            text[s] = byte;
            if (s < kLookahead - 1) {
                text[s + kRingSize] = byte;
            }
            s = (s + 1) & (kRingSize - 1);
            r = (r + 1) & (kRingSize - 1);
            matcher.insert(r);
        }
        for (; i < last; ++i) {
            matcher.remove(s);
            s = (s + 1) & (kRingSize - 1);
            r = (r + 1) & (kRingSize - 1);
            if (--length) {
                matcher.insert(r);
            }
        }
    }
    if (pendingBits) {
        output.push_back(pending << (8 - pendingBits));
    }
    return output;
}

} // namespace Lzhuf
} // namespace Xg1
