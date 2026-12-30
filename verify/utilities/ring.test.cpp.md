---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: utilities/fast_io.hpp
    title: Fast IO
  - icon: ':heavy_check_mark:'
    path: utilities/ring.hpp
    title: Ring
  - icon: ':heavy_check_mark:'
    path: utilities/ring_index.hpp
    title: Ring Index
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/deque
    links:
    - https://judge.yosupo.jp/problem/deque
  bundledCode: "#line 1 \"verify/utilities/ring.test.cpp\"\n#define PROBLEM \"https://judge.yosupo.jp/problem/deque\"\
    \n\n#line 1 \"utilities/ring.hpp\"\n\n\n\n#include <algorithm>\n#include <cassert>\n\
    #include <compare>\n#include <cstddef>\n#include <initializer_list>\n#include\
    \ <iterator>\n#include <limits>\n#include <memory>\n#include <type_traits>\n#include\
    \ <utility>\n#include <vector>\n\n#line 1 \"utilities/ring_index.hpp\"\n\n\n\n\
    #line 6 \"utilities/ring_index.hpp\"\n#include <concepts>\n#line 9 \"utilities/ring_index.hpp\"\
    \n\nnamespace m1une::utilities {\n\n// Positions 0,1,...,n-1 run clockwise. No\
    \ array of elements is stored.\ntemplate <std::integral Index = int>\nclass RingIndex\
    \ {\n    Index _n, _head;\n\n    constexpr bool valid(Index i) const {\n     \
    \   return 0 <= i && i < _n;\n    }\n\n   public:\n    using Interval = std::pair<Index,\
    \ Index>;\n\n    // At most two nonempty half-open intervals, in traversal order.\n\
    \    class Ranges {\n        friend class RingIndex;\n        Interval parts[2]{};\n\
    \        int count = 0;\n\n       public:\n        constexpr int size() const\
    \ { return count; }\n        constexpr bool empty() const { return count == 0;\
    \ }\n        constexpr Interval operator[](int i) const {\n            assert(0\
    \ <= i && i < count);\n            return parts[i];\n        }\n        constexpr\
    \ const Interval* begin() const { return parts; }\n        constexpr const Interval*\
    \ end() const { return parts + count; }\n    };\n\n    explicit constexpr RingIndex(Index\
    \ n, Index head = 0) : _n(n), _head(head) {\n        assert(n > 0 && n <= std::numeric_limits<long\
    \ long>::max());\n        assert(valid(head));\n    }\n\n    constexpr Index size()\
    \ const { return _n; }\n\n    constexpr Index normalize(long long i) const {\n\
    \        const auto n = static_cast<long long>(_n);\n        if (0 <= i && i <\
    \ n) return Index(i);\n        long long r = i % n;\n        return Index(r <\
    \ 0 ? r + n : r);\n    }\n\n    // Logical position i maps to position (*this)[i]\
    \ in the original array.\n    constexpr Index operator[](long long i) const {\
    \ return advance(_head, i); }\n\n    constexpr void rotate(long long steps) {\
    \ _head = advance(_head, steps); }\n\n    constexpr Index next(Index i) const\
    \ {\n        assert(valid(i));\n        return i == _n - 1 ? 0 : i + 1;\n    }\n\
    \n    constexpr Index prev(Index i) const {\n        assert(valid(i));\n     \
    \   return i == 0 ? _n - 1 : i - 1;\n    }\n\n    // Reduce the offset first,\
    \ then add without overflowing even at LLONG_MAX.\n    constexpr Index advance(Index\
    \ i, long long steps) const {\n        assert(valid(i));\n        const Index\
    \ d = normalize(steps);\n        const Index tail = _n - i;\n        return d\
    \ < tail ? i + d : d - tail;\n    }\n\n    constexpr Index cw_dist(Index from,\
    \ Index to) const {\n        assert(valid(from) && valid(to));\n        return\
    \ from <= to ? to - from : (_n - from) + to;\n    }\n\n    constexpr Index ccw_dist(Index\
    \ from, Index to) const {\n        return cw_dist(to, from);\n    }\n\n    constexpr\
    \ Index dist(Index from, Index to) const {\n        const Index d = cw_dist(from,\
    \ to);\n        return std::min(d, Index(_n - d));\n    }\n\n    // Clockwise\
    \ [l,r). Equal endpoints mean empty. The right bound may be n.\n    constexpr\
    \ bool contains(Index l, Index r, Index x) const {\n        assert(valid(l) &&\
    \ 0 <= r && r <= _n && valid(x));\n        return l <= r ? l <= x && x < r : l\
    \ <= x || x < r;\n    }\n\n    constexpr Ranges split(Index l, Index r) const\
    \ {\n        assert(valid(l) && 0 <= r && r <= _n);\n        return split_length(l,\
    \ l <= r ? r - l : (_n - l) + r);\n    }\n\n    // A length of n visits the whole\
    \ ring beginning at start.\n    constexpr Ranges split_length(Index start, Index\
    \ length) const {\n        assert(valid(start) && 0 <= length && length <= _n);\n\
    \        Ranges result;\n        if (!length) return result;\n        const Index\
    \ pos = (*this)[start];\n        const Index first = std::min(length, Index(_n\
    \ - pos));\n        result.parts[result.count++] = {pos, pos + first};\n     \
    \   if (first < length) result.parts[result.count++] = {0, length - first};\n\
    \        return result;\n    }\n};\n\n}  // namespace m1une::utilities\n\n\n#line\
    \ 17 \"utilities/ring.hpp\"\n\nnamespace m1une::utilities {\n\n// A vector with\
    \ wrapping subscripts and constant-time rotation.\ntemplate <class T = int>\n\
    class Ring {\n    std::vector<T> _data;\n    int _head = 0;\n\n    static int\
    \ checked_size(int n) {\n        assert(n >= 0);\n        return n;\n    }\n\n\
    \    // Only a change in length may need to put the logical front at slot 0.\n\
    \    void linearize() {\n        if (_head && !_data.empty()) {\n            std::rotate(_data.begin(),\
    \ _data.begin() + _head, _data.end());\n        }\n        _head = 0;\n    }\n\
    \n    // Iterators cover one logical lap. Unlike subscripts they never wrap\n\
    \    // past end(), and dereferencing a valid iterator needs no division.\n  \
    \  int slot(int i) const {\n        assert(0 <= i && i < size());\n        const\
    \ int tail = size() - _head;\n        return i < tail ? i + _head : i - tail;\n\
    \    }\n\n    template <bool Const>\n    class Iterator {\n        using Owner\
    \ = std::conditional_t<Const, const Ring, Ring>;\n        Owner* owner = nullptr;\n\
    \        int pos = 0;\n        friend class Ring;\n        template <bool> friend\
    \ class Iterator;\n        Iterator(Owner* owner, int pos) : owner(owner), pos(pos)\
    \ {}\n\n       public:\n        using iterator_category = std::random_access_iterator_tag;\n\
    \        using value_type = T;\n        using difference_type = std::ptrdiff_t;\n\
    \        using reference = std::conditional_t<Const, typename std::vector<T>::const_reference,\n\
    \                                             typename std::vector<T>::reference>;\n\
    \        using pointer = std::conditional_t<Const, const T*, T*>;\n\n        Iterator()\
    \ = default;\n        template <bool Other> requires (Const && !Other)\n     \
    \   Iterator(const Iterator<Other>& it) : owner(it.owner), pos(it.pos) {}\n\n\
    \        reference operator*() const { return owner->_data[owner->slot(pos)];\
    \ }\n        pointer operator->() const requires std::is_reference_v<reference>\
    \ {\n            return std::addressof(**this);\n        }\n        reference\
    \ operator[](difference_type d) const { return *(*this + d); }\n        Iterator&\
    \ operator++() { ++pos; return *this; }\n        Iterator& operator--() { --pos;\
    \ return *this; }\n        Iterator operator++(int) { auto old = *this; ++*this;\
    \ return old; }\n        Iterator operator--(int) { auto old = *this; --*this;\
    \ return old; }\n        Iterator& operator+=(difference_type d) { pos += d; return\
    \ *this; }\n        Iterator& operator-=(difference_type d) { pos -= d; return\
    \ *this; }\n        friend Iterator operator+(Iterator it, difference_type d)\
    \ { return it += d; }\n        friend Iterator operator+(difference_type d, Iterator\
    \ it) { return it += d; }\n        friend Iterator operator-(Iterator it, difference_type\
    \ d) { return it -= d; }\n        friend difference_type operator-(Iterator a,\
    \ Iterator b) {\n            assert(a.owner == b.owner);\n            return a.pos\
    \ - b.pos;\n        }\n        friend bool operator==(Iterator, Iterator) = default;\n\
    \        friend auto operator<=>(Iterator a, Iterator b) {\n            assert(a.owner\
    \ == b.owner);\n            return a.pos <=> b.pos;\n        }\n    };\n\n   public:\n\
    \    using value_type = T;\n    using reference = typename std::vector<T>::reference;\n\
    \    using const_reference = typename std::vector<T>::const_reference;\n    using\
    \ iterator = Iterator<false>;\n    using const_iterator = Iterator<true>;\n  \
    \  using reverse_iterator = std::reverse_iterator<iterator>;\n    using const_reverse_iterator\
    \ = std::reverse_iterator<const_iterator>;\n    using Ranges = RingIndex<int>::Ranges;\n\
    \n    Ring() = default;\n    explicit Ring(int n) : _data(checked_size(n)) {}\n\
    \    Ring(int n, const T& value) : _data(checked_size(n), value) {}\n    explicit\
    \ Ring(std::vector<T> values) : _data(std::move(values)) {\n        assert(_data.size()\
    \ <= std::numeric_limits<int>::max());\n    }\n    Ring(std::initializer_list<T>\
    \ values) : Ring(std::vector<T>(values)) {}\n    template <std::input_iterator\
    \ It>\n    Ring(It first, It last) : Ring(std::vector<T>(first, last)) {}\n\n\
    \    int size() const { return int(_data.size()); }\n    bool empty() const {\
    \ return _data.empty(); }\n    RingIndex<int> indices() const { return RingIndex<int>(size(),\
    \ _head); }\n    int index(long long i) const { return indices()[i]; }\n    reference\
    \ operator[](long long i) { return _data[index(i)]; }\n    const_reference operator[](long\
    \ long i) const { return _data[index(i)]; }\n    reference front() { return (*this)[0];\
    \ }\n    const_reference front() const { return (*this)[0]; }\n    reference back()\
    \ { return (*this)[-1]; }\n    const_reference back() const { return (*this)[-1];\
    \ }\n\n    // Positive steps rotate left: the old element at steps becomes the\
    \ front.\n    void rotate(long long steps) {\n        if (!empty()) _head = index(steps);\n\
    \    }\n\n    int next(int i) const { return indices().next(i); }\n    int prev(int\
    \ i) const { return indices().prev(i); }\n    int advance(int i, long long steps)\
    \ const { return indices().advance(i, steps); }\n    int cw_dist(int from, int\
    \ to) const { return indices().cw_dist(from, to); }\n    int ccw_dist(int from,\
    \ int to) const { return indices().ccw_dist(from, to); }\n    int dist(int from,\
    \ int to) const { return indices().dist(from, to); }\n    bool contains(int l,\
    \ int r, int x) const { return indices().contains(l, r, x); }\n    Ranges split(int\
    \ l, int r) const { return indices().split(l, r); }\n    Ranges split_length(int\
    \ start, int length) const {\n        return indices().split_length(start, length);\n\
    \    }\n\n    iterator begin() { return iterator(this, 0); }\n    iterator end()\
    \ { return iterator(this, size()); }\n    const_iterator begin() const { return\
    \ const_iterator(this, 0); }\n    const_iterator end() const { return const_iterator(this,\
    \ size()); }\n    const_iterator cbegin() const { return begin(); }\n    const_iterator\
    \ cend() const { return end(); }\n    reverse_iterator rbegin() { return reverse_iterator(end());\
    \ }\n    reverse_iterator rend() { return reverse_iterator(begin()); }\n    const_reverse_iterator\
    \ rbegin() const { return const_reverse_iterator(end()); }\n    const_reverse_iterator\
    \ rend() const { return const_reverse_iterator(begin()); }\n    std::vector<T>\
    \ to_vector() const { return std::vector<T>(begin(), end()); }\n\n    void reserve(int\
    \ n) { _data.reserve(checked_size(n)); }\n    void clear() {\n        _data.clear();\n\
    \        _head = 0;\n    }\n    void resize(int n) {\n        if (n == size())\
    \ return;\n        linearize();\n        _data.resize(checked_size(n));\n    }\n\
    \    void resize(int n, T value) {\n        if (n == size()) return;\n       \
    \ linearize();\n        _data.resize(checked_size(n), value);\n    }\n    void\
    \ push_back(T value) {\n        assert(size() < std::numeric_limits<int>::max());\n\
    \        linearize();\n        _data.push_back(std::move(value));\n    }\n   \
    \ void pop_back() {\n        assert(!empty());\n        linearize();\n       \
    \ _data.pop_back();\n    }\n};\n\ntemplate <std::input_iterator It>\nRing(It,\
    \ It) -> Ring<std::iter_value_t<It>>;\n\n}  // namespace m1une::utilities\n\n\n\
    #line 1 \"utilities/fast_io.hpp\"\n\n\n\n#line 5 \"utilities/fast_io.hpp\"\n#include\
    \ <array>\n#include <cerrno>\n#include <charconv>\n#line 9 \"utilities/fast_io.hpp\"\
    \n#include <cstdio>\n#include <cstdlib>\n#include <cstdint>\n#include <cstring>\n\
    #line 14 \"utilities/fast_io.hpp\"\n#include <string>\n#include <sys/stat.h>\n\
    #line 18 \"utilities/fast_io.hpp\"\n#include <unistd.h>\n#line 20 \"utilities/fast_io.hpp\"\
    \n\nnamespace m1une {\nnamespace utilities {\n\nstruct FastOutput;\n\nnamespace\
    \ internal {\n\n// Shared with the convenience helpers in template.hpp.\ninline\
    \ FastOutput* standard_output_instance = nullptr;\n\n// Detect std::begin(x),\
    \ std::end(x).\ntemplate <class T, class = void>\nstruct is_range : std::false_type\
    \ {};\n\ntemplate <class T>\nstruct is_range<T, std::void_t<\n    decltype(std::begin(std::declval<T&>())),\n\
    \    decltype(std::end(std::declval<T&>()))\n>> : std::true_type {};\n\ntemplate\
    \ <class T>\ninline constexpr bool is_range_v = is_range<T>::value;\n\ntemplate\
    \ <class T>\nusing range_reference_t = decltype(*std::begin(std::declval<T&>()));\n\
    \ntemplate <class T>\nusing range_value_t = std::remove_cv_t<std::remove_reference_t<range_reference_t<T>>>;\n\
    \ntemplate <class T, class = void>\nstruct range_stored_value {\n    using type\
    \ = range_value_t<T>;\n};\n\ntemplate <class T>\nstruct range_stored_value<T,\
    \ std::void_t<typename std::remove_cv_t<std::remove_reference_t<T>>::value_type>>\
    \ {\n    using type = typename std::remove_cv_t<std::remove_reference_t<T>>::value_type;\n\
    };\n\ntemplate <class T>\nusing range_stored_value_t = typename range_stored_value<T>::type;\n\
    \n// Treat strings and C strings as scalar output objects, not as ranges.\ntemplate\
    \ <class T>\nstruct is_char_array : std::false_type {};\n\ntemplate <class T,\
    \ std::size_t N>\nstruct is_char_array<T[N]>\n    : std::bool_constant<std::is_same_v<std::remove_cv_t<T>,\
    \ char>> {};\n\ntemplate <class T>\nstruct is_string_like\n    : std::bool_constant<\n\
    \          std::is_same_v<std::decay_t<T>, std::string>\n          || std::is_same_v<std::decay_t<T>,\
    \ const char*>\n          || std::is_same_v<std::decay_t<T>, char*>\n        \
    \  || is_char_array<std::remove_reference_t<T>>::value\n      > {};\n\ntemplate\
    \ <class T>\ninline constexpr bool is_string_like_v = is_string_like<T>::value;\n\
    \n// ModInt-like type: x.val() is printable, and x can be assigned from long long.\n\
    template <class T, class = void>\nstruct has_val_method : std::false_type {};\n\
    \ntemplate <class T>\nstruct has_val_method<T, std::void_t<decltype(std::declval<const\
    \ T&>().val())>>\n    : std::true_type {};\n\ntemplate <class T>\ninline constexpr\
    \ bool has_val_method_v = has_val_method<T>::value;\n\ntemplate <class T, class\
    \ = void>\nstruct has_static_mod_raw : std::false_type {};\n\ntemplate <class\
    \ T>\nstruct has_static_mod_raw<\n    T, std::void_t<decltype(T::mod()), decltype(T::raw(std::declval<uint32_t>()))>>\n\
    \    : std::true_type {};\n\ntemplate <class T>\ninline constexpr bool has_static_mod_raw_v\
    \ = has_static_mod_raw<T>::value;\n\n// libstdc++ before GCC 16 does not classify\
    \ __int128 as an integral type in\n// strict ISO modes such as -std=c++23. Keep\
    \ the fast-I/O interface independent\n// of that implementation detail.\ntemplate\
    \ <class T>\ninline constexpr bool is_integral_v =\n    std::is_integral_v<T>\n\
    \    || std::is_same_v<std::remove_cv_t<T>, __int128_t>\n    || std::is_same_v<std::remove_cv_t<T>,\
    \ __uint128_t>;\n\ntemplate <class T>\ninline constexpr bool is_signed_v =\n \
    \   std::is_signed_v<T>\n    || std::is_same_v<std::remove_cv_t<T>, __int128_t>;\n\
    \ntemplate <class T>\nstruct make_unsigned {\n    using type = std::make_unsigned_t<T>;\n\
    };\n\ntemplate <>\nstruct make_unsigned<__int128_t> {\n    using type = __uint128_t;\n\
    };\n\ntemplate <>\nstruct make_unsigned<__uint128_t> {\n    using type = __uint128_t;\n\
    };\n\ntemplate <class T>\nusing make_unsigned_t = typename make_unsigned<std::remove_cv_t<T>>::type;\n\
    \n}  // namespace internal\n\nstruct FastInput {\n    static constexpr int buffer_size\
    \ = 1 << 20;\n\n   private:\n    std::FILE* _stream;\n    char _buffer[buffer_size];\n\
    \    int _position;\n    int _length;\n    int _file_descriptor;\n    bool _streaming;\n\
    \n    bool refill() {\n        _position = 0;\n        if (_streaming) {\n   \
    \         ssize_t length;\n            do {\n                length = ::read(_file_descriptor,\
    \ _buffer, buffer_size);\n            } while (length < 0 && errno == EINTR);\n\
    \            if (length <= 0) {\n                _length = 0;\n              \
    \  return false;\n            }\n            _length = int(length);\n        }\
    \ else {\n            _length = int(std::fread(_buffer, 1, buffer_size, _stream));\n\
    \        }\n        return _length != 0;\n    }\n\n   public:\n    explicit FastInput(std::FILE*\
    \ stream = stdin)\n        : _stream(stream),\n          _position(0),\n     \
    \     _length(0),\n          _file_descriptor(::fileno(stream)),\n          _streaming([&]\
    \ {\n              struct stat status;\n              return _file_descriptor\
    \ >= 0\n                     && ::fstat(_file_descriptor, &status) == 0\n    \
    \                 && !S_ISREG(status.st_mode);\n          }()) {}\n\n    FastInput(const\
    \ FastInput&) = delete;\n    FastInput& operator=(const FastInput&) = delete;\n\
    \n    int read_char_raw() {\n        if (_position == _length && !refill()) return\
    \ EOF;\n        return static_cast<unsigned char>(_buffer[_position++]);\n   \
    \ }\n\n    bool skip_spaces() {\n        int c = read_char_raw();\n        while\
    \ (c != EOF && c <= ' ') c = read_char_raw();\n        if (c == EOF) return false;\n\
    \        --_position;\n        return true;\n    }\n\n    bool read(char& value)\
    \ {\n        if (!skip_spaces()) return false;\n        value = char(read_char_raw());\n\
    \        return true;\n    }\n\n    bool read(std::string& value) {\n        if\
    \ (!skip_spaces()) return false;\n        value.clear();\n        while (true)\
    \ {\n            const int begin = _position;\n            while (_position <\
    \ _length &&\n                   static_cast<unsigned char>(_buffer[_position])\
    \ > ' ') {\n                ++_position;\n            }\n            value.append(_buffer\
    \ + begin, _position - begin);\n            if (_position < _length) {\n     \
    \           ++_position;\n                return true;\n            }\n      \
    \      if (!refill()) return true;\n        }\n    }\n\n    bool read(bool& value)\
    \ {\n        int x;\n        if (!read(x)) return false;\n        value = x !=\
    \ 0;\n        return true;\n    }\n\n    template <class T>\n    std::enable_if_t<\n\
    \        internal::is_integral_v<T>\n            && !std::is_same_v<std::remove_cv_t<T>,\
    \ bool>\n            && !std::is_same_v<std::remove_cv_t<T>, char>,\n        bool\n\
    \    >\n    read(T& value) {\n        if (!skip_spaces()) return false;\n    \
    \    int c = read_char_raw();\n        const bool negative = c == '-';\n     \
    \   if (negative || c == '+') c = read_char_raw();\n\n        // Accumulate the\
    \ magnitude unsigned so the signed minimum fits too.\n        using U = internal::make_unsigned_t<T>;\n\
    \        U result = 0;\n        const bool has_digits = '0' <= c && c <= '9';\n\
    \        while ('0' <= c && c <= '9') {\n            const int first = c - '0';\n\
    \            if (_position < _length && '0' <= _buffer[_position] && _buffer[_position]\
    \ <= '9') {\n                const int second = _buffer[_position++] - '0';\n\
    \                result = result * 100 + (first * 10 + second);\n            }\
    \ else {\n                result = result * 10 + first;\n            }\n     \
    \       c = read_char_raw();\n        }\n        if (!has_digits || c > ' ') {\n\
    \            while (c > ' ') c = read_char_raw();\n            return false;\n\
    \        }\n        value = static_cast<T>(negative ? U(0) - result : result);\n\
    \        return true;\n    }\n\n    template <class T>\n    std::enable_if_t<std::is_floating_point_v<T>,\
    \ bool>\n    read(T& value) {\n        if (!skip_spaces()) return false;\n   \
    \     // Parse in place for ordinary tokens. Only a split token needs copying.\n\
    \        const int begin = _position;\n        while (_position < _length && static_cast<unsigned\
    \ char>(_buffer[_position]) > ' ') {\n            ++_position;\n        }\n  \
    \      std::string token;\n        const char* first = _buffer + begin;\n    \
    \    const char* last = _buffer + _position;\n        if (_position == _length)\
    \ {\n            _position = begin;\n            if (!read(token)) return false;\n\
    \            first = token.data();\n            last = first + token.size();\n\
    \        } else {\n            ++_position;\n        }\n        if (*first ==\
    \ '+') {\n            if (++first == last || *first == '-' || *first == '+') return\
    \ false;\n        }\n\n        T parsed;\n        if constexpr (requires { std::from_chars(first,\
    \ last, parsed, std::chars_format::general); }) {\n            const auto [end,\
    \ ec] = std::from_chars(first, last, parsed, std::chars_format::general);\n  \
    \          if (end != last || ec == std::errc::invalid_argument) return false;\n\
    \            if (ec == std::errc()) {\n                value = parsed;\n     \
    \           return true;\n            }\n        }\n        // Preserve signed\
    \ underflow and overflow on range errors. Some\n        // standard libraries\
    \ also lack floating-point from_chars overloads.\n        const std::string terminated(first,\
    \ last);\n        char* end;\n        if constexpr (std::is_same_v<T, float>)\
    \ parsed = std::strtof(terminated.c_str(), &end);\n        else if constexpr (std::is_same_v<T,\
    \ double>) parsed = std::strtod(terminated.c_str(), &end);\n        else parsed\
    \ = std::strtold(terminated.c_str(), &end);\n        if (end != terminated.data()\
    \ + terminated.size()) return false;\n        value = parsed;\n        return\
    \ true;\n    }\n\n    template <class T>\n    std::enable_if_t<\n        internal::has_val_method_v<T>\n\
    \            && !internal::is_integral_v<T>\n            && !internal::is_range_v<T>,\n\
    \        bool\n    >\n    read(T& value) {\n        long long x;\n        if (!read(x))\
    \ return false;\n        if constexpr (internal::has_static_mod_raw_v<T>) {\n\
    \            if (x >= 0 && uint64_t(x) < uint64_t(T::mod())) {\n             \
    \   value = T::raw(uint32_t(x));\n            } else {\n                value\
    \ = T(x);\n            }\n        } else {\n            value = T(x);\n      \
    \  }\n        return true;\n    }\n\n    template <class First, class Second>\n\
    \    bool read(std::pair<First, Second>& value) {\n        if (!read(value.first))\
    \ return false;\n        return read(value.second);\n    }\n\n    template <class\
    \ Range>\n    std::enable_if_t<\n        internal::is_range_v<Range>\n       \
    \     && !internal::is_string_like_v<Range>,\n        bool\n    >\n    read(Range&\
    \ range) {\n        using StoredValue = internal::range_stored_value_t<Range>;\n\
    \        constexpr bool nested = internal::is_range_v<StoredValue>\n         \
    \                       && !internal::is_string_like_v<StoredValue>;\n\n     \
    \   for (auto&& value : range) {\n            if constexpr (std::is_same_v<StoredValue,\
    \ bool> && !nested) {\n                bool x;\n                if (!read(x))\
    \ return false;\n                value = x;\n            } else {\n          \
    \      if (!read(value)) return false;\n            }\n        }\n        return\
    \ true;\n    }\n\n    template <class First, class Second, class... Rest>\n  \
    \  bool read(First& first, Second& second, Rest&... rest) {\n        if (!read(first))\
    \ return false;\n        return read(second, rest...);\n    }\n\n    template\
    \ <class T>\n    FastInput& operator>>(T& value) {\n        if (!read(value))\
    \ std::abort();\n        return *this;\n    }\n};\n\nstruct FastOutput {\n   \
    \ static constexpr int buffer_size = 1 << 20;\n\n   private:\n    inline static\
    \ const auto digit_quads = [] {\n        std::array<char, 40000> result{};\n \
    \       for (int i = 0; i < 10000; i++) {\n            int value = i;\n      \
    \      for (int j = 3; j >= 0; j--) {\n                result[4 * i + j] = char('0'\
    \ + value % 10);\n                value /= 10;\n            }\n        }\n   \
    \     return result;\n    }();\n\n    std::FILE* _stream;\n    char _buffer[buffer_size];\n\
    \    int _position;\n    int _precision;\n    std::chars_format _float_format;\n\
    \    char _range_separator;\n    std::string* _capture = nullptr;\n\n    template\
    \ <class T>\n    std::string format_cell(const T& value) {\n        std::string\
    \ result;\n        struct CaptureGuard {\n            std::string*& target;\n\
    \            std::string* previous;\n            ~CaptureGuard() { target = previous;\
    \ }\n        } guard{_capture, _capture};\n        _capture = &result;\n     \
    \   write(value);\n        return result;\n    }\n\n    template <class Matrix>\n\
    \    void write_aligned_matrix(const Matrix& matrix) {\n        std::vector<std::vector<std::string>>\
    \ rows;\n        std::vector<std::size_t> widths;\n        for (const auto& row\
    \ : matrix) {\n            auto& cells = rows.emplace_back();\n            std::size_t\
    \ column = 0;\n            for (const auto& value : row) {\n                cells.push_back(format_cell(value));\n\
    \                if (column == widths.size()) widths.push_back(0);\n         \
    \       widths[column] = std::max(widths[column], cells.back().size());\n    \
    \            ++column;\n            }\n        }\n        bool first = true;\n\
    \        for (const auto& row : rows) {\n            if (!first) write_char('\\\
    n');\n            first = false;\n            for (std::size_t column = 0; column\
    \ < row.size(); ++column) {\n                if (column != 0) write_char(_range_separator);\n\
    \                for (std::size_t padding = row[column].size();\n            \
    \         padding < widths[column]; ++padding) {\n                    write_char('\
    \ ');\n                }\n                write(row[column]);\n            }\n\
    \        }\n    }\n\n   public:\n    explicit FastOutput(std::FILE* stream = stdout)\n\
    \        : _stream(stream),\n          _position(0),\n          _precision(6),\n\
    \          _float_format(std::chars_format::general),\n          _range_separator('\
    \ ') {\n        if (_stream == stdout\n            && internal::standard_output_instance\
    \ == nullptr) {\n            internal::standard_output_instance = this;\n    \
    \    }\n    }\n\n    FastOutput(const FastOutput&) = delete;\n    FastOutput&\
    \ operator=(const FastOutput&) = delete;\n\n    ~FastOutput() {\n        flush();\n\
    \        if (internal::standard_output_instance == this) {\n            internal::standard_output_instance\
    \ = nullptr;\n        }\n    }\n\n    void flush() {\n        if (_position !=\
    \ 0) {\n            std::fwrite(_buffer, 1, _position, _stream);\n           \
    \ _position = 0;\n        }\n        std::fflush(_stream);\n    }\n\n    void\
    \ write_char(char c) {\n        if (_capture != nullptr) {\n            _capture->push_back(c);\n\
    \            return;\n        }\n        if (_position == buffer_size) flush();\n\
    \        _buffer[_position++] = c;\n    }\n\n    void write(const char* s) {\n\
    \        while (*s != '\\0') write_char(*s++);\n    }\n\n    void write(const\
    \ std::string& s) {\n        if (_capture != nullptr) {\n            _capture->append(s);\n\
    \            return;\n        }\n        std::size_t position = 0;\n        while\
    \ (position < s.size()) {\n            if (_position == buffer_size) flush();\n\
    \            const std::size_t copied =\n                std::min<std::size_t>(buffer_size\
    \ - _position, s.size() - position);\n            std::memcpy(_buffer + _position,\
    \ s.data() + position, copied);\n            _position += int(copied);\n     \
    \       position += copied;\n        }\n    }\n\n    void write(char c) {\n  \
    \      write_char(c);\n    }\n\n    void write(bool value) {\n        write_char(value\
    \ ? '1' : '0');\n    }\n\n    template <class T>\n    std::enable_if_t<std::is_floating_point_v<T>>\n\
    \    write(T value) {\n        char digits[128];\n        auto [end, error] =\
    \ std::to_chars(\n            digits,\n            digits + sizeof(digits),\n\
    \            value,\n            _float_format,\n            _precision\n    \
    \    );\n        if (error == std::errc::value_too_large) {\n            std::string\
    \ large(2 * sizeof(digits), '\\0');\n            for (;;) {\n                auto\
    \ [ptr, ec] = std::to_chars(large.data(), large.data() + large.size(),\n     \
    \                                          value, _float_format, _precision);\n\
    \                if (ec == std::errc()) {\n                    large.resize(ptr\
    \ - large.data());\n                    write(large);\n                    return;\n\
    \                }\n                if (ec != std::errc::value_too_large) std::abort();\n\
    \                large.resize(large.size() * 2);\n            }\n        }\n \
    \       if (error != std::errc()) std::abort();\n        for (const char* pointer\
    \ = digits; pointer != end; pointer++) {\n            write_char(*pointer);\n\
    \        }\n    }\n\n    template <class T>\n    std::enable_if_t<\n        internal::is_integral_v<T>\n\
    \            && !std::is_same_v<std::remove_cv_t<T>, bool>\n            && !std::is_same_v<std::remove_cv_t<T>,\
    \ char>\n    >\n    write(T value) {\n        using Raw = std::remove_cv_t<T>;\n\
    \        using Unsigned = internal::make_unsigned_t<Raw>;\n\n        Unsigned\
    \ magnitude;\n        if constexpr (internal::is_signed_v<Raw>) {\n          \
    \  if (value < 0) {\n                write_char('-');\n                magnitude\
    \ = Unsigned(0) - Unsigned(value);\n            } else {\n                magnitude\
    \ = Unsigned(value);\n            }\n        } else {\n            magnitude =\
    \ value;\n        }\n\n        if (magnitude == 0) {\n            write_char('0');\n\
    \            return;\n        }\n\n        unsigned chunks[16];\n        int count\
    \ = 0;\n        while (magnitude >= 10000) {\n            const Unsigned quotient\
    \ = magnitude / 10000;\n            chunks[count++] = unsigned(magnitude - quotient\
    \ * 10000);\n            magnitude = quotient;\n        }\n        if (_capture\
    \ == nullptr && _position > buffer_size - 64) flush();\n        char captured[64];\n\
    \        char* const begin = _capture != nullptr ? captured : _buffer + _position;\n\
    \        char* destination = begin;\n        const unsigned leading = unsigned(magnitude);\n\
    \        const char* first = digit_quads.data() + 4 * leading;\n        int skip\
    \ = leading < 10 ? 3 : leading < 100 ? 2 : leading < 1000 ? 1 : 0;\n        for\
    \ (; skip < 4; skip++) *destination++ = first[skip];\n        while (count--)\
    \ {\n            const char* digits = digit_quads.data() + 4 * chunks[count];\n\
    \            std::memcpy(destination, digits, 4);\n            destination +=\
    \ 4;\n        }\n        if (_capture != nullptr) {\n            _capture->append(begin,\
    \ destination - begin);\n        } else {\n            _position += int(destination\
    \ - begin);\n        }\n    }\n\n    template <class T>\n    std::enable_if_t<\n\
    \        internal::has_val_method_v<T>\n            && !internal::is_integral_v<T>\n\
    \            && !internal::is_range_v<T>\n    >\n    write(const T& value) {\n\
    \        write(value.val());\n    }\n\n    template <class First, class Second>\n\
    \    void write(const std::pair<First, Second>& value) {\n        write(value.first);\n\
    \        write_char(' ');\n        write(value.second);\n    }\n\n    template\
    \ <class Range>\n    std::enable_if_t<\n        internal::is_range_v<Range>\n\
    \            && !internal::is_string_like_v<Range>\n    >\n    write(const Range&\
    \ range) {\n        using StoredValue = internal::range_stored_value_t<const Range>;\n\
    \        constexpr bool nested = internal::is_range_v<StoredValue>\n         \
    \                       && !internal::is_string_like_v<StoredValue>;\n\n     \
    \   bool first = true;\n        for (const auto& value : range) {\n          \
    \  if (!first) write_char(nested ? '\\n' : _range_separator);\n            first\
    \ = false;\n            if constexpr (std::is_same_v<StoredValue, bool> && !nested)\
    \ {\n                write(static_cast<bool>(value));\n            } else {\n\
    \                write(value);\n            }\n        }\n    }\n\n    template\
    \ <class First, class... Rest>\n    void print(const First& first, const Rest&...\
    \ rest) {\n        write(first);\n        ((write_char(' '), write(rest)), ...);\n\
    \    }\n\n    void println() {\n        write_char('\\n');\n    }\n\n    void\
    \ set_precision(int precision) {\n        _precision = precision;\n    }\n\n \
    \   void set_fixed(int precision = 6) {\n        _float_format = std::chars_format::fixed;\n\
    \        _precision = precision;\n    }\n\n    void set_general(int precision\
    \ = 6) {\n        _float_format = std::chars_format::general;\n        _precision\
    \ = precision;\n    }\n\n    void set_range_separator(char separator) {\n    \
    \    _range_separator = separator;\n    }\n\n    template <class Matrix>\n   \
    \ void write_aligned(const Matrix& matrix) {\n        using Row = internal::range_stored_value_t<const\
    \ Matrix>;\n        using Cell = internal::range_stored_value_t<const Row>;\n\
    \        static_assert(internal::is_range_v<Row> && !internal::is_string_like_v<Row>,\n\
    \                      \"write_aligned requires a two-dimensional range\");\n\
    \        static_assert(!internal::is_range_v<Cell> || internal::is_string_like_v<Cell>,\n\
    \                      \"write_aligned requires scalar cells\");\n        write_aligned_matrix(matrix);\n\
    \    }\n\n    template <class Matrix>\n    void println_aligned(const Matrix&\
    \ matrix) {\n        write_aligned(matrix);\n        write_char('\\n');\n    }\n\
    \n    template <class... Args>\n    void println(const Args&... args) {\n    \
    \    print(args...);\n        write_char('\\n');\n    }\n\n    template <class\
    \ T>\n    FastOutput& operator<<(const T& value) {\n        write(value);\n  \
    \      return *this;\n    }\n};\n\n}  // namespace utilities\n}  // namespace\
    \ m1une\n\n\n#line 5 \"verify/utilities/ring.test.cpp\"\n\n#line 8 \"verify/utilities/ring.test.cpp\"\
    \n#include <climits>\n#line 10 \"verify/utilities/ring.test.cpp\"\n#include <numeric>\n\
    #include <random>\n#include <ranges>\n#line 16 \"verify/utilities/ring.test.cpp\"\
    \n\nusing m1une::utilities::Ring;\n\nnamespace {\n\nstatic_assert(std::ranges::random_access_range<Ring<int>>);\n\
    static_assert(std::ranges::random_access_range<const Ring<int>>);\nstatic_assert(!std::ranges::contiguous_range<Ring<int>>);\n\
    \nvoid check() {\n    Ring<int> empty;\n    empty.rotate(LLONG_MIN);\n    assert(empty.empty()\
    \ && empty.begin() == empty.end());\n    Ring words = {std::string(\"abc\"), std::string(\"\
    de\")};\n    words.rotate(1);\n    assert(words.begin()->size() == 2 && words[-1]\
    \ == \"abc\");\n    Ring flags(std::vector<bool>(5));\n    flags[-1] = true;\n\
    \    flags.rotate(-1);\n    assert(std::as_const(flags).front());\n    Ring a\
    \ = {1, 2, 3, 4, 5};\n    const int* old_front = &a.front();\n    a.rotate(LLONG_MAX);\n\
    \    assert(&a[3] == old_front && a.front() == 3);\n    a.rotate(LLONG_MIN);\n\
    \    assert(a.front() == 5 && a.back() == 4);\n    assert(a.cbegin() == a.begin()\
    \ && a.cend() - a.begin() == a.size());\n    assert(a.next(4) == 0 && a.prev(0)\
    \ == 4 && a.advance(2, -9) == 3);\n    assert(a.cw_dist(4, 1) == 2 && a.ccw_dist(4,\
    \ 1) == 3 && a.dist(1, 4) == 2);\n    assert(a.contains(4, 1, 0) && !a.contains(4,\
    \ 1, 1));\n    a.push_back(a.front());\n    assert(a.back() == 5);\n    a.rotate(-2);\n\
    \    a.resize(9, a[0]);\n    assert(a[8] == 4 && a[0] == 4);\n    a.clear();\n\
    \    assert(a.empty());\n    std::mt19937 rng(168);\n    for (int n = 1; n <=\
    \ 17; ++n) {\n        std::vector<int> original(n);\n        std::iota(original.begin(),\
    \ original.end(), 0);\n        Ring ring(original);\n        for (int head = 0;\
    \ head < n; ++head, ring.rotate(1)) {\n            auto idx = ring.indices();\n\
    \            for (int l = 0; l < n; ++l) {\n                assert(ring.index(l)\
    \ == (head + l) % n && ring[l] == idx[l]);\n                for (int len = 0;\
    \ len <= n; ++len) {\n                    int used = 0;\n                    auto\
    \ parts = len == n ? ring.split_length(l, n) : ring.split(l, (l + len) % n);\n\
    \                    for (auto [s, t] : parts) {\n                        for\
    \ (int i = s; i < t; ++i) {\n                            assert(original[i] ==\
    \ ring[l + used]);\n                            ++used;\n                    \
    \    }\n                    }\n                    assert(used == len);\n    \
    \            }\n            }\n        }\n        for (int trial = 0; trial <\
    \ 140; ++trial) {\n            int len = int(original.size());\n            int\
    \ k = int(rng() % 301) - 150;\n            switch (rng() % 7) {\n            \
    \    case 0:\n                    ring.push_back(k);\n                    original.push_back(k);\n\
    \                    break;\n                case 1:\n                    if (len\
    \ > 1) {\n                        ring.pop_back();\n                        original.pop_back();\n\
    \                    }\n                    break;\n                case 2:\n\
    \                    std::ranges::sort(ring);\n                    std::ranges::sort(original);\n\
    \                    break;\n                case 3:\n                    std::reverse(ring.begin(),\
    \ ring.end());\n                    std::reverse(original.begin(), original.end());\n\
    \                    break;\n                case 4:\n                    ring[k]\
    \ = trial;\n                    original[(k % len + len) % len] = trial;\n   \
    \                 break;\n                default:\n                    ring.rotate(k);\n\
    \                    std::rotate(original.begin(), original.begin() + (k % len\
    \ + len) % len, original.end());\n            }\n            const auto& view\
    \ = ring;\n            assert(view.to_vector() == original);\n            assert(std::equal(view.rbegin(),\
    \ view.rend(), original.rbegin()));\n            assert(view.front() == original.front()\
    \ && view.back() == original.back());\n        }\n    }\n}\n\n}  // namespace\n\
    \nint main() {\n    check();\n    m1une::utilities::FastInput in;\n    m1une::utilities::FastOutput\
    \ out;\n    int q;\n    if (!in.read(q)) return 0;\n    Ring<int> ring(q);\n \
    \   int length = 0;\n    for (int i = 0; i < q; ++i) {\n        int type;\n  \
    \      in.read(type);\n        if (type == 0) {\n            ring.rotate(-1);\n\
    \            in.read(ring[0]);\n            ++length;\n        } else if (type\
    \ == 1) {\n            in.read(ring[length++]);\n        } else if (type == 2)\
    \ {\n            ring.rotate(1);\n            --length;\n        } else if (type\
    \ == 3) {\n            --length;\n        } else {\n            int index;\n \
    \           in.read(index);\n            out.println(ring[index]);\n        }\n\
    \    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/deque\"\n\n#include \"\
    ../../utilities/ring.hpp\"\n#include \"../../utilities/fast_io.hpp\"\n\n#include\
    \ <algorithm>\n#include <cassert>\n#include <climits>\n#include <iterator>\n#include\
    \ <numeric>\n#include <random>\n#include <ranges>\n#include <string>\n#include\
    \ <utility>\n#include <vector>\n\nusing m1une::utilities::Ring;\n\nnamespace {\n\
    \nstatic_assert(std::ranges::random_access_range<Ring<int>>);\nstatic_assert(std::ranges::random_access_range<const\
    \ Ring<int>>);\nstatic_assert(!std::ranges::contiguous_range<Ring<int>>);\n\n\
    void check() {\n    Ring<int> empty;\n    empty.rotate(LLONG_MIN);\n    assert(empty.empty()\
    \ && empty.begin() == empty.end());\n    Ring words = {std::string(\"abc\"), std::string(\"\
    de\")};\n    words.rotate(1);\n    assert(words.begin()->size() == 2 && words[-1]\
    \ == \"abc\");\n    Ring flags(std::vector<bool>(5));\n    flags[-1] = true;\n\
    \    flags.rotate(-1);\n    assert(std::as_const(flags).front());\n    Ring a\
    \ = {1, 2, 3, 4, 5};\n    const int* old_front = &a.front();\n    a.rotate(LLONG_MAX);\n\
    \    assert(&a[3] == old_front && a.front() == 3);\n    a.rotate(LLONG_MIN);\n\
    \    assert(a.front() == 5 && a.back() == 4);\n    assert(a.cbegin() == a.begin()\
    \ && a.cend() - a.begin() == a.size());\n    assert(a.next(4) == 0 && a.prev(0)\
    \ == 4 && a.advance(2, -9) == 3);\n    assert(a.cw_dist(4, 1) == 2 && a.ccw_dist(4,\
    \ 1) == 3 && a.dist(1, 4) == 2);\n    assert(a.contains(4, 1, 0) && !a.contains(4,\
    \ 1, 1));\n    a.push_back(a.front());\n    assert(a.back() == 5);\n    a.rotate(-2);\n\
    \    a.resize(9, a[0]);\n    assert(a[8] == 4 && a[0] == 4);\n    a.clear();\n\
    \    assert(a.empty());\n    std::mt19937 rng(168);\n    for (int n = 1; n <=\
    \ 17; ++n) {\n        std::vector<int> original(n);\n        std::iota(original.begin(),\
    \ original.end(), 0);\n        Ring ring(original);\n        for (int head = 0;\
    \ head < n; ++head, ring.rotate(1)) {\n            auto idx = ring.indices();\n\
    \            for (int l = 0; l < n; ++l) {\n                assert(ring.index(l)\
    \ == (head + l) % n && ring[l] == idx[l]);\n                for (int len = 0;\
    \ len <= n; ++len) {\n                    int used = 0;\n                    auto\
    \ parts = len == n ? ring.split_length(l, n) : ring.split(l, (l + len) % n);\n\
    \                    for (auto [s, t] : parts) {\n                        for\
    \ (int i = s; i < t; ++i) {\n                            assert(original[i] ==\
    \ ring[l + used]);\n                            ++used;\n                    \
    \    }\n                    }\n                    assert(used == len);\n    \
    \            }\n            }\n        }\n        for (int trial = 0; trial <\
    \ 140; ++trial) {\n            int len = int(original.size());\n            int\
    \ k = int(rng() % 301) - 150;\n            switch (rng() % 7) {\n            \
    \    case 0:\n                    ring.push_back(k);\n                    original.push_back(k);\n\
    \                    break;\n                case 1:\n                    if (len\
    \ > 1) {\n                        ring.pop_back();\n                        original.pop_back();\n\
    \                    }\n                    break;\n                case 2:\n\
    \                    std::ranges::sort(ring);\n                    std::ranges::sort(original);\n\
    \                    break;\n                case 3:\n                    std::reverse(ring.begin(),\
    \ ring.end());\n                    std::reverse(original.begin(), original.end());\n\
    \                    break;\n                case 4:\n                    ring[k]\
    \ = trial;\n                    original[(k % len + len) % len] = trial;\n   \
    \                 break;\n                default:\n                    ring.rotate(k);\n\
    \                    std::rotate(original.begin(), original.begin() + (k % len\
    \ + len) % len, original.end());\n            }\n            const auto& view\
    \ = ring;\n            assert(view.to_vector() == original);\n            assert(std::equal(view.rbegin(),\
    \ view.rend(), original.rbegin()));\n            assert(view.front() == original.front()\
    \ && view.back() == original.back());\n        }\n    }\n}\n\n}  // namespace\n\
    \nint main() {\n    check();\n    m1une::utilities::FastInput in;\n    m1une::utilities::FastOutput\
    \ out;\n    int q;\n    if (!in.read(q)) return 0;\n    Ring<int> ring(q);\n \
    \   int length = 0;\n    for (int i = 0; i < q; ++i) {\n        int type;\n  \
    \      in.read(type);\n        if (type == 0) {\n            ring.rotate(-1);\n\
    \            in.read(ring[0]);\n            ++length;\n        } else if (type\
    \ == 1) {\n            in.read(ring[length++]);\n        } else if (type == 2)\
    \ {\n            ring.rotate(1);\n            --length;\n        } else if (type\
    \ == 3) {\n            --length;\n        } else {\n            int index;\n \
    \           in.read(index);\n            out.println(ring[index]);\n        }\n\
    \    }\n}\n"
  dependsOn:
  - utilities/ring.hpp
  - utilities/ring_index.hpp
  - utilities/fast_io.hpp
  isVerificationFile: true
  path: verify/utilities/ring.test.cpp
  requiredBy: []
  timestamp: '2026-12-30 22:30:14+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/utilities/ring.test.cpp
layout: document
redirect_from:
- /verify/verify/utilities/ring.test.cpp
- /verify/verify/utilities/ring.test.cpp.html
title: verify/utilities/ring.test.cpp
---
