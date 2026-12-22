#ifndef M1UNE_DS_DETAIL_PERSISTENT_POINT_INDEX_HPP
#define M1UNE_DS_DETAIL_PERSISTENT_POINT_INDEX_HPP 1

#include <cassert>
#include <limits>

#include "../segtree/dynamic_segtree_common.hpp"

namespace m1une::ds::detail {

// Append-only path copying. Node 0 represents an untouched interval of zeros.
class PersistentPointIndex {
    struct Node {
        int left = 0, right = 0, value = 0;
    };
    DynamicNodeStorage<Node> nodes;

   public:
    PersistentPointIndex() { nodes.emplace_back(); }

    const Node& operator[](int id) const { return nodes[id]; }

    template <class Update, class Merge>
    int update(int root, int l, int r, int pos, Update leaf, Merge merge) {
        Node node = nodes[root];
        if (r - l == 1) {
            node.value = leaf(node.value);
        } else {
            const int mid = l + (r - l) / 2;
            if (pos < mid) node.left = update(node.left, l, mid, pos, leaf, merge);
            else node.right = update(node.right, mid, r, pos, leaf, merge);
            node.value = merge(nodes[node.left].value, nodes[node.right].value);
        }
        assert(nodes.size() < std::numeric_limits<int>::max());
        nodes.emplace_back(node);
        return int(nodes.size()) - 1;
    }
};

}  // namespace m1une::ds::detail

#endif  // M1UNE_DS_DETAIL_PERSISTENT_POINT_INDEX_HPP
