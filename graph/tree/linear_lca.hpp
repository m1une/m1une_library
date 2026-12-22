#ifndef M1UNE_TREE_LINEAR_LCA_HPP
#define M1UNE_TREE_LINEAR_LCA_HPP 1

#include <utility>
#include <vector>

#include "../../ds/range_query/linear_rmq.hpp"
#include "detail/euler_lca.hpp"

namespace m1une::tree {

namespace internal {

struct LinearEulerIndex {
    m1une::ds::LinearRMQ<int> table;

    void build(const std::vector<int>& euler, const std::vector<int>& depth) {
        std::vector<int> depths;
        depths.reserve(euler.size());
        for (int v : euler) depths.push_back(depth[v]);
        table = m1une::ds::LinearRMQ<int>(std::move(depths));
    }

    int query(const std::vector<int>& euler, int l, int r) const {
        return euler[table.argmin(l, r)];
    }
};

}  // namespace internal

template <class T = int>
struct LinearLca : internal::EulerLca<T, internal::LinearEulerIndex> {
    LinearLca() = default;
    explicit LinearLca(const m1une::graph::Graph<T>& g, int root_ = 0)
        : internal::EulerLca<T, internal::LinearEulerIndex>(g, root_) {}
};

}  // namespace m1une::tree

#endif  // M1UNE_TREE_LINEAR_LCA_HPP
