#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/problems/DSL_5_A"

#include "../../../algo/offline/stride_additions.hpp"
#include "../../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <random>
#include <vector>

using m1une::algo::StrideAddition;
using m1une::algo::stride_additions;

void check_strides() {
    const int lo = std::numeric_limits<int>::min();
    std::vector<StrideAddition<int>> extreme = {
        {0, 3, 1, lo}, {0, 3, 1, 1}, {3, 4, 1, 1}
    };
    assert(stride_additions(4, extreme) == std::vector<int>({lo + 1, lo + 1, lo + 1, 1}));
    std::mt19937 random(483);
    for (int t = 0; t < 600; ++t) {
        int n = random() % 100, q = random() % 160;
        std::vector<StrideAddition<long long>> updates;
        std::vector<long long> expected(n);
        for (int i = 0; i < q; ++i) {
            int l = random() % (n + 1), r = random() % (n + 1);
            if (l > r) std::swap(l, r);
            int step = 1 + random() % (t % 2 ? 4 : 150);
            if (i % 17 == 0) step = std::numeric_limits<int>::max();
            long long x = int(random() % 51) - 25;
            updates.push_back({l, r, step, x});
            for (long long j = l; j < r; j += step) expected[j] += x;
        }
        assert(stride_additions(n, updates) == expected);
    }
}

int main() {
    check_strides();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int q, n;
    in >> q >> n;
    std::vector<StrideAddition<int>> updates(q);
    for (auto& u : updates) {
        in >> u.left >> u.right;
        u.step = 1;
        u.value = 1;
    }
    auto a = stride_additions(n, updates);
    out.println(*std::max_element(a.begin(), a.end()));
}
