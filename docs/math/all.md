---
title: Math All
documentation_of: ../../math/all.hpp
---

## Overview

Use the links below to include just the header you need. `math/all.hpp`
includes all of them. The default namespace is `m1une::math`, with
`m1une::fps` for series and `m1une::matrix` for matrices.

<a id="choosing-a-header"></a>

## Choosing a Math Header

| Task | Jump to |
| --- | --- |
| Binomials and counting sequences | [Binomial coefficients](https://m1une.github.io/m1une_library/math/all.hpp#combinatorics) or [counting sequences](https://m1une.github.io/m1une_library/math/combinatorial_sequences.hpp#choosing-a-counting-sequence) |
| Weighted sums $\sum_{i<n} r^iP(i)$ and rational limits | [Exponential polynomial sums](https://m1une.github.io/m1une_library/math/exponential_polynomial_sum.hpp) |
| Roots and powers | [Integers and digits](https://m1une.github.io/m1une_library/math/all.hpp#integers-and-digits) or [modular arithmetic](https://m1une.github.io/m1une_library/math/all.hpp#modular-arithmetic) |
| Number theory | [Prime tests and factorization](https://m1une.github.io/m1une_library/math/all.hpp#choosing-a-prime-tool) or [arithmetic sums](https://m1une.github.io/m1une_library/math/all.hpp#primes-and-arithmetic-sums) |
| Ranks, inversions, conditional sums and prefix records of $(ai+b)\bmod m$ | [Mod of Linear](https://m1une.github.io/m1une_library/math/mod_of_linear.hpp) |
| Congruences and floor sums | [Number theory functions](https://m1une.github.io/m1une_library/math/number_theory.hpp#choosing-a-number-theory-function) |
| Convolution | [Polynomials](https://m1une.github.io/m1une_library/math/fps/all.hpp#choosing-a-convolution) or [masks, divisors and grids](https://m1une.github.io/m1une_library/math/all.hpp#convolutions-and-subsets) |
| Generating functions | [FPS formulas](https://m1une.github.io/m1une_library/math/fps/all.hpp#choosing-an-fps-operation) or [Lagrange inversion](https://m1une.github.io/m1une_library/math/fps/all.hpp#lagrange-inversion) |
| Distant terms and rational series | [Linear recurrences](https://m1une.github.io/m1une_library/math/fps/linear_recurrence.hpp#choosing-a-recurrence-algorithm) |
| Exact and bounded ratios | [Fractions](https://m1une.github.io/m1une_library/math/all.hpp#fractions) |
| Linear algebra | [Matrix algorithms](https://m1une.github.io/m1une_library/math/matrix/all.hpp#choosing-a-matrix-algorithm) or [XOR basis](https://m1une.github.io/m1une_library/math/xor_basis.hpp) |
| Polynomial tools and Newton iteration | [Polynomials and linear algebra](https://m1une.github.io/m1une_library/math/all.hpp#polynomials-and-linear-algebra) |

## Included Headers

### Combinatorics

| Header | Use for |
| --- | --- |
| [`math/combinatorics.hpp`](https://m1une.github.io/m1une_library/math/combinatorics.hpp) | Factorials, permutations and $\binom{n}{k}$ with $n<p$ for a prime $p$. Precompute through the largest $n$. |
| [`math/factorial_large.hpp`](https://m1une.github.io/m1une_library/math/factorial_large.hpp) | Single or repeated large factorials and Lucas binomials with a large static prime modulus. |
| [`math/lucas.hpp`](https://m1une.github.io/m1une_library/math/lucas.hpp) | $\binom{n}{k}$ for large $n$ and a small prime $p$. The tables need $O(p)$ space. |
| [`math/binomial_coefficient_mod.hpp`](https://m1une.github.io/m1une_library/math/binomial_coefficient_mod.hpp) | $\binom{n}{k}$ for a fixed composite modulus. Tables must fit for each prime power. |
| [`math/prefix_sum_of_binom.hpp`](https://m1une.github.io/m1une_library/math/prefix_sum_of_binom.hpp) | Online or offline queries for $\sum_{k=0}^{m-1}\binom{n}{k}$. |
| [`math/combinatorial_sequences.hpp`](https://m1une.github.io/m1une_library/math/combinatorial_sequences.hpp) | Subset counts, Stirling rows and columns, Catalan, Bell, partition and derangement numbers. |
| [`math/partition_function.hpp`](https://m1une.github.io/m1une_library/math/partition_function.hpp) | Integer partition numbers alone. |
| [`math/exponential_polynomial_sum.hpp`](https://m1une.github.io/m1une_library/math/exponential_polynomial_sum.hpp) | Geometrically weighted sums of powers and polynomials, including rational limits. |
| [`math/bernoulli.hpp`](https://m1une.github.io/m1une_library/math/bernoulli.hpp) | Bernoulli numbers and polynomials, sums of powers and discrete integration. |
{: .header-list}

### Integers and digits

| Header | Use for |
| --- | --- |
| [`math/integer_division.hpp`](https://m1une.github.io/m1une_library/math/integer_division.hpp) | Floor and ceiling division, including negative divisors. |
| [`math/integer_arithmetic.hpp`](https://m1une.github.io/m1une_library/math/integer_arithmetic.hpp) | Exact $\lfloor\sqrt{x}\rfloor$, $\lfloor\sqrt[k]{x}\rfloor$ and powers with overflow checks. |
| [`math/bit_ceil.hpp`](https://m1une.github.io/m1une_library/math/bit_ceil.hpp) | Smallest power of two at least $n$. |
| [`math/base_n.hpp`](https://m1une.github.io/m1une_library/math/base_n.hpp) | Convert integers to and from base-$b$ digits. |
| [`math/repunit.hpp`](https://m1une.github.io/m1une_library/math/repunit.hpp) | Repunits, repeated digits, concatenated blocks and divisibility lengths. |
| [`math/two_square_sum.hpp`](https://m1une.github.io/m1une_library/math/two_square_sum.hpp) | Enumerate nonnegative pairs with $a^2+b^2=n$. |
| [`math/gaussian_integer.hpp`](https://m1une.github.io/m1une_library/math/gaussian_integer.hpp) | Exact arithmetic, Euclidean division and extended GCD in $\mathbb{Z}[i]$. |
{: .header-list}

### Modular arithmetic

| Header | Use for |
| --- | --- |
| [`math/modint.hpp`](https://m1une.github.io/m1une_library/math/modint.hpp) | Fixed or runtime modulus for arithmetic on residues. |
| [`math/mod_of_linear.hpp`](https://m1une.github.io/m1une_library/math/mod_of_linear.hpp) | Modular progressions with slices, frequency and rank queries, inversion counts and compressed prefix extrema. |
| [`math/number_theory.hpp`](https://m1une.github.io/m1une_library/math/number_theory.hpp) | Extended GCD, modular powers and inverses, CRT and floor sums. |
| [`math/modular_square_root.hpp`](https://m1une.github.io/m1une_library/math/modular_square_root.hpp) | Solve $x^2\equiv a\pmod p$ for prime $p$. |
| [`math/modular_kth_root.hpp`](https://m1une.github.io/m1une_library/math/modular_kth_root.hpp) | Solve $x^k\equiv a\pmod p$ for prime $p$. |
| [`math/discrete_logarithm.hpp`](https://m1une.github.io/m1une_library/math/discrete_logarithm.hpp) | Smallest nonnegative exponent in a modular power equation. |
| [`math/primitive_root.hpp`](https://m1une.github.io/m1une_library/math/primitive_root.hpp) | Smallest primitive root modulo an integer, if one exists. |
| [`math/tetration.hpp`](https://m1une.github.io/m1une_library/math/tetration.hpp) | Modular tetration, power towers and bounded tower comparisons. |
{: .header-list}

### Primes and arithmetic sums

| Header | Use for |
| --- | --- |
| [`math/prime_sieve.hpp`](https://m1une.github.io/m1une_library/math/prime_sieve.hpp) | Many bounded queries for primes, factors, divisors, $\varphi$ or $\mu$. |
| [`math/prime_factorization.hpp`](https://m1une.github.io/m1une_library/math/prime_factorization.hpp) | Primality and factorization for individual 64-bit integers. |
| [`math/totient_sum.hpp`](https://m1une.github.io/m1une_library/math/totient_sum.hpp) | $\sum_{i=1}^n \varphi(i)$. |
| [`math/squarefree_count.hpp`](https://m1une.github.io/m1une_library/math/squarefree_count.hpp) | Number of square-free integers through $n$ in $O(n^{2/5})$ time. |
| [`math/multiplicative_function_prefix_sum.hpp`](https://m1une.github.io/m1une_library/math/multiplicative_function_prefix_sum.hpp) | $\sum_{i=1}^n f(i)$ for a multiplicative function using Min_25 summation. |
| [`math/generalized_floor_sum.hpp`](https://m1une.github.io/m1une_library/math/generalized_floor_sum.hpp) | Polynomial moments of $\lfloor (ai+b)/m \rfloor$. |
{: .header-list}

### Convolutions and subsets

| Header | Use for |
| --- | --- |
| [`math/bitwise_convolution.hpp`](https://m1une.github.io/m1une_library/math/bitwise_convolution.hpp) | Combine indices by bitwise OR, AND or XOR. |
| [`math/divisor_convolution.hpp`](https://m1une.github.io/m1une_library/math/divisor_convolution.hpp) | Combine positive indices by GCD or LCM. |
| [`math/subset_convolution.hpp`](https://m1une.github.io/m1une_library/math/subset_convolution.hpp) | Combine disjoint subsets by union. |
| [`math/set_power_series.hpp`](https://m1une.github.io/m1une_library/math/set_power_series.hpp) | Inverse, division, exp, log, powers, normalized square roots, polynomial composition and power projection under subset convolution. |
| [`math/multivariate_convolution.hpp`](https://m1une.github.io/m1une_library/math/multivariate_convolution.hpp) | Truncated or cyclic convolution on multidimensional grids. |
| [`math/zeta_mobius_transform.hpp`](https://m1une.github.io/m1une_library/math/zeta_mobius_transform.hpp) | Zeta and Möbius transforms over subsets, supersets, divisors or multiples. |
{: .header-list}

### Fractions

| Header | Use for |
| --- | --- |
| [`math/rational.hpp`](https://m1une.github.io/m1une_library/math/rational.hpp) | Exact arithmetic on reduced fractions. |
| [`math/rational_approximation.hpp`](https://m1une.github.io/m1une_library/math/rational_approximation.hpp) | Closest lower and upper fractions with bounds on numerator and denominator. |
| [`math/stern_brocot_tree.hpp`](https://m1une.github.io/m1une_library/math/stern_brocot_tree.hpp) | Compressed paths, ancestors and lowest common ancestors of positive fractions. |
{: .header-list}

### Polynomials and linear algebra

| Header | Use for |
| --- | --- |
| [`math/fps/all.hpp`](https://m1une.github.io/m1une_library/math/fps/all.hpp) | Ordinary convolution, formal power series, polynomial operations and linear recurrences. |
| [`math/cyclotomic_polynomial.hpp`](https://m1une.github.io/m1une_library/math/cyclotomic_polynomial.hpp) | Integer coefficients of $\Phi_n(x)$. |
| [`math/newton_method.hpp`](https://m1une.github.io/m1une_library/math/newton_method.hpp) | Fixed-count Newton iteration on numbers or formal power series. |
| [`math/matrix/all.hpp`](https://m1une.github.io/m1une_library/math/matrix/all.hpp) | Linear systems, determinants, inverses, binary matrices, Pfaffians and hafnians. |
| [`math/xor_basis.hpp`](https://m1une.github.io/m1une_library/math/xor_basis.hpp) | XOR span, intersection, membership, maximum XOR and ordered enumeration. |
{: .header-list}

## Choosing a Prime Tool

Let $B$ be the largest value you will query. For factorization use a
positive integer $x$. Primality tests also accept zero.

| Workload | Use | Cost |
| --- | --- | --- |
| Enumerate primes through $B$ or answer many bounded queries | [`PrimeSieve(B)`](https://m1une.github.io/m1une_library/math/prime_sieve.hpp) | $O(B)$ setup and space, $O(1)$ per primality test and $O(\log x)$ to factor $x\ge 2$ |
| Test an isolated unsigned 64-bit value | [`is_prime(x)`](https://m1une.github.io/m1une_library/math/prime_factorization.hpp) | Deterministic on this range, $O(\log x)$ modular multiplications |
| Factor isolated positive 64-bit values | [`prime_factorize(x)`](https://m1une.github.io/m1une_library/math/prime_factorization.hpp) | No table up to $B$. Running time varies with the input. |

Check memory before building the sieve. Its smallest-factor array stores
$B+1$ integers in addition to the prime list. With four-byte integers and
$B=10^7$, that array alone needs about 38 MiB. If only a few queries exceed
your sieve limit, use the 64-bit functions for those outliers.

`sieve.factorize(x)` and `prime_factorize(x)` return prime-exponent pairs.
For the repeated list of factors, use `prime_factors(x)`.
