#define PROBLEM "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=DPL_1_B"

#include "../../../algo/dp/knapsack.hpp"
#include "../../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <random>
#include <vector>

using namespace m1une::algo;

template <class Weight, class Value>
void validate(const KnapsackResult<Value, Weight>& result, const std::vector<Weight>& weights,
              const std::vector<Value>& values) {
    int last = -1;
    Weight weight{};
    Value value{};
    for (int i : result.indices) {
        assert(last < i && i < int(weights.size()));
        weight += weights[i];
        value += values[i];
        last = i;
    }
    assert(weight == result.weight && value == result.value);
}

void check_restore() {
    std::mt19937 rng(195);
    for (int t = 0; t < 160; ++t) {
        const int n = rng() % 10, cap = rng() % 16;
        std::vector<int> w(n), v(n);
        std::vector<long long> signed_values(n), wide_weights(n);
        int total = 0;
        for (int i = 0; i < n; ++i) {
            wide_weights[i] = w[i] = rng() % 9;
            signed_values[i] = int(rng() % 12) - 3;
            v[i] = std::max(0, int(signed_values[i]));
            total += v[i];
        }
        std::vector<int> cost(total + 2, INT_MAX);
        long long best = 0;
        for (int mask = 0; mask < (1 << n); ++mask) {
            int weight = 0, value = 0;
            long long score = 0;
            for (int i = 0; i < n; ++i) if (mask >> i & 1) {
                weight += w[i];
                value += v[i];
                score += signed_values[i];
            }
            if (weight <= cap) best = std::max(best, score);
            cost[value] = std::min(cost[value], weight);
        }
        auto by_weight = zero_one_knapsack_with_restore(w, signed_values, cap);
        auto by_value = zero_one_knapsack_by_value_with_restore(wide_weights, v, cap);
        validate(by_weight, w, signed_values);
        validate(by_value, wide_weights, v);
        assert(by_weight.value == best && by_weight.weight <= cap);
        assert(by_value.value == best && by_value.weight == cost[best]);
        for (int target = 0; target <= total + 1; ++target) {
            auto exact = zero_one_knapsack_min_weight_for_value_with_restore(wide_weights, v, target);
            assert(bool(exact) == (cost[target] != INT_MAX));
            if (!exact) continue;
            validate(*exact, wide_weights, v);
            assert(exact->value == target && exact->weight == cost[target]);
        }
    }

    auto free = zero_one_knapsack_with_restore<unsigned>({0, 0, 2}, {3, 4, 8}, 0);
    assert(free.value == 7 && free.indices == std::vector<int>({0, 1}));
    const std::vector<unsigned long long> weights = {ULLONG_MAX, 1, 0};
    const std::vector<int> values = {4, 2, 1};
    auto result = zero_one_knapsack_by_value_with_restore(weights, values, ULLONG_MAX);
    assert(result.value == 5 && result.weight == ULLONG_MAX);
    assert(!zero_one_knapsack_min_weight_for_value_with_restore(weights, values, 7));
}

int main() {
    check_restore();
    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;
    int n, capacity;
    input >> n >> capacity;
    std::vector<int> weights(n);
    std::vector<long long> values(n);
    for (int i = 0; i < n; ++i) input >> values[i] >> weights[i];
    const auto best = zero_one_knapsack_with_restore(weights, values, capacity);
    validate(best, weights, values);
    assert(best.weight <= capacity);
    assert(best.value == zero_one_knapsack_max_value(weights, values, capacity)[capacity]);
    output << best.value << '\n';
}
