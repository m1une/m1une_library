#define PROBLEM "https://judge.yosupo.jp/problem/common_interval_decomposition_tree"

#include "../../../graph/tree/common_interval_decomposition_tree.hpp"
#include "../../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

using Tree = m1une::tree::CommonIntervalDecompositionTree;

void check(const std::vector<int>& p) {
    const int n = int(p.size());
    Tree tree(p);
    assert(tree.root >= 0 && tree.size() <= 2 * n - 1);
    std::vector<std::pair<int, int>> intervals;
    for (int l = 0; l < n; ++l) {
        int lo = n, hi = -1;
        for (int r = l; r < n; ++r) {
            lo = std::min(lo, p[r]);
            hi = std::max(hi, p[r]);
            if (hi - lo == r - l) intervals.emplace_back(l, r + 1);
        }
    }
    std::vector<std::pair<int, int>> strong, actual;
    for (auto [l, r] : intervals) {
        bool ok = true;
        for (auto [a, b] : intervals) {
            if ((a < l && l < b && b < r) || (l < a && a < r && r < b)) ok = false;
        }
        if (ok) strong.emplace_back(l, r);
    }
    for (int i = 0; i < tree.size(); ++i) {
        const auto& v = tree.nodes[i];
        actual.emplace_back(v.l, v.r);
        assert((v.parent == -1) == (tree.root == i));
        const auto [lo, hi] = std::minmax_element(p.begin() + v.l, p.begin() + v.r);
        assert(*lo == v.lo && *hi + 1 == v.hi);
        if (v.r - v.l == 1) {
            assert(v.kind == Tree::Kind::Leaf && v.children.empty() && tree.leaf[v.l] == i);
            continue;
        }
        int pos = v.l, last = -1;
        bool inc = true, dec = true;
        for (int x : v.children) {
            const auto& child = tree.nodes[x];
            assert(child.l == pos && child.parent == i);
            if (last != -1) {
                inc &= tree.nodes[last].hi == child.lo;
                dec &= tree.nodes[last].lo == child.hi;
            }
            last = x;
            pos = child.r;
        }
        assert(pos == v.r && v.children.size() >= 2);
        assert(v.kind == (inc ? Tree::Kind::Increasing : dec ? Tree::Kind::Decreasing : Tree::Kind::Prime));
    }
    std::sort(actual.begin(), actual.end());
    assert(actual == strong);
}

int main() {
    Tree empty;
    empty.build({0});
    empty.build({});
    assert(empty.empty() && empty.root == -1 && empty.leaf.empty());
    std::mt19937 rng(9124);
    for (int n = 1; n <= 16; ++n) {
        std::vector<int> p(n);
        std::iota(p.begin(), p.end(), 0);
        if (n <= 6) {
            do { check(p); } while (std::next_permutation(p.begin(), p.end()));
        } else {
            for (int k = 0; k < 60; ++k) {
                std::shuffle(p.begin(), p.end(), rng);
                check(p);
            }
        }
    }
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n;
    if (!in.read(n)) return 0;
    std::vector<int> p(n);
    in.read(p);
    Tree tree(p);
    out.println(tree.size());
    std::vector<std::pair<int, int>> stack;
    stack.emplace_back(tree.root, -1);
    int next = 0;
    while (!stack.empty()) {
        auto [id, parent] = stack.back();
        stack.pop_back();
        const auto& node = tree.nodes[id];
        out.println(parent, node.l, node.r - 1, node.is_linear() ? "linear" : "prime");
        for (auto it = node.children.rbegin(); it != node.children.rend(); ++it) {
            stack.emplace_back(*it, next);
        }
        ++next;
    }
}
