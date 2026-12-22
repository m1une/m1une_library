#ifndef M1UNE_STATIC_RECTANGLE_COUNT_HPP
#define M1UNE_STATIC_RECTANGLE_COUNT_HPP 1

#include <cassert>
#include <tuple>
#include <utility>
#include <vector>

#include "../detail/static_rectangle_coordinates.hpp"
#include "../wavelet_matrix/wavelet_matrix.hpp"

namespace m1une {
namespace ds {

template <class X, class Y = X>
class StaticRectangleCount {
   public:
    using x_type = X;
    using y_type = Y;
    using point_type = std::pair<X, Y>;

   private:
    detail::StaticRectangleCoordinates<X, Y> _coordinates;
    WaveletMatrix<int> _matrix;

   public:
    StaticRectangleCount() = default;

    explicit StaticRectangleCount(const std::vector<point_type>& points) {
        build(points);
    }

    StaticRectangleCount(
        const std::vector<X>& x_coordinates,
        const std::vector<Y>& y_coordinates
    ) {
        build(x_coordinates, y_coordinates);
    }

    void build(std::vector<point_type> points) {
        _matrix = WaveletMatrix<int>(_coordinates.build(points));
    }

    void build(
        const std::vector<X>& x_coordinates,
        const std::vector<Y>& y_coordinates
    ) {
        assert(x_coordinates.size() == y_coordinates.size());
        std::vector<point_type> points;
        points.reserve(x_coordinates.size());
        for (int index = 0; index < int(x_coordinates.size()); index++) {
            points.emplace_back(x_coordinates[index], y_coordinates[index]);
        }
        build(std::move(points));
    }

    int size() const {
        return _matrix.size();
    }

    bool empty() const {
        return size() == 0;
    }

    int count(
        const X& left,
        const X& right,
        const Y& lower,
        const Y& upper
    ) const {
        auto [l, r, d, u] = _coordinates.bounds(left, right, lower, upper);
        return _matrix.range_freq(l, r, d, u);
    }
};

}  // namespace ds
}  // namespace m1une

#endif  // M1UNE_STATIC_RECTANGLE_COUNT_HPP
