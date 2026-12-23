#define PROBLEM "https://judge.yosupo.jp/problem/vertex_set_path_composite"

#include "../../../graph/tree/path_product.hpp"
#include "../../../graph/tree/rooted_tree.hpp"
#include "../../../math/modint.hpp"
#include "../../../monoid/affine.hpp"
#include "../../../utilities/fast_io.hpp"

#include <cassert>
#include <random>
#include <string>
#include <vector>

struct Concat {
    using value_type = std::string;
    static value_type id() { return {}; }
    static value_type op(const value_type& a, const value_type& b) { return a + b; }
};

template <class Tree>
void check_search(const Tree& tree, int u, int v, const std::vector<int>& ids, const std::string& path) {
    for (int k = 0; k <= int(path.size()); ++k) {
        auto accept = [&](const std::string& s) {
            assert(path.starts_with(s));
            return int(s.size()) <= k;
        };
        assert(tree.max_prefix(u, v, accept) == k);
        assert(tree.first_false(u, v, accept) == (k == int(ids.size()) ? -1 : ids[k]));
    }
}

void check_paths() {
    using namespace m1une::tree;
    using Both = m1une::monoid::Bidirectional<Concat>;
    auto both = Both::op(Both::make("ab"), Both::make("cd"));
    assert(both.forward == "abcd" && both.backward == "cdab");
    std::mt19937 rng(237);
    for (int n = 1; n <= 32; ++n) {
        m1une::graph::Graph<long long> graph(n);
        for (int i = 1; i < n; ++i) graph.add_edge(i, rng() % i);
        int root = rng() % n;
        RootedTree ref(graph, root);
        std::vector<std::string> values(n), edges(n - 1);
        auto token = [&] { return std::string(1, char('a' + rng() % 26)); };
        for (auto& x : values) x = token();
        for (auto& x : edges) x = token();
        TreePathProduct<Concat, long long> vertices(graph, values, root);
        TreeEdgePathProduct<Concat, long long> links(graph, edges, root);
        assert(vertices.size() == n && links.size() == n - 1);
        for (int t = 0; t < 100; ++t) {
            int u = rng() % n, v = rng() % n;
            vertices.set(u, values[u] = token());
            assert(vertices.get(u) == values[u]);
            if (n > 1) {
                int e = rng() % (n - 1);
                links.set(e, edges[e] = token());
                assert(links.get(e) == edges[e]);
            }
            std::string a, b, c, d;
            for (int x : ref.path(u, v)) a += values[x];
            for (int e : ref.path_edges(u, v)) b += edges[e];
            for (int x : vertices.hld().order) {
                if (!ref.is_ancestor(u, x)) continue;
                c += values[x];
                if (u != x) d += edges[ref.parent_edge[x]];
            }
            assert(vertices.prod(u, v) == a && links.prod(u, v) == b);
            check_search(vertices, u, v, ref.path(u, v), a);
            check_search(links, u, v, ref.path_edges(u, v), b);
            assert(vertices.subtree_prod(u) == c && links.subtree_prod(u) == d);
            RootedTree rerooted(graph, v);
            c.clear();
            d.clear();
            for (int x : vertices.hld().order) {
                if (!rerooted.is_ancestor(u, x)) continue;
                c += values[x];
                if (x != root && rerooted.is_ancestor(u, ref.parent[x])) d += edges[ref.parent_edge[x]];
            }
            assert(vertices.subtree_prod(u, v) == c && links.subtree_prod(u, v) == d);
        }
    }
}

int main() {
    check_paths();
    using mint = m1une::math::modint998244353;
    using Affine = m1une::monoid::Affine<mint>;
    using Function = Affine::value_type;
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
    m1une::tree::TreePathProduct<Affine> tree(graph, values);
    while (q--) {
        int type, u;
        in >> type >> u;
        if (type == 0) {
            Function f;
            in >> f;
            tree.set(u, f);
        } else {
            int v;
            mint x;
            in >> v >> x;
            // Affine::op(f, g) applies g first.
            auto [a, b] = tree.prod(v, u);
            out << a * x + b << '\n';
        }
    }
}
