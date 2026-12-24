#define PROBLEM "https://judge.yosupo.jp/problem/static_range_frequency"

#include <algorithm>
#include <cassert>
#include <random>
#include <string>
#include <vector>

#include "../../../algo/sequence/occurrence_index.hpp"
#include "../../../utilities/fast_io.hpp"

using m1une::algo::OccurrenceIndex;

struct Key {
    int value;
    bool operator<(const Key& other) const { return value < other.value; }
};

void check_positions() {
    std::string s = "abaca";
    OccurrenceIndex text(s);
    s.clear();
    assert(text.positions('a')[2] == 4);
    assert(text.positions(1, 4, 'a').front() == 2);
    assert(text.prev(2, 'a') == 0 && text.next(2, 'a') == 2);
    assert(text.prev(0, 'x') == -1 && text.next(5, 'x') == 5);
    OccurrenceIndex keys(std::vector<Key>{Key{2}, Key{0}, Key{2}});
    assert(keys.count(0, 3, Key{2}) == 2);
    std::mt19937 rng(2293);
    for (int n = 0; n <= 60; ++n) {
        std::vector<long long> a(n);
        for (auto& x : a) x = int(rng() % 7) - 3;
        OccurrenceIndex index(a);
        assert(index.size() == n);
        for (int t = 0; t < 90; ++t) {
            int l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r) std::swap(l, r);
            int x = int(rng() % 9) - 4;
            std::vector<int> expected;
            int next = n, prev = -1;
            for (int i = 0; i < n; ++i) {
                if (a[i] != x) continue;
                if (l <= i) next = std::min(next, i);
                if (i < r) prev = i;
                if (l <= i && i < r) expected.push_back(i);
            }
            auto p = index.positions(l, r, x);
            assert(std::equal(p.begin(), p.end(), expected.begin(), expected.end()));
            assert(index.count(l, r, x) == int(expected.size()));
            assert(index.next(l, x) == next && index.prev(r, x) == prev);
        }
    }
}

int main() {
    check_positions();
    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;
    int n, q;
    input >> n >> q;
    std::vector<int> a(n);
    for (int& x : a) input >> x;
    OccurrenceIndex index(a);
    while (q--) {
        int l, r, x;
        input >> l >> r >> x;
        output << index.count(l, r, x) << '\n';
    }
}
