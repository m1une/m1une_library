#define PROBLEM "https://judge.yosupo.jp/problem/sharp_p_subset_sum"

#include <cassert>
#include <cstdint>
#include <random>
#include <vector>

#include "../../math/combinatorial_sequences.hpp"
#include "../../math/modint.hpp"
#include "../../utilities/fast_io.hpp"

using Mint = m1une::math::modint998244353;

void focused_tests() {
    std::mt19937 random(42);
    for (int t = 0; t < 120; ++t) {
        int limit = t == 0 ? 0 : int(random() % 130);
        std::vector<int> weights(random() % 36);
        std::vector<Mint> dp(limit + 1);
        dp[0] = 1;
        for (int& w : weights) {
            w = random() % 20;
            for (int j = limit; j >= w; --j) dp[j] += dp[j - w];
        }
        assert(m1une::math::subset_sum_counts<Mint>(weights, limit) == dp);
    }
    assert(m1une::math::subset_sum_counts<Mint>({0, 0, 1}, 0)[0] == Mint(4));
}

int main() {
    focused_tests();
    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;
    int n = 0, limit = 0;
    input.read(n, limit);
    std::vector<int> weights(n);
    input.read(weights);
    auto result = m1une::math::subset_sum_counts<Mint>(weights, limit);
    result.erase(result.begin());
    output.println(result);
}
