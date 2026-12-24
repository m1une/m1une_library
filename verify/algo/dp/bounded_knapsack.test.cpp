#define PROBLEM "https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=DPL_1_G"

#include "../../../algo/dp/knapsack.hpp"
#include "../../../utilities/fast_io.hpp"

#include <cassert>
#include <limits>
#include <random>
#include <vector>

namespace {
long long check(const std::vector<int>& w, const std::vector<long long>& v,
                const std::vector<int>& limit, int cap) {
    auto result = m1une::algo::bounded_knapsack_with_restore(w, v, limit, cap);
    int weight = 0;
    long long value = 0;
    assert(result.counts.size() == w.size());
    for (int i = 0; i < int(w.size()); ++i) {
        int k = result.counts[i];
        assert(0 <= k && k <= limit[i]);
        weight += w[i] * k;
        value += v[i] * k;
    }
    assert(result.value == value && result.weight == weight && weight <= cap);
    return value;
}

void test() {
    std::mt19937 rng(791);
    for (int trial = 0; trial < 550; ++trial) {
        int n = rng() % 8, cap = rng() % 16;
        std::vector<int> w(n), limit(n);
        std::vector<long long> v(n);
        for (int i = 0; i < n; ++i) {
            w[i] = rng() % 6;
            v[i] = int(rng() % 12) - 4;
            limit[i] = rng() % 5;
        }
        auto brute = [&](auto& self, int i, int rem) -> long long {
            if (i == n) return 0;
            long long best = 0;
            for (int k = 0; k <= limit[i] && k * w[i] <= rem; ++k) {
                best = std::max(best, k * v[i] + self(self, i + 1, rem - k * w[i]));
            }
            return best;
        };
        assert(check(w, v, limit, cap) == brute(brute, 0, cap));
    }
    int big = std::numeric_limits<int>::max();
    assert(check({0, 1}, {2, 3}, {big, big}, 0) == 2LL * big);
    assert(check({1, 2}, {3, 4}, {big, big}, 100) == 300);
}
}  // namespace

int main() {
    test();
    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;
    int n, capacity;
    input >> n >> capacity;
    std::vector<int> weights(n), counts(n);
    std::vector<long long> values(n);
    for (int i = 0; i < n; ++i) input >> values[i] >> weights[i] >> counts[i];
    const auto best = m1une::algo::bounded_knapsack_max_value(weights, values, counts, capacity);
    assert(check(weights, values, counts, capacity) == best[capacity]);
    output << best[capacity] << '\n';
}
