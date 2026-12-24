#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/problems/0558"

#include "../../graph/bfs.hpp"
#include "../../graph/grid.hpp"

#include <cassert>
#include <algorithm>
#include <iostream>
#include <optional>
#include <random>
#include <string>
#include <vector>

using m1une::graph::Grid;

void check_grid() {
    std::mt19937 rng(472);
    auto open = [](int, int) { return true; };
    assert(Grid(0, 3).bfs4({}, open).empty());
    for (int t = 0; t < 200; ++t) {
        Grid g(1 + rng() % 9, 1 + rng() % 8);
        std::vector<int> cells(g.size());
        for (int& x : cells) x = rng() % 3;
        auto passable = [&](int i, int j) { return cells[g.id(i, j)] != 0; };
        std::vector<int> sources, starts;
        for (int i = 0; i < t % 13; ++i) {
            int v = rng() % g.size();
            sources.push_back(v);
            if (cells[v]) starts.push_back(v);
        }
        for (bool eight : {false, true}) {
            auto graph = eight ? g.graph8(passable) : g.graph4(passable);
            auto expected = m1une::graph::bfs(graph, starts).dist;
            assert((eight ? g.bfs8(sources, passable) : g.bfs4(sources, passable)) == expected);
            int limit = rng() % 5;
            for (int& x : expected) if (x > limit) x = -1;
            auto actual = eight ? g.bfs8(sources, passable, limit) : g.bfs4(sources, passable, limit);
            assert(actual == expected);
            int target = rng() % g.size();
            int d = eight ? g.bfs8_to(sources, target, passable, limit)
                          : g.bfs4_to(sources, target, passable, limit);
            assert(d == actual[target]);
            auto path = eight ? g.restore_path8(actual, target) : g.restore_path4(actual, target);
            assert(int(path.size()) == d + 1);
            auto labels = eight ? g.components8(passable) : g.components4(passable);
            int count = 0;
            std::vector<int> ids(g.size(), -1);
            for (int v = 0; v < g.size(); ++v) {
                if (!cells[v] || ids[v] >= 0) continue;
                auto dist = m1une::graph::bfs(graph, v).dist;
                for (int u = 0; u < g.size(); ++u) if (dist[u] != -1) ids[u] = count;
                ++count;
            }
            assert(labels.count == count && labels.id == ids);

            auto can_move = [&](int i, int j, int x, int y) {
                return passable(x, y) && (2 * i + j + x + 3 * y + t) % 5 != 0;
            };
            for (int kind = 0; kind < 3; ++kind) {
                auto cost = [&](int i, int j, int x, int y) -> std::optional<int> {
                    if (!can_move(i, j, x, y)) return std::nullopt;
                    if (kind == 0) return 1;
                    return (i + 3 * j + x + y) % (kind == 1 ? 2 : 7);
                };
                m1une::graph::Graph<int> directed(g.size());
                for (int v = 0; v < g.size(); ++v) {
                    auto [i, j] = g.pos(v);
                    for (auto [x, y] : eight ? g.adj8(i, j) : g.adj4(i, j)) {
                        if (auto w = cost(i, j, x, y)) directed.add_directed_edge(v, g.id(x, y), *w);
                    }
                }
                auto ref = m1une::graph::dijkstra(directed, sources, -1).dist;
                if (kind == 0) {
                    actual = eight ? g.bfs8_if(sources, can_move) : g.bfs4_if(sources, can_move);
                    d = eight ? g.bfs8_to(sources, target, can_move) : g.bfs4_to(sources, target, can_move);
                    path = eight ? g.restore_path8(actual, target, can_move)
                                 : g.restore_path4(actual, target, can_move);
                } else if (kind == 1) {
                    actual = eight ? g.zero_one_bfs8(sources, cost) : g.zero_one_bfs4(sources, cost);
                    d = eight ? g.zero_one_bfs8_to(sources, target, cost, &path)
                              : g.zero_one_bfs4_to(sources, target, cost, &path);
                } else {
                    actual = eight ? g.dijkstra8<int>(sources, cost) : g.dijkstra4<int>(sources, cost);
                    d = eight ? g.dijkstra8_to<int>(sources, target, cost, &path)
                              : g.dijkstra4_to<int>(sources, target, cost, &path);
                }
                assert(actual == ref && d == ref[target]);
                assert(path.empty() == (d == -1));
                if (path.empty()) continue;
                assert(path.back() == target && int(path.size()) <= g.size());
                assert(std::find(sources.begin(), sources.end(), path.front()) != sources.end());
                int total = 0;
                for (int i = 1; i < int(path.size()); ++i) {
                    auto& edges = directed[path[i - 1]];
                    auto edge = std::find_if(edges.begin(), edges.end(), [&](auto e) {
                        return e.to == path[i];
                    });
                    assert(edge != edges.end());
                    total += edge->cost;
                }
                assert(total == d);
            }
        }
    }
}

int main() {
    check_grid();
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int h, w, n;
    std::cin >> h >> w >> n;
    Grid grid(h, w);
    std::vector<std::string> board(h);
    std::vector<int> stop(n + 1);
    for (int i = 0; i < h; ++i) {
        std::cin >> board[i];
        for (int j = 0; j < w; ++j) {
            char c = board[i][j];
            if (c == 'S') stop[0] = grid.id(i, j);
            if ('1' <= c && c <= '9') stop[c - '0'] = grid.id(i, j);
        }
    }
    int answer = 0;
    auto passable = [&](int i, int j) { return board[i][j] != 'X'; };
    for (int i = 1; i <= n; ++i) {
        answer += grid.bfs4_to({stop[i - 1]}, stop[i], passable);
    }
    std::cout << answer << '\n';
}
