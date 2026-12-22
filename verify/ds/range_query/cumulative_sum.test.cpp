#define PROBLEM "https://judge.yosupo.jp/problem/static_range_sum"

#include <cassert>
#include <limits>
#include "../../../utilities/fast_io.hpp"
#include <random>
#include <utility>
#include <vector>

#include "../../../ds/range_query/cumulative_sum.hpp"

void test_empty() {
    m1une::ds::CumulativeSum1D<long long> sum1;
    m1une::ds::CumulativeSum2D<long long> sum2;
    m1une::ds::CumulativeSum3D<long long> sum3;
    assert(sum1.empty());
    assert(sum2.empty());
    assert(sum3.empty());
    assert(sum1.sum(0) == 0);
    assert(sum2.sum(0, 0) == 0);
    assert(sum3.sum(0, 0, 0) == 0);
    assert(sum1.sum(0, 0) == 0);
    assert(sum2.sum(0, 0, 0, 0) == 0);
    assert(sum3.sum(0, 0, 0, 0, 0, 0) == 0);
}

void test_2d() {
    std::mt19937 rng(123456789);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int height = int(rng() % 7);
        const int width = int(rng() % 7);
        std::vector<std::vector<long long>> values(
            height, std::vector<long long>(width)
        );
        for (auto& row : values) {
            for (long long& value : row) value = int(rng() % 21) - 10;
        }

        m1une::ds::CumulativeSum2D<long long> sums(values);
        assert(sums.height() == height);
        assert(sums.width() == (height == 0 ? 0 : width));

        for (int y1 = 0; y1 <= height; ++y1) {
            for (int y2 = y1; y2 <= height; ++y2) {
                for (int x1 = 0; x1 <= sums.width(); ++x1) {
                    for (int x2 = x1; x2 <= sums.width(); ++x2) {
                        long long expected = 0;
                        for (int y = y1; y < y2; ++y) {
                            for (int x = x1; x < x2; ++x) {
                                expected += values[y][x];
                            }
                        }
                        assert(sums.sum(y1, y2, x1, x2) == expected);
                    }
                }
            }
        }
    }
}

void test_3d() {
    std::mt19937 rng(987654321);
    for (int iteration = 0; iteration < 100; ++iteration) {
        const int depth = int(rng() % 5);
        const int height = int(rng() % 5);
        const int width = int(rng() % 5);
        std::vector<std::vector<std::vector<long long>>> values(
            depth,
            std::vector<std::vector<long long>>(
                height, std::vector<long long>(width)
            )
        );
        for (auto& plane : values) {
            for (auto& row : plane) {
                for (long long& value : row) value = int(rng() % 21) - 10;
            }
        }

        m1une::ds::CumulativeSum3D<long long> sums(values);
        assert(sums.depth() == depth);
        assert(sums.height() == (depth == 0 ? 0 : height));
        assert(sums.width() == (depth == 0 || height == 0 ? 0 : width));

        for (int query = 0; query < 200; ++query) {
            int z1 = int(rng() % (sums.depth() + 1));
            int z2 = int(rng() % (sums.depth() + 1));
            int y1 = int(rng() % (sums.height() + 1));
            int y2 = int(rng() % (sums.height() + 1));
            int x1 = int(rng() % (sums.width() + 1));
            int x2 = int(rng() % (sums.width() + 1));
            if (z1 > z2) std::swap(z1, z2);
            if (y1 > y2) std::swap(y1, y2);
            if (x1 > x2) std::swap(x1, x2);

            long long expected = 0;
            for (int z = z1; z < z2; ++z) {
                for (int y = y1; y < y2; ++y) {
                    for (int x = x1; x < x2; ++x) {
                        expected += values[z][y][x];
                    }
                }
            }
            assert(sums.sum(z1, z2, y1, y2, x1, x2) == expected);
        }
    }
}

template <class T>
void test_cancellation() {
    using namespace m1une::ds;
    for (T x : {std::numeric_limits<T>::max(), std::numeric_limits<T>::lowest()}) {
        std::vector<std::vector<T>> grid(2, std::vector<T>(2));
        grid[0][0] = x;
        CumulativeSum2D<T> table(grid);
        assert(table.sum(2, 2) == x);
        assert(table.sum(1, 2, 1, 2) == 0);

        std::vector<std::vector<std::vector<T>>> cube(2, grid);
        cube[1][0][0] = 0;
        CumulativeSum3D<T> volume(cube);
        assert(volume.sum(2, 2, 2) == x);
        assert(volume.sum(1, 2, 1, 2, 1, 2) == 0);
    }
    // All prefixes and the bottom-right cell fit, even when a partial difference does not.
    const T high = std::numeric_limits<T>::max();
    std::vector<std::vector<T>> grid(2, std::vector<T>(2));
    grid[0][0] = -high;
    grid[1][0] = high;
    grid[1][1] = high;
    assert(CumulativeSum2D<T>(grid).sum(1, 2, 1, 2) == high);
}

int main() {
    test_cancellation<int>();
    test_cancellation<long long>();
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    test_empty();
    test_2d();
    test_3d();
    int n, q;
    if (!fast_input.read(n, q)) return 0;
    std::vector<long long> values(n);
    for (long long& value : values) fast_input >> value;

    m1une::ds::CumulativeSum<long long> sums(values);
    while (q--) {
        int l, r;
        fast_input >> l >> r;
        fast_output << sums.sum(l, r) << '\n';
    }
}
