#define PROBLEM "https://judge.yosupo.jp/problem/min_of_mod_of_linear"

#include "../../math/mod_of_linear.hpp"
#include "../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <climits>
#include <numeric>
#include <optional>
#include <random>
#include <utility>
#include <vector>

using namespace m1une::math;
using ll = long long;

void check(int n, ll m, ll a, ll b, ll l, ll r) {
    std::vector<ll> values;
    const ModOfLinear seq(n, m, a, b);
    assert(seq.size() == n && seq.modulus() == m);
    __int128_t sum = 0, selected = 0, index_sum = 0;
    std::vector<ll> distinct;
    int count = 0, first = -1, last = -1;
    for (int i = 0; i < n; ++i) {
        ll x = (__int128_t(i) * a + b) % m;
        if (x < 0) x += m;
        assert(seq[i] == x);
        values.push_back(x);
        sum += x;
        if (l <= x && x < r) {
            assert(seq.kth_index(l, r, count) == i);
            ++count;
            index_sum += i;
            if (std::find(distinct.begin(), distinct.end(), x) == distinct.end()) distinct.push_back(x);
            selected += x;
            if (first == -1) first = i;
            last = i;
        }
    }
    assert(seq.kth_index(l, r, count) == -1 && seq.kth_index(l, r, LLONG_MAX) == -1);
    assert(seq.distinct_count(l, r) == ll(distinct.size()));
    assert(count_distinct_mod_of_linear(n, m, a, b, l, r) == ll(distinct.size()));
    assert(seq.first(l, r) == first && seq.last(l, r) == last && seq.count(l, r) == count);
    const auto stats = seq.stats(l, r);
    assert(stats.sum == selected && stats.index_sum == index_sum && stats.count == count);
    assert(seq.sum() == sum && seq.sum(l, r) == selected);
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

void check_records(const ModOfLinear& seq, const std::vector<ll>& values, bool maxima) {
    const auto runs = maxima ? seq.prefix_maxima() : seq.prefix_minima();
    std::vector<std::pair<ll, ll>> expected, actual;
    __int128_t sum = 0;
    ll best = 0;
    for (ll i = 0; i < seq.size(); ++i) {
        if (!i || (maxima ? values[i] > best : values[i] < best)) {
            best = values[i];
            expected.emplace_back(i, best);
        }
        sum += best;
    }
    for (const auto& run : runs) {
        assert(1 <= run.count && run.count <= seq.size());
        for (ll i = 0; i < run.count; ++i) {
            actual.emplace_back(run.index + i * run.index_step, run.value + i * run.value_step);
        }
    }
    assert(actual == expected);
    assert((maxima ? seq.sum_prefix_max() : seq.sum_prefix_min()) == sum);
}

void check_sequence(int n, ll m, ll a, ll b) {
    const ModOfLinear seq(n, m, a, b);
    std::vector<ll> values;
    ll inversions = 0;
    for (int i = 0; i < n; ++i) {
        ll y = (__int128_t(a) * i + b) % m;
        if (y < 0) y += m;
        for (ll x : values) inversions += x > y;
        values.push_back(y);
    }
    assert(seq.inversion_count() == inversions);
    check_records(seq, values, false);
    check_records(seq, values, true);
    const auto minima = prefix_minima_mod_of_linear(n, m, a, b);
    const auto maxima = prefix_maxima_mod_of_linear(n, m, a, b);
    assert(minima.size() == seq.prefix_minima().size() && maxima.size() == seq.prefix_maxima().size());

    auto view = seq.slice(n / 3, n);
    assert(view.size() == n - n / 3 && seq.slice(n, n).size() == 0);
    for (int i = 0; i < view.size(); ++i) assert(view[i] == values[n / 3 + i]);
    if (n) {
        assert(view.argmin() == std::min_element(values.begin() + n / 3, values.end()) - (values.begin() + n / 3));
        assert(seq.argmin() == std::min_element(values.begin(), values.end()) - values.begin());
        assert(seq.argmax() == std::max_element(values.begin(), values.end()) - values.begin());
        assert(seq.min() == values[seq.argmin()] && seq.max() == values[seq.argmax()]);
    }

    std::vector<int> order(n);
    std::iota(order.begin(), order.end(), 0);
    std::stable_sort(order.begin(), order.end(), [&](int i, int j) { return values[i] < values[j]; });
    std::sort(values.begin(), values.end());
    for (int k = 0; k < n; ++k) {
        assert(seq.kth_smallest(k) == values[k] && seq.kth_largest(k) == values[n - k - 1]);
        assert(seq.kth_smallest_index(k) == order[k]);
    }
    auto check_at = [&](ll x) {
        const auto it = std::lower_bound(values.begin(), values.end(), x);
        std::optional<ll> prev, next;
        if (it != values.begin()) prev = *(it - 1);
        if (it != values.end()) next = *it;
        assert(seq.prev_value(x) == prev && seq.next_value(x) == next);
        if (x < m) assert(seq.frequency(x) == std::count(values.begin(), values.end(), x));
    };
    if (m < 30) {
        for (ll x = 0; x <= m; ++x) check_at(x);
    } else {
        for (ll x : {0LL, m / 2, m - 1, m}) check_at(x);
        for (ll x : values) check_at(x);
    }
    assert(seq.period() == m / std::gcd(a % m, m));
    const ll distinct = std::unique(values.begin(), values.end()) - values.begin();
    assert(seq.distinct_count() == distinct && count_distinct_mod_of_linear(n, m, a, b) == distinct);
}

void check_large(std::mt19937_64& rng) {
    for (int t = 0; t < 100; ++t) {
        const ll n = LLONG_MAX - ll(rng() % 1000);
        const ll m = t % 2 ? LLONG_MAX - ll(rng() % 1000) : ll(rng() % 100000) + 1;
        const ll a = ll(rng()), b = ll(rng());
        const ModOfLinear seq(n, m, a, b);
        const ModOfLinear rev(n, m, -(a % m), seq[n - 1]);
        const ll period = seq.period();
        const __int128_t ties = __int128_t(n / period) * (n - period + n % period) / 2;
        assert(seq.inversion_count() + rev.inversion_count() + ties == __int128_t(n) * (n - 1) / 2);

        ll l = rng() % m, r = rng() % m;
        if (l > r) std::swap(l, r);
        ++r;
        const auto stats = seq.stats(l, r);
        assert(stats.count == seq.count(l, r));
        assert(stats.index_sum + rev.stats(l, r).index_sum == __int128_t(n - 1) * stats.count);
        if (stats.count) {
            const ll k = rng() % stats.count;
            const ll pos = seq.kth_index(l, r, k);
            assert(0 <= pos && pos < n && l <= seq[pos] && seq[pos] < r);
            assert(seq.slice(0, pos).count(l, r) == k);
        }
        assert(seq.kth_index(l, r, stats.count) == -1);
        for (bool maxima : {false, true}) {
            const auto runs = maxima ? seq.prefix_maxima() : seq.prefix_minima();
            for (const auto& run : runs) {
                const ll i = run.index + (run.count - 1) * run.index_step;
                const ll x = run.value + (run.count - 1) * run.value_step;
                assert(seq[i] == x);
                const auto prefix = seq.slice(0, i + 1);
                assert((maxima ? prefix.argmax() : prefix.argmin()) == i);
            }
            const auto& last = runs.back();
            assert(last.index + (last.count - 1) * last.index_step == (maxima ? seq.argmax() : seq.argmin()));
        }
    }
}

void test_mod_of_linear() {
    for (int m = 1; m <= 7; ++m) {
        for (int a = 0; a < m; ++a) for (int b = 0; b < m; ++b) {
            for (int n = 0; n <= m + 2; ++n) {
                check_sequence(n, m, a, b);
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
        const ll a = ll(rng()), b = ll(rng());
        const int n = rng() % 23;
        check(n, m, a, b, l, r + 1);
        check_sequence(n, m, a, b);
    }
    check_large(rng);
    const ll m = LLONG_MAX;
    check_sequence(29, m, LLONG_MIN, LLONG_MIN);
    check_sequence(29, 1, LLONG_MIN, LLONG_MIN);
    check_sequence(50, 12, -8, 7);
    check(29, m, LLONG_MIN, LLONG_MIN, 0, m);
    check(10, m, 0, LLONG_MIN, m - 1, m);
    check(30, m - 1, LLONG_MIN, LLONG_MAX, 1, m - 2);
    // One full descending period. The unreduced arithmetic sum exceeds 128 bits.
    assert(sum_of_mod_of_linear(m, m, -1, -1) == __int128_t(m) * (m - 1) / 2);
    const ll k = m / 2;
    assert(range_sum_mod_of_linear(m, m, -1, -1, k, m) == __int128_t(m - k) * (m - 1 + __int128_t(k)) / 2);
    assert(sum_k_smallest_mod_of_linear(m, m, -1, -1, k) == __int128_t(k) * (k - 1) / 2);
    assert(sum_k_largest_mod_of_linear(m, m, 0, -1, k) == __int128_t(k) * (m - 1));
    const ModOfLinear desc(m, m, -1, -1);
    const __int128_t triangle = __int128_t(m) * (m - 1) / 2;
    const auto mins = desc.prefix_minima();
    assert(mins.size() == 1 && mins[0].count == m && mins[0].value_step == -1);
    assert(desc.sum_prefix_min() == triangle && desc.sum_prefix_max() == 2 * triangle);
    assert(desc.inversion_count() == triangle && desc.distinct_count() == m);
    assert(desc.stats(k, m).index_sum == __int128_t(m - k) * (m - k - 1) / 2);
    assert(desc.kth_index(1, m, m - 2) == m - 2 && desc.kth_index(1, m, m - 1) == -1);
    assert(desc.kth_smallest_index(k) == m - 1 - k && desc.frequency(0) == 1);
    assert(desc.slice(m - 2, m).sum() == 1);
    assert(desc.prev_value(m) == m - 1 && desc.next_value(m - 1) == m - 1);
    assert(desc.sum_k_smallest(k) + desc.sum_k_largest(m - k) == triangle);
    const ModOfLinear asc(m, m, 1, 0);
    assert(asc.inversion_count() == 0 && asc.sum_prefix_max() == triangle);
    assert(asc.prefix_maxima().size() == 1 && asc.prefix_maxima()[0].count == m);
    const ModOfLinear constant(m, m, 0, -1);
    assert(constant.period() == 1 && constant.frequency(m - 1) == m);
    assert(constant.kth_index(m - 1, m, m - 1) == m - 1);
    assert(constant.kth_smallest_index(m - 1) == m - 1);
    assert(constant.sum_prefix_min() == 2 * triangle && constant.inversion_count() == 0);
    assert(ModOfLinear(m, 2, 1, 0).inversion_count() == __int128_t(k) * (k + 1) / 2);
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
        const ModOfLinear seq(n, m, a, b);
        const auto last = seq.prefix_minima().back();
        assert(last.value + (last.count - 1) * last.value_step == seq.min());
        out << seq.min() << '\n';
    }
}
