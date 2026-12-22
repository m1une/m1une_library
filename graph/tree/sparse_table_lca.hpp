#ifndef M1UNE_TREE_SPARSE_TABLE_LCA_HPP
#define M1UNE_TREE_SPARSE_TABLE_LCA_HPP 1

#include <limits>
#include <utility>
#include <vector>

#include "../../ds/range_query/sparse_table.hpp"
#include "detail/euler_lca.hpp"

namespace m1une::tree {

namespace internal {

struct SparseEulerIndex {
    struct RmqNode {
        int depth;
        int vertex;
    };

    struct RmqMonoid {
        using value_type = RmqNode;

        static value_type id() {
            return {std::numeric_limits<int>::max(), -1};
        }

        static value_type op(const value_type& a, const value_type& b) {
            if (a.depth != b.depth) return a.depth < b.depth ? a : b;
            return a.vertex < b.vertex ? a : b;
        }
    };

    m1une::ds::SparseTable<RmqMonoid> table;

    void build(const std::vector<int>& euler, const std::vector<int>& depth) {
        std::vector<RmqNode> rmq;
        rmq.reserve(euler.size());
        for (int v : euler) rmq.push_back({depth[v], v});
        table = m1une::ds::SparseTable<RmqMonoid>(std::move(rmq));
    }

    int query(const std::vector<int>&, int l, int r) const {
        return table.prod(l, r).vertex;
    }
};

}  // namespace internal

template <class T = int>
struct SparseTableLca : internal::EulerLca<T, internal::SparseEulerIndex> {
    SparseTableLca() = default;
    explicit SparseTableLca(const m1une::graph::Graph<T>& g, int root_ = 0)
        : internal::EulerLca<T, internal::SparseEulerIndex>(g, root_) {}
};

}  // namespace m1une::tree

#endif  // M1UNE_TREE_SPARSE_TABLE_LCA_HPP
