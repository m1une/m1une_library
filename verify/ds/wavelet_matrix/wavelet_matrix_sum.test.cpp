#define PROBLEM "https://judge.yosupo.jp/problem/range_kth_smallest"

#include "../../../ds/wavelet_matrix/wavelet_matrix_sum.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include "../../../utilities/fast_io.hpp"
#include <limits>
#include <numeric>
#include <type_traits>
#include <utility>
#include <vector>

namespace {

void test_sum_types() {
    using m1une::ds::WaveletMatrixSum;
    const std::vector<int> billion(3, 1'000'000'000);
    const std::vector<int> keys = {0, 1, 0};
    WaveletMatrixSum<int> values(billion);
    WaveletMatrixSum<int> weighted(keys, billion);
    WaveletMatrixSum deduced(keys, billion);
    static_assert(std::is_same_v<decltype(deduced), WaveletMatrixSum<int>>);
    static_assert(std::is_same_v<decltype(values.range_sum(0, 3)), long long>);
    assert(values.range_sum(0, 3) == 3'000'000'000LL);
    assert(weighted.sum_k_smallest(0, 3, 3) == 3'000'000'000LL);
    assert(weighted.range_sum(0, 3, 1) == 2'000'000'000LL);

    WaveletMatrixSum<int, int> narrow(keys);
    static_assert(std::is_same_v<decltype(narrow.range_sum(0, 3)), int>);
    assert(narrow.range_sum(0, 3) == 1);
    WaveletMatrixSum<unsigned> large(std::vector<unsigned>{~0U, ~0U});
    assert(large.range_sum(0, 2) == 2LL * ~0U);
}

void test_packed_prefixes() {
    using m1une::ds::WaveletMatrixSum;
    // Cross a word boundary with levels containing almost all ones or zeros.
    std::vector<int> keys(130, 7);
    keys[63] = 0;
    keys[64] = 8;
    keys[128] = 15;
    std::vector<int> weights(130, 1);
    weights[63] = 2;
    weights[128] = 3;
    WaveletMatrixSum<int> matrix(keys, weights);
    assert(matrix.range_sum(62, 129, 8) == 66);
    assert(matrix.sum_k_smallest(62, 129, 66) == 67);
    auto ok = [](long long sum) { return sum <= 4; };
    assert(matrix.max_count_smallest(62, 129, ok) == 3);
    assert(matrix.max_count_largest(62, 129, ok) == 2);
}

void test_value_sums() {
    std::vector<long long> values;
    values.push_back(std::numeric_limits<long long>::min());
    values.push_back(-5);
    values.push_back(0);
    values.push_back(-5);
    values.push_back(std::numeric_limits<long long>::max());

    m1une::ds::WaveletMatrixSum<long long, __int128_t> matrix(values);
    assert(matrix.size() == 5);
    assert(!matrix.empty());
    for (int i = 0; i < 5; i++) assert(matrix[i] == values[i]);

    [[maybe_unused]] __int128_t total = 0;
    for (long long value : values) total += value;
    assert(matrix.range_sum(0, 5) == total);
    assert(matrix.range_sum(0, 5, 0LL) ==
           __int128_t(std::numeric_limits<long long>::min()) - 10);
    assert(matrix.range_sum(0, 5, -5LL, 1LL) == -10);
    assert(matrix.sum_k_smallest(0, 5, 0) == 0);
    assert(matrix.sum_k_smallest(0, 5, 3) ==
           __int128_t(std::numeric_limits<long long>::min()) - 10);
    assert(matrix.sum_k_largest(0, 5, 2) ==
           __int128_t(std::numeric_limits<long long>::max()));
    assert(matrix.sum_k_largest(0, 5, 5) == total);
}

void test_weighted_ties() {
    std::vector<int> values;
    values.push_back(4);
    values.push_back(1);
    values.push_back(4);
    values.push_back(2);
    std::vector<long long> weights;
    weights.push_back(10);
    weights.push_back(20);
    weights.push_back(30);
    weights.push_back(40);

    m1une::ds::WaveletMatrixSum<int, long long> matrix(values, weights);
    assert(matrix.range_sum(0, 4) == 100);
    assert(matrix.range_sum(0, 4, 2) == 20);
    assert(matrix.range_sum(0, 4, 2, 5) == 80);
    assert(matrix.sum_k_smallest(0, 4, 3) == 70);
    assert(matrix.sum_k_largest(0, 4, 1) == 30);
    assert(matrix.sum_k_largest(0, 4, 2) == 40);
    auto at_most_65 = [](long long sum) { return sum <= 65; };
    assert(matrix.max_count_smallest(0, 4, at_most_65) == 2);
    assert(matrix.max_count_largest(0, 4, at_most_65) == 2);
    assert(
        matrix.max_count_smallest(
            0,
            4,
            [](long long sum) { return sum <= 75; }
        ) == 3
    );
    assert(
        matrix.max_count_largest(
            0,
            4,
            [](long long sum) { return sum <= 35; }
        ) == 1
    );
    assert(
        matrix.max_count_smallest(
            0,
            4,
            [](long long sum) { return sum <= 100; }
        ) == 4
    );
    assert(
        matrix.max_count_largest(
            0,
            4,
            [](long long sum) { return sum == 0; }
        ) == 0
    );

    std::vector<int> equal_values(4, 1000000000);
    m1une::ds::WaveletMatrixSum<int, long long> equal_matrix(
        equal_values,
        weights
    );
    assert(equal_matrix.access(2) == 1000000000);
    assert(equal_matrix.rank(1000000000, 1, 4) == 3);
    assert(equal_matrix.rank(999999999, 0, 4) == 0);
    assert(equal_matrix.range_sum(1, 4, 1000000001) == 90);
    assert(equal_matrix.sum_k_smallest(0, 4, 2) == 30);
    assert(equal_matrix.sum_k_largest(0, 4, 2) == 70);
}

void test_randomized() {
    std::uint64_t state = 23;
    auto random = [&state]() {
        state ^= state << 7;
        state ^= state >> 9;
        return state;
    };

    for (int trial = 0; trial < 70; trial++) {
        int n = int(random() % 70);
        int offset = trial % 3 == 0
                         ? 1000000000
                         : (trial % 3 == 1 ? -1000000000 : 0);
        std::vector<int> values(n);
        std::vector<long long> weights(n);
        for (int i = 0; i < n; i++) {
            values[i] = offset + int(random() % 61) - 30;
            weights[i] = static_cast<long long>(random() % 101) - 50;
        }
        m1une::ds::WaveletMatrixSum<int, long long> matrix(values, weights);

        for (int query = 0; query < 500; query++) {
            int l = int(random() % std::uint64_t(n + 1));
            int r = int(random() % std::uint64_t(n + 1));
            if (r < l) std::swap(l, r);
            int lower = offset + int(random() % 81) - 40;
            int upper = offset + int(random() % 81) - 40;
            if (upper < lower) std::swap(lower, upper);

            [[maybe_unused]] long long total = 0;
            [[maybe_unused]] long long below = 0;
            [[maybe_unused]] long long between = 0;
            std::vector<std::pair<int, int>> order;
            for (int i = l; i < r; i++) {
                total += weights[i];
                if (values[i] < upper) below += weights[i];
                if (lower <= values[i] && values[i] < upper) {
                    between += weights[i];
                }
                order.emplace_back(values[i], i);
            }
            std::stable_sort(order.begin(), order.end(), [](const auto& a, const auto& b) {
                return a.first < b.first;
            });

            assert(matrix.range_sum(l, r) == total);
            assert(matrix.range_freq(l, r, upper) ==
                   int(std::count_if(
                       values.begin() + l,
                       values.begin() + r,
                       [upper](int value) { return value < upper; }
                   )));
            assert(matrix.range_sum(l, r, upper) == below);
            assert(matrix.range_sum(l, r, lower, upper) == between);

            [[maybe_unused]] long long smallest_sum = 0;
            [[maybe_unused]] long long largest_sum = 0;
            for (int k = 0; k <= int(order.size()); k++) {
                assert(matrix.sum_k_smallest(l, r, k) == smallest_sum);
                assert(matrix.sum_k_largest(l, r, k) == largest_sum);
                if (k < int(order.size())) {
                    smallest_sum += weights[order[k].second];
                    largest_sum += weights[order[order.size() - 1 - k].second];
                }
            }
        }
    }
}

}  // namespace

void test_shifted_keys() {
    std::vector<unsigned> a{1023, 1024, 1022, 1023};
    m1une::ds::WaveletMatrixSum<unsigned> shifted(a);
    assert(shifted[1] == 1024 && shifted.rank(1023, 0, 4) == 2);
    assert(shifted.kth_smallest(0, 4, 0) == 1022);
    assert(shifted.range_freq(0, 4, 1024) == 3);
    assert(shifted.range_freq(0, 4, 0) == 0);
    assert(shifted.prev_value(0, 4, 1024) == 1023);
    assert(shifted.next_value(0, 4, 1024) == 1024);
    assert(shifted.range_sum(0, 4, 1024) == 3068);
}

int main() {
    test_shifted_keys();
    test_sum_types();
    test_packed_prefixes();
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    test_value_sums();
    test_weighted_ties();
    test_randomized();

    int n, q;
    fast_input >> n >> q;
    std::vector<long long> values(n);
    for (long long& value : values) fast_input >> value;

    m1une::ds::WaveletMatrixSum<long long> matrix(values);
    for (int query = 0; query < q; query++) {
        int l, r, k;
        fast_input >> l >> r >> k;
        fast_output << matrix.kth_smallest(l, r, k) << '\n';
    }
}
