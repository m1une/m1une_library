#ifndef M1UNE_MONOID_BIDIRECTIONAL_HPP
#define M1UNE_MONOID_BIDIRECTIONAL_HPP 1

#include "concept.hpp"

namespace m1une::monoid {

template <IsMonoid Monoid>
struct Bidirectional {
    using T = typename Monoid::value_type;
    struct value_type {
        T forward, backward;
    };

    static constexpr bool commutative = [] {
        if constexpr (requires { Monoid::commutative; }) return Monoid::commutative;
        else return false;
    }();

    static constexpr value_type make(const T& x) { return {x, x}; }
    static constexpr value_type id() { return make(Monoid::id()); }

    static constexpr value_type op(const value_type& left, const value_type& right) {
        return {Monoid::op(left.forward, right.forward),
                Monoid::op(right.backward, left.backward)};
    }
};

}  // namespace m1une::monoid

#endif  // M1UNE_MONOID_BIDIRECTIONAL_HPP
