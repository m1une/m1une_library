#define PROBLEM "https://judge.yosupo.jp/problem/longest_increasing_subsequence"

#include <cassert>
#include <random>
#include <string>
#include "../../../utilities/fast_io.hpp"
#include <vector>

#include "../../../algo/sequence/inversion_count.hpp"
#include "../../../algo/sequence/lis.hpp"
#include "../../../algo/sequence/run_length_encoding.hpp"

struct LessOnly {
    int value;

    explicit LessOnly(int value) : value(value) {}

    friend bool operator<(const LessOnly& lhs, const LessOnly& rhs) {
        return lhs.value < rhs.value;
    }
};

template <typename T>
void assert_subsequence(
    const std::vector<T>& values,
    const std::vector<int>& indices,
    bool strict
) {
    for (int i = 0; i < int(indices.size()); ++i) {
        assert(0 <= indices[i] && indices[i] < int(values.size()));
        if (i == 0) continue;
        assert(indices[i - 1] < indices[i]);
        if (strict) {
            assert(values[indices[i - 1]] < values[indices[i]]);
        } else {
            assert(!(values[indices[i]] < values[indices[i - 1]]));
        }
    }
}

void test_lis() {
    const std::vector<int> values = {3, 1, 2, 2, 4};

    const auto strict = m1une::algo::lis(values);
    assert(strict.size() == 3);
    assert_subsequence(values, strict, true);

    const auto non_decreasing = m1une::algo::lis(values, false);
    assert(non_decreasing.size() == 4);
    assert_subsequence(values, non_decreasing, false);

    assert(m1une::algo::lis(std::vector<int>()).empty());
}

void test_inversion_count() {
    assert(m1une::algo::inversion_count(std::vector<int>{2, 4, 1, 3, 5}) == 3);
    assert(m1une::algo::inversion_count(std::vector<int>{1, 1, 1}) == 0);
    assert(m1une::algo::inversion_count(std::vector<int>{3, 2, 1}) == 3);

    std::vector<LessOnly> values = {LessOnly(2), LessOnly(1), LessOnly(1)};
    assert(m1une::algo::inversion_count(values) == 2);
}

void test_run_length_encoding() {
    std::string s = "aaabbc";
    auto runs = m1une::algo::run_length_encoding(s);
    assert(runs.size() == 3);
    assert(runs[0] == std::make_pair('a', 3LL));
    assert(runs[1] == std::make_pair('b', 2LL));
    assert(runs[2] == std::make_pair('c', 1LL));

    std::vector<int> v = {1, 1, 2, 2, 2, 1};
    auto vector_runs = m1une::algo::run_length_encoding(v);
    assert(vector_runs[0] == std::make_pair(1, 2LL));
    assert(vector_runs[1] == std::make_pair(2, 3LL));
    assert(vector_runs[2] == std::make_pair(1, 1LL));

    using m1une::algo::RunLengthIndex;
    RunLengthIndex index(s);
    assert(index.run_count() == 3 && index.run_end(1) == 3);
    assert(index.run_start(4) == 3 && index.run_id(5) == 2);
    assert(RunLengthIndex(std::string()).run_count() == 0);
    std::mt19937 rng(2285);
    for (int t = 0; t < 300; ++t) {
        int n = rng() % 90;
        std::vector<int> a(n);
        for (int& x : a) x = rng() % (t % 5 + 1);
        RunLengthIndex idx(a);
        assert(idx.size() == n);
        int id = 0;
        for (int i = 0; i < n; ++i) {
            int l = i, r = i + 1;
            while (l > 0 && a[l - 1] == a[i]) --l;
            while (r < n && a[r] == a[i]) ++r;
            assert(idx.run_id(i) == id && idx.range(id) == std::make_pair(l, r));
            assert(idx.run_start(i) == l && idx.run_end(i) == r);
            if (r == i + 1) ++id;
        }
        assert(idx.run_count() == id);
    }
}

int main() {
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    test_lis();
    test_inversion_count();
    test_run_length_encoding();

    // A strict LIS can select at most one position from each run.
    int n;
    fast_input >> n;
    std::vector<int> a(n);
    for (int& x : a) fast_input >> x;
    m1une::algo::RunLengthIndex index(a);
    std::vector<int> compressed;
    for (int i = 0; i < n; i = index.run_end(i)) compressed.push_back(a[i]);
    auto chosen = m1une::algo::lis(compressed);
    fast_output << chosen.size() << '\n';
    for (int id : chosen) fast_output << index.range(id).first << ' ';
    fast_output << '\n';
}
