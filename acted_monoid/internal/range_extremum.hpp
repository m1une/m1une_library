#ifndef M1UNE_ACTED_MONOID_INTERNAL_RANGE_EXTREMUM_HPP
#define M1UNE_ACTED_MONOID_INTERNAL_RANGE_EXTREMUM_HPP 1

namespace m1une::acted_monoid::internal {

// Both chmin and chmax are monotone, so applying either to an extremum
// gives the extremum after the update. No second extremum is needed.
template <class Aggregate, class Update>
struct RangeExtremum : Aggregate {
    using value_type = typename Aggregate::value_type;
    using operator_type = typename Update::value_type;
    static constexpr bool operator_commutative = true;

    static constexpr operator_type op_id() {
        return Update::id();
    }

    static constexpr operator_type op_comp(const operator_type& f, const operator_type& g) {
        return Update::op(f, g);
    }

    static constexpr value_type mapping(const operator_type& f, const value_type& x) {
        if (x == Aggregate::id()) return x;
        return Update::op(f, x);
    }
};

}  // namespace m1une::acted_monoid::internal

#endif  // M1UNE_ACTED_MONOID_INTERNAL_RANGE_EXTREMUM_HPP
