#ifndef M1UNE_TREE_LCA_HPP
#define M1UNE_TREE_LCA_HPP 1

#include <algorithm>
#include <array>
#include <cassert>
#include <limits>
#include <optional>
#include <utility>
#include <vector>

#include "../../ds/range_query/linear_rmq.hpp"
#include "../graph.hpp"
#include "detail/path_sum.hpp"

namespace m1une {
namespace tree {

template <class T = int>
struct Lca {
    using cost_type = T;
    using edge_type = m1une::graph::Edge<T>;

    int root;
    std::vector<int> parent;
    std::vector<int> parent_edge;
    std::vector<int> depth;
    std::vector<T> dist;
    std::vector<int> subtree_size;
    std::vector<int> tin;
    std::vector<int> tout;
    std::vector<int> order;
    std::vector<int> first;
    std::vector<int> euler;

   private:
    int _n;
    m1une::ds::LinearRMQ<int> _rmq;

    void check_vertex(int v) const {
        assert(0 <= v && v < _n);
        assert(first[v] != -1);
    }

    void build_tour(const m1une::graph::Graph<T>& g) {
        std::vector<int> it(_n, 0);
        std::vector<int> stack = {root};
        parent[root] = -1;

        int timer = 0;
        tin[root] = timer++;
        order.push_back(root);
        first[root] = 0;
        euler.push_back(root);

        while (!stack.empty()) {
            int v = stack.back();
            if (it[v] < int(g[v].size())) {
                const auto& e = g[v][it[v]++];
                if (!e.alive) continue;
                if (parent[e.to] != -2) continue;
                parent[e.to] = v;
                parent_edge[e.to] = e.id;
                depth[e.to] = depth[v] + 1;
                dist[e.to] = dist[v] + e.cost;
                tin[e.to] = timer++;
                order.push_back(e.to);
                first[e.to] = int(euler.size());
                euler.push_back(e.to);
                stack.push_back(e.to);
            } else {
                subtree_size[v]++;
                if (parent[v] != -1) subtree_size[parent[v]] += subtree_size[v];
                tout[v] = timer;
                stack.pop_back();
                if (!stack.empty()) euler.push_back(stack.back());
            }
        }
    }

   public:
    Lca() : root(-1), _n(0) {}
    explicit Lca(const m1une::graph::Graph<T>& g, int root_ = 0) {
        build(g, root_);
    }

    void build(const m1une::graph::Graph<T>& g, int root_ = 0) {
        _n = g.size();
        root = _n == 0 ? -1 : root_;
        parent.assign(_n, -2);
        parent_edge.assign(_n, -1);
        depth.assign(_n, 0);
        dist.assign(_n, T(0));
        subtree_size.assign(_n, 0);
        tin.assign(_n, -1);
        tout.assign(_n, -1);
        order.clear();
        order.reserve(_n);
        first.assign(_n, -1);
        euler.clear();
        assert(_n <= std::numeric_limits<int>::max() / 2);
        euler.reserve(std::max(0, 2 * _n - 1));
        _rmq = {};

        if (_n == 0) return;
        assert(0 <= root && root < _n);

        build_tour(g);
        std::vector<int> depths;
        depths.reserve(euler.size());
        for (int v : euler) depths.push_back(depth[v]);
        _rmq = m1une::ds::LinearRMQ<int>(std::move(depths));
    }

    int size() const {
        return _n;
    }

    bool empty() const {
        return _n == 0;
    }

    bool is_ancestor(int u, int v) const {
        check_vertex(u);
        check_vertex(v);
        return tin[u] <= tin[v] && tout[v] <= tout[u];
    }

    bool in_subtree(int v, int u) const {
        return is_ancestor(u, v);
    }

    int lca(int u, int v) const {
        check_vertex(u);
        check_vertex(v);
        int l = first[u], r = first[v];
        if (l > r) std::swap(l, r);
        return euler[_rmq.argmin(l, r + 1)];
    }

    int lca(int u, int v, int r) const {
        const int x = lca(u, v);
        if (!is_ancestor(x, r)) return x;
        // Two pairwise LCAs coincide. The third is the median of u, v, r.
        const int y = lca(u, r);
        return x == y ? lca(v, r) : y;
    }

    // Unique vertex common to the three pairwise paths.
    int median(int u, int v, int w) const {
        return lca(u, v, w);
    }

    int project(int u, int v, int x) const {
        return median(u, v, x);
    }

    bool on_path(int u, int v, int x) const {
        return project(u, v, x) == x;
    }

    int dist_to_path(int u, int v, int x) const {
        return dist_edges(x, project(u, v, x));
    }

    // Project the first path onto the second, in traversal order from a.
    std::optional<std::pair<int, int>> path_intersection(int a, int b, int c, int d) const {
        const int u = project(c, d, a), v = project(c, d, b);
        if (u == v && !on_path(a, b, u)) return std::nullopt;
        return std::pair{u, v};
    }

    bool is_ancestor(int u, int v, int r) const {
        return lca(u, v, r) == u;
    }

    bool in_subtree(int v, int u, int r) const {
        return is_ancestor(u, v, r);
    }

    int parent_with_root(int v, int r) const {
        if (!is_ancestor(v, r)) return parent[v];
        if (v == r) return -1;
        // The first minimum is the first return to v after entering r.
        // Its predecessor is the child of v on the path to r.
        const int last = first[v] + 2 * (subtree_size[v] - 1);
        return euler[_rmq.argmin(first[r], last + 1) - 1];
    }

    int subtree_size_with_root(int v, int r) const {
        const int p = parent_with_root(v, r);
        if (p == -1) return int(order.size());
        if (p == parent[v]) return subtree_size[v];
        return int(order.size()) - subtree_size[p];
    }

    std::array<std::pair<int, int>, 2> subtree_ranges(int v, int r) const {
        const int p = parent_with_root(v, r);
        const int n = int(order.size());
        if (p == -1) return {std::pair{0, n}, std::pair{n, n}};
        if (p == parent[v]) return {subtree_range(v), std::pair{n, n}};
        return {std::pair{0, tin[p]}, std::pair{tout[p], n}};
    }

    int dist_edges(int u, int v) const {
        int w = lca(u, v);
        return depth[u] + depth[v] - 2 * depth[w];
    }

    T dist_cost(int u, int v) const {
        int w = lca(u, v);
        return internal::path_sum(dist[u], dist[v], dist[w], dist[w]);
    }

    std::pair<int, int> subtree_range(int v) const {
        check_vertex(v);
        return {tin[v], tout[v]};
    }
};

}  // namespace tree
}  // namespace m1une

#endif  // M1UNE_TREE_LCA_HPP
