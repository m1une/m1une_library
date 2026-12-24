#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/problems/DSL_3_C"

#include "../../../algo/sequence/subarray_sum_count.hpp"
#include <climits>
#include <iostream>
#include <random>

using m1une::algo::count_subarray_sums;

int main() {
    std::mt19937 rng(484);
    for (int t = 0; t < 800; ++t) {
        std::vector<int> a(rng() % 30);
        for (int& x : a) x = int(rng() % 10) - (t % 2 ? 5 : 0);
        int l = int(rng() % 60) - 30, r = l + rng() % 35;
        long long count = 0;
        for (int i = 0; i < int(a.size()); ++i) {
            int sum = 0;
            for (int j = i; j < int(a.size()); ++j) {
                sum += a[j];
                count += l <= sum && sum < r;
            }
        }
        assert(count_subarray_sums(a, l, r) == count);
    }
    std::vector<long long> a = {LLONG_MAX, LLONG_MAX, LLONG_MIN};
    assert(count_subarray_sums(a, LLONG_MAX, __int128_t(LLONG_MAX) + 1) == 2);
    assert(count_subarray_sums(a, -1, 0) == 1);
    assert(count_subarray_sums(std::vector<int>(100000), 0, 1) == 5000050000LL);
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    a.resize(n);
    for (auto& x : a) std::cin >> x;
    while (q--) {
        long long x;
        std::cin >> x;
        std::cout << count_subarray_sums(a, 0, x + 1) << '\n';
    }
}
