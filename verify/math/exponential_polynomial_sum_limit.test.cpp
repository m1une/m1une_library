#define PROBLEM "https://judge.yosupo.jp/problem/sum_of_exponential_times_polynomial_limit"

#include "../../math/exponential_polynomial_sum.hpp"
#include "../../math/modint.hpp"
#include "../../utilities/fast_io.hpp"

#include <cassert>
#include <random>
#include <vector>

using namespace m1une::math;
using Mint = modint998244353;

void check_limit() {
    std::mt19937 rng(847);
    for (Mint r : {Mint(0), Mint(-1), Mint(2), Mint(5).inv()}) {
        assert(exponential_polynomial_sum_limit(r, {}) == Mint(0));
        const Mint inv = (Mint(1) - r).inv();
        const auto sums = exponential_power_sums_limit(r, 85);
        assert(sums[0] == inv && sums[1] == r * inv * inv);
        assert(sums[2] == r * (Mint(1) + r) * inv.pow(3));
        std::vector<Mint> coeff(sums.size());
        Mint expected = 0;
        for (int i = 0; i < int(sums.size()); ++i) {
            assert(sums[i] == exponential_power_sum_limit(r, i));
            coeff[i] = rng();
            expected += sums[i] * coeff[i];
        }
        assert(exponential_polynomial_sum_limit(r, coeff) == expected);
        // The rational limits of P(x) and P(x+1) differ by the first term.
        auto shifted = m1une::fps::FormalPowerSeries<Mint>(coeff).taylor_shift(1);
        assert(expected == coeff[0] + r * exponential_polynomial_sum_limit(r, shifted));
    }
}

int main() {
    check_limit();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    Mint r;
    int d;
    in >> r >> d;
    out << exponential_power_sum_limit(r, d) << '\n';
}
