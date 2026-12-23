#define PROBLEM "https://judge.yosupo.jp/problem/deque"

#include "../../../ds/deque/rollback_deque.hpp"
#include "../../../utilities/fast_io.hpp"

int main() {
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    m1une::ds::RollbackDeque<int> deque;
    int q;
    in >> q;
    while (q--) {
        int type, x;
        in >> type;
        if (type == 2) deque.pop_front();
        else if (type == 3) deque.pop_back();
        else {
            in >> x;
            if (type == 0) deque.push_front(x);
            if (type == 1) deque.push_back(x);
            if (type == 4) out << deque[x] << '\n';
        }
    }
}
