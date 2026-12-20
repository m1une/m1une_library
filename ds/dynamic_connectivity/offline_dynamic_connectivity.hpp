#ifndef M1UNE_OFFLINE_DYNAMIC_CONNECTIVITY_HPP
#define M1UNE_OFFLINE_DYNAMIC_CONNECTIVITY_HPP 1

#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

#include "../dsu/rollback_dsu.hpp"

namespace m1une {
namespace ds {

namespace internal {

// Shared edge lifetimes. Visit leaves chronologically so a state can retain
// vertex updates while rolling back only the temporary edge merges.
struct OfflineEdgeTimeline {
   private:
    struct Edge {
        int u;
        int v;
        int begin;
        int end;
        bool alive;
    };

    std::vector<Edge> _edges;

   protected:
    int _n;
    int _time = 0;

    explicit OfflineEdgeTimeline(int n) : _n(n) {
        assert(n >= 0);
    }

    template <class State, class Visit>
    void traverse(State& state, Visit visit) const {
        int base = 1;
        while (base < _time) base *= 2;
        // Store edge IDs contiguously by segment-tree node.
        auto distribute = [&](auto append) {
            for (int id = 0; id < edge_count(); ++id) {
                const auto& edge = _edges[id];
                if (edge.u == edge.v) continue;
                int left = base + edge.begin;
                int right = base + (edge.alive ? _time : edge.end);
                while (left < right) {
                    if (left & 1) append(left++, id);
                    if (right & 1) append(--right, id);
                    left /= 2;
                    right /= 2;
                }
            }
        };
        std::vector<int> offset(2 * base + 1);
        distribute([&](int node, int) { ++offset[node + 1]; });
        for (int i = 1; i <= 2 * base; ++i) offset[i] += offset[i - 1];
        std::vector<int> ids(offset.back());
        {
            auto cursor = offset;
            distribute([&](int node, int id) { ids[cursor[node]++] = id; });
        }
        auto dfs = [&](auto&& self, int node) -> void {
            const int snapshot = state.snapshot();
            for (int i = offset[node]; i < offset[node + 1]; ++i) {
                const Edge& edge = _edges[ids[i]];
                state.merge(edge.u, edge.v);
            }
            if (node < base) {
                self(self, 2 * node);
                self(self, 2 * node + 1);
            } else if (node - base < _time) {
                visit(node - base);
            }
            state.rollback(snapshot);
        };
        dfs(dfs, 1);
    }

   public:
    int size() const {
        return _n;
    }

    int edge_count() const {
        return int(_edges.size());
    }

    int operation_count() const {
        return _time;
    }

    void reserve_edges(int count) {
        assert(0 <= count);
        _edges.reserve(count);
    }

    bool edge_alive(int edge_id) const {
        assert(0 <= edge_id && edge_id < int(_edges.size()));
        return _edges[edge_id].alive;
    }

    int add_edge(int u, int v) {
        assert(0 <= u && u < _n);
        assert(0 <= v && v < _n);
        int edge_id = int(_edges.size());
        _edges.push_back(Edge{u, v, _time, -1, true});
        _time++;
        return edge_id;
    }

    bool erase_edge(int edge_id) {
        assert(0 <= edge_id && edge_id < int(_edges.size()));
        Edge& edge = _edges[edge_id];
        if (!edge.alive) return false;
        edge.end = _time;
        edge.alive = false;
        _time++;
        return true;
    }
};

}  // namespace internal

struct OfflineDynamicConnectivity : internal::OfflineEdgeTimeline {
   private:
    struct Query {
        int u;
        int v;
        int time;
    };

    std::vector<Query> _queries;

   public:
    OfflineDynamicConnectivity() : OfflineDynamicConnectivity(0) {}

    explicit OfflineDynamicConnectivity(int n) : OfflineEdgeTimeline(n) {}

    int query_count() const {
        return int(_queries.size());
    }

    void reserve_queries(int count) {
        assert(0 <= count);
        _queries.reserve(count);
    }

    int add_query(int u, int v) {
        assert(0 <= u && u < _n);
        assert(0 <= v && v < _n);
        int query_id = int(_queries.size());
        _queries.push_back(Query{u, v, _time});
        _time++;
        return query_id;
    }

    std::vector<bool> solve() const {
        std::vector<bool> answer(_queries.size(), false);
        if (_queries.empty()) return answer;
        if (!edge_count()) {
            for (int i = 0; i < query_count(); ++i) answer[i] = _queries[i].u == _queries[i].v;
            return answer;
        }
        RollbackDsu dsu(_n);
        dsu.reserve_history(std::min(_n, edge_count()));
        int next = 0;
        traverse(dsu, [&](int time) {
            if (next < query_count() && _queries[next].time == time) {
                const auto& query = _queries[next];
                answer[next++] = dsu.same(query.u, query.v);
            }
        });
        return answer;
    }
};

}  // namespace ds
}  // namespace m1une

#endif  // M1UNE_OFFLINE_DYNAMIC_CONNECTIVITY_HPP
