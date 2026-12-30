#define PROBLEM "https://judge.yosupo.jp/problem/kth_term_of_linearly_recurrent_sequence"

#include "../../../math/fps/polynomial_pow_mod.hpp"
#include "../../../utilities/fast_io.hpp"

#include <cassert>
#include <cstdint>
#include <random>
#include <utility>
#include <vector>

using Mint = m1une::math::modint998244353;
using m1une::fps::polynomial_pow_mod;
using m1une::fps::FormalPowerSeries;

template <class T>
void check() {
    using Fps = FormalPowerSeries<T>;
    std::mt19937 rng(953);
    for (int trial = 0; trial < 60; ++trial) {
        int d = rng() % 86;
        Fps g(d + 1), f(rng() % 200);
        for (auto& x : f) x = rng();
        for (auto& x : g) x = rng();
        if (g.back() == T(0)) g.back() = 1;
        T inverse = g.back().inv();
        Fps expected{1};
        int k = trial % 9;
        auto reduce = [&] {
            while (int(expected.size()) > d) {
                int offset = int(expected.size()) - 1 - d;
                T scale = expected.back() * inverse;
                for (int j = 0; j < d; ++j) expected[offset + j] -= scale * g[j];
                expected.pop_back();
            }
            expected.shrink();
        };
        reduce();
        for (int i = 0; i < k; ++i) {
            expected = m1une::fps::convolution_naive(expected, f);
            reduce();
        }
        if (trial & 1) g.push_back(0);
        f.push_back(0);
        assert(polynomial_pow_mod(f, k, g) == expected);
    }
    Fps x = {0, 1}, g = {-1, 0, 1};
    assert(polynomial_pow_mod(x, UINT64_MAX, g) == x);
    assert(polynomial_pow_mod(Fps(), 0, g) == Fps{1});
    assert(polynomial_pow_mod(x, 0, Fps{1}).empty());
    assert(polynomial_pow_mod(g, 8, g).empty());
}

int main() {
    check<Mint>();
    check<m1une::math::modint1000000007>();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int d;
    std::uint64_t k;
    if (!in.read(d, k)) return 0;
    std::vector<Mint> initial(d), recurrence(d);
    in.read(initial, recurrence);
    FormalPowerSeries<Mint> g(d + 1);
    g[d] = 1;
    for (int i = 0; i < d; ++i) g[d - i - 1] = -recurrence[i];
    auto weights = polynomial_pow_mod<Mint>({0, 1}, k, std::move(g));
    Mint answer = 0;
    for (int i = 0; i < int(weights.size()); ++i) answer += weights[i] * initial[i];
    out.println(answer);
}
