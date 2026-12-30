#ifndef M1UNE_ACTED_MONOID_RANGE_CHMAX_RANGE_MAX_HPP
#define M1UNE_ACTED_MONOID_RANGE_CHMAX_RANGE_MAX_HPP 1

#include <limits>

#include "../monoid/max.hpp"
#include "internal/range_extremum.hpp"

namespace m1une::acted_monoid {

template <typename T, T Id = std::numeric_limits<T>::lowest()>
struct RangeChmaxRangeMax
    : internal::RangeExtremum<monoid::Max<T, Id>, monoid::Max<T, Id>> {};

}  // namespace m1une::acted_monoid

#endif  // M1UNE_ACTED_MONOID_RANGE_CHMAX_RANGE_MAX_HPP
