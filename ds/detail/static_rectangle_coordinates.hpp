#ifndef M1UNE_DS_DETAIL_STATIC_RECTANGLE_COORDINATES_HPP
#define M1UNE_DS_DETAIL_STATIC_RECTANGLE_COORDINATES_HPP 1

#include <algorithm>
#include <cassert>
#include <tuple>
#include <utility>
#include <vector>

namespace m1une::ds::detail {

template <class X, class Y>
class StaticRectangleCoordinates {
    std::vector<X> _xs;
    std::vector<Y> _ys;

    template <class T>
    static int rank(const std::vector<T>& values, const T& value) {
        return int(std::lower_bound(values.begin(), values.end(), value) -
                   values.begin());
    }

   public:
    // Sort the whole records so weights stay aligned with the returned ranks.
    template <class Point>
    std::vector<int> build(std::vector<Point>& points) {
        std::sort(points.begin(), points.end(), [](const Point& a, const Point& b) {
            return std::get<0>(a) < std::get<0>(b);
        });

        _xs.clear();
        _ys.clear();
        _xs.reserve(points.size());
        _ys.reserve(points.size());
        for (const auto& point : points) {
            _xs.push_back(std::get<0>(point));
            _ys.push_back(std::get<1>(point));
        }
        std::sort(_ys.begin(), _ys.end());
        auto equal = [](const Y& a, const Y& b) {
            return !(a < b) && !(b < a);
        };
        _ys.erase(std::unique(_ys.begin(), _ys.end(), equal), _ys.end());

        std::vector<int> ranks;
        ranks.reserve(points.size());
        for (const auto& point : points) {
            ranks.push_back(rank(_ys, std::get<1>(point)));
        }
        return ranks;
    }

    std::tuple<int, int, int, int> bounds(
        const X& left,
        const X& right,
        const Y& lower,
        const Y& upper
    ) const {
        assert(!(right < left));
        assert(!(upper < lower));
        // Keep repeated x values so both bounds land on group boundaries.
        return {rank(_xs, left), rank(_xs, right), rank(_ys, lower), rank(_ys, upper)};
    }
};

}  // namespace m1une::ds::detail

#endif  // M1UNE_DS_DETAIL_STATIC_RECTANGLE_COORDINATES_HPP
