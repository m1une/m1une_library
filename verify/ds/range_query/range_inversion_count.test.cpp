#define PROBLEM "https://judge.yosupo.jp/problem/static_range_inversions_query"

#include "../../../algo/sequence/inversion_count.hpp"
#include "../../../ds/range_query/range_inversion_count.hpp"
#include "../../../utilities/fast_io.hpp"

#include <cassert>
#include <cstdint>
#include <vector>

namespace {

[[maybe_unused]] long long brute(
    const std::vector<int>& values,
    int left,
    int right
) {
    long long result = 0;
    for (int first = left; first < right; ++first) {
        for (int second = first + 1; second < right; ++second) {
            result += values[first] > values[second];
        }
    }
    return result;
}

void test_randomized() {
    // Put a block across a 64-bit word boundary, including a partial last block.
    std::vector<int> descending(31001);
    for (int i = 0; i < int(descending.size()); ++i) descending[i] = -i;
    m1une::ds::RangeInversionCount<int> large(descending);
    int b = large.block_size();
    for (int l : {0, 1, 63, 64, b - 1, b, b + 1}) {
        for (int len : {63, 64, 65, 66, 67, 70, 71, 145}) {
            assert(large.query(l, l + len) == 1LL * len * (len - 1) / 2);
        }
    }
    for (int l : {0, 1, 63, 64, b - 1, b, 30950}) {
        for (int r : {64, 65, b, b + 5, b * 3, 31000, 31001}) {
            if (l <= r) assert(large.inversion_count(l, r) == 1LL * (r - l) * (r - l - 1) / 2);
        }
    }
    std::uint64_t state = 1511;
    auto random = [&state]() {
        state ^= state << 7;
        state ^= state >> 9;
        return state;
    };

    // Exercise the longer query paths with equal keys, including queries
    // strictly inside one block and queries spanning several full blocks.
    std::vector<int> repeated(31001);
    for (int& value : repeated) value = int(random() % 17);
    m1une::ds::RangeInversionCount<int> mixed(repeated);
    for (int trial = 0; trial < 200; ++trial) {
        int start = int(random() % ((int(repeated.size()) - 5 * b) / b)) * b;
        int left = start + (trial % 2 ? 1 : int(random() % b));
        int right = left + (trial % 2 ? 66 : int(random() % (4 * b)));
        assert(mixed.query(left, right) == brute(repeated, left, right));
    }

    for (int trial = 0; trial < 500; ++trial) {
        int size = int(random() % 36);
        std::vector<int> values(size);
        for (int& value : values) value = int(random() % 20);
        assert(m1une::algo::inversion_count(values) == brute(values, 0, size));
        m1une::ds::RangeInversionCount<int> structure(values);
        assert(structure.size() == size);

        for (int left = 0; left <= size; ++left) {
            for (int right = left; right <= size; ++right) {
                assert(
                    structure.query(left, right)
                    == brute(values, left, right)
                );
            }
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
    m1une::ds::RangeInversionCount<int> structure(values);
    assert(m1une::algo::inversion_count(values) == structure.query(0, n));
    while (query_count--) {
        int left = 0, right = 0;
        input.read(left, right);
        output.println(structure.query(left, right));
    }
}
