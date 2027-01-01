---
title: Bit Matrix
documentation_of: ../../../math/matrix/bit_matrix.hpp
---

## Overview

`BitMatrix` is a dynamically sized matrix over the field $\mathrm{GF}(2)$.
Row addition and Gaussian elimination process $w=64$ entries per word.
For an $R\times C$ matrix, each row uses $O(C/w)$ words. A partial word
still occupies one word. For square matrices, write $N=R=C$.

Use it for binary linear systems, XOR constraints, parity transitions, binary
matrix multiplication, ranks, determinants, and inverses.

## Construction and Access

| Interface | Description | Complexity |
| --- | --- | --- |
| `BitMatrix()` | Constructs a `0 x 0` matrix. | $O(1)$ |
| `BitMatrix(int rows, int cols, bool value = false)` | Constructs a matrix filled with `value`. Either dimension may be zero. | $O(RC/w)$ |
| `rows()`, `cols()`, `blocks_per_row()`, `empty()` | Returns shape or storage information. | $O(1)$ |
| `matrix[row][col]`, `matrix(row, col)`, `get(row, col)` | Reads one entry. Non-const indexed access returns an assignable bit proxy. | $O(1)$ |
| `set(row, col, value)`, `reset(row, col)`, `flip(row, col)` | Changes one entry. | $O(1)$ |
| `clear()` | Sets every entry to zero. | $O(RC/w)$ |
| `set_row(row, bits)` | Replaces a row from a `0`/`1` string of length `cols`. | $O(C)$ |
| `row_string(row)` | Returns one row as a `0`/`1` string. | $O(C)$ |

Dimensions and indices are checked with `assert`.

## Matrix Operations

All arithmetic is over $\mathrm{GF}(2)$, so addition, subtraction, and XOR are
the same operation.

| Interface | Description | Complexity |
| --- | --- | --- |
| `BitMatrix::identity(size)` | Returns the identity matrix. | $O(N^2/w)$ |
| `transposed()` | Returns the transpose. | $O(RC)$ |
| `swap_rows(first, second)` | Exchanges two rows. | $O(C/w)$ |
| `xor_rows(target, source, first_col)` | XORs the source row into the target starting at column $j$ (`first_col`, default `0`). | $O((C-j)/w)$ |
| `+`, `-`, `^`, `+=`, `-=`, `^=` | Entrywise GF(2) addition. Shapes must match. | $O(RC/w)$ |
| `lhs * rhs`, `lhs *= rhs` | Multiplies an $R\times C$ matrix by a $C\times K$ matrix. | $O(RCK/w)$ worst case |
| `==`, `!=` | Compares shapes and packed entries. | $O(RC/w)$ |
| `pow(exponent)` | Raises a square matrix to a nonnegative power $e$. | $O(N^3\log e/w)$ |

**Row operations.** With 4096 columns, a full row XOR takes 64 word
XORs. During elimination, `xor_rows` skips the complete words before
the pivot. A $4096\times4096$ matrix stores its entries in 2 MiB.

## Linear Algebra

| Function | Signature | Description | Complexity |
| --- | --- | --- | --- |
| `reduced_row_echelon_form` | `BitRowReduction reduced_row_echelon_form(BitMatrix matrix)` | Returns the reduced matrix and pivot columns. | $O(RC\min(R,C)/w)$ |
| `matrix_rank` | `int matrix_rank(BitMatrix matrix)` | Returns the GF(2) rank. It transposes tall matrices first. | $O(\min(R,C)^2\max(R,C)/w + RC)$ |
| `determinant` | `bool determinant(const BitMatrix& matrix)` | Returns the determinant of a square matrix. | $O(N^3/w)$ |
| `inverse` | `std::optional<BitMatrix> inverse(const BitMatrix& matrix)` | Returns the inverse, or `std::nullopt` if singular. | $O(N^3/w)$ |
| `solve_linear_system` | `BitLinearSystemResult solve_linear_system(const BitMatrix& coefficients, const std::vector<bool>& constants)` | Solves `coefficients * x = constants`, returning one solution and a nullspace basis. | $O(RC\min(R,C)/w + C^2)$ including basis output |

`BitRowReduction` contains `matrix`, `pivot_columns`, and `rank()`.

`BitLinearSystemResult` contains `consistent`, `particular_solution`,
`nullspace_basis`, and `pivot_columns`. It also provides `rank()`, `nullity()`,
and `has_unique_solution()`.

## Example

```cpp
#include "math/matrix/bit_matrix.hpp"

#include <iostream>

int main() {
    m1une::matrix::BitMatrix matrix(3, 3);
    matrix.set_row(0, "110");
    matrix.set_row(1, "011");
    matrix.set_row(2, "101");

    std::cout << m1une::matrix::matrix_rank(matrix) << "\n";  // 2
    auto inverse = m1une::matrix::inverse(matrix);
    std::cout << inverse.has_value() << "\n";  // 0
}
```
