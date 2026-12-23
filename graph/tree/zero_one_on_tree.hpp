#ifndef M1UNE_TREE_ZERO_ONE_ON_TREE_HPP
#define M1UNE_TREE_ZERO_ONE_ON_TREE_HPP 1

#include <cassert>
#include <utility>
#include <vector>

#include "minimum_inversion_order.hpp"

namespace m1une::tree {

inline long long zero_one_on_tree(const std::vector<int>& parent,
                                  const std::vector<int>& value) {
    assert(value.size() == parent.size());
    auto result = internal::merge_inversion_groups<false>(parent, [&](int v) {
        assert(value[v] == 0 || value[v] == 1);
        return std::pair<int, int>{1 - value[v], value[v]};
    });
    return static_cast<long long>(result.cost);
}

template <class T>
long long zero_one_on_tree(const m1une::graph::Graph<T>& graph,
                           const std::vector<int>& value, int root = 0) {
    return zero_one_on_tree(internal::inversion_parents(graph, root), value);
}

}  // namespace m1une::tree

#endif  // M1UNE_TREE_ZERO_ONE_ON_TREE_HPP
