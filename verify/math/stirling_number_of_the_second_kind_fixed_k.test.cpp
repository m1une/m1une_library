#define PROBLEM "https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind_fixed_k"

#include "../../math/combinatorial_sequences.hpp"
#include "../../math/modint.hpp"
#include "../../utilities/fast_io.hpp"

#include <cassert>
#include <vector>

using Mint = m1une::math::modint998244353;
using m1une::math::stirling_numbers_second_kind_fixed_k;

void check_column() {
    for (int n : {0, 1, 9, 80}) {
        std::vector<std::vector<Mint>> dp(n + 1, std::vector<Mint>(n + 2));
        dp[0][0] = 1;
        for (int i = 1; i <= n; ++i) {
            for (int k = 1; k <= i; ++k) {
                dp[i][k] = dp[i - 1][k - 1] + Mint(k) * dp[i - 1][k];
            }
        }
        for (int k = 0; k <= n + 1; ++k) {
            auto col = stirling_numbers_second_kind_fixed_k<Mint>(n, k);
            assert(int(col.size()) == n + 1);
            for (int i = 0; i <= n; ++i) assert(col[i] == dp[i][k]);
        }
    }
}

int main() {
    check_column();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n, k;
    in >> n >> k;
    const auto col = stirling_numbers_second_kind_fixed_k<Mint>(n, k);
    for (int i = k; i <= n; ++i) {
        if (i != k) out << ' ';
        out << col[i];
    }
    out << '\n';
}
