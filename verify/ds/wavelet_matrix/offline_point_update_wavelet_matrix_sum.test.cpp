#define PROBLEM "https://judge.yosupo.jp/problem/point_set_range_frequency"

#define M1UNE_CHECK_WM_GAP
#include "../../../ds/wavelet_matrix/offline_point_update_wavelet_matrix_sum.hpp"
#include "../../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <optional>
#include <random>
#include <type_traits>
#include <utility>
#include <vector>

namespace {

void test_sum_types() {
    using m1une::ds::OfflinePointUpdateWaveletMatrixSum;
    const std::vector<int> billion(3, 1'000'000'000);
    const std::vector<int> keys = {0, 1, 0};
    OfflinePointUpdateWaveletMatrixSum<int> values(billion, {});
    OfflinePointUpdateWaveletMatrixSum<int> weighted(keys, billion, {});
    OfflinePointUpdateWaveletMatrixSum deduced(keys, billion, {});
    static_assert(std::is_same_v<decltype(deduced), decltype(values)>);
    static_assert(std::is_same_v<decltype(values.range_sum(0, 3)), long long>);
    assert(values.range_sum(0, 3) == 3'000'000'000LL);
    assert(weighted.sum_k_smallest(0, 3, 3) == 3'000'000'000LL);
    assert(weighted.range_sum(0, 3, 1) == 2'000'000'000LL);

    OfflinePointUpdateWaveletMatrixSum<int, int> narrow(keys, {});
    static_assert(std::is_same_v<decltype(narrow.range_sum(0, 3)), int>);
    assert(narrow.range_sum(0, 3) == 1);
}

void test_weight_replacement() {
    using Tree = m1une::ds::OfflinePointUpdateWaveletMatrixSum<int>;
    constexpr auto low = std::numeric_limits<long long>::min();
    constexpr auto high = std::numeric_limits<long long>::max();
    Tree tree(std::vector<int>{0}, std::vector<long long>{low}, {});
    for (long long weight : {0LL, low, high, low, 0LL}) {
        tree.set_weight(0, weight);
        assert(tree.weight(0) == weight);
        assert(tree.range_sum(0, 1) == weight);
        assert(tree.sum_k_smallest(0, 1, 1) == weight);
    }

    // Removing -1 before adding -2 would temporarily exceed the sum type.
    std::vector<int> keys(4, 0);
    std::vector<long long> weights = {-1, high, 1, 0};
    Tree same_sign(keys, weights, {});
    same_sign.set_weight(0, -2);
    assert(same_sign.range_sum(0, 4) == high - 1);
}

using Tree = m1une::ds::OfflinePointUpdateWaveletMatrixSum<int, long long>;

void check_range(
    const Tree& tree, const std::vector<int>& keys,
    const std::vector<long long>& weights, int left, int right,
    int lower, int upper
) {
    std::vector<std::pair<int, int>> order;
    long long total = 0, below_sum = 0, between_sum = 0;
    int below = 0, between = 0;
    std::optional<int> prev, next;
    for (int i = left; i < right; ++i) {
        order.emplace_back(keys[i], i);
        total += weights[i];
        if (keys[i] < upper) {
            ++below;
            below_sum += weights[i];
            if (!prev || *prev < keys[i]) prev = keys[i];
        }
        if (lower <= keys[i] && keys[i] < upper) {
            ++between;
            between_sum += weights[i];
        }
        if (lower <= keys[i] && (!next || keys[i] < *next)) next = keys[i];
    }
    assert(tree.rank(lower, right) ==
           std::count(keys.begin(), keys.begin() + right, lower));
    assert(tree.range_freq(left, right, upper) == below);
    assert(tree.range_freq(left, right, lower, upper) == between);
    assert(tree.range_sum(left, right) == total);
    assert(tree.range_sum(left, right, upper) == below_sum);
    assert(tree.range_sum(left, right, lower, upper) == between_sum);
    assert(tree.prev_value(left, right, upper) == prev);
    assert(tree.next_value(left, right, lower) == next);

    std::sort(order.begin(), order.end());
    bool nonnegative = std::all_of(weights.begin(), weights.end(),
                                   [](long long w) { return w >= 0; });
    for (bool largest : {false, true}) {
        if (largest) std::reverse(order.begin(), order.end());
        auto min_count = [&](long long target) {
            return largest ? tree.min_count_largest_sum_at_least(left, right, target)
                           : tree.min_count_smallest_sum_at_least(left, right, target);
        };
        long long sum = 0;
        for (int k = 0; k <= right - left; ++k) {
            assert((largest ? tree.sum_k_largest(left, right, k)
                            : tree.sum_k_smallest(left, right, k)) == sum);
            if (k == right - left) break;
            auto [key, position] = order[k];
            assert((largest ? tree.kth_largest(left, right, k)
                            : tree.kth_smallest(left, right, k)) == key);
            if (nonnegative && weights[position] > 0) {
                // Both ends of the target interval must give the first such k.
                assert(min_count(sum + 1) == k + 1);
                assert(min_count(sum + weights[position]) == k + 1);
            }
            sum += weights[position];
        }
        if (nonnegative) assert(!min_count(total + 1));
    }
}

void test_randomized() {
    std::mt19937 rng(712367);
    for (int n = 0; n <= 16; ++n) {
        for (bool allow_negative : {false, true}) {
            std::vector<int> keys(n);
            std::vector<long long> weights(n);
            std::vector<std::pair<int, int>> candidates;
            for (int i = 0; i < n; ++i) {
                keys[i] = int(rng() % 5) - 2;
                weights[i] = i % 3 == 1 ? 1LL << 34 : 0;
                for (int j = 0; j < 4; ++j) {
                    candidates.emplace_back(i, int(rng() % 7) - 3);
                }
            }
            Tree tree(keys, weights, candidates);
            assert(tree.size() == n && tree.empty() == (n == 0));
            check_range(tree, keys, weights, 0, n, -1, 2);
            for (int step = 0; n && step < 50; ++step) {
                auto [i, key] = candidates[rng() % candidates.size()];
                long long w = int(rng() % 9) - (allow_negative ? 4 : 0);
                switch (step % 5) {
                    case 0:
                        if (key < 0 && !allow_negative) continue;
                        tree.set(i, key);
                        keys[i] = key;
                        weights[i] = key;
                        break;
                    case 1:
                        tree.set(i, key, w);
                        keys[i] = key;
                        weights[i] = w;
                        break;
                    case 2:
                        tree.set_value(i, key);
                        keys[i] = key;
                        break;
                    case 3:
                        tree.set_weight(i, w);
                        weights[i] = w;
                        break;
                    case 4:
                        tree.add_weight(i, w - weights[i]);
                        weights[i] = w;
                        break;
                }
                assert(tree[i] == keys[i] && tree.weight(i) == weights[i]);
                assert(tree.get(i) == std::make_pair(keys[i], weights[i]));
                int left = rng() % (n + 1), right = rng() % (n + 1);
                if (left > right) std::swap(left, right);
                int lower = int(rng() % 9) - 4, upper = int(rng() % 9) - 4;
                check_range(tree, keys, weights, left, right, lower, upper);
                check_range(tree, keys, weights, 0, n, lower, upper);
            }
        }
    }
}

struct Key {
    int value;
    bool operator<(Key other) const { return value < other.value; }
};

struct Weight {
    int value = 0;
    Weight operator+(Weight rhs) const { return {value + rhs.value}; }
    Weight operator-(Weight rhs) const { return {value - rhs.value}; }
    bool operator<(Weight rhs) const { return value < rhs.value; }
};

void test_custom_types() {
    using m1une::ds::OfflinePointUpdateWaveletMatrixSum;
    std::vector<Key> keys = {Key{2}, Key{1}, Key{1}};
    std::vector<Weight> weights = {Weight{4}, Weight{0}, Weight{3}};
    std::vector<std::pair<int, Key>> candidates;
    candidates.emplace_back(0, Key{1});
    OfflinePointUpdateWaveletMatrixSum tree(keys, weights, candidates);
    static_assert(std::is_same_v<decltype(tree),
                  OfflinePointUpdateWaveletMatrixSum<Key, Weight>>);
    tree.set_value(0, Key{1});
    assert(tree.rank(Key{1}, 3) == 3);
    assert(tree.sum_k_smallest(0, 3, 1).value == 4);
    assert(tree.sum_k_largest(0, 3, 1).value == 3);
    tree.add_weight(2, Weight{1});
    assert(tree.min_count_largest_sum_at_least(0, 3, Weight{5}) == 3);

    // The two-argument constructor only needs conversion to Sum.
    OfflinePointUpdateWaveletMatrixSum<int, double> converted({3, 4}, {});
    assert(converted.range_sum(0, 2) == 7);
}

void test_block_boundaries() {
    std::mt19937 rng(32);
    for (int m : {63, 64, 65, 127, 128, 129, 1024}) {
        std::vector<int> keys = {0, 1, 2, 3};
        std::vector<long long> weights = {0, 2, 0, 4};
        std::vector<std::pair<int, int>> candidates;
        for (int x = 0; x < m - 3; ++x) candidates.emplace_back(1, x);
        candidates.emplace_back(1, 2);
        std::shuffle(candidates.begin(), candidates.end(), rng);
        Tree tree(keys, weights, candidates);
        for (int step = 0; step < 100; ++step) {
            int x = step % 4 == 0 ? 2 : int(rng() % (m - 3));
            keys[1] = x;
            if (step % 2) tree.set_value(1, x);
            else tree.set(1, x, weights[1] = rng() % 8);
            tree.set(1, x, weights[1]);
            assert(tree.rank(x, 1, 3) == 1 + (x == 2));
            check_range(tree, keys, weights, 0, 4, x, x + 1);
        }
    }

    constexpr auto low = std::numeric_limits<long long>::min();
    constexpr auto high = std::numeric_limits<long long>::max();
    std::vector<std::pair<int, int>> candidates;
    candidates.emplace_back(0, 1);
    Tree tree({0, 2, 3}, std::vector<long long>{low, 0, 0}, candidates);
    tree.set(0, 1, high);
    assert(tree.sum_k_smallest(0, 3, 1) == high);
    assert(tree.min_count_largest_sum_at_least(0, 3, high) == 3);
    tree.set(0, 0, low);
    assert(tree.range_sum(0, 3, 1) == low);
}

struct Query {
    int type, left, right, value;
};

}  // namespace

int main() {
    test_sum_types();
    test_weight_replacement();
    test_randomized();
    test_custom_types();
    test_block_boundaries();
    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;
    int n, q;
    input >> n >> q;
    std::vector<int> values(n);
    for (int& value : values) input >> value;
    std::vector<Query> queries(q);
    std::vector<std::pair<int, int>> candidates;
    for (auto& [type, left, right, value] : queries) {
        input >> type >> left;
        if (type == 1) input >> right;
        input >> value;
        if (type == 0) candidates.emplace_back(left, value);
    }
    Tree tree(values, candidates);
    for (auto [type, left, right, value] : queries) {
        if (type == 0) tree.set(left, value);
        else output << tree.rank(value, left, right) << '\n';
    }
}
