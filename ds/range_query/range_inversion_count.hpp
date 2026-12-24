#ifndef M1UNE_DS_RANGE_QUERY_RANGE_INVERSION_COUNT_HPP
#define M1UNE_DS_RANGE_QUERY_RANGE_INVERSION_COUNT_HPP 1

#include <algorithm>
#include <bit>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <vector>

#include "../detail/wavelet_matrix_bit_vector.hpp"

namespace m1une::ds {

// Static range inversion counts with O(N sqrt N) construction and O(sqrt N) queries.
template <class T>
struct RangeInversionCount {
   private:
    using Bits = detail::WaveletMatrixBitVector;
    int _n = 0, _block_size = 1, _blocks = 0, _words = 0;
    std::vector<int> _rank, _local_rank, _order;
    std::vector<int> _prefix, _suffix;
    std::vector<Bits> _boundary;
    // Row last contains the entries 0 <= first <= last.
    std::vector<long long> _full;

    // Row i is the set of local ranks strictly before i in the same block.
    struct Word {
        std::uint64_t mask;
        int before;
    };
    std::vector<Word> _local;
    std::vector<std::uint64_t> _recent;

    int block_end(int block) const {
        int start = block * _block_size;
        return start + std::min(_block_size, _n - start);
    }

    int local_less(int i, int rank) const {
        const Word& w = _local[std::size_t(i) * _words + rank / 64];
        return w.before + std::popcount(w.mask & ((std::uint64_t(1) << (rank % 64)) - 1));
    }

    std::size_t index(int first, int last) const {
        return std::size_t(last) * (last + 1) / 2 + first;
    }

    void build_order(const std::vector<T>& values) {
        // Breaking ties by original position makes ranks unique without
        // introducing inversions between equal values.
        std::vector<int> ids(_n), count(_blocks);
        std::iota(ids.begin(), ids.end(), 0);
        std::sort(ids.begin(), ids.end(), [&](int i, int j) {
            if (values[i] < values[j]) return true;
            if (values[j] < values[i]) return false;
            return i < j;
        });
        for (int r = 0; r < _n; ++r) {
            int i = ids[r], b = i / _block_size;
            _rank[i] = r;
            _local_rank[i] = count[b]++;
            _order[b * _block_size + _local_rank[i]] = i;
        }
    }

    // Bit k records an inversion with the element k+1 positions earlier.
    void build_recent() {
        _recent.resize(_n);
        for (int i = 1; i < _n; ++i) {
            std::uint64_t mask = 0;
            for (int j = std::max(0, i - 64); j < i; ++j) {
                mask = (mask << 1) | (_rank[j] > _rank[i]);
            }
            _recent[i] = mask;
        }
    }

    void build_ranks() {
        _boundary.reserve(_blocks + 1);
        _boundary.emplace_back(_n);
        std::vector<std::uint64_t> mask(_words);
        for (int b = 0; b < _blocks; ++b) {
            int start = b * _block_size, end = block_end(b);
            _boundary.push_back(_boundary.back());
            Bits& bits = _boundary.back();
            std::fill(mask.begin(), mask.end(), 0);
            for (int i = start; i < end; ++i) {
                int r = _rank[i], k = _local_rank[i];
                bits.bits[r / 64] |= std::uint64_t(1) << (r % 64);
                int before = 0;
                for (int w = 0; w < _words; ++w) {
                    _local[std::size_t(i) * _words + w] = {mask[w], before};
                    before += std::popcount(mask[w]);
                }
                int smaller = local_less(i, k);
                _prefix[i] = (i == start ? 0 : _prefix[i - 1]) + (i - start - smaller);
                _suffix[i] = k - smaller;
                mask[k / 64] |= std::uint64_t(1) << (k % 64);
            }
            for (int i = end - 2; i >= start; --i) _suffix[i] += _suffix[i + 1];
            bits.build();
        }
    }

    void build_full_blocks() {
        std::vector<int> greater(_n);
        for (int i = 0; i < _n; ++i) {
            int b = i / _block_size;
            greater[i] = b * _block_size - _boundary[b].rank1(_rank[i]);
        }
        for (int first = 0; first < _blocks; ++first) {
            long long total = 0;
            for (int b = first; b < _blocks; ++b) {
                int end = block_end(b);
                total += _prefix[end - 1];
                // Count larger elements in complete blocks [first, b).
                for (int i = b * _block_size; i < end; ++i) {
                    total += greater[i] - first * _block_size + _boundary[first].rank1(_rank[i]);
                }
                _full[index(first, b + 1)] = total;
            }
        }
    }

   public:
    RangeInversionCount() = default;

    explicit RangeInversionCount(const std::vector<T>& values)
        : _n(int(values.size())),
          _block_size(std::max(1, int(std::ceil(0.4 * std::sqrt(_n))))),
          _blocks(_n ? 1 + (_n - 1) / _block_size : 0),
          _words((_block_size + 63) / 64),
          _rank(_n), _local_rank(_n), _order(_n), _prefix(_n), _suffix(_n),
          _full(std::size_t(_blocks + 1) * (_blocks + 2) / 2),
          _local(std::size_t(_n) * _words) {
        if (_n == 0) return;
        build_order(values);
        build_recent();
        build_ranks();
        build_full_blocks();
    }

    int size() const { return _n; }
    bool empty() const { return _n == 0; }
    int block_size() const { return _block_size; }

    long long query(int left, int right) const {
        assert(0 <= left && left <= right && right <= _n);
        if (right - left <= 1) return 0;
        if (right - left <= 65) {
            int count = 0;
            std::uint64_t mask = 1;
            for (int i = left + 1; i < right; ++i) {
                count += std::popcount(_recent[i] & mask);
                mask = (mask << 1) | 1;
            }
            return count;
        }
        int a = left / _block_size, b = (right - 1) / _block_size;
        if (a == b) {
            int omitted = left - a * _block_size;
            if (omitted == 0) return _prefix[right - 1];
            if (right == block_end(a)) return _suffix[left];
            long long result = _prefix[right - 1] - _prefix[left - 1];
            for (int j = left; j < right; ++j) {
                result -= omitted - local_less(left, _local_rank[j]);
            }
            return result;
        }

        int s = (a + 1) * _block_size, t = b * _block_size;
        long long result = _full[index(a + 1, b)] + _suffix[left] + _prefix[right - 1];
        if (s < t) {
            for (int i = left; i < s; ++i) {
                result += _boundary[b].rank1(_rank[i]) - _boundary[a + 1].rank1(_rank[i]);
            }
            for (int j = t; j < right; ++j) {
                result += (t - s) - (_boundary[b].rank1(_rank[j]) - _boundary[a + 1].rank1(_rank[j]));
            }
        }
        // Merge the two sorted blocks, skipping positions outside the query.
        int j = t, smaller = 0, end = block_end(b);
        for (int i = a * _block_size; i < s; ++i) {
            int pos = _order[i];
            if (pos < left) continue;
            while (j < end && _rank[_order[j]] < _rank[pos]) {
                smaller += _order[j++] < right;
            }
            result += smaller;
        }
        return result;
    }

    long long inversion_count(int left, int right) const {
        return query(left, right);
    }
};

}  // namespace m1une::ds

#endif  // M1UNE_DS_RANGE_QUERY_RANGE_INVERSION_COUNT_HPP
