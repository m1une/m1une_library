#ifndef M1UNE_UTILITIES_DYNAMIC_BITSET_HPP
#define M1UNE_UTILITIES_DYNAMIC_BITSET_HPP 1

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <vector>

#include "detail/bit_shift.hpp"

namespace m1une {
namespace utilities {

struct DynamicBitset {
   private:
    static constexpr int BITS_PER_BLOCK = 64;
    static constexpr uint64_t FULL_BLOCK = ~uint64_t{0};

    int _n;
    std::vector<uint64_t> blocks;

    static int block_count(int n) {
        assert(n >= 0);
        return n / BITS_PER_BLOCK + (n % BITS_PER_BLOCK != 0);
    }

    uint64_t tail_mask() const {
        const int rem = _n & (BITS_PER_BLOCK - 1);
        return rem == 0 ? FULL_BLOCK : ((uint64_t{1} << rem) - 1);
    }

    // Keep unused bits in the last block equal to zero.
    void clean() {
        if (!blocks.empty()) blocks.back() &= tail_mask();
    }

   public:
    DynamicBitset() : _n(0), blocks() {}

    explicit DynamicBitset(int n, bool val = false) : _n(n), blocks(block_count(n), val ? FULL_BLOCK : 0) {
        if (val) clean();
    }

    // Returns the logical number of bits.
    int size() const {
        return _n;
    }

    // Preserve the common prefix and initialize only newly added bits.
    void resize(int n, bool val = false) {
        const std::size_t old_blocks = blocks.size();
        blocks.resize(block_count(n), val ? FULL_BLOCK : 0);
        if (_n < n && val && old_blocks != 0) blocks[old_blocks - 1] |= ~tail_mask();
        _n = n;
        clean();
    }

    // Returns whether the bit at index i is set.
    bool test(int i) const {
        assert(0 <= i && i < _n);
        return (blocks[i >> 6] >> (i & (BITS_PER_BLOCK - 1))) & 1;
    }

    // Sets the bit at index i to true.
    void set(int i) {
        assert(0 <= i && i < _n);
        blocks[i >> 6] |= uint64_t{1} << (i & (BITS_PER_BLOCK - 1));
    }

    // Sets all bits to true.
    void set() {
        std::fill(blocks.begin(), blocks.end(), FULL_BLOCK);
        clean();
    }

    // Sets the bit at index i to false.
    void reset(int i) {
        assert(0 <= i && i < _n);
        blocks[i >> 6] &= ~(uint64_t{1} << (i & (BITS_PER_BLOCK - 1)));
    }

    // Sets all bits to false.
    void reset() {
        std::fill(blocks.begin(), blocks.end(), uint64_t{0});
    }

    // Flips the bit at index i.
    void flip(int i) {
        assert(0 <= i && i < _n);
        blocks[i >> 6] ^= uint64_t{1} << (i & (BITS_PER_BLOCK - 1));
    }

    // Flips all bits.
    void flip() {
        for (uint64_t& block : blocks) block = ~block;
        clean();
    }

    // Returns the number of set bits.
    int popcount() const {
        int res = 0;
        for (uint64_t block : blocks) res += __builtin_popcountll(block);
        return res;
    }

    // Number of set bits in [l, r).
    int count(int l, int r) const {
        assert(0 <= l && l <= r && r <= _n);
        if (l == r) return 0;
        const int first = l >> 6, last = (r - 1) >> 6;
        const uint64_t left = FULL_BLOCK << (l & 63);
        const uint64_t right = FULL_BLOCK >> (63 - ((r - 1) & 63));
        if (first == last) return __builtin_popcountll(blocks[first] & left & right);
        int result = __builtin_popcountll(blocks[first] & left)
                   + __builtin_popcountll(blocks[last] & right);
        for (int i = first + 1; i < last; ++i) result += __builtin_popcountll(blocks[i]);
        return result;
    }

    // Find the next set bit strictly after i, or -1 when exhausted.
    int find_next(int i) const {
        assert(-1 <= i && i < _n);
        if (++i == _n) return -1;
        int block = i >> 6;
        uint64_t word = blocks[block] & (FULL_BLOCK << (i & 63));
        while (!word) {
            if (++block == int(blocks.size())) return -1;
            word = blocks[block];
        }
        return (block << 6) + __builtin_ctzll(word);
    }

    int find_first() const {
        return find_next(-1);
    }

    int lowbit() const {
        return find_first();
    }

    // Returns the index of the most significant set bit, or -1 if no bit is set.
    int topbit() const {
        for (int i = static_cast<int>(blocks.size()) - 1; i >= 0; --i) {
            if (blocks[i] != 0) return (i << 6) + (BITS_PER_BLOCK - 1 - __builtin_clzll(blocks[i]));
        }
        return -1;
    }

    // Returns whether at least one bit is set.
    bool any() const {
        for (uint64_t block : blocks) {
            if (block != 0) return true;
        }
        return false;
    }

    // Returns whether every logical bit is set.
    // Parentheses keep the contest template's function-like all macro inactive.
    bool (all)() const {
        return all_set();
    }

    bool all_set() const {
        if (_n == 0) return true;

        const int m = static_cast<int>(blocks.size());
        for (int i = 0; i + 1 < m; ++i) {
            if (blocks[i] != FULL_BLOCK) return false;
        }
        return blocks.back() == tail_mask();
    }

    // Returns whether no bit is set.
    bool none() const {
        return !any();
    }

    DynamicBitset& operator<<=(int k) {
        assert(k >= 0);
        if (k >= _n) reset();
        else if (k) {
            detail::shift_left_blocks<false>(blocks, k);
            clean();
        }
        return *this;
    }

    // Equivalent to *this |= (*this << k), without allocating a copy.
    DynamicBitset& or_shift_left(int k) {
        assert(k >= 0);
        if (0 < k && k < _n) {
            detail::shift_left_blocks<true>(blocks, k);
            clean();
        }
        return *this;
    }

    DynamicBitset& operator>>=(int k) {
        assert(k >= 0);
        if (k >= _n) reset();
        else if (k) {
            const int offset = k >> 6, shift = k & 63;
            const int end = int(blocks.size()) - offset;
            for (int i = 0; i < end; ++i) {
                uint64_t value = blocks[i + offset] >> shift;
                if (shift && i + 1 < end) {
                    value |= blocks[i + offset + 1] << (BITS_PER_BLOCK - shift);
                }
                blocks[i] = value;
            }
            std::fill(blocks.begin() + end, blocks.end(), uint64_t{0});
        }
        return *this;
    }

    friend DynamicBitset operator<<(DynamicBitset bits, int k) {
        bits <<= k;
        return bits;
    }

    friend DynamicBitset operator>>(DynamicBitset bits, int k) {
        bits >>= k;
        return bits;
    }

    DynamicBitset& operator&=(const DynamicBitset& other) {
        assert(_n == other._n);
        const std::size_t m = blocks.size();
        for (std::size_t i = 0; i < m; ++i) blocks[i] &= other.blocks[i];
        return *this;
    }

    DynamicBitset& operator|=(const DynamicBitset& other) {
        assert(_n == other._n);
        const std::size_t m = blocks.size();
        for (std::size_t i = 0; i < m; ++i) blocks[i] |= other.blocks[i];
        return *this;
    }

    DynamicBitset& operator^=(const DynamicBitset& other) {
        assert(_n == other._n);
        const std::size_t m = blocks.size();
        for (std::size_t i = 0; i < m; ++i) blocks[i] ^= other.blocks[i];
        return *this;
    }

    DynamicBitset operator~() const {
        DynamicBitset res = *this;
        res.flip();
        return res;
    }

    friend DynamicBitset operator&(DynamicBitset lhs, const DynamicBitset& rhs) {
        lhs &= rhs;
        return lhs;
    }

    friend DynamicBitset operator|(DynamicBitset lhs, const DynamicBitset& rhs) {
        lhs |= rhs;
        return lhs;
    }

    friend DynamicBitset operator^(DynamicBitset lhs, const DynamicBitset& rhs) {
        lhs ^= rhs;
        return lhs;
    }
};

}  // namespace utilities
}  // namespace m1une

#endif  // M1UNE_UTILITIES_DYNAMIC_BITSET_HPP
