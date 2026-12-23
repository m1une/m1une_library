#define PROBLEM "https://judge.yosupo.jp/problem/point_set_tree_path_composite_sum_fixed_root"

#include <vector>
#include "../../../graph/tree/static_top_tree.hpp"
#include "../../../math/modint.hpp"
#include "../../../utilities/fast_io.hpp"

using mint = m1une::math::modint998244353;

struct Affine {
    mint a, b;
};

struct Point {
    mint sum, count;
};

struct Path {
    Affine up;
    mint sum, count;
};

int main() {
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n, q;
    in >> n >> q;
    std::vector<mint> values(n);
    in.read(values);
    m1une::graph::Graph<Affine> g(n);
    for (int i = 1; i < n; i++) {
        int u, v;
        mint a, b;
        in >> u >> v >> a >> b;
        g.add_edge(u, v, Affine{a, b});
    }
    auto tree = m1une::tree::StaticTopTree(
        g, values, Point{0, 0},
        [](Path top, Path bottom, const auto& edge) {
            // Lift the bottom cluster through the connecting edge and top path.
            mint a = top.up.a * edge.cost.a;
            mint b = top.up.a * edge.cost.b + top.up.b;
            return Path{Affine{a * bottom.up.a, a * bottom.up.b + b},
                        top.sum + a * bottom.sum + b * bottom.count,
                        top.count + bottom.count};
        },
        [](Point x, Point y) { return Point{x.sum + y.sum, x.count + y.count}; },
        [](Path path, const auto& edge) {
            auto [a, b] = edge.cost;
            return Point{a * path.sum + b * path.count, path.count};
        },
        [](Point x, mint value, int) {
            return Path{Affine{1, 0}, x.sum + value, x.count + 1};
        });
    while (q--) {
        int type, i;
        mint x;
        in >> type >> i >> x;
        if (type == 0) {
            tree.set(i, x);
        } else {
            mint y;
            in >> y;
            tree.set_edge_cost(i, Affine{x, y});
        }
        out << tree.all_prod().sum << '\n';
    }
}
