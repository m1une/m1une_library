#ifndef M1UNE_DS_OFFLINE_DYNAMIC_BIPARTITENESS_HPP
#define M1UNE_DS_OFFLINE_DYNAMIC_BIPARTITENESS_HPP 1

#include <cassert>
#include <utility>
#include <vector>

#include "../../monoid/xor.hpp"
#include "../dsu/rollback_potentialized_dsu.hpp"
#include "offline_dynamic_connectivity.hpp"

namespace m1une::ds {

struct OfflineDynamicBipartiteness : internal::OfflineEdgeTimeline {
   private:
    struct State {
        RollbackPotentializedDsu<m1une::monoid::Xor<int>> parity;
        bool valid = true;

        explicit State(int n) : parity(n) {}

        std::pair<int, bool> snapshot() { return {parity.snapshot(), valid}; }

        void merge(int u, int v) {
            // Once a conflict appears, every descendant is also invalid.
            if (valid) valid = parity.merge(u, v, 1);
        }

        void rollback(std::pair<int, bool> mark) {
            parity.rollback(mark.first);
            valid = mark.second;
        }
    };
    std::vector<int> _queries;

   public:
    OfflineDynamicBipartiteness() : OfflineDynamicBipartiteness(0) {}
    explicit OfflineDynamicBipartiteness(int n) : OfflineEdgeTimeline(n) {}

    int query_count() const { return int(_queries.size()); }

    void reserve_queries(int count) {
        assert(count >= 0);
        _queries.reserve(count);
    }

    int add_query() {
        _queries.push_back(_time++);
        return query_count() - 1;
    }

    std::vector<bool> solve() const {
        std::vector<bool> answers;
        if (_queries.empty()) return answers;
        answers.reserve(_queries.size());
        State state(_n);
        traverse(state, [&](int time) {
            if (answers.size() < _queries.size() && _queries[answers.size()] == time) {
                answers.push_back(state.valid);
            }
        });
        return answers;
    }
};

}  // namespace m1une::ds

#endif  // M1UNE_DS_OFFLINE_DYNAMIC_BIPARTITENESS_HPP
