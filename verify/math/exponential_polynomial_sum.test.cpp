#define PROBLEM "https://judge.yosupo.jp/problem/sum_of_exponential_times_polynomial"

#include "../../math/exponential_polynomial_sum.hpp"
#include "../../math/modint.hpp"
#include "../../utilities/fast_io.hpp"

#include <cassert>
#include <random>
#include <vector>

using namespace m1une::math;
using Mint = modint998244353;

template <class M>
void check_finite() {
    std::mt19937 rng(744);
    for (int t = 0; t < 90; ++t) {
        const int d = rng() % 12;
        const int n = rng() % 45;
        const M r = t % 3 == 2 ? M(rng()) : M(t % 3);
        std::vector<M> coeff(d + 1), expected(d + 1);
        for (auto& x : coeff) x = rng();
        M direct = 0;
        for (int i = 0; i < n; ++i) {
            M value = 0;
            for (int j = d; j >= 0; --j) {
                expected[j] += r.pow(i) * M(i).pow(j);
                value = value * M(i) + coeff[j];
            }
            direct += value * r.pow(i);
        }
        assert(exponential_power_sums(r, d, n) == expected);
        assert(exponential_polynomial_sum(r, coeff, n) == direct);
        for (int j = 0; j <= d; ++j) assert(exponential_power_sum(r, j, n) == expected[j]);
    }
    const long long n = 1000000000000000000LL;
    for (M r : {M(0), M(1), M(7), M(-1)}) {
        const auto sums = exponential_power_sums(r, 90, n);
        for (int d = 0; d <= 90; ++d) assert(sums[d] == exponential_power_sum(r, d, n));
    }
    assert(exponential_polynomial_sum(M(5), {}, 8) == M(0));
}

int main() {
    check_finite<Mint>();
    check_finite<ModInt<101>>();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    Mint r;
    int d;
    long long n;
    in >> r >> d >> n;
    out << exponential_power_sum(r, d, n) << '\n';
}
