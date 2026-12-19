---
title: Math All
documentation_of: ../../math/all.hpp
---

## Overview

`math/all.hpp` includes every general math header in this directory, including
the FPS/polynomial and dense-matrix subcategories.

Public namespaces stay flat and short: general math helpers use `m1une::math`,
FPS helpers use `m1une::fps`, and dense matrix helpers use `m1une::matrix`.

For polynomial operations, see the [FPS formula tables](https://m1une.github.io/m1une_library/math/fps/all.hpp#choosing-an-fps-operation)
and the [convolution guide](https://m1une.github.io/m1une_library/math/fps/all.hpp#choosing-a-convolution).
For linear systems or determinants, [choose a matrix algorithm](https://m1une.github.io/m1une_library/math/matrix/all.hpp#choosing-a-matrix-algorithm)
by coefficient domain and sparsity.

## Choosing a Prime Tool

Let $B$ be the largest value you will query. For factorization use a
positive integer $x$. Primality tests also accept zero.

| Workload | Use | Cost |
| --- | --- | --- |
| Enumerate primes through $B$ or answer many bounded queries | [`PrimeSieve(B)`](https://m1une.github.io/m1une_library/math/prime_sieve.hpp) | $O(B)$ setup and space, $O(1)$ per primality test and $O(\log x)$ to factor $x\ge 2$ |
| Test an isolated unsigned 64-bit value | [`is_prime(x)`](https://m1une.github.io/m1une_library/math/prime_factorization.hpp) | Deterministic on this range, $O(\log(x+2))$ modular multiplications |
| Factor isolated positive 64-bit values | [`prime_factorize(x)`](https://m1une.github.io/m1une_library/math/prime_factorization.hpp) | No table up to $B$. Running time varies with the input. |

Check memory before building the sieve. Its smallest-factor array stores
$B+1$ integers in addition to the prime list. With four-byte integers and
$B=10^7$, that array alone needs about 38 MiB. If only a few queries exceed
your sieve limit, use the 64-bit functions for those outliers.

`sieve.factorize(x)` and `prime_factorize(x)` return prime-exponent pairs.
For the repeated list of factors, use `prime_factors(x)`.

## Choosing a Header

You usually do not need to include this entire bundle:

* Use `modint.hpp` for arithmetic modulo a fixed number such as `998244353`.
* Use `modular_square_root.hpp` to solve `x * x = value (mod prime)`.
* Use `modular_kth_root.hpp` to solve `x^k = value (mod prime)`.
* Use `discrete_logarithm.hpp` to solve `base^x = target (mod mod)` for the
  smallest nonnegative exponent.
* Use `base_n.hpp` to convert nonnegative integers to and from arbitrary-base
  digit sequences.
* Use `bitwise_convolution.hpp` for OR, AND, or XOR convolution over mask
  indices.
* Use `divisor_convolution.hpp` for GCD or LCM convolution over positive
  integer indices.
* Use `subset_convolution.hpp` to combine values indexed by disjoint submasks.
* Use `set_power_series.hpp` for inverse, division, exponential, logarithm,
  integer powers, and normalized square roots under subset convolution.
* Use `multivariate_convolution.hpp` for truncated or cyclic convolution of
  flattened multidimensional arrays.
* Use `xor_basis.hpp` to maintain the XOR span of a set of unsigned integers.
* Use `gaussian_integer.hpp` for exact arithmetic, Euclidean division, and GCDs
  in the Gaussian integers.
* Use `generalized_floor_sum.hpp` for polynomial moments of
  `floor((a * i + b) / mod)`.
* Use `zeta_mobius_transform.hpp` for subset, superset, divisor, and multiple
  transforms.
* Use `combinatorics.hpp` for many factorial, combination, or permutation
  queries under a prime modulus.
* Use `binomial_coefficient_mod.hpp` for huge binomial arguments modulo one
  fixed prime-power or composite modulus.
* Use `lucas.hpp` for binomial coefficients with huge arguments modulo a small
  prime.
* Use `bernoulli.hpp` for Bernoulli numbers, Bernoulli polynomials, Faulhaber
  sums, and polynomial discrete integration.
* Use `combinatorial_sequences.hpp` for Catalan, Bell, Stirling, partition, or
  derangement numbers.
* Use `partition_function.hpp` when only integer partition numbers are needed.
* Use `prefix_sum_of_binom.hpp` for online or offline queries of
  $\sum_{k=0}^{m-1}\binom{n}{k}$.
* Use `cyclotomic_polynomial.hpp` to construct the polynomial of primitive
  roots of unity of a given order.
* Use `prime_sieve.hpp` when all queried integers are at most a manageable
  limit, usually a few million or tens of millions.
* Use `prime_factorization.hpp` for isolated 64-bit integers that are too large
  for a sieve.
* Use `primitive_root.hpp` to find a generator of the multiplicative group
  modulo an integer when one exists.
* Use `two_square_sum.hpp` to enumerate non-negative pairs `(a, b)` satisfying
  `n = a * a + b * b`.
* Use `number_theory.hpp` for extended GCD, modular inverses, simultaneous
  remainder constraints, and sums involving floor division.
* Use `integer_arithmetic.hpp` for exact integer roots and powers.
* Use `repunit.hpp` for a repeated-one numeral or geometric sum in an
  arbitrary base.
* Use `tetration.hpp` for modular tetration and arbitrary power towers.
* Use `multiplicative_function_prefix_sum.hpp` for Min_25 summation of a
  multiplicative function from its prime-power values.
* Use `totient_sum.hpp` for summatory Euler totient queries.
* Use `rational.hpp` for normalized exact fractions.
* Use `rational_approximation.hpp` for the closest fraction on each side under
  numerator and denominator bounds.
* Use `newton_method.hpp` for fixed-count Newton iteration over numeric values or
  formal power series.
* Use `squarefree_count.hpp` to count square-free integers through a 64-bit
  limit.
* Use `stern_brocot_tree.hpp` for positive rational tree paths, ancestors, and
  LCA operations.
* Use `fps/` for formal power series, convolution, multipoint evaluation,
  interpolation, and linear recurrences.
* Use `matrix/` for dense matrices, Pfaffians, hafnians, sparse determinants,
  and linear algebra.

`math/all.hpp` is convenient during a contest when compile time and including a
few unused headers do not matter.

## Included Headers

| Header | Contents |
| --- | --- |
| [`math/base_n.hpp`](https://m1une.github.io/m1une_library/math/base_n.hpp) | Checked conversion between integers and arbitrary-base digits. |
| [`math/bernoulli.hpp`](https://m1une.github.io/m1une_library/math/bernoulli.hpp) | Bernoulli numbers and polynomials, power sums, and polynomial discrete integration. |
| [`math/binomial_coefficient_mod.hpp`](https://m1une.github.io/m1une_library/math/binomial_coefficient_mod.hpp) | Binomial coefficients with 64-bit arguments modulo a fixed arbitrary modulus. |
| [`math/bitwise_convolution.hpp`](https://m1une.github.io/m1une_library/math/bitwise_convolution.hpp) | OR, AND, XOR convolutions and the Walsh-Hadamard transform. |
| [`math/bit_ceil.hpp`](https://m1une.github.io/m1une_library/math/bit_ceil.hpp) | Smallest power of two at least a given value. |
| [`math/integer_arithmetic.hpp`](https://m1une.github.io/m1une_library/math/integer_arithmetic.hpp) | Exact integer square/k-th roots and overflow-aware powers. |
| [`math/lucas.hpp`](https://m1une.github.io/m1une_library/math/lucas.hpp) | Lucas's theorem for huge binomial arguments modulo a small prime. |
| [`math/modint.hpp`](https://m1une.github.io/m1une_library/math/modint.hpp) | Static and tagged dynamic modular integer types. |
| [`math/modular_kth_root.hpp`](https://m1une.github.io/m1une_library/math/modular_kth_root.hpp) | Generalized Tonelli--Shanks kth roots modulo a prime. |
| [`math/modular_square_root.hpp`](https://m1une.github.io/m1une_library/math/modular_square_root.hpp) | Modular square roots for prime moduli using Tonelli-Shanks. |
| [`math/multivariate_convolution.hpp`](https://m1une.github.io/m1une_library/math/multivariate_convolution.hpp) | Truncated and cyclic multidimensional convolution. |
| [`math/multiplicative_function_prefix_sum.hpp`](https://m1une.github.io/m1une_library/math/multiplicative_function_prefix_sum.hpp) | Min_25 prefix sums of a multiplicative function. |
| [`math/newton_method.hpp`](https://m1une.github.io/m1une_library/math/newton_method.hpp) | Generic fixed-count Newton iteration with formal-power-series division support. |
| [`math/fps/all.hpp`](https://m1une.github.io/m1une_library/math/fps/all.hpp) | Convolution, formal power series, polynomial algorithms, and linear recurrences. |
| [`math/matrix/all.hpp`](https://m1une.github.io/m1une_library/math/matrix/all.hpp) | Dense and packed GF(2) matrices, Pfaffian, hafnian, sparse determinant, Gaussian elimination, inverse, and linear systems. |
| [`math/combinatorics.hpp`](https://m1une.github.io/m1une_library/math/combinatorics.hpp) | Factorials, binomial coefficients, permutations, and multiset counts. |
| [`math/combinatorial_sequences.hpp`](https://m1une.github.io/m1une_library/math/combinatorial_sequences.hpp) | Fast standard counting sequences and special numbers. |
| [`math/cyclotomic_polynomial.hpp`](https://m1une.github.io/m1une_library/math/cyclotomic_polynomial.hpp) | Integer coefficients of cyclotomic polynomials. |
| [`math/discrete_logarithm.hpp`](https://m1une.github.io/m1une_library/math/discrete_logarithm.hpp) | Extended baby-step--giant-step for discrete logarithms modulo any positive integer. |
| [`math/divisor_convolution.hpp`](https://m1une.github.io/m1une_library/math/divisor_convolution.hpp) | GCD and LCM convolutions over positive integer indices. |
| [`math/gaussian_integer.hpp`](https://m1une.github.io/m1une_library/math/gaussian_integer.hpp) | Exact Gaussian-integer arithmetic, Euclidean division, and extended GCD. |
| [`math/generalized_floor_sum.hpp`](https://m1une.github.io/m1une_library/math/generalized_floor_sum.hpp) | Polynomial moments of a linear floor sequence using monoid floor sum. |
| [`math/number_theory.hpp`](https://m1une.github.io/m1une_library/math/number_theory.hpp) | Extended GCD, modular power and inverse, CRT, and floor sum. |
| [`math/partition_function.hpp`](https://m1une.github.io/m1une_library/math/partition_function.hpp) | Integer partition numbers via Euler's pentagonal theorem and FPS inversion. |
| [`math/prefix_sum_of_binom.hpp`](https://m1une.github.io/m1une_library/math/prefix_sum_of_binom.hpp) | Online and offline prefix sums of binomial coefficients. |
| [`math/prime_sieve.hpp`](https://m1une.github.io/m1une_library/math/prime_sieve.hpp) | Linear sieve with smallest prime factors. |
| [`math/prime_factorization.hpp`](https://m1une.github.io/m1une_library/math/prime_factorization.hpp) | Deterministic 64-bit primality test and Pollard-Rho factorization. |
| [`math/primitive_root.hpp`](https://m1une.github.io/m1une_library/math/primitive_root.hpp) | Smallest primitive root modulo an integer, when one exists. |
| [`math/repunit.hpp`](https://m1une.github.io/m1une_library/math/repunit.hpp) | Repunits, repdigits, digit-block concatenation, and divisibility lengths. |
| [`math/set_power_series.hpp`](https://m1une.github.io/m1une_library/math/set_power_series.hpp) | Set-series division, inverse, exponential, logarithm, powers, and square roots. |
| [`math/two_square_sum.hpp`](https://m1une.github.io/m1une_library/math/two_square_sum.hpp) | Enumerates representations as a sum of two non-negative squares. |
| [`math/xor_basis.hpp`](https://m1une.github.io/m1une_library/math/xor_basis.hpp) | XOR linear basis with membership, optimization, merging, and ordered enumeration. |
| [`math/tetration.hpp`](https://m1une.github.io/m1une_library/math/tetration.hpp) | Modular tetration, arbitrary power towers, and bounded tower comparison. |
| [`math/totient_sum.hpp`](https://m1une.github.io/m1une_library/math/totient_sum.hpp) | Summatory Euler totient function. |
| [`math/rational.hpp`](https://m1une.github.io/m1une_library/math/rational.hpp) | Exact normalized rational arithmetic over signed integers. |
| [`math/rational_approximation.hpp`](https://m1une.github.io/m1une_library/math/rational_approximation.hpp) | Closest bounded fractions below and above a target rational. |
| [`math/squarefree_count.hpp`](https://m1une.github.io/m1une_library/math/squarefree_count.hpp) | Counts square-free integers in $O(n^{2/5})$. |
| [`math/stern_brocot_tree.hpp`](https://m1une.github.io/m1une_library/math/stern_brocot_tree.hpp) | Compressed Stern-Brocot paths and tree navigation. |
| [`math/subset_convolution.hpp`](https://m1une.github.io/m1une_library/math/subset_convolution.hpp) | Ranked-zeta subset convolution over disjoint masks. |
| [`math/zeta_mobius_transform.hpp`](https://m1une.github.io/m1une_library/math/zeta_mobius_transform.hpp) | Subset, superset, divisor, and multiple zeta/Mobius transforms. |
