#define PROBLEM "https://judge.yosupo.jp/problem/vertex_add_path_sum"

#include "../../../acted_monoid/range_add_range_sum.hpp"
#include "../../../acted_monoid/range_affine_range_sum.hpp"
#include "../../../acted_monoid/range_linear_add_range_sum.hpp"
#include "../../../acted_monoid/range_flip_range_binary_inversion.hpp"
#include "../../../graph/tree/lazy_path_product.hpp"
#include "../../../graph/tree/rooted_tree.hpp"
#include "../../../utilities/fast_io.hpp"

#include <cassert>
#include <random>
#include <vector>

using namespace m1une::tree;
using namespace m1une::acted_monoid;

template <bool Edge>
void check() {
    std::mt19937 rng(6029 + Edge);
    for (int n = 1; n <= 24; ++n) {
        m1une::graph::Graph<> g(n);
        for (int i = 1; i < n; ++i) g.add_edge(i, rng() % i);
        const int root = rng() % n;
        RootedTree ref(g, root);
        std::vector<long long> a(n - Edge), b(n - Edge);
        std::vector<int> bits(n - Edge);
        LazyTreePathProduct<RangeAffineRangeSum<long long>, int, Edge> affine(g, a, root);
        LazyTreePathProduct<RangeLinearAddRangeSum<long long>, int, Edge> linear(g, b, root);
        LazyTreePathProduct<RangeFlipRangeBinaryInversion<>, int, Edge> flip(g, bits, root);
        for (int step = 0; step < 300; ++step) {
            int u = rng() % n, v = rng() % n;
            const int kind = rng() % 3;
            if (kind == 1) v = root;
            std::vector<int> ids;
            if (kind == 0) {
                ids = Edge ? ref.path_edges(u, v) : ref.path(u, v);
            } else {
                RootedTree rerooted(g, v);
                for (int x : affine.hld().order) {
                    if (!rerooted.is_ancestor(u, x)) continue;
                    if (!Edge) ids.push_back(x);
                    else if (x != root && rerooted.is_ancestor(u, ref.parent[x])) {
                        ids.push_back(ref.parent_edge[x]);
                    }
                }
            }
            if (step % 11 == 0 && !a.empty()) {
                const int i = rng() % a.size();
                affine.set(i, a[i] = step);
                linear.apply(i, {1, 7});
                b[i] += 7;
                flip.set(i, bits[i] = rng() % 2);
                assert(affine.get(i).sum == a[i] && linear.get(i).sum == b[i]);
                assert(flip.get(i).ones == bits[i]);
            }
            if (kind == 0) {
                // Inversion counts are monotone, but depend on path direction.
                long long limit = rng() % 8;
                long long ones = 0, inv = 0;
                int length = 0;
                for (int i : ids) {
                    if (bits[i]) ++ones;
                    else inv += ones;
                    if (inv > limit) break;
                    ++length;
                }
                auto fits = [&](const auto& x) {
                    assert(x.ones + x.zeros <= int(ids.size()));
                    return x.inversions <= limit;
                };
                assert(flip.max_prefix(u, v, fits) == length);
                assert(flip.first_false(u, v, fits) == (length == int(ids.size()) ? -1 : ids[length]));
                int k = rng() % (ids.size() + 1);
                auto short_enough = [&](const auto& x) {
                    long long sum = 0;
                    assert(x.size <= int(ids.size()));
                    for (int j = 0; j < x.size; ++j) sum += b[ids[j]];
                    assert(x.sum == sum);
                    return x.size <= k;
                };
                assert(linear.max_prefix(u, v, short_enough) == k);
                assert(linear.first_false(u, v, short_enough) == (k == int(ids.size()) ? -1 : ids[k]));
            }
            if (rng() % 2) {
                int mul = int(rng() % 3) - 1, add = int(rng() % 31) - 15;
                auto update = [&](auto& tree, auto f) {
                    if (kind == 0) tree.apply(u, v, f);
                    if (kind == 1) tree.subtree_apply(u, f);
                    if (kind == 2) tree.subtree_apply(u, v, f);
                };
                update(affine, std::pair{mul, add});
                update(linear, std::pair{add, mul});
                update(flip, true);
                int j = 0;
                for (int i : ids) {
                    a[i] = mul * a[i] + add;
                    b[i] += add * j++ + mul;
                    bits[i] ^= 1;
                }
            } else {
                auto query = [&](auto& tree) {
                    if (kind == 0) return tree.prod(u, v);
                    if (kind == 1) return tree.subtree_prod(u);
                    return tree.subtree_prod(u, v);
                };
                long long sa = 0, sb = 0, ones = 0, inv = 0;
                for (int i : ids) {
                    sa += a[i];
                    sb += b[i];
                    if (bits[i]) ++ones;
                    else inv += ones;
                }
                assert(query(affine).sum == sa && query(linear).sum == sb);
                const auto x = query(flip);
                assert(x.ones == ones && x.inversions == inv && x.zeros + ones == int(ids.size()));
            }
        }
    }
}

int main() {
    check<false>();
    check<true>();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n, q;
    if (!in.read(n, q)) return 0;
    std::vector<long long> values(n);
    in.read(values);
    m1une::graph::Graph<> graph(n);
    for (int i = 1; i < n; ++i) {
        int u, v;
        in >> u >> v;
        graph.add_edge(u, v);
    }
    LazyTreePathProduct<RangeAddRangeSum<long long>> tree(graph, values);
    while (q--) {
        int t, u, x;
        in >> t >> u >> x;
        if (t == 0) tree.apply(u, u, x);
        else out.println(tree.prod(u, x).sum);
    }
}
