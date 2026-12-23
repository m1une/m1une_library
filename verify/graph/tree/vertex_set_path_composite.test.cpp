#define PROBLEM "https://judge.yosupo.jp/problem/vertex_set_path_composite"

#include "../../../ds/segtree/segtree.hpp"
#include "../../../graph/tree/heavy_light_decomposition.hpp"
#include "../../../math/modint.hpp"
#include "../../../monoid/affine.hpp"
#include "../../../utilities/fast_io.hpp"

#include <vector>

using mint = m1une::math::modint998244353;
using Affine = m1une::monoid::Affine<mint>;
using Function = Affine::value_type;

struct BothDirections {
    struct value_type {
        Function forward, backward;
    };

    static value_type id() { return {Affine::id(), Affine::id()}; }

    static value_type op(const value_type& left, const value_type& right) {
        return {Affine::op(right.forward, left.forward),
                Affine::op(left.backward, right.backward)};
    }
};

int main() {
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n, q;
    in >> n >> q;
    std::vector<Function> values(n);
    in.read(values);
    m1une::graph::Graph<> graph(n);
    for (int i = 1; i < n; i++) {
        int u, v;
        in >> u >> v;
        graph.add_edge(u, v);
    }

    m1une::tree::HeavyLightDecomposition<> hld(graph);
    std::vector<BothDirections::value_type> base(n);
    for (int v = 0; v < n; v++) base[hld.tin[v]] = {values[v], values[v]};
    m1une::ds::Segtree<BothDirections> tree(base);
    while (q--) {
        int type, u;
        in >> type >> u;
        if (type == 0) {
            Function f;
            in >> f;
            tree.set(hld.tin[u], {f, f});
        } else {
            int v;
            mint x;
            in >> v >> x;
            hld.for_each_path(u, v, [&](int l, int r, bool reversed) {
                auto part = tree.prod(l, r);
                auto [a, b] = reversed ? part.backward : part.forward;
                x = a * x + b;
            });
            out << x << '\n';
        }
    }
}
