#define PROBLEM "https://judge.yosupo.jp/problem/rooted_tree_topological_order_with_minimum_inversions"

#include "../../../graph/tree/minimum_inversion_order.hpp"
#include "../../../graph/tree/zero_one_on_tree.hpp"
#include "../../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <random>
#include <vector>

using m1une::tree::minimum_inversion_order;

long long brute_force(const std::vector<int>& parent, const std::vector<int>& c,
                      const std::vector<int>& d) {
    const int n = int(parent.size());
    std::vector<long long> dp(1 << n, LLONG_MAX);
    dp[0] = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        if (dp[mask] == LLONG_MAX) continue;
        long long previous = 0;
        for (int v = 0; v < n; ++v) {
            if (mask >> v & 1) previous += d[v];
        }
        for (int v = 0; v < n; ++v) {
            if (mask >> v & 1) continue;
            if (parent[v] != -1 && !(mask >> parent[v] & 1)) continue;
            const int next = mask | (1 << v);
            dp[next] = std::min(dp[next], dp[mask] + previous * c[v]);
        }
    }
    return dp.back();
}

void check_order(const std::vector<int>& parent, const std::vector<int>& c,
                 const std::vector<int>& d, const m1une::tree::MinimumInversionOrder& result) {
    const int n = int(parent.size());
    assert(int(result.order.size()) == n);
    std::vector<bool> seen(n);
    long long previous = 0, cost = 0;
    for (int v : result.order) {
        assert(0 <= v && v < n && !seen[v]);
        assert(parent[v] == -1 || seen[parent[v]]);
        seen[v] = true;
        cost += previous * c[v];
        previous += d[v];
    }
    assert(cost == result.cost && cost == brute_force(parent, c, d));
}

void randomized_test() {
    auto empty = minimum_inversion_order(std::vector<int>{}, {}, {});
    assert(empty.cost == 0 && empty.order.empty());
    const long long x = LLONG_MAX;
    auto wide = minimum_inversion_order({-1, 0, 0}, {0LL, x - 1, 1LL}, {x - 2, 1LL, 1LL});
    assert(wide.cost == __int128_t(x - 2) * x + 1);
    assert(wide.order == std::vector<int>({0, 1, 2}));
    const std::vector<int> parent = {-1, 0, 0, 2, 2};
    const std::vector<int> zeros(5);
    check_order(parent, zeros, zeros, minimum_inversion_order(parent, zeros, zeros));
    std::mt19937 random(712367);
    for (int iteration = 0; iteration < 500; iteration++) {
        const int n = 1 + int(random() % 9);
        std::vector<int> permutation(n);
        for (int v = 0; v < n; v++) permutation[v] = v;
        std::shuffle(permutation.begin(), permutation.end(), random);

        std::vector<int> parent(n, -2);
        const int root = permutation[0];
        parent[root] = -1;
        m1une::graph::Graph<int> graph(n);
        for (int i = 1; i < n; i++) {
            const int v = permutation[i];
            const int p = permutation[random() % i];
            parent[v] = p;
            graph.add_edge(p, v);
        }

        std::vector<int> c(n), d(n);
        for (int i = 0; i < n; ++i) {
            c[i] = random() % 4;
            d[i] = random() % 4;
        }
        check_order(parent, c, d, minimum_inversion_order(parent, c, d));
        check_order(parent, c, d, minimum_inversion_order(graph, c, d, root));
        for (int i = 0; i < n; ++i) {
            d[i] = random() % 2;
            c[i] = 1 - d[i];
        }
        const long long expected = brute_force(parent, c, d);
        assert(m1une::tree::zero_one_on_tree(parent, d) == expected);
        assert(m1une::tree::zero_one_on_tree(graph, d, root) == expected);
    }
}

int main() {
    randomized_test();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n;
    in >> n;
    std::vector<int> parent(n, -1), c(n), d(n);
    for (int v = 1; v < n; ++v) in >> parent[v];
    in.read(c);
    in.read(d);
    auto [cost, order] = minimum_inversion_order(parent, c, d);
    out << cost << '\n';
    for (int i = 0; i < n; ++i) out << order[i] << (i + 1 == n ? '\n' : ' ');
}
