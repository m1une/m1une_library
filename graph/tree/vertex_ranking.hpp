#ifndef M1UNE_TREE_VERTEX_RANKING_HPP
#define M1UNE_TREE_VERTEX_RANKING_HPP 1

#include <algorithm>
#include <bit>
#include <cassert>
#include <limits>
#include <utility>
#include <vector>

#include "../graph.hpp"

namespace m1une::tree {

template <class T> struct Lca;

namespace vertex_ranking_detail {

// Root each component at its smallest vertex. Only a parent-before-child
// order is needed. In particular no recursion on the input tree is needed.
struct Forest {
    std::vector<int> parent, order;

    template <class T>
    explicit Forest(const graph::Graph<T>& g) : parent(g.size(), -2) {
        order.reserve(g.size());
        for (int root = 0; root < g.size(); ++root) {
            if (parent[root] != -2) continue;
            parent[root] = -1;
            int start = int(order.size());
            order.push_back(root);
            for (int i = start; i < int(order.size()); ++i) {
                int u = order[i];
                for (const auto& e : g[u]) {
                    if (!e.alive || e.to == parent[u]) continue;
                    if (parent[e.to] != -2) {
                        assert(false && "expected an undirected forest");
                        continue;
                    }
                    parent[e.to] = u;
                    order.push_back(e.to);
                }
            }
        }
    }

    std::vector<int> sizes() const {
        std::vector<int> size(parent.size(), 1);
        for (auto it = order.rbegin(); it != order.rend(); ++it) {
            if (parent[*it] >= 0) size[parent[*it]] += size[*it];
        }
        return size;
    }
};

inline std::vector<int> xor_labels(const std::vector<int>& parent, const std::vector<int>& sizes) {
    auto label = sizes;
    for (int v = 0; v < int(parent.size()); ++v) {
        if (parent[v] >= 0) label[parent[v]] ^= sizes[v];
    }
    return label;
}

// A set bit is a rank visible from above this subtree. A duplicate in
// different branches forces a higher rank. Pick the first unused rank
// above every duplicate, hiding all smaller ranks from the parent.
inline std::vector<int> minimum_ranks(const Forest& forest) {
    int n = int(forest.parent.size());
    std::vector<unsigned> seen(n), repeated(n);
    std::vector<int> rank(n);
    for (auto it = forest.order.rbegin(); it != forest.order.rend(); ++it) {
        int u = *it, p = forest.parent[u];
        unsigned low = (1u << std::bit_width(repeated[u])) - 1;
        unsigned visible = (seen[u] | low) + 1;
        rank[u] = std::countr_zero(visible);
        if (p >= 0) {
            repeated[p] |= seen[p] & visible;
            seen[p] |= visible;
        }
    }
    return rank;
}

}  // namespace vertex_ranking_detail

// For independent path counting, start at c and only enter vertices
// with label[v] < label[c]. Compare with c throughout the traversal.
template <class T>
std::vector<int> subtree_xor_labels(const graph::Graph<T>& g) {
    vertex_ranking_detail::Forest forest(g);
    return vertex_ranking_detail::xor_labels(forest.parent, forest.sizes());
}

// Every connected set has a unique maximum rank. Removing that vertex
// recursively gives a logarithmic-height forest, without a balance guarantee.
struct VertexRanking {
    enum class Mode { SubtreeXor, MinimumHeight };

    std::vector<int> rank, parent, depth, order, roots;

    VertexRanking() = default;

    template <class T>
    explicit VertexRanking(const graph::Graph<T>& g, Mode mode = Mode::SubtreeXor) {
        build(g, mode);
    }

    // Reuse a complete traversal, e.g. in an active vertex index.
    template <class T>
    explicit VertexRanking(const Lca<T>& tree) {
        assert(int(tree.order.size()) == tree.size());
        build_xor(tree.parent, tree.order, tree.subtree_size);
    }

    template <class T>
    void build(const graph::Graph<T>& g, Mode mode = Mode::SubtreeXor) {
        vertex_ranking_detail::Forest forest(g);
        if (mode == Mode::MinimumHeight) {
            rank = vertex_ranking_detail::minimum_ranks(forest);
            link(forest.parent, forest.order);
        } else {
            build_xor(forest.parent, forest.order, forest.sizes());
        }
    }

    int size() const { return int(rank.size()); }
    bool empty() const { return rank.empty(); }
    int root() const { return roots.empty() ? -1 : roots.front(); }
    int height() const { return _height; }

   private:
    int _height = 0;

    void build_xor(const std::vector<int>& p, const std::vector<int>& traversal,
                   const std::vector<int>& sizes) {
        rank = vertex_ranking_detail::xor_labels(p, sizes);
        for (int& x : rank) x = int(std::bit_width(unsigned(x))) - 1;
        link(p, traversal);
    }

    // Only the two endpoint-to-root chains change when an edge is added.
    // Their ranks strictly increase, so recursion is logarithmic. Each
    // comparison consumes a level of the smaller component maximum.
    int meld(int u, int v) {
        if (u < 0) return v;
        if (v < 0) return u;
        if (rank[u] > rank[v]) std::swap(u, v);
        assert(rank[u] < rank[v]);
        parent[u] = meld(parent[u], v);
        return u;
    }

    void link(const std::vector<int>& p, const std::vector<int>& traversal) {
        parent.assign(size(), -1);
        for (auto it = traversal.rbegin(); it != traversal.rend(); ++it) {
            int u = *it;
            if (p[u] >= 0) meld(p[u], u);
        }
        // Ranks can skip levels. Recover actual depths in descending rank order.
        constexpr int bits = std::numeric_limits<unsigned>::digits;
        int offset[bits] = {};
        for (int r : rank) ++offset[r];
        int start = 0;
        for (int r = bits - 1; r >= 0; --r) {
            int count = offset[r];
            offset[r] = start;
            start += count;
        }
        order.resize(size());
        for (int v = 0; v < size(); ++v) order[offset[rank[v]]++] = v;
        depth.resize(size());
        roots.clear();
        _height = 0;
        for (int v : order) {
            if (parent[v] < 0) roots.push_back(v);
            depth[v] = parent[v] < 0 ? 0 : depth[parent[v]] + 1;
            _height = std::max(_height, depth[v] + 1);
        }
    }
};

}  // namespace m1une::tree

#endif  // M1UNE_TREE_VERTEX_RANKING_HPP
