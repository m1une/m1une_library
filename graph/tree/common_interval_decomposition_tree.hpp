#ifndef M1UNE_TREE_COMMON_INTERVAL_DECOMPOSITION_TREE_HPP
#define M1UNE_TREE_COMMON_INTERVAL_DECOMPOSITION_TREE_HPP 1

#include <algorithm>
#include <cassert>
#include <numeric>
#include <utility>
#include <vector>

#include "../../acted_monoid/range_add_range_min.hpp"
#include "../../ds/range_query/linear_rmq.hpp"
#include "../../ds/segtree/lazy_segtree.hpp"

namespace m1une::tree {

// Strong intervals of a permutation, ordered by inclusion.
struct CommonIntervalDecompositionTree {
    enum class Kind { Leaf, Increasing, Decreasing, Prime };

    struct Node {
        int l, r;    // Positions [l, r).
        int lo, hi;  // Values [lo, hi).
        Kind kind;
        int parent = -1;
        std::vector<int> children = {};

        bool is_linear() const { return kind != Kind::Prime; }
    };

    int root = -1;
    std::vector<Node> nodes;
    std::vector<int> leaf;

    CommonIntervalDecompositionTree() = default;
    explicit CommonIntervalDecompositionTree(const std::vector<int>& p) {
        build(p);
    }

    int size() const { return int(nodes.size()); }
    bool empty() const { return nodes.empty(); }

    long long count_common_intervals() const {
        long long total = 0;
        for (const auto& node : nodes) {
            const long long k = node.children.size();
            total += k && node.is_linear() ? k * (k - 1) / 2 : 1;
        }
        return total;
    }

    // Emit an interval at its smallest enclosing strong node.
    template <class F>
    void for_each_common_interval(F f) const {
        for (const auto& node : nodes) {
            const auto& children = node.children;
            if (children.empty() || !node.is_linear()) {
                f(node.l, node.r);
                continue;
            }
            const int k = int(children.size());
            for (int i = 0; i < k; ++i) {
                for (int j = i + 1; j < k; ++j) {
                    f(nodes[children[i]].l, nodes[children[j]].r);
                }
            }
        }
    }

    void build(const std::vector<int>& p) {
        assert(p.size() <= (1u << 29));
        const int n = int(p.size());
        root = -1;
        nodes.clear();
        leaf.resize(n);
        if (n == 0) return;
        nodes.reserve(2 * n - 1);
        std::vector<int> starts(n);
        for (int x : p) {
            assert(0 <= x && x < n && !starts[x]);
            starts[x] = 1;
        }
        std::iota(starts.begin(), starts.end(), 0);
        using AddMin = m1une::acted_monoid::RangeAddRangeMin<int>;
        m1une::ds::LazySegtree<AddMin> score(std::move(starts));
        std::vector<int> maxima, minima, forest;
        for (int i = 0; i < n; ++i) {
            // For l <= i, score[l] = l + max(p[l..i]) - min(p[l..i]).
            // This is at least i, with equality exactly for common intervals.
            auto update = [&](std::vector<int>& stack, bool maximum) {
                while (!stack.empty() && (p[stack.back()] < p[i]) == maximum) {
                    const int j = stack.back();
                    stack.pop_back();
                    const int l = stack.empty() ? 0 : stack.back() + 1;
                    score.apply(l, j + 1, maximum ? p[i] - p[j] : p[j] - p[i]);
                }
                stack.push_back(i);
            };
            update(maxima, true);
            update(minima, false);
            int cur = leaf[i] = size();
            nodes.push_back({i, i + 1, p[i], p[i] + 1, Kind::Leaf});
            while (!forest.empty()) {
                const int prev = forest.back();
                Node& a = nodes[prev];
                const Node& b = nodes[cur];
                if (a.hi == b.lo || b.hi == a.lo) {
                    // Flatten consecutive joins of the same direction.
                    const Kind kind = a.hi == b.lo ? Kind::Increasing : Kind::Decreasing;
                    forest.pop_back();
                    const int lo = std::min(a.lo, b.lo), hi = std::max(a.hi, b.hi);
                    if (a.kind == kind) {
                        a.r = b.r;
                        a.lo = lo;
                        a.hi = hi;
                        a.children.push_back(cur);
                        nodes[cur].parent = prev;
                        cur = prev;
                    } else {
                        const int id = size();
                        nodes.push_back({a.l, b.r, lo, hi, kind, -1, {prev, cur}});
                        nodes[prev].parent = nodes[cur].parent = id;
                        cur = id;
                    }
                    continue;
                }

                // The shortest longer common suffix must take whole blocks.
                // A cut inside a block would give a shorter common suffix.
                const int l = score.min_left(b.l, [i](int x) { return x > i; }) - 1;
                if (l < 0) break;
                int first = int(forest.size());
                int lo = b.lo, hi = b.hi;
                while (first > 0 && nodes[forest[first - 1]].l >= l) {
                    const auto& child = nodes[forest[--first]];
                    lo = std::min(lo, child.lo);
                    hi = std::max(hi, child.hi);
                }
                assert(first < int(forest.size()) && nodes[forest[first]].l == l);
                const int id = size();
                nodes.push_back({l, i + 1, lo, hi, Kind::Prime});
                auto& children = nodes[id].children;
                children.reserve(forest.size() - first + 1);
                children.insert(children.end(), forest.begin() + first, forest.end());
                children.push_back(cur);
                for (int x : children) nodes[x].parent = id;
                forest.resize(first);
                cur = id;
            }
            forest.push_back(cur);
        }
        assert(forest.size() == 1);
        root = forest.front();
    }
};

// Independent snapshot. Gap i separates positions i and i + 1.
// The widest node owning a gap in [l, r - 1) is the LCA of the endpoint
// leaves. First and last ties identify the two outermost children touched.
class CommonIntervalIndex {
    int _n;
    std::vector<std::pair<int, int>> _bounds;
    m1une::ds::LinearRMQ<int> _first, _last;

   public:
    explicit CommonIntervalIndex(const CommonIntervalDecompositionTree& tree)
        : _n(int(tree.leaf.size())), _bounds(_n ? _n - 1 : 0) {
        std::vector<int> score(_bounds.size());
        for (const auto& node : tree.nodes) {
            const auto& ch = node.children;
            for (int i = 1; i < int(ch.size()); ++i) {
                const auto& a = tree.nodes[ch[i - 1]];
                const auto& b = tree.nodes[ch[i]];
                const int gap = a.r - 1;
                score[gap] = node.l - node.r;
                _bounds[gap] = node.is_linear() ? std::pair{a.l, b.r} : std::pair{node.l, node.r};
            }
        }
        _first = m1une::ds::LinearRMQ<int>(score);
        std::reverse(score.begin(), score.end());
        _last = m1une::ds::LinearRMQ<int>(std::move(score));
    }

    int size() const { return _n; }

    std::pair<int, int> min_common_interval(int l, int r) const {
        assert(0 <= l && l < r && r <= _n);
        if (r == l + 1) return {l, r};
        const int a = _first.argmin(l, r - 1);
        const int b = _n - 2 - _last.argmin(_n - r, _n - 1 - l);
        return {_bounds[a].first, _bounds[b].second};
    }

    bool is_common_interval(int l, int r) const {
        assert(0 <= l && l <= r && r <= _n);
        return l < r && min_common_interval(l, r) == std::pair{l, r};
    }
};

}  // namespace m1une::tree

#endif  // M1UNE_TREE_COMMON_INTERVAL_DECOMPOSITION_TREE_HPP
