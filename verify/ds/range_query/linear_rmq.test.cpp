#define PROBLEM "https://judge.yosupo.jp/problem/staticrmq"

#include "../../../ds/range_query/linear_rmq.hpp"
#include "../../../utilities/fast_io.hpp"

#include <cassert>
#include <limits>
#include <random>
#include <utility>
#include <vector>

using RMQ = m1une::ds::LinearRMQ<int>;

void check(const std::vector<int>& a) {
    RMQ rmq(a);
    assert(rmq.size() == int(a.size()) && rmq.empty() == a.empty());
    for (int l = 0; l < rmq.size(); ++l) {
        int best = l;
        for (int r = l + 1; r <= rmq.size(); ++r) {
            if (a[r - 1] < a[best]) best = r - 1;
            assert(rmq.argmin(l, r) == best);
            assert(rmq.prod(l, r) == a[best]);
        }
    }
}

int main() {
    assert(RMQ().empty());
    check({std::numeric_limits<int>::max(), std::numeric_limits<int>::min()});
    std::mt19937 rng(42);
    for (int n = 0; n <= 130; ++n) {
        std::vector<int> a(n);
        check(a);
        for (int i = 0; i < n; ++i) a[i] = i;
        check(a);
        for (int& x : a) x = -x;
        check(a);
        for (int& x : a) x = int(rng() % 11) - 5;
        check(a);
    }

    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;
    int n, q;
    if (!input.read(n, q)) return 0;
    std::vector<int> a(n);
    for (auto& x : a) input >> x;
    RMQ rmq(std::move(a));
    while (q--) {
        int l, r;
        input >> l >> r;
        output.println(rmq.prod(l, r));
    }
}
