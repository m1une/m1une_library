#ifndef M1UNE_ALGO_DP_KNAPSACK_HPP
#define M1UNE_ALGO_DP_KNAPSACK_HPP 1

#include <algorithm>
#include <bit>
#include <cassert>
#include <cstddef>
#include <deque>
#include <limits>
#include <optional>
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

template <class Value>
void knapsack_add_item(std::vector<Value>& dp, int weight, Value value) {
    assert(0 <= weight);
    if (!(Value{} < value)) return;
    for (int c = int(dp.size() - 1); weight <= c; --c) {
        dp[c] = std::max(dp[c], Value(dp[c - weight] + value));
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
        knapsack_add_item<Value>(dp, weights[item], values[item]);
    };
    return knapsack_rows<KeepRows>(weights.size(), std::move(initial), update);
}

template <class Value>
void bounded_knapsack_add_item(
    std::vector<Value>& dp, int weight, Value value, int count,
    std::deque<std::pair<int, Value>>& candidates
) {
    const int capacity = int(dp.size() - 1);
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
        bounded_knapsack_add_item<Value>(
            dp, weights[item], values[item], counts[item], candidates);
    };
    return knapsack_rows<KeepRows>(weights.size(), std::move(initial), update);
}

template <class Weight>
bool knapsack_weight_fits(Weight a, Weight b) {
    if constexpr (std::numeric_limits<Weight>::is_integer) {
        return b <= std::numeric_limits<Weight>::max() - a;
    }
    return true;
}

template <class Weight>
void knapsack_add_cost(std::vector<Weight>& dp, std::vector<char>& reachable, Weight weight, int value) {
    assert(Weight{} <= weight && 0 <= value);
    for (int v = int(dp.size() - 1); value <= v; --v) {
        const int from = v - value;
        if (!reachable[from] || !knapsack_weight_fits<Weight>(dp[from], weight)) continue;
        const Weight cost = dp[from] + weight;
        if (!reachable[v] || cost < dp[v]) {
            dp[v] = cost;
            reachable[v] = 1;
        }
    }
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
        knapsack_add_cost<Weight>(dp, reachable, weights[item], values[item]);
    };
    return knapsack_rows<KeepRows>(weights.size(), std::move(initial), update);
}

template <class Weight>
struct KnapsackCosts {
    std::vector<Weight> cost;
    std::vector<char> reachable;

    KnapsackCosts(const std::vector<Weight>& weights, const std::vector<int>& values,
                  int l, int r, int target)
        : cost(std::size_t(target) + 1), reachable(cost.size()) {
        reachable[0] = 1;
        for (int i = l; i < r; ++i) knapsack_add_cost<Weight>(cost, reachable, weights[i], values[i]);
    }
};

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

template <class Value, class Weight = int>
struct KnapsackResult {
    Value value{};
    Weight weight{};
    std::vector<int> indices;
};

template <class Value>
struct BoundedKnapsackResult {
    Value value{};
    int weight = 0;
    std::vector<int> counts;
};

template <class Value>
BoundedKnapsackResult<Value> bounded_knapsack_with_restore(
    const std::vector<int>& weights, const std::vector<Value>& values,
    const std::vector<int>& counts, int capacity
) {
    assert(weights.size() == values.size() && weights.size() == counts.size());
    assert(weights.size() <= std::numeric_limits<int>::max() && capacity >= 0);
    BoundedKnapsackResult<Value> result;
    result.counts.resize(weights.size());
    std::deque<std::pair<int, Value>> candidates;
    auto split = [&](int l, int mid, int r, int cap) {
        std::vector<Value> left(std::size_t(cap) + 1), right(left.size());
        for (int i = l; i < r; ++i) {
            internal::bounded_knapsack_add_item<Value>(
                i < mid ? left : right, weights[i], values[i], counts[i], candidates);
        }
        int best = 0;
        for (int c = cap; c > 0; --c) {
            if (left[best] + right[cap - best] < left[c] + right[cap - c]) best = c;
        }
        return best;
    };
    auto restore = [&](auto& self, int l, int r, int cap) -> void {
        if (!cap || r - l <= 1) {
            for (int i = l; i < r; ++i) {
                assert(weights[i] >= 0 && counts[i] >= 0);
                if (!(Value{} < values[i])) continue;
                int k = weights[i] ? std::min(counts[i], cap / weights[i]) : counts[i];
                result.counts[i] = k;
                result.weight += k * weights[i];
                result.value += Value(k) * values[i];
            }
            return;
        }
        int mid = l + (r - l) / 2;
        int c = split(l, mid, r, cap);
        self(self, l, mid, c);
        self(self, mid, r, cap - c);
    };
    restore(restore, 0, int(weights.size()), capacity);
    return result;
}

// Split the capacity between two disjoint item ranges. The rows are local
// to split(), so they are released before either child is visited.
template <class Value>
KnapsackResult<Value> zero_one_knapsack_with_restore(
    const std::vector<int>& weights, const std::vector<Value>& values, int capacity
) {
    assert(weights.size() == values.size() && weights.size() <= std::numeric_limits<int>::max());
    assert(capacity >= 0);
    KnapsackResult<Value> result;
    auto split = [&](int l, int mid, int r, int cap) {
        std::vector<Value> left(std::size_t(cap) + 1), right(left.size());
        for (int i = l; i < mid; ++i) internal::knapsack_add_item<Value>(left, weights[i], values[i]);
        for (int i = mid; i < r; ++i) internal::knapsack_add_item<Value>(right, weights[i], values[i]);
        int best = 0;
        for (int c = cap; c > 0; --c) {
            if (left[best] + right[cap - best] < left[c] + right[cap - c]) best = c;
        }
        return best;
    };
    auto restore = [&](auto& self, int l, int r, int cap) -> void {
        if (!cap || r - l <= 1) {
            // A zero capacity can still select every profitable free item.
            for (int i = l; i < r; ++i) {
                assert(weights[i] >= 0);
                if (weights[i] <= cap && Value{} < values[i]) {
                    result.indices.push_back(i);
                    result.weight += weights[i];
                    result.value += values[i];
                }
            }
            return;
        }
        const int mid = l + (r - l) / 2;
        const int c = split(l, mid, r, cap);
        self(self, l, mid, c);
        self(self, mid, r, cap - c);
    };
    restore(restore, 0, int(weights.size()), capacity);
    return result;
}

// Minimum weight for an exact target. Keep reachability separate so a
// representable optimum equal to numeric_limits<Weight>::max() is valid.
template <class Weight>
std::optional<KnapsackResult<int, Weight>> zero_one_knapsack_min_weight_for_value_with_restore(
    const std::vector<Weight>& weights, const std::vector<int>& values, int target
) {
    assert(weights.size() == values.size() && weights.size() <= std::numeric_limits<int>::max());
    assert(target >= 0);
    for (int i = 0; i < int(weights.size()); ++i) assert(Weight{} <= weights[i] && values[i] >= 0);
    KnapsackResult<int, Weight> result;
    result.value = target;
    auto split = [&](int l, int mid, int r, int goal) {
        internal::KnapsackCosts<Weight> left(weights, values, l, mid, goal);
        internal::KnapsackCosts<Weight> right(weights, values, mid, r, goal);
        int best = -1;
        Weight minimum{};
        for (int v = goal; v >= 0; --v) {
            if (!left.reachable[v] || !right.reachable[goal - v]) continue;
            const Weight a = left.cost[v], b = right.cost[goal - v];
            if (!internal::knapsack_weight_fits(a, b)) continue;
            if (best == -1 || a + b < minimum) {
                best = v;
                minimum = a + b;
            }
        }
        return best;
    };
    auto restore = [&](auto& self, int l, int r, int goal) -> bool {
        if (!goal) return true;
        if (r - l <= 1) {
            if (l == r || values[l] != goal) return false;
            result.indices.push_back(l);
            result.weight += weights[l];
            return true;
        }
        const int mid = l + (r - l) / 2;
        const int v = split(l, mid, r, goal);
        return v >= 0 && self(self, l, mid, v) && self(self, mid, r, goal - v);
    };
    if (!restore(restore, 0, int(weights.size()), target)) return std::nullopt;
    return result;
}

// Maximize value with a large capacity and a small total value.
template <class Weight>
KnapsackResult<int, Weight> zero_one_knapsack_by_value_with_restore(
    const std::vector<Weight>& weights, const std::vector<int>& values,
    std::type_identity_t<Weight> capacity
) {
    assert(weights.size() == values.size() && weights.size() <= std::numeric_limits<int>::max());
    assert(Weight{} <= capacity);
    int target = 0;
    for (int v : values) {
        assert(0 <= v && v <= std::numeric_limits<int>::max() - target);
        target += v;
    }
    {
        internal::KnapsackCosts<Weight> row(weights, values, 0, int(weights.size()), target);
        while (!row.reachable[target] || capacity < row.cost[target]) --target;
    }
    auto result = zero_one_knapsack_min_weight_for_value_with_restore(weights, values, target);
    assert(result);
    return std::move(*result);
}

}  // namespace algo
}  // namespace m1une

#endif  // M1UNE_ALGO_DP_KNAPSACK_HPP
