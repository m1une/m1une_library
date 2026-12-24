#define PROBLEM "https://judge.yosupo.jp/problem/cartesian_tree"

#include "../../../algo/sequence/monotone_stack.hpp"
#include "../../../utilities/fast_io.hpp"

#include <cassert>
#include <functional>
#include <random>
#include <vector>

using namespace m1une::algo;

void check_neighbors() {
    std::mt19937 rng(541);
    for (int trial = 0; trial < 500; ++trial) {
        int n = rng() % 80, k = 1 + rng() % 20;
        std::vector<int> a(n);
        for (int& x : a) x = int(rng() % k) - 10;
        auto check = [&](const auto& left, const auto& right, auto accept) {
            for (int i = 0; i < n; ++i) {
                int l = i - 1, r = i + 1;
                while (l >= 0 && !accept(a[l], a[i])) --l;
                while (r < n && !accept(a[r], a[i])) ++r;
                assert(left[i] == l && right[i] == r);
            }
        };
        check(previous_smaller(a), next_smaller(a), std::less<int>());
        check(previous_smaller_or_equal(a), next_smaller_or_equal(a), std::less_equal<int>());
        check(previous_greater(a), next_greater(a), std::greater<int>());
        check(previous_greater_or_equal(a), next_greater_or_equal(a), std::greater_equal<int>());

        const auto l = previous_smaller(a), r = next_smaller_or_equal(a);
        long long windows = 0;
        for (int i = 0; i < n; ++i) windows += (i - l[i]) * (r[i] - i);
        assert(windows == n * (n + 1) / 2);
    }
}

int main() {
    check_neighbors();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int n;
    in >> n;
    std::vector<int> a(n);
    in >> a;
    const auto left = previous_smaller(a), right = next_smaller(a);
    std::vector<int> parent(n);
    for (int i = 0; i < n; ++i) {
        int l = left[i], r = right[i];
        if (l == -1) parent[i] = r == n ? i : r;
        else if (r == n || a[l] > a[r]) parent[i] = l;
        else parent[i] = r;
    }
    out.println(parent);
}
