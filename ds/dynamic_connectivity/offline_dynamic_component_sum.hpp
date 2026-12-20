#ifndef M1UNE_OFFLINE_DYNAMIC_COMPONENT_SUM_HPP
#define M1UNE_OFFLINE_DYNAMIC_COMPONENT_SUM_HPP 1

#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

#include "offline_dynamic_connectivity.hpp"

namespace m1une {
namespace ds {

template <class T>
struct OfflineDynamicComponentSum : internal::OfflineEdgeTimeline {
   private:
    // A vertex increment is permanent. Update every ancestor in the union
    // forest so that later splits preserve both sides' current values.
    struct State {
        std::vector<int> parent;
        std::vector<T> sums;
        std::vector<std::pair<int, int>> history;

        explicit State(const std::vector<T>& values) : parent(values.size(), -1), sums(values) {}

        int leader(int v) const {
            while (parent[v] >= 0) v = parent[v];
            return v;
        }

        void add(int v, const T& delta) {
            for (; v >= 0; v = parent[v]) sums[v] += delta;
        }

        int snapshot() const { return int(history.size()); }

        void merge(int u, int v) {
            u = leader(u);
            v = leader(v);
            if (u == v) return;
            if (parent[u] > parent[v]) std::swap(u, v);
            history.emplace_back(v, parent[v]);
            parent[u] += parent[v];
            parent[v] = u;
            sums[u] += sums[v];
        }

        void rollback(int snapshot) {
            while (int(history.size()) > snapshot) {
                auto [v, old_size] = history.back();
                history.pop_back();
                const int u = parent[v];
                sums[u] -= sums[v];
                parent[u] -= old_size;
                parent[v] = old_size;
            }
        }
    };

    struct Update {
        int time;
        int vertex;
        T delta;
    };
    std::vector<T> _initial;
    std::vector<Update> _updates;
    std::vector<std::pair<int, int>> _queries;

   public:
    OfflineDynamicComponentSum() : OfflineDynamicComponentSum(0) {}

    explicit OfflineDynamicComponentSum(int n) : OfflineEdgeTimeline(n), _initial(n, T{}) {}

    explicit OfflineDynamicComponentSum(std::vector<T> values)
        : OfflineEdgeTimeline(int(values.size())), _initial(std::move(values)) {}

    int query_count() const { return int(_queries.size()); }

    void reserve_queries(int count) {
        assert(count >= 0);
        _queries.reserve(count);
    }

    void add_value(int v, const T& delta) {
        assert(0 <= v && v < _n);
        _updates.push_back(Update{_time++, v, delta});
    }

    int add_query(int v) {
        assert(0 <= v && v < _n);
        int id = query_count();
        _queries.emplace_back(_time++, v);
        return id;
    }

    std::vector<T> solve() const {
        if (_queries.empty()) return {};
        State state(_initial);
        std::vector<T> answer;
        answer.reserve(_queries.size());
        int update = 0, query = 0;
        traverse(state, [&](int time) {
            if (update < int(_updates.size()) && _updates[update].time == time) {
                const auto& change = _updates[update++];
                state.add(change.vertex, change.delta);
            } else if (query < query_count() && _queries[query].first == time) {
                answer.push_back(state.sums[state.leader(_queries[query++].second)]);
            }
        });
        return answer;
    }
};

}  // namespace ds
}  // namespace m1une

#endif  // M1UNE_OFFLINE_DYNAMIC_COMPONENT_SUM_HPP
