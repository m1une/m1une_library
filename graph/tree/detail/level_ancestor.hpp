#ifndef M1UNE_TREE_DETAIL_LEVEL_ANCESTOR_HPP
#define M1UNE_TREE_DETAIL_LEVEL_ANCESTOR_HPP 1

#include <bit>
#include <vector>

namespace m1une::tree::internal {

// A longest-child decomposition with each chain extended upward by its
// own length. Roots have depth zero, even when their parent is on a cycle.
class AncestorLadders {
    std::vector<int> position, ladder;

   public:
    // Parents precede their children in order.
    void build(const std::vector<int>& order, const std::vector<int>& parent,
               const std::vector<int>& depth) {
        position.assign(parent.size(), 0);
        ladder.clear();
        ladder.reserve(2 * order.size());
        std::vector<int> child(parent.size(), -1);
        // Reuse position for the height until all longest children are known.
        for (auto it = order.rbegin(); it != order.rend(); ++it) {
            int v = *it;
            if (depth[v] == 0) continue;
            int p = parent[v];
            if (position[p] <= position[v]) {
                position[p] = position[v] + 1;
                child[p] = v;
            }
        }
        for (int leaf : order) {
            if (child[leaf] != -1) continue;
            int v = leaf;
            while (true) {
                position[v] = int(ladder.size());
                ladder.push_back(v);
                if (!depth[v] || child[parent[v]] != v) break;
                v = parent[v];
            }
            int length = depth[leaf] - depth[v] + 1;
            while (length-- && depth[v]) {
                v = parent[v];
                ladder.push_back(v);
            }
        }
    }

    // Requires 0 <= k <= depth[v]. The first jump lands at a vertex
    // of height >= 2^bit, so its ladder covers the whole remainder.
    int ancestor(const std::vector<std::vector<int>>& up, int v, int k) const {
        if (!k) return v;
        int bit = std::bit_width(unsigned(k)) - 1;
        int u = up[bit][v];
        return ladder[position[u] + (k - (1 << bit))];
    }
};

}  // namespace m1une::tree::internal

#endif  // M1UNE_TREE_DETAIL_LEVEL_ANCESTOR_HPP
