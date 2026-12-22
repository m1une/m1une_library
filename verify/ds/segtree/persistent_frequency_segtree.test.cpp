#define PROBLEM "https://judge.yosupo.jp/problem/range_kth_smallest"

#include "../../../ds/segtree/persistent_frequency_segtree.hpp"
#include "../../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <vector>

using Tree = m1une::ds::PersistentFrequencySegtree;

void check() {
    Tree empty(0);
    assert(empty.size(0) == 0 && empty.range_freq(0, 0, 0, 0) == 0);
    std::mt19937 rng(42);
    for (int sigma : {1, 2, 3, 16, 37, 1000000000}) {
        Tree tree(sigma);
        std::vector<std::vector<int>> versions(1);
        for (int i = 1; i <= 500; ++i) {
            int p = rng() % i, x = rng() % sigma, count = 1 + rng() % 3;
            int v = tree.add(p, x, count);
            assert(v == i && tree.version_count() == i + 1);
            versions.push_back(versions[p]);
            auto& a = versions.back();
            a.insert(std::lower_bound(a.begin(), a.end(), x), count, x);
            assert(tree.size(p) == int(versions[p].size()));
            assert(tree.kth_smallest(p, v, count - 1) == x);
            int old = rng() % (i + 1);
            const auto& b = versions[old];
            assert(tree.size(old) == int(b.size()));
            for (int k = 0; k < int(b.size()); ++k) assert(tree.kth_smallest(0, old, k) == b[k]);
            int l = rng() % sigma, r = rng() % (sigma + 1);
            if (l > r) std::swap(l, r);
            auto freq = [&](const auto& values) {
                return std::lower_bound(values.begin(), values.end(), r) -
                       std::lower_bound(values.begin(), values.end(), l);
            };
            assert(tree.range_freq(old, v, l, r) == freq(a) - freq(b));
        }
    }
}

int main() {
    check();
    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;
    int n, q;
    if (!input.read(n, q)) return 0;
    std::vector<int> a(n);
    input.read(a);
    auto keys = a;
    std::sort(keys.begin(), keys.end());
    keys.erase(std::unique(keys.begin(), keys.end()), keys.end());
    for (int& x : a) x = int(std::lower_bound(keys.begin(), keys.end(), x) - keys.begin());
    Tree tree(int(keys.size()), a);
    while (q--) {
        int l, r, k;
        input.read(l, r, k);
        output.println(keys[tree.kth_smallest(l, r, k)]);
    }
}
