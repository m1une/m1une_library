#ifndef M1UNE_DS_FENWICK_TREE_2D_HPP
#define M1UNE_DS_FENWICK_TREE_2D_HPP 1

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <numeric>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

#include "../detail/fenwick_value.hpp"

namespace m1une {
namespace ds {

template <class T, class X = int, class Y = X>
class FenwickTree2D {
   public:
    using value_type = T;
    using point_type = std::pair<X, Y>;
    using weighted_point_type = std::tuple<X, Y, T>;

   private:
    using Cell = typename detail::FenwickValue<T>::type;
    std::vector<point_type> _points;
    std::vector<X> _xs;
    std::vector<std::vector<Y>> _ys;
    std::vector<std::vector<Cell>> _data;

    static std::vector<point_type> normalize_points(
        std::vector<point_type> points
    ) {
        std::sort(points.begin(), points.end());
        points.erase(std::unique(points.begin(), points.end()), points.end());
        return points;
    }

    template <class Point>
    void build_rows(const std::vector<Point>& points) {
        _xs.clear();
        for (const auto& point : _points) {
            if (_xs.empty() || _xs.back() != point.first) _xs.push_back(point.first);
        }
        const std::size_t n = _xs.size();
        _ys.assign(n + 1, {});
        _data.assign(n + 1, {});
        std::vector<std::size_t> order(points.size());
        std::iota(order.begin(), order.end(), std::size_t(0));
        std::sort(order.begin(), order.end(), [&](std::size_t i, std::size_t j) {
            return std::get<1>(points[i]) < std::get<1>(points[j]);
        });

        // All rows receive their y-coordinates in sorted order. Count each
        // distinct y once per row so duplicate-heavy inputs stay compact.
        std::vector<std::size_t> row(points.size()), count(n + 1), last(n + 1, points.size());
        for (auto i : order) {
            const auto& x = std::get<0>(points[i]);
            row[i] = std::lower_bound(_xs.begin(), _xs.end(), x) - _xs.begin() + 1;
            for (auto k = row[i]; k <= n; k += k & -k) {
                if (last[k] != points.size() &&
                    std::get<1>(points[last[k]]) == std::get<1>(points[i])) break;
                ++count[k];
                last[k] = i;
            }
        }
        for (std::size_t k = 1; k <= n; ++k) {
            _ys[k].reserve(count[k]);
            _data[k].assign(count[k] + 1, Cell{});
        }
        for (auto i : order) {
            const auto& y = std::get<1>(points[i]);
            for (auto k = row[i]; k <= n; k += k & -k) {
                auto& ys = _ys[k];
                if (ys.empty() || ys.back() != y) ys.push_back(y);
                if constexpr (std::is_same_v<Point, weighted_point_type>) {
                    _data[k][ys.size()] += std::get<2>(points[i]);
                }
            }
        }
        if constexpr (std::is_same_v<Point, weighted_point_type>) {
            // Linear Fenwick build in every row.
            for (auto& data : _data) {
                for (std::size_t j = 1; j < data.size(); ++j) {
                    auto parent = j + (j & -j);
                    if (parent < data.size()) data[parent] += data[j];
                }
            }
        }
    }

    Cell prefix_sum_by_x_count(std::size_t x_count, const Y& y_upper) const {
        Cell result{};
        for (std::size_t x_index = x_count; x_index > 0; x_index -= x_index & -x_index) {
            const std::vector<Y>& ys = _ys[x_index];
            std::size_t y_index = std::size_t(
                std::lower_bound(ys.begin(), ys.end(), y_upper) - ys.begin()
            );
            const std::vector<Cell>& data = _data[x_index];
            while (y_index > 0) {
                result += data[y_index];
                y_index -= y_index & -y_index;
            }
        }
        return result;
    }

    Cell prefix_sum(const X& x_upper, const Y& y_upper) const {
        const std::size_t x_count = std::size_t(
            std::lower_bound(_xs.begin(), _xs.end(), x_upper) - _xs.begin()
        );
        return prefix_sum_by_x_count(x_count, y_upper);
    }

   public:
    FenwickTree2D() : _ys(1), _data(1) {}

    explicit FenwickTree2D(std::vector<point_type> points) {
        build(std::move(points));
    }

    explicit FenwickTree2D(
        const std::vector<weighted_point_type>& points
    ) {
        build(points);
    }

    void build(std::vector<point_type> points) {
        _points = normalize_points(std::move(points));
        build_rows(_points);
    }

    void build(const std::vector<weighted_point_type>& points) {
        std::vector<point_type> coordinates;
        coordinates.reserve(points.size());
        for (const auto& [x, y, value] : points) {
            (void)value;
            coordinates.emplace_back(x, y);
        }
        _points = normalize_points(std::move(coordinates));
        build_rows(points);
    }

    int size() const {
        return int(_points.size());
    }

    bool empty() const {
        return _points.empty();
    }

    int x_size() const {
        return int(_xs.size());
    }

    const std::vector<X>& xs() const {
        return _xs;
    }

    bool contains_point(const X& x, const Y& y) const {
        return std::binary_search(_points.begin(), _points.end(), point_type(x, y));
    }

    void add(const X& x, const Y& y, const T& value) {
        assert(contains_point(x, y));
        std::size_t x_index = std::size_t(
            std::lower_bound(_xs.begin(), _xs.end(), x) - _xs.begin()
        ) + 1;
        while (x_index <= _xs.size()) {
            const std::vector<Y>& ys = _ys[x_index];
            std::size_t y_index = std::size_t(
                std::lower_bound(ys.begin(), ys.end(), y) - ys.begin()
            ) + 1;
            std::vector<Cell>& data = _data[x_index];
            while (y_index < data.size()) {
                data[y_index] += value;
                y_index += y_index & -y_index;
            }
            x_index += x_index & -x_index;
        }
    }

    T sum(const X& x_upper, const Y& y_upper) const {
        return prefix_sum(x_upper, y_upper);
    }

    T sum(
        const X& x_lower,
        const X& x_upper,
        const Y& y_lower,
        const Y& y_upper
    ) const {
        assert(!(x_upper < x_lower));
        assert(!(y_upper < y_lower));
        return prefix_sum(x_upper, y_upper) -
               prefix_sum(x_lower, y_upper) -
               prefix_sum(x_upper, y_lower) +
               prefix_sum(x_lower, y_lower);
    }
};

}  // namespace ds
}  // namespace m1une

#endif  // M1UNE_DS_FENWICK_TREE_2D_HPP
