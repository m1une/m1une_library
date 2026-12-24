#define PROBLEM "https://judge.yosupo.jp/problem/area_of_union_of_rectangles"

#include "../../geometry/rectangle_union_area.hpp"
#include "../../utilities/fast_io.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <vector>

namespace {

using Rectangle = m1une::geometry::AxisAlignedRectangle<long long>;

void check(const std::vector<Rectangle>& rectangles) {
    int count[18][18]{};
    for (auto box : rectangles) {
        for (int x = int(box.left); x < box.right; ++x) {
            for (int y = int(box.bottom); y < box.top; ++y) ++count[x + 9][y + 9];
        }
    }
    int area = 0, perimeter = 0, overlap = 0;
    for (int x = 1; x <= 16; ++x) {
        for (int y = 1; y <= 16; ++y) if (count[x][y]) {
            ++area;
            perimeter += !count[x - 1][y] + !count[x + 1][y];
            perimeter += !count[x][y - 1] + !count[x][y + 1];
            overlap = std::max(overlap, count[x][y]);
        }
    }
    auto stats = m1une::geometry::rectangle_union_stats(rectangles);
    assert(stats.area == area && stats.perimeter == perimeter && stats.max_overlap == overlap);
    assert(m1une::geometry::rectangle_union_area(rectangles) == stats.area);
}

void test_edge_cases() {
    Rectangle ordered(1, 4, 2, 8);
    assert(ordered.left == 1);
    assert(ordered.right == 4);
    assert(ordered.bottom == 2);
    assert(ordered.top == 8);

    std::vector<Rectangle> rectangles;
    assert(m1une::geometry::rectangle_union_area(rectangles) == 0);

    rectangles.emplace_back(0, 4, 0, 3);
    rectangles.emplace_back(2, 6, 1, 5);
    assert(m1une::geometry::rectangle_union_area(rectangles) == 24);

    rectangles.emplace_back(1, 1, 1, 10);
    rectangles.emplace_back(-5, 8, 2, 2);
    assert(m1une::geometry::rectangle_union_area(rectangles) == 24);

    std::vector<Rectangle> frame;
    check(frame);
    frame.emplace_back(0, 4, 0, 1);
    frame.emplace_back(0, 4, 3, 4);
    frame.emplace_back(0, 1, 1, 3);
    frame.emplace_back(3, 4, 1, 3);
    check(frame);
    frame.push_back(frame.front());
    frame.emplace_back(4, 5, 0, 1);
    frame.emplace_back(1, 1, 0, 7);
    check(frame);

    std::vector<Rectangle> large;
    large.emplace_back(
        -4'000'000'000LL,
        4'000'000'000LL,
        -3'000'000'000LL,
        3'000'000'000LL
    );
    __int128 expected = __int128(8'000'000'000LL) * 6'000'000'000LL;
    assert(m1une::geometry::rectangle_union_area(large) == expected);
    auto stats = m1une::geometry::rectangle_union_stats(large);
    assert(stats.area == expected && stats.perimeter == 28'000'000'000LL);
}

void test_randomized() {
    std::uint64_t state = 1414213562ULL;
    auto random = [&]() {
        state ^= state << 7;
        state ^= state >> 9;
        return state;
    };

    for (int trial = 0; trial < 5000; trial++) {
        int count = int(random() % 15);
        std::vector<Rectangle> rectangles;
        for (int i = 0; i < count; i++) {
            long long left = static_cast<long long>(random() % 16) - 8;
            long long right = static_cast<long long>(random() % 16) - 8;
            long long bottom = static_cast<long long>(random() % 16) - 8;
            long long top = static_cast<long long>(random() % 16) - 8;
            if (right < left) std::swap(left, right);
            if (top < bottom) std::swap(bottom, top);
            rectangles.emplace_back(left, right, bottom, top);
        }
        check(rectangles);
    }
}

}  // namespace

int main() {
    test_edge_cases();
    test_randomized();

    m1une::utilities::FastInput input;
    m1une::utilities::FastOutput output;

    int n = 0;
    input.read(n);
    std::vector<Rectangle> rectangles;
    rectangles.reserve(n);
    for (int i = 0; i < n; i++) {
        long long left = 0, bottom = 0, right = 0, top = 0;
        input.read(left, bottom, right, top);
        rectangles.emplace_back(left, right, bottom, top);
    }
    auto stats = m1une::geometry::rectangle_union_stats(rectangles);
    long long answer = static_cast<long long>(stats.area);
    output.println(answer);
}
