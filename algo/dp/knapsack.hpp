#ifndef M1UNE_ALGO_DP_KNAPSACK_HPP
#define M1UNE_ALGO_DP_KNAPSACK_HPP 1

#include <algorithm>
#include <bit>
#include <cassert>
#include <cstddef>
#include <deque>
#include <limits>
#include <type_traits>
#include <utility>
#include <vector>

#include "../../utilities/detail/bit_shift.hpp"

namespace m1une {
namespace algo {

namespace internal {

using SubsetSumWord = unsigned long long;

inline std::vector<SubsetSumWord> subset_sum_reachability_bits(
    const std::vector<int>& weights,
    int limit
) {
    assert(0 <= limit);
    using Word = SubsetSumWord;
    constexpr int word_bits = std::numeric_limits<Word>::digits;

    const std::size_t bit_count = std::size_t(limit) + 1;
    std::vector<Word> bits((bit_count + word_bits - 1) / word_bits, Word(0));
    bits[0] = Word(1);

    auto trim = [&]() {
        const int extra = int(bit_count % word_bits);
        if (extra != 0) {
            bits.back() &= (Word(1) << extra) - Word(1);
        }
    };

    for (int weight : weights) {
        assert(0 <= weight);
        if (weight == 0 || limit < weight) continue;

        utilities::detail::shift_left_blocks<true>(bits, weight);
        trim();
    }
    return bits;
}

}  // namespace internal

inline std::vector<char> subset_sum_reachable(const std::vector<int>& weights, int limit) {
    using Word = internal::SubsetSumWord;
    constexpr int word_bits = std::numeric_limits<Word>::digits;
    const std::vector<Word> bits =
        internal::subset_sum_reachability_bits(weights, limit);

    std::vector<char> reachable(std::size_t(limit) + 1, 0);
    for (std::size_t sum = 0; sum < reachable.size(); ++sum) {
        reachable[sum] = char((bits[sum / word_bits] >> (sum % word_bits)) & Word(1));
    }
    return reachable;
}

// Returns the maximum subset sum not exceeding limit.
inline int subset_sum_max_value(const std::vector<int>& weights, int limit) {
    using Word = internal::SubsetSumWord;
    constexpr int word_bits = std::numeric_limits<Word>::digits;
    const std::vector<Word> bits =
        internal::subset_sum_reachability_bits(weights, limit);

    for (std::size_t i = bits.size(); i-- > 0;) {
        if (bits[i] != Word(0)) {
            return int(i * word_bits + std::bit_width(bits[i]) - 1);
        }
    }
    return 0;
}

template <typename Value = long long>
std::vector<Value> zero_one_knapsack_max_value(
    const std::vector<int>& weights,
    const std::vector<Value>& values,
    int capacity,
    [[maybe_unused]] Value neg_inf = std::numeric_limits<Value>::lowest() / Value(4)
) {
    assert(weights.size() == values.size());
    assert(0 <= capacity);

    // Every capacity admits the empty subset. No sentinel is needed.
    std::vector<Value> dp(std::size_t(capacity) + 1, Value{});
    for (std::size_t item = 0; item < weights.size(); ++item) {
        const int weight = weights[item];
        assert(0 <= weight);
        if (!(Value{} < values[item])) continue;
        for (int current = capacity; weight <= current; --current) {
            dp[current] = std::max(dp[current], Value(dp[current - weight] + values[item]));
        }
    }
    return dp;
}

template <typename Value = long long>
std::vector<Value> bounded_knapsack_max_value(
    const std::vector<int>& weights,
    const std::vector<Value>& values,
    const std::vector<int>& counts,
    int capacity,
    [[maybe_unused]] Value neg_inf = std::numeric_limits<Value>::lowest() / Value(4)
) {
    assert(weights.size() == values.size());
    assert(weights.size() == counts.size());
    assert(0 <= capacity);

    std::vector<Value> dp(std::size_t(capacity) + 1, Value{});
    std::deque<std::pair<int, Value>> candidates;
    for (std::size_t item = 0; item < weights.size(); ++item) {
        const int weight = weights[item], count = counts[item];
        const Value value = values[item];
        assert(0 <= weight && 0 <= count);
        if (count == 0 || capacity < weight || !(Value{} < value)) continue;

        if (weight == 0) {
            const Value gain = value * Value(count);
            for (Value& current : dp) current += gain;
            continue;
        }

        for (int residue = 0; residue < weight; ++residue) {
            candidates.clear();
            for (int current = residue, k = 0;; current += weight, ++k) {
                // Keep old dp entries in decreasing order of dp[j] - j * value.
                // Evaluate only feasible gains, so even k * value need not fit.
                auto score = [&](const auto& entry) -> Value {
                    return entry.second + Value(k - entry.first) * value;
                };
                if (!candidates.empty() && candidates.front().first < k - count) {
                    candidates.pop_front();
                }
                while (!candidates.empty() && score(candidates.back()) <= dp[current]) {
                    candidates.pop_back();
                }
                candidates.emplace_back(k, dp[current]);
                dp[current] = score(candidates.front());
                if (capacity - current < weight) break;
            }
        }
    }
    return dp;
}

template <typename Weight = long long>
std::vector<Weight> zero_one_knapsack_min_weight_for_value(
    const std::vector<Weight>& weights,
    const std::vector<int>& values,
    int value_limit,
    Weight inf = std::numeric_limits<Weight>::max() / Weight(4)
) {
    assert(weights.size() == values.size());
    assert(0 <= value_limit);

    std::vector<Weight> dp(std::size_t(value_limit) + 1, inf);
    // A valid cost can equal or exceed the caller's unreachable marker.
    std::vector<char> reachable(dp.size());
    reachable[0] = 1;
    dp[0] = Weight{};
    for (std::size_t item = 0; item < weights.size(); ++item) {
        assert(Weight{} <= weights[item]);
        assert(0 <= values[item]);
        for (int value = value_limit; values[item] <= value; --value) {
            const int from = value - values[item];
            if (!reachable[from]) continue;
            if constexpr (std::is_integral_v<Weight>) {
                if (std::numeric_limits<Weight>::max() - dp[from] < weights[item]) continue;
            }
            const Weight cost = dp[from] + weights[item];
            if (!reachable[value] || cost < dp[value]) {
                dp[value] = cost;
                reachable[value] = 1;
            }
        }
    }
    return dp;
}

}  // namespace algo
}  // namespace m1une

#endif  // M1UNE_ALGO_DP_KNAPSACK_HPP
