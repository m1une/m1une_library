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

namespace internal {

// The ordinary APIs keep one row. The table APIs save each item prefix,
// including repeated rows for items that cannot improve the answer.
template <bool KeepRows, class T, class Update>
auto knapsack_rows(std::size_t count, std::vector<T> dp, Update update) {
    if constexpr (KeepRows) {
        std::vector<std::vector<T>> rows;
        rows.reserve(count + 1);
        for (std::size_t item = 0; item < count; ++item) {
            rows.push_back(dp);
            update(item, dp);
        }
        rows.push_back(std::move(dp));
        return rows;
    } else {
        for (std::size_t item = 0; item < count; ++item) update(item, dp);
        return dp;
    }
}

template <bool KeepRows, typename Value>
auto zero_one_knapsack_max_value_impl(
    const std::vector<int>& weights,
    const std::vector<Value>& values,
    int capacity
) {
    assert(weights.size() == values.size());
    assert(0 <= capacity);

    // Every capacity admits the empty subset. No sentinel is needed.
    std::vector<Value> initial(std::size_t(capacity) + 1, Value{});
    auto update = [&](std::size_t item, std::vector<Value>& dp) {
        const int weight = weights[item];
        assert(0 <= weight);
        if (!(Value{} < values[item])) return;
        for (int current = capacity; weight <= current; --current) {
            dp[current] = std::max(dp[current], Value(dp[current - weight] + values[item]));
        }
    };
    return knapsack_rows<KeepRows>(weights.size(), std::move(initial), update);
}

template <bool KeepRows, typename Value>
auto bounded_knapsack_max_value_impl(
    const std::vector<int>& weights,
    const std::vector<Value>& values,
    const std::vector<int>& counts,
    int capacity
) {
    assert(weights.size() == values.size());
    assert(weights.size() == counts.size());
    assert(0 <= capacity);

    std::vector<Value> initial(std::size_t(capacity) + 1, Value{});
    std::deque<std::pair<int, Value>> candidates;
    auto update = [&](std::size_t item, std::vector<Value>& dp) {
        const int weight = weights[item], count = counts[item];
        const Value value = values[item];
        assert(0 <= weight && 0 <= count);
        if (count == 0 || capacity < weight || !(Value{} < value)) return;

        if (weight == 0) {
            const Value gain = value * Value(count);
            for (Value& current : dp) current += gain;
            return;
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
    };
    return knapsack_rows<KeepRows>(weights.size(), std::move(initial), update);
}

template <bool KeepRows, typename Weight>
auto zero_one_knapsack_min_weight_for_value_impl(
    const std::vector<Weight>& weights,
    const std::vector<int>& values,
    int value_limit,
    Weight inf
) {
    assert(weights.size() == values.size());
    assert(0 <= value_limit);

    std::vector<Weight> initial(std::size_t(value_limit) + 1, inf);
    // A valid cost can equal or exceed the caller's unreachable marker.
    std::vector<char> reachable(initial.size());
    reachable[0] = 1;
    initial[0] = Weight{};
    auto update = [&](std::size_t item, std::vector<Weight>& dp) {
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
    };
    return knapsack_rows<KeepRows>(weights.size(), std::move(initial), update);
}

}  // namespace internal

// Row i uses only weights[0, i). Column s denotes the exact sum.
inline std::vector<std::vector<char>> subset_sum_reachable_dp(
    const std::vector<int>& weights,
    int limit
) {
    assert(0 <= limit);
    std::vector<char> initial(std::size_t(limit) + 1);
    initial[0] = 1;
    return internal::knapsack_rows<true>(weights.size(), std::move(initial),
        [&](std::size_t item, std::vector<char>& dp) {
            const int weight = weights[item];
            assert(0 <= weight);
            for (int s = limit; s >= weight; --s) dp[s] |= dp[s - weight];
        });
}

template <typename Value = long long>
std::vector<Value> zero_one_knapsack_max_value(
    const std::vector<int>& weights,
    const std::vector<Value>& values,
    int capacity,
    [[maybe_unused]] Value neg_inf = std::numeric_limits<Value>::lowest() / Value(4)
) {
    return internal::zero_one_knapsack_max_value_impl<false>(weights, values, capacity);
}

template <typename Value = long long>
std::vector<std::vector<Value>> zero_one_knapsack_max_value_dp(
    const std::vector<int>& weights,
    const std::vector<Value>& values,
    int capacity
) {
    return internal::zero_one_knapsack_max_value_impl<true>(weights, values, capacity);
}

template <typename Value = long long>
std::vector<Value> bounded_knapsack_max_value(
    const std::vector<int>& weights,
    const std::vector<Value>& values,
    const std::vector<int>& counts,
    int capacity,
    [[maybe_unused]] Value neg_inf = std::numeric_limits<Value>::lowest() / Value(4)
) {
    return internal::bounded_knapsack_max_value_impl<false>(weights, values, counts, capacity);
}

template <typename Value = long long>
std::vector<std::vector<Value>> bounded_knapsack_max_value_dp(
    const std::vector<int>& weights,
    const std::vector<Value>& values,
    const std::vector<int>& counts,
    int capacity
) {
    return internal::bounded_knapsack_max_value_impl<true>(weights, values, counts, capacity);
}

template <typename Weight = long long>
std::vector<Weight> zero_one_knapsack_min_weight_for_value(
    const std::vector<Weight>& weights,
    const std::vector<int>& values,
    int value_limit,
    Weight inf = std::numeric_limits<Weight>::max() / Weight(4)
) {
    return internal::zero_one_knapsack_min_weight_for_value_impl<false>(weights, values, value_limit, inf);
}

template <typename Weight = long long>
std::vector<std::vector<Weight>> zero_one_knapsack_min_weight_for_value_dp(
    const std::vector<Weight>& weights,
    const std::vector<int>& values,
    int value_limit,
    Weight inf = std::numeric_limits<Weight>::max() / Weight(4)
) {
    return internal::zero_one_knapsack_min_weight_for_value_impl<true>(weights, values, value_limit, inf);
}

}  // namespace algo
}  // namespace m1une

#endif  // M1UNE_ALGO_DP_KNAPSACK_HPP
