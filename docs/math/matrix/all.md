---
title: Matrix Bundle
documentation_of: ../../../math/matrix/all.hpp
---

## Overview

`math/matrix/all.hpp` includes the complete dense and packed GF(2) matrix
module.

## Choosing a Matrix Algorithm

Start with the coefficient domain. When $A$ is $N\times N$, the following
bounds count scalar operations. Let $M$ count stored entries of a sparse
matrix, including duplicates.

| Target | Use | Time and assumptions |
| --- | --- | --- |
| $A^k$ | [`A.pow(k)`](https://m1une.github.io/m1une_library/math/matrix/matrix.hpp) | $O(N^3\log(k+2))$ for a nonnegative integer $k$. No division needed. |
| $\operatorname{rank}(A)$, $\det A$ or $A^{-1}$ | [`matrix_rank`, `determinant` or `inverse`](https://m1une.github.io/m1une_library/math/matrix/linear_algebra.hpp) | $O(N^3)$ over a field. `inverse` returns `std::nullopt` for a singular matrix. |
| $Ax=b$ over a field | [`solve_linear_system(A, b)`](https://m1une.github.io/m1une_library/math/matrix/linear_algebra.hpp) | $O(N^3)$ for a square system. Also accepts rectangular systems. |
| $Ax=b$ over $\mathbb F_2$ | [`BitMatrix` and `solve_linear_system`](https://m1une.github.io/m1une_library/math/matrix/bit_matrix.hpp) | $O(N^2\lceil N/64\rceil)$ word operations for a square system. Rows are packed into 64-bit words. |
| $\det A\bmod m$ for any positive $m$ | [`determinant_mod(A, m)`](https://m1une.github.io/m1une_library/math/matrix/determinant_mod.hpp) | $O(N^3+N^2\log m)$ for integral entries up to 64 bits. Composite moduli are allowed. |
| $\det A$ from sparse entries over a large finite field | [`sparse_determinant`](https://m1une.github.io/m1une_library/math/matrix/sparse_determinant.hpp) | Expected $O(N(M+N))$ with $O(N+M)$ space. The solver retries randomized preconditioning. |
| $\det(xI-A)$ or $\operatorname{adj}(A)$ | [`characteristic_polynomial`](https://m1une.github.io/m1une_library/math/matrix/characteristic_polynomial.hpp) or [`adjugate`](https://m1une.github.io/m1une_library/math/matrix/adjugate.hpp) | $O(N^3)$ over a field, including singular matrices. |

For a linear system, check `consistent` first. When there are free variables,
`particular_solution` and `nullspace_basis` describe all solutions. For
floating-point data, choose `eps` to match the scale of your inputs.
Ordinary integer division and division modulo a composite number do not
provide the field operations required by elimination.

### Weighted pairings

For even $N$ and a zero diagonal, use [`hafnian`](https://m1une.github.io/m1une_library/math/matrix/hafnian.hpp)
on a symmetric matrix to sum the products of edge weights over perfect
matchings in $O(N^4 2^{N/2})$ time. [`pfaffian`](https://m1une.github.io/m1une_library/math/matrix/pfaffian.hpp)
computes the signed pairing sum on an alternating matrix over a field in
$O(N^3)$. To select an optimal matching, see the
[matching guide](https://m1une.github.io/m1une_library/graph/all.hpp#choosing-a-matching-algorithm).

## Included Headers

| Header | Contents |
| --- | --- |
| [`math/matrix/adjugate.hpp`](https://m1une.github.io/m1une_library/math/matrix/adjugate.hpp) | Cubic-time adjugate matrix over a field, including singular matrices. |
| [`math/matrix/bit_matrix.hpp`](https://m1une.github.io/m1une_library/math/matrix/bit_matrix.hpp) | Packed GF(2) matrices, arithmetic, multiplication, elimination, rank, inverse, and linear systems. |
| [`math/matrix/characteristic_polynomial.hpp`](https://m1une.github.io/m1une_library/math/matrix/characteristic_polynomial.hpp) | Characteristic polynomial of a square matrix over a field. |
| [`math/matrix/determinant_mod.hpp`](https://m1une.github.io/m1une_library/math/matrix/determinant_mod.hpp) | Determinant modulo an arbitrary positive, possibly composite modulus. |
| [`math/matrix/pfaffian.hpp`](https://m1une.github.io/m1une_library/math/matrix/pfaffian.hpp) | Cubic-time Pfaffian of an alternating matrix. |
| [`math/matrix/hafnian.hpp`](https://m1une.github.io/m1une_library/math/matrix/hafnian.hpp) | Exact hafnian of a small symmetric matrix. |
| [`math/matrix/sparse_determinant.hpp`](https://m1une.github.io/m1une_library/math/matrix/sparse_determinant.hpp) | Randomized black-box determinant of a sparse matrix over a finite field. |
| [`math/matrix/matrix.hpp`](https://m1une.github.io/m1une_library/math/matrix/matrix.hpp) | Row-major dense matrices, arithmetic, multiplication, transposition, matrix-vector products, and powers. |
| [`math/matrix/linear_algebra.hpp`](https://m1une.github.io/m1une_library/math/matrix/linear_algebra.hpp) | Gaussian elimination, rank, determinant, inverse, and linear systems. |
