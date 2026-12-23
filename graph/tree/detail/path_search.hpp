#ifndef M1UNE_TREE_DETAIL_PATH_SEARCH_HPP
#define M1UNE_TREE_DETAIL_PATH_SEARCH_HPP 1

#include <cassert>
#include <utility>

namespace m1une::tree::internal {

// Both segment tree variants search whole chains, then descend in one chain.
template <bool EdgeValues, class Monoid, class Hld, class Tree, class F, class Read>
std::pair<int, int> search_path(const Hld& hld, Tree& tree, int u, int v, F& f, Read read) {
    auto prefix = Monoid::id();
    assert(f(prefix));
    int length = 0, failure = -1;
    hld.for_each_path(u, v, [&](int l, int r, bool reversed) {
        if (failure != -1) return;
        auto next = Monoid::op(prefix, read(tree.prod(l, r), reversed));
        if (f(next)) {
            prefix = std::move(next);
            length += r - l;
            return;
        }
        // The predicate is monotone only along this path. Restrict even
        // speculative products to this chain segment.
        auto fits = [&](const auto& node) {
            return f(Monoid::op(prefix, read(node, reversed)));
        };
        const int pos = reversed ? tree.min_left(l, r, fits) - 1
                                 : tree.max_right(l, r, fits);
        length += reversed ? r - 1 - pos : pos - l;
        failure = hld.order[pos];
        if constexpr (EdgeValues) failure = hld.parent_edge[failure];
    }, EdgeValues);
    return {length, failure};
}

}  // namespace m1une::tree::internal

#endif  // M1UNE_TREE_DETAIL_PATH_SEARCH_HPP
