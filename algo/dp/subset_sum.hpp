#ifndef M1UNE_ALGO_DP_SUBSET_SUM_HPP
#define M1UNE_ALGO_DP_SUBSET_SUM_HPP 1

#include <algorithm>
#include <bit>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <limits>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

#include "../../utilities/detail/bit_shift.hpp"

namespace m1une::algo {

// 0/1 subset sums for all prefixes, in O(n + sum(weights)) time and space.
class SubsetSum {
    std::vector<int> _weights;
    std::vector<int> _first;

   public:
    explicit SubsetSum(std::vector<int> weights) : _weights(std::move(weights)) {
        assert(_weights.size() <= std::numeric_limits<int>::max());
        int total = 0;
        for (int w : _weights) {
            assert(0 <= w && w <= std::numeric_limits<int>::max() - total);
            total += w;
        }
        _first.assign(std::size_t(total) + 1, -1);
        _first[0] = 0;

        // A zero changes no sums. Keep the last positive step and its new sums.
        int step = 0, prefix_sum = 0;
        std::vector<int> previous, current;
        for (int i = 0; i < size(); ++i) {
            const int w = _weights[i];
            if (w == 0) continue;
            prefix_sum += w;
            if (step == 0) {
                _first[w] = i + 1;
                previous.push_back(w);
                step = w;
                continue;
            }

            current.clear();
            // Walk one run of new sums. The predecessor must predate this item.
            auto extend = [&](long long x) {
                while (x >= w && x <= prefix_sum && _first[x] == -1) {
                    const int from = _first[x - w];
                    if (from == -1 || from == i + 1) break;
                    _first[x] = i + 1;
                    current.push_back(int(x));
                    x += step;
                }
            };
            // Each run starts one step past a previous new sum, or at its
            // complement in the current prefix. Candidates may exceed INT_MAX.
            for (int p : previous) {
                extend(static_cast<long long>(p) + step);
                extend(prefix_sum - p);
            }
            previous.swap(current);
            step = w;
        }
    }

    int size() const { return int(_weights.size()); }
    int total_sum() const { return int(_first.size() - 1); }

    // Minimum prefix length that reaches each sum, or -1 if unreachable.
    const std::vector<int>& first_prefixes() const { return _first; }

    int first_prefix(int sum) const {
        return 0 <= sum && sum <= total_sum() ? _first[sum] : -1;
    }

    bool reachable(int sum) const { return first_prefix(sum) != -1; }

    bool reachable_prefix(int length, int sum) const {
        assert(0 <= length && length <= size());
        const int first = first_prefix(sum);
        return first != -1 && first <= length;
    }

    // The earliest prefix forces its last item, so indices strictly decrease.
    std::optional<std::vector<int>> restore(int sum) const {
        if (!reachable(sum)) return std::nullopt;
        std::vector<int> indices;
        while (sum > 0) {
            const int i = _first[sum] - 1;
            indices.push_back(i);
            sum -= _weights[i];
        }
        std::reverse(indices.begin(), indices.end());
        return indices;
    }
};

// Bounded target, still 0/1 items. Store two integers per sum and no input copy.
class BoundedSubsetSum {
    int _n;
    std::vector<int> _first, _previous;

   public:
    template <std::integral T = int>
    BoundedSubsetSum(const std::vector<T>& weights, int limit) {
        assert(limit >= 0 && weights.size() <= std::numeric_limits<int>::max());
        _n = int(weights.size());
        _first.assign(std::size_t(limit) + 1, -1);
        _previous.resize(_first.size());
        _first[0] = 0;
        using Word = unsigned long long;
        constexpr int width = std::numeric_limits<Word>::digits;
        std::vector<Word> bits(limit / width + 1);
        bits[0] = 1;
        // Padding cannot shift back into the domain. Mark it as already seen.
        const int used = int(_first.size() % width);
        if (used) bits.back() |= ~Word(0) << used;
        for (int i = 0; i < _n; ++i) {
            assert(weights[i] >= 0);
            if (!weights[i] || weights[i] > static_cast<std::common_type_t<T, int>>(limit)) continue;
            const int w = int(weights[i]);
            utilities::detail::shift_left_blocks<true>(bits, w, [&](std::size_t block, Word fresh) {
                while (fresh) {
                    const int s = int(block * width + std::countr_zero(fresh));
                    _first[s] = i + 1;
                    _previous[s] = s - w;
                    fresh &= fresh - 1;
                }
            });
        }
    }

    int size() const { return _n; }
    int limit() const { return int(_first.size() - 1); }
    const std::vector<int>& first_prefixes() const { return _first; }
    int first_prefix(int sum) const {
        return 0 <= sum && sum <= limit() ? _first[sum] : -1;
    }
    bool reachable(int sum) const { return first_prefix(sum) != -1; }
    bool reachable_prefix(int length, int sum) const {
        assert(0 <= length && length <= size());
        const int first = first_prefix(sum);
        return first != -1 && first <= length;
    }
    std::optional<std::vector<int>> restore(int sum) const {
        if (!reachable(sum)) return std::nullopt;
        std::vector<int> indices;
        for (; sum > 0; sum = _previous[sum]) indices.push_back(_first[sum] - 1);
        std::reverse(indices.begin(), indices.end());
        return indices;
    }
};

template <std::integral T = int>
BoundedSubsetSum subset_sum_with_restore(const std::vector<T>& weights, int limit) {
    return BoundedSubsetSum(weights, limit);
}

}  // namespace m1une::algo

#endif  // M1UNE_ALGO_DP_SUBSET_SUM_HPP
