#define PROBLEM "https://judge.yosupo.jp/problem/min_of_mod_of_linear"

#include "../../math/mod_of_linear.hpp"
#include "../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <random>
#include <vector>

using namespace m1une::math;
using ll = long long;

void check(int n, ll m, ll a, ll b, ll l, ll r) {
    std::vector<ll> values;
    __int128_t sum = 0, selected = 0;
    int count = 0, first = -1, last = -1;
    for (int i = 0; i < n; ++i) {
        ll x = (__int128_t(i) * a + b) % m;
        if (x < 0) x += m;
        values.push_back(x);
        sum += x;
        if (l <= x && x < r) {
            ++count;
            selected += x;
            if (first == -1) first = i;
            last = i;
        }
    }
    assert(sum_of_mod_of_linear(n, m, a, b) == sum);
    assert(range_sum_mod_of_linear(n, m, a, b, l, r) == selected);
    assert(count_mod_of_linear(n, m, a, b, l, r) == count);
    assert(first_mod_of_linear(n, m, a, b, l, r) == first);
    assert(last_mod_of_linear(n, m, a, b, l, r) == last);
    assert(sum_k_smallest_mod_of_linear(n, m, a, b, 0) == 0);
    assert(sum_k_largest_mod_of_linear(n, m, a, b, n) == sum);
    if (!n) return;
    auto lo = std::min_element(values.begin(), values.end());
    auto hi = std::max_element(values.begin(), values.end());
    assert(min_of_mod_of_linear(n, m, a, b) == *lo);
    assert(max_of_mod_of_linear(n, m, a, b) == *hi);
    assert(argmin_of_mod_of_linear(n, m, a, b) == lo - values.begin());
    assert(argmax_of_mod_of_linear(n, m, a, b) == hi - values.begin());
    std::sort(values.begin(), values.end());
    __int128_t prefix = 0;
    for (int k = 0; k < n; ++k) {
        prefix += values[k];
        if ((l == 0 && r == m) || k == n / 2) {
            assert(sum_k_smallest_mod_of_linear(n, m, a, b, k + 1) == prefix);
            assert(sum_k_largest_mod_of_linear(n, m, a, b, n - k - 1) == sum - prefix);
        }
        assert(kth_smallest_mod_of_linear(n, m, a, b, k) == values[k]);
    }
}

void test_mod_of_linear() {
    for (int m = 1; m <= 7; ++m) {
        for (int a = 0; a < m; ++a) for (int b = 0; b < m; ++b) {
            for (int n = 0; n <= m + 2; ++n) {
                for (int l = 0; l <= m; ++l) for (int r = l; r <= m; ++r) {
                    check(n, m, a, b, l, r);
                }
            }
        }
    }
    std::mt19937_64 rng(213);
    for (int t = 0; t < 300; ++t) {
        const ll m = t % 2 ? ll(rng() % LLONG_MAX) + 1 : ll(rng() % 100 + 1);
        ll l = rng() % m, r = rng() % m;
        if (l > r) std::swap(l, r);
        check(rng() % 20, m, ll(rng()), ll(rng()), l, r + 1);
    }
    const ll m = LLONG_MAX;
    check(29, m, LLONG_MIN, LLONG_MIN, 0, m);
    check(10, m, 0, LLONG_MIN, m - 1, m);
    check(30, m - 1, LLONG_MIN, LLONG_MAX, 1, m - 2);
    // One full descending period. The unreduced arithmetic sum exceeds 128 bits.
    assert(sum_of_mod_of_linear(m, m, -1, -1) == __int128_t(m) * (m - 1) / 2);
    const ll k = m / 2;
    assert(range_sum_mod_of_linear(m, m, -1, -1, k, m) == __int128_t(m - k) * (m - 1 + __int128_t(k)) / 2);
    assert(sum_k_smallest_mod_of_linear(m, m, -1, -1, k) == __int128_t(k) * (k - 1) / 2);
    assert(sum_k_largest_mod_of_linear(m, m, 0, -1, k) == __int128_t(k) * (m - 1));
    assert(argmin_of_mod_of_linear(m, m, -1, -1) == m - 1);
    assert(first_mod_of_linear(m, m, -1, -1, 0, 2) == m - 2);
    assert(last_mod_of_linear(m, m, -1, -1, 0, 2) == m - 1);
    assert(count_mod_of_linear(m, m, -1, -1, 1, m) == m - 1);
    assert(kth_smallest_mod_of_linear(m, m, -1, -1, m - 1) == m - 1);
}

int main() {
    test_mod_of_linear();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int t;
    in >> t;
    while (t--) {
        ll n, m, a, b;
        in >> n >> m >> a >> b;
        out << min_of_mod_of_linear(n, m, a, b) << '\n';
    }
}
