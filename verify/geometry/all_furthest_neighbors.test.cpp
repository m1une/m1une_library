#define PROBLEM "https://judge.yosupo.jp/problem/all_furthest_neighbors"

#include "../../geometry/all_furthest_neighbors.hpp"
#include "../../geometry/convex_hull.hpp"
#include "../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <random>
#include <vector>

using Point = m1une::geometry::Point<long long>;
using m1une::geometry::all_furthest_neighbors;

void check(const std::vector<Point>& p) {
    const int n = int(p.size());
    const auto ids = all_furthest_neighbors(p);
    assert(int(ids.size()) == n);
    for (int i = 0; i < n; ++i) {
        int best = i;
        for (int k = 1; k < n; ++k) {
            const int j = (i + k) % n;
            if (distance2(p[i], p[best]) < distance2(p[i], p[j])) best = j;
        }
        assert(ids[i] == best);
    }
}

void check_polygons() {
    check({});
    check({Point(0, 0)});
    check({Point(1, 0), Point(0, 1)});
    check({Point(-4000000000LL, 0), Point(4000000000LL, 0), Point(0, 9000000000LL)});
    check({Point(1, 0), Point(0, 2), Point(-1, 0), Point(0, -2)});
    struct Tagged : Point {
        using Point::Point;
        int tag = 0;
    };
    const std::vector<Tagged> tagged = {Tagged(0, 0), Tagged(1, 0), Tagged(0, 1)};
    assert(all_furthest_neighbors(tagged)[0] == 1);

    std::mt19937 rng(1027);
    for (int t = 0; t < 800; ++t) {
        std::vector<Point> points;
        for (int i = 0; i < 40; ++i) points.emplace_back(int(rng() % 31), int(rng() % 31));
        auto p = m1une::geometry::convex_hull(points);
        std::rotate(p.begin(), p.begin() + rng() % p.size(), p.end());
        check(p);
        std::reverse(p.begin(), p.end());
        check(p);
    }
}

int main() {
    check_polygons();
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    int t;
    if (!in.read(t)) return 0;
    while (t--) {
        int n;
        in >> n;
        std::vector<Point> polygon(n);
        for (auto& p : polygon) in >> p.x >> p.y;
        out.println(all_furthest_neighbors(polygon));
    }
}
