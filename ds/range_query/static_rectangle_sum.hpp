#ifndef M1UNE_STATIC_RECTANGLE_SUM_HPP
#define M1UNE_STATIC_RECTANGLE_SUM_HPP 1

#include <cassert>
#include <tuple>
#include <utility>
#include <vector>

#include "../detail/static_rectangle_coordinates.hpp"
#include "../wavelet_matrix/wavelet_matrix_sum.hpp"

namespace m1une {
namespace ds {

template <class X, class Y = X, class Sum = long long>
class StaticRectangleSum {
   public:
    using x_type = X;
    using y_type = Y;
    using sum_type = Sum;
    using weighted_point_type = std::tuple<X, Y, Sum>;

   private:
    detail::StaticRectangleCoordinates<X, Y> _coordinates;
    WaveletMatrixSum<int, Sum> _matrix;

   public:
    StaticRectangleSum() = default;

    explicit StaticRectangleSum(
        const std::vector<weighted_point_type>& points
    ) {
        build(points);
    }

    StaticRectangleSum(
        const std::vector<X>& x_coordinates,
        const std::vector<Y>& y_coordinates,
        const std::vector<Sum>& weights
    ) {
        build(x_coordinates, y_coordinates, weights);
    }

    void build(std::vector<weighted_point_type> points) {
        auto y_rank = _coordinates.build(points);
        std::vector<Sum> weights;
        weights.reserve(points.size());
        for (const auto& point : points) {
            weights.push_back(std::get<2>(point));
        }
        _matrix = WaveletMatrixSum<int, Sum>(y_rank, weights);
    }

    void build(
        const std::vector<X>& x_coordinates,
        const std::vector<Y>& y_coordinates,
        const std::vector<Sum>& weights
    ) {
        assert(x_coordinates.size() == y_coordinates.size());
        assert(x_coordinates.size() == weights.size());
        std::vector<weighted_point_type> points;
        points.reserve(x_coordinates.size());
        for (int index = 0; index < int(x_coordinates.size()); index++) {
            points.emplace_back(
                x_coordinates[index],
                y_coordinates[index],
                weights[index]
            );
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

    Sum sum(
        const X& left,
        const X& right,
        const Y& lower,
        const Y& upper
    ) const {
        auto [l, r, d, u] = _coordinates.bounds(left, right, lower, upper);
        return _matrix.range_sum(l, r, d, u);
    }
};

}  // namespace ds
}  // namespace m1une

#endif  // M1UNE_STATIC_RECTANGLE_SUM_HPP
