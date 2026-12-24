#ifndef M1UNE_GRAPH_LABELED_BFS_HPP
#define M1UNE_GRAPH_LABELED_BFS_HPP 1

#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

#include "bfs.hpp"

namespace m1une::graph {

template <class T>
struct LexicographicBfsResult : BfsResult {
    std::vector<int> order, rank;
    std::vector<T> last_label;
};

template <class T>
LexicographicBfsResult<T> lexicographic_bfs(const Graph<T>& g, int s) {
    const int n = g.size();
    assert(0 <= s && s < n);
    LexicographicBfsResult<T> res;
    res.dist.assign(n, -1);
    res.parent.assign(n, -1);
    res.parent_edge.assign(n, -1);
    res.last_label.resize(n);
    res.rank.assign(n, -1);
    res.dist[s] = res.rank[s] = 0;
    auto& order = res.order;
    order.reserve(n);
    order.push_back(s);
    auto less = [&](int a, const T& x, int b, const T& y) {
        if (res.rank[a] != res.rank[b]) return res.rank[a] < res.rank[b];
        return x < y;
    };
    auto before = [&](int a, int b) {
        return less(res.parent[a], res.last_label[a], res.parent[b], res.last_label[b]);
    };
    for (int l = 0, r = 1; l < r;) {
        // Finish choosing the whole next layer before assigning any new ranks.
        for (int i = l; i < r; ++i) {
            int u = order[i];
            for (const auto& e : g[u]) {
                int v = e.to;
                if (!e.alive || res.dist[v] != -1) continue;
                if (res.parent[v] == -1) order.push_back(v);
                else if (!less(u, e.cost, res.parent[v], res.last_label[v])) continue;
                res.parent[v] = u;
                res.parent_edge[v] = e.id;
                res.last_label[v] = e.cost;
            }
        }
        l = r;
        r = int(order.size());
        std::sort(order.begin() + l, order.end(), before);
        int rank = 0;
        for (int i = l; i < r; ++i) {
            int v = order[i];
            if (i != l && before(order[i - 1], v)) ++rank;
            res.dist[v] = res.dist[res.parent[v]] + 1;
            res.rank[v] = rank;
        }
    }
    return res;
}

struct AlternatingColorBfsResult {
    std::vector<int> dist;
    // States 2*v and 2*v+1 are arrivals with different last colors.
    std::vector<int> parent_state, parent_edge;

    bool reachable(int v) const {
        assert(0 <= v && v < int(dist.size()));
        return dist[v] != -1;
    }

    std::vector<int> path(int v) const {
        assert(reachable(v));
        std::vector<int> result;
        for (int i = 2 * v; i != -1; i = parent_state[i]) result.push_back(i / 2);
        std::reverse(result.begin(), result.end());
        return result;
    }

    std::vector<int> edge_path(int v) const {
        assert(reachable(v));
        std::vector<int> result;
        for (int i = 2 * v; parent_state[i] != -1; i = parent_state[i]) {
            result.push_back(parent_edge[i]);
        }
        std::reverse(result.begin(), result.end());
        return result;
    }
};

namespace bfs_detail {

template <bool Restore, class T>
AlternatingColorBfsResult alternating(const Graph<T>& g, int s) {
    const int n = g.size();
    assert(0 <= s && s < n);
    AlternatingColorBfsResult res;
    res.dist.assign(n, -1);
    if constexpr (Restore) {
        res.parent_state.assign(2 * n, -1);
        res.parent_edge.assign(2 * n, -1);
    }
    std::vector<const T*> first(n);
    std::vector<char> second(n);
    std::vector<int> queue = {2 * s};
    res.dist[s] = 0;
    for (int i = 0, d = 0; i < int(queue.size()); ++d) {
        int end = int(queue.size());
        while (i < end) {
            int state = queue[i++], u = state / 2;
            for (const auto& e : g[u]) {
                int v = e.to;
                if (!e.alive || v == s || second[v]) continue;
                // Only edges blocked on the first visit need a second visit.
                if (u != s && (e.cost == *first[u]) != bool(state & 1)) continue;
                if (!first[v]) {
                    first[v] = &e.cost;
                    res.dist[v] = d + 1;
                } else {
                    if (e.cost == *first[v]) continue;
                    second[v] = true;
                }
                int to = 2 * v + second[v];
                queue.push_back(to);
                if constexpr (Restore) {
                    res.parent_state[to] = state;
                    res.parent_edge[to] = e.id;
                }
            }
        }
    }
    return res;
}

}  // namespace bfs_detail

template <class T>
AlternatingColorBfsResult alternating_color_bfs(const Graph<T>& g, int s) {
    return bfs_detail::alternating<true>(g, s);
}

template <class T>
std::vector<int> alternating_color_distances(const Graph<T>& g, int s) {
    return bfs_detail::alternating<false>(g, s).dist;
}

}  // namespace m1une::graph

#endif  // M1UNE_GRAPH_LABELED_BFS_HPP
