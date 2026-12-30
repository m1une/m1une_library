#define PROBLEM "https://judge.yosupo.jp/problem/power_projection_of_set_power_series"

#include "../../math/modint.hpp"
#include "../../math/set_power_series.hpp"
#include "../../utilities/fast_io.hpp"

#include <cassert>
#include <random>
#include <utility>
#include <vector>

using Mint = m1une::math::modint998244353;
using m1une::math::set_power_series_power_projection;

template <class T>
void check() {
    std::mt19937 rng(344);
    for (int trial = 0; trial < 80; ++trial) {
        int size = 1 << (rng() % 7), m = trial % 13;
        std::vector<T> s(size), w(size), power(size), weighted(m), full(m);
        for (auto& x : s) x = rng();
        for (auto& x : w) x = rng();
        if (trial % 3 == 0) s[0] = 0;
        power[0] = 1;
        for (int k = 0; k < m; ++k) {
            full[k] = power.back();
            for (int i = 0; i < size; ++i) weighted[k] += w[i] * power[i];
            std::vector<T> next(size);
            for (int i = 0; i < size; ++i) {
                for (int j = 0; j < size; ++j) {
                    if (!(i & j)) next[i | j] += power[i] * s[j];
                }
            }
            power = std::move(next);
        }
        assert(set_power_series_power_projection(s, w, m) == weighted);
        assert(set_power_series_power_projection(s, m) == full);
    }
}

int main() {
    check<Mint>();
    check<m1une::math::ModInt<3>>();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n, m;
    if (!in.read(n, m)) return 0;
    std::vector<Mint> s(1 << n), w(1 << n);
    in.read(s, w);
    out.println(set_power_series_power_projection(s, std::move(w), m));
}
