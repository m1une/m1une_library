#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"

#include "../../../ds/dynamic_array/dynamic_lazy_monoid_array.hpp"

#include <algorithm>
#include <cassert>
#include "../../../utilities/fast_io.hpp"
#include <numeric>
#include <random>
#include <string>
#include <utility>
#include <vector>

#include "../../../acted_monoid/range_linear_add_range_sum.hpp"

using AM = m1une::acted_monoid::RangeLinearAddRangeSum<long long>;
using Node = AM::value_type;
using Array = m1une::ds::DynamicLazyMonoidArray<AM>;

std::vector<long long> sums(std::vector<Node> a) {
    std::vector<long long> res;
    res.reserve(a.size());
    for (Node x : a) res.push_back(x.sum);
    return res;
}

long long sum_range(const std::vector<long long>& a, int l, int r) {
    return std::accumulate(a.begin() + l, a.begin() + r, 0LL);
}

void assert_all_ranges(Array& a, const std::vector<long long>& expected) {
    assert(sums(a.to_vector()) == expected);
    assert(a.all_prod().sum == sum_range(expected, 0, int(expected.size())));
    for (int l = 0; l <= int(expected.size()); l++) {
        for (int r = l; r <= int(expected.size()); r++) {
            assert(a.prod(l, r).sum == sum_range(expected, l, r));
        }
    }
}

// A non-commutative value operation checks the order of entire blocks.
struct ConcatShift {
    using value_type = std::string;
    using operator_type = int;
    static value_type id() { return {}; }
    static value_type op(const value_type& a, const value_type& b) { return a + b; }
    static int op_id() { return 0; }
    static int op_comp(int f, int g) { return (f + g) % 26; }
    static value_type mapping(int f, value_type x) {
        for (char& c : x) c = char('a' + (c - 'a' + f) % 26);
        return x;
    }
};

void test_block_boundaries() {
    std::string expected;
    std::vector<std::string> items;
    for (int i = 0; i < 129; ++i) {
        expected += char('a' + i % 26);
        items.emplace_back(1, expected.back());
    }
    m1une::ds::DynamicLazyMonoidArray<ConcatShift> a(items);
    a.apply(4, 120, 3);
    expected.replace(4, 116, ConcatShift::mapping(3, expected.substr(4, 116)));
    a.reverse(7, 126);
    std::reverse(expected.begin() + 7, expected.begin() + 126);
    assert(a.all_prod() == expected);
    a.append(a);
    expected += expected;
    a.erase(13, 231);
    expected.erase(13, 218);
    auto suffix = a.split_off(17);
    a.insert(8, suffix);
    expected = expected.substr(0, 8) + expected.substr(17) + expected.substr(8, 9);
    assert(a.all_prod() == expected);
    for (int l = 0; l <= a.size(); ++l) {
        for (int r = l; r <= a.size(); ++r) {
            assert(a.prod(l, r) == expected.substr(l, r - l));
        }
    }
}

void test_large_range_actions() {
    std::mt19937 rng(93);
    std::vector<long long> v(257);
    std::iota(v.begin(), v.end(), 0LL);
    Array a(v);
    for (int step = 0; step < 1200; ++step) {
        int l = int(rng() % (v.size() + 1)), r = int(rng() % (v.size() + 1));
        if (l > r) std::swap(l, r);
        if (step % 5 == 0) {
            a.erase(l, r);
            v.erase(v.begin() + l, v.begin() + r);
            int pos = int(rng() % (v.size() + 1));
            a.insert(pos, std::vector<Node>(r - l, AM::make(step)));
            v.insert(v.begin() + pos, r - l, step);
        } else if (step % 5 == 1) {
            a.reverse(l, r);
            std::reverse(v.begin() + l, v.begin() + r);
        } else if (step % 5 == 2) {
            auto suffix = a.split_off(l);
            a.append(suffix);
        } else {
            a.apply(l, r, {2, -3});
            for (int i = l; i < r; ++i) v[i] += 2 * (i - l) - 3;
        }
        assert(a.size() == int(v.size()));
        assert(a.all_prod().sum == sum_range(v, 0, a.size()));
        assert(a.prod(l, r).sum == sum_range(v, l, r));
        if (step % 17 == 0) assert(sums(a.to_vector()) == v);
    }
}

int main() {
    test_block_boundaries();
    test_large_range_actions();
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    {
        Array a(std::vector<long long>{0, 0, 0, 0});
        a.apply(1, 4, {2, 3});
        a.insert(2, AM::make(100));
        assert_all_ranges(a, {0, 3, 100, 5, 7});

        a.apply(1, 5, {10, 0});
        assert_all_ranges(a, {0, 3, 110, 25, 37});
    }
    {
        Array a(std::vector<long long>{0, 0, 0, 0, 0});
        a.apply(0, 5, {1, 0});
        a.insert(2, AM::make(100));
        assert_all_ranges(a, {0, 1, 100, 2, 3, 4});
    }
    {
        Array a(std::vector<long long>{0, 0, 0, 0});
        a.apply(0, 4, {1, 0});
        a.reverse();
        a.insert(1, AM::make(9));
        a.apply(1, 4, {2, 1});
        assert_all_ranges(a, {3, 10, 5, 6, 0});
    }
    {
        Array a(std::vector<long long>{1, 2, 3});
        a.erase(1);
        Array copied = a;
        a.insert(1, AM::make(9));
        copied.insert(1, AM::make(8));
        assert_all_ranges(a, {1, 9, 3});
        assert_all_ranges(copied, {1, 8, 3});

        copied.erase(1);
        Array moved = std::move(copied);
        moved.insert(1, AM::make(7));
        assert(copied.empty());
        assert_all_ranges(moved, {1, 7, 3});
    }

    {
        Array a(std::vector<long long>{1, 2, 3});
        a.erase(1);
        const std::vector<Node> batch = {AM::make(7), AM::make(8)};
        a.insert(1, batch);
        assert_all_ranges(a, {1, 7, 8, 3});
        a.apply(0, 4, {2, 3});
        a.reverse();
        a.erase(1, 3);
        a.append(std::vector<Node>{AM::make(4), AM::make(5)});
        assert_all_ranges(a, {12, 4, 4, 5});
        auto suffix = a.split_off(2);
        a.append(a);
        assert_all_ranges(a, {12, 4, 12, 4});
        assert_all_ranges(suffix, {4, 5});
    }

    std::mt19937 rng(3);
    Array a;
    std::vector<long long> expected;
    for (int step = 0; step < 500; step++) {
        int op = int(rng() % 8);
        if (op == 0 || expected.empty()) {
            int pos = int(rng() % (expected.size() + 1));
            long long value = int(rng() % 101) - 50;
            a.insert(pos, AM::make(value));
            expected.insert(expected.begin() + pos, value);
        } else if (op == 1) {
            int pos = int(rng() % expected.size());
            a.erase(pos);
            expected.erase(expected.begin() + pos);
        } else if (op == 2) {
            int l = int(rng() % (expected.size() + 1));
            int r = int(rng() % (expected.size() + 1));
            if (l > r) std::swap(l, r);
            long long coef = int(rng() % 11) - 5;
            long long add = int(rng() % 21) - 10;
            a.apply(l, r, {coef, add});
            for (int i = l; i < r; i++) expected[i] += coef * (i - l) + add;
        } else if (op == 3) {
            int l = int(rng() % (expected.size() + 1));
            int r = int(rng() % (expected.size() + 1));
            if (l > r) std::swap(l, r);
            a.reverse(l, r);
            std::reverse(expected.begin() + l, expected.begin() + r);
        } else if (op == 5) {
            int pos = int(rng() % (expected.size() + 1));
            std::vector<long long> values(rng() % 5);
            std::vector<Node> batch;
            for (auto& value : values) {
                value = int(rng() % 101) - 50;
                batch.push_back(AM::make(value));
            }
            a.insert(pos, std::move(batch));
            expected.insert(expected.begin() + pos, values.begin(), values.end());
        } else if (op == 6) {
            int l = int(rng() % (expected.size() + 1));
            int r = int(rng() % (expected.size() + 1));
            if (l > r) std::swap(l, r);
            a.erase(l, r);
            expected.erase(expected.begin() + l, expected.begin() + r);
        } else if (op == 4) {
            int l = int(rng() % (expected.size() + 1));
            int m = int(rng() % (expected.size() + 1));
            int r = int(rng() % (expected.size() + 1));
            if (l > m) std::swap(l, m);
            if (m > r) std::swap(m, r);
            if (l > m) std::swap(l, m);
            a.rotate(l, m, r);
            std::rotate(expected.begin() + l, expected.begin() + m, expected.begin() + r);
        } else {
            int pos = int(rng() % expected.size());
            long long value = int(rng() % 101) - 50;
            a.set(pos, AM::make(value));
            expected[pos] = value;
        }
        assert_all_ranges(a, expected);
    }

    long long x, y;
    fast_input >> x >> y;
    fast_output << x + y << '\n';
}
