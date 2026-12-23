#ifndef M1UNE_GRAPH_KRUSKAL_RECONSTRUCTION_TREE_HPP
#define M1UNE_GRAPH_KRUSKAL_RECONSTRUCTION_TREE_HPP 1

#include <algorithm>
#include <cassert>
#include <limits>
#include <numeric>
#include <optional>
#include <utility>
#include <vector>

#include "../ds/dsu/dsu.hpp"
#include "../ds/range_query/linear_rmq.hpp"
#include "graph.hpp"

namespace m1une::graph {

// Leaves are original vertices. Merge i creates node n+i, even on ties.
template <class T = int>
class KruskalReconstructionTree {
   public:
    struct Merge {
        int left, right, edge_id;
        T weight;
    };

   private:
    std::vector<Merge> _merges;
    std::vector<int> _order, _position;
    m1une::ds::LinearRMQ<int> _boundaries;

    void build_order(const std::vector<int>& roots, const std::vector<int>& sizes) {
        const int n = size();
        const int nodes = n + int(_merges.size());
        std::vector<int> start(nodes);
        int next = 0;
        for (int root : roots) {
            start[root] = next;
            next += sizes[root];
        }
        // A split between consecutive leaves is labelled by their merge.
        // Negate IDs for range minima. Separate roots have no finite merge.
        std::vector<int> boundaries(n ? n - 1 : 0, -nodes);
        for (int i = nodes - 1; i >= n; --i) {
            const auto& merge = _merges[i - n];
            start[merge.left] = start[i];
            start[merge.right] = start[i] + sizes[merge.left];
            boundaries[start[merge.right] - 1] = -i;
        }
        for (int v = 0; v < n; ++v) {
            _position[v] = start[v];
            _order[start[v]] = v;
        }
        _boundaries = m1une::ds::LinearRMQ<int>(std::move(boundaries));
    }

   public:
    explicit KruskalReconstructionTree(const Graph<T>& graph)
        : _order(graph.size()), _position(graph.size()) {
        const int n = size();
        assert(n <= std::numeric_limits<int>::max() / 2);
        std::vector<int> sizes(n, 1), roots;
        sizes.reserve(2 * n);
        {
            auto edges = graph.edges();
            std::sort(edges.begin(), edges.end(), [](const auto& a, const auto& b) {
                return a.cost < b.cost;
            });
            m1une::ds::Dsu dsu(n);
            std::vector<int> top(n);
            std::iota(top.begin(), top.end(), 0);
            _merges.reserve(std::min(n, int(edges.size())));
            for (const auto& e : edges) {
                dsu.merge(e.from, e.to, [&](int u, int v) {
                    _merges.push_back({top[u], top[v], e.id, e.cost});
                    sizes.push_back(sizes[top[u]] + sizes[top[v]]);
                    top[u] = int(sizes.size()) - 1;
                });
            }
            for (int v = 0; v < n; ++v) {
                if (dsu.leader(v) == v) roots.push_back(top[v]);
            }
        }
        build_order(roots, sizes);
    }

    int size() const { return int(_order.size()); }
    const std::vector<Merge>& merges() const { return _merges; }
    const std::vector<int>& order() const { return _order; }

    int position(int v) const {
        assert(0 <= v && v < size());
        return _position[v];
    }

    // The latest split between two leaves is their lowest common ancestor.
    int connection_node(int u, int v) const {
        int l = position(u), r = position(v);
        if (l == r) return u;
        if (l > r) std::swap(l, r);
        const int node = -_boundaries.prod(l, r);
        return node == size() + int(_merges.size()) ? -1 : node;
    }

    std::optional<T> connection_weight(int u, int v) const {
        const int node = connection_node(u, v);
        if (node < size()) return std::nullopt;
        return _merges[node - size()].weight;
    }

    bool connected(int u, int v, const T& limit) const {
        const int node = connection_node(u, v);
        return node >= 0 && (u == v || !(limit < _merges[node - size()].weight));
    }

    std::pair<int, int> component_range(int v, const T& limit) const {
        const int p = position(v);
        int l = 0, r = p;
        while (l < r) {
            const int mid = l + (r - l) / 2;
            if (connected(v, _order[mid], limit)) r = mid;
            else l = mid + 1;
        }
        const int first = l;
        l = p + 1;
        r = size();
        while (l < r) {
            const int mid = l + (r - l) / 2;
            if (connected(v, _order[mid], limit)) l = mid + 1;
            else r = mid;
        }
        return {first, l};
    }

    int component_size(int v, const T& limit) const {
        auto [l, r] = component_range(v, limit);
        return r - l;
    }
};

}  // namespace m1une::graph

#endif  // M1UNE_GRAPH_KRUSKAL_RECONSTRUCTION_TREE_HPP
