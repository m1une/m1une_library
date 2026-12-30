#ifndef M1UNE_UTILITIES_RING_HPP
#define M1UNE_UTILITIES_RING_HPP 1

#include <algorithm>
#include <cassert>
#include <compare>
#include <cstddef>
#include <initializer_list>
#include <iterator>
#include <limits>
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

#include "ring_index.hpp"

namespace m1une::utilities {

// A vector with wrapping subscripts and constant-time rotation.
template <class T = int>
class Ring {
    std::vector<T> _data;
    int _head = 0;

    static int checked_size(int n) {
        assert(n >= 0);
        return n;
    }

    // Only a change in length may need to put the logical front at slot 0.
    void linearize() {
        if (_head && !_data.empty()) {
            std::rotate(_data.begin(), _data.begin() + _head, _data.end());
        }
        _head = 0;
    }

    // Iterators cover one logical lap. Unlike subscripts they never wrap
    // past end(), and dereferencing a valid iterator needs no division.
    int slot(int i) const {
        assert(0 <= i && i < size());
        const int tail = size() - _head;
        return i < tail ? i + _head : i - tail;
    }

    template <bool Const>
    class Iterator {
        using Owner = std::conditional_t<Const, const Ring, Ring>;
        Owner* owner = nullptr;
        int pos = 0;
        friend class Ring;
        template <bool> friend class Iterator;
        Iterator(Owner* owner, int pos) : owner(owner), pos(pos) {}

       public:
        using iterator_category = std::random_access_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using reference = std::conditional_t<Const, typename std::vector<T>::const_reference,
                                             typename std::vector<T>::reference>;
        using pointer = std::conditional_t<Const, const T*, T*>;

        Iterator() = default;
        template <bool Other> requires (Const && !Other)
        Iterator(const Iterator<Other>& it) : owner(it.owner), pos(it.pos) {}

        reference operator*() const { return owner->_data[owner->slot(pos)]; }
        pointer operator->() const requires std::is_reference_v<reference> {
            return std::addressof(**this);
        }
        reference operator[](difference_type d) const { return *(*this + d); }
        Iterator& operator++() { ++pos; return *this; }
        Iterator& operator--() { --pos; return *this; }
        Iterator operator++(int) { auto old = *this; ++*this; return old; }
        Iterator operator--(int) { auto old = *this; --*this; return old; }
        Iterator& operator+=(difference_type d) { pos += d; return *this; }
        Iterator& operator-=(difference_type d) { pos -= d; return *this; }
        friend Iterator operator+(Iterator it, difference_type d) { return it += d; }
        friend Iterator operator+(difference_type d, Iterator it) { return it += d; }
        friend Iterator operator-(Iterator it, difference_type d) { return it -= d; }
        friend difference_type operator-(Iterator a, Iterator b) {
            assert(a.owner == b.owner);
            return a.pos - b.pos;
        }
        friend bool operator==(Iterator, Iterator) = default;
        friend auto operator<=>(Iterator a, Iterator b) {
            assert(a.owner == b.owner);
            return a.pos <=> b.pos;
        }
    };

   public:
    using value_type = T;
    using reference = typename std::vector<T>::reference;
    using const_reference = typename std::vector<T>::const_reference;
    using iterator = Iterator<false>;
    using const_iterator = Iterator<true>;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;
    using Ranges = RingIndex<int>::Ranges;

    Ring() = default;
    explicit Ring(int n) : _data(checked_size(n)) {}
    Ring(int n, const T& value) : _data(checked_size(n), value) {}
    explicit Ring(std::vector<T> values) : _data(std::move(values)) {
        assert(_data.size() <= std::numeric_limits<int>::max());
    }
    Ring(std::initializer_list<T> values) : Ring(std::vector<T>(values)) {}
    template <std::input_iterator It>
    Ring(It first, It last) : Ring(std::vector<T>(first, last)) {}

    int size() const { return int(_data.size()); }
    bool empty() const { return _data.empty(); }
    RingIndex<int> indices() const { return RingIndex<int>(size(), _head); }
    int index(long long i) const { return indices()[i]; }
    reference operator[](long long i) { return _data[index(i)]; }
    const_reference operator[](long long i) const { return _data[index(i)]; }
    reference front() { return (*this)[0]; }
    const_reference front() const { return (*this)[0]; }
    reference back() { return (*this)[-1]; }
    const_reference back() const { return (*this)[-1]; }

    // Positive steps rotate left: the old element at steps becomes the front.
    void rotate(long long steps) {
        if (!empty()) _head = index(steps);
    }

    int next(int i) const { return indices().next(i); }
    int prev(int i) const { return indices().prev(i); }
    int advance(int i, long long steps) const { return indices().advance(i, steps); }
    int cw_dist(int from, int to) const { return indices().cw_dist(from, to); }
    int ccw_dist(int from, int to) const { return indices().ccw_dist(from, to); }
    int dist(int from, int to) const { return indices().dist(from, to); }
    bool contains(int l, int r, int x) const { return indices().contains(l, r, x); }
    Ranges split(int l, int r) const { return indices().split(l, r); }
    Ranges split_length(int start, int length) const {
        return indices().split_length(start, length);
    }

    iterator begin() { return iterator(this, 0); }
    iterator end() { return iterator(this, size()); }
    const_iterator begin() const { return const_iterator(this, 0); }
    const_iterator end() const { return const_iterator(this, size()); }
    const_iterator cbegin() const { return begin(); }
    const_iterator cend() const { return end(); }
    reverse_iterator rbegin() { return reverse_iterator(end()); }
    reverse_iterator rend() { return reverse_iterator(begin()); }
    const_reverse_iterator rbegin() const { return const_reverse_iterator(end()); }
    const_reverse_iterator rend() const { return const_reverse_iterator(begin()); }
    std::vector<T> to_vector() const { return std::vector<T>(begin(), end()); }

    void reserve(int n) { _data.reserve(checked_size(n)); }
    void clear() {
        _data.clear();
        _head = 0;
    }
    void resize(int n) {
        if (n == size()) return;
        linearize();
        _data.resize(checked_size(n));
    }
    void resize(int n, T value) {
        if (n == size()) return;
        linearize();
        _data.resize(checked_size(n), value);
    }
    void push_back(T value) {
        assert(size() < std::numeric_limits<int>::max());
        linearize();
        _data.push_back(std::move(value));
    }
    void pop_back() {
        assert(!empty());
        linearize();
        _data.pop_back();
    }
};

template <std::input_iterator It>
Ring(It, It) -> Ring<std::iter_value_t<It>>;

}  // namespace m1une::utilities

#endif  // M1UNE_UTILITIES_RING_HPP
