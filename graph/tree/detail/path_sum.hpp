#ifndef M1UNE_TREE_DETAIL_PATH_SUM_HPP
#define M1UNE_TREE_DETAIL_PATH_SUM_HPP 1

#include <cassert>
#include <limits>
#include <type_traits>

namespace m1une::tree::internal {

// Cancel each branch's shared prefix before adding the two contributions.
// With signed weights even a single branch may exceed T before cancellation.
template <class T>
T path_sum(const T& first, const T& second, const T& above_first, const T& above_second) {
    if constexpr (std::numeric_limits<T>::is_integer && sizeof(T) <= 8) {
        using Wide = std::conditional_t<(sizeof(T) <= 4), long long, __int128_t>;
        const Wide sum = (Wide(first) - above_first) + (Wide(second) - above_second);
        assert(std::numeric_limits<T>::lowest() <= sum && sum <= std::numeric_limits<T>::max());
        return T(sum);
    } else {
        return (first - above_first) + (second - above_second);
    }
}

}  // namespace m1une::tree::internal

#endif  // M1UNE_TREE_DETAIL_PATH_SUM_HPP
