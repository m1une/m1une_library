#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"

#include <algorithm>
#include <limits>
#include "../../ds/segtree/segtree.hpp"
#include <vector>
#include "../../ds/segtree/lazy_segtree.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <tuple>

#include "../../ds/segtree/dynamic_lazy_segtree.hpp"
#include "../../acted_monoid/range_add_range_max_count.hpp"

#include "../../acted_monoid/concept.hpp"
#include "../../acted_monoid/range_add_range_arg_max.hpp"
#include "../../acted_monoid/range_add_range_arg_min.hpp"
#include "../../acted_monoid/range_add_range_max.hpp"
#include "../../acted_monoid/range_add_range_min.hpp"
#include "../../acted_monoid/range_add_range_min_count.hpp"
#include "../../acted_monoid/range_add_range_sum.hpp"
#include "../../acted_monoid/range_affine_range_min_max.hpp"
#include "../../acted_monoid/range_affine_range_sum.hpp"
#include "../../acted_monoid/range_affine_range_sum_of_squares.hpp"
#include "../../acted_monoid/range_linear_add_range_sum.hpp"
#include "../../acted_monoid/range_linear_update_range_sum.hpp"
#include "../../acted_monoid/range_linear_update_range_min_max.hpp"
#include "../../acted_monoid/range_bitwise_and_or_xor_range_sum.hpp"
#include "../../acted_monoid/range_flip_range_binary_inversion.hpp"
#include "../../acted_monoid/range_flip_range_sum.hpp"
#include "../../acted_monoid/range_mul_range_sum.hpp"
#include "../../acted_monoid/range_or_range_sum.hpp"
#include "../../acted_monoid/range_update_range_longest_true.hpp"
#include "../../acted_monoid/range_update_range_max.hpp"
#include "../../acted_monoid/range_update_range_max_subarray.hpp"
#include "../../acted_monoid/range_update_range_min.hpp"
#include "../../acted_monoid/range_update_range_product.hpp"
#include "../../acted_monoid/range_update_range_sum.hpp"
#include "../../acted_monoid/range_xor_range_sum.hpp"
#include "../../acted_monoid/range_xor_range_xor.hpp"
#include "../../acted_monoid/wrapper.hpp"
#include "../../beats_acted_monoid/concept.hpp"
#include "../../beats_acted_monoid/wrapper.hpp"
#include "../../monoid/add.hpp"
#include "../../monoid/affine.hpp"
#include "../../monoid/and.hpp"
#include "../../monoid/arg_max.hpp"
#include "../../monoid/arg_min.hpp"
#include "../../monoid/binary_inversion.hpp"
#include "../../monoid/bottom_k.hpp"
#include "../../monoid/bracket.hpp"
#include "../../monoid/concept.hpp"
#include "../../monoid/gcd.hpp"
#include "../../monoid/longest_same.hpp"
#include "../../monoid/longest_true.hpp"
#include "../../monoid/matrix.hpp"
#include "../../monoid/max.hpp"
#include "../../monoid/max_count.hpp"
#include "../../monoid/max_plus_matrix.hpp"
#include "../../monoid/max_subarray.hpp"
#include "../../monoid/min.hpp"
#include "../../monoid/min_count.hpp"
#include "../../monoid/min_max.hpp"
#include "../../monoid/min_plus_matrix.hpp"
#include "../../monoid/min_subarray.hpp"
#include "../../monoid/mul.hpp"
#include "../../monoid/power.hpp"
#include "../../monoid/or.hpp"
#include "../../monoid/permutation.hpp"
#include "../../monoid/rolling_hash.hpp"
#include "../../monoid/strict_max2.hpp"
#include "../../monoid/strict_min2.hpp"
#include "../../monoid/top_k.hpp"
#include "../../monoid/top_k_count.hpp"
#include "../../monoid/update.hpp"
#include "../../monoid/wrapper.hpp"
#include "../../monoid/xor.hpp"

namespace {

struct ContestMonoid {
    using value_type = int;

    static constexpr int id() {
        return 0;
    }
    static constexpr int op(const int& a, const int& b) {
        return a + b;
    }
};

struct ContestActedMonoid {
    using value_type = int;
    using operator_type = int;

    static constexpr int id() {
        return 0;
    }
    static constexpr int op(const int& a, const int& b) {
        return a + b;
    }
    static constexpr int op_id() {
        return 0;
    }
    static constexpr int op_comp(const int& f, const int& g) {
        return f + g;
    }
    static constexpr int mapping(const int& f, const int& x) {
        return f + x;
    }
};

constexpr auto int_add = [](const int& a, const int& b) { return a + b; };
constexpr auto int_zero = [] { return 0; };
constexpr auto int_mapping = [](const int& f, const int& x) { return f + x; };
constexpr auto always_applicable = [](const int&, const int&) { return true; };

using DefaultMonoidWrapper = m1une::monoid::Wrapper<int, int_add, int_zero>;
using CommutativeMonoidWrapper = m1une::monoid::Wrapper<int, int_add, int_zero, true>;
using DefaultActedWrapper =
    m1une::acted_monoid::Wrapper<int, int, int_add, int_zero, int_add, int_zero, int_mapping>;
using CommutativeActedWrapper =
    m1une::acted_monoid::Wrapper<int, int, int_add, int_zero, int_add, int_zero, int_mapping, true>;
using CommutativeOperatorActedWrapper =
    m1une::acted_monoid::Wrapper<int, int, int_add, int_zero, int_add, int_zero, int_mapping, false, true>;
using DefaultBeatsWrapper = m1une::beats_acted_monoid::Wrapper<
    int, int, int_add, int_zero, int_add, int_zero, int_mapping, always_applicable>;
using CommutativeBeatsWrapper = m1une::beats_acted_monoid::Wrapper<
    int, int, int_add, int_zero, int_add, int_zero, int_mapping, always_applicable,
    nullptr, nullptr, nullptr, nullptr, nullptr, true>;
using CommutativeOperatorBeatsWrapper = m1une::beats_acted_monoid::Wrapper<
    int, int, int_add, int_zero, int_add, int_zero, int_mapping, always_applicable,
    nullptr, nullptr, nullptr, nullptr, nullptr, false, true>;

static_assert(m1une::monoid::IsMonoid<ContestMonoid>);
static_assert(m1une::acted_monoid::IsActedMonoid<ContestActedMonoid>);
static_assert(
    m1une::beats_acted_monoid::IsBeatsActedMonoid<DefaultBeatsWrapper>
);

static_assert(m1une::monoid::Add<int>::commutative);
static_assert(m1une::monoid::And<int>::commutative);
static_assert(m1une::monoid::BottomK<int, 2>::commutative);
static_assert(m1une::monoid::Gcd<int>::commutative);
static_assert(m1une::monoid::Max<int>::commutative);
static_assert(m1une::monoid::MaxCount<int>::commutative);
static_assert(m1une::monoid::Min<int>::commutative);
static_assert(m1une::monoid::MinCount<int>::commutative);
static_assert(m1une::monoid::MinMax<int>::commutative);
static_assert(m1une::monoid::Mul<int>::commutative);
static_assert(m1une::monoid::Or<int>::commutative);
static_assert(m1une::monoid::StrictMax2<int>::commutative);
static_assert(m1une::monoid::StrictMin2<int>::commutative);
static_assert(m1une::monoid::TopK<int, 2>::commutative);
static_assert(m1une::monoid::TopKCount<int, 2>::commutative);
static_assert(m1une::monoid::Xor<int>::commutative);
static_assert(CommutativeMonoidWrapper::commutative);

static_assert(!m1une::monoid::Affine<int>::commutative);
static_assert(!m1une::monoid::ArgMax<int>::commutative);
static_assert(!m1une::monoid::ArgMin<int>::commutative);
static_assert(!m1une::monoid::BinaryInversion<int>::commutative);
static_assert(!m1une::monoid::Bracket::commutative);
static_assert(!m1une::monoid::LongestSame<int>::commutative);
static_assert(!m1une::monoid::LongestTrue::commutative);
static_assert(!m1une::monoid::Matrix<int, 2>::commutative);
static_assert(!m1une::monoid::MaxPlusMatrix<int, 2>::commutative);
static_assert(!m1une::monoid::MaxSubarray<int>::commutative);
static_assert(!m1une::monoid::MinPlusMatrix<int, 2>::commutative);
static_assert(!m1une::monoid::MinSubarray<int>::commutative);
static_assert(!m1une::monoid::Permutation<3>::commutative);
static_assert(!m1une::monoid::RollingHash<>::commutative);
static_assert(!m1une::monoid::Update<int>::commutative);
static_assert(!DefaultMonoidWrapper::commutative);

static_assert(m1une::acted_monoid::RangeAddRangeMax<int>::commutative);
static_assert(m1une::acted_monoid::RangeAddRangeMin<int>::commutative);
static_assert(m1une::acted_monoid::RangeAddRangeMaxCount<int>::commutative);
static_assert(m1une::acted_monoid::RangeAddRangeMaxCount<int>::operator_commutative);
static_assert(m1une::acted_monoid::RangeAddRangeMinCount<int>::commutative);
static_assert(m1une::acted_monoid::RangeAddRangeSum<int>::commutative);
static_assert(m1une::acted_monoid::RangeAffineRangeMinMax<int>::commutative);
static_assert(m1une::acted_monoid::RangeAffineRangeSum<int>::commutative);
static_assert(m1une::acted_monoid::RangeAffineRangeSumOfSquares<int>::commutative);
static_assert(m1une::acted_monoid::RangeLinearUpdateRangeMinMax<int>::commutative);
static_assert(m1une::acted_monoid::RangeBitwiseAndOrXorRangeSum<int>::commutative);
static_assert(m1une::acted_monoid::RangeFlipRangeSum<int>::commutative);
static_assert(m1une::acted_monoid::RangeMulRangeSum<int>::commutative);
static_assert(m1une::acted_monoid::RangeOrRangeSum<int>::commutative);
static_assert(m1une::acted_monoid::RangeUpdateRangeMax<int>::commutative);
static_assert(m1une::acted_monoid::RangeUpdateRangeMin<int>::commutative);
static_assert(m1une::acted_monoid::RangeUpdateRangeProduct<m1une::monoid::Add<int>>::commutative);
static_assert(m1une::acted_monoid::RangeUpdateRangeSum<int>::commutative);
static_assert(m1une::acted_monoid::RangeXorRangeSum<int>::commutative);
static_assert(m1une::acted_monoid::RangeXorRangeXor<int>::commutative);
static_assert(CommutativeActedWrapper::commutative);
static_assert(CommutativeBeatsWrapper::commutative);

static_assert(!m1une::acted_monoid::RangeAddRangeArgMax<int>::commutative);
static_assert(!m1une::acted_monoid::RangeAddRangeArgMin<int>::commutative);
static_assert(!m1une::acted_monoid::RangeLinearAddRangeSum<int>::commutative);
static_assert(!m1une::acted_monoid::RangeLinearUpdateRangeSum<int>::commutative);
static_assert(!m1une::acted_monoid::RangeFlipRangeBinaryInversion<int>::commutative);
static_assert(!m1une::acted_monoid::RangeUpdateRangeLongestTrue::commutative);
static_assert(!m1une::acted_monoid::RangeUpdateRangeMaxSubarray<int>::commutative);
static_assert(!m1une::acted_monoid::RangeUpdateRangeProduct<m1une::monoid::Affine<int>>::commutative);
static_assert(!m1une::acted_monoid::RangeUpdateRangeProduct<ContestMonoid>::commutative);
static_assert(!DefaultActedWrapper::commutative);
static_assert(!DefaultBeatsWrapper::commutative);

static_assert(m1une::acted_monoid::RangeAddRangeArgMax<int>::operator_commutative);
static_assert(m1une::acted_monoid::RangeAddRangeArgMin<int>::operator_commutative);
static_assert(m1une::acted_monoid::RangeAddRangeMax<int>::operator_commutative);
static_assert(m1une::acted_monoid::RangeAddRangeMin<int>::operator_commutative);
static_assert(m1une::acted_monoid::RangeAddRangeMinCount<int>::operator_commutative);
static_assert(m1une::acted_monoid::RangeAddRangeSum<int>::operator_commutative);
static_assert(m1une::acted_monoid::RangeLinearAddRangeSum<int>::operator_commutative);
static_assert(m1une::acted_monoid::RangeFlipRangeBinaryInversion<int>::operator_commutative);
static_assert(m1une::acted_monoid::RangeFlipRangeSum<int>::operator_commutative);
static_assert(m1une::acted_monoid::RangeMulRangeSum<int>::operator_commutative);
static_assert(m1une::acted_monoid::RangeOrRangeSum<int>::operator_commutative);
static_assert(m1une::acted_monoid::RangeXorRangeSum<int>::operator_commutative);
static_assert(m1une::acted_monoid::RangeXorRangeXor<int>::operator_commutative);
static_assert(CommutativeOperatorActedWrapper::operator_commutative);
static_assert(CommutativeOperatorBeatsWrapper::operator_commutative);

static_assert(!m1une::acted_monoid::RangeAffineRangeMinMax<int>::operator_commutative);
static_assert(!m1une::acted_monoid::RangeAffineRangeSum<int>::operator_commutative);
static_assert(!m1une::acted_monoid::RangeAffineRangeSumOfSquares<int>::operator_commutative);
static_assert(!m1une::acted_monoid::RangeLinearUpdateRangeMinMax<int>::operator_commutative);
static_assert(!m1une::acted_monoid::RangeLinearUpdateRangeSum<int>::operator_commutative);
static_assert(!m1une::acted_monoid::RangeBitwiseAndOrXorRangeSum<int>::operator_commutative);
static_assert(!m1une::acted_monoid::RangeUpdateRangeLongestTrue::operator_commutative);
static_assert(!m1une::acted_monoid::RangeUpdateRangeMax<int>::operator_commutative);
static_assert(!m1une::acted_monoid::RangeUpdateRangeMaxSubarray<int>::operator_commutative);
static_assert(!m1une::acted_monoid::RangeUpdateRangeMin<int>::operator_commutative);
static_assert(
    !m1une::acted_monoid::RangeUpdateRangeProduct<m1une::monoid::Add<int>>::operator_commutative);
static_assert(!m1une::acted_monoid::RangeUpdateRangeSum<int>::operator_commutative);
static_assert(!DefaultActedWrapper::operator_commutative);
static_assert(!DefaultBeatsWrapper::operator_commutative);
static_assert(!CommutativeActedWrapper::operator_commutative);
static_assert(!CommutativeBeatsWrapper::operator_commutative);
static_assert(!CommutativeOperatorActedWrapper::commutative);
static_assert(!CommutativeOperatorBeatsWrapper::commutative);

// Generate reachable aggregates, including the empty product. Project node
// fields into comparable values so the library types need no equality operator.
std::mt19937 rng(42);

int small() { return int(rng() % 7) - 3; }

template <class M, class Leaf>
auto segment(Leaf leaf) {
    auto x = M::id();
    for (int n = rng() % 9; n > 0; --n) x = M::op(x, leaf());
    return x;
}

template <class M, class Leaf, class Key = std::identity>
void check_monoid(Leaf leaf, Key key = {}) {
    auto x = segment<M>(leaf), y = segment<M>(leaf), z = segment<M>(leaf);
    assert(key(M::op(M::id(), x)) == key(x));
    assert(key(M::op(x, M::id())) == key(x));
    assert(key(M::op(M::op(x, y), z)) == key(M::op(x, M::op(y, z))));
    if constexpr (M::commutative) assert(key(M::op(x, y)) == key(M::op(y, x)));
}

template <class A, class Leaf, class Update, class Key = std::identity>
void check_action(Leaf leaf, Update update, Key key = {}) {
    check_monoid<A>(leaf, key);
    auto x = segment<A>(leaf), y = segment<A>(leaf);
    using F = typename A::operator_type;
    F f = update(), g = update(), h = update();
    assert(A::op_comp(A::op_id(), f) == f);
    assert(A::op_comp(f, A::op_id()) == f);
    assert(A::op_comp(f, A::op_comp(g, h)) == A::op_comp(A::op_comp(f, g), h));
    if constexpr (A::operator_commutative) assert(A::op_comp(f, g) == A::op_comp(g, f));
    assert(key(A::mapping(A::op_id(), x)) == key(x));
    assert(key(A::mapping(f, A::id())) == key(A::id()));
    assert(key(A::mapping(A::op_comp(f, g), x)) == key(A::mapping(f, A::mapping(g, x))));
    F right = f;
    if constexpr (requires { A::op_shift(f, x.size); }) right = A::op_shift(f, x.size);
    assert(key(A::mapping(f, A::op(x, y))) == key(A::op(A::mapping(f, x), A::mapping(right, y))));
}

void test_laws() {
    namespace M = m1une::monoid;
    namespace A = m1une::acted_monoid;
    auto freq = [] { return std::pair<int, long long>{small(), 1 + rng() % 5}; };
    auto pair = [] { return std::pair<int, int>{small(), small()}; };
    auto sum = [](auto x) { return std::tuple(x.sum, x.size); };
    auto linear = [](auto x) { return std::tuple(x.sum, x.size, x.ord_sum); };
    auto run = [](auto x) { return std::tuple(x.len, x.max_len, x.l_len, x.r_len); };
    for (int i = 0; i < 1000; ++i) {
        check_monoid<M::Add<int>>(small);
        check_monoid<M::Affine<int>>(pair);
        check_monoid<M::MinCount<int>>(freq);
        check_monoid<M::MaxCount<int>>(freq);
        using Top = M::TopKCount<int, 3>;
        check_monoid<Top>([] { return Top::make(small()); });
        using Same = M::LongestSame<int>;
        check_monoid<Same>([] { return Same::make(small()); }, [run](auto x) {
            return std::tuple(run(x), x.l_val, x.r_val);
        });
        check_action<A::RangeAddRangeMinCount<int>>(freq, small);
        check_action<A::RangeAddRangeMaxCount<int>>(freq, small);
        using Run = A::RangeUpdateRangeLongestTrue;
        check_action<Run>([] { return Run::make(rng() & 1); }, [] { return bool(rng() & 1); }, run);
        using Add = A::RangeAddRangeSum<long long>;
        using Mul = A::RangeMulRangeSum<int>;
        using Set = A::RangeUpdateRangeSum<long long>;
        using Affine = A::RangeAffineRangeSum<int>;
        using LinearAdd = A::RangeLinearAddRangeSum<int>;
        using LinearSet = A::RangeLinearUpdateRangeSum<int>;
        check_action<Add>([] { return Add::make(small()); }, small, sum);
        check_action<Mul>([] { return Mul::make(small()); }, small);
        check_action<Set>([] { return Set::make(small()); }, small, sum);
        check_action<Affine>([] { return Affine::make(small()); }, pair, sum);
        check_action<LinearAdd>([] { return LinearAdd::make(small()); }, pair, linear);
        check_action<LinearSet>([] { return LinearSet::make(small()); }, pair, linear);
    }
}

void test_large_counts() {
    namespace A = m1une::acted_monoid;
    constexpr long long n = (1LL << 40) + 3;
    using Min = A::RangeAddRangeMinCount<int>;
    using Max = A::RangeAddRangeMaxCount<int>;
    m1une::ds::DynamicLazySegtree<Min> lo(0, n, Min::make(7));
    m1une::ds::DynamicLazySegtree<Max> hi(0, n, Max::make(-7));
    assert(lo.all_prod() == Min::make(7, n));
    assert(hi.prod(0, 0) == Max::id());
    lo.apply(1, n - 1, -2);
    hi.apply(1, n - 1, 2);
    assert(lo.all_prod() == Min::make(5, n - 2));
    assert(hi.all_prod() == Max::make(-5, n - 2));
    assert(Max::op(Max::make(8), Max::op(Max::make(4), Max::make(8))) == Max::make(8, 2));
    using Run = A::RangeUpdateRangeLongestTrue;
    m1une::ds::DynamicLazySegtree<Run> runs(0, n, Run::make(true));
    runs.apply(1, 2, false);
    assert(runs.all_prod().max_len == n - 2);
    using Top = m1une::monoid::TopKCount<int, 2>;
    assert(Top::op(Top::make(1, n), Top::make(1)).front().second == n + 1);
    using Same = m1une::monoid::LongestSame<int>;
    auto x = Same::make(0);
    for (int i = 0; i < 40; ++i) x = Same::op(x, x);
    assert(x.max_len == (1LL << 40));
}

}  // namespace

template <class A>
void test_min_max_identity() {
    const int high = std::numeric_limits<int>::max();
    m1une::ds::LazySegtree<A> tree(std::vector<int>{high, 3});
    const std::pair<int, int> assign{0, 7};
    tree.apply(0, 2, assign);
    assert(tree.all_prod().max_val == 7);
    assert(tree.get(0).min_val == 7 && tree.get(1).max_val == 7);
    assert(A::mapping(assign, A::id()).max_val == A::id().max_val);
    // An update can also produce the numeric minimum identity.
    tree.apply(0, 2, std::pair<int, int>{0, high});
    tree.apply(0, 2, assign);
    assert(tree.all_prod().min_val == 7 && tree.get(0).max_val == 7);
}

template <class Compare>
void test_static_top_k() {
    using M = m1une::monoid::StaticTopK<int, 4, Compare>;
    std::mt19937 rng(47);
    for (int n : {0, 1, 7, 8, 9, 31, 32, 33}) {
        m1une::ds::Segtree<M> tree(n);
        assert(tree.all_prod().empty());
        std::vector<int> values(n);
        for (int i = 0; i < n; i++) {
            values[i] = rng() % 9;
            tree.set(i, M::make(values[i]));
        }
        for (int l = 0; l <= n; l++) {
            for (int r = l; r <= n; r++) {
                auto actual = tree.prod(l, r);
                std::vector<int> expected(values.begin() + l, values.begin() + r);
                std::sort(expected.begin(), expected.end(), Compare());
                if (expected.size() > 4) expected.resize(4);
                assert(std::equal(actual.begin(), actual.end(), expected.begin(), expected.end()));
            }
        }
    }
}

int main() {
    test_static_top_k<std::less<int>>();
    test_static_top_k<std::greater<int>>();
    using Product = m1une::monoid::Mul<int>;
    using Assign = m1une::acted_monoid::RangeUpdateRangeProduct<Product>;
    static_assert(m1une::monoid::power<Product>(50000, 1) == 50000);
    static_assert(Assign::mapping(50000, Assign::make(1)).product == 50000);
    test_min_max_identity<m1une::acted_monoid::RangeAffineRangeMinMax<int>>();
    test_min_max_identity<m1une::acted_monoid::RangeLinearUpdateRangeMinMax<int>>();
    test_laws();
    test_large_counts();
    int a, b;
    std::cin >> a >> b;
    std::cout << a + b << '\n';
}
