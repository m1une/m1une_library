#define PROBLEM "https://judge.yosupo.jp/problem/static_range_frequency"

#include "../../utilities/compressor.hpp"
#include "../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <type_traits>
#include <vector>

using m1une::utilities::Compressor;

void test_comparator() {
    auto by_bucket = [width = 10](int a, int b) { return a / width > b / width; };
    Compressor<int, decltype(by_bucket)> buckets(by_bucket);
    buckets.reserve(5);
    for (int value : {32, 11, 33, 6}) buckets.add(value);
    buckets.build();
    static_assert(std::is_same_v<decltype(buckets[0]), const int&>);
    assert(buckets.size() == 3 && buckets.get_if(39) == 0 && buckets.contains(17));
    assert(!buckets.get_if(24) && buckets.lower_bound(24) == 1 && buckets.upper_bound(12) == 2);
    const std::vector<int> expected = {2, 0, 1, 0};
    assert(buckets.compress({5, 31, 16, 38}) == expected);
    buckets.add(22);
    buckets.build();
    assert(buckets.get(29) == 1);
    try {
        (void)buckets.compress({17, 49});
        assert(false);
    } catch (const std::out_of_range&) {}

    const Compressor<bool> flags = {true, false, true};
    assert(!flags[0] && flags[1] && flags.size() == 2);
}

void test_randomized() {
    std::mt19937 rng(42);
    for (int n = 0; n < 80; ++n) {
        std::vector<int> values(n);
        for (int& v : values) v = rng() % 40;
        Compressor<int, std::greater<int>> comp(values.begin(), values.end());
        const auto ids = comp.compress(values);
        for (int i = 0; i < n; ++i) assert(comp[ids[i]] == values[i]);
        for (int x = -1; x <= 40; ++x) {
            int before = 0;
            for (int value : comp.values()) before += value > x;
            const bool found = std::find(values.begin(), values.end(), x) != values.end();
            assert(comp.lower_bound(x) == before && comp.upper_bound(x) == before + found);
            assert(comp.contains(x) == found);
            if (found) assert(comp.get_if(x) == before);
        }
    }
}

int main() {
    test_comparator();
    test_randomized();
    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;
    int n, q;
    input >> n >> q;
    std::vector<int> values(n);
    for (int& value : values) input >> value;
    Compressor<int> comp(values);
    auto ids = comp.compress(values);
    std::vector<std::vector<int>> positions(comp.size());
    for (int i = 0; i < n; ++i) positions[ids[i]].push_back(i);
    while (q--) {
        int l, r, x;
        input >> l >> r >> x;
        int answer = 0;
        if (auto id = comp.get_if(x)) {
            const auto& list = positions[*id];
            answer = int(std::lower_bound(list.begin(), list.end(), r)
                       - std::lower_bound(list.begin(), list.end(), l));
        }
        output << answer << '\n';
    }
}
