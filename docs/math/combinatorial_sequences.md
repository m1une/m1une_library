---
title: Combinatorial Sequences
documentation_of: ../../math/combinatorial_sequences.hpp
---

## Overview

Use `m1une::math` to generate a whole prefix of a counting sequence
or one row or column of Stirling numbers. You can also count subsets by their sum.
A sequence or row with argument $n$ returns $n+1$
entries indexed from $0$ through $n$.

## Choosing a Counting Sequence

| What you want to count or compute | Read this entry | Total time |
| --- | --- | --- |
| Balanced parentheses with $n$ pairs | `catalan_numbers<Mint>(n)[n]` | $O(n)$ |
| Subsets of $N$ items with sum $t$ up to a limit $T$ | `subset_sum_counts<Mint>(weights, T)[t]` | $O(N+T\log T)$ |
| Signed coefficient of $x^k$ in $x(x-1)\cdots(x-n+1)$ | `stirling_numbers_first_kind<Mint>(n)[k]` | $O(n\log n)$ |
| Split $n$ distinct objects into exactly $k$ nonempty unlabeled groups | `stirling_numbers_second_kind<Mint>(n)[k]` | $O(n\log n)$ |
| Signed first-kind or second-kind Stirling numbers for a fixed $k$ and all $i\le n$ | [Fixed columns](https://m1une.github.io/m1une_library/math/combinatorial_sequences.hpp#fixed-columns) | $O(n\log(n+1))$ |
| Split $n$ distinct objects into any number of unlabeled groups | `bell_numbers<Mint>(n)[n]` | $O(n\log n)$ |
| Write $n$ as an unordered sum of positive integers | `partition_function<Mint>(n)[n]` | $O(n\log n)$ |
| Permutations of $n$ elements without fixed points | `derangement_numbers<Mint>(n)[n]` | $O(n)$ |
| Bernoulli numbers with $B_1=-1/2$ | `bernoulli_numbers<Mint>(n)[n]` | $O(n\log n)$ |
{: .choice-list}

**Which partition?** With five distinct objects there are $S(5,2)=15$
splits into exactly two groups and $52$ splits in total. If only the group
sizes matter, there are $7$ integer partitions of $5$. The standard Stirling
functions fix $n$ and vary $k$. The `_fixed_k` variants fix $k$ and vary $n$.

For many queries, save the vector once and read each entry in $O(1)$.
The bounds assume fast convolution and a fixed prime modulus. Check the
[modulus requirements](https://m1une.github.io/m1une_library/math/combinatorial_sequences.hpp#requirements)
before choosing the maximum index.

### Generating functions

An ordinary generating function stores $a_n$ at degree $n$. An exponential
generating function stores $a_n/n!$. The functions above return $a_n$
in both cases. For the Stirling identity, $k$ is fixed in the formula.

| Sequence | Generating function | Kind |
| --- | --- | --- |
| Catalan $C_n$ | $C(x)=1+xC(x)^2$ | Ordinary |
| Stirling $S(n,k)$ | $\frac{(e^x-1)^k}{k!}$ | Exponential |
| Bell $\operatorname{Bell}_n$ | $\exp(e^x-1)$ | Exponential |
| Partitions $p(n)$ | $\prod_{j\ge 1}(1-x^j)^{-1}$ | Ordinary |
| Derangements $D_n$ | $\frac{e^{-x}}{1-x}$ | Exponential |
| Bernoulli $B_n$ | $\frac{x}{e^x-1}$ | Exponential |
{: .choice-list}

## Catalan Numbers

The Catalan number $C_n$ is

$$
C_n = \frac{1}{n+1}\binom{2n}{n}.
$$

```text
n:   0  1  2  3   4   5
C_n: 1  1  2  5  14  42
```

The following families all have $C_n$ members.

* balanced parenthesis strings containing $n$ pairs,
* full ordered binary tree shapes with $n$ internal vertices,
* ways to triangulate a convex polygon with $n+2$ vertices,
* paths from $(0,0)$ to $(n,n)$ using unit steps right or up that stay on or below the diagonal.

There are two balanced strings with two pairs.

```text
()()
(())
```

`catalan_numbers<Mint>(n)` computes the sequence in $O(n)$
time using

$$
C_{n+1}
= C_n \frac{2(2n+1)}{n+2}.
$$

If a `Combinatorics<Mint>` object already contains factorials through $2n$,
its `catalan(n)` method returns one Catalan number in $O(1)$ time.

## Bernoulli Numbers

Bernoulli numbers are rational numbers defined by the exponential generating
function

$$
\frac{x}{e^x-1}
= \sum_{n=0}^{\infty} B_n \frac{x^n}{n!}.
$$

This header uses the convention

$$
B_1 = -\frac{1}{2}.
$$

```text
B_0 = 1
B_1 = -1/2
B_2 = 1/6
B_3 = 0
B_4 = -1/30
B_5 = 0
B_6 = 1/42
```

Bernoulli numbers do not directly count a simple family of objects. Their most
common contest use is evaluating sums of powers. For example,

$$
1^p + 2^p + \cdots + n^p
= \frac{1}{p+1}
  \sum_{j=0}^{p}
  (-1)^j \binom{p+1}{j} B_j n^{p+1-j}.
$$

They also appear in finite differences, polynomial interpolation, and advanced
number theory.

The returned values are modular representations of the rational numbers.
For example, $2B_1=-1$ modulo the chosen prime.

`bernoulli_numbers<Mint>(n)` computes all terms in
$O(n\log n)$ time by inverting the series

$$
\frac{e^x-1}{x}
= \sum_{n=0}^{\infty}\frac{x^n}{(n+1)!}.
$$

The function is defined in [`math/bernoulli.hpp`](https://m1une.github.io/m1une_library/math/bernoulli.hpp), which also
provides Bernoulli polynomials, power sums, and polynomial discrete
integration. It remains available through this header for compatibility.

## Counting Subsets by Sum

Given $N$ nonnegative integer weights $w_i$, return the number of subsets
with each sum $t$ from $0$ through `limit` $T$. Each index can be taken once,
including when several weights are equal. For `{1, 1, 3}` and $T=5$ the
answer is `{1, 2, 1, 1, 2, 1}`. Either copy of $1$ can be paired with $3$.

$$
a_t=[x^t]\prod_i (1+x^{w_i}).
$$

Each zero weight doubles every entry. Weights above $T$ can be ignored.
For each positive weight $v$ with multiplicity $c_v$, add
$c_v(-1)^{j+1}/j$ to the coefficient of $x^{vj}$ for $1\le j\le T/v$
in the logarithm of the product. One FPS exponential then gives the
coefficients for the positive weights. For reachability or the largest
attainable sum, see the [subset sum guide](https://m1une.github.io/m1une_library/algo/sequence/subset_sum.hpp#choosing-a-subset-sum-algorithm).
A count that vanishes modulo $p$ does not imply that the sum is unreachable.

## Signed Stirling Numbers of the First Kind

`stirling_numbers_first_kind<Mint>(n)` returns the coefficients of

$$
P_n(x)=\prod_{i=0}^{n-1}(x-i)=\sum_{k=0}^n s(n,k)x^k.
$$

For $n=3$, $P_3(x)=x^3-3x^2+2x$ gives `{0, 2, -3, 1}` modulo $p$.
Multiply entry $k$ by $(-1)^{n-k}$ to count permutations with exactly
$k$ cycles. The algorithm uses a Taylor shift and a convolution for
$P_{2m}(x)=P_m(x)P_m(x-m)$, then multiplies by $x-2m$ for an odd row.
Row zero is `{1}`.

## Stirling Numbers of the Second Kind

The Stirling number of the second kind $S(n,k)$ counts ways to divide a set of
$n$ distinct elements into exactly $k$ nonempty, unlabeled groups.

For three distinct elements, $S(3,2)=3$ because any one element can be
the singleton. Both $S(3,1)$ and $S(3,3)$ equal one.

For $n=5$ the function returns this row.

```text
k:       0  1   2   3   4  5
S(5,k):  0  1  15  25  10  1
```

`stirling_numbers_second_kind<Mint>(n)` returns this entire row. It uses the
convolution identity

$$
S(n,k)
= \sum_{i=0}^{k}
  \frac{(-1)^{k-i} i^n}{i!(k-i)!}
$$

and runs in $O(n \log n)$ time.

## Fixed columns

Use `stirling_numbers_first_kind_fixed_k<Mint>(maximum, k)` to get
$s(i,k)$ or `stirling_numbers_second_kind_fixed_k<Mint>(maximum, k)` to
get $S(i,k)$ for every $0\le i\le N$ with $N=$ `maximum`. Both arrays
are indexed directly by $i$, including zeros for $i<k$. Require $k\ge 0$.
If $k>N$, all entries are zero. At $k=0$, only entry zero is one.
The first kind uses the same signs as the falling-factorial row.

The exponential generating functions are $(\log(1+x))^k/k!$ and
$(\exp(x)-1)^k/k!$. Factoring out $x^k$ before taking the power leaves
$L=\max(0,N-k+1)$ coefficients to compute. With fast convolution, the
running time is $O(N+1+L\log(L+1))$ and working space beyond the returned
array is $O(L+1)$.

## Bell Numbers

The Bell number counts ways to divide a set of $n$ distinct elements into any
number of nonempty, unlabeled groups.

```text
n:       0  1  2  3   4   5
Bell_n:  1  1  2  5  15  52
```

Bell numbers and Stirling numbers are related by

$$
\operatorname{Bell}_n = \sum_{k=0}^{n} S(n,k).
$$

Their exponential generating function is

$$
\exp(e^x-1)
= \sum_{n=0}^{\infty}
  \operatorname{Bell}_n \frac{x^n}{n!}.
$$

`bell_numbers<Mint>(n)` evaluates this series in
$O(n\log n)$ time.

Bernoulli numbers and Bell numbers are both traditionally written as $B_n$,
but they are unrelated sequences. The API uses distinct function names to
avoid that ambiguity.

## Integer Partition Numbers

The partition number $p(n)$ counts ways to write $n$ as a sum of positive
integers when order does not matter.

The seven partitions of $5$ give $p(5)=7$.

```text
5
4 + 1
3 + 2
3 + 1 + 1
2 + 2 + 1
2 + 1 + 1 + 1
1 + 1 + 1 + 1 + 1
```

The generating function is

$$
\prod_{k=1}^{\infty}\frac{1}{1-x^k}
= \sum_{n=0}^{\infty}p(n)x^n.
$$

Euler's pentagonal number theorem gives a sparse denominator, which the
implementation inverts with formal power series. Therefore
`partition_function<Mint>(n)` and its compatibility alias
`partition_numbers<Mint>(n)` run in
$O(n\log n)$ time.

## Derangements

A derangement is a permutation in which no element remains in its original
position.

Three elements have two derangements.

```text
2 3 1
3 1 2
```

```text
n:    0  1  2  3  4   5
D_n:  1  0  1  2  9  44
```

Starting with $D_0=1$ and $D_1=0$, for $n\ge 2$ use

$$
D_n = (n-1)(D_{n-1}+D_{n-2}).
$$

`derangement_numbers<Mint>(n)` uses this recurrence and runs in
$O(n)$ time.

## Interface

Each declaration below starts with `template <class Mint>`. Each call
uses $O(n)$ memory. For subset counts, $n=T$ is the nonnegative sum limit and $N$ is the number of items.
For other functions, $n$ is the nonnegative argument `maximum` or the row index.

| Function | Entry $i$ for $0\le i\le n$ | Time |
| --- | --- | --- |
| `std::vector<Mint> catalan_numbers(int maximum)` | $C_i$ | $O(n)$ |
| `std::vector<Mint> bernoulli_numbers(int maximum)` | $B_i$ | $O(n\log n)$ |
| `std::vector<Mint> bell_numbers(int maximum)` | $\operatorname{Bell}_i$ | $O(n\log n)$ |
| `std::vector<Mint> subset_sum_counts(const std::vector<int>& weights, int limit)` | $a_i$ | $O(N+T\log T)$ |
| `std::vector<Mint> stirling_numbers_first_kind(int n)` | $s(n,i)$ | $O(n\log n)$ |
| `std::vector<Mint> stirling_numbers_second_kind(int n)` | $S(n,i)$ | $O(n\log n)$ |
| `std::vector<Mint> stirling_numbers_first_kind_fixed_k(int maximum, int k)` | $s(i,k)$ | $O(n+1+L\log(L+1))$ |
| `std::vector<Mint> stirling_numbers_second_kind_fixed_k(int maximum, int k)` | $S(i,k)$ | $O(n+1+L\log(L+1))$ |
| `std::vector<Mint> partition_function(int maximum)` | $p(i)$ | $O(n\log n)$ |
| `std::vector<Mint> partition_numbers(int maximum)` | $p(i)$, alias of `partition_function` | $O(n\log n)$ |
| `std::vector<Mint> derangement_numbers(int maximum)` | $D_i$ | $O(n)$ |

## Requirements

Use a static modular integer such as `modint998244353`. Values are
returned modulo `Mint::mod()`. For a prime modulus $p$ the index bounds are

* $n+1<p$ for Catalan and Bernoulli numbers,
* $n<p$ for Bell and Stirling numbers and subset counts.

Bernoulli, Bell, Stirling and partition numbers and subset counts require supported
[convolution lengths](https://m1une.github.io/m1une_library/math/fps/convolution.hpp#complexity).
The derangement recurrence uses only addition and multiplication.

## Example

<!-- verify-run -->
```cpp
#include "math/combinatorial_sequences.hpp"
#include "math/modint.hpp"
#include <cassert>
#include <numeric>

using Mint = m1une::math::modint998244353;

int main() {
    using namespace m1une::math;
    auto counts = subset_sum_counts<Mint>({1, 1, 3}, 5);
    assert(counts[0] == 1 && counts[4] == 2);
    auto signed_row = stirling_numbers_first_kind<Mint>(3);
    assert(signed_row[2] == Mint(-3));

    auto first = stirling_numbers_first_kind_fixed_k<Mint>(5, 2);
    auto second = stirling_numbers_second_kind_fixed_k<Mint>(5, 2);
    assert(first[3] == signed_row[2] && second[3] == 3 && second[5] == 15);

    auto row = stirling_numbers_second_kind<Mint>(5);
    auto bell = bell_numbers<Mint>(5);
    auto partitions = partition_function<Mint>(5);
    assert(row[2] == 15);
    assert(bell[5] == 52);
    assert(std::accumulate(row.begin(), row.end(), Mint(0)) == bell[5]);
    assert(partitions[5] == 7);

    assert(catalan_numbers<Mint>(5)[5] == 42);
    assert(derangement_numbers<Mint>(5)[5] == 44);
    assert(bernoulli_numbers<Mint>(1)[1] * 2 == Mint(-1));
}
```
