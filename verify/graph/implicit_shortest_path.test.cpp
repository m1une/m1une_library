#define PROBLEM "https://judge.yosupo.jp/problem/shortest_path"

#include "../../graph/implicit_shortest_path.hpp"
#include "../../utilities/fast_io.hpp"

#include <cassert>
#include <limits>
#include <random>
#include <tuple>
#include <utility>
#include <vector>

namespace {

using namespace m1une::graph;
using State = std::pair<int, int>;

void test_limits() {
    int calls = 0;
    auto next = [&](int v, auto add) {
        ++calls;
        if (v < 99) add(v + 1);
    };
    assert(implicit_bfs(0, {}, next).empty());
    assert(implicit_bfs_to(100, {0}, 0, next) == 0 && calls == 0);
    assert(implicit_bfs_to(100, {0}, 1, next) == 1 && calls == 1);
    assert(implicit_bfs_to(100, {0}, 5, next, 4) == -1);
    const long long hi = std::numeric_limits<long long>::max();
    auto edges = [&](int v, auto add) {
        if (v == 0) add(1, hi);
        if (v == 1) {
            add(2, 1);
            add(3, 0);
        }
    };
    auto d = implicit_dijkstra(4, {0}, edges);
    assert(d[1] == hi && d[2] == -1 && d[3] == hi);
    using Key = std::tuple<int, int, int>;
    auto step = [](Key s, auto add) {
        auto [i, j, k] = s;
        add({i + 1, j, k}, 1);
    };
    assert(sparse_dijkstra_to<Key>({Key(1, 2, 3)}, {5, 2, 3}, step) == 4);
}

void test_random() {
    std::mt19937 rng(179);
    for (int trial = 0; trial < 180; ++trial) {
        int n = 1 + rng() % 15, t = rng() % n;
        std::vector<std::vector<std::pair<int, int>>> edges(n);
        for (int i = rng() % 70; i > 0; --i) {
            edges[rng() % n].emplace_back(rng() % n, rng() % 20);
        }
        std::vector<int> sources;
        std::vector<State> starts;
        for (int i = trial % 6; i > 0; --i) {
            sources.push_back(rng() % n);
            starts.emplace_back(sources.back(), -1);
        }
        for (int kind = 0; kind < 3; ++kind) {
            auto weight = [&](int w) { return kind == 0 ? 1 : kind == 1 ? w % 2 : w; };
            std::vector<int> ref(n, -1);
            for (int s : sources) ref[s] = 0;
            for (int r = 0; r < n; ++r) {
                for (int v = 0; v < n; ++v) if (ref[v] >= 0) {
                    for (auto [u, w] : edges[v]) {
                        int nd = ref[v] + weight(w);
                        if (ref[u] < 0 || nd < ref[u]) ref[u] = nd;
                    }
                }
            }
            auto unit = [&](int v, auto add) {
                for (auto e : edges[v]) add(e.first);
            };
            auto weighted = [&](int v, auto add) {
                for (auto [u, w] : edges[v]) add(u, weight(w));
            };
            auto sparse_unit = [&](State s, auto add) {
                for (auto e : edges[s.first]) add({e.first, -1});
            };
            auto sparse_weighted = [&](State s, auto add) {
                for (auto [u, w] : edges[s.first]) add({u, -1}, weight(w));
            };
            std::vector<int> path{42};
            State target(t, -1);
            std::map<State, int> table;
            if (kind == 0) {
                assert(implicit_bfs(n, sources, unit) == ref);
                assert(implicit_bfs_to(n, sources, t, unit) == ref[t]);
                table = sparse_bfs(starts, sparse_unit);
                assert(sparse_bfs_to(starts, target, sparse_unit) == ref[t]);
            } else if (kind == 1) {
                assert(implicit_zero_one_bfs(n, sources, weighted) == ref);
                assert(implicit_zero_one_bfs_to(n, sources, t, weighted, &path) == ref[t]);
                table = sparse_zero_one_bfs(starts, sparse_weighted);
                assert(sparse_zero_one_bfs_to(starts, target, sparse_weighted) == ref[t]);
            } else {
                assert(implicit_dijkstra<int>(n, sources, weighted) == ref);
                assert(implicit_dijkstra_to<int>(n, sources, t, weighted, &path) == ref[t]);
                table = sparse_dijkstra<State, int>(starts, sparse_weighted);
                assert(sparse_dijkstra_to(starts, target, sparse_weighted) == ref[t]);
            }
            for (int i = 0; i < n; ++i) {
                auto it = table.find({i, -1});
                assert((it == table.end() ? -1 : it->second) == ref[i]);
            }
            if (kind == 0) continue;
            assert(path.empty() == (ref[t] < 0));
            if (path.empty()) continue;
            assert(path.back() == t && int(path.size()) <= n);
            assert(std::find(sources.begin(), sources.end(), path.front()) != sources.end());
            for (int i = 1; i < int(path.size()); ++i) {
                int v = path[i - 1];
                bool ok = false;
                for (auto [u, w] : edges[v]) {
                    if (u == path[i] && ref[v] + weight(w) == ref[u]) ok = true;
                }
                assert(ok);
            }
        }
    }
}

}  // namespace

int main() {
    test_limits();
    test_random();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n, m, s, t;
    in >> n >> m >> s >> t;
    std::vector<std::vector<std::pair<int, int>>> edges(n);
    while (m--) {
        int u, v, w;
        in >> u >> v >> w;
        edges[u].emplace_back(v, w);
    }
    std::vector<int> path;
    auto dist = m1une::graph::implicit_dijkstra_to(n, {s}, t, [&](int v, auto add) {
        for (auto [u, w] : edges[v]) add(u, w);
    }, &path);
    if (dist < 0) {
        out.println(-1);
        return 0;
    }
    out.println(dist, int(path.size()) - 1);
    for (int i = 1; i < int(path.size()); ++i) out.println(path[i - 1], path[i]);
}
