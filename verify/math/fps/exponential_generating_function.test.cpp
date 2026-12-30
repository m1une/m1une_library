#define PROBLEM "https://judge.yosupo.jp/problem/stirling_number_of_the_second_kind"

#include "../../../math/fps/exponential_generating_function.hpp"
#include "../../../utilities/fast_io.hpp"

#include <cassert>
#include <random>
#include <utility>
#include <vector>

using Mint = m1une::math::modint998244353;
using m1une::fps::binomial_convolution;
using m1une::fps::binomial_transform;
using m1une::fps::from_egf;
using m1une::fps::inverse_binomial_transform;
using m1une::fps::to_egf;

template <class T>
void check() {
    std::mt19937 rng(194);
    m1une::math::Combinatorics<T> comb(160);
    for (int trial = 0; trial < 64; ++trial) {
        int n = trial == 0 ? 0 : rng() % 80, m = rng() % 80;
        std::vector<T> a(n), b(m);
        for (auto& x : a) x = rng();
        for (auto& x : b) x = rng();
        const auto f = to_egf(a);
        assert(f == to_egf(a, comb));
        assert(from_egf(f) == a && from_egf(f, comb) == a);
        std::vector<T> expected(n && m ? n + m - 1 : 0);
        for (int i = 0; i < n; ++i) {
            assert(f[i] * comb.factorial(i) == a[i]);
            for (int j = 0; j < m; ++j) expected[i + j] += comb.binom(i + j, i) * a[i] * b[j];
        }
        assert(binomial_convolution(a, b) == expected);
        T shift = trial % 4 ? T(rng()) : T(0);
        std::vector<T> transformed(n);
        for (int i = 0; i < n; ++i) {
            T power = 1;
            for (int j = i; j >= 0; --j) {
                transformed[i] += comb.binom(i, j) * power * a[j];
                power *= shift;
            }
        }
        assert(binomial_transform(a, shift) == transformed);
        assert(inverse_binomial_transform(transformed, shift) == a);
    }
}

int main() {
    check<Mint>();
    check<m1une::math::modint1000000007>();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n;
    if (!in.read(n)) return 0;

    // k! S(n,k) = sum_i binom(k,i) i^n (-1)^(k-i).
    std::vector<Mint> powers(n + 1), signs(n + 1);
    for (int i = 0; i <= n; ++i) {
        powers[i] = Mint(i).pow(n);
        signs[i] = i % 2 ? -1 : 1;
    }
    auto counts = inverse_binomial_transform(powers);
    assert(binomial_transform(counts) == powers);
    auto direct = binomial_convolution(std::move(powers), std::move(signs));
    direct.resize(n + 1);
    assert(direct == counts);
    out.println(to_egf(std::move(counts)));
}
