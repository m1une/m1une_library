#define PROBLEM "https://judge.yosupo.jp/problem/tree_path_composite_sum"

#include <vector>
#include "../../../graph/tree/rerooting_dp.hpp"
#include "../../../math/modint.hpp"
#include "../../../utilities/fast_io.hpp"

using mint = m1une::math::modint998244353;

struct Affine {
    mint a, b;
};

struct Point {
    mint sum, count;
};

int main() {
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n;
    in >> n;
    std::vector<mint> values(n);
    in.read(values);
    m1une::graph::Graph<Affine> g(n);
    for (int i = 1; i < n; i++) {
        int u, v;
        mint a, b;
        in >> u >> v >> a >> b;
        g.add_edge(u, v, Affine{a, b});
    }
    auto result = m1une::tree::rerooting_dp(
        g, Point{0, 0},
        [](Point x, Point y) { return Point{x.sum + y.sum, x.count + y.count}; },
        [&](Point x, int v) { return Point{x.sum + values[v], x.count + 1}; },
        [](Point x, const auto& edge) {
            auto [a, b] = edge.cost;
            return Point{a * x.sum + b * x.count, x.count};
        });
    for (int v = 0; v < n; v++) out << result[v].sum << (v + 1 == n ? '\n' : ' ');
}
