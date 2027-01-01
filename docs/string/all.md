---
title: String Algorithms Bundle
documentation_of: ../../string/all.hpp
---

## Overview

`string/all.hpp` includes the reusable string algorithms in this repository.
Use individual headers when compile time matters, or this bundle during a
contest when convenience matters more.

String literals work directly in calls such as `kmp_search("aba", "a")`,
`trie.insert("abc")` and `automaton.match("abc", callback)`. These operations
skip one trailing null in a `char` array and keep embedded nulls. Pass a
`std::string_view` with an explicit length to include a final null as data.

## Choosing a String Algorithm

Let $N$ be the text length and $M$ the length of one pattern. Bounds for
array-based automata assume a fixed contiguous alphabet. The defaults for
`AhoCorasick`, `SuffixAutomaton` and both eertrees accept lowercase English
letters.

**Memory per state.** With 32-bit `int`, the transition array alone takes
104 bytes per state for 26 letters and 1 KiB for 256 byte values. At
200,000 states this is about 20 MiB or 195 MiB, before other fields and
unused capacity. Choose the smallest contiguous alphabet that covers the input.

### Pattern matching

| Goal | Use | Time |
| --- | --- | --- |
| Find every occurrence of one pattern, including overlaps | [`kmp_search`](https://m1une.github.io/m1une_library/string/kmp.hpp) | $O(N+M)$ |
| Compare the text's prefix with every suffix | [`z_algorithm`](https://m1une.github.io/m1une_library/string/z_algorithm.hpp) | $O(N)$ |
| Report matches of many known patterns while scanning a text | [`AhoCorasick`](https://m1une.github.io/m1une_library/string/aho_corasick.hpp) | $O(N+Z)$ per scan after construction |
| Switch individual patterns on and off during scanning | [`AhoCorasickWeights`](https://m1une.github.io/m1une_library/string/aho_corasick_weights.hpp) | $O(\log K)$ per change or suffix sum |
| Match a wildcard byte in either the text or the pattern | [`wildcard_pattern_matching`](https://m1une.github.io/m1une_library/string/wildcard_pattern_matching.hpp) | $O((N+M)\log(N+M))$ |

For Aho-Corasick, insert all patterns before `build()`. With $K$ trie nodes
and alphabet size $\sigma$, `build()` takes $O(K\sigma+P)$ time and space
for $P$ patterns. Reporting $Z$ matches assumes constant work per match. If you
only need counts for $P$ patterns, `count_occurrences` takes $O(N+K+P)$
even when matches overlap heavily.

### Substring queries

| Goal | Use | Cost |
| --- | --- | --- |
| Select a distinct substring by rank or rank a nonempty interval | [`DistinctSubstringIndex`](https://m1une.github.io/m1une_library/string/distinct_substring_index.hpp) | $O(\log N)$ per query |
| Sort suffixes or obtain adjacent longest common prefix (LCP) lengths | [`suffix_array` and `lcp_array`](https://m1une.github.io/m1une_library/string/suffix_array.hpp) | $O(N)$ build for byte strings, $O(N\log N)$ for generic sequences, $O(N)$ space |
| Compare arbitrary substrings or find their LCP exactly in one fixed text | [`LongestCommonExtension`](https://m1une.github.io/m1une_library/string/longest_common_extension.hpp) | $O(N)$ build for byte strings, $O(N\log N)$ for generic sequences, $O(N)$ space, $O(1)$ per query |
| Obtain substring hashes or concatenate hashes | [`RollingHash`](https://m1une.github.io/m1une_library/string/rolling_hash.hpp) | $O(N)$ build and space, $O(1)$ per hash, $O(\log N)$ for LCP |
| Count occurrences of a pattern or find its suffix ranks | [`LongestCommonExtension::equal_range`](https://m1une.github.io/m1une_library/string/longest_common_extension.hpp#pattern-search) | $O(M+\log N)$ per query |
| Count matches or find the first or $k$-th match in a text interval | [`SubstringSearch`](https://m1une.github.io/m1une_library/string/substring_search.hpp) | $O(N\log N)$ build, $O(M+\log N)$ per query |
| Append to the text and test whether it contains a pattern | [`SuffixAutomaton`](https://m1une.github.io/m1une_library/string/suffix_automaton.hpp) | Amortized $O(1)$ per append, $O(M)$ per lookup |

Equal hashes can collide. Choose `LongestCommonExtension` when equality or
lexicographic order must be exact and the extra memory fits.

### Common subsequences and substrings

Here $N$ and $M$ are the input lengths, $w=64$ is the word size in bits,
and $\sigma=256$ is the byte alphabet size. Bit-parallel LCS and edit
distance each initialize a table of $\sigma$ integers even for a single
distinct byte. Short inputs that use ordinary LCS row DP skip this table.

| Goal | Use | Time |
| --- | --- | --- |
| LCS length with a single row or bit-parallel DP | [`longest_common_subsequence_length`](https://m1une.github.io/m1une_library/string/longest_common_subsequence.hpp) | $O(\sigma+NM/w)$ for byte strings of at least 64 bytes each, $O(NM)$ otherwise |
| LCS lengths for all prefix pairs | [`longest_common_subsequence_dp`](https://m1une.github.io/m1une_library/string/longest_common_subsequence.hpp#prefix-queries) | $O(NM)$ build, $O(1)$ per lookup |
| Restore an LCS with two working rows | [`longest_common_subsequence_linear_space`](https://m1une.github.io/m1une_library/string/longest_common_subsequence.hpp#low-memory-and-sparse-matches) | $O(NM)$ |
| LCS when only $R$ pairs of symbols match | [`sparse_longest_common_subsequence`](https://m1une.github.io/m1une_library/string/longest_common_subsequence.hpp#low-memory-and-sparse-matches) | $O((N+M+R)\log M)$ |
| Matched indices of one LCS | [`longest_common_subsequence`](https://m1une.github.io/m1une_library/string/longest_common_subsequence.hpp) | $O(NM)$ |
| Edit distance for byte strings of lengths $N\ge M$ | [`levenshtein_distance`](https://m1une.github.io/m1une_library/string/levenshtein_distance.hpp) | $O(\sigma+NM/w)$ word operations |
| Restore a sequence of single-symbol edits | [`levenshtein_edit_script`](https://m1une.github.io/m1une_library/string/levenshtein_distance.hpp#restoring-the-edits) | $O(NM)$ |
| Longest contiguous match | [`longest_common_substring`](https://m1une.github.io/m1une_library/string/longest_common_substring.hpp) | $O(N+M+\sigma)$ for byte strings |

### Palindromes

| Goal | Use | Cost |
| --- | --- | --- |
| Find all palindrome radii or test whether a fixed text's interval is a palindrome | [`manacher`](https://m1une.github.io/m1une_library/string/manacher.hpp) | $O(N)$ build, $O(1)$ per interval |
| Find a longest palindrome contained in an interval | [`RangeLongestPalindrome`](https://m1une.github.io/m1une_library/string/range_longest_palindrome.hpp) | $O(N)$ build, $O(1)$ per query |
| Split into the fewest palindromes | [`minimum_palindrome_partition`](https://m1une.github.io/m1une_library/string/palindrome_partition.hpp) | $O(N\log N)$ |
| Count distinct palindromes as the text grows at the back | [`Eertree`](https://m1une.github.io/m1une_library/string/eertree.hpp) | Amortized $O(1)$ per append |
| Maintain distinct palindromes while pushing or popping at either end | [`DequeEertree`](https://m1une.github.io/m1une_library/string/deque_eertree.hpp) | Amortized $O(1)$ per operation |

Both eertrees report the number of distinct nonempty palindromes with
`size()`. For example, `aaa` has six palindromic occurrences but only
three distinct palindromes.

## Included Headers

| Header | Contents |
| --- | --- |
| [`string/aho_corasick.hpp`](https://m1une.github.io/m1une_library/string/aho_corasick.hpp) | Multi-pattern matching with failure links and occurrence counting. |
| [`string/aho_corasick_weights.hpp`](https://m1une.github.io/m1une_library/string/aho_corasick_weights.hpp) | Point changes to pattern weights and sums of current suffix matches. |
| [`string/deque_eertree.hpp`](https://m1une.github.io/m1une_library/string/deque_eertree.hpp) | Double-ended palindromic tree with dynamic distinct and longest-end queries. |
| [`string/distinct_substring_index.hpp`](https://m1une.github.io/m1une_library/string/distinct_substring_index.hpp) | Rank, select and count occurrences of distinct substrings. |
| [`string/eertree.hpp`](https://m1une.github.io/m1une_library/string/eertree.hpp) | Online palindromic tree with suffix and series links. |
| [`string/levenshtein_distance.hpp`](https://m1une.github.io/m1une_library/string/levenshtein_distance.hpp) | Unit-cost edit distance in linear auxiliary memory. |
| [`string/kmp.hpp`](https://m1une.github.io/m1une_library/string/kmp.hpp) | Prefix function and linear-time KMP occurrence search. |
| [`string/longest_common_extension.hpp`](https://m1une.github.io/m1une_library/string/longest_common_extension.hpp) | Static longest-common-extension queries and substring comparisons. |
| [`string/longest_common_subsequence.hpp`](https://m1une.github.io/m1une_library/string/longest_common_subsequence.hpp) | Computes LCS length, a prefix DP table or one optimal subsequence. |
| [`string/longest_common_substring.hpp`](https://m1une.github.io/m1une_library/string/longest_common_substring.hpp) | Finds one longest substring common to two sequences. |
| [`string/lyndon_factorization.hpp`](https://m1une.github.io/m1une_library/string/lyndon_factorization.hpp) | Duval's linear-time Lyndon factorization. |
| [`string/map_trie.hpp`](https://m1une.github.io/m1une_library/string/map_trie.hpp) | Ordered-map multiset trie for large or generic alphabets. |
| [`string/z_algorithm.hpp`](https://m1une.github.io/m1une_library/string/z_algorithm.hpp) | Linear-time Z array. |
| [`string/manacher.hpp`](https://m1une.github.io/m1une_library/string/manacher.hpp) | Odd/even palindrome radii and substring checks. |
| [`string/minimum_rotation.hpp`](https://m1une.github.io/m1une_library/string/minimum_rotation.hpp) | Earliest lexicographically minimum cyclic shift in linear time. |
| [`string/palindrome_lexicographical_order.hpp`](https://m1une.github.io/m1une_library/string/palindrome_lexicographical_order.hpp) | Rank and select distinct palindromic substrings in lexicographic order. |
| [`string/palindrome_partition.hpp`](https://m1une.github.io/m1une_library/string/palindrome_partition.hpp) | Minimum palindrome partition, prefix costs and restoration. |
| [`string/prefix_substring_lcs.hpp`](https://m1une.github.io/m1une_library/string/prefix_substring_lcs.hpp) | Offline LCS-length queries between prefixes and substrings. |
| [`string/substring_search.hpp`](https://m1une.github.io/m1une_library/string/substring_search.hpp) | Suffix ranks and occurrence queries in a text interval. |
| [`string/suffix_automaton.hpp`](https://m1une.github.io/m1une_library/string/suffix_automaton.hpp) | Online suffix automaton for substring queries and occurrence classes. |
| [`string/suffix_array.hpp`](https://m1une.github.io/m1une_library/string/suffix_array.hpp) | Suffix array and LCP array. |
| [`string/suffix_tree.hpp`](https://m1une.github.io/m1une_library/string/suffix_tree.hpp) | Ukkonen suffix tree with substring lookup and occurrence counts. |
| [`string/trie.hpp`](https://m1une.github.io/m1une_library/string/trie.hpp) | Contiguous-alphabet multiset trie with prefix queries. |
| [`string/wildcard_pattern_matching.hpp`](https://m1une.github.io/m1une_library/string/wildcard_pattern_matching.hpp) | Exact wildcard matching at every text alignment. |
| [`string/range_longest_palindrome.hpp`](https://m1une.github.io/m1une_library/string/range_longest_palindrome.hpp) | Leftmost longest palindrome in a text interval. |
| [`string/rolling_hash.hpp`](https://m1une.github.io/m1une_library/string/rolling_hash.hpp) | Static substring hashing, LCP, and comparison. |
| [`string/runs.hpp`](https://m1une.github.io/m1une_library/string/runs.hpp) | Enumerates maximal periodic substrings and their minimum periods. |
| [`string/string_hash.hpp`](https://m1une.github.io/m1une_library/string/string_hash.hpp) | Double whole-string hashing and constant-time hash concatenation. |
