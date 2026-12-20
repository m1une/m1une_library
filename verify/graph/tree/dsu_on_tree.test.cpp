#define PROBLEM "https://judge.yosupo.jp/problem/vertex_add_subtree_sum"

#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <set>
#include <vector>

#include "../../../ds/range_query/fenwick_tree.hpp"
#include "../../../graph/graph.hpp"
#include "../../../graph/tree/dsu_on_tree.hpp"
#include "../../../utilities/fast_io.hpp"

namespace {

void check(
    const m1une::graph::Graph<int>& graph,
    const std::vector<int>& color,
    int root
) {
    int n = graph.size();
    m1une::tree::DsuOnTree<int> dsu(graph, root);
    assert(dsu.size() == n);
    assert(dsu.root == root);

    std::vector<int> frequency(12, 0);
    std::vector<int> answer(n, 0);
    std::vector<int> active(n, 0);
    int distinct = 0;

    dsu.run(
        [&](int vertex) {
            assert(active[vertex] == 0);
            active[vertex] = 1;
            if (frequency[color[vertex]]++ == 0) distinct++;
        },
        [&](int vertex) {
            assert(active[vertex] == 1);
            active[vertex] = 0;
            if (--frequency[color[vertex]] == 0) distinct--;
        },
        [&](int vertex) {
            answer[vertex] = distinct;
            for (int index = 0; index < n; ++index) {
                [[maybe_unused]] bool in_subtree =
                    dsu.tin[vertex] <= dsu.tin[index]
                    && dsu.tin[index] < dsu.tout[vertex];
                assert(bool(active[index]) == in_subtree);
            }
        }
    );

    assert(std::count(active.begin(), active.end(), 1) == n);

    // A bit per color supports insertion and a whole-state reset without
    // tracking how many vertices contributed each bit.
    unsigned mask = 0;
    int clears = 0, size = 0, answers = 0;
    dsu.run(
        [&](int v) {
            mask |= 1u << color[v];
            ++size;
        },
        [&]() {
            assert(size > 0);
            mask = 0;
            size = 0;
            ++clears;
        },
        [&](int v) {
            assert(size == dsu.subtree_size[v]);
            assert(std::popcount(mask) == answer[v]);
            ++answers;
        }
    );
    assert(size == n && answers == n && std::popcount(mask) == distinct);
    int light_edges = 0;
    for (int vertex = 0; vertex < n; ++vertex) {
        if (vertex != root && dsu.heavy_child[dsu.parent[vertex]] != vertex) ++light_edges;
        std::set<int> expected;
        for (
            int index = dsu.tin[vertex];
            index < dsu.tout[vertex];
            ++index
        ) {
            expected.insert(color[dsu.order[index]]);
        }
        assert(answer[vertex] == int(expected.size()));
        assert(dsu.tout[vertex] - dsu.tin[vertex] == dsu.subtree_size[vertex]);
        if (dsu.heavy_child[vertex] != -1) {
            for ([[maybe_unused]] int child : dsu.children[vertex]) {
                assert(
                    dsu.subtree_size[child]
                    <= dsu.subtree_size[dsu.heavy_child[vertex]]
                );
            }
        }
    }
    assert(clears == light_edges);
}

void test_empty() {
    m1une::graph::Graph<int> graph(0);
    m1une::tree::DsuOnTree<int> dsu(graph);
    assert(dsu.empty());
    dsu.run(
        [](int) { assert(false); },
        [](int) { assert(false); },
        [](int) { assert(false); }
    );
    dsu.run(
        [](int) { assert(false); },
        []() { assert(false); },
        [](int) { assert(false); }
    );
}

void test_ambiguous_reset() {
    m1une::graph::Graph<int> graph(3);
    graph.add_edge(0, 1);
    graph.add_edge(0, 2);
    m1une::tree::DsuOnTree dsu(graph);
    int removed = -1;
    dsu.run([](int) {}, [&](int v = -1) { removed = v; }, [](int) {});
    assert(removed == 2);
}

void test_randomized() {
    std::uint64_t state = 401;
    auto random = [&state]() {
        state ^= state << 7;
        state ^= state >> 9;
        return state;
    };

    for (int trial = 0; trial < 2500; ++trial) {
        int n = 1 + int(random() % 60);
        m1une::graph::Graph<int> graph(n);
        for (int vertex = 1; vertex < n; ++vertex) {
            graph.add_edge(vertex, int(random() % vertex));
        }
        std::vector<int> color(n);
        for (int& value : color) value = int(random() % 12);
        check(graph, color, int(random() % n));
    }
}

void test_long_path() {
    constexpr int n = 200000;
    m1une::graph::Graph<int> graph(n);
    for (int vertex = 1; vertex < n; ++vertex) {
        graph.add_edge(vertex - 1, vertex);
    }

    m1une::tree::DsuOnTree<int> dsu(graph);
    int count = 0;
    std::vector<int> answer(n);
    dsu.run(
        [&](int) { count++; },
        [&](int) { count--; },
        [&](int vertex) { answer[vertex] = count; }
    );
    assert(answer[0] == n);
    assert(answer[n - 1] == 1);
    count = 0;
    dsu.run(
        [&](int) { ++count; },
        []() { assert(false); },  // A path rooted at one end has no light edges.
        [&](int v) { assert(answer[v] == count); }
    );
    assert(count == n);
}

}  // namespace

int main() {
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    test_empty();
    test_ambiguous_reset();
    test_randomized();
    test_long_path();

    int n, q;
    fast_input >> n >> q;
    std::vector<long long> value(n), initial_sum(n);
    for (auto& x : value) fast_input >> x;
    m1une::graph::Graph<int> graph(n);
    for (int v = 1; v < n; ++v) {
        int parent;
        fast_input >> parent;
        graph.add_edge(parent, v);
    }

    // Compute the initial sums with DSU on tree. Keep later increments
    // separately in Euler order so that queries can be answered online.
    m1une::tree::DsuOnTree dsu(graph);
    long long sum = 0;
    dsu.run(
        [&](int v) { sum += value[v]; },
        [&]() { sum = 0; },
        [&](int v) { initial_sum[v] = sum; }
    );
    m1une::ds::FenwickTree<long long> increments(n);
    while (q--) {
        int type, v;
        fast_input >> type >> v;
        if (type == 0) {
            long long x;
            fast_input >> x;
            increments.add(dsu.tin[v], x);
        } else {
            auto [left, right] = dsu.subtree_range(v);
            fast_output << initial_sum[v] + increments.sum(left, right) << '\n';
        }
    }
}
