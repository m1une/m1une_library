#define PROBLEM "https://judge.yosupo.jp/problem/static_range_frequency"

#include "../../../ds/range_query/static_rectangle_count.hpp"
#include "../../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <vector>

namespace {

using Query = m1une::ds::StaticRectangleCount<int>;

void randomized_test() {
    Query query;
    assert(query.empty());
    assert(query.count(-1, 1, -1, 1) == 0);

    std::mt19937 random(941);
    for (int trial = 0; trial < 200; trial++) {
        int n = trial % 100;
        std::vector<Query::point_type> points;
        std::vector<int> xs, ys;
        for (int i = 0; i < n; i++) {
            int x = trial % 3 == 0 ? 0 : int(random() % 5) - 2;
            int y = trial % 7 == 0 ? 0 : int(random() % 9) - 4;
            points.emplace_back(x, y);
            xs.push_back(x);
            ys.push_back(y);
        }
        query.build(points);
        const Query parallel(xs, ys);
        assert(query.size() == n);
        assert(query.empty() == (n == 0));
        auto bound = [&]() { return int(random() % 13) - 6; };
        for (int i = 0; i < 200; i++) {
            int l = bound(), r = bound(), d = bound(), u = bound();
            if (l > r) std::swap(l, r);
            if (d > u) std::swap(d, u);
            int expected = 0;
            for (auto [x, y] : points) {
                expected += l <= x && x < r && d <= y && y < u;
            }
            assert(query.count(l, r, d, u) == expected);
            assert(parallel.count(l, r, d, u) == expected);
        }
    }
}

}  // namespace

int main() {
    randomized_test();
    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;
    int n, q;
    input >> n >> q;
    std::vector<Query::point_type> points;
    points.reserve(n);
    for (int i = 0; i < n; i++) {
        int value;
        input >> value;
        points.emplace_back(value, i);
    }
    const Query query(points);
    while (q--) {
        int l, r, value;
        input >> l >> r >> value;
        output << query.count(value, value + 1, l, r) << '\n';
    }
}
