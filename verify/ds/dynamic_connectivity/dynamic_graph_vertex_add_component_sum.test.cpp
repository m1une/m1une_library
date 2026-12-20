#define PROBLEM "https://judge.yosupo.jp/problem/dynamic_graph_vertex_add_component_sum"

#include <algorithm>
#include <cassert>
#include <map>
#include <random>
#include <utility>
#include <vector>

#include "../../../ds/dynamic_connectivity/offline_dynamic_component_sum.hpp"
#include "../../../utilities/fast_io.hpp"

using Graph = m1une::ds::OfflineDynamicComponentSum<long long>;

void focused_tests() {
    assert(Graph().solve().empty());
    Graph split(3);
    int id = split.add_edge(0, 1);
    split.add_edge(1, 2);
    split.add_value(2, 8);
    split.add_value(0, -2);
    split.add_query(0);
    assert(split.solve().front() == 6);
    assert(split.erase_edge(id));
    assert(!split.erase_edge(id));
    split.add_query(0);
    split.add_query(1);
    const std::vector<long long> expected{6, -2, 8};
    assert(split.solve() == expected);
    assert(split.operation_count() == 8);

    std::mt19937 random(12);
    for (int trial = 0; trial < 70; ++trial) {
        int n = 1 + random() % 12;
        std::vector<long long> values(n);
        for (auto& x : values) x = int(random() % 21) - 10;
        Graph g(values);
        std::vector<std::pair<int, int>> edges;
        std::vector<int> active;
        std::vector<long long> answers;
        std::vector<std::vector<int>> adjacency(n, std::vector<int>(n));
        for (int t = 0; t < 180; ++t) {
            int u = random() % n, v = random() % n;
            int op = random() % 4;
            if (op == 0) {
                int edge = g.add_edge(u, v);
                assert(edge == int(edges.size()));
                edges.emplace_back(u, v);
                active.push_back(edge);
                ++adjacency[u][v];
                ++adjacency[v][u];
            } else if (op == 1 && !active.empty()) {
                std::swap(active[random() % active.size()], active.back());
                int edge = active.back();
                active.pop_back();
                auto [a, b] = edges[edge];
                --adjacency[a][b];
                --adjacency[b][a];
                assert(g.edge_alive(edge));
                bool erased = g.erase_edge(edge);
                assert(erased && !g.edge_alive(edge));
            } else if (op == 2) {
                int delta = int(random() % 101) - 50;
                values[u] += delta;
                g.add_value(u, delta);
            } else {
                int query = g.add_query(u);
                assert(query == int(answers.size()));
                std::vector<int> queue{u};
                std::vector<bool> seen(n);
                seen[u] = true;
                long long sum = 0;
                for (int i = 0; i < int(queue.size()); ++i) {
                    int x = queue[i];
                    sum += values[x];
                    for (int y = 0; y < n; ++y) {
                        if (!seen[y] && adjacency[x][y]) {
                            seen[y] = true;
                            queue.push_back(y);
                        }
                    }
                }
                answers.push_back(sum);
            }
            if (t % 59 == 0) assert(g.solve() == answers);
        }
        assert(g.solve() == answers);
        assert(g.solve() == answers);
    }
}

int main() {
    focused_tests();
    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;
    int n = 0, q = 0;
    input.read(n, q);
    std::vector<long long> values(n);
    input.read(values);
    Graph graph(std::move(values));
    std::map<std::pair<int, int>, int> active;
    while (q--) {
        int type = 0, u = 0;
        input.read(type, u);
        if (type <= 1) {
            int v = 0;
            input.read(v);
            if (v < u) std::swap(u, v);
            auto key = std::make_pair(u, v);
            if (type == 0) active[key] = graph.add_edge(u, v);
            else {
                graph.erase_edge(active.at(key));
                active.erase(key);
            }
        } else if (type == 2) {
            long long delta = 0;
            input.read(delta);
            graph.add_value(u, delta);
        } else {
            graph.add_query(u);
        }
    }
    for (long long answer : graph.solve()) output.println(answer);
}
