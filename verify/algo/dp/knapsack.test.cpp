#define PROBLEM "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_5_A"

#include <algorithm>
#include <cassert>
#include <climits>
#include <random>
#include "../../../utilities/fast_io.hpp"
#include <limits>
#include <vector>

#include "../../../algo/dp/knapsack.hpp"

std::vector<char> naive_subset_sum(const std::vector<int>& weights, int limit) {
    std::vector<char> reachable(limit + 1, 0);
    reachable[0] = 1;
    for (int weight : weights) {
        for (int sum = limit; weight <= sum; --sum) {
            if (reachable[sum - weight]) reachable[sum] = 1;
        }
    }
    return reachable;
}

int naive_subset_sum_max_value(const std::vector<int>& weights, int limit) {
    const std::vector<char> reachable = naive_subset_sum(weights, limit);
    for (int sum = limit; 0 <= sum; --sum) {
        if (reachable[sum]) return sum;
    }
    return 0;
}

std::vector<long long> naive_zero_one_max_value(
    const std::vector<int>& weights,
    const std::vector<long long>& values,
    int capacity
) {
    std::vector<long long> result(capacity + 1, 0);
    const int n = int(weights.size());
    for (int mask = 0; mask < (1 << n); ++mask) {
        int weight = 0;
        long long value = 0;
        for (int i = 0; i < n; ++i) {
            if ((mask >> i) & 1) {
                weight += weights[i];
                value += values[i];
            }
        }
        if (weight <= capacity) {
            for (int current = weight; current <= capacity; ++current) {
                result[current] = std::max(result[current], value);
            }
        }
    }
    return result;
}

std::vector<long long> naive_bounded_max_value(
    const std::vector<int>& weights,
    const std::vector<long long>& values,
    const std::vector<int>& counts,
    int capacity
) {
    std::vector<long long> result(capacity + 1, 0);
    const int n = int(weights.size());

    auto dfs = [&](auto& self, int item, int weight, long long value) -> void {
        if (item == n) {
            if (weight <= capacity) {
                for (int current = weight; current <= capacity; ++current) {
                    result[current] = std::max(result[current], value);
                }
            }
            return;
        }
        for (int take = 0; take <= counts[item]; ++take) {
            self(self, item + 1, weight + weights[item] * take, value + values[item] * take);
        }
    };
    dfs(dfs, 0, 0, 0);
    return result;
}

std::vector<long long> naive_min_weight_for_value(
    const std::vector<long long>& weights,
    const std::vector<int>& values,
    int value_limit
) {
    const long long inf = std::numeric_limits<long long>::max() / 4;
    std::vector<long long> result(value_limit + 1, inf);
    const int n = int(weights.size());
    for (int mask = 0; mask < (1 << n); ++mask) {
        long long weight = 0;
        int value = 0;
        for (int i = 0; i < n; ++i) {
            if ((mask >> i) & 1) {
                weight += weights[i];
                value += values[i];
            }
        }
        if (value <= value_limit) {
            result[value] = std::min(result[value], weight);
        }
    }
    return result;
}

void test_subset_sum() {
    const std::vector<int> limits = {0, 1, 30, 63, 64, 65, 127, 128, 129};
    for (int limit : limits) {
        for (int n = 0; n <= 8; ++n) {
            std::vector<int> weights(n);
            for (int seed = 0; seed < 60; ++seed) {
                for (int i = 0; i < n; ++i) {
                    weights[i] = (seed * 13 + i * 67) % 140;
                }
                const std::vector<char> expected = naive_subset_sum(weights, limit);
                assert(m1une::algo::subset_sum_reachable(weights, limit) == expected);
                assert(
                    m1une::algo::subset_sum_max_value(weights, limit) ==
                    naive_subset_sum_max_value(weights, limit)
                );
            }
        }
    }
}

void test_zero_one_knapsack() {
    std::vector<int> weights = {2, 3, 4, 5};
    std::vector<long long> values = {4, 5, 7, 8};
    assert(
        m1une::algo::zero_one_knapsack_max_value(weights, values, 10)
        == naive_zero_one_max_value(weights, values, 10)
    );
}

void test_bounded_knapsack() {
    std::vector<int> weights = {0, 2, 3};
    std::vector<long long> values = {5, 3, 4};
    std::vector<int> counts = {2, 3, 2};
    assert(
        m1une::algo::bounded_knapsack_max_value(weights, values, counts, 10)
        == naive_bounded_max_value(weights, values, counts, 10)
    );
}

void test_min_weight_for_value() {
    std::vector<long long> weights = {3, 2, 5, 7};
    std::vector<int> values = {4, 3, 6, 8};
    assert(
        m1une::algo::zero_one_knapsack_min_weight_for_value(weights, values, 20)
        == naive_min_weight_for_value(weights, values, 20)
    );
}

void test_extremes() {
    using namespace m1une::algo;
    assert(zero_one_knapsack_max_value<unsigned>({1}, {7}, 1)[1] == 7);
    assert(bounded_knapsack_max_value<unsigned>({1}, {7}, {1}, 1)[1] == 7);
    assert(bounded_knapsack_max_value<int>({INT_MAX}, {5}, {1}, 1)[1] == 0);
    assert(bounded_knapsack_max_value<int>({1, 1}, {0, 1500000000}, {2, 1}, 2)[2] == 1500000000);
    assert(bounded_knapsack_max_value<long long>({1}, {LLONG_MAX}, {1}, 3)[3] == LLONG_MAX);
    assert(bounded_knapsack_max_value<unsigned long long>({1}, {ULLONG_MAX}, {1}, 3)[3] == ULLONG_MAX);
    assert(zero_one_knapsack_min_weight_for_value<int>({600000000}, {1}, 1)[1] == 600000000);
    const auto costs = zero_one_knapsack_min_weight_for_value<int>(
        {5, 3, INT_MAX}, {1, 2, 4}, 6, 5
    );
    assert(costs[3] == 8 && costs[4] == INT_MAX && costs[5] == 5);
    const auto large = zero_one_knapsack_min_weight_for_value<unsigned>(
        {UINT_MAX, 1, 7}, {1, 1, 2}, 2
    );
    assert(large[2] == 7);
}

void test_randomized() {
    using namespace m1une::algo;
    std::mt19937 rng(314159);
    for (int trial = 0; trial < 300; ++trial) {
        const int n = rng() % 8, limit = rng() % 18;
        std::vector<int> weights(n), counts(n), scores(n);
        std::vector<long long> values(n);
        for (int i = 0; i < n; ++i) {
            weights[i] = rng() % 9;
            counts[i] = rng() % 4;
            scores[i] = rng() % 9;
            values[i] = int(rng() % 20) - 6;
        }
        assert(zero_one_knapsack_max_value(weights, values, limit) ==
               naive_zero_one_max_value(weights, values, limit));
        assert(bounded_knapsack_max_value(weights, values, counts, limit) ==
               naive_bounded_max_value(weights, values, counts, limit));
        const std::vector<long long> costs(weights.begin(), weights.end());
        assert(zero_one_knapsack_min_weight_for_value(costs, scores, limit) ==
               naive_min_weight_for_value(costs, scores, limit));
        const auto sums = subset_sum_reachable_dp(weights, limit);
        const auto single = zero_one_knapsack_max_value_dp(weights, values, limit);
        const auto bounded = bounded_knapsack_max_value_dp(weights, values, counts, limit);
        const auto minimum = zero_one_knapsack_min_weight_for_value_dp(costs, scores, limit);
        assert(int(sums.size()) == n + 1 && sums.size() == single.size());
        assert(sums.size() == bounded.size() && sums.size() == minimum.size());
        for (int i = 0; i <= n; i++) {
            std::vector<int> w(weights.begin(), weights.begin() + i);
            std::vector<int> c(counts.begin(), counts.begin() + i);
            std::vector<int> s(scores.begin(), scores.begin() + i);
            std::vector<long long> v(values.begin(), values.begin() + i);
            std::vector<long long> cost(costs.begin(), costs.begin() + i);
            assert(sums[i] == naive_subset_sum(w, limit));
            assert(single[i] == naive_zero_one_max_value(w, v, limit));
            assert(bounded[i] == naive_bounded_max_value(w, v, c, limit));
            assert(minimum[i] == naive_min_weight_for_value(cost, s, limit));
        }
        const std::vector<unsigned> positive(scores.begin(), scores.end());
        values.assign(scores.begin(), scores.end());
        const auto result = bounded_knapsack_max_value(weights, positive, counts, limit);
        const auto expected = naive_bounded_max_value(weights, values, counts, limit);
        assert(std::equal(result.begin(), result.end(), expected.begin()));
    }
}

int main() {
    test_extremes();
    test_randomized();
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    test_subset_sum();
    test_zero_one_knapsack();
    test_bounded_knapsack();
    test_min_weight_for_value();

    int n;
    fast_input >> n;
    std::vector<int> weights(n);
    for (int& weight : weights) fast_input >> weight;

    int query_count;
    fast_input >> query_count;
    while (query_count--) {
        int target;
        fast_input >> target;
        const bool reachable =
            m1une::algo::subset_sum_max_value(weights, target) == target;
        fast_output << (reachable ? "yes" : "no") << '\n';
    }
}
