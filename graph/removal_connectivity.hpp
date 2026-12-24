#ifndef M1UNE_GRAPH_REMOVAL_CONNECTIVITY_HPP
#define M1UNE_GRAPH_REMOVAL_CONNECTIVITY_HPP 1

#include <cassert>
#include <utility>
#include <vector>

#include "block_cut_tree.hpp"
#include "tree/lca.hpp"
#include "two_edge_connected_components.hpp"

namespace m1une::graph {

class VertexRemovalConnectivity {
    std::vector<int> node, cut;
    tree::Lca<> index;

    template <class T>
    static BlockCutTreeResult decompose(const Graph<T>& g) {
        // Only the block-cut decomposition requires a loop-free input.
        for (int u = 0; u < g.size(); ++u) {
            for (const auto& e : g[u]) if (e.alive && e.to == u) {
                Graph<> simple(g.size());
                for (int v = 0; v < g.size(); ++v) {
                    for (const auto& f : g[v]) {
                        if (f.alive && v < f.to) simple.add_edge(v, f.to);
                    }
                }
                return block_cut_tree(simple);
            }
        }
        return block_cut_tree(g);
    }

public:
    template <class T>
    explicit VertexRemovalConnectivity(const Graph<T>& g)
        : VertexRemovalConnectivity(decompose(g)) {}

    explicit VertexRemovalConnectivity(BlockCutTreeResult blocks)
        : node(std::move(blocks.node_of_vertex)), cut(std::move(blocks.node_of_articulation)) {
        // Attach one node of each tree to a virtual root. Paths between
        // different original components are exactly those with this LCA.
        int root = blocks.node_count();
        Graph<> forest(root + 1);
        std::vector<char> seen(root);
        std::vector<int> stack;
        for (int s = 0; s < root; ++s) {
            if (seen[s]) continue;
            forest.add_edge(root, s);
            seen[s] = true;
            stack.push_back(s);
            while (!stack.empty()) {
                int u = stack.back();
                stack.pop_back();
                for (int v : blocks.forest[u]) if (!seen[v]) {
                    seen[v] = true;
                    forest.add_edge(u, v);
                    stack.push_back(v);
                }
            }
        }
        blocks = BlockCutTreeResult();
        index.build(forest, root);
    }

    bool connected_without_vertex(int u, int v, int x) const {
        assert(0 <= u && u < int(node.size()));
        assert(0 <= v && v < int(node.size()));
        assert(0 <= x && x < int(node.size()));
        if (u == x || v == x) return false;
        int a = node[u], b = node[v];
        if (index.lca(a, b) == index.root) return false;
        return cut[x] == -1 || !index.on_path(a, b, cut[x]);
    }
};

class EdgeRemovalConnectivity {
    std::vector<int> node, child, root, tin, tout;

    bool contains(int x, int v) const {
        return tin[x] <= tin[v] && tin[v] < tout[x];
    }

public:
    template <class T>
    explicit EdgeRemovalConnectivity(const Graph<T>& g)
        : EdgeRemovalConnectivity(two_edge_connected_components(g)) {}

    explicit EdgeRemovalConnectivity(const TwoEdgeConnectedComponentsResult& blocks)
        : node(blocks.component_of_vertex), child(blocks.bridge.size(), -1),
          root(blocks.component_count(), -1), tin(root.size()), tout(root.size()) {
        std::vector<std::vector<std::pair<int, int>>> adj(root.size());
        for (auto [a, b, id] : blocks.bridge_forest_edges) {
            adj[a].emplace_back(b, id);
            adj[b].emplace_back(a, id);
        }
        std::vector<int> stack;
        int timer = 0;
        for (int s = 0; s < int(root.size()); ++s) {
            if (root[s] != -1) continue;
            root[s] = s;
            stack.push_back(s);
            while (!stack.empty()) {
                int u = stack.back();
                stack.pop_back();
                if (u < 0) {
                    tout[~u] = timer;
                    continue;
                }
                tin[u] = timer++;
                stack.push_back(~u);
                for (auto [v, id] : adj[u]) if (root[v] == -1) {
                    root[v] = s;
                    child[id] = v;
                    stack.push_back(v);
                }
            }
        }
    }

    bool connected_without_edge(int u, int v, int id) const {
        assert(0 <= u && u < int(node.size()));
        assert(0 <= v && v < int(node.size()));
        assert(0 <= id && id < int(child.size()));
        int a = node[u], b = node[v], x = child[id];
        if (root[a] != root[b]) return false;
        return x == -1 || contains(x, a) == contains(x, b);
    }
};

}  // namespace m1une::graph

#endif  // M1UNE_GRAPH_REMOVAL_CONNECTIVITY_HPP
