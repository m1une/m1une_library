---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: utilities/ring_index.hpp
    title: Ring Index
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/utilities/ring.test.cpp
    title: verify/utilities/ring.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 1 \"utilities/ring.hpp\"\n\n\n\n#include <algorithm>\n#include\
    \ <cassert>\n#include <compare>\n#include <cstddef>\n#include <initializer_list>\n\
    #include <iterator>\n#include <limits>\n#include <memory>\n#include <type_traits>\n\
    #include <utility>\n#include <vector>\n\n#line 1 \"utilities/ring_index.hpp\"\n\
    \n\n\n#line 6 \"utilities/ring_index.hpp\"\n#include <concepts>\n#line 9 \"utilities/ring_index.hpp\"\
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
    \ It) -> Ring<std::iter_value_t<It>>;\n\n}  // namespace m1une::utilities\n\n\n"
  code: "#ifndef M1UNE_UTILITIES_RING_HPP\n#define M1UNE_UTILITIES_RING_HPP 1\n\n\
    #include <algorithm>\n#include <cassert>\n#include <compare>\n#include <cstddef>\n\
    #include <initializer_list>\n#include <iterator>\n#include <limits>\n#include\
    \ <memory>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\n\
    #include \"ring_index.hpp\"\n\nnamespace m1une::utilities {\n\n// A vector with\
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
    \ It) -> Ring<std::iter_value_t<It>>;\n\n}  // namespace m1une::utilities\n\n\
    #endif  // M1UNE_UTILITIES_RING_HPP\n"
  dependsOn:
  - utilities/ring_index.hpp
  isVerificationFile: false
  path: utilities/ring.hpp
  requiredBy: []
  timestamp: '2026-12-30 22:30:14+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/utilities/ring.test.cpp
documentation_of: utilities/ring.hpp
layout: document
title: Ring
---

## Overview

`m1une::utilities::Ring<T>` owns a circular array with vector-style
construction, mutable subscripts and random-access iterators. `a[-1]`
accesses the last element, `a[a.size()]` accesses the first and `a.rotate(k)`
makes the old `a[k]` the new front in $O(1)$ time.

Use [`RingIndex`](https://m1une.github.io/m1une_library/utilities/ring_index.hpp)
when a separate array or segment tree already holds the data.

<!-- verify-run -->
```cpp
#include "utilities/ring.hpp"
#include <algorithm>
#include <cassert>

int main() {
    m1une::utilities::Ring<int> a = {1, 2, 3, 4, 5};
    a.rotate(2);          // 3 4 5 1 2
    a[-1] = 9;            // 3 4 5 1 9
    a.rotate(-1);         // 9 3 4 5 1
    assert(a[5] == 9 && a.back() == 1);
    for (int& x : a) ++x;
    std::sort(a.begin(), a.end());
    std::vector<int> expected = {2, 4, 5, 6, 10};
    assert(a.to_vector() == expected);
}
```

## Construction and access

`T` defaults to `int` and must meet the `std::vector<T>` requirements
of each operation used. Sizes are in $[0,\mathrm{INT\_MAX}]$. Use
`Ring<int> a(n)` for $n$ elements and `Ring<int> a{n}` for one element
equal to $n$. Storage is a vector and a single head index. Times below
count scalar operations and use $N=$ `size()`.

| Method | Behavior | Time |
| --- | --- | --- |
| `Ring()` | Start empty. | $O(1)$ |
| `explicit Ring(int n)` | Value-initialize $n$ elements. | $O(n)$ |
| `Ring(int n, const T& value)` | Fill with $n$ copies of `value`. | $O(n)$ |
| `explicit Ring(std::vector<T> values)` | Take ownership of the vector argument. | $O(N)$ for a copy, $O(1)$ for a move |
| `Ring(std::initializer_list<T> values)` | Copy the listed elements in order. | $O(N)$ |
| `template <std::input_iterator It> Ring(It first, It last)` | Construct from `[first,last)`. | $O(N)$ |
| `int size() const`, `bool empty() const` | Read the length or test for zero elements. | $O(1)$ |
| `reference operator[](long long i)`, `const_reference operator[](long long i) const` | Element at signed offset $i$ from the current front, wrapping in either direction. | $O(1)$ |
| `reference front()`, `const_reference front() const` | Same as `a[0]`. | $O(1)$ |
| `reference back()`, `const_reference back() const` | Same as `a[-1]`. | $O(1)$ |
| `void rotate(long long steps)` | Positive steps rotate left and negative steps rotate right. Empty rings stay empty. | $O(1)$ |
| `std::vector<T> to_vector() const` | Copy the elements in current logical order. | $O(N)$ |

Element access and index operations require a nonempty ring. Rotation
changes only the head index. References remain attached to the same
stored elements. Iterators refer to logical positions, so after a rotation
`*a.begin()` reads the new front.

## Iteration and resizing

Iterators cover one lap in the current order. They are random-access and
the logical range may cross the end of the storage. Standard algorithms,
range-based loops and [Fast I/O](https://m1une.github.io/m1une_library/utilities/fast_io.hpp)
can use this range directly.

| Method | Behavior | Time |
| --- | --- | --- |
| `iterator begin()`, `iterator end()` | Mutable logical range. | $O(1)$ |
| `const_iterator begin() const`, `const_iterator end() const` | Read-only logical range. | $O(1)$ |
| `const_iterator cbegin() const`, `const_iterator cend() const` | Explicit read-only iterators. | $O(1)$ |
| `reverse_iterator rbegin()`, `reverse_iterator rend()` | Traverse from back to front. | $O(1)$ |
| `const_reverse_iterator rbegin() const`, `const_reverse_iterator rend() const` | Read-only reverse iterators. | $O(1)$ |
| `void reserve(int n)` | Reserve capacity, preserving the current order. | $O(N)$ worst case |
| `void clear()` | Remove all elements. | $O(N)$ |
| `void resize(int n)`, `void resize(int n, T value)` | Keep the prefix, dropping excess elements or appending default values or copies of `value`. | $O(N+n)$ worst case |
| `void push_back(T value)` | Append to the logical end. | Amortized $O(1)$ with head zero, $O(N)$ otherwise |
| `void pop_back()` | Remove the logical last element. Requires a nonempty ring. | $O(1)$ with head zero, $O(N)$ otherwise |

When changing length with a nonzero head, `push_back`, `pop_back` and
`resize` first reorder the buffer so the logical front occupies slot zero.
Reacquire references and iterators after changing length. For example,
appending 4 to a rotated sequence `[2, 3, 1]` gives `[2, 3, 1, 4]`.

## Circular positions and intervals

Positions increase clockwise. Distances and membership use logical positions
in $[0,N)$. The right endpoint $r$ may also equal $N$. Interval splitting
returns the corresponding **storage indices** in traversal order, accounting
for the current rotation. See [`RingIndex::Ranges`](https://m1une.github.io/m1une_library/utilities/ring_index.hpp#splitting-intervals)
for the return type.

| Method | Result | Time |
| --- | --- | --- |
| `RingIndex<int> indices() const` | Independent snapshot of the current index mapping. | $O(1)$ |
| `int index(long long i) const` | Storage slot of `a[i]`. | $O(1)$ |
| `int next(int i) const`, `int prev(int i) const` | One step clockwise or counterclockwise. | $O(1)$ |
| `int advance(int i, long long steps) const` | Move by a signed number of steps. | $O(1)$ |
| `int cw_dist(int from, int to) const`, `int ccw_dist(int from, int to) const` | Steps in the indicated direction. | $O(1)$ |
| `int dist(int from, int to) const` | Shorter distance. | $O(1)$ |
| `bool contains(int l, int r, int x) const` | Membership in clockwise $[l,r)$. | $O(1)$ |
| `Ranges split(int l, int r) const` | Split clockwise $[l,r)$, empty if $l=r$. | $O(1)$ |
| `Ranges split_length(int start, int length) const` | Split `length` positions beginning at `start`, with $0\le\mathrm{length}\le N$. | $O(1)$ |
