#ifndef M1UNE_DS_DYNAMIC_ARRAY_ROLLBACK_DYNAMIC_ARRAY_HPP
#define M1UNE_DS_DYNAMIC_ARRAY_ROLLBACK_DYNAMIC_ARRAY_HPP 1

#include <cassert>
#include <initializer_list>
#include <utility>
#include <vector>

#include "../detail/rollback_array_history.hpp"
#include "dynamic_array.hpp"

namespace m1une {
namespace ds {

template <class T>
struct RollbackDynamicArray {
   private:
    DynamicArray<T> _data;
    detail::RollbackArrayHistory<T> _history;
    std::vector<std::size_t> _checkpoints;

    void record_insert(int pos, int count) {
        if (!_checkpoints.empty()) {
            _history.insert(pos, count);
        }
    }

   public:
    RollbackDynamicArray() = default;
    explicit RollbackDynamicArray(int n) : _data(n) {}
    RollbackDynamicArray(int n, const T& value) : _data(n, value) {}
    explicit RollbackDynamicArray(const std::vector<T>& values) : _data(values) {}
    explicit RollbackDynamicArray(std::vector<T>&& values) : _data(std::move(values)) {}
    RollbackDynamicArray(std::initializer_list<T> init) : _data(init) {}

    int size() const { return _data.size(); }
    bool empty() const { return _data.empty(); }
    std::size_t node_count() const { return std::size_t(size()); }

    void clear() {
        if (!_checkpoints.empty()) _history.erase_range(0, _data.to_vector());
        _data.clear();
    }

    void insert(int pos, T value) {
        _data.insert(pos, std::move(value));
        record_insert(pos, 1);
    }

    void insert(int pos, const std::vector<T>& values) {
        _data.insert(pos, values);
        record_insert(pos, int(values.size()));
    }

    void insert(int pos, std::vector<T>&& values) {
        int count = int(values.size());
        _data.insert(pos, std::move(values));
        record_insert(pos, count);
    }

    void insert(int pos, std::initializer_list<T> values) {
        insert(pos, std::vector<T>(values));
    }

    void insert(int pos, const RollbackDynamicArray& other) {
        insert(pos, other._data);
    }

    void insert(int pos, const DynamicArray<T>& other) {
        int count = other.size();  // Capture the length before self-insertion.
        _data.insert(pos, other);
        record_insert(pos, count);
    }

    void push_back(T value) { insert(size(), std::move(value)); }
    void push_front(T value) { insert(0, std::move(value)); }
    void append(const std::vector<T>& values) { insert(size(), values); }
    void append(std::vector<T>&& values) { insert(size(), std::move(values)); }
    void append(const RollbackDynamicArray& other) { insert(size(), other); }
    void append(const DynamicArray<T>& other) { insert(size(), other); }

    void erase(int pos) {
        if (!_checkpoints.empty()) {
            _history.erase(pos, _data.get(pos));
        }
        _data.erase(pos);
    }

    void erase(int left, int right) {
        assert(0 <= left && left <= right && right <= size());
        if (left == right) return;
        if (right - left == 1) return erase(left);
        if (!_checkpoints.empty()) _history.erase_range(left, _data.to_vector(left, right));
        _data.erase(left, right);
    }

    void pop_back() {
        assert(!empty());
        erase(size() - 1);
    }

    void pop_front() {
        assert(!empty());
        erase(0);
    }

    const T& at(int pos) const { return _data.at(pos); }
    const T& operator[](int pos) const { return _data[pos]; }
    const T& front() const { return _data.front(); }
    const T& back() const { return _data.back(); }
    T get(int pos) const { return _data.get(pos); }

    void set(int pos, T value) {
        if (!_checkpoints.empty()) _history.set(pos, _data.get(pos));
        _data.set(pos, std::move(value));
    }

    void set_inplace(int pos, T value) { set(pos, std::move(value)); }

    void reverse(int left, int right) {
        _data.reverse(left, right);
        if (!_checkpoints.empty()) {
            _history.reverse(left, right);
        }
    }

    void reverse() { reverse(0, size()); }

    void rotate(int left, int middle, int right) {
        _data.rotate(left, middle, right);
        if (!_checkpoints.empty()) {
            _history.rotate(left, middle, right);
        }
    }

    std::vector<T> to_vector() const { return _data.to_vector(); }
    std::vector<T> to_vector(int left, int right) const { return _data.to_vector(left, right); }

    std::pair<DynamicArray<T>, DynamicArray<T>> split(int pos) const {
        assert(0 <= pos && pos <= size());
        return {DynamicArray<T>(_data.to_vector(0, pos)), split_off(pos)};
    }

    DynamicArray<T> split_off(int pos) const {
        return DynamicArray<T>(_data.to_vector(pos, size()));
    }

    int snapshot() { _checkpoints.push_back(_history.size()); return int(_checkpoints.size()); }
    int snapshot_count() const { return int(_checkpoints.size()); }

    void reserve_snapshots(int count) {
        assert(0 <= count);
        _checkpoints.reserve(count);
    }

    void rollback(int state) {
        assert(1 <= state && state <= snapshot_count());
        _history.restore(_data, _checkpoints[state - 1]);
        _checkpoints.resize(state);
    }

    void clear_history() { _history.clear(); _checkpoints.clear(); }

    void release() {
        _data.clear();
        _history.clear();
        _checkpoints.clear();
    }
};

}  // namespace ds
}  // namespace m1une

#endif  // M1UNE_DS_DYNAMIC_ARRAY_ROLLBACK_DYNAMIC_ARRAY_HPP
