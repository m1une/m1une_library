#define PROBLEM "https://judge.yosupo.jp/problem/static_range_frequency"

#include "../../../ds/range_query/merge_sort_tree.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include "../../../utilities/fast_io.hpp"
#include <optional>
#include <string>
#include <vector>

namespace {

template <class Tree>
concept HasSums = requires(const Tree& t) {
    t.range_sum(0, 0);
    t.sum_less(0, 0, 1);
    t.sum(0, 0, 1);
};

using CountTree = m1une::ds::MergeSortTree<int, void>;
static_assert(!HasSums<CountTree>);
static_assert(HasSums<m1une::ds::MergeSortTree<int>>);

void test_fixed() {
    const std::vector<int> billion(3, 1'000'000'000);
    m1une::ds::MergeSortTree<int> defaults(billion);
    assert(defaults.range_sum(0, 3) == 3'000'000'000LL);
    assert(defaults.sum(0, 3, 1'000'000'000) == 3'000'000'000LL);
    assert(CountTree(billion).count(0, 3, 1'000'000'000) == 3);
    m1une::ds::MergeSortTree<unsigned> u(std::vector<unsigned>{~0U, ~0U});
    assert(u.range_sum(0, 2) == 2LL * ~0U);

    m1une::ds::MergeSortTree<bool> flags(std::vector<bool>{true, false, true});
    assert(flags.get(0) && !flags[1]);
    assert(flags.sum_less_equal(0, 3, true) == 2);
    assert(flags.kth_smallest(0, 3, 0) == false);

    m1une::ds::MergeSortTree<int> empty;
    assert(empty.empty());
    assert(empty.size() == 0);
    assert(empty.count(0, 0, 7) == 0);
    assert(empty.count_less(0, 0, 7) == 0);
    assert(empty.range_sum(0, 0) == 0);
    assert(empty.sum_less_equal(0, 0, 7) == 0);
    assert(!empty.prev_value(0, 0, 7));
    assert(!empty.next_value(0, 0, 7));

    std::vector<std::string> words = {"pear", "apple", "pear", "plum"};
    m1une::ds::MergeSortTree<std::string> strings(words);
    assert(strings.count(0, 4, std::string("pear")) == 2);
    assert(strings.count(0, 4, std::string("a"), std::string("q")) == 4);
    assert(strings.kth_smallest(0, 4, 0) == "apple");
    assert(strings.prev_value(0, 4, std::string("pear")).value() == "apple");
    assert(strings.next_value(0, 4, std::string("pebble")).value() == "plum");

    std::vector<int> large = {1'000'000'000, 1'000'000'000, -1'000'000'000};
    m1une::ds::MergeSortTree<int, long long> wide(large);
    assert(wide.range_sum(0, 3) == 1'000'000'000LL);
    assert(wide.sum_less_equal(0, 3, 1'000'000'000) == 1'000'000'000LL);
}

void test_randomized() {
    std::uint64_t state = 123456789;
    auto random = [&state]() {
        state ^= state << 7;
        state ^= state >> 9;
        return state;
    };

    for (int trial = 0; trial < 500; trial++) {
        int size = trial % 3 ? int(random() % 60) : 63 + int(random() % 76);
        std::vector<int> values(size);
        for (int& value : values) value = int(random() % 41) - 20;
        m1une::ds::MergeSortTree<int> tree(values);
        CountTree counts(values);
        assert(tree.size() == size);
        assert(tree.empty() == values.empty());
        for (int i = 0; i < size; i++) assert(tree[i] == values[i]);

        for (int query = 0; query < 300; query++) {
            int left = int(random() % (size + 1));
            int right = int(random() % (size + 1));
            if (left > right) std::swap(left, right);
            int lower = int(random() % 51) - 25;
            int upper = int(random() % 51) - 25;
            if (lower > upper) std::swap(lower, upper);

            int less = 0;
            int less_equal = 0;
            int equal = 0;
            int between = 0;
            int total_sum = 0;
            int less_sum = 0;
            int less_equal_sum = 0;
            int equal_sum = 0;
            int between_sum = 0;
            std::optional<int> previous;
            std::optional<int> next;
            std::vector<int> sorted;
            for (int i = left; i < right; i++) {
                sorted.push_back(values[i]);
                less += values[i] < lower;
                less_equal += values[i] <= lower;
                equal += values[i] == lower;
                between += lower <= values[i] && values[i] < upper;
                total_sum += values[i];
                if (values[i] < lower) less_sum += values[i];
                if (values[i] <= lower) less_equal_sum += values[i];
                if (values[i] == lower) equal_sum += values[i];
                if (lower <= values[i] && values[i] < upper) between_sum += values[i];
                if (values[i] < lower && (!previous || *previous < values[i])) {
                    previous = values[i];
                }
                if (lower <= values[i] && (!next || values[i] < *next)) {
                    next = values[i];
                }
            }
            std::sort(sorted.begin(), sorted.end());

            assert(counts.count_less(left, right, lower) == less);
            assert(counts.count_less_equal(left, right, lower) == less_equal);
            assert(counts.count(left, right, lower) == equal);
            assert(counts.count(left, right, lower, upper) == between);
            assert(counts.prev_value(left, right, lower) == previous);
            assert(counts.next_value(left, right, lower) == next);
            assert(tree.count_less(left, right, lower) == less);
            assert(tree.count_less_equal(left, right, lower) == less_equal);
            assert(tree.count(left, right, lower) == equal);
            assert(tree.count(left, right, lower, upper) == between);
            assert(tree.range_sum(left, right) == total_sum);
            assert(tree.sum_less(left, right, lower) == less_sum);
            assert(tree.sum_less_equal(left, right, lower) == less_equal_sum);
            assert(tree.sum(left, right, lower) == equal_sum);
            assert(tree.sum(left, right, lower, upper) == between_sum);
            assert(tree.prev_value(left, right, lower) == previous);
            assert(tree.next_value(left, right, lower) == next);
            if (!sorted.empty()) {
                int k = int(random() % sorted.size());
                assert(counts.kth_smallest(left, right, k) == sorted[k]);
                assert(counts.kth_largest(left, right, k) == sorted[sorted.size() - 1 - k]);
                assert(tree.kth_smallest(left, right, k) == sorted[k]);
                assert(tree.kth_largest(left, right, k) == sorted[sorted.size() - 1 - k]);
            }
        }
    }
}

}  // namespace

int main() {
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    test_fixed();
    test_randomized();
    int n, query_count;
    fast_input >> n >> query_count;
    std::vector<int> values(n);
    for (int& value : values) fast_input >> value;

    CountTree tree(values);
    while (query_count--) {
        int left, right, value;
        fast_input >> left >> right >> value;
        fast_output << tree.count(left, right, value) << '\n';
    }
}
