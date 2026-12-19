#define PROBLEM "https://judge.yosupo.jp/problem/compositional_inverse_of_formal_power_series_large"

#include <cassert>
#include <random>
#include <utility>

#include "../../../math/fps/power_projection.hpp"
#include "../../../math/modint.hpp"
#include "../../../utilities/fast_io.hpp"

using mint = m1une::math::modint998244353;
using Fps = m1une::fps::FormalPowerSeries<mint>;
using m1une::fps::power_projection;

template <class Mint>
void randomized_test() {
    using Series = m1une::fps::FormalPowerSeries<Mint>;
    std::mt19937 rng(347812);
    for (int trial = 0; trial < 100; trial++) {
        const int n = rng() % 25;
        const int m = rng() % 40;
        Series f(rng() % 32), g(rng() % 32);
        for (auto& x : f) x = Mint(rng());
        for (auto& x : g) x = Mint(rng());
        if (!f.empty() && trial % 2 == 0) f[0] = 0;

        auto naive = [&](Series term, int count) {
            term.resize(n + 1);
            Series result(count);
            for (int k = 0; k < count; k++) {
                result[k] = term[n];
                Series next(n + 1);
                for (int i = 0; i <= n; i++) {
                    for (int j = 0; j < int(f.size()) && i + j <= n; j++) {
                        next[i + j] += term[i] * f[j];
                    }
                }
                term = std::move(next);
            }
            return result;
        };
        assert(power_projection(f, g, n, m) == naive(g, m));
        assert(power_projection(f, n) == naive(Series{1}, n + 1));
    }
}

int main() {
    randomized_test<mint>();
    randomized_test<m1une::math::modint1000000007>();
    const Fps f0 = {1, 1};
    const Fps expected = {0, 0, 1, 3, 6, 10};
    assert(power_projection(f0, 2, 6) == expected);
    assert(power_projection(f0, 2, 0).empty());
    assert(power_projection(Fps{}, Fps{2, 3}, 1) == Fps({3, 0}));

    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n;
    in >> n;
    Fps f(n);
    for (auto& x : f) in >> x;

    // For g = inverse(f) and d = n-1, Lagrange inversion gives
    // [x^(d-k)] (x/g(x))^d = d/k * [x^d] f(x)^k for 1 <= k <= d.
    const int d = n - 1;
    Fps projected = power_projection(f, d);
    Fps h(d);
    for (int k = 1; k <= d; k++) h[d - k] = projected[k] * mint(d) / mint(k);
    h /= h[0];
    Fps inverse_over_x = (h.log(d) / mint(-d)).exp(d) / f[1];

    out << 0;
    for (mint x : inverse_over_x) out << ' ' << x;
    out << '\n';
}
