#define PROBLEM "https://judge.yosupo.jp/problem/chromatic_polynomial"

#include "../../math/fps/multipoint_evaluation.hpp"
#include "../../math/set_power_series.hpp"
#include "../../utilities/fast_io.hpp"

#include <bit>
#include <vector>

using Mint = m1une::math::modint998244353;

int main() {
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n, m;
    if (!in.read(n, m)) return 0;
    std::vector<int> adjacent(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        in.read(u, v);
        adjacent[u] |= 1 << v;
        adjacent[v] |= 1 << u;
    }
    std::vector<Mint> independent(1 << n);
    independent[0] = 1;
    for (int mask = 1; mask < (1 << n); ++mask) {
        int v = std::countr_zero(unsigned(mask));
        if (!(adjacent[v] & mask)) independent[mask] = independent[mask & (mask - 1)];
    }
    independent[0] = 0;
    // Partitions into k nonempty independent sets contribute (x)_k.
    auto partitions = m1une::math::set_power_series_power_projection(independent, n + 1);
    Mint factorial = 1;
    for (int k = 1; k <= n; ++k) {
        factorial *= k;
        partitions[k] /= factorial;
    }
    out.println(m1une::fps::newton_to_monomial(partitions));
}
