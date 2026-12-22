#ifndef M1UNE_DS_DETAIL_FENWICK_VALUE_HPP
#define M1UNE_DS_DETAIL_FENWICK_VALUE_HPP 1

#include <type_traits>

namespace m1une::ds::detail {

// Signed Fenwick cells and partial sums can exceed T before cancellation.
// Compute modulo 2^w and convert back to T only at the public boundary.
template <class T, bool = std::is_integral_v<T> && std::is_signed_v<T>>
struct FenwickValue {
    using type = T;
};

template <class T>
struct FenwickValue<T, true> {
    using type = std::make_unsigned_t<T>;
};

}  // namespace m1une::ds::detail

#endif  // M1UNE_DS_DETAIL_FENWICK_VALUE_HPP
