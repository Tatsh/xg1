// LZSS and LZHUF codecs of the USA cartridge, and big-endian word access.
#pragma once

#include <algorithm>
#include <array>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace Xg1 {

using Bytes = std::vector<std::uint8_t>;

inline std::uint32_t readWord(const Bytes &data, std::size_t offset) {
    if (offset > data.size() || data.size() - offset < 4) {
        throw std::runtime_error("word outside input");
    }
    return (std::uint32_t(data[offset]) << 24) | (std::uint32_t(data[offset + 1]) << 16) |
           (std::uint32_t(data[offset + 2]) << 8) | data[offset + 3];
}

inline void writeWord(Bytes &data, std::size_t offset, std::uint32_t value) {
    for (int shift = 24; shift >= 0; shift -= 8) {
        data.at(offset++) = (value >> shift) & 0xff;
    }
}

struct Decoded {
    Bytes bytes;
    std::size_t consumed;
};

// Okumura LZSS with a zero-filled 4 KiB ring starting at 0xfee and least-significant-bit-first
// control bytes.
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

// The encoder of Okumura's LZSS.C (1989) with a zero-filled ring: an 18-byte lookahead, a binary
// search tree per first byte, and the first longest match the tree walk finds.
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

// Okumura and Yoshizaki LZHUF: LZSS over a zero-filled 4 KiB ring, literals and match lengths
// under an adaptive Huffman tree, and match offsets under a static code whose low six bits are raw.
namespace Lzhuf {

constexpr int kRingSize = 4096;
constexpr int kLookahead = 60;
constexpr int kThreshold = 2;
constexpr int kSymbols = 256 - kThreshold + kLookahead;
constexpr int kTableSize = kSymbols * 2 - 1;
constexpr int kRoot = kTableSize - 1;
constexpr unsigned kMaxFrequency = 0x8000;

// Static offset code: the top six bits of an offset map to a code of three to eight bits.
struct PositionTables {
    std::array<std::uint8_t, 256> code{};
    std::array<std::uint8_t, 256> length{};
    std::array<std::uint8_t, 64> firstByte{};
    std::array<std::uint8_t, 64> codeLength{};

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

class Tree {
public:
    std::array<unsigned, kTableSize + 1> frequency{};
    std::array<int, kTableSize + kSymbols> parent{};
    std::array<int, kTableSize> child{};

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

// The binary-tree match finder of the original LZHUF encoder.
class Matcher {
public:
    std::array<std::uint8_t, kRingSize + kLookahead - 1> text{};
    int matchPosition = 0;
    int matchLength = 0;

    Matcher() {
        std::fill(right.begin() + kRingSize + 1, right.end(), kNil);
        std::fill(dad.begin(), dad.begin() + kRingSize, kNil);
    }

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
