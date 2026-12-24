#ifndef M1UNE_GEOMETRY_RECTANGLE_UNION_AREA_HPP
#define M1UNE_GEOMETRY_RECTANGLE_UNION_AREA_HPP 1

#include "point.hpp"

#include <algorithm>
#include <bit>
#include <cassert>
#include <type_traits>
#include <vector>

namespace m1une {
namespace geometry {

template <Coordinate T>
struct AxisAlignedRectangle {
    T left;
    T right;
    T bottom;
    T top;

    constexpr AxisAlignedRectangle()
        : left(0), right(0), bottom(0), top(0) {}

    constexpr AxisAlignedRectangle(
        T left_value,
        T right_value,
        T bottom_value,
        T top_value
    )
        : left(left_value),
          right(right_value),
          bottom(bottom_value),
          top(top_value) {}

    friend constexpr bool operator==(
        const AxisAlignedRectangle&,
        const AxisAlignedRectangle&
    ) = default;
};

template <Coordinate T>
struct RectangleUnionStats {
    wide_type<T> area = 0;
    wide_type<T> perimeter = 0;
    int max_overlap = 0;
};

namespace rectangle_union_area_detail {

template <Coordinate T>
struct Event {
    T x;
    T bottom;
    T top;
    int delta;

    Event(T x_value, T bottom_value, T top_value, int delta_value)
        : x(x_value),
          bottom(bottom_value),
          top(top_value),
          delta(delta_value) {}
};

template <Coordinate T, bool TrackBoundary>
struct CoveredLengthTree {
    struct Profile {
        int runs = 0, maximum = 0;
        bool left = false, right = false;
    };
    struct Empty {};
    using Wide = wide_type<T>;

    int interval_count;
    const std::vector<T>& coordinates;
    std::vector<int> cover;
    std::vector<Wide> covered;
    [[no_unique_address]] std::conditional_t<TrackBoundary, std::vector<Profile>, Empty> profile;

    explicit CoveredLengthTree(const std::vector<T>& values)
        : interval_count(std::max(0, int(values.size()) - 1)),
          coordinates(values),
          cover(2 * std::bit_ceil(unsigned(interval_count)), 0),
          covered(cover.size(), Wide(0)) {
        if constexpr (TrackBoundary) profile.resize(cover.size());
    }

    void pull(int node, int left, int right) {
        if (cover[node] > 0) {
            covered[node] =
                Wide(coordinates[right]) - Wide(coordinates[left]);
        } else if (right - left == 1) {
            covered[node] = 0;
        } else {
            covered[node] = covered[2 * node] + covered[2 * node + 1];
        }
        if constexpr (TrackBoundary) {
            auto& p = profile[node];
            p.maximum = cover[node];
            p.runs = int(cover[node] > 0);
            p.left = p.right = cover[node] > 0;
            if (right - left == 1) return;
            const auto& a = profile[2 * node];
            const auto& b = profile[2 * node + 1];
            p.maximum += std::max(a.maximum, b.maximum);
            if (cover[node] == 0) {
                p.runs = a.runs + b.runs - int(a.right && b.left);
                p.left = a.left;
                p.right = b.right;
            }
        }
    }

    void add(
        int query_left,
        int query_right,
        int delta,
        int node,
        int left,
        int right
    ) {
        if (query_right <= left || right <= query_left) return;
        if (query_left <= left && right <= query_right) {
            cover[node] += delta;
            assert(cover[node] >= 0);
            pull(node, left, right);
            return;
        }
        int middle = (left + right) / 2;
        add(query_left, query_right, delta, 2 * node, left, middle);
        add(
            query_left,
            query_right,
            delta,
            2 * node + 1,
            middle,
            right
        );
        pull(node, left, right);
    }

    void add(int left, int right, int delta) {
        if (left >= right) return;
        assert(0 <= left && left < right && right <= interval_count);
        add(left, right, delta, 1, 0, interval_count);
    }

    Wide length() const {
        return interval_count == 0 ? Wide(0) : covered[1];
    }
};

template <bool TrackBoundary, Coordinate T>
RectangleUnionStats<T> sweep(
    const std::vector<AxisAlignedRectangle<T>>& rectangles
) {
    using Wide = wide_type<T>;
    RectangleUnionStats<T> result;

    std::vector<Event<T>> events;
    std::vector<T> y_coordinates;
    events.reserve(2 * rectangles.size());
    y_coordinates.reserve(2 * rectangles.size());
    for (const AxisAlignedRectangle<T>& rectangle : rectangles) {
        assert(rectangle.left <= rectangle.right);
        assert(rectangle.bottom <= rectangle.top);
        if (
            rectangle.left == rectangle.right ||
            rectangle.bottom == rectangle.top
        ) {
            continue;
        }
        events.emplace_back(
            rectangle.left,
            rectangle.bottom,
            rectangle.top,
            1
        );
        events.emplace_back(
            rectangle.right,
            rectangle.bottom,
            rectangle.top,
            -1
        );
        y_coordinates.push_back(rectangle.bottom);
        y_coordinates.push_back(rectangle.top);
    }
    if (events.empty()) return result;

    std::sort(y_coordinates.begin(), y_coordinates.end());
    y_coordinates.erase(
        std::unique(y_coordinates.begin(), y_coordinates.end()),
        y_coordinates.end()
    );
    std::sort(events.begin(), events.end(), [](const Event<T>& a, const Event<T>& b) {
        if constexpr (TrackBoundary) {
            // Add before removing to cancel shared vertical boundaries.
            if (a.x == b.x) return a.delta > b.delta;
        }
        return a.x < b.x;
    });

    CoveredLengthTree<T, TrackBoundary> tree(y_coordinates);
    T previous_x = events.front().x;
    int event_index = 0;
    while (event_index < int(events.size())) {
        T x = events[event_index].x;
        Wide dx = Wide(x) - Wide(previous_x);
        result.area += tree.length() * dx;
        if constexpr (TrackBoundary) {
            result.perimeter += Wide(2 * tree.profile[1].runs) * dx;
            // Read the maximum only on a slab of positive width.
            if (previous_x < x) {
                result.max_overlap = std::max(result.max_overlap, tree.profile[1].maximum);
            }
        }

        int next = event_index;
        while (next < int(events.size()) && events[next].x == x) {
            int bottom = int(
                std::lower_bound(
                    y_coordinates.begin(),
                    y_coordinates.end(),
                    events[next].bottom
                ) - y_coordinates.begin()
            );
            int top = int(
                std::lower_bound(
                    y_coordinates.begin(),
                    y_coordinates.end(),
                    events[next].top
                ) - y_coordinates.begin()
            );
            if constexpr (TrackBoundary) {
                Wide before = tree.length();
                tree.add(bottom, top, events[next].delta);
                Wide after = tree.length();
                result.perimeter += events[next].delta > 0 ? after - before : before - after;
            } else {
                tree.add(bottom, top, events[next].delta);
            }
            next++;
        }
        previous_x = x;
        event_index = next;
    }
    return result;
}

}  // namespace rectangle_union_area_detail

template <Coordinate T>
wide_type<T> rectangle_union_area(
    const std::vector<AxisAlignedRectangle<T>>& rectangles
) {
    return rectangle_union_area_detail::sweep<false>(rectangles).area;
}

template <Coordinate T>
RectangleUnionStats<T> rectangle_union_stats(
    const std::vector<AxisAlignedRectangle<T>>& rectangles
) {
    return rectangle_union_area_detail::sweep<true>(rectangles);
}

}  // namespace geometry
}  // namespace m1une

#endif  // M1UNE_GEOMETRY_RECTANGLE_UNION_AREA_HPP
