#ifndef M1UNE_GRAPH_GRID_HPP
#define M1UNE_GRAPH_GRID_HPP 1

#include <array>
#include <cassert>
#include <limits>
#include <utility>
#include <vector>

#include "graph.hpp"

namespace m1une {
namespace graph {

struct Grid {
   private:
    int _h;
    int _w;

    template <bool Eight, class Passable>
    std::vector<int> distances(const std::vector<int>& sources, Passable& passable,
                               int max_distance) const {
        assert(max_distance >= 0);
        std::vector<int> dist(size(), -1), queue;
        auto visit = [&](int i, int j, int d) {
            int v = id(i, j);
            if (dist[v] != -1 || !passable(i, j)) return;
            dist[v] = d;
            if (d < max_distance) queue.push_back(v);
        };
        for (int s : sources) {
            auto [i, j] = pos(s);
            visit(i, j, 0);
        }
        for (int head = 0; head < int(queue.size()); ++head) {
            int v = queue[head];
            auto [i, j] = pos(v);
            auto step = [&](int r, int c) { visit(r, c, dist[v] + 1); };
            if constexpr (Eight) for_each_adj8(i, j, step);
            else for_each_adj4(i, j, step);
        }
        return dist;
    }

   public:
    static constexpr std::array<int, 4> di4 = {-1, 0, 1, 0};
    static constexpr std::array<int, 4> dj4 = {0, 1, 0, -1};
    static constexpr std::array<int, 8> di8 = {-1, -1, -1, 0, 0, 1, 1, 1};
    static constexpr std::array<int, 8> dj8 = {-1, 0, 1, -1, 1, -1, 0, 1};

    Grid() : _h(0), _w(0) {}
    Grid(int h, int w) : _h(h), _w(w) {
        assert(0 <= h);
        assert(0 <= w);
        assert(1LL * h * w <= std::numeric_limits<int>::max());
    }

    int height() const {
        return _h;
    }

    int width() const {
        return _w;
    }

    int size() const {
        return _h * _w;
    }

    bool empty() const {
        return size() == 0;
    }

    bool inside(int i, int j) const {
        return 0 <= i && i < _h && 0 <= j && j < _w;
    }

    int id(int i, int j) const {
        assert(inside(i, j));
        return i * _w + j;
    }

    std::pair<int, int> pos(int v) const {
        assert(0 <= v && v < size());
        return {v / _w, v % _w};
    }

    template <class F>
    void for_each_adj4(int i, int j, F&& f) const {
        assert(inside(i, j));
        for (int k = 0; k < 4; k++) {
            int ni = i + di4[k], nj = j + dj4[k];
            if (inside(ni, nj)) f(ni, nj);
        }
    }

    template <class F>
    void for_each_adj4_id(int v, F&& f) const {
        auto [i, j] = pos(v);
        for_each_adj4(i, j, [&](int ni, int nj) { f(id(ni, nj)); });
    }

    std::vector<std::pair<int, int>> adj4(int i, int j) const {
        std::vector<std::pair<int, int>> result;
        result.reserve(4);
        for_each_adj4(i, j, [&](int ni, int nj) { result.emplace_back(ni, nj); });
        return result;
    }

    template <class F>
    void for_each_adj8(int i, int j, F&& f) const {
        assert(inside(i, j));
        for (int k = 0; k < 8; k++) {
            int ni = i + di8[k], nj = j + dj8[k];
            if (inside(ni, nj)) f(ni, nj);
        }
    }

    template <class F>
    void for_each_adj8_id(int v, F&& f) const {
        auto [i, j] = pos(v);
        for_each_adj8(i, j, [&](int ni, int nj) { f(id(ni, nj)); });
    }

    std::vector<std::pair<int, int>> adj8(int i, int j) const {
        std::vector<std::pair<int, int>> result;
        result.reserve(8);
        for_each_adj8(i, j, [&](int ni, int nj) { result.emplace_back(ni, nj); });
        return result;
    }

    std::vector<int> adj4_ids(int v) const {
        std::vector<int> result;
        result.reserve(4);
        for_each_adj4_id(v, [&](int to) { result.push_back(to); });
        return result;
    }

    std::vector<int> adj8_ids(int v) const {
        std::vector<int> result;
        result.reserve(8);
        for_each_adj8_id(v, [&](int to) { result.push_back(to); });
        return result;
    }

    // Results are indexed by cell id. Blocked, unreachable and out-of-range
    // cells all have distance -1. No graph edges are materialized.
    template <class Passable>
    std::vector<int> bfs4(const std::vector<int>& sources, Passable passable,
                          int max_distance = std::numeric_limits<int>::max()) const {
        return distances<false>(sources, passable, max_distance);
    }

    template <class Passable>
    std::vector<int> bfs8(const std::vector<int>& sources, Passable passable,
                          int max_distance = std::numeric_limits<int>::max()) const {
        return distances<true>(sources, passable, max_distance);
    }

    Graph<int> graph4() const {
        return graph4([](int, int) { return true; });
    }

    Graph<int> graph8() const {
        return graph8([](int, int) { return true; });
    }

    template <class Passable>
    Graph<int> graph4(Passable passable) const {
        Graph<int> g(size());
        for (int i = 0; i < _h; i++) {
            for (int j = 0; j < _w; j++) {
                if (!passable(i, j)) continue;
                int v = id(i, j);
                for_each_adj4(i, j, [&](int ni, int nj) {
                    if (!passable(ni, nj)) return;
                    int to = id(ni, nj);
                    if (v < to) g.add_edge(v, to);
                });
            }
        }
        return g;
    }

    template <class Passable>
    Graph<int> graph8(Passable passable) const {
        Graph<int> g(size());
        for (int i = 0; i < _h; i++) {
            for (int j = 0; j < _w; j++) {
                if (!passable(i, j)) continue;
                int v = id(i, j);
                for_each_adj8(i, j, [&](int ni, int nj) {
                    if (!passable(ni, nj)) return;
                    int to = id(ni, nj);
                    if (v < to) g.add_edge(v, to);
                });
            }
        }
        return g;
    }
};

}  // namespace graph
}  // namespace m1une

#endif  // M1UNE_GRAPH_GRID_HPP
