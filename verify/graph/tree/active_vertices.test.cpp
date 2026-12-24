#define PROBLEM "https://judge.yosupo.jp/problem/tree_diameter"

#include "../../../graph/tree/active_vertices.hpp"
#include "../../../graph/tree/rooted_tree.hpp"
#include "../../../utilities/fast_io.hpp"
#include <climits>
#include <random>

using namespace m1une;
using ll = long long;

void check() {
    {
        graph::Graph<ll> big(4);
        big.add_edge(0, 1, LLONG_MAX - 2);
        big.add_edge(1, 2, 1);
        big.add_edge(1, 3, 1);
        tree::NearestActiveVertex nearest(big);
        tree::ActiveTreeDistanceSum<ll, __int128_t> sums(big);
        for (int v : {0, 2, 3}) {
            nearest.insert(v);
            sums.insert(v);
        }
        assert(nearest.nearest(0)->first == 0);
        assert(sums.pair_sum() == __int128_t(LLONG_MAX) * 2);
        assert(sums.sum(0) == __int128_t(LLONG_MAX - 1) * 2);
        nearest.erase(0);
        assert(nearest.nearest(0)->second == 2);
    }
    {
        graph::Graph<> empty;
        assert(tree::ActiveTreeDistanceSum(empty).pair_sum() == 0);
        assert(tree::NearestActiveVertex(empty).size() == 0);
        assert(!tree::ActiveTreeDiameter(empty).diameter());
        assert(tree::ActiveSteinerTree(empty).weight() == 0);
    }
    std::mt19937 rng(1224);
    for (int n = 1; n <= 40; ++n) {
        graph::Graph<ll> g(n);
        std::vector<std::vector<ll>> d(n, std::vector<ll>(n));
        std::vector<int> parent(n);
        std::vector<ll> cost(n);
        for (int v = 1; v < n; ++v) {
            parent[v] = rng() % v;
            cost[v] = rng() % (1 + n % 6);
            g.add_edge(v, parent[v], cost[v]);
            for (int u = 0; u < v; ++u) d[v][u] = d[u][v] = d[parent[v]][u] + cost[v];
        }
        tree::ActiveTreeDiameter diam(g);
        tree::NearestActiveVertex near(g);
        tree::ActiveSteinerTree steiner(g);
        tree::ActiveTreeDistanceSum sums(g);
        std::vector<int> on(n);
        for (int i = 0; i < 220; ++i) {
            int x = rng() % n, v = rng() % n, a = rng() % 2;
            bool changed = on[x] != a;
            on[x] = a;
            bool c = a ? diam.insert(x) : diam.erase(x);
            bool e = a ? near.insert(x) : near.erase(x);
            bool f = a ? steiner.insert(x) : steiner.erase(x);
            bool h = a ? sums.insert(x) : sums.erase(x);
            assert(h == changed && sums.contains(x) == bool(a));
            assert(c == changed && e == changed && f == changed);
            int k = int(std::count(on.begin(), on.end(), 1));
            assert(diam.size() == k && near.size() == k && steiner.size() == k);
            ll total = 0, longest = 0, far = 0;
            std::pair<ll, int> closest{LLONG_MAX, -1};
            auto count = on;
            for (int u = n - 1; u > 0; --u) {
                if (count[u] && count[u] != k) total += cost[u];
                count[parent[u]] += count[u];
            }
            for (int u = 0; u < n; ++u) if (on[u]) {
                closest = std::min(closest, std::pair{d[u][v], u});
                far = std::max(far, d[u][v]);
                for (int w = 0; w < u; ++w) if (on[w]) longest = std::max(longest, d[u][w]);
            }
            assert(steiner.weight() == total);
            ll pairs = 0, sum = 0;
            for (int u = 0; u < n; ++u) if (on[u]) {
                sum += d[u][v];
                for (int w = 0; w < u; ++w) if (on[w]) pairs += d[u][w];
            }
            assert(sums.size() == k && sums.sum(v) == sum && sums.pair_sum() == pairs);
            auto pair = diam.diameter();
            auto result = diam.farthest(v);
            if (!k) {
                assert(!pair && !result && !near.nearest(v));
                continue;
            }
            assert(near.nearest(v) == closest);
            assert(result && result->first == far && on[result->second] && d[result->second][v] == far);
            assert(pair && pair->cost == longest && on[pair->from] && on[pair->to]);
            assert(d[pair->from][pair->to] == longest && (k == 1 || pair->from != pair->to));
        }
    }
}

int main() {
    check();
    utilities::FastInput in;
    utilities::FastOutput out;
    int n;
    in >> n;
    graph::Graph<ll> g(n);
    for (int i = 1; i < n; ++i) {
        int u, v;
        ll w;
        in >> u >> v >> w;
        g.add_edge(u, v, w);
    }
    tree::ActiveTreeDiameter<ll>::Diameter ends;
    {
        tree::ActiveTreeDiameter active(g);
        for (int v = 0; v < n; ++v) active.insert(v);
        ends = *active.diameter();
    }
    tree::RootedTree ref(g);
    auto path = ref.path(ends.from, ends.to);
    out << ends.cost << ' ' << path.size() << '\n';
    for (int v : path) out << v << ' ';
    out << '\n';
}
