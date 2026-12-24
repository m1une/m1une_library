#ifndef M1UNE_GRAPH_GRID_HPP
#define M1UNE_GRAPH_GRID_HPP 1

#include <algorithm>
#include <array>
#include <cassert>
#include <limits>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

#include "graph.hpp"
#include "implicit_shortest_path.hpp"

namespace m1une {
namespace graph {

struct GridComponents {
    int count;
    std::vector<int> id;
};

struct Grid {
   private:
    int _h;
    int _w;

    template <bool Eight, class F>
    void neighbors(int v, F f) const {
        auto [i, j] = pos(v);
        auto step = [&](int x, int y) { f(i, j, x, y); };
        if constexpr (Eight) for_each_adj8(i, j, step);
        else for_each_adj4(i, j, step);
    }

    template <bool Eight, bool Target, bool Directed, class F>
    auto search(const std::vector<int>& sources, int target, F& rule, int limit) const {
        auto allowed = [&](int s) {
            if constexpr (Directed) return true;
            else {
                auto [i, j] = pos(s);
                return bool(rule(i, j));
            }
        };
        auto expand = [&](int v, auto add) {
            neighbors<Eight>(v, [&](int i, int j, int x, int y) {
                if constexpr (Directed) {
                    if (rule(i, j, x, y)) add(id(x, y));
                } else {
                    if (rule(x, y)) add(id(x, y));
                }
            });
        };
        return implicit_detail::layers<Target>(size(), sources, target, expand, limit, allowed);
    }

    template <bool Eight, bool Binary, bool Target, class T, class Cost>
    auto weighted(const std::vector<int>& sources, int target, Cost& cost,
                  std::vector<int>* path) const {
        auto expand = [&](int v, auto add) {
            neighbors<Eight>(v, [&](int i, int j, int x, int y) {
                std::optional<T> weight = cost(i, j, x, y);
                if (weight) add(id(x, y), *weight);
            });
        };
        return implicit_detail::weighted<Binary, Target, T>(size(), sources, target, expand, path);
    }

    template <bool Eight, class Passable>
    GridComponents components(Passable& passable) const {
        GridComponents result{0, std::vector<int>(size(), -1)};
        std::vector<int> stack;
        for (int s = 0; s < size(); ++s) {
            auto [i, j] = pos(s);
            if (result.id[s] != -1 || !passable(i, j)) continue;
            int label = result.count++;
            result.id[s] = label;
            stack.push_back(s);
            while (!stack.empty()) {
                int v = stack.back();
                stack.pop_back();
                neighbors<Eight>(v, [&](int, int, int x, int y) {
                    int u = id(x, y);
                    if (result.id[u] != -1 || !passable(x, y)) return;
                    result.id[u] = label;
                    stack.push_back(u);
                });
            }
        }
        return result;
    }

    struct AllowAll {
        bool operator()(int, int, int, int) const { return true; }
    };

    // Follow decreasing BFS distances, checking directed edges forward.
    template <bool Eight, class CanMove>
    std::vector<int> restore(const std::vector<int>& dist, int t, CanMove& can_move) const {
        assert(int(dist.size()) == size() && 0 <= t && t < size());
        if (dist[t] < 0) return {};
        std::vector<int> path{t};
        while (dist[t] > 0) {
            int prev = -1;
            neighbors<Eight>(t, [&](int i, int j, int x, int y) {
                int u = id(x, y);
                if (prev == -1 && dist[u] == dist[t] - 1 && can_move(x, y, i, j)) prev = u;
            });
            if (prev == -1) return {};
            path.push_back(prev);
            t = prev;
        }
        std::reverse(path.begin(), path.end());
        return path;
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
        return search<false, false, false>(sources, -1, passable, max_distance);
    }

    template <class CanMove>
    std::vector<int> bfs4_if(const std::vector<int>& sources, CanMove can_move,
                             int max_distance = std::numeric_limits<int>::max()) const {
        return search<false, false, true>(sources, -1, can_move, max_distance);
    }

    template <class Rule>
    int bfs4_to(const std::vector<int>& sources, int target, Rule rule,
                int max_distance = std::numeric_limits<int>::max()) const {
        constexpr bool directed = std::is_invocable_v<Rule&, int, int, int, int>;
        return search<false, true, directed>(sources, target, rule, max_distance);
    }

    template <class CanMove = AllowAll>
    std::vector<int> restore_path4(const std::vector<int>& dist, int target,
                                   CanMove can_move = {}) const {
        return restore<false>(dist, target, can_move);
    }

    template <class Passable>
    GridComponents components4(Passable passable) const {
        return components<false>(passable);
    }

    template <class Cost>
    std::vector<int> zero_one_bfs4(const std::vector<int>& sources, Cost cost) const {
        return weighted<false, true, false, int>(sources, -1, cost, nullptr);
    }

    template <class Cost>
    int zero_one_bfs4_to(const std::vector<int>& sources, int target, Cost cost,
                         std::vector<int>* path = nullptr) const {
        return weighted<false, true, true, int>(sources, target, cost, path);
    }

    template <class T = long long, class Cost>
    std::vector<T> dijkstra4(const std::vector<int>& sources, Cost cost) const {
        return weighted<false, false, false, T>(sources, -1, cost, nullptr);
    }

    template <class T = long long, class Cost>
    T dijkstra4_to(const std::vector<int>& sources, int target, Cost cost,
                         std::vector<int>* path = nullptr) const {
        return weighted<false, false, true, T>(sources, target, cost, path);
    }

    template <class Passable>
    std::vector<int> bfs8(const std::vector<int>& sources, Passable passable,
                          int max_distance = std::numeric_limits<int>::max()) const {
        return search<true, false, false>(sources, -1, passable, max_distance);
    }

    template <class CanMove>
    std::vector<int> bfs8_if(const std::vector<int>& sources, CanMove can_move,
                             int max_distance = std::numeric_limits<int>::max()) const {
        return search<true, false, true>(sources, -1, can_move, max_distance);
    }

    template <class Rule>
    int bfs8_to(const std::vector<int>& sources, int target, Rule rule,
                int max_distance = std::numeric_limits<int>::max()) const {
        constexpr bool directed = std::is_invocable_v<Rule&, int, int, int, int>;
        return search<true, true, directed>(sources, target, rule, max_distance);
    }

    template <class CanMove = AllowAll>
    std::vector<int> restore_path8(const std::vector<int>& dist, int target,
                                   CanMove can_move = {}) const {
        return restore<true>(dist, target, can_move);
    }

    template <class Passable>
    GridComponents components8(Passable passable) const {
        return components<true>(passable);
    }

    template <class Cost>
    std::vector<int> zero_one_bfs8(const std::vector<int>& sources, Cost cost) const {
        return weighted<true, true, false, int>(sources, -1, cost, nullptr);
    }

    template <class Cost>
    int zero_one_bfs8_to(const std::vector<int>& sources, int target, Cost cost,
                         std::vector<int>* path = nullptr) const {
        return weighted<true, true, true, int>(sources, target, cost, path);
    }

    template <class T = long long, class Cost>
    std::vector<T> dijkstra8(const std::vector<int>& sources, Cost cost) const {
        return weighted<true, false, false, T>(sources, -1, cost, nullptr);
    }

    template <class T = long long, class Cost>
    T dijkstra8_to(const std::vector<int>& sources, int target, Cost cost,
                         std::vector<int>* path = nullptr) const {
        return weighted<true, false, true, T>(sources, target, cost, path);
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
