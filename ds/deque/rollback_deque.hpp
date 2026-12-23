#ifndef M1UNE_DS_DEQUE_ROLLBACK_DEQUE_HPP
#define M1UNE_DS_DEQUE_ROLLBACK_DEQUE_HPP 1

#include <cassert>
#include <deque>
#include <optional>
#include <utility>
#include <vector>

namespace m1une {
namespace ds {

template <class T>
struct RollbackDeque {
   private:
    enum class Kind { push_front, push_back, pop_front, pop_back, clear };
    struct Entry {
        Kind kind;
        std::optional<T> value;
    };

    std::deque<T> _values;
    // Only clear needs to retain a whole deque. Restore them in LIFO order.
    std::deque<std::deque<T>> _cleared;
    std::vector<Entry> _history;
    std::vector<std::size_t> _checkpoints;
    std::size_t _stored_values = 0;

    void record_push(Kind kind) {
        if (!_checkpoints.empty()) _history.push_back(Entry{kind, std::nullopt});
        ++_stored_values;
    }

   public:
    RollbackDeque() = default;

    int size() const { return int(_values.size()); }
    bool empty() const { return _values.empty(); }
    std::size_t node_count() const { return _stored_values; }

    const T& operator[](int i) const {
        assert(0 <= i && i < size());
        return _values[i];
    }

    const T& front() const {
        assert(!empty());
        return _values.front();
    }

    const T& back() const {
        assert(!empty());
        return _values.back();
    }

    void push_front(T value) {
        record_push(Kind::push_front);
        _values.push_front(std::move(value));
    }

    template <class... Args>
    void emplace_front(Args&&... args) {
        record_push(Kind::push_front);
        _values.emplace_front(std::forward<Args>(args)...);
    }

    void push_back(T value) {
        record_push(Kind::push_back);
        _values.push_back(std::move(value));
    }

    template <class... Args>
    void emplace_back(Args&&... args) {
        record_push(Kind::push_back);
        _values.emplace_back(std::forward<Args>(args)...);
    }

    void pop_front() {
        assert(!empty());
        if (_checkpoints.empty()) {
            _values.pop_front();
            --_stored_values;
        } else {
            Entry entry{Kind::pop_front, std::nullopt};
            entry.value.emplace(std::move(_values.front()));
            _values.pop_front();
            _history.push_back(std::move(entry));
        }
    }

    void pop_back() {
        assert(!empty());
        if (_checkpoints.empty()) {
            _values.pop_back();
            --_stored_values;
        } else {
            Entry entry{Kind::pop_back, std::nullopt};
            entry.value.emplace(std::move(_values.back()));
            _values.pop_back();
            _history.push_back(std::move(entry));
        }
    }

    void clear() {
        if (_checkpoints.empty()) {
            _stored_values -= _values.size();
            _values.clear();
        } else {
            Entry entry{Kind::clear, std::nullopt};
            _cleared.emplace_back();
            _cleared.back().swap(_values);
            _history.push_back(std::move(entry));
        }
    }

    int snapshot() {
        _checkpoints.push_back(_history.size());
        return int(_checkpoints.size());
    }
    int snapshot_count() const { return int(_checkpoints.size()); }

    void reserve_snapshots(int count) {
        assert(0 <= count);
        _checkpoints.reserve(count);
    }

   private:
    void restore_one() {
        Entry entry = std::move(_history.back());
        _history.pop_back();
        if (entry.kind == Kind::push_front) {
            _values.pop_front();
            --_stored_values;
        } else if (entry.kind == Kind::push_back) {
            _values.pop_back();
            --_stored_values;
        } else if (entry.kind == Kind::pop_front) {
            _values.push_front(std::move(*entry.value));
        } else if (entry.kind == Kind::pop_back) {
            _values.push_back(std::move(*entry.value));
        } else {
            _values.swap(_cleared.back());
            _cleared.pop_back();
        }
    }

   public:
    void rollback(int state) {
        assert(1 <= state && state <= snapshot_count());
        while (_history.size() > _checkpoints[state - 1]) restore_one();
        _checkpoints.resize(state);
    }

    void clear_history() {
        _cleared.clear();
        _history.clear();
        _checkpoints.clear();
        _stored_values = _values.size();
    }

    void release() {
        _values.clear();
        clear_history();
    }
};

}  // namespace ds
}  // namespace m1une

#endif  // M1UNE_DS_DEQUE_ROLLBACK_DEQUE_HPP
