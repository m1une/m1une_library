#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/problems/ITP2_1_C"

#include "../../../utilities/fast_io.hpp"

#include <bits/stdc++.h>
using namespace std;

#include "../../../ds/dynamic_array/dynamic_array.hpp"

// Count the values copied when appending small batches and recycling slots.
// This catches quadratic reallocations without a wall-clock threshold.
struct Tracked {
    static inline int copies = 0;
    Tracked() = default;
    Tracked(const Tracked&) { ++copies; }
    Tracked& operator=(const Tracked&) = default;
};

void test_reuse() {
    using Array = m1une::ds::DynamicArray<Tracked>;
    constexpr int n = 2048;
    Array a;
    std::vector<Tracked> one(1);
    for (int i = 0; i < n; ++i) a.append(one);
    assert(Tracked::copies < 32 * n);
    for (int i = 0; i < n; ++i) {
        a.pop_back();
        a.push_back(Tracked());
    }
    a.erase(0, n);
    a.append(std::vector<Tracked>(n));
    Tracked::copies = 0;
    Array copy = a;
    assert(copy.size() == n && Tracked::copies == n + 1);
}

int main() {
    test_reuse();
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    int cursor = 0;
    m1une::ds::DynamicArray<int> L;
    int q;
    fast_input >> q;
    while (q--) {
        int t;
        fast_input >> t;
        if (t == 0) {
            int x;
            fast_input >> x;
            L.insert(cursor, x);
        } else if (t == 1) {
            int d;
            fast_input >> d;
            cursor += d;
        } else {
            L.erase(cursor);
        }
    }
    vector<int> ans = L.to_vector();
    for (int x : ans) {
        fast_output << x << '\n';
    }
}
