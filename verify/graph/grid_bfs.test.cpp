#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/problems/0558"

#include "../../graph/bfs.hpp"
#include "../../graph/grid.hpp"

#include <cassert>
#include <iostream>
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
        answer += grid.bfs4({stop[i - 1]}, passable)[stop[i]];
    }
    std::cout << answer << '\n';
}
