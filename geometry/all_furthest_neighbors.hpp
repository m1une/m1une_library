#ifndef M1UNE_GEOMETRY_ALL_FURTHEST_NEIGHBORS_HPP
#define M1UNE_GEOMETRY_ALL_FURTHEST_NEIGHBORS_HPP 1

#include <cassert>
#include <limits>
#include <vector>

#include "../convex/monge/smawk.hpp"
#include "point.hpp"

namespace m1une::geometry {

// Strictly convex polygon in cyclic order. Break ties by the first index
// encountered when walking forward from each vertex, wrapping around once.
template <PointRecord P>
std::vector<int> all_furthest_neighbors(const std::vector<P>& polygon) {
    assert(polygon.size() <= std::numeric_limits<int>::max() / 2);
    const int n = int(polygon.size());
    if (n == 0) return {};
    if (n == 1) return {0};

    // Unroll the polygon. Row i can choose only columns i < j < i+n.
    // For common valid columns j < k and rows i < h, the diagonals
    // (i,j),(h,k) cross. Thus a preference for k persists in later rows.
    auto prefer = [&](int i, int j, int k) {
        if (k >= i + n) return false;
        if (j <= i) return true;
        return distance2(polygon[i], polygon[j < n ? j : j - n]) <
               distance2(polygon[i], polygon[k < n ? k : k - n]);
    };
    auto result = m1une::convex::smawk_row_select(n, 2 * n - 1, prefer);
    for (int& j : result) if (j >= n) j -= n;
    return result;
}

template <Coordinate T>
std::vector<int> all_furthest_neighbors(const std::vector<Point<T>>& polygon) {
    return all_furthest_neighbors<Point<T>>(polygon);
}

}  // namespace m1une::geometry

#endif  // M1UNE_GEOMETRY_ALL_FURTHEST_NEIGHBORS_HPP
