#define PROBLEM "https://judge.yosupo.jp/problem/polynomial_composite_set_power_series"

#include "../../math/modint.hpp"
#include "../../math/set_power_series.hpp"
#include "../../utilities/fast_io.hpp"

#include <cassert>
#include <random>
#include <vector>

using Mint = m1une::math::modint998244353;
using m1une::math::set_power_series_compose;

template <class T>
void check() {
    std::mt19937 rng(151);
    for (int trial = 0; trial < 80; ++trial) {
        int size = 1 << (rng() % 7);
        std::vector<T> f(trial % 14), g(size), expected(size);
        for (auto& x : f) x = rng();
        for (auto& x : g) x = rng();
        if (trial % 3 == 0) g[0] = 0;
        for (auto it = f.rbegin(); it != f.rend(); ++it) {
            for (int s = size - 1; s >= 0; --s) {
                T value = expected[s] * g[0];
                for (int t = s; t; t = (t - 1) & s) value += expected[s ^ t] * g[t];
                expected[s] = value;
            }
            expected[0] += *it;
        }
        assert(set_power_series_compose(f, g) == expected);
    }
}

int main() {
    check<Mint>();
    check<m1une::math::ModInt<3>>();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int m, n;
    if (!in.read(m, n)) return 0;
    std::vector<Mint> f(m), g(1 << n);
    in.read(f, g);
    out.println(set_power_series_compose(f, g));
}
