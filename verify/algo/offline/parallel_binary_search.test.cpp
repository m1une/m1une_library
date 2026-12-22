#define PROBLEM "https://judge.yosupo.jp/problem/range_kth_smallest"

#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include "../../../ds/range_query/fenwick_tree.hpp"
#include "../../../utilities/fast_io.hpp"
#include <vector>

#include "../../../algo/offline/parallel_binary_search.hpp"

void test_parallel_binary_search() {
    std::vector<int> add = {3, 1, 4};
    std::vector<int> need = {0, 3, 4, 8, 9};
    int current = 0;

    std::vector<int> answer = m1une::algo::parallel_binary_search(
        int(need.size()),
        int(add.size()),
        [&](int event) {
            current += add[event];
        },
        [&](int query) {
            return need[query] <= current;
        },
        [&]() {
            current = 0;
        }
    );

    std::vector<int> expected = {0, 1, 2, 3, 4};
    assert(answer == expected);
}

void test_randomized() {
    std::mt19937 rng(42);
    for (int n = 0; n < 100; ++n) {
        std::vector<int> target(rng() % 100);
        for (int& x : target) x = rng() % (n + 2);
        int applied = 0, previous = -1;
        auto answers = m1une::algo::parallel_binary_search(
            int(target.size()), n,
            [&](int i) {
                assert(i == applied);
                ++applied;
                previous = -1;
            },
            [&](int i) {
                assert(i > previous);
                previous = i;
                return applied >= target[i];
            },
            [&] { applied = 0; previous = -1; }
        );
        assert(answers == target);
    }

    int count = 0, total = 0;
    auto early = m1une::algo::parallel_binary_search(
        1, 10000, [&](int) { ++count; ++total; },
        [&](int) { return count >= 1; }, [&] { count = 0; }
    );
    assert(early[0] == 1 && total <= 10000);
}

int main() {
    test_parallel_binary_search();
    test_randomized();
    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;
    int n, q;
    input >> n >> q;
    std::vector<int> values(n), order(n);
    for (int& x : values) input >> x;
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int a, int b) { return values[a] < values[b]; });

    struct Query { int l, r, k; };
    std::vector<Query> queries(q);
    for (auto& query : queries) input >> query.l >> query.r >> query.k;

    // Insert positions by increasing value until the range contains k+1 items.
    m1une::ds::FenwickTree<int> tree;
    auto answers = m1une::algo::parallel_binary_search(
        q, n,
        [&](int i) { tree.add(order[i], 1); },
        [&](int i) {
            const auto& query = queries[i];
            return tree.sum(query.l, query.r) > query.k;
        },
        [&] { tree = m1une::ds::FenwickTree<int>(n); }
    );
    for (int answer : answers) output << values[order[answer - 1]] << '\n';
}
