#ifndef M1UNE_GRAPH_IMPLICIT_SHORTEST_PATH_HPP
#define M1UNE_GRAPH_IMPLICIT_SHORTEST_PATH_HPP 1

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <deque>
#include <limits>
#include <map>
#include <queue>
#include <type_traits>
#include <utility>
#include <vector>

#include "dijkstra.hpp"

namespace m1une::graph {

namespace implicit_detail {

// Only the current and next layer are needed. A target query never allocates
// an all-vertices distance table.
template <bool Target, class Expand, class Start>
auto layers(int n, const std::vector<int>& sources, int target, Expand& expand,
            int limit, Start allowed) {
    assert(n >= 0 && limit >= 0);
    if constexpr (Target) assert(0 <= target && target < n);
    std::vector<int> dist, current, next;
    std::vector<std::uint64_t> seen;
    if constexpr (Target) seen.resize((std::size_t(n) + 63) / 64);
    else dist.assign(n, -1);

    auto visit = [&](int v, int d) {
        assert(0 <= v && v < n);
        if constexpr (Target) {
            auto& word = seen[v / 64];
            auto mask = std::uint64_t(1) << (v % 64);
            if (word & mask) return;
            word |= mask;
        } else {
            if (dist[v] != -1) return;
            dist[v] = d;
        }
        if (d < limit) next.push_back(v);
    };
    for (int s : sources) {
        assert(0 <= s && s < n);
        if (!allowed(s)) continue;
        visit(s, 0);
        if constexpr (Target) if (s == target) return 0;
    }
    for (int d = 0; !next.empty(); ++d) {
        next.swap(current);
        next.clear();
        for (int v : current) {
            bool found = false;
            expand(v, [&](int to) {
                if constexpr (Target) if (to == target) found = true;
                visit(to, d + 1);
            });
            if constexpr (Target) if (found) return d + 1;
        }
    }
    if constexpr (Target) return -1;
    else return dist;
}

template <class T>
bool can_add(T distance, T cost) {
    static_assert(std::numeric_limits<T>::is_signed, "use a signed distance type");
    assert(cost >= T(0));
    return cost <= std::numeric_limits<T>::max() - distance;
}

// The deque can contain a vertex at two consecutive distances. Keep the
// queued distance to discard the older entry without a separate settled bit.
template <bool Binary, bool Target, class T, class Expand>
auto weighted(int n, const std::vector<int>& sources, int target, Expand& expand,
              std::vector<int>* path) {
    assert(n >= 0);
    if constexpr (Target) assert(0 <= target && target < n);
    std::vector<T> dist(n, T(-1));
    std::vector<int> parent;
    if (path) parent.assign(n, -1);
    using Queue = std::conditional_t<Binary, std::deque<std::pair<int, int>>,
                                     internal::DijkstraHeap<T>>;
    Queue queue = [&]() -> Queue {
        if constexpr (Binary) return {};
        else return Queue(dist, n);
    }();
    for (int s : sources) {
        assert(0 <= s && s < n);
        if (dist[s] == 0) continue;
        dist[s] = 0;
        if constexpr (Binary) queue.emplace_back(s, 0);
        else queue.push_or_decrease(s);
    }
    if (path) path->clear();
    while (!queue.empty()) {
        int v;
        if constexpr (Binary) {
            auto [u, d] = queue.front();
            queue.pop_front();
            if (dist[u] != d) continue;
            v = u;
        } else {
            v = queue.pop_min();
        }
        if constexpr (Target) {
            if (v == target) {
                if (path) {
                    for (int u = v; u != -1; u = parent[u]) path->push_back(u);
                    std::reverse(path->begin(), path->end());
                }
                return dist[v];
            }
        }
        expand(v, [&](int to, T cost) {
            assert(0 <= to && to < n);
            if constexpr (Binary) assert(cost == 0 || cost == 1);
            if (!can_add(dist[v], cost)) return;
            T nd = dist[v] + cost;
            if (dist[to] >= 0 && dist[to] <= nd) return;
            dist[to] = nd;
            if (path) parent[to] = v;
            if constexpr (Binary) {
                if (cost == 0) queue.emplace_front(to, nd);
                else queue.emplace_back(to, nd);
            } else {
                queue.push_or_decrease(to);
            }
        });
    }
    if constexpr (Target) return T(-1);
    else return dist;
}

enum class Mode { Unit, Binary, Weighted };

// Keep each state only in the ordered map. Iterators remain stable as new
// states are discovered, including during the expansion of the current one.
template <Mode Kind, bool Target, class T, class State, class Expand>
auto sparse(const std::vector<State>& sources, const State* target, Expand& expand) {
    using Table = std::map<State, T>;
    using Entry = std::pair<T, typename Table::iterator>;
    auto later = [](const Entry& a, const Entry& b) { return a.first > b.first; };
    using Heap = std::priority_queue<Entry, std::vector<Entry>, decltype(later)>;
    std::conditional_t<Kind == Mode::Weighted, Heap, std::deque<Entry>> queue;
    Table dist;
    auto relax = [&](const State& to, T nd, T cost) {
        auto [it, inserted] = dist.try_emplace(to, nd);
        if (!inserted && it->second <= nd) return;
        it->second = nd;
        if constexpr (Kind == Mode::Weighted) queue.emplace(nd, it);
        else if (cost == 0) queue.emplace_front(nd, it);
        else queue.emplace_back(nd, it);
    };
    for (const auto& s : sources) relax(s, T(0), T(1));
    while (!queue.empty()) {
        auto [d, it] = [&]() -> Entry {
            if constexpr (Kind == Mode::Weighted) {
                Entry e = queue.top();
                queue.pop();
                return e;
            } else {
                Entry e = queue.front();
                queue.pop_front();
                return e;
            }
        }();
        if (it->second != d) continue;
        const State& v = it->first;
        if constexpr (Target) {
            auto less = dist.key_comp();
            if (!less(v, *target) && !less(*target, v)) return d;
        }
        if constexpr (Kind == Mode::Unit) {
            expand(v, [&](const State& to) {
                if (d < std::numeric_limits<T>::max()) relax(to, d + 1, 1);
            });
        } else {
            expand(v, [&](const State& to, T cost) {
                if constexpr (Kind == Mode::Binary) assert(cost == 0 || cost == 1);
                if (can_add(d, cost)) relax(to, d + cost, cost);
            });
        }
    }
    if constexpr (Target) return T(-1);
    else return dist;
}

}  // namespace implicit_detail

template <class Expand>
std::vector<int> implicit_bfs(int n, const std::vector<int>& sources, Expand expand,
                              int max_distance = std::numeric_limits<int>::max()) {
    return implicit_detail::layers<false>(n, sources, -1, expand, max_distance,
                                           [](int) { return true; });
}

template <class Expand>
int implicit_bfs_to(int n, const std::vector<int>& sources, int target, Expand expand,
                    int max_distance = std::numeric_limits<int>::max()) {
    return implicit_detail::layers<true>(n, sources, target, expand, max_distance,
                                           [](int) { return true; });
}

template <class Expand>
std::vector<int> implicit_zero_one_bfs(int n, const std::vector<int>& sources, Expand expand) {
    return implicit_detail::weighted<true, false, int>(n, sources, -1, expand, nullptr);
}

template <class Expand>
int implicit_zero_one_bfs_to(int n, const std::vector<int>& sources, int target,
                             Expand expand, std::vector<int>* path = nullptr) {
    return implicit_detail::weighted<true, true, int>(n, sources, target, expand, path);
}

template <class T = long long, class Expand>
std::vector<T> implicit_dijkstra(int n, const std::vector<int>& sources, Expand expand) {
    return implicit_detail::weighted<false, false, T>(n, sources, -1, expand, nullptr);
}

template <class T = long long, class Expand>
T implicit_dijkstra_to(int n, const std::vector<int>& sources, int target,
                       Expand expand, std::vector<int>* path = nullptr) {
    return implicit_detail::weighted<false, true, T>(n, sources, target, expand, path);
}

template <class State, class Expand>
std::map<State, int> sparse_bfs(const std::vector<State>& sources, Expand expand) {
    return implicit_detail::sparse<implicit_detail::Mode::Unit, false, int, State>(
        sources, nullptr, expand);
}

template <class State, class Expand>
int sparse_bfs_to(const std::vector<State>& sources, const State& target, Expand expand) {
    return implicit_detail::sparse<implicit_detail::Mode::Unit, true, int>(
        sources, &target, expand);
}

template <class State, class Expand>
std::map<State, int> sparse_zero_one_bfs(const std::vector<State>& sources, Expand expand) {
    return implicit_detail::sparse<implicit_detail::Mode::Binary, false, int, State>(
        sources, nullptr, expand);
}

template <class State, class Expand>
int sparse_zero_one_bfs_to(const std::vector<State>& sources, const State& target, Expand expand) {
    return implicit_detail::sparse<implicit_detail::Mode::Binary, true, int>(
        sources, &target, expand);
}

template <class State, class T = long long, class Expand>
std::map<State, T> sparse_dijkstra(const std::vector<State>& sources, Expand expand) {
    return implicit_detail::sparse<implicit_detail::Mode::Weighted, false, T, State>(
        sources, nullptr, expand);
}

template <class State, class T = long long, class Expand>
T sparse_dijkstra_to(const std::vector<State>& sources, const State& target, Expand expand) {
    return implicit_detail::sparse<implicit_detail::Mode::Weighted, true, T>(
        sources, &target, expand);
}

}  // namespace m1une::graph

#endif  // M1UNE_GRAPH_IMPLICIT_SHORTEST_PATH_HPP
