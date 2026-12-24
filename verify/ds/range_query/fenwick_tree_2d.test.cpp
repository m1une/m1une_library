#define PROBLEM "https://judge.yosupo.jp/problem/point_add_rectangle_sum"

#include <algorithm>
#include <limits>
#include <random>
#include "../../../ds/range_query/dense_fenwick_tree_2d.hpp"
#include "../../../ds/range_query/fenwick_tree_2d.hpp"

#include <cassert>
#include <cstdint>
#include "../../../utilities/fast_io.hpp"
#include <map>
#include <tuple>
#include <utility>
#include <vector>

namespace {

using Point = std::pair<int, int>;

long long rectangle_sum(
    const std::map<Point, long long>& values,
    int x_lower,
    int x_upper,
    int y_lower,
    int y_upper
) {
    long long result = 0;
    for (const auto& [point, value] : values) {
        if (x_lower <= point.first && point.first < x_upper &&
            y_lower <= point.second && point.second < y_upper) {
            result += value;
        }
    }
    return result;
}

void test_dense() {
    using Tree = m1une::ds::DenseFenwickTree2D<long long>;
    assert(Tree().empty() && Tree(0, 3).sum(0, 3) == 0);
    std::mt19937 random(2273);
    for (int trial = 0; trial < 150; ++trial) {
        int h = 1 + random() % 17, w = 1 + random() % 20;
        std::vector<std::vector<long long>> a(h, std::vector<long long>(w));
        for (auto& row : a) for (auto& x : row) x = int(random() % 21) - 10;
        Tree f(a);
        assert(f.height() == h && f.width() == w);
        for (int t = 0; t < 120; ++t) {
            int i = random() % h, j = random() % w;
            int v = int(random() % 21) - 10;
            f.add(i, j, v);
            a[i][j] += v;
            int x = random() % (h + 1), y = random() % (w + 1);
            if (i > x) std::swap(i, x);
            if (j > y) std::swap(j, y);
            long long sum = 0;
            for (int r = i; r < x; ++r) for (int c = j; c < y; ++c) sum += a[r][c];
            assert(f.sum(i, x, j, y) == sum);
        }
    }
}

void test_edge_cases() {
    m1une::ds::FenwickTree2D<long long> empty;
    assert(empty.empty());
    assert(empty.size() == 0);
    assert(empty.sum(10, 20) == 0);
    assert(empty.sum(-10, 10, -20, 20) == 0);

    std::vector<std::tuple<int, int, long long>> weighted{
        {2, 3, 4},
        {2, 3, 5},
        {-1, 7, 6}
    };
    m1une::ds::FenwickTree2D<long long> fenwick(weighted);
    assert(fenwick.size() == 2);
    assert(fenwick.x_size() == 2);
    assert(fenwick.contains_point(2, 3));
    assert(!fenwick.contains_point(2, 4));
    assert(fenwick.sum(2, 3, 3, 4) == 9);
    assert(fenwick.sum(100, 100) == 15);
}

void test_randomized() {
    std::uint64_t state = 0xc75b921e4a630df8ULL;
    auto random = [&state]() {
        state ^= state << 7;
        state ^= state >> 9;
        return state;
    };

    for (int trial = 0; trial < 200; trial++) {
        std::vector<Point> points;
        for (int index = 0; index < 50; index++) {
            points.emplace_back(int(random() % 21) - 10, int(random() % 21) - 10);
        }
        m1une::ds::FenwickTree2D<long long> fenwick(points);
        std::map<Point, long long> expected;
        for (const Point& point : points) expected[point] = 0;
        if (trial % 2) {
            std::vector<std::tuple<int, int, long long>> weighted;
            for (auto [x, y] : points) {
                int value = int(random() % 101) - 50;
                weighted.emplace_back(x, y, value);
                expected[{x, y}] += value;
            }
            fenwick.build(weighted);
        }
        assert(fenwick.size() == int(expected.size()));

        std::vector<Point> distinct_points;
        for (const auto& [point, value] : expected) {
            (void)value;
            distinct_points.push_back(point);
        }

        for (int operation = 0; operation < 500; operation++) {
            if ((random() & 1) == 0) {
                const Point point =
                    distinct_points[std::size_t(random() % distinct_points.size())];
                const long long value = static_cast<long long>(random() % 101) - 50;
                fenwick.add(point.first, point.second, value);
                expected[point] += value;
            } else {
                int x_lower = int(random() % 25) - 12;
                int x_upper = int(random() % 25) - 12;
                int y_lower = int(random() % 25) - 12;
                int y_upper = int(random() % 25) - 12;
                if (x_upper < x_lower) std::swap(x_lower, x_upper);
                if (y_upper < y_lower) std::swap(y_lower, y_upper);
                assert(
                    fenwick.sum(x_lower, x_upper, y_lower, y_upper) ==
                    rectangle_sum(expected, x_lower, x_upper, y_lower, y_upper)
                );
                assert(
                    fenwick.sum(x_upper, y_upper) ==
                    rectangle_sum(expected, -100, x_upper, -100, y_upper)
                );
            }
        }
    }
}

struct Query {
    int type;
    int first;
    int second;
    int third;
    int fourth;
    long long value;
};

}  // namespace

template <class T>
void test_cancellation() {
    using Tree = m1une::ds::FenwickTree2D<T>;
    const T hi = std::numeric_limits<T>::max();
    std::vector<typename Tree::weighted_point_type> points;
    points.emplace_back(0, 0, -hi);
    points.emplace_back(0, 1, hi);
    points.emplace_back(1, 1, hi);
    Tree tree(points);
    assert(tree.sum(1, 2, 1, 2) == hi);
    m1une::ds::DenseFenwickTree2D<T> dense(2, 2);
    for (auto [x, y, w] : points) dense.add(x, y, w);
    assert(dense.sum(1, 2, 1, 2) == hi && dense.sum(2, 2) == hi);
    tree.add(0, 0, hi);
    assert(tree.sum(1, 2, 1, 2) == hi && tree.sum(0, 1, 1, 2) == hi);
}

int main() {
    test_cancellation<int>();
    test_cancellation<long long>();
    m1une::utilities::FastInput fast_input;
    m1une::utilities::FastOutput fast_output;

    test_dense();
    test_edge_cases();
    test_randomized();

    int point_count, query_count;
    fast_input >> point_count >> query_count;
    std::vector<std::tuple<int, int, long long>> initial(
        static_cast<std::size_t>(point_count)
    );
    std::vector<Point> points;
    points.reserve(static_cast<std::size_t>(point_count + query_count));
    for (auto& [x, y, weight] : initial) {
        fast_input >> x >> y >> weight;
        points.emplace_back(x, y);
    }

    std::vector<Query> queries(static_cast<std::size_t>(query_count));
    for (Query& query : queries) {
        fast_input >> query.type;
        if (query.type == 0) {
            fast_input >> query.first >> query.second >> query.value;
            query.third = query.fourth = 0;
            points.emplace_back(query.first, query.second);
        } else {
            fast_input >> query.first >> query.second >> query.third >> query.fourth;
            query.value = 0;
        }
    }

    // Check both trees on every official case that fits a dense grid after compression.
    std::vector<int> xs, ys;
    for (auto [x, y] : points) {
        xs.push_back(x);
        ys.push_back(y);
    }
    for (auto* axis : {&xs, &ys}) {
        std::sort(axis->begin(), axis->end());
        axis->erase(std::unique(axis->begin(), axis->end()), axis->end());
    }
    auto X = [&](int x) { return int(std::lower_bound(xs.begin(), xs.end(), x) - xs.begin()); };
    auto Y = [&](int y) { return int(std::lower_bound(ys.begin(), ys.end(), y) - ys.begin()); };
    m1une::ds::DenseFenwickTree2D<long long> dense;
    if (1LL * xs.size() * ys.size() <= 2000000) {
        dense = m1une::ds::DenseFenwickTree2D<long long>(int(xs.size()), int(ys.size()));
        for (auto [x, y, w] : initial) dense.add(X(x), Y(y), w);
    }
    m1une::ds::FenwickTree2D<long long> fenwick(std::move(points));
    for (const auto& [x, y, weight] : initial) fenwick.add(x, y, weight);

    for (const Query& query : queries) {
        if (query.type == 0) {
            fenwick.add(query.first, query.second, query.value);
            if (!dense.empty()) dense.add(X(query.first), Y(query.second), query.value);
        } else {
            long long ans = fenwick.sum(
                query.first,
                query.third,
                query.second,
                query.fourth
            );
            if (!dense.empty()) {
                assert(ans == dense.sum(X(query.first), X(query.third), Y(query.second), Y(query.fourth)));
            }
            fast_output.println(ans);
        }
    }
}
