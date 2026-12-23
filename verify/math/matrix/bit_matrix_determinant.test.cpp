#define PROBLEM "https://judge.yosupo.jp/problem/matrix_det_mod_2"

#include <cassert>
#include <string>
#include "../../../math/matrix/bit_matrix.hpp"
#include "../../../utilities/fast_io.hpp"

int main() {
    m1une::utilities::FastInput in;
    m1une::utilities::FastOutput out;
    using namespace m1une::matrix;
    for (int n : {1, 63, 64, 65, 127, 128, 129}) {
        BitMatrix a(n, n);
        for (int i = 0; i < n; i++) a.set(i, i);
        assert(determinant(a));
        a.reset(n - 1, n - 1);
        assert(!determinant(a));
        if (n > 1) {
            a.set(n - 1, 0);
            assert(!determinant(a));
        }
    }
    int n;
    in >> n;
    BitMatrix a(n, n);
    for (int i = 0; i < n; i++) {
        std::string row;
        in >> row;
        a.set_row(i, row);
    }
    out << int(determinant(a)) << '\n';
}
