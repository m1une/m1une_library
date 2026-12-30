#ifndef M1UNE_ACTED_MONOID_RANGE_CHMIN_RANGE_MIN_HPP
#define M1UNE_ACTED_MONOID_RANGE_CHMIN_RANGE_MIN_HPP 1

#include <limits>

#include "../monoid/min.hpp"
#include "internal/range_extremum.hpp"

namespace m1une::acted_monoid {

template <typename T, T Id = std::numeric_limits<T>::max()>
struct RangeChminRangeMin
    : internal::RangeExtremum<monoid::Min<T, Id>, monoid::Min<T, Id>> {};

}  // namespace m1une::acted_monoid

#endif  // M1UNE_ACTED_MONOID_RANGE_CHMIN_RANGE_MIN_HPP
