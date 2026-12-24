#ifndef M1UNE_GRAPH_COLORED_DIJKSTRA_HPP
#define M1UNE_GRAPH_COLORED_DIJKSTRA_HPP 1

#include <cassert>
#include <limits>
#include <utility>
#include <vector>

#include "../algo/sequence/two_best_by_color.hpp"
#include "dijkstra.hpp"

namespace m1une::graph {

// Retain the two best distinct source colors at each vertex. A third
// candidate is dominated for every possible single-color exclusion, even
// after extending all three by the same path.
template <class T>
std::vector<algo::TwoBestByColor<std::pair<T, int>>> dijkstra_by_color(
    const Graph<T>& g, const std::vector<int>& sources, const std::vector<int>& color
) {
    using Key = std::pair<T, int>;
    const int n = g.size();
    assert(int(color.size()) == n && n <= std::numeric_limits<int>::max() / 2);
    std::vector<Key> key(2 * n, Key{T{}, -1});
    {
        internal::DijkstraHeap<Key> heap(key, 2 * n);
        auto offer = [&](int v, const T& d, int s) {
            int a = 2 * v, b = a + 1;
            auto matches = [&](int i) {
                return key[i].second != -1 && color[key[i].second] == color[s];
            };
            // Keep each heap slot stable when its key decreases.
            int i;
            if (matches(a)) i = a;
            else if (matches(b)) i = b;
            else if (key[a].second == -1) i = a;
            else if (key[b].second == -1) i = b;
            else i = key[a] < key[b] ? b : a;
            Key next{d, s};
            if (key[i].second != -1 && !(next < key[i])) return;
            key[i] = std::move(next);
            heap.push_or_decrease(i);
        };
        for (int s : sources) {
            assert(0 <= s && s < n);
            offer(s, T{}, s);
        }
        while (!heap.empty()) {
            int i = heap.pop_min();
            const auto& [d, s] = key[i];
            for (const auto& e : g[i / 2]) if (e.alive) offer(e.to, d + e.cost, s);
        }
    }
    std::vector<algo::TwoBestByColor<Key>> result(n);
    for (int i = 0; i < 2 * n; ++i) {
        int s = key[i].second;
        if (s != -1) result[i / 2].offer(color[s], key[i]);
    }
    return result;
}

}  // namespace m1une::graph

#endif  // M1UNE_GRAPH_COLORED_DIJKSTRA_HPP
