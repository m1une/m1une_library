#define PROBLEM "https://judge.yosupo.jp/problem/set_xor_min"

#include "../../../ds/binary_trie/persistent_binary_trie.hpp"
#include "../../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <vector>

namespace {

using Trie = m1une::ds::PersistentBinaryTrie<unsigned, 6>;

void check_versions() {
    Trie trie;
    std::vector<std::vector<unsigned>> versions(1);
    std::mt19937 rng(7781);
    for (int i = 1; i <= 3500; ++i) {
        int from = rng() % i;
        auto values = versions[from];
        unsigned x = rng() % 64;
        if (!values.empty() && rng() % 2) x = values[rng() % values.size()];
        auto nodes = trie.node_count();
        int v;
        int op = rng() % 6;
        if (op <= 2) {
            int copies = 1 + rng() % 4;
            v = trie.insert(from, x, copies);
            values.insert(values.end(), copies, x);
            assert(trie.node_count() == nodes + 7);
            assert(trie.kth(from, v, copies - 1) == x);
        } else if (op == 3) {
            v = trie.xor_all(from, x);
            for (auto& a : values) a ^= x;
            assert(trie.root(v) == trie.root(from));
            assert(trie.xor_mask(v) == (trie.xor_mask(from) ^ x));
            assert(trie.node_count() == nodes);
        } else {
            auto it = std::find(values.begin(), values.end(), x);
            v = op == 4 ? trie.erase(from, x) : trie.erase_all(from, x);
            if (it == values.end()) assert(trie.node_count() == nodes);
            else if (op == 4) values.erase(it);
            else std::erase(values, x);
        }
        assert(i == v && trie.version_count() == i + 1);
        std::sort(values.begin(), values.end());
        versions.push_back(values);
        nodes = trie.node_count();
        for (int id : {v, from, int(rng() % (i + 1))}) {
            const auto& a = versions[id];
            assert(trie.size(id) == int(a.size()) && trie.empty(id) == a.empty());
            assert(trie.node(trie.root(id)).count == trie.size(id));
            int count = int(std::count(a.begin(), a.end(), x));
            assert(trie.count(id, x) == count && trie.contains(id, x) == bool(count));
            assert(trie.node(trie.find(id, x)).count == count);
            unsigned mask = rng() % 64, lo = rng() % 65, hi = rng() % 65;
            if (lo > hi) std::swap(lo, hi);
            auto b = a;
            for (auto& y : b) y ^= mask;
            std::sort(b.begin(), b.end());
            auto less = [&](unsigned k) { return int(std::lower_bound(b.begin(), b.end(), k) - b.begin()); };
            assert(trie.count_less(id, 64) == int(a.size()));
            assert(trie.count_xor_less(id, mask, hi) == less(hi));
            assert(trie.count_xor_range(id, mask, lo, hi) == less(hi) - less(lo));
            if (a.empty()) continue;
            assert(trie.min(id) == a.front() && trie.max(id) == a.back());
            assert(trie.min_xor(id, mask) == b.front() && trie.max_xor(id, mask) == b.back());
            for (int k = 0; k < int(a.size()); ++k) {
                assert(trie.kth(id, k) == a[k]);
                assert(trie.kth_xor(id, k, mask) == b[k]);
            }
        }
        assert(trie.node_count() == nodes);
    }
}

void check_differences() {
    std::mt19937 rng(572);
    for (int trial = 0; trial < 100; ++trial) {
        unsigned mask = rng() % 64;
        Trie trie;
        int a = 0, b = trie.xor_all(0, mask);
        for (int j = 0; j < 20; ++j) {
            unsigned x = rng() % 64;
            a = trie.insert(a, x);
            b = trie.insert(b, x);
        }
        std::vector<unsigned> difference;
        for (int j = 0; j < 35; ++j) {
            unsigned x = rng() % 64;
            b = trie.insert(b, x);
            difference.push_back(x);
            unsigned y = rng() % 64, upper = rng() % 65;
            auto sorted = difference;
            for (auto& z : sorted) z ^= y;
            std::sort(sorted.begin(), sorted.end());
            assert(trie.min_xor(a, b, y) == sorted.front());
            assert(trie.max_xor(a, b, y) == sorted.back());
            int k = rng() % sorted.size();
            assert(trie.kth_xor(a, b, k, y) == sorted[k]);
            int less = int(std::lower_bound(sorted.begin(), sorted.end(), upper) - sorted.begin());
            assert(trie.count_xor_less(a, b, y, upper) == less);
            assert(trie.count_xor_range(b, a, y, upper, 64) == less - int(sorted.size()));
            assert(trie.count_less(a, b, 64) == int(sorted.size()));
        }
    }
    using U = std::uint64_t;
    constexpr U top = U(1) << 63, full = std::numeric_limits<U>::max();
    m1une::ds::PersistentBinaryTrie<U> trie(std::vector<U>{0, top, full, top});
    int v = trie.xor_all(4, full);
    assert(trie.kth(1, 4, 1) == top && trie.count(v, top - 1) == 2);
    assert(trie.count_less(v, full) == 3 && trie.max_xor(v, top) == full);
    int branch = trie.erase_all(v, top - 1);
    assert(trie.size(branch) == 2 && trie.count(4, top) == 2);
    assert(trie.empty(trie.erase_one(1, 0)));
}

}  // namespace

int main() {
    check_versions();
    check_differences();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    m1une::ds::PersistentBinaryTrie<unsigned, 30> trie;
    int q, v = 0;
    in >> q;
    while (q--) {
        int type;
        unsigned x;
        in >> type >> x;
        if (type == 0) {
            if (!trie.contains(v, x)) v = trie.insert(v, x);
        } else if (type == 1) {
            v = trie.erase(v, x);
        } else {
            out.println(trie.min_xor(v, x));
        }
    }
}
