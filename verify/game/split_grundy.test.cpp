#define PROBLEM "https://yukicoder.me/problems/no/153"

#include "../../game/grundy.hpp"

#include <cassert>
#include <iostream>
#include <random>
#include <set>
#include <utility>
#include <vector>

namespace {

using m1une::game::make_grundy;

void test_split_options() {
    using State = std::pair<int, int>;
    auto g = make_grundy<State>([](auto state, auto add) {
        switch (state.first) {
            case 1: add.sum({}); break;
            case 2: add({1, 0}, {1, 0}, {0, 0}); break;
            case 3: add({1, 0}, {0, 0}, {0, 0}, {0, 0}); break;
            case 4: add.sum({State{1, 0}, State{1, 0}}); break;
        }
    });
    assert(g({0, 0}) == 0);
    assert(g({1, 0}) == 1);
    assert(g({2, 0}) == 1);
    assert(g({3, 0}) == 0);
    assert(g({4, 0}) == 1);
}

void test_random_splits() {
    std::mt19937 random(153);
    for (int trial = 0; trial < 100; ++trial) {
        constexpr int n = 20;
        std::vector<std::vector<std::vector<int>>> moves(n);
        std::vector<int> expected(n);
        for (int i = 1; i < n; ++i) {
            std::set<int> options;
            int count = random() % 10;
            for (int j = 0; j < count; ++j) {
                auto& parts = moves[i].emplace_back(random() % 9);
                int value = 0;
                for (int& x : parts) {
                    x = random() % i;
                    value ^= expected[x];
                }
                options.insert(value);
            }
            while (options.count(expected[i])) ++expected[i];
        }

        auto g = make_grundy<int>([&](int i, auto add) {
            for (const auto& p : moves[i]) {
                switch (p.size()) {
                    case 3: add(p[0], p[1], p[2]); break;
                    case 4: add(p[0], p[1], p[2], p[3]); break;
                    case 6: add(p[0], p[1], p[2], p[3], p[4], p[5]); break;
                    default: add.sum(p);
                }
            }
        });
        for (int i = n - 1; i >= 0; --i) assert(g(i) == expected[i]);
    }
}

}  // namespace

int main() {
    test_split_options();
    test_random_splits();

    int n;
    std::cin >> n;
    auto g = make_grundy<int>([](int x, auto add) {
        if (x >= 2) add(x / 2, (x + 1) / 2);
        if (x >= 3) add(x / 3, (x + 1) / 3, (x + 2) / 3);
    });
    std::cout << (g(n) ? 'A' : 'B') << '\n';
}
