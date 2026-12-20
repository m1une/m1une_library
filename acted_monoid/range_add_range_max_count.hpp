#ifndef M1UNE_ACTED_MONOID_RANGE_ADD_RANGE_MAX_COUNT_HPP
#define M1UNE_ACTED_MONOID_RANGE_ADD_RANGE_MAX_COUNT_HPP 1

#include <functional>
#include <limits>

#include "range_add_range_min_count.hpp"

namespace m1une {
namespace acted_monoid {

template <typename T, T Id = std::numeric_limits<T>::lowest(), typename Count = long long>
using RangeAddRangeMaxCount = RangeAddRangeMinCount<T, Id, std::greater<T>, Count>;

}  // namespace acted_monoid
}  // namespace m1une

#endif  // M1UNE_ACTED_MONOID_RANGE_ADD_RANGE_MAX_COUNT_HPP
