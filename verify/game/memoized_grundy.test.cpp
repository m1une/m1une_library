#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/problems/0401"

#include "../../game/grundy.hpp"

#include <array>
#include <cassert>
#include <iostream>
#include <random>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace {

using m1une::game::make_grundy;

void test_memoization() {
    int calls = 0;
    auto g = make_grundy<std::string>([&](std::string s, auto add) {
        ++calls;
        if (s.empty()) return;
        s.pop_back();
        add(s);
        add(s);
    });
    const auto& table = g.table();
    assert(table.empty());
    assert(g("abc") == 1);
    assert(table.size() == 4 && calls == 4);
    assert(table.at("") == 0 && table.at("ab") == 0);
    assert(g("abc") == 1 && g("ab") == 0 && calls == 4);
    assert(g("abd") == 1 && calls == 5);

    auto heaps = make_grundy<std::vector<int>>([](auto a, auto add) {
        for (int& heap : a) {
            int original = heap;
            for (heap = 0; heap < original; ++heap) add(a);
            heap = original;
        }
    });
    assert(heaps({2, 3, 4}) == (2 ^ 3 ^ 4));
    assert(heaps.table().size() == 3 * 4 * 5);
}

void test_large_mex() {
    auto g = make_grundy<int>([](int n, auto add) {
        if (n == 200) {
            add(128, 1);  // A large option alone leaves mex zero.
            return;
        }
        for (int i = n - 1; i >= 0; --i) add(i);
    });
    assert(g(200) == 0);
    for (int n = 0; n <= 128; ++n) assert(g(n) == n);
}

void test_split_games() {
    std::mt19937 random(206);
    for (int trial = 0; trial < 150; ++trial) {
        int n = 1 + random() % 12;
        std::vector<std::pair<int, int>> moves;
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j <= n; ++j) {
                if (random() % 3 == 0) moves.emplace_back(i, j);
            }
        }
        auto g = make_grundy<std::array<int, 2>>([&](auto state, auto add) {
            auto [l, r] = state;
            for (auto [i, j] : moves) {
                if (l <= i && j <= r) add({l, i}, {j, r});
            }
        });
        int root = g({0, n});
        std::vector<std::vector<int>> dp(n + 1, std::vector<int>(n + 1));
        for (int len = 0; len <= n; ++len) {
            for (int l = 0; l + len <= n; ++l) {
                int r = l + len;
                std::set<int> options;
                for (auto [i, j] : moves) {
                    if (l <= i && j <= r) options.insert(dp[l][i] ^ dp[j][r]);
                }
                while (options.count(dp[l][r])) ++dp[l][r];
                assert(g({l, r}) == dp[l][r]);
            }
        }
        assert(root == dp[0][n]);
    }
}

}  // namespace

int main() {
    test_memoization();
    test_large_mex();
    test_split_games();

    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    auto g = make_grundy<std::pair<int, int>>([](auto state, auto add) {
        auto [w, b] = state;
        if (w > 0) add({w - 1, b});
        for (int k = 1; k <= w && k <= b; ++k) add({w, b - k});
        if (b > 0) add({w + 1, b - 1});
    });
    int n;
    std::cin >> n;
    int sum = 0;
    for (int i = 0; i < n; ++i) {
        int w, b;
        std::cin >> w >> b;
        sum ^= g({w, b});
    }
    std::cout << (sum == 0 ? 1 : 0) << '\n';
}
