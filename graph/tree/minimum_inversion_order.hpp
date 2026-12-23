#ifndef M1UNE_TREE_MINIMUM_INVERSION_ORDER_HPP
#define M1UNE_TREE_MINIMUM_INVERSION_ORDER_HPP 1

#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <set>
#include <utility>
#include <vector>

#include "../graph.hpp"

namespace m1une::tree {

struct MinimumInversionOrder {
    __int128_t cost = 0;
    std::vector<int> order;
};

namespace internal {

// Only the parent relation matters here. Do not accumulate edge costs.
template <class T>
std::vector<int> inversion_parents(const m1une::graph::Graph<T>& graph, int root) {
    const int n = graph.size();
    if (n == 0) return {};
    assert(0 <= root && root < n);
    assert(int(graph.edges().size()) == n - 1);
    std::vector<int> parent(n, -2), stack = {root};
    parent[root] = -1;
    while (!stack.empty()) {
        const int v = stack.back();
        stack.pop_back();
        for (const auto& e : graph[v]) {
            if (!e.alive || parent[e.to] != -2) continue;
            parent[e.to] = v;
            stack.push_back(e.to);
        }
    }
    return parent;
}

template <bool Restore, class Weights>
MinimumInversionOrder merge_inversion_groups(const std::vector<int>& parent, Weights weights) {
    assert(parent.size() <= std::numeric_limits<int>::max());
    const int n = int(parent.size());
    if (n == 0) return {};
    int root = -1;
    std::vector<long long> c(n), d(n);
    std::vector<int> leader(n), tail, next;
    std::iota(leader.begin(), leader.end(), 0);
    if constexpr (Restore) {
        tail = leader;
        next.assign(n, -1);
    }

    // Put larger c/d first. All d=0 groups can go first, including (0,0).
    // Treating (0,0) as tied with every ratio would break strict ordering.
    auto before = [&](int u, int v) {
        if ((d[u] == 0) != (d[v] == 0)) return d[u] == 0;
        const __int128_t lhs = __int128_t(c[u]) * d[v];
        const __int128_t rhs = __int128_t(c[v]) * d[u];
        return lhs != rhs ? lhs > rhs : u < v;
    };
    std::set<int, decltype(before)> groups(before);
    for (int v = 0; v < n; ++v) {
        const auto [cv, dv] = weights(v);
        assert(0 <= cv && 0 <= dv);
        assert(cv <= std::numeric_limits<long long>::max());
        assert(dv <= std::numeric_limits<long long>::max());
        c[v] = cv;
        d[v] = dv;
        if (parent[v] == -1) {
            assert(root == -1);
            root = v;
        } else {
            assert(0 <= parent[v] && parent[v] < n && parent[v] != v);
            groups.insert(v);
        }
    }
    assert(root != -1);

    auto find = [&](int v) {
        while (leader[v] != v) {
            leader[v] = leader[leader[v]];
            v = leader[v];
        }
        return v;
    };
    MinimumInversionOrder result;
    while (!groups.empty()) {
        const int v = *groups.begin();
        groups.erase(groups.begin());
        const int p = find(parent[v]);
        assert(p != v);
        // Remove p before changing the ratio used by the set comparator.
        if (p != root) groups.erase(p);
        result.cost += __int128_t(d[p]) * c[v];
        assert(c[p] <= std::numeric_limits<long long>::max() - c[v]);
        assert(d[p] <= std::numeric_limits<long long>::max() - d[v]);
        c[p] += c[v];
        d[p] += d[v];
        leader[v] = p;
        if constexpr (Restore) {
            next[tail[p]] = v;
            tail[p] = tail[v];
        }
        if (p != root) groups.insert(p);
    }
    if constexpr (Restore) {
        result.order.reserve(n);
        for (int v = root; v != -1; v = next[v]) result.order.push_back(v);
    }
    return result;
}

}  // namespace internal

// Minimize sum_{i<j} d[order[i]] * c[order[j]] with parents before children.
template <class Weight = long long>
MinimumInversionOrder minimum_inversion_order(
    const std::vector<int>& parent, const std::vector<Weight>& c, const std::vector<Weight>& d
) {
    static_assert(std::numeric_limits<Weight>::is_integer);
    assert(c.size() == parent.size() && d.size() == parent.size());
    return internal::merge_inversion_groups<true>(parent, [&](int v) {
        return std::pair<Weight, Weight>{c[v], d[v]};
    });
}

template <class T, class Weight = long long>
MinimumInversionOrder minimum_inversion_order(
    const m1une::graph::Graph<T>& graph, const std::vector<Weight>& c,
    const std::vector<Weight>& d, int root = 0
) {
    return minimum_inversion_order(internal::inversion_parents(graph, root), c, d);
}

}  // namespace m1une::tree

#endif  // M1UNE_TREE_MINIMUM_INVERSION_ORDER_HPP
