#ifndef M1UNE_DS_RANGE_QUERY_MERGE_SORT_TREE_HPP
#define M1UNE_DS_RANGE_QUERY_MERGE_SORT_TREE_HPP 1

#include <algorithm>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <limits>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

#include "../detail/wavelet_matrix_bit_vector.hpp"

namespace m1une {
namespace ds {

// Static range counting, sums, and order statistics for arbitrary ordered values.
template <class T, class Sum = std::conditional_t<std::is_integral_v<T> && (sizeof(T) <= 4), long long, T>>
class MergeSortTree {
   private:
    static constexpr bool supports_sum = requires(Sum left, Sum right, const T& value) {
        Sum{};
        static_cast<Sum>(value);
        { left + right } -> std::convertible_to<Sum>;
        { left - right } -> std::convertible_to<Sum>;
    };

    // Each level consists of consecutive sorted runs of the same width,
    // with a possibly shorter final run. Level zero is the original input.
    using StoredSum = std::conditional_t<supports_sum, Sum, unsigned char>;
    using Iterator = typename std::vector<T>::const_iterator;
    struct Level {
        std::vector<T> values;
        std::vector<StoredSum> prefix;
        detail::WaveletMatrixBitVector from_right;
    };

    struct Node {
        const Level& level;
        int offset, length;

        Iterator begin() const { return level.values.begin() + offset; }

        // Inclusive prefixes restart at each run, with no extra zero slot.
        Sum prefix(int count) const requires(supports_sum) {
            if (count == 0) return Sum{};
            if (length == 1) return static_cast<Sum>(level.values[offset]);
            return level.prefix[offset + count - 1];
        }
    };

    int _n;
    std::vector<Level> _levels;
    std::vector<T> _sorted_values;
    std::vector<StoredSum> _original_prefix_sum;

    int lower_rank(const T& value) const {
        const auto& row = _levels.back().values;
        return int(std::lower_bound(row.begin(), row.end(), value) - row.begin());
    }

    int upper_rank(const T& value) const {
        const auto& row = _levels.back().values;
        return int(std::upper_bound(row.begin(), row.end(), value) - row.begin());
    }

    // [lo, hi) is a slice of the current sorted run. Rank on the merge
    // bits maps it to both children without another binary search.
    template <class Callback>
    void visit(int left, int right, int lo, int hi, Callback callback) const {
        if (left == right || lo == hi) return;
        auto descend = [&](auto&& self, int h, int start, int end, int a, int b) -> void {
            if (a == b) return;
            const auto& row = _levels[h];
            if (left <= start && end <= right) {
                callback(Node{row, start, end - start}, a, b);
                return;
            }
            int mid = start + (1 << (h - 1));
            // Earlier runs are complete, so exactly start/2 bits are set.
            int ra = a == 0 ? 0 : row.from_right.rank1(start + a) - start / 2;
            int rb = row.from_right.rank1(start + b) - start / 2;
            if (left < mid) self(self, h - 1, start, std::min(mid, end), a - ra, b - rb);
            if (mid < right) self(self, h - 1, mid, end, ra, rb);
        };
        descend(descend, int(_levels.size()) - 1, 0, _n, lo, hi);
    }

    int count_slice(int left, int right, int lo, int hi) const {
        int result = 0;
        visit(left, right, lo, hi, [&](const Node&, int a, int b) { result += b - a; });
        return result;
    }

    Sum sum_slice(int left, int right, int lo, int hi) const requires(supports_sum) {
        Sum result{};
        visit(left, right, lo, hi, [&](const Node& node, int a, int b) {
            result = result + (node.prefix(b) - node.prefix(a));
        });
        return result;
    }

    static bool equivalent(const T& left, const T& right) {
        return !(left < right) && !(right < left);
    }

   public:
    MergeSortTree() : MergeSortTree(std::vector<T>()) {}

    explicit MergeSortTree(const std::vector<T>& values) : _n(int(values.size())) {
        assert(values.size() <= std::size_t(std::numeric_limits<int>::max()));
        if constexpr (supports_sum) {
            _original_prefix_sum.reserve(values.size() + 1);
            _original_prefix_sum.push_back(Sum{});
            for (const T& value : values) {
                _original_prefix_sum.push_back(_original_prefix_sum.back() + static_cast<Sum>(value));
            }
        }

        const std::size_t n = values.size();
        // Singletons use the input values directly for filtered sums.
        _levels.push_back(Level{values, {}, {}});
        for (std::size_t half = 1; half < n; half *= 2) {
            const auto width = 2 * half;
            auto& row = _levels.emplace_back();
            const auto& prev = _levels[_levels.size() - 2].values;
            row.values.reserve(n);
            row.from_right = detail::WaveletMatrixBitVector(_n);
            for (std::size_t start = 0; start < n; start += width) {
                std::size_t mid = std::min(n, start + half), end = std::min(n, start + width);
                std::size_t a = start, b = mid;
                for (std::size_t i = start; i < end; ++i) {
                    if (a == mid || (b < end && prev[b] < prev[a])) {
                        row.from_right.bits[i >> 6] |= std::uint64_t(1) << (i & 63);
                        row.values.push_back(prev[b++]);
                    } else {
                        row.values.push_back(prev[a++]);
                    }
                }
            }
            row.from_right.build();
            if constexpr (supports_sum) {
                row.prefix.reserve(n);
                for (std::size_t start = 0; start < n; start += width) {
                    Sum total{};
                    const auto last = std::min(n, start + width);
                    for (std::size_t i = start; i < last; ++i) {
                        total = total + static_cast<Sum>(row.values[i]);
                        row.prefix.push_back(total);
                    }
                }
            }
        }
        const auto& sorted = _levels.back().values;
        std::unique_copy(sorted.begin(), sorted.end(), std::back_inserter(_sorted_values), equivalent);
    }

    int size() const {
        return _n;
    }

    bool empty() const {
        return _n == 0;
    }

    typename std::vector<T>::const_reference get(int position) const {
        assert(0 <= position && position < _n);
        return _levels.front().values[position];
    }

    typename std::vector<T>::const_reference operator[](int position) const {
        return get(position);
    }

    int count_less(int left, int right, const T& upper) const {
        assert(0 <= left && left <= right && right <= _n);
        return count_slice(left, right, 0, lower_rank(upper));
    }

    int count_less_equal(int left, int right, const T& upper) const {
        assert(0 <= left && left <= right && right <= _n);
        return count_slice(left, right, 0, upper_rank(upper));
    }

    int count(int left, int right, const T& value) const {
        assert(0 <= left && left <= right && right <= _n);
        return count_slice(left, right, lower_rank(value), upper_rank(value));
    }

    int count(int left, int right, const T& lower, const T& upper) const {
        assert(0 <= left && left <= right && right <= _n);
        if (!(lower < upper)) return 0;
        return count_slice(left, right, lower_rank(lower), lower_rank(upper));
    }

    Sum range_sum(int left, int right) const requires(supports_sum) {
        assert(0 <= left && left <= right && right <= _n);
        return _original_prefix_sum[right] - _original_prefix_sum[left];
    }

    Sum sum_less(int left, int right, const T& upper) const requires(supports_sum) {
        assert(0 <= left && left <= right && right <= _n);
        return sum_slice(left, right, 0, lower_rank(upper));
    }

    Sum sum_less_equal(int left, int right, const T& upper) const requires(supports_sum) {
        assert(0 <= left && left <= right && right <= _n);
        return sum_slice(left, right, 0, upper_rank(upper));
    }

    Sum sum(int left, int right, const T& value) const requires(supports_sum) {
        assert(0 <= left && left <= right && right <= _n);
        return sum_slice(left, right, lower_rank(value), upper_rank(value));
    }

    Sum sum(int left, int right, const T& lower, const T& upper) const
        requires(supports_sum) {
        assert(0 <= left && left <= right && right <= _n);
        if (!(lower < upper)) return Sum{};
        return sum_slice(left, right, lower_rank(lower), lower_rank(upper));
    }

    T kth_smallest(int left, int right, int k) const {
        assert(0 <= left && left <= right && right <= _n);
        assert(0 <= k && k < right - left);
        int low = 0;
        int high = int(_sorted_values.size()) - 1;
        while (low < high) {
            int middle = low + (high - low) / 2;
            if (count_less_equal(left, right, _sorted_values[middle]) > k) {
                high = middle;
            } else {
                low = middle + 1;
            }
        }
        return _sorted_values[low];
    }

    T kth_largest(int left, int right, int k) const {
        assert(0 <= left && left <= right && right <= _n);
        assert(0 <= k && k < right - left);
        return kth_smallest(left, right, right - left - 1 - k);
    }

    std::optional<T> prev_value(int left, int right, const T& upper) const {
        assert(0 <= left && left <= right && right <= _n);
        std::optional<T> result;
        visit(left, right, 0, lower_rank(upper), [&](const Node& node, int, int b) {
            auto iterator = node.begin() + b - 1;
            if (!result || *result < *iterator) result = *iterator;
        });
        return result;
    }

    std::optional<T> next_value(int left, int right, const T& lower) const {
        assert(0 <= left && left <= right && right <= _n);
        std::optional<T> result;
        visit(left, right, lower_rank(lower), _n, [&](const Node& node, int a, int) {
            auto iterator = node.begin() + a;
            if (!result || *iterator < *result) result = *iterator;
        });
        return result;
    }
};

}  // namespace ds
}  // namespace m1une

#endif  // M1UNE_DS_RANGE_QUERY_MERGE_SORT_TREE_HPP
