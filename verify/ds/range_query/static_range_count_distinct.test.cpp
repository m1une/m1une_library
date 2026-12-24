#define PROBLEM "https://judge.yosupo.jp/problem/static_range_count_distinct"

#include "../../../algo/sequence/distinct_subarray.hpp"
#include "../../../ds/range_query/static_range_count_distinct.hpp"
#include "../../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace {

int brute(const std::vector<int>& values, int left, int right) {
    std::vector<int> distinct(values.begin() + left, values.begin() + right);
    std::sort(distinct.begin(), distinct.end());
    return int(std::unique(distinct.begin(), distinct.end()) - distinct.begin());
}

void test_randomized() {
    struct Key {
        int value;
        bool operator<(const Key& other) const { return value < other.value; }
    };
    std::vector<Key> keys = {Key{2}, Key{2}, Key{1}};
    assert(m1une::ds::StaticRangeCountDistinct<Key>(keys).query(0, 3) == 2);
    m1une::ds::StaticRangeCountDistinct<int> empty;
    assert(empty.empty());
    assert(empty.size() == 0);
    assert(empty.query(0, 0) == 0);

    std::uint64_t state = 1618033988ULL;
    auto random = [&]() {
        state ^= state << 7;
        state ^= state >> 9;
        return state;
    };

    for (int trial = 0; trial < 500; trial++) {
        int n = int(random() % 80);
        std::vector<int> values(n);
        for (int& value : values) value = int(random() % 21) - 10;
        m1une::ds::StaticRangeCountDistinct<int> structure(values);
        assert(structure.size() == n);
        auto ends = m1une::algo::distinct_subarray_ends(values);
        auto starts = m1une::algo::distinct_subarray_starts(values);
        assert(ends[n] == n && starts[0] == 0);
        std::vector<int> dense(n);
        std::string bytes(n, '\0');
        for (int i = 0; i < n; ++i) {
            dense[i] = values[i] + 10;
            bytes[i] = char(values[i]);
        }
        assert(ends == m1une::algo::distinct_subarray_ends(dense, 21));
        assert(starts == m1une::algo::distinct_subarray_starts(dense, 21));
        assert(ends == m1une::algo::distinct_subarray_ends(bytes));
        assert(starts == m1une::algo::distinct_subarray_starts(std::string_view(bytes)));

        for (int query = 0; query < 500; query++) {
            int left = int(random() % std::uint64_t(n + 1));
            int right = int(random() % std::uint64_t(n + 1));
            if (right < left) std::swap(left, right);
            int expected = brute(values, left, right);
            assert((ends[left] >= right) == (expected == right - left));
            assert((starts[right] <= left) == (expected == right - left));
            assert(structure.query(left, right) == expected);
            assert(structure.count_distinct(left, right) == expected);
        }
    }
}

}  // namespace

int main() {
    test_randomized();

    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;

    int n = 0, query_count = 0;
    input.read(n, query_count);
    std::vector<int> values(n);
    for (int& value : values) input.read(value);

    m1une::ds::StaticRangeCountDistinct<int> structure(values);
    auto ends = m1une::algo::distinct_subarray_ends(values);
    while (query_count--) {
        int left = 0, right = 0;
        input.read(left, right);
        output.println(right <= ends[left] ? right - left : structure.query(left, right));
    }
}
