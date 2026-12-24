#ifndef M1UNE_TEMPLATE_HPP
#define M1UNE_TEMPLATE_HPP 1

#include <bits/stdc++.h>
#include <cassert>

#include "math/integer_division.hpp"
#include "utilities/bitstring.hpp"
#include "utilities/fast_io.hpp"
using namespace std;

namespace m1une {
namespace template_io {

inline utilities::FastInput& input() {
    static utilities::FastInput instance;
    return instance;
}

inline utilities::FastOutput& output() {
    if (auto* instance = utilities::internal::standard_output_instance) {
        return *instance;
    }
    static utilities::FastOutput instance;
    return instance;
}

}  // namespace template_io
}  // namespace m1une

using ll = long long;
using u32 = unsigned int;
using u64 = unsigned long long;
using i128 = __int128;
using u128 = unsigned __int128;
#ifdef __SIZEOF_FLOAT128__
using f128 = __float128;
#endif

template <class T>
constexpr T infty = []() -> T {
    using Limits = std::numeric_limits<T>;
    static_assert(Limits::is_integer || std::is_floating_point_v<T>, "unsupported infty type");
    if constexpr (Limits::is_integer && Limits::digits >= 122) {
        return T(2'000'000'000'000'000'000LL) * T(2'000'000'000'000'000'000LL);
    } else if constexpr (!Limits::is_integer || Limits::digits >= 61) {
        return T(2'000'000'000'000'000'000LL);
    } else {
        static_assert(Limits::digits >= 30, "infty requires at least 30 value bits");
        return T(1'000'000'000);
    }
}();

using pi = pair<int, int>;
using pl = pair<ll, ll>;
using vi = vector<int>;
using vl = vector<ll>;
template <class T>
using vc = vector<T>;
template <class T>
using vvc = vector<vc<T>>;
using vvi = vvc<int>;
using vvl = vvc<ll>;
template <class T>
using vvvc = vector<vvc<T>>;
template <class T>
using vvvvc = vector<vvvc<T>>;
template <class T>
using vvvvvc = vector<vvvvc<T>>;
template <class T>
using pqg = std::priority_queue<T, vector<T>, greater<T>>;
template <class T, class U>
using umap = unordered_map<T, U>;

// template <typename K>
// using tree = __gnu_pbds::tree<K, __gnu_pbds::null_type, std::less<>,
//                               __gnu_pbds::rb_tree_tag,
//                               __gnu_pbds::tree_order_statistics_node_update>;

#define vv(type, name, h, ...) vector<vector<type>> name(h, vector<type>(__VA_ARGS__))
#define vvv(type, name, h, w, ...) \
    vector<vector<vector<type>>> name(h, vector<vector<type>>(w, vector<type>(__VA_ARGS__)))
#define vvvv(type, name, a, b, c, ...)         \
    vector<vector<vector<vector<type>>>> name( \
        a, vector<vector<vector<type>>>(b, vector<vector<type>>(c, vector<type>(__VA_ARGS__))))

#define overload4(a, b, c, d, e, ...) e
#define overload3(a, b, c, d, ...) d

// FOR(a) :=  for (ll _ = 0; _ < (ll)(a); ++_)
// FOR(i, a) := for (ll i = 0; i < (ll)(a); ++i)
// FOR(i, a, b) := for (ll i = (a); i < (ll)(b); ++i)
// FOR(i, a, b, c) := for (ll i = (a); i < (ll)(b); i += (c))
// FOR_R(a) := for (ll i = (ll)(a) - 1; i >= 0; --i)
// FOR_R(i, a) := for (ll i = (ll)(a) - 1; i >= 0; --i)
// FOR_R(i, a, b) := for (ll i = (ll)(b) - 1; i >= (ll)(a); --i)
#define FOR1(a) for (ll _ = 0; _ < (ll)(a); ++_)
#define FOR2(i, a) for (ll i = 0; i < (ll)(a); ++i)
#define FOR3(i, a, b) for (ll i = (a); i < (ll)(b); ++i)
#define FOR4(i, a, b, c) for (ll i = (a); i < (ll)(b); i += (c))
#define FOR1_R(a) for (ll i = (ll)(a) - 1; i >= 0; --i)
#define FOR2_R(i, a) for (ll i = (ll)(a) - 1; i >= 0; --i)
#define FOR3_R(i, a, b) for (ll i = (ll)(b) - 1; i >= (ll)(a); --i)
#define FOR(...) overload4(__VA_ARGS__, FOR4, FOR3, FOR2, FOR1)(__VA_ARGS__)
#define FOR_R(...) overload3(__VA_ARGS__, FOR3_R, FOR2_R, FOR1_R)(__VA_ARGS__)

#define FORI1(a) for (int _ = 0; _ < (int)(a); ++_)
#define FORI2(i, a) for (int i = 0; i < (int)(a); ++i)
#define FORI3(i, a, b) for (int i = (a); i < (int)(b); ++i)
#define FORI4(i, a, b, c) for (int i = (a); i < (int)(b); i += (c))
#define FORI1_R(a) for (int i = (int)(a) - 1; i >= 0; --i)
#define FORI2_R(i, a) for (int i = (int)(a) - 1; i >= 0; --i)
#define FORI3_R(i, a, b) for (int i = (int)(b) - 1; i >= (int)(a); --i)
#define FORI(...) overload4(__VA_ARGS__, FORI4, FORI3, FORI2, FORI1)(__VA_ARGS__)
#define FORI_R(...) overload3(__VA_ARGS__, FORI3_R, FORI2_R, FORI1_R)(__VA_ARGS__)

namespace m1une::template_detail {

// A separate end flag lets zero occur exactly once, even for unsigned masks.
template <class T>
struct Submasks {
    T mask;
    struct Iterator {
        T mask, current;
        bool done = false;
        T operator*() const { return current; }
        bool operator!=(std::default_sentinel_t) const { return !done; }
        void operator++() {
            if (current == 0) done = true;
            else current = (current - 1) & mask;
        }
    };
    Iterator begin() const {
        static_assert(std::numeric_limits<T>::is_integer);
        assert(mask >= 0);
        return {mask, mask};
    }
    std::default_sentinel_t end() const { return {}; }
};

template <class T>
concept BitInteger = std::numeric_limits<T>::is_integer && !std::same_as<T, bool>;

template <BitInteger T>
constexpr auto bits(T x) {
    if constexpr (sizeof(T) > 8) return u128(x);
    else return std::make_unsigned_t<T>(x);
}

}  // namespace m1une::template_detail

#define FOR_subset(t, s) for (auto t : m1une::template_detail::Submasks{(s)})
#define all(x) x.begin(), x.end()
#define rall(x) x.rbegin(), x.rend()

template <m1une::template_detail::BitInteger T>
constexpr int popcnt(T x) {
    auto u = m1une::template_detail::bits(x);
    if constexpr (sizeof(T) > 8) return std::popcount(u64(u >> 64)) + std::popcount(u64(u));
    else return std::popcount(u);
}

template <m1une::template_detail::BitInteger T>
constexpr int popcnt_mod_2(T x) {
    return popcnt(x) & 1;
}

using m1une::utilities::to_bitstring;

// (0, 1, 2, 3, 4) -> (-1, 0, 1, 1, 2)
template <m1une::template_detail::BitInteger T>
constexpr int topbit(T x) {
    auto u = m1une::template_detail::bits(x);
    if constexpr (sizeof(T) > 8) {
        if (u >> 64) return 63 + int(std::bit_width(u64(u >> 64)));
    }
    return int(std::bit_width(u64(u))) - 1;
}

// (0, 1, 2, 3, 4) -> (-1, 0, 1, 0, 2)
template <m1une::template_detail::BitInteger T>
constexpr int lowbit(T x) {
    auto u = m1une::template_detail::bits(x);
    if (!u) return -1;
    if constexpr (sizeof(T) > 8) {
        if (!u64(u)) return 64 + std::countr_zero(u64(u >> 64));
    }
    return std::countr_zero(u64(u));
}

template <typename T>
T floor(T a, T b) {
    return m1une::math::floor_div(a, b);
}
template <typename T>
T ceil(T x, T y) {
    return m1une::math::ceil_div(x, y);
}
template <typename T>
T bmod(T x, T y) {
    return m1une::math::floor_divmod(x, y).second;
}
template <typename T>
pair<T, T> divmod(T x, T y) {
    return m1une::math::floor_divmod(x, y);
}

template <typename T, typename U>
T POW(U x_, int n) {
    assert(n >= 0);
    T x = x_;
    T ret = 1;
    while (n > 0) {
        if (n & 1) ret *= x;
        n >>= 1;
        if (n) x *= x;
    }
    return ret;
}

template <typename T, typename U>
T SUM(const vector<U>& A) {
    T sm = 0;
    for (auto&& a : A) sm += a;
    return sm;
}

template <class C, class T = typename C::value_type>
constexpr auto LB(const C& c, const T& x) {
    return std::distance(c.begin(), std::lower_bound(c.begin(), c.end(), x));
}

template <class C, class T = typename C::value_type>
constexpr auto UB(const C& c, const T& x) {
    return std::distance(c.begin(), std::upper_bound(c.begin(), c.end(), x));
}

template <class C>
void UNIQUE(C& c) {
    std::sort(c.begin(), c.end());
    c.erase(std::unique(c.begin(), c.end()), c.end());
    c.shrink_to_fit();
}

template <class T, class S>
inline bool chmax(T& a, const S& b) {
    return (a < b ? a = b, 1 : 0);
}
template <class T, class S>
inline bool chmin(T& a, const S& b) {
    return (a > b ? a = b, 1 : 0);
}

// ? は -1
vc<int> s_to_vi(const string& S, char first_char) {
    vc<int> A(S.size());
    FOR(i, S.size()) {
        A[i] = (S[i] != '?' ? S[i] - first_char : -1);
    }
    return A;
}

template <typename T, typename U>
vector<T> cumsum(const vector<U>& A, int off = 1) {
    int N = A.size();
    vector<T> B(N + 1);
    FOR(i, N) {
        B[i + 1] = B[i] + A[i];
    }
    if (off == 0) B.erase(B.begin());
    return B;
}

template <typename T>
vector<int> argsort(const vector<T>& A) {
    vector<int> ids(A.size());
    iota(all(ids), 0);
    sort(all(ids), [&](int i, int j) { return (A[i] == A[j] ? i < j : A[i] < A[j]); });
    return ids;
}

// A[I[0]], A[I[1]], ...
template <typename T>
vc<T> rearrange(const vc<T>& A, const vc<int>& I) {
    vc<T> B(I.size());
    FOR(i, I.size()) B[i] = A[I[i]];
    return B;
}

// Prefer this overload to std::min(a, b, comp) only for a third value.
template <class T, class U>
    requires (!invocable<U&, const T&, const T&> && requires { typename common_type_t<T, U>; })
constexpr auto min(const T& a, const T& b, U c) {
    using R = common_type_t<T, U>;
    return std::min({R(a), R(b), R(c)});
}

template <class... T>
constexpr auto min(T... a) {
    using R = common_type_t<T...>;
    return std::min(initializer_list<R>{R(a)...});
}

// Prefer this overload to std::max(a, b, comp) only for a third value.
template <class T, class U>
    requires (!invocable<U&, const T&, const T&> && requires { typename common_type_t<T, U>; })
constexpr auto max(const T& a, const T& b, U c) {
    using R = common_type_t<T, U>;
    return std::max({R(a), R(b), R(c)});
}

template <class... T>
constexpr auto max(T... a) {
    using R = common_type_t<T...>;
    return std::max(initializer_list<R>{R(a)...});
}

template <class... Ts>
bool scan(Ts&... values) {
    return m1une::template_io::input().read(values...);
}

template <class... Ts>
void print(const Ts&... values) {
    m1une::template_io::output().println(values...);
}
template <class Matrix>
void print_aligned(const Matrix& matrix) {
    m1une::template_io::output().println_aligned(matrix);
}
void YESNO(bool b) {
    m1une::template_io::output().println(b ? "YES" : "NO");
}
void YesNo(bool b) {
    m1une::template_io::output().println(b ? "Yes" : "No");
}
void YES() {
    m1une::template_io::output().println("YES");
}
void NO() {
    m1une::template_io::output().println("NO");
}
void Yes() {
    m1une::template_io::output().println("Yes");
}
void No() {
    m1une::template_io::output().println("No");
}
void Alice() {
    m1une::template_io::output().println("Alice");
}
void Bob() {
    m1une::template_io::output().println("Bob");
}
#endif  // M1UNE_TEMPLATE_HPP
