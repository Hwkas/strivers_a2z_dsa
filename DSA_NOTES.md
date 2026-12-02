# DSA Notes: Approaches, Intuition & Dry Runs

Revision notes for every problem I've solved while working through [Striver's A2Z DSA Sheet](https://takeuforward.org/strivers-a2z-dsa-course/strivers-a2z-dsa-course-sheet-2/) in C++. They're meant for **refreshing**: read a problem's entry and you should be able to rebuild the solution without opening the code.

**Order:** topics follow the order I merged their branches. Inside each topic, problems follow the order I first committed them.

**Each problem has**
- **Approaches:** what I tried, usually brute → better → optimal. "Mine" = my first solution, "Striver's" = the reference approach, ✅ = the final, submitted version.
- **Intuition:** *why* the approach works, in a sentence or two.
- **Dry run:** a small input traced step by step, with an ASCII drawing of the array, list, stack or tree.
- **Complexity**, plus links to the problem and to my code.
- ⚠️ **Edge cases:** bugs found in my code by randomized testing against brute force. All are fixed, but the trap is worth remembering.

---

## Contents

| # | Topic | Merged |
|---|---|---|
| 1 | [Bit Manipulation](#1-bit-manipulation) | 2025-05-18 (more added 2026-12-02) |
| 2 | [Basics](#2-basics): Patterns, Math, Recursion, Hashing | 2025-05-30 |
| 3 | [Sorting](#3-sorting) | 2025-06-02 |
| 4 | [Arrays](#4-arrays) | 2026-03-05 |
| 5 | [Binary Search](#5-binary-search) | 2026-05-07 |
| 6 | [Strings](#6-strings) | 2026-06-02 |
| 7 | [Linked Lists](#7-linked-lists) | 2026-07-23 |
| 8 | [Recursion & Backtracking](#8-recursion--backtracking) | 2026-08-22 |
| 9 | [Stacks & Queues](#9-stacks--queues) | 2026-09-24 |
| 10 | [Binary Trees](#10-binary-trees) | 2026-11-26 |
| 11 | [Binary Search Trees](#11-binary-search-trees) | 2026-12-02 |
| 12 | [Pattern Quick Reference](#12-pattern-quick-reference) | — |

---

## 1. Bit Manipulation

*Branch `bitManipulation`, merged 2025-05-18; problems 1.1.20–1.1.25 and 1.2.11–1.2.12 added 2026-12-02*

> **Cheat sheet** (from [bitManipulation.txt](bitManipulation/bitManipulation.txt))
> ```
> n & (n-1)      → removes the lowest set bit    (n && !(n&(n-1)) ⇒ power of 2)
> n & -n         → isolates the lowest set bit
> a ^ a = 0, a ^ 0 = a → XOR cancels pairs
> set  : n |=  (1 << i)      clear: n &= ~(1 << i)      test: (n >> i) & 1
> n & 15 == n % 16           n >> 4 == n / 16
> ```

### 1.1 Easy

#### 1.1.1 Binary Gap
[Problem](https://leetcode.com/problems/binary-gap/) · [Code](bitManipulation/easy/binary_gap.cpp)

**Approaches**
1. Collect the indices of all set bits in a vector, then take the max difference between neighbours.
2. **Keep only `last_set_bit_index`** and update the max gap as you go (O(1) space). ✅

**Intuition:** you only ever compare a set bit with the **previous** set bit, so you never need the full list. A power of two has only one set bit, so return 0 early (`n & (n-1) == 0`).

**Dry run:** `n = 22`
```
22 = 1 0 1 1 0
idx  4 3 2 1 0
          ↑ ↑      idx1 set → last = 1
        ↑          idx2 set → gap = 2-1 = 1, max = 1, last = 2
    ↑              idx4 set → gap = 4-2 = 2, max = 2, last = 4
answer = 2
```
**Complexity:** O(log n) time, O(1) space.

#### 1.1.2 Binary Number with Alternating Bits
[Problem](https://leetcode.com/problems/binary-number-with-alternating-bits/) · [Code](bitManipulation/easy/binary_number_with_alternating_bits.cpp)

**Approaches**
1. Compare each bit with the previous one while shifting right.
2. **`x = n ^ (n >> 1)` must be all ones**, and `x & (x+1) == 0` checks that. ✅

**Intuition:** if the bits alternate, shifting by one puts every bit under its opposite, so the XOR gives `111…1`. A number of all ones plus 1 is a power of two, so `x & (x+1) == 0`. Cast to `long` because `x + 1` can overflow.

**Dry run**
```
n = 5        101          n = 7       111
n >> 1       010          n >> 1      011
XOR          111  (7)     XOR         100  (4)
7 & 8 = 0    → true       4 & 5 = 4   → false
```
**Complexity:** O(1).

#### 1.1.3 Binary Prefix Divisible by 5
[Problem](https://leetcode.com/problems/binary-prefix-divisible-by-5/) · [Code](bitManipulation/easy/binary_prefix_divisible_by_5.cpp)

**Approach:** `val = ((val << 1) | bit) % 5`, keeping only the remainder.

**Intuition:** appending a bit doubles the number and adds the bit. `(2a + b) mod 5` depends only on `a mod 5`, so the remainder is all you need to store and the value never overflows.

**Dry run:** `nums = [1, 0, 1]`
```
bit  val = (val*2 + bit) % 5     divisible?
1    (0*2+1) % 5 = 1             F
0    (1*2+0) % 5 = 2             F
1    (2*2+1) % 5 = 0             T     (binary 101 = 5)
→ [false, false, true]
```
**Complexity:** O(n).

#### 1.1.4 Binary Watch
[Problem](https://leetcode.com/problems/binary-watch/) · [Code](bitManipulation/easy/binary_watch.cpp)

**Approach:** precompute `setBits[0..59]`, then try every `h ∈ [0,11]` and `m ∈ [0,59]`.

**Intuition:** the LEDs on = popcount(h) + popcount(m). There are only 720 times, so brute force is constant work.

**Dry run:** `turnedOn = 1`
```
hours  : 8 4 2 1        minutes: 32 16 8 4 2 1
h with 1 bit: 1,2,4,8 (m=0)  → "1:00" "2:00" "4:00" "8:00"
m with 1 bit: 1,2,4,8,16,32 (h=0) → "0:01" "0:02" "0:04" "0:08" "0:16" "0:32"
```
**Complexity:** O(12·60).

#### 1.1.5 Complement of Base 10 Integer
[Problem](https://leetcode.com/problems/complement-of-base-10-integer/) · [Code](bitManipulation/easy/compliment_of_base_10_integer.cpp)

**Approach:** XOR `n` with every power of two `i ≤ n`. Special case: `n == 0 → 1`.

**Intuition:** XOR with 1 flips a bit. Flipping every bit up to the MSB gives the complement without touching the leading zeros.

**Dry run:** `n = 5`
```
i=1 : 101 ^ 001 = 100 (4)
i=2 : 100 ^ 010 = 110 (6)    (2 ≤ 4 ✓)
i=4 : 110 ^ 100 = 010 (2)    (4 ≤ 6 ✓)
i=8 : 8 ≤ 2 ✗ stop            → 2
```
**Complexity:** O(log n).

#### 1.1.6 Count the Number of Consistent Strings
[Problem](https://leetcode.com/problems/count-the-number-of-consistent-strings/) · [Code](bitManipulation/easy/count_the_number_of_consistent_strings.cpp)

**Approach:** build a 26-bit mask for `allowed` and for each word. A word is consistent if `(allowed | word) == allowed`.

**Intuition:** a word is consistent when its letter set is a **subset** of `allowed`. OR-ing a subset into a set leaves the set unchanged. (`==` would wrongly reject `"a"` when `allowed = "ab"`.)

**Dry run:** `allowed = "ab"`, words = `["ad","bd","aaab","baa","badab"]`
```
allowed mask        ....0011  (a,b)
"ad"   ....1001 → OR 1011 ≠ 0011 ✗
"bd"   ....1010 → OR 1011 ≠ 0011 ✗
"aaab" ....0011 → OR 0011 = 0011 ✓
"baa"  ....0011 →                ✓
"badab"....1011 →                ✗       count = 2
```
**Complexity:** O(total chars).

#### 1.1.7 Counting Bits
[Problem](https://leetcode.com/problems/counting-bits/) · [Code](bitManipulation/easy/couting_bits.cpp)

**Approaches**
1. Count the bits of each number separately: O(n log n).
2. **DP on the most significant bit:** `ans[i] = 1 + ans[i - msb]`. ✅

**Intuition:** `i` is `msb` plus a smaller number whose bits were already counted. `msb` doubles whenever `i` reaches the next power of two.

**Dry run:** `n = 5`
```
i  msb  i-msb  ans[i]
0   -    -     0
1   1    0     1+ans[0] = 1
2   2    0     1+ans[0] = 1
3   2    1     1+ans[1] = 2
4   4    0     1+ans[0] = 1
5   4    1     1+ans[1] = 2      → [0,1,1,2,1,2]
```
**Complexity:** O(n).

#### 1.1.8 Convert a Number to Hexadecimal
[Problem](https://leetcode.com/problems/convert-a-number-to-hexadecimal/) · [Code](bitManipulation/easy/covert_a_number_to_hexadecimal.cpp)

**Approach:** take the low 4 bits (`n & 15`), prepend `"0123456789abcdef"[d]`, then `n >>= 4`. For negatives use `n + 2³²` (the two's complement).

**Intuition:** one hex digit is exactly 4 bits.

**Dry run**
```
26 = 0001 1010
      1    a      → "1a"
-1 → 2^32 - 1 = 1111 1111 ... 1111 → "ffffffff"
```
**Complexity:** O(8).

⚠️ **Edge case (fixed):** a leftover debug `std::cout << n` inside `toHex` printed extra output on every call. Don't leave debug prints inside the solution function.

#### 1.1.9 Find the Difference
[Problem](https://leetcode.com/problems/find-the-difference/) · [Code](bitManipulation/easy/find_the_difference.cpp)

**Approach:** XOR every char of `s` and `t`.

**Intuition:** each char of `s` appears in `t` too, so they cancel. Only the extra char survives.

**Dry run:** `s = "abcd"`, `t = "abcde"`
```
a^a ^ b^b ^ c^c ^ d^d ^ e = e
```
**Complexity:** O(n).

#### 1.1.10 Hamming Distance
[Problem](https://leetcode.com/problems/hamming-distance/) · [Code](bitManipulation/easy/hamming_distance.cpp)

**Approach:** count the set bits of `x ^ y`.

**Dry run:** `x = 1`, `y = 4`
```
x   0001
y   0100
^   0101  → 2 set bits → 2
```
**Complexity:** O(32).

#### 1.1.11 Number Complement
[Problem](https://leetcode.com/problems/number-complement/) · [Code](bitManipulation/easy/number_compliment.cpp)

**Approaches**
1. Mine: build an all-ones mask as long as `num`, then return `num ^ mask`.
2. **Optimised:** XOR each power of two `i ≤ num`, with `long i` to avoid overflow. ✅

**Dry run:** `num = 5` (`101`)
```
mask approach: mask = 111 → 101 ^ 111 = 010 = 2
```
**Complexity:** O(log n).

#### 1.1.12 Number of 1 Bits
[Problem](https://leetcode.com/problems/number-of-1-bits/) · [Code](bitManipulation/easy/number_of_1_bits.cpp)

**Approach:** check `n & 1`, then shift right. (A faster alternative is `n &= n-1`, which loops once per set bit.)

**Dry run:** `n = 11`
```
1011 → 1 | 101 → 1 | 10 → 0 | 1 → 1   = 3
```
**Complexity:** O(32).

#### 1.1.13 Number of Steps to Reduce a Number to Zero
[Problem](https://leetcode.com/problems/number-of-steps-to-reduce-a-number-to-zero/) · [Code](bitManipulation/easy/number_of_steps_to_reduce_a_number_to_zero.cpp)

**Approach:** odd → `n - 1`, even → `n >> 1`.

**Dry run:** `n = 14`
```
14 →(÷2) 7 →(-1) 6 →(÷2) 3 →(-1) 2 →(÷2) 1 →(-1) 0      steps = 6
```
**Complexity:** O(log n).

#### 1.1.14 Power of Four
[Problem](https://leetcode.com/problems/power-of-four/) · [Code](bitManipulation/easy/power_of_four.cpp)

**Approaches**
1. Check for a power of 2, count the shifts to reach 1, and require an even count.
2. **Power of 2 and last digit 4 or 6** (plus `n == 1`). ✅ (The textbook check is `n & 0x55555555`.)

**Intuition:** powers of 4 end in 4, 6, 4, 6, … while the other powers of 2 end in 2, 8, 2, 8, …

**Dry run**
```
16 = 10000 → power of 2 ✓, 16 % 10 = 6 ✓ → true
 8 =  1000 → power of 2 ✓,  8 % 10 = 8 ✗ → false
```
**Complexity:** O(1).

#### 1.1.15 Prime Number of Set Bits
[Problem](https://leetcode.com/problems/prime-number-of-set-bits-in-binary-representation/) · [Code](bitManipulation/easy/prime_number_of_set_bits_in_binary_representation.cpp)

**Approach:** popcount each number and look it up in a prime table for 0..31.

**Dry run:** `left = 6`, `right = 10`
```
6  110   2 prime ✓
7  111   3 prime ✓
8  1000  1       ✗
9  1001  2 prime ✓
10 1010  2 prime ✓   → 4
```
**Complexity:** O((R-L)·32).

#### 1.1.16 Reverse Bits
[Problem](https://leetcode.com/problems/reverse-bits/) · [Code](bitManipulation/easy/reverse_bits.cpp)

**Approach:** 32 times: `res = (res << 1) | (n & 1)`, then `n >>= 1`.

**Intuition:** it's like popping digits off one number and pushing them onto another, so the order reverses.

**Dry run** (shown with 4 bits for readability):
```
n=1011  res=0000
step1: res=0001, n=0101
step2: res=0011, n=0010
step3: res=0110, n=0001
step4: res=1101, n=0000   → 1011 reversed = 1101
```
**Complexity:** O(32).

#### 1.1.17 Single Number
[Problem](https://leetcode.com/problems/single-number/) · [Code](bitManipulation/easy/single_number.cpp)

**Approach:** XOR all elements.

**Dry run:** `[4,1,2,1,2]` → `4 ^ (1^1) ^ (2^2) = 4`.

**Complexity:** O(n), O(1).

#### 1.1.18 Sort Integers by the Number of 1 Bits
[Problem](https://leetcode.com/problems/sort-integers-by-the-number-of-1-bits/) · [Code](bitManipulation/easy/sort_integers_by_the_number_of_1_bits.cpp)

**Approaches**
1. Bucket by bit count in a map, then sort each bucket.
2. Custom comparator: `(bits(a), a) < (bits(b), b)`.
3. **Encode** `x + bits(x) * 100000`, plain sort, then decode with `% 100000`. ✅

**Intuition:** values are ≤ 10⁴, so multiplying the bit count by 10⁵ makes it the primary key and leaves the value as the tie-breaker, all in one int.

**Dry run:** `[0,1,2,3,4,5,6,7,8]`
```
x     bits  encoded
0      0         0
1      1    100001
2      1    100002
3      2    200003
4      1    100004
8      1    100008
...
sorted → 0,1,2,4,8,3,5,6,7
```
**Complexity:** O(n log n).

#### 1.1.19 XOR Operation in an Array
[Problem](https://leetcode.com/problems/xor-operation-in-an-array/) · [Code](bitManipulation/easy/xor_operation_in_an_array.cpp)

**Approach:** simulate `start + 2i`.

**Dry run:** `n = 5`, `start = 0`
```
nums = 0 2 4 6 8 → 0^2=2, ^4=6, ^6=0, ^8=8 → 8
```
**Complexity:** O(n).

#### 1.1.20 Swap Two Numbers (XOR swap)
[Problem](https://www.naukri.com/code360/problems/swap-two-numbers_1112577) · [Code](bitManipulation/easy/swap_two_numbers.cpp)

**Approach:** three XORs, no temporary variable.

**Intuition:** `x ^ x = 0` and `x ^ 0 = x`. After `a = a ^ b`, `a` holds both values "mixed". XOR-ing that with one of the values cancels it out and leaves the other.

**Dry run:** `a = 2 (10)`, `b = 3 (11)`
```
a = a ^ b = 10 ^ 11 = 01           a=01  b=11
b = a ^ b = 01 ^ 11 = 10  (= old a) a=01  b=10
a = a ^ b = 01 ^ 10 = 11  (= old b) a=11  b=10   → a=3, b=2
```
⚠️ If `a` and `b` are the **same variable** (`swap(x, x)`), the first step zeroes it. That doesn't apply to two separate ints.

**Complexity:** O(1).

#### 1.1.21 Check Whether the K-th Bit Is Set
[Problem](https://www.naukri.com/code360/problems/check-whether-k-th-bit-is-set-or-not_5026446) · [Code](bitManipulation/easy/check_whether_k-th_bit_is_set_or_not.cpp)

**Approach:** `n & (1 << (k-1))`, where k is **1-indexed** from the right.

**Dry run**
```
n = 3 = 011, k=1 → 011 & 001 = 001 ≠ 0 → true
n = 4 = 100, k=1 → 100 & 001 = 000     → false
```
**Complexity:** O(1). (Another way: `(n >> (k-1)) & 1`.)

#### 1.1.22 Bit Manipulation: Get / Set / Clear the i-th Bit
[Problem](https://www.naukri.com/code360/problems/bit-manipulation_8142533) · [Code](bitManipulation/easy/bit_manipulation.cpp)

**Approach:** one mask `m = 1 << (i-1)` (i is 1-indexed), then:
```
get   : (num & m) ? 1 : 0
set   :  num | m
clear :  num & ~m
```
**Dry run:** `num = 11 (1011)`, `i = 2` → `m = 0010`
```
get   : 1011 & 0010 = 0010 → 1
set   : 1011 | 0010 = 1011 → 11
clear : 1011 & 1101 = 1001 → 9        → [1, 11, 9]
```
**Complexity:** O(1).

#### 1.1.23 Toggle the i-th Bit
[Code](bitManipulation/easy/toggle_ith_bit.cpp)

**Approach:** `n ^ (1 << i)`, where i is **0-indexed**. XOR with 1 flips a bit, and XOR with 0 leaves it alone.

**Dry run:** `n = 13 (1101)`, `i = 2`
```
1101
0100  (1 << 2)
──── ^
1001 = 9
```
**Complexity:** O(1).

#### 1.1.24 Unset the Rightmost Set Bit
[Code](bitManipulation/easy/unset_the_rightmost_set_bit.cpp)

**Approach:** `n & (n - 1)`.

**Intuition:** subtracting 1 flips the lowest set bit to 0 and every 0 below it to 1. AND-ing with the original clears all of those.

**Dry run:** `n = 12`
```
n     = 1100
n - 1 = 1011
&     = 1000 = 8
```
**Complexity:** O(1). This same trick drives popcount (`while (n) { n &= n-1; count++; }`) and the power-of-two check below.

#### 1.1.25 Power of Two
[Problem](https://leetcode.com/problems/power-of-two/) · [Code](bitManipulation/easy/power_of_two.cpp)

**Approach:** `n > 0 && !(n & (n - 1))`.

**Intuition:** a power of two has exactly **one** set bit, so removing the lowest set bit leaves 0. The `n > 0` check rejects 0 and negatives (`INT_MIN` has one set bit but isn't a power of two).

**Dry run**
```
16 = 10000, 15 = 01111 → & = 0 → true
12 = 01100, 11 = 01011 → & = 01000 ≠ 0 → false
0  → n > 0 fails → false
```
**Complexity:** O(1).

### 1.2 Medium

#### 1.2.1 Bitwise AND of Numbers Range
[Problem](https://leetcode.com/problems/bitwise-and-of-numbers-range/) · [Code](bitManipulation/medium/bitwise_and_of_numbers_range.cpp)

**Approach:** shift `left` and `right` right until they're equal (the common prefix), then shift back.

**Intuition:** every bit after the common binary prefix takes both values somewhere in `[left, right]`, so the AND sets it to 0.

**Dry run:** `left = 5`, `right = 7`
```
101   111     differ
 10    11     differ   (shift 1)
  1     1     equal    (shift 2)
answer = 1 << 2 = 100 = 4       check: 101 & 110 & 111 = 100 ✓
```
**Complexity:** O(32).

#### 1.2.2 Divide Two Integers
[Problem](https://leetcode.com/problems/divide-two-integers/) · [Code](bitManipulation/medium/divide_two_integers.cpp)

**Approach:** repeated doubling. Find the largest `d << i ≤ n`, subtract it, and add `1 << i` to the quotient.

**Intuition:** this is long division in binary. Work with `long` absolute values (`abs(INT_MIN)` overflows an `int`), fix the sign at the end, and clamp to `INT_MAX`.

**Dry run:** `10 / 3`
```
n=10: 3<<1=6 ≤ 10, 3<<2=12 > 10 → i=1 → n = 10-6 = 4, q = 2
n=4 : 3<<1=6 > 4               → i=0 → n = 4-3  = 1, q = 3
n=1 < 3 stop → 3
```
**Complexity:** O(log² n).

#### 1.2.3 Gray Code
[Problem](https://leetcode.com/problems/gray-code/) · [Code](bitManipulation/medium/gray_code.cpp)

**Approach:** reflect and prefix. For each new bit `i`, append the current list **in reverse** with bit `i` set.

**Intuition:** the mirrored half matches the original half at the seam, and every element of it has the new bit set, so all neighbours still differ by exactly one bit.

**Dry run:** `n = 2`
```
start       [00]
bit 1       [00, 01]                 (reverse [00] | 01)
bit 2       [00, 01, 11, 10]         (reverse [00,01] | 10)
        → [0, 1, 3, 2]
```
**Complexity:** O(2ⁿ).

#### 1.2.4 Maximum Product of Word Lengths
[Problem](https://leetcode.com/problems/maximum-product-of-word-lengths/) · [Code](bitManipulation/medium/maximum_product_of_word_lengths.cpp)

**Approach:** a 26-bit letter mask per word. A pair is valid iff `mask[i] & mask[j] == 0`.

**Dry run:** `["abcw","baz","foo","bar","xtfn","abcdef"]`
```
abcw  → a b c w      xtfn → x t f n
mask(abcw) & mask(xtfn) = 0  → 4*4 = 16  (max)
abcw & baz share a,b → skip
```
**Complexity:** O(n² + total chars).

#### 1.2.5 Repeated DNA Sequences
[Problem](https://leetcode.com/problems/repeated-dna-sequences/) · [Code](bitManipulation/medium/repeated_dna_sequences.cpp)

**Approach:** a rolling 30-bit hash with 3 bits per char (`c & 7`), counted in a hashmap.

**Intuition:** `A=65→1`, `C=67→3`, `G=71→7`, `T=84→4` (the last 3 bits are unique). 10 chars × 3 bits = 30 bits. `(t << 3) & 0x3FFFFFFF` drops the oldest char and `| (c & 7)` adds the new one. Record the window when its count goes 1 → 2, so each repeat is added only once.

**Dry run**
```
window "AAAAACCCCC" → 001 001 001 001 001 011 011 011 011 011
slide +1 char:  shift left 3, mask to 30 bits, OR new code
s = "AAAAACCCCCAAAAACCCCCCAAAAAGGGTTT" → ["AAAAACCCCC","CCCCCAAAAA"]
```
**Complexity:** O(n).

⚠️ **Edge case (fixed):** `t << 3` on a 30-bit `int` needs 33 bits, which is signed overflow (undefined behaviour). **Mask first, then shift:** `((t & 0x7FFFFFF) << 3)` gives the same 30-bit result safely.

#### 1.2.6 Single Number II
[Problem](https://leetcode.com/problems/single-number-ii/) · [Code](bitManipulation/medium/single_number2.cpp)

**Approaches**
1. For each of the 32 bits, count how many numbers set it, mod 3.
2. **`ones` / `twos` state machine.** ✅

**Intuition:** each bit cycles `0 → ones → twos → 0` on its 1st, 2nd and 3rd occurrence. Bits seen three times vanish, leaving the single number in `ones`.
```
ones = (ones ^ x) & ~twos
twos = (twos ^ x) & ~ones
```
**Dry run:** `[2, 2, 3, 2]`
```
x   ones  twos
2   10    00
2   00    10
3   01    00
2   11    00     → ones = 3
```
**Complexity:** O(n), O(1).

#### 1.2.7 Single Number III
[Problem](https://leetcode.com/problems/single-number-iii/) · [Code](bitManipulation/medium/single_number3.cpp)

**Approach:** split the numbers into two buckets by the **rightmost set bit** of the total XOR.

**Intuition:** `xor = a ^ b ≠ 0`, so `a` and `b` differ at that bit and land in different buckets. Pairs always land together and cancel.

**Dry run:** `[1,2,1,3,2,5]`
```
xor = 3 ^ 5 = 110,  rightmost set bit = 010
bit set   : 2, 3, 2  → 3
bit clear : 1, 1, 5  → 5        → [3, 5]
```
**Complexity:** O(n), O(1).

#### 1.2.8 Subsets (bitmask)
[Problem](https://leetcode.com/problems/subsets/) · [Code](bitManipulation/medium/subsets.cpp)

**Approach:** loop `mask` over `0 .. 2ⁿ-1`. Bit `k` of the mask means "take `nums[k]`".

**Dry run:** `[1,2,3]`
```
mask  bits  subset
000   ---   []
001   --1   [1]
010   -1-   [2]
011   -11   [1,2]
100   1--   [3]
101   1-1   [1,3]
110   11-   [2,3]
111   111   [1,2,3]
```
**Complexity:** O(n·2ⁿ).

#### 1.2.9 Subsets II (bitmask)
[Problem](https://leetcode.com/problems/subsets-ii/) · [Code](bitManipulation/medium/subsets2.cpp)

**Approaches**
1. Sort, run the bitmask, and check each subset against all previous ones (slow).
2. **Sort + bitmask + a hash set of string keys.** ✅

**Intuition:** after sorting, equal subsets produce identical sequences, so a string key detects duplicates.

⚠️ **Edge case (fixed):** keys made by concatenating numbers with no separator can collide. With `nums = [-10,-1,0]`, the subsets `[-10]` and `[-1,0]` both become `"-10"`, so `[-1,0]` is wrongly dropped and you get 7 subsets instead of 8. So each number in the key is followed by `,`, which gives `"-10,"` vs `"-1,0,"`.

**Dry run:** `[1,2,2]`
```
100 → [2] ("2")  already seen via 010 → skip
101 → [1,2]      already seen via 011 → skip
→ [], [1], [2], [1,2], [2,2], [1,2,2]
```
**Complexity:** O(n·2ⁿ).

#### 1.2.10 Sum of Two Integers
[Problem](https://leetcode.com/problems/sum-of-two-integers/) · [Code](bitManipulation/medium/sum_of_two_integers.cpp)

**Approaches**
1. Mine: add bit by bit with a manual carry.
2. **`getSum(a ^ b, (a & b) << 1)` until the carry is 0.** ✅

**Intuition:** XOR is addition without the carry. AND marks where a carry happens, and shifting it left moves the carry into place.

**Dry run:** `2 + 3`
```
a=010 b=011 → sum=001, carry=100
a=001 b=100 → sum=101, carry=000 → 5
```
**Complexity:** O(32).

⚠️ **Edge case (fixed):** with negative numbers `a & b` is negative, and left-shifting a negative `int` is undefined behaviour before C++20. Shift it as unsigned: `(int)((unsigned)(a & b) << 1)`.

#### 1.2.11 Minimum Bit Flips to Convert Number
[Problem](https://leetcode.com/problems/minimum-bit-flips-to-convert-number/) · [Code](bitManipulation/medium/minimum_bit_flips_to_convert_number.cpp)

**Approach:** count the set bits of `start ^ goal`.

**Intuition:** XOR marks exactly the positions where the two numbers differ, and each of those needs one flip. This is the same problem as Hamming Distance (1.1.10).

**Dry run:** `start = 10`, `goal = 7`
```
start  1010
goal   0111
^      1101  → 3 set bits → 3 flips
```
**Complexity:** O(32).

#### 1.2.12 Single Number (revisited)
[Problem](https://leetcode.com/problems/single-number/) · [Code](bitManipulation/medium/single_number.cpp)

**Approach:** XOR everything. The same idea as 1.1.17, re-solved here as the warm-up for Single Number II and III.

**Dry run:** `[2,2,1]` → `2 ^ 2 ^ 1 = 0 ^ 1 = 1`.

**Complexity:** O(n), O(1).

---

## 2. Basics

*Branch `basic`, merged 2025-05-30*

### 2.1 Patterns

[Code folder](basic/patterns/)

**The one idea behind all 22:** the outer loop is the **row** `i`, and the inner loop(s) are the **columns**. Write down, for row `i`, *how many* spaces/stars/numbers it has and *what* gets printed, then turn that into loop bounds. Symmetric shapes are easiest with `i` running from `-(n-1)` to `n-1` and `|i|` as the distance from the centre.

All outputs below are for `n = 3` (pattern 21 uses `n = 4`).

| # | Name | Rule (row `i`) | Output |
|---|---|---|---|
| 1 | [N-Forest](https://www.naukri.com/code360/problems/n-forest_6570177) | n stars | `* * *`<br>`* * *`<br>`* * *` |
| 2 | [N/2-Forest](https://www.naukri.com/code360/problems/n-2-forest_6570178) | i+1 stars | `*`<br>`* *`<br>`* * *` |
| 3 | [N-Triangles](https://www.naukri.com/code360/problems/n-triangles_6573689) | print `j+1` | `1`<br>`1 2`<br>`1 2 3` |
| 4 | [Triangle](https://www.naukri.com/code360/problems/triangle_6573690) | print `i+1`, i+1 times | `1`<br>`2 2`<br>`3 3 3` |
| 5 | [Seeding](https://www.naukri.com/code360/problems/seeding_6581892) | i from n-1 down | `* * *`<br>`* *`<br>`*` |
| 6 | [Reverse Number Triangle](https://www.naukri.com/code360/problems/reverse-number-triangle_6581889) | i down, print `j+1` | `1 2 3`<br>`1 2`<br>`1` |
| 7 | [Star Triangle](https://www.naukri.com/code360/problems/star-triangle_6573671) | gap = n-1-i, stars = 2i+1 | `␣␣*`<br>`␣***`<br>`*****` |
| 8 | [Reverse Star Triangle](https://www.naukri.com/code360/problems/reverse-star-triangle_6573685) | gap = i, stars = 2n-1-2i | `*****`<br>`␣***`<br>`␣␣*` |
| 9 | [Star Diamond](https://www.naukri.com/code360/problems/star-diamond_6573686) | 7 followed by 8 | `␣␣*`<br>`␣***`<br>`*****`<br>`*****`<br>`␣***`<br>`␣␣*` |
| 10 | [Rotated Triangle](https://www.naukri.com/code360/problems/rotated-triangle_6573688) | i ∈ [-(n-1), n-1], stars = n-\|i\| | `*`<br>`**`<br>`***`<br>`**`<br>`*` |
| 11 | [Binary Number Triangle](https://www.naukri.com/code360/problems/binary-number-triangle_6581890) | j from i down to 0, print `j odd ? 0 : 1` | `1`<br>`0 1`<br>`1 0 1` |
| 12 | [Number Crown](https://www.naukri.com/code360/problems/number-crown_6581894) | 2n cols: j ≤ i → j; j > 2n-i → count down; else blank | `1␣␣␣␣␣␣␣␣␣1`<br>`1 2␣␣␣␣␣2 1`<br>`1 2 3 3 2 1` |
| 13 | [Increasing Number Triangle](https://www.naukri.com/code360/problems/increasing-number-triangle_6581893) | running `count++` | `1`<br>`2 3`<br>`4 5 6` |
| 14 | [Increasing Letter Triangle](https://www.naukri.com/code360/problems/increasing-letter-triangle_6581897) | `'A'+j` | `A`<br>`A B`<br>`A B C` |
| 15 | [Reverse Letter Triangle](https://www.naukri.com/code360/problems/reverse-letter-triangle_6581906) | i down, `'A'+j` | `A B C`<br>`A B`<br>`A` |
| 16 | [Alpha Ramp](https://www.naukri.com/code360/problems/alpha-ramp_6581888) | `'A'+i`, i+1 times | `A`<br>`B B`<br>`C C C` |
| 17 | [Alpha Hill](https://www.naukri.com/code360/problems/alpha-hill_6581921) | j ∈ [-(n-1), n-1]; if \|j\| ≤ i print c, then c++ left of centre and c-- right of it | `␣␣␣␣A`<br>`␣␣A B A`<br>`A B C B A` |
| 18 | [Alpha Triangle](https://www.naukri.com/code360/problems/alpha-triangle_6581429) | j from n-1 down to i, `'A'+j` | `C`<br>`C B`<br>`C B A` |
| 19 | [Symmetric Void](https://www.naukri.com/code360/problems/symmetric-void_6581919) | top half: star if `col < n-row` or `col ≥ n+row`; bottom half mirrored | `* * * * * *`<br>`* *␣␣␣␣␣* *`<br>`*␣␣␣␣␣␣␣␣␣*`<br>`*␣␣␣␣␣␣␣␣␣*`<br>`* *␣␣␣␣␣* *`<br>`* * * * * *` |
| 20 | [Symmetry](https://www.naukri.com/code360/problems/symmetry_6581914) | i ∈ [-(n-1), n-1]: star if `j < n-\|i\|` or `j ≥ n+\|i\|` | `*␣␣␣␣␣␣␣␣␣*`<br>`* *␣␣␣␣␣* *`<br>`* * * * * *`<br>`* *␣␣␣␣␣* *`<br>`*␣␣␣␣␣␣␣␣␣*` |
| 21 | [Hollow Square](https://www.naukri.com/code360/problems/ninja-and-the-star-pattern-i_6581920) (n=4) | star on the border (`i or j` is 0 or n-1) | `****`<br>`*␣␣*`<br>`*␣␣*`<br>`****` |
| 22 | [Number Pattern](https://www.naukri.com/code360/problems/ninja-and-the-number-pattern-i_6581959) | (2n-1)² grid: `max(\|i-(n-1)\|, \|j-(n-1)\|) + 1` | `33333`<br>`32223`<br>`32123`<br>`32223`<br>`33333` |

(`␣` = space.) For 7, 8, 9 and 19 you also have an older commented version that loops `j` from `-(n-1)` to `n-1` and prints `*` when `|j| ≤ i`. The `gap`/`stars` counter version is the cleaner one.

**Pattern 22, the key trick:** the value in each cell is its **distance from the centre**, using Chebyshev distance (the max of the row and column distances):
```
      j: 0 1 2 3 4
i=0      3 3 3 3 3     centre = (2,2)
i=1      3 2 2 2 3     cell (1,3): max(|1-2|,|3-2|) + 1 = 2
i=2      3 2 1 2 3
```

### 2.2 Math

#### 2.2.1 Armstrong Number
[Problem](https://www.geeksforgeeks.org/problems/armstrong-numbers2727/1) · [Code](basic/math/armstrong_number.cpp)

**Approach:** peel off digits with `% 10` and `/ 10`, and sum their cubes.

**Dry run:** `153`
```
x=153 → d=3 → 27      x=15
x=15  → d=5 → 125     x=1
x=1   → d=1 → 1       x=0
sum = 153 == n → true
```
**Complexity:** O(log n).

#### 2.2.2 Palindrome Number
[Problem](https://leetcode.com/problems/palindrome-number/) · [Code](basic/math/check_palindrome.cpp)

**Approach:** build the reversed number in a `long` and compare it with the original. Negatives → false.

**Dry run:** `121`
```
z=121 y=0 → y=1,   z=12
z=12      → y=12,  z=1
z=1       → y=121, z=0       121 == 121 ✓
```
**Complexity:** O(log n).

#### 2.2.3 Count Digits
[Problem](https://www.naukri.com/code360/problems/count-digits_8416387) · [Code](basic/math/count_digits.cpp)

**Approaches**
1. Divide by 10 until the number hits 0, counting the steps.
2. **`(int)log10(n) + 1`** (only valid for n > 0). ✅

**Dry run**
```
n=12345: log10 = 4.09 → 4 + 1 = 5
```
**Complexity:** O(log n) for the loop, O(1) for log10.

#### 2.2.4 GCD
[Problem](https://www.geeksforgeeks.org/problems/gcd-of-two-numbers3459/1) · [Code](basic/math/gdc.cpp)

**Approaches**
1. Try each divisor downward from `min/2`.
2. Recursive subtraction: `gcd(b-a, a)`.
3. **Euclid:** `b %= a` until one of them is 0. ✅

**Intuition:** any common divisor of `a` and `b` also divides `b - a`, and repeated subtraction is just `b % a`.

**Dry run:** `gcd(48, 18)`
```
a=48 b=18 → swap → a=18 b=48 → b=48%18=12
a=18 b=12 → swap → a=12 b=18 → b=18%12=6
a=12 b=6  → swap → a=6  b=12 → b=12%6=0
→ max(6,0) = 6
```
**Complexity:** O(log min(a,b)).

#### 2.2.5 Prime Number
[Problem](https://www.geeksforgeeks.org/problems/prime-number2314/1) · [Code](basic/math/prime_number.cpp)

**Approach:** trial division from √n down to 2.

**Intuition:** if `n = a·b` with `a ≤ b`, then `a ≤ √n`, so you only need to check up to √n.

**Dry run**
```
n=29: √29≈5 → 5,4,3,2 none divide → prime
n=21: √21≈4 → 4 ✗, 3 ✓ → not prime
```
**Complexity:** O(√n).

#### 2.2.6 Print All Divisors
[Problem](https://www.naukri.com/code360/problems/print-all-divisors-of-a-number_1164188) · [Code](basic/math/print_all_divisors_of_a_number.cpp)

**Approaches**
1. Mine: loop 1..n/2, then add n.
2. **Loop 1..√n, adding both `i` and `n/i`, then sort.** ✅

**Dry run:** `n = 36` (√36 = 6)
```
i=1 → 1, 36
i=2 → 2, 18
i=3 → 3, 12
i=4 → 4, 9
i=6 → 6 (i == n/i, add once)
sorted → 1 2 3 4 6 9 12 18 36
```
⚠️ **Edge case (fixed):** the result array was a fixed `new int[100]`, but 83160 has 128 divisors (and 735134400 has 1344), so it overflowed. Since divisors pair up below √n, there are at most `2·√n` of them, so allocate `2*sqrtN + 1`.
**Complexity:** O(√n + d log d), where d is the number of divisors.

#### 2.2.7 Reverse Integer
[Problem](https://leetcode.com/problems/reverse-integer/) · [Code](basic/math/reverse_a_number.cpp)

**Approach:** take the absolute value, reverse it in a `long`, return 0 if it exceeds `INT_MAX`, then reapply the sign.

**Dry run:** `-123`
```
sign = −, z = 123
y: 3 → 32 → 321     321 ≤ INT_MAX → −321
1534236469 → reversed 9646324351 > INT_MAX → 0
```
**Complexity:** O(log n).

### 2.3 Basic Recursion

```
Every recursion = base case + a smaller call + work before or after the call.

print(3)              ← work before the call → 3 2 1 (prints on the way down)
 └ print(2)           ← work after the call  → 1 2 3 (prints on the way up)
    └ print(1)
       └ print(0)  ← base case
```

#### 2.3.1 Valid Palindrome (string)
[Problem](https://leetcode.com/problems/valid-palindrome/) · [Code](basic/recursion/check_if_string_is_palindrome.cpp)

**Approach:** first keep only alphanumeric characters and lowercase them, then run a recursive two-pointer check `solve(s, start+1, end-1)`.

**Dry run:** `"A man, a plan, a canal: Panama"`
```
cleaned: amanaplanacanalpanama
         ↑                   ↑   a==a → recurse inward
          ↑                 ↑    m==m → …
                  ↑ ↑ …          start >= end → true
```
**Complexity:** O(n) time, O(n) stack.

⚠️ **Edge case (fixed):** removed a leftover debug `cout` of the cleaned string.

#### 2.3.2 Factorial
[Problem](https://www.geeksforgeeks.org/problems/factorial5739/1) · [Code](basic/recursion/factorial_of_n.cpp)

**Dry run**
```
f(4) = 4·f(3) = 4·3·f(2) = 4·3·2·f(1) = 4·3·2·1·f(0) = 24
```

#### 2.3.3 Fibonacci
[Problem](https://leetcode.com/problems/fibonacci-number/) · [Code](basic/recursion/fibonacci_number.cpp)

**Dry run:** the recursion tree for `f(4)` (multiple recursion calls)
```
              f(4)
           /        \
        f(3)        f(2)
       /    \       /   \
    f(2)   f(1)  f(1)  f(0)
   /   \
 f(1) f(0)          = 3      (f(2) is computed twice → O(2ⁿ); memoization fixes it)
```

#### 2.3.4 Print 1..N / Print Name N Times / Sum of First N
[Code: 1..N](basic/recursion/print_1_to_n.cpp) · [Code: name](basic/recursion/print_name_n_times.cpp) · [Sum problem](https://www.geeksforgeeks.org/problems/sum-of-series2811/1) · [Code: sum](basic/recursion/sum_of_first_n.cpp)

**Dry run:** `print(3)` with the print **after** the call (backtracking)
```
print(3) → print(2) → print(1) → print(0) returns
                     prints 1
          prints 2
prints 3                 → 1 2 3
sum(3) = 3 + sum(2) = 3 + 2 + sum(1) = 3 + 2 + 1 + 0 = 6
```

#### 2.3.5 Reverse an Array
[Problem](https://www.geeksforgeeks.org/problems/reverse-an-array/1) · [Code](basic/recursion/reverse_an_array.cpp)

**Approaches**
1. Mine: save an element, recurse, and assign it on the way back up.
2. **Two pointers, recursively:** `swap(start, end)` then `solve(start+1, end-1)`. ✅

**Dry run:** `[1,2,3,4,5]`
```
s=0 e=4 → [5,2,3,4,1]
s=1 e=3 → [5,4,3,2,1]
s=2 e=2 → stop
```
**Complexity:** O(n).

### 2.4 Hashing

#### 2.4.1 Counting Frequencies
[Code](basic/hashing/counting_frequencies_of_array_elements.cpp)

**Approaches:** an array used as the hash (when the values are small) → `unordered_map`.

**Dry run:** `[10,5,10,15,10,5]`
```
map: 10 → 3, 5 → 2, 15 → 1
array-hash (values < 16):  idx  5  10  15
                           cnt  2   3   1
```

#### 2.4.2 Highest & Lowest Frequency Element
[Problem](https://www.naukri.com/code360/problems/k-most-occurrent-numbers_625382) · [Code](basic/hashing/find_the_highest_n_lowest_frequency_element.cpp)

**Approaches:** `map` → **`unordered_map`**, plus one pass tracking the highest and lowest frequency, with ties going to the smaller element.

**Dry run:** `[1,2,3,1,1,4]`
```
freq: 1→3, 2→1, 3→1, 4→1
highest = 1 (3 times); lowest: 2,3,4 tie at 1 → smallest = 2
→ [1, 2]
```
**Complexity:** O(n).

---

## 3. Sorting

*Branch `sorting`, merged 2025-06-02*

#### 3.1 Bubble Sort (iterative + recursive)
[Problem](https://www.geeksforgeeks.org/problems/bubble-sort/1) · [Iterative](sorting/iterative/bubble_sort.cpp) · [Recursive](sorting/recursive/bubble_sort.cpp)

**Intuition:** comparing neighbours and swapping makes the **largest** element "bubble" to the end of the unsorted part on each pass. The recursive version does one pass, then calls `bubbleSort(nums, size-1)`.

**Dry run:** `[5, 1, 4, 2]`
```
pass 1: [5,1,4,2] → [1,5,4,2] → [1,4,5,2] → [1,4,2,5]   ✔ 5 placed
pass 2: [1,4,2 | 5] → [1,4,2] → [1,2,4]                  ✔ 4 placed
pass 3: [1,2 | 4,5] → no swap                            → [1,2,4,5]
```
**Complexity:** O(n²), O(1). (A "no swaps this pass → stop" flag gives an O(n) best case.)

#### 3.2 Insertion Sort (iterative + recursive)
[Problem](https://www.geeksforgeeks.org/problems/insertion-sort/1) · [Iterative](sorting/iterative/insertion_sort.cpp) · [Recursive](sorting/recursive/insertion_sort.cpp)

**Intuition:** like sorting playing cards in your hand. Take the next card and slide it left until it fits in the sorted prefix.

**Dry run:** `[5, 1, 4, 2]`
```
[5 | 1 4 2]   take 1 → swap with 5        → [1 5 | 4 2]
[1 5 | 4 2]   take 4 → swap with 5        → [1 4 5 | 2]
[1 4 5 | 2]   take 2 → swap 5, swap 4     → [1 2 4 5]
```
**Complexity:** O(n²) worst, O(n) best (already sorted).

#### 3.3 Selection Sort
[Problem](https://www.naukri.com/code360/problems/selection-sort_981162) · [Code](sorting/iterative/selection_sort.cpp)

**Intuition:** **select** the minimum of the unsorted suffix and swap it into position `i`.

**Dry run:** `[5, 1, 4, 2]`
```
i=0: min of [5,1,4,2] = 1 → swap → [1 | 5,4,2]
i=1: min of [5,4,2]   = 2 → swap → [1,2 | 4,5]
i=2: min of [4,5]     = 4 → stays → [1,2,4,5]
```
**Complexity:** O(n²) always, O(1).

#### 3.4 Merge Sort
[Problem](https://www.geeksforgeeks.org/problems/merge-sort/1) · [Code](sorting/recursive/merge_sort.cpp)

**Intuition:** divide the array into halves until each part has one element, then **merge** pairs of sorted halves with two pointers and a temp array. This merge step comes back later in Count Inversions, Reverse Pairs and Sort List.

**Dry run:** `[4, 1, 3, 9, 7]`
```
                [4 1 3 9 7]
              /             \
         [4 1 3]            [9 7]
         /     \            /   \
      [4 1]    [3]        [9]   [7]
      /   \
    [4]   [1]
    ─────────── merge back up ───────────
      [1 4]    [3]        [7 9]
         [1 3 4]            [7 9]
               [1 3 4 7 9]

merge([1 3 4],[7 9]):  i→1 j→7 take 1 | take 3 | take 4 | left done → copy 7 9
```
**Complexity:** O(n log n) time, O(n) space.

#### 3.5 Quick Sort
[Problem](https://www.geeksforgeeks.org/problems/quick-sort/1) · [Code](sorting/recursive/quick_sort.cpp)

**Intuition:** pick a pivot (the first element) and **partition**: `i` moves right past elements ≤ pivot, `j` moves left past elements > pivot, and out-of-place pairs get swapped. When the pointers cross, swap the pivot into `j`. The pivot is now in its final position, so recurse on each side.

**Dry run:** `[4, 6, 2, 5, 7, 9, 1, 3]`, pivot = 4
```
 4  6  2  5  7  9  1  3
    i                 j     6>4 stop i, 3≤4 stop j → swap 6,3
 4  3  2  5  7  9  1  6
          i        j        5>4 stop i, 1≤4 stop j → swap 5,1
 4  3  2  1  7  9  5  6
          j  i              crossed → swap pivot with a[j]
 1  3  2 [4] 7  9  5  6     pivot fixed at index 3
 recurse [1 3 2] and [7 9 5 6]
```
**Complexity:** O(n log n) average, O(n²) worst (an already-sorted array with this pivot choice), O(log n) stack.

---

## 4. Arrays

*Branch `array`, merged 2026-03-05*

### 4.1 Easy

#### 4.1.1 Largest Element
[Problem](https://www.geeksforgeeks.org/problems/largest-element-in-array4009/1) · [Code](array/easy/largest_element.cpp)

**Approach:** one pass with a running max, starting from `INT_MIN`.

**Dry run:** `[3, 2, 1, 5, 2]` → max goes 3 → 3 → 3 → 5 → 5 = **5**.

**Complexity:** O(n).

#### 4.1.2 Second Largest Element
[Problem](https://www.geeksforgeeks.org/problems/second-largest3735/1) · [Code](array/easy/second_largest_element.cpp)

**Approaches**
1. Sort, then scan from the end for the first value ≠ max: O(n log n).
2. Two passes: find the max, then the max among values ≠ largest.
3. **One pass:** when a new largest arrives, **demote** the old largest to second. ✅

**Dry run:** `[12, 35, 1, 10, 34, 1]`
```
x    largest  second
12   12       -∞
35   35       12     ← demote 12
1    35       12
10   35       12
34   35       34     ← 34 > second && 34 ≠ largest
1    35       34     → 34
```
**Complexity:** O(n), O(1). Returns -1 if no second largest exists.

#### 4.1.3 Second Smallest Element
[Problem](https://www.geeksforgeeks.org/problems/find-the-smallest-and-second-smallest-element-in-an-array3226/1) · [Code](array/easy/second_smallest_element.cpp)

**Approaches:** the same three stages as Second Largest, mirrored with `INT_MAX`.

**Dry run:** `[2, 4, 3, 5, 6]`
```
x  small  second
2  2      ∞
4  2      4
3  2      3
5  2      3
6  2      3        → [2, 3]
```

#### 4.1.4 Check if Array is Sorted
[Problem](https://www.geeksforgeeks.org/problems/check-if-an-array-is-sorted0701/1) · [Code](array/easy/check_if_an_array_is_sorted.cpp)

**Approach:** any `a[i] > a[i+1]` means the array is not sorted.

**Dry run:** `[1,3,2]` → the pair 3 > 2 at i=1 → **false**.

#### 4.1.5 Remove Duplicates from Sorted Array
[Problem](https://leetcode.com/problems/remove-duplicates-from-sorted-array/) · [Code](array/easy/remove_duplicates_sorted_array.cpp)

**Approaches**
1. Copy the unique values into a temp array: O(n) space.
2. **Two pointers:** `i` is the last unique slot and `j` scans ahead. ✅

**Intuition:** because the array is sorted, duplicates sit next to each other. Whenever `nums[j]` differs from `nums[i]`, it's a new unique value, so write it to `++i`.

**Dry run:** `[0,0,1,1,1,2,2,3,3,4]`
```
i=0 [0]
j=2 (1≠0) → i=1, nums[1]=1   [0,1, ...]
j=5 (2≠1) → i=2, nums[2]=2   [0,1,2, ...]
j=7 (3≠2) → i=3              [0,1,2,3, ...]
j=9 (4≠3) → i=4              [0,1,2,3,4 | ...]   return 5
```
**Complexity:** O(n), O(1).

#### 4.1.6 Rotate Array by One
[Code](array/easy/rotate_array_by_one.cpp)

**Approach:** a chain of adjacent swaps from the back, `swap(a[i], a[i-1])` for i = n-1..1.

**Dry run:** `[1,2,3,4,5]`
```
[1,2,3,5,4] → [1,2,5,3,4] → [1,5,2,3,4] → [5,1,2,3,4]
```
(This moves the last element to the front. The comments in the file label the two directions the other way round.)

#### 4.1.7 Rotate Array by K
[Problem](https://leetcode.com/problems/rotate-array/) · [Code](array/easy/rotate_array_k_elements.cpp)

**Approaches**
1. Rotate by 1, k times: O(n·k).
2. A hashmap of displaced values.
3. Recursion that places each element on the way back up.
4. **Reversal algorithm.** ✅

**Intuition:** a right rotation by k moves the last k elements to the front. Reversing both parts and then the whole array achieves exactly that, in place.

**Dry run:** `[1,2,3,4,5,6,7]`, `k = 3`
```
original          1 2 3 4 | 5 6 7
reverse [0,n-k-1] 4 3 2 1 | 5 6 7
reverse [n-k,n-1] 4 3 2 1 | 7 6 5
reverse all       5 6 7 1 2 3 4   ✓
```
**Complexity:** O(n), O(1). Remember `k %= n`.

#### 4.1.8 Move Zeroes
[Problem](https://leetcode.com/problems/move-zeroes/) · [Code](array/easy/move_zeroes.cpp)

**Approaches**
1. Copy the non-zeros to a temp array, then fill the rest with zeros.
2. My two pointers: a scan with an inner while loop.
3. **Find the first zero `j`, then swap each later non-zero into `j++`.** ✅

**Intuition:** `j` always points at the leftmost zero. Swapping a non-zero there keeps the non-zeros in their original order.

**Dry run:** `[0,1,0,3,12]`
```
j=0 (first zero)
i=1: 1  → swap(1,0)  → [1,0,0,3,12]  j=1
i=2: 0  → skip
i=3: 3  → swap(3,1)  → [1,3,0,0,12]  j=2
i=4: 12 → swap(4,2)  → [1,3,12,0,0]  j=3
```
**Complexity:** O(n), O(1).

#### 4.1.9 Linear Search
[Code](array/easy/linear_search.cpp)

**Approach:** scan and return the first index that matches.

[Problem](https://www.naukri.com/code360/problems/linear-search_624470) · **Complexity:** O(n).

#### 4.1.10 Union of Two Sorted Arrays
[Problem](https://www.geeksforgeeks.org/problems/union-of-two-sorted-arrays-1587115621/1) · [Code](array/easy/union_of_two_sorted_array.cpp)

**Approach:** the merge step from merge sort, pushing a value only if it's greater than `ans.back()`.

**Intuition:** both arrays are sorted, so a duplicate would always equal the last pushed value.

**Dry run:** `a=[1,1,2,3]`, `b=[2,3,4]`
```
i→1  j→2 : push 1          ans=[1]
i→1        : 1 == back skip
i→2  j→2 : push 2 (a)      ans=[1,2]
i→3  j→2 : 2 == back skip
i→3  j→3 : push 3          ans=[1,2,3]
     j→3 : skip;  j→4 : push 4   → [1,2,3,4]
```
**Complexity:** O(n+m).

#### 4.1.11 Missing Number
[Problem](https://leetcode.com/problems/missing-number/) · [Code](array/easy/missing_number.cpp)

**Approaches**
1. Mine: `n(n+1)/2 − Σarr`.
2. **Striver's XOR:** `XOR(0..n) ^ XOR(arr)`. ✅ (No overflow risk.)

**Dry run:** `[3,0,1]`, n=3
```
XOR(0,1,2,3) = 0
XOR(3,0,1)   = 2
0 ^ 2 = 2  → missing 2
```
**Complexity:** O(n), O(1).

#### 4.1.12 Max Consecutive Ones
[Problem](https://leetcode.com/problems/max-consecutive-ones/) · [Code](array/easy/max_consecutive_ones.cpp)

**Approach:** keep a running counter that resets on 0, and take the max once more after the loop.

**Dry run:** `[1,1,0,1,1,1]` → current: 1,2,0,1,2,3 → **3**.

#### 4.1.13 Single Number
[Problem](https://leetcode.com/problems/single-number/) · [Code](array/easy/single_number.cpp)

**Approach:** XOR every element; pairs cancel. `[4,1,2,1,2]` → **4**.

#### 4.1.14 Longest Subarray with Sum K (positives only)
[Problem](https://www.naukri.com/code360/problems/longest-subarray-with-sum-k_6682399) · [Code](<array/easy/longest_sub_array_with_given_sum_k(positive only).cpp>)

**Approaches**
1. Three nested loops: O(n³).
2. Prefix sum + hashmap: O(n), O(n).
3. **Sliding window:** O(n), O(1). ✅

**Intuition:** with only positive numbers, extending the window can only increase the sum and shrinking it can only decrease it, so a single window that grows on the right and shrinks on the left works.

**Dry run:** `[2,3,5,1,9]`, `k = 10`
```
i  add  window        sum   action
0  2    [2]           2
1  3    [2 3]         5
2  5    [2 3 5]       10    = k → len 3 ★
3  1    [2 3 5 1]     11    > k → drop 2 → [3 5 1] = 9
4  9    [3 5 1 9]     18    drop 3 → 15, drop 5 → [1 9] = 10 → len 2
answer 3
```

#### 4.1.15 Longest Subarray with Sum K (positives + negatives)
[Problem](https://www.geeksforgeeks.org/problems/longest-sub-array-with-sum-k0809/1) · [Code](<array/easy/longest_sub_array_with_given_sum_k(positive + negative).cpp>)

**Approach:** prefix sum plus a hashmap from each sum to its **first** index.

**Intuition:** if `prefix[i] − k` was seen at index `j`, then `(j, i]` sums to k. Keeping the first index gives the longest such subarray. The sliding window fails here because negative numbers break the monotonic sum.
```
prefix:   |----- prefix[j] -----|------ k ------|
          0                     j               i
```
**Dry run:** `[10,5,2,7,1,-10]`, `k = 15`
```
i  sum  map(first idx)     check
0  10   {10:0}
1  15   {15:1}             sum==k → len 2
2  17   {17:2}             2? no
3  24   {24:3}             9? no
4  25   {25:4}             10 at 0 → len 4
5  15   (keep 15:1)        sum==k → len 6 ★
```
**Complexity:** O(n), O(n).

### 4.2 Medium

#### 4.2.1 Two Sum
[Problem](https://leetcode.com/problems/two-sum/) · [Code](array/medium/two_sum.cpp)

**Approach:** a hashmap from value to index. Check for `target − x` before inserting `x`.

**Dry run:** `[2,7,11,15]`, `target = 9`
```
x=2: need 7, map={}        → insert 2:0
x=7: need 2, map={2:0} ✓   → [0, 1]
```
**Complexity:** O(n).

#### 4.2.2 Sort Colors (Dutch National Flag)
[Problem](https://leetcode.com/problems/sort-colors/) · [Code](array/medium/sort_colors.cpp)

**Approaches**
1. Count the 0s, 1s and 2s, then overwrite: two passes.
2. **DNF, three pointers, one pass.** ✅

**Intuition**
```
[ 0 0 0 | 1 1 1 | ? ? ? ? | 2 2 2 ]
  0..low-1  low..mid-1  mid..high  high+1..n-1
```
- On 0: swap with `low`, then advance both `low` and `mid`.
- On 1: `mid++`.
- On 2: swap with `high`, then `high--`. Don't move `mid`, because the value swapped in hasn't been checked yet.

**Dry run:** `[2,0,2,1,1,0]`
```
l m h
0 0 5  a[m]=2 → swap(m,h) → [0,0,2,1,1,2] h=4
0 0 4  a[m]=0 → swap(l,m) → l=1 m=1
1 1 4  a[m]=0 → swap      → l=2 m=2
2 2 4  a[m]=2 → swap(m,h) → [0,0,1,1,2,2] h=3
2 2 3  a[m]=1 → m=3
2 3 3  a[m]=1 → m=4 > h stop   → [0,0,1,1,2,2]
```
**Complexity:** O(n), O(1).

#### 4.2.3 Majority Element (> n/2)
[Problem](https://leetcode.com/problems/majority-element/) · [Code](array/medium/majority_elements.cpp)

**Approaches**
1. Hashmap of counts.
2. **Moore's Voting.** ✅

**Intuition:** pair each majority element against a different element so they cancel out. Because the majority has more than n/2 copies, it is still standing at the end.

**Dry run:** `[2,2,1,1,1,2,2]`
```
x  cand  count
2  2     1
2  2     2
1  2     1
1  2     0
1  1     1    ← count was 0, new candidate
2  1     0
2  2     1    → 2
```
**Complexity:** O(n), O(1).

#### 4.2.4 Maximum Subarray (Kadane)
[Problem](https://leetcode.com/problems/maximum-subarray/) · [Code](array/medium/maximum_subarray.cpp)

**Approaches**
1. Brute force over all subarrays: O(n²).
2. **Kadane's algorithm.** ✅ (There's also a variant that prints the subarray.)

**Intuition:** a negative running sum can only drag down whatever comes after it, so throw it away (reset to 0). To print the subarray, record `start` when you reset and `end` whenever the max updates.

**Dry run:** `[-2,1,-3,4,-1,2,1,-5,4]`
```
x    sum (after reset+add)  max
-2   -2                     -2
1    1                      1
-3   -2                     1
4    4   (reset −2 → 0)     4    ← start=3
-1   3                      4
2    5                      5
1    6                      6    ← end=6  → [4,-1,2,1]
-5   1                      6
4    5                      6    → 6
```
**Complexity:** O(n).

#### 4.2.5 Best Time to Buy & Sell Stock
[Problem](https://leetcode.com/problems/best-time-to-buy-and-sell-stock/) · [Code](array/medium/best_time_to_buy_n_sell_stock.cpp)

**Approach:** track the minimum price so far. If you sell today, the best buy was that minimum.

**Dry run:** `[7,1,5,3,6,4]`
```
price  min  profit  best
7      7    0       0
1      1    0       0
5      1    4       4
3      1    2       4
6      1    5       5
4      1    3       5
```

#### 4.2.6 Rearrange Array Elements by Sign (equal counts)
[Problem](https://leetcode.com/problems/rearrange-array-elements-by-sign/) · [Code](array/medium/rearrange_array_elements_by_sign.cpp)

**Approaches**
1. Two scanning pointers that push alternately.
2. **Write positives at indices 0,2,4… and negatives at 1,3,5….** ✅

**Dry run:** `[3,1,-2,-5,2,-4]`
```
idx:   0   1   2   3   4   5
      +3  -2  +1  -5  +2  -4
```

#### 4.2.7 Alternate Positive / Negative (unequal counts)
[Problem](https://www.geeksforgeeks.org/problems/array-of-alternate-ve-and-ve-nos1401/1) · [Code](array/medium/iterative_positive_negative.cpp)

**Approaches**
1. Mine: index arithmetic in a single pass.
2. **Split into `pos[]` and `neg[]`, interleave `min(p, n)` pairs, then append the leftovers.** ✅

**Dry run:** `[9,4,-2,-1,5,0,-5,-3,2]`
```
pos = [9,4,5,0,2]   neg = [-2,-1,-5,-3]
interleave 4 pairs: 9 -2 4 -1 5 -5 0 -3
leftover pos:       2
→ [9,-2,4,-1,5,-5,0,-3,2]
```
**Complexity:** O(n), O(n).

#### 4.2.8 Next Permutation
[Problem](https://leetcode.com/problems/next-permutation/) · [Code](array/medium/next_permutation.cpp)

**Approach (3 steps)**
1. From the right, find the **breakpoint**: the first `i` with `a[i] < a[i+1]`. If there is none, the array is the last permutation, so reverse everything.
2. From the right, find the first element greater than `a[i]` and swap them.
3. Reverse the suffix after `i` (it was descending) so it becomes the smallest arrangement.

**Dry run:** `[1,3,5,4,2]`
```
1 3 5 4 2
  ↑            breakpoint i=1 (3 < 5); suffix 5 4 2 is descending
        ↑      rightmost > 3 is 4 → swap → 1 4 5 3 2
    └───┘      reverse suffix 5 3 2 → 2 3 5
→ 1 4 2 3 5
```
**Complexity:** O(n).

#### 4.2.9 Leaders in an Array
[Problem](https://www.geeksforgeeks.org/problems/leaders-in-an-array-1587115620/1) · [Code](array/medium/leaders_in_an_array.cpp)

**Approach:** scan from the right with a running max. An element is a leader if it is ≥ that max. Reverse the answer at the end.

**Dry run:** `[16,17,4,3,5,2]`
```
←  2 (max -∞) leader, max=2
←  5 ≥ 2  leader, max=5
←  3, 4 < 5
← 17 ≥ 5  leader
← 16 < 17           → [17,5,2]
```

#### 4.2.10 Longest Consecutive Sequence
[Problem](https://leetcode.com/problems/longest-consecutive-sequence/) · [Code](array/medium/longest_consecutive_sequence.cpp)

**Approaches**
1. Brute force: for each element, keep searching for x+1.
2. **Hash set: only start counting from the start of a sequence.** ✅

**Intuition:** `x` starts a sequence only if `x−1` is not in the set. Counting only from starts means each element is visited at most twice, so the whole thing is O(n).

**Dry run:** `[100,4,200,1,3,2]`
```
set = {100,4,200,1,3,2}
100: 99 ∉ → count 100 → len 1
4  : 3 ∈  → skip (not a start)
200: start → len 1
1  : 0 ∉  → 1→2→3→4 → len 4 ★
```
**Complexity:** O(n).

#### 4.2.11 Set Matrix Zeroes
[Problem](https://leetcode.com/problems/set-matrix-zeroes/) · [Code](array/medium/set_matrix_zeroes.cpp)

**Approaches**
1. Mine: store every zero's coordinates.
2. Striver's better: `row[]` and `col[]` marker arrays (O(m+n) space).
3. **Use row 0 and column 0 as the markers, plus a `col0` flag.** ✅

**Intuition:** the first row and column become the marker arrays. `matrix[0][0]` belongs to both, so column 0 gets its own variable `col0`. Fill from the bottom-right back to the top-left so the markers aren't overwritten before they're read.

**Dry run**
```
input          markers after pass 1        result
1 1 1          1 [0] 1    ← col 1 marked   1 0 1
1 0 1          [0] 0 1    ← row 1 marked   0 0 0
1 1 1          1  1  1                     1 0 1
```
**Complexity:** O(mn), O(1).

#### 4.2.12 Rotate Image (90° clockwise)
[Problem](https://leetcode.com/problems/rotate-image/) · [Code](array/medium/rotate_image.cpp)

**Approach:** transpose the matrix, then reverse each row.

**Dry run**
```
1 2 3   transpose   1 4 7   reverse rows   7 4 1
4 5 6   ────────►   2 5 8   ───────────►   8 5 2
7 8 9               3 6 9                  9 6 3
```
**Complexity:** O(n²), in place.

#### 4.2.13 Spiral Matrix
[Problem](https://leetcode.com/problems/spiral-matrix/) · [Code](array/medium/sprial_matrix.cpp)

**Approaches**
1. **Mine:** 4 boundaries plus an `ans.size() < total` guard. ✅
2. Striver's: 4 boundaries plus `top ≤ bottom` / `left ≤ right` checks before the two reverse passes.

**Intuition:** go top → right → bottom → left, shrinking that boundary after each side. The guard stops a single leftover row or column from being added twice.

**Dry run:** 3×4
```
 1 → 2 → 3 → 4
               ↓
 5 → 6 → 7     8
 ↑             ↓
 9 ← 10 ← 11 ← 12
→ 1 2 3 4 8 12 11 10 9 5 6 7
```
**Complexity:** O(mn).

#### 4.2.14 Subarray Sum Equals K (count)
[Problem](https://leetcode.com/problems/subarray-sum-equals-k/) · [Code](array/medium/subarray_sum_equals_k.cpp)

**Approaches**
1. Brute force: O(n²).
2. **Prefix sum + frequency map, with `map[0] = 1`.** ✅

**Intuition:** each earlier prefix equal to `prefix − k` marks the start of one subarray that sums to k. Seeding `map[0] = 1` counts subarrays that start at index 0.

**Dry run:** `[1,2,3]`, `k = 3`
```
x  prefix  need(prefix-k)  map before      count
1  1       -2              {0:1}           0
2  3        0              {0:1,1:1}       1   ([1,2])
3  6        3              {0:1,1:1,3:1}   2   ([3])
```
**Complexity:** O(n).

### 4.3 Hard

#### 4.3.1 Pascal's Triangle
[Problem](https://leetcode.com/problems/pascals-triangle/) · [Code](array/hard/pascal_triangle.cpp)

**Three variants**
1. **Generate the triangle:** `row[j] = prev[j-1] + prev[j]`.
2. **A single element** `(r, c)` = `rCc` = `r(r-1)…/c!` (`find_element`).
3. **A single row in O(n):** `ans[i] = ans[i-1] · (r−i) / i`, as a running product.

**Dry run**
```
        1
       1 1
      1 2 1
     1 3 3 1
    1 4 6 4 1      element(4,2) = 4·3 / 2·1 = 6
generate_row(5): 1 → 1·4/1=4 → 4·3/2=6 → 6·2/3=4 → 1
```
**Complexity:** O(n²) for the triangle, O(n) for a row.

#### 4.3.2 Majority Element II (> n/3)
[Problem](https://leetcode.com/problems/majority-element-ii/) · [Code](array/hard/majority_element_2.cpp)

**Approaches**
1. Hashmap, stopping once 2 answers are found.
2. **Extended Moore's Voting with 2 candidates**, then a verification pass. ✅

**Intuition:** at most 2 elements can appear more than n/3 times. Keep 2 candidates. Never assign candidate 1 to a value that is already candidate 2, and vice versa. A value matching neither candidate cancels one vote from each.

**Dry run:** `[1,1,1,3,3,2,2,2]` (needs ≥ 3)
```
x  e1 c1  e2 c2
1  1  1   -  0
1  1  2
1  1  3
3  1  3   3  1
3  1  3   3  2
2  1  2   3  1   ← cancel both
2  1  1   3  0
2  1  1   2  1   ← c2 was 0
verify: count(1)=3 ✓, count(2)=3 ✓ → [1,2]
```
**Complexity:** O(n), O(1).

#### 4.3.3 3Sum
[Problem](https://leetcode.com/problems/3sum/) · [Code](array/hard/3sum.cpp)

**Approaches**
1. Three loops plus a set of sorted triplets: O(n³).
2. For each `i`, a hash set for the third element: O(n²) time, O(n) space.
3. **Sort, fix `i`, then two pointers on the rest.** ✅

**Intuition:** sorting enables both the two pointers and the duplicate skipping. Skip `nums[i] == nums[i-1]`, and after each hit move `j` and `k` past equal values.

**Dry run:** `[-1,0,1,2,-1,-4]` → sorted `[-4,-1,-1,0,1,2]`
```
i=-4: j/k never reach 0
i=-1: j=-1 k=2  → sum 0 ✓ [-1,-1,2]  move both
      j=0  k=1  → sum 0 ✓ [-1,0,1]
i=-1 (dup) skip
i=0 : 0+1+2 > 0 → k-- … done
→ [[-1,-1,2], [-1,0,1]]
```
**Complexity:** O(n²).

#### 4.3.4 4Sum
[Problem](https://leetcode.com/problems/4sum/) · [Code](array/hard/4sum.cpp)

**Approaches:** O(n⁴) → hash set, O(n³) → **sort, fix `i` and `j`, then two pointers.** ✅ Use a `long long` sum and skip duplicates at all four levels.

**Dry run:** `[1,0,-1,0,-2,2]`, `t = 0` → sorted `[-2,-1,0,0,1,2]`
```
i=-2 j=-1 → k,l find 1+2   → [-2,-1,1,2]
i=-2 j=0  → k,l find 0+2   → [-2,0,0,2]
i=-1 j=0  → k,l find 0+1   → [-1,0,0,1]
```
**Complexity:** O(n³).

#### 4.3.5 Largest Subarray with Sum 0
[Problem](https://www.naukri.com/code360/problems/longest-subset-zero-sum_920321) · [Code](array/hard/largest_subarry_with_sum_0.cpp)

**Approach:** prefix sum plus a map of first indices. If the same prefix sum appears twice, everything in between sums to 0.

**Dry run:** `[15,-2,2,-8,1,7,10,23]`
```
i:      0   1   2   3   4   5   6   7
prefix: 15  13  15  7   8   15  25  48
        ↑       ↑               (15 again at 2 → len 2)
        ↑                   ↑   (15 again at 5 → len 5) ★
```
**Complexity:** O(n).

#### 4.3.6 Count Subarrays with XOR K
[Problem](https://www.geeksforgeeks.org/problems/count-subarray-with-given-xor/1) · [Code](array/hard/count_subarrays_with_given_xor_k.cpp)

**Approaches**
1. Brute force: O(n²).
2. Mine: prefix XOR + map, with a special case for `xr == k`.
3. **Striver's: seed `map[0] = 1`, which removes the special case.** ✅

**Intuition:** if `xr` is the prefix XOR up to `i` and an earlier prefix equals `x`, the subarray between them has XOR `xr ^ x`. You want that to be `k`, so look up `x = xr ^ k`.

**Dry run:** `[4,2,2,6,4]`, `k = 6`
```
x  xr  need = xr^6   map before         count
4  4   2             {0:1}              0
2  6   0             {0:1,4:1}          1
2  4   2             {0:1,4:1,6:1}      1
6  2   4             {…,4:2}            3
4  6   0             {…,2:1}            4
```
**Complexity:** O(n).

#### 4.3.7 Permutations
[Problem](https://leetcode.com/problems/permutations/) · [Code](array/hard/permutation.cpp)

**Approaches**
1. Build `ds` with a "used" map and backtrack.
2. **Swap-based:** swap `nums[index]` with each `nums[i ≥ index]`, recurse on `index+1`, then swap back. ✅

**Dry run:** `[1,2,3]`
```
                     [1,2,3] idx0
          /              |              \
   swap(0,0)        swap(0,1)        swap(0,2)
   [1,2,3]          [2,1,3]          [3,2,1]
   /     \          /     \          /     \
[1,2,3][1,3,2]  [2,1,3][2,3,1]  [3,2,1][3,1,2]
```
**Complexity:** O(n!·n).

#### 4.3.8 Merge Intervals
[Problem](https://leetcode.com/problems/merge-intervals/) · [Code](array/hard/merge_intervals.cpp)

**Approaches**
1. For each interval, scan forward to extend it.
2. **Sort, then one pass:** if `start ≤ last.end`, extend `last.end`; otherwise push a new interval. ✅

**Dry run:** `[[1,3],[2,6],[8,10],[15,18]]`
```
1━━━3
  2━━━━6          → overlaps → [1,6]
          8━━10   → new
                 15━━18 → new
→ [[1,6],[8,10],[15,18]]
```
**Complexity:** O(n log n).

#### 4.3.9 Merge Sorted Array (in place)
[Problem](https://leetcode.com/problems/merge-sorted-array/) · [Code](array/hard/merge_sorted_array.cpp)

**Approaches:** an extra array → **three pointers from the back.** ✅

**Intuition:** `nums1` has empty space at its end. Filling from the back with the larger value never overwrites an unread element. Stop once `nums2` is used up.

**Dry run:** `nums1=[1,2,3,0,0,0]`, `nums2=[2,5,6]`
```
i=2(3) j=2(6) k=5 → 6   [1,2,3,0,0,6]
i=2(3) j=1(5) k=4 → 5   [1,2,3,0,5,6]
i=2(3) j=0(2) k=3 → 3   [1,2,3,3,5,6]
i=1(2) j=0(2) k=2 → 2 (from nums2, since not >)  [1,2,2,3,5,6]
j<0 stop
```
**Complexity:** O(m+n), O(1).

#### 4.3.10 Missing & Repeating Numbers
[Problem](https://www.naukri.com/code360/problems/missing-and-repeating-numbers_873366) · [Code](array/hard/missing_and_repeating_numbers.cpp)

**Approaches**
1. Count each value 1..n: O(n²).
2. A hash array of counts: O(n) space.
3. **Math:** sum and sum of squares.
4. **XOR** (final). ✅

**Dry run:** `[3,1,2,5,3]`, n=5 (repeating x=3, missing y=4)
```
MATH
S  - Sn  = 14 - 15 = -1        → x - y = -1
S² - Sn² = 48 - 55 = -7        → x² - y² = -7 → x + y = 7
→ x = 3, y = 4

XOR
XOR(arr) ^ XOR(1..5) = 6 ^ 1 = 7 = 3 ^ 4      (= x ^ y)
rightmost set bit of 7 = 001
bit set   : arr{3,1,5,3}  nums{1,3,5} → 3
bit clear : arr{2}        nums{2,4}   → 4
4 is not in arr → missing 4, repeating 3
```
**Complexity:** O(n), O(1).

#### 4.3.11 Count Inversions
[Problem](https://www.naukri.com/code360/problems/number-of-inversions_6840276) · [Code](array/hard/number_of_inversions.cpp)

**Approaches:** brute force O(n²) → **count during merge sort.** ✅

**Intuition:** when merging two sorted halves, if `left[i] > right[j]`, then **every** element from `left[i]` to the end of the left half is also bigger than `right[j]`. Add `mid − i + 1` in one go.

**Dry run:** `[5,3,2,4,1]`
```
[5]|[3]        → 5>3            +1
[3,5]|[2]      → 2 < 3 and 5    +2
[4]|[1]        → 4>1            +1
[2,3,5]|[1,4]:
   1 < left[0]=2 → all 3 left elems > 1   +3
   take 2, 3
   4 < 5 → 1 remaining left elem          +1
total = 1+2+1+3+1 = 8
```
**Complexity:** O(n log n).

#### 4.3.12 Reverse Pairs
[Problem](https://leetcode.com/problems/reverse-pairs/) · [Code](array/hard/reverse_pairs.cpp)

**Approaches:** brute force O(n²) → **merge sort with a separate counting pass before each merge.** ✅

**Intuition:** the pair condition is `a[i] > 2·a[j]`, but merging moves its pointers by `a[i] ≤ a[j]`. Counting inside merge would miss pairs. Your example: left `[3,4,5]`, right `[1,2]` — merge moves past 2 before checking it against 4 and 5. So count first in a separate pass: both halves are sorted, so the `right` pointer only ever moves forward.

**Dry run:** `[1,3,2,3,1]`
```
[1,3]|[2]   : 1>4? 3>4? → 0
[3]|[1]     : 3>2 ✓    → +1
[1,2,3]|[1,3]:
   i=1: 1>2? no              +0
   i=2: 2>2? no              +0
   i=3: 3>2 ✓ right→3: 3>6 ✗ +1 (right moved 1)
total = 2       (cast to long long for 2·a[j])
```
**Complexity:** O(n log n).

#### 4.3.13 Maximum Product Subarray
[Problem](https://leetcode.com/problems/maximum-product-subarray/) · [Code](array/hard/maximum_product_subarray.cpp)

**Approaches:** brute force O(n²) → **max over prefix and suffix products.** ✅

**Intuition:** with an even number of negatives, the whole segment is the answer. With an odd number, you must drop one negative, so the answer is a prefix or a suffix. A zero splits the array, so reset the product to 1 after one.

**Dry run:** `[2,3,-2,4]`
```
i   prefix        suffix (from right)
0   2             4
1   6  ★          -8
2   -12           -24
3   -48           -48         → max = 6
```
**Complexity:** O(n).

---

## 5. Binary Search

*Branch `binary_search`, merged 2026-05-07*

> **My template**
> ```
> low = 0, high = n-1
> while (low <= high):
>     mid = low + (high - low) / 2        // no overflow
>     if mid is "good": ans = mid; shrink toward a better answer
>     else: move the other way
> on exit: low = first "good" index, high = last "bad" index
> ```

### 5.1 Binary Search on 1D Arrays

#### 5.1.1 Binary Search
[Problem](https://leetcode.com/problems/binary-search/) · [Code](binary_search/1_dimensional/binary_search.cpp)

**Approaches:** iterative → recursive `search(nums, target, low, high)`.

**Dry run:** `[-1,0,3,5,9,12]`, target 9
```
 -1  0  3  5  9  12
  L     M        H     3 < 9 → L = M+1
           L  M  H     9 == 9 → return 4
```
**Complexity:** O(log n).

#### 5.1.2 Lower Bound
[Problem](https://www.naukri.com/code360/problems/lower-bound_8165382) · [Code](binary_search/1_dimensional/implement_lower_bound.cpp)

**Approaches**
1. Mine: binary search, then walk left over duplicates (O(n) worst case).
2. **`arr[mid] ≥ x → ans = mid, high = mid−1`.** ✅

**Intuition:** the lower bound is the **first index with `arr[i] ≥ x`**. Every time you find a candidate, record it and keep looking left for an earlier one. The default answer is `n`.

**Dry run:** `[1,2,2,3]`, x = 2
```
L=0 H=3 M=1 (2≥2) ans=1 H=0
L=0 H=0 M=0 (1<2)       L=1   → 1
```

#### 5.1.3 Upper Bound
[Problem](https://www.naukri.com/code360/problems/implement-upper-bound_8165383) · [Code](binary_search/1_dimensional/implement_upper_bound.cpp)

**Approach:** the same template with `arr[mid] > x` (the first index with a value strictly greater than x).

**Dry run:** `[1,2,2,3]`, x = 2
```
M=1 (2>2 ✗) L=2 | M=2 (✗) L=3 | M=3 (3>2) ans=3 H=2   → 3
```

#### 5.1.4 Search Insert Position
[Problem](https://leetcode.com/problems/search-insert-position/) · [Code](binary_search/1_dimensional/search_insert_position.cpp)

**Approach:** this is exactly the lower bound. `[1,3,5,6]`: target 2 → **1**, target 7 → **4**.

#### 5.1.5 Floor & Ceil in Sorted Array
[Problem](https://www.codechef.com/practice/course/binary-search/INTBINS01/problems/FLOORCEIL) · [Code](binary_search/1_dimensional/floor_and_ceil_in_sorted_array.cpp)

**Approaches**
1. Mine: derive both from the lower bound, with edge cases.
2. **Striver's: two modified binary searches.** ✅

**Intuition:** floor = the largest value ≤ x, so on `≤` record it and go **right**. Ceil = the smallest value ≥ x, so on `≥` record it and go **left**.

**Dry run:** `[3,4,4,7,8,10]`, x = 5
```
floor: M=2(4≤5) ans=4 →  | M=4(8) ← | M=3(7) ←    → 4
ceil : M=2(4)  →         | M=4(8≥5) ans=8 ← | M=3(7≥5) ans=7 ←  → 7
```

#### 5.1.6 Count Occurrences in Sorted Array
[Problem](https://takeuforward.org/data-structure/count-occurrences-in-sorted-array) · [Code](binary_search/1_dimensional/count_occurrences_in_sorted_array.cpp)

**Approach:** `last − first + 1`, using two binary searches.

**Dry run:** `[2,2,3,3,3,3,4]`, k=3 → first = 2, last = 5 → **4**.

⚠️ **Edge case (fixed):** if k is **not present**, both searches return −1 and `(−1) − (−1) + 1 = 1`. Return 0 when `first == −1`.
```
[1,4,5], k=8 → first=-1, last=-1 → must be 0, not 1
```

#### 5.1.7 First and Last Position of Element
[Problem](https://leetcode.com/problems/find-first-and-last-position-of-element-in-sorted-array/) · [Code](binary_search/1_dimensional/find_first_and_last_position_of_element_in_sorted_array.cpp)

**Approach:** on a match, record it, then keep searching **left** (for the first) or **right** (for the last).

**Dry run:** `[5,7,7,8,8,10]`, 8
```
first: M=2(7<8) L=3 | M=4(8) ans=4 H=3 | M=3(8) ans=3 H=2  → 3
last : M=2 L=3 | M=4(8) ans=4 L=5 | M=5(10) H=4            → 4
→ [3, 4]
```

#### 5.1.8 Search in Rotated Sorted Array
[Problem](https://leetcode.com/problems/search-in-rotated-sorted-array/) · [Code](binary_search/1_dimensional/search_in_rotated_sorted_array.cpp)

**Intuition:** at every mid, **at least one half is sorted**. If `a[low] ≤ a[mid]`, the left half is sorted: check whether the target lies inside that range, and if not, go right. Otherwise mirror the logic for the right half.

**Dry run:** `[4,5,6,7,0,1,2]`, target 0
```
 4  5  6  7  0  1  2
 L        M        H    left [4..7] sorted, 0 ∉ → L=4
             L  M  H    left [0..1] sorted, 0 ∈ → H=4
             LMH        a[4]=0 ✓ → 4
```
**Complexity:** O(log n).

#### 5.1.9 Search in Rotated Sorted Array II (with duplicates)
[Problem](https://leetcode.com/problems/search-in-rotated-sorted-array-ii/) · [Code](binary_search/1_dimensional/search_in_rotated_sorted_array_ii.cpp)

**Intuition:** the same as above, but if `a[low] == a[mid] == a[high]` you can't tell which half is sorted, so do `low++, high--` and continue.

**Dry run:** `[3,1,2,3,3,3,3]`, target 2
```
L=0 M=3 H=6 : 3==3==3 → L=1 H=5
L=1 M=3 H=5 : left [1..3] sorted, 2 ∈ → H=2
L=1 M=1 H=2 : left [1..1] sorted, 2 ∉ → L=2
M=2 → 2 ✓
```
**Complexity:** O(log n) average, O(n) worst.

#### 5.1.10 Find Rotation Count
[Problem](https://www.naukri.com/code360/problems/rotation_7449070) · [Code](binary_search/1_dimensional/find_rotations.cpp)

**Approaches**
1. Mine: compare with `arr[0]`.
2. **Compare `arr[mid]` with `arr[high]`.** ✅

**Intuition:** the rotation count equals the **index of the minimum**. If `a[mid] > a[high]`, the drop (and the min) is to the right, so `low = mid+1`. Otherwise mid could be the min, so `high = mid`.

**Dry run:** `[4,5,6,7,0,1,2]`
```
L=0 H=6 M=3: 7>2 → L=4
L=4 H=6 M=5: 1>2? no → H=5
L=4 H=5 M=4: 0>1? no → H=4   → L == H = 4 rotations
```
⚠️ **Edge case (fixed):** the loop ends with `low == high` at the minimum, so remember `return low;` after it. Without it the function falls off the end (undefined behaviour).

#### 5.1.11 Minimum in Rotated Sorted Array
[Problem](https://leetcode.com/problems/find-minimum-in-rotated-sorted-array/) · [Code](binary_search/1_dimensional/minimum_in_rotated_sorted_array.cpp)

**Intuition:** if `[low..high]` is already sorted, `a[low]` is its min, so you're done. Otherwise, take the smallest value of the sorted half (its first element) into `ans` and discard that half.

**Dry run:** `[4,5,6,7,0,1,2]`
```
L=0 H=6: not sorted; M=3, left sorted → ans=min(4) → L=4
L=4 H=6: a[4]=0 ≤ a[6]=2 sorted → return min(0, 4) = 0
```

#### 5.1.12 Single Element in a Sorted Array
[Problem](https://leetcode.com/problems/single-element-in-a-sorted-array/) · [Code](binary_search/1_dimensional/single_element_in_a_sorted_array.cpp)

**Intuition:** before the single element, every pair starts at an **even** index. After it, pairs start at **odd** indices. Handle the first and last elements first so `mid±1` is always valid.
```
idx :  0 1 | 2 3 | 4 | 5 6 | 7 8
val :  1 1 | 2 2 | 3 | 4 4 | 8 8
pairs (even,odd)     ★     pairs (odd,even)
```
**Rule:** if `(mid even && a[mid]==a[mid+1]) || (mid odd && a[mid]==a[mid-1])`, you're left of the answer, so go right. Otherwise go left.

**Dry run:** `[1,1,2,3,3,4,4,8,8]`
```
L=1 H=7 M=4 (3): 3≠4 but 3==a[3] → not single; even & a[4]≠a[5] → go left H=3
L=1 H=3 M=2 (2): 2≠a[1]=1 and 2≠a[3]=3 → answer 2
```
**Complexity:** O(log n).

#### 5.1.13 Find Peak Element
[Problem](https://leetcode.com/problems/find-peak-element/) · [Code](binary_search/1_dimensional/find_peak_element.cpp)

**Intuition:** if `a[mid] < a[mid+1]`, you're on an **uphill** and a peak must exist to the right. Otherwise go left. Check both ends first.
```
                ■
             ■  ■
             ■  ■  ■
          ■  ■  ■  ■
    ■     ■  ■  ■  ■
 ■  ■  ■  ■  ■  ■  ■
 1  2  1  3  5  6  4      peak at index 5 (also index 1)
```
**Dry run:** `[1,2,1,3,5,6,4]`
```
L=1 H=5 M=3 (3): 3<5 uphill → L=4
L=4 H=5 M=4 (5): 5<6 uphill → L=5
M=5 (6): 6>5 and 6>4 → peak 5
```

### 5.2 Binary Search on Answers

> **Pattern:** the answer lives in a range `[lo, hi]`, and some predicate `isValid(x)` is monotonic:
> ```
> x:        lo  .  .  .  .  .  .  hi
> valid?    ✗   ✗   ✗   ✓   ✓   ✓   ✓       → find the first ✓ (return low)
> ```
> For "maximise the minimum" problems it is flipped (✓✓✓✗✗), so return `high`.

#### 5.2.1 Sqrt(x)
[Problem](https://leetcode.com/problems/sqrtx/) · [Code](binary_search/answers/finding_sqrt.cpp)

**Approach:** binary search on `[0, x]`, valid when `mid*mid ≤ x` (use `long long`). Return `high`.

**Dry run:** `x = 28`
```
M=14 196>28 H=13 | M=6 36>28 H=5 | M=2 4≤ L=3 | M=4 16≤ L=5 | M=5 25≤ L=6
L>H → high = 5
```

#### 5.2.2 Nth Root of M
[Problem](https://www.naukri.com/code360/problems/nth-root-of-m_1062679) · [Code](binary_search/answers/find_nth_root_of_m.cpp)

**Approach:** binary search on `[0, m]`, computing `mid^n` in a `double` (to survive overflow). Return mid on an exact match, else −1.

**Dry run:** n=3, m=27
```
M=13 → 2197 > 27 H=12 | M=6 → 216 H=5 | M=2 → 8 L=3 | M=4 → 64 H=3 | M=3 → 27 ✓
```

#### 5.2.3 Koko Eating Bananas
[Problem](https://leetcode.com/problems/koko-eating-bananas/) · [Code](binary_search/answers/koko_eating_bananas.cpp)

**Approach:** speed ∈ `[1, max(piles)]`, valid when `Σ ceil(pile/speed) ≤ h`.

**Dry run:** piles `[3,6,7,11]`, h = 8
```
speed  hours                ≤8?
6      1+1+2+2 = 6           ✓ H=5
3      1+2+3+4 = 10          ✗ L=4
4      1+2+2+3 = 8           ✓ H=3      → 4
```
Integer ceil: `(p + s − 1) / s`.

#### 5.2.4 Minimum Days to Make M Bouquets
[Problem](https://leetcode.com/problems/minimum-number-of-days-to-make-m-bouquets/) · [Code](binary_search/answers/minimum_number_of_days_to_make_m_bouquets.cpp)

**Approach:** days ∈ `[1, max(bloomDay)]`. Valid when the number of bouquets of k **adjacent** bloomed flowers is ≥ m. If `m·k > n`, return −1.

**Dry run:** `[1,10,3,10,2]`, m=3, k=1
```
day 5: bloomed  ✓ ✗ ✓ ✗ ✓ → 3 bouquets ✓ H=4
day 2: bloomed  ✓ ✗ ✗ ✗ ✓ → 2        ✗ L=3
day 3:          ✓ ✗ ✓ ✗ ✓ → 3        ✓ H=2   → 3
```

#### 5.2.5 Smallest Divisor Given a Threshold
[Problem](https://leetcode.com/problems/find-the-smallest-divisor-given-a-threshold/) · [Code](binary_search/answers/find_the_smallest_divisor_given_a_threshold.cpp)

**Approach:** d ∈ `[1, max]`, valid when `Σ ceil(x/d) ≤ threshold`.

**Dry run:** `[1,2,5,9]`, threshold 6
```
d=5: 1+1+1+2=5 ✓ H=4 | d=2: 1+1+3+5=10 ✗ L=3 | d=3: 7 ✗ L=4 | d=4: 7 ✗ L=5 → 5
```

#### 5.2.6 Capacity to Ship Packages within D Days
[Problem](https://leetcode.com/problems/capacity-to-ship-packages-within-d-days/) · [Code](binary_search/answers/capacity_to_ship_packages_within_d_days.cpp)

**Approach:** capacity ∈ `[max(w), Σw]`. Greedy check: load each day until the next package would overflow it, and count the days needed.

**Dry run:** weights `1..10`, D = 5, range [10, 55]
```
cap  days (greedy loads)                    ≤5?
32   [1..7][8,9,10]              = 2         ✓ H=31
20   [1..5][6,7][8,9][10]        = 4         ✓ H=19
14   [1..4][5,6][7][8][9][10]    = 6         ✗ L=15
17   [1..5][6,7][8,9][10]        = 4         ✓ H=16
15   [1..5][6,7][8][9][10]       = 5         ✓ H=14   → 15
```

#### 5.2.7 Kth Missing Positive Number
[Problem](https://leetcode.com/problems/kth-missing-positive-number/) · [Code](binary_search/answers/kth_missing_positive_number.cpp)

**Intuition:** the number of values missing before index i is `a[i] − (i+1)`. Binary search for the last index where that's < k. The answer is `k + high + 1`.

**Dry run:** `[2,3,4,7,11]`, k = 5
```
idx       0 1 2 3 4
a         2 3 4 7 11
missing   1 1 1 3 6
M=2 (1<5) L=3 | M=3 (3<5) L=4 | M=4 (6≥5) H=3
answer = 5 + 3 + 1 = 9        (missing: 1 5 6 8 [9])
```

#### 5.2.8 Aggressive Cows
[Problem](https://www.naukri.com/code360/problems/aggressive-cows_1082559) · [Code](binary_search/answers/aggressive_cows.cpp)

**Approach:** sort the stalls. The minimum distance d ∈ `[1, max]`. Valid if k cows can be placed greedily, each at least d after the previous one (mine uses a binary search to jump to the next valid stall). This is "maximise the minimum", so return `high`.

**Dry run:** stalls `[0,3,4,7,10,9]` → `[0,3,4,7,9,10]`, k = 4
```
0  3  4  7  9  10
d=3: 🐄 🐄 .  🐄 .  🐄   → 4 cows ✓
d=4: 🐄 .  🐄 .  🐄 .    → 3 cows ✗
→ 3
```

#### 5.2.9 Allocate Books
[Problem](https://www.naukri.com/code360/problems/allocate-books_1090540) · [Code](binary_search/answers/allocate_books.cpp)

**Approach:** max pages ∈ `[max, Σ]`. Greedy: count how many students are needed if each takes ≤ mid pages (contiguous books). Valid if that's ≤ m. If `m > n`, return −1. This is "minimise the maximum", so return `low`.

**Dry run:** `[12,34,67,90]`, m = 2
```
limit 113: [12 34 67]=113 | [90]        → 2 students ✓
limit 112: [12 34]=46 | [67] | [90]     → 3 ✗
→ 113
```

#### 5.2.10 Split Array Largest Sum / Painter's Partition
[Problem](https://leetcode.com/problems/split-array-largest-sum/) · [Painter's](https://www.naukri.com/code360/problems/painter's-partition-problem_1089557) · [Code](<binary_search/answers/split_array_largest_sum_n_painter's_partition_problem.cpp>)

**Approach:** the same as Allocate Books.

**Dry run:** `[7,2,5,10,8]`, k = 2
```
limit 18: [7 2 5]=14 | [10 8]=18 → 2 ✓
limit 17: [7 2 5] | [10] | [8]   → 3 ✗      → 18
```

#### 5.2.11 Minimise Max Distance to Gas Station
[Problem](https://www.naukri.com/code360/problems/minimise-max-distance_7541449) · [Code](binary_search/answers/minimize_max_distance_to_gas_station.cpp)

**Approaches**
1. Add each new station to the gap that is currently largest: O(k·n).
2. **Max-heap of `(gap / (placed+1), index)`:** O(k log n).
3. **Binary search on a double** `[0, maxGap]` until `high − low ≤ 1e-6`. ✅

**Intuition (binary search):** for a gap g and target distance d, the stations needed are `floor(g/d)`, minus 1 if d divides g exactly. The distance is valid if the total ≤ k.

**Dry run:** `[1,2,3,4,5]`, k = 4
```
1───2───3───4───5     each gap = 1
d = 0.5: each gap needs 1 station → 4 ≤ 4 ✓
1─·─2─·─3─·─4─·─5     → 0.5
```
⚠️ **Edge case (fixed):** the "divides exactly" check must compare **`gap == count × d`**. The old code compared `gap / d` with `count × d`, which is the wrong quantity. It never changed an answer, because the search runs on doubles and almost never lands on an exact division.

#### 5.2.12 Median of Two Sorted Arrays
[Problem](https://leetcode.com/problems/median-of-two-sorted-arrays/) · [Code](binary_search/answers/median_of_two_sorted_arrays.cpp)

**Approaches**
1. Merge both arrays and take the middle: O(n+m).
2. **Binary search on a partition of the smaller array:** O(log min). ✅

**Intuition:** choose `cut1` elements from `nums1`. Then `cut2 = (n+m+1)/2 − cut1` elements come from `nums2`, so the left side holds half of everything. The partition is valid when `l1 ≤ r2 && l2 ≤ r1`. Use ±∞ at the edges.
```
nums1:  l1 | r1
nums2:  l2 | r2
median = max(l1,l2)                          (odd)
       = (max(l1,l2) + min(r1,r2)) / 2       (even)
if l1 > r2 → cut1 too big → high = cut1-1, else low = cut1+1
```
**Dry run:** `[1,2]`, `[3,4]` (left size = 2)
```
cut1=1: [1 | 2]   cut2=1: [3 | 4]   l2=3 > r1=2 ✗ → low=2
cut1=2: [1 2 | ]  cut2=0: [ | 3 4]  l1=2 ≤ r2=3 ✓, l2=-∞ ≤ r1=∞ ✓
even → (max(2,-∞) + min(∞,3)) / 2 = 2.5
```

#### 5.2.13 Kth Element of Two Sorted Arrays
[Problem](https://www.naukri.com/code360/problems/k-th-element-of-2-sorted-array_1164159) · [Code](binary_search/answers/k-th_element_of_two_sorted_arrays.cpp)

**Approach:** the same partition idea, with the left side holding k elements. `low = max(0, k−m)`, `high = min(k, n)`, answer = `max(l1, l2)`.

**Dry run:** `[2,3,6,7,9]`, `[1,4,8,10]`, k = 5 (swapped so arr1 = `[1,4,8,10]`)
```
cut1=2: [1 4 | 8 10]     cut2=3: [2 3 6 | 7 9]
l1=4 ≤ r2=7 ✓   l2=6 ≤ r1=8 ✓  → max(4,6) = 6
```
⚠️ **Edge case (fixed):** each edge check must use its **own** array's length: `right1` checks `cut1 == n` and `right2` checks `cut2 == m`. Using `n` for both reads past the end of arr2 when `n ≠ m`.

### 5.3 Binary Search on 2D Arrays

#### 5.3.1 Row with Maximum 1s
[Problem](https://www.naukri.com/code360/problems/row-with-maximum-1-s_1112656) · [Code](binary_search/2_dimensional/row_with_maximum_1s.cpp)

**Approaches:** count every row → **lower bound of 1 in each sorted row.** ✅ Ones = `m − firstIndexOf(1)`. Skip rows whose last element is 0.

**Dry run**
```
0 1 1 1   first 1 at 1 → 3
0 0 1 1   first 1 at 2 → 2
1 1 1 1   first 1 at 0 → 4 ★ row 2
0 0 0 0   last is 0 → skip
```
**Complexity:** O(n log m).

#### 5.3.2 Search a 2D Matrix
[Problem](https://leetcode.com/problems/search-a-2d-matrix/) · [Code](binary_search/2_dimensional/search_a_2d_matrix.cpp)

**Approaches**
1. Mine: binary search for the row, then binary search inside it.
2. **Striver's: treat the matrix as one flat sorted array, with `mid → (mid/m, mid%m)`.** ✅

**Dry run:** target 3
```
 1  3  5  7        idx 0..11
10 11 16 20        M=5 → (1,1)=11 > 3 H=4
23 30 34 60        M=2 → (0,2)=5  > 3 H=1
                   M=0 → (0,0)=1  < 3 L=1
                   M=1 → (0,1)=3  ✓
```

#### 5.3.3 Search a 2D Matrix II
[Problem](https://leetcode.com/problems/search-a-2d-matrix-ii/) · [Code](binary_search/2_dimensional/search_a_2d_matrix_ii.cpp)

**Approach:** a staircase walk from the **top-right** corner. If the value is too big, go left; if too small, go down.

**Dry run:** target 5
```
 1  4  7 11 [15]   15>5 ←
 2  5  8 12  19    11>5 ←, 7>5 ←, 4<5 ↓
 3  6  9 16  22    5 ✓
10 13 14 17  24
18 21 23 26  30
```
**Complexity:** O(n+m).

#### 5.3.4 Find a Peak Element II
[Problem](https://leetcode.com/problems/find-a-peak-element-ii/) · [Code](binary_search/2_dimensional/find_a_peak_element_ii.cpp)

**Approach:** binary search on columns. In column `mid`, take the **max** cell (it already beats its vertical neighbours). Compare it with its left and right neighbours and move toward the larger one.

**Dry run**
```
10 20 15
21 [30] 14     mid col=1: max = 30 (row 1); left 21, right 14 → peak [1,1]
 7 16 32
```
**Complexity:** O(n log m).

#### 5.3.5 Median in a Row-wise Sorted Matrix
[Problem](https://www.naukri.com/code360/problems/median-of-a-row-wise-sorted-matrix_1115473) · [Code](binary_search/2_dimensional/median_in_a_row-wise_sorted_matrix.cpp)

**Approach:** binary search on the **value** in `[min of first column, max of last column]`. Count the elements ≤ mid with `upper_bound` on each row. The median is the smallest value with count > `(n·m)/2`.

**Dry run:** median index = 9/2 = 4
```
1 3 5
2 6 9          M=5: count≤5 = 3+1+1 = 5 > 4 → H=4
3 6 9          M=2: 1+1+0 = 2 ≤ 4 → L=3
               M=3: 2+1+1 = 4 ≤ 4 → L=4
               M=4: 4     ≤ 4 → L=5  → 5
```
**Complexity:** O(log(range) · n log m).

---

## 6. Strings

*Branch `strings`, merged 2026-06-02*

### 6.1 Easy

#### 6.1.1 Remove Outermost Parentheses
[Problem](https://leetcode.com/problems/remove-outermost-parentheses/) · [Code](strings/easy/remove_outermost_parentheses.cpp)

**Approaches**
1. Mine: a depth counter with special cases.
2. **Better:** decrement on `)` **before** the check, increment on `(` **after** it. Keep the char iff depth ≠ 0 at the check. ✅

**Intuition:** an outermost `(` is seen at depth 0 just before it opens, and an outermost `)` brings the depth back to 0. Ordering the updates this way means both outermost brackets are checked at depth 0.

**Dry run:** `"(()())(())"`
```
char  depth@check  keep?   depth after
(     0            ✗       1
(     1            ✓       2
)     1            ✓       1
(     1            ✓       2
)     1            ✓       1
)     0            ✗       0
(     0            ✗       1
(     1            ✓       2
)     1            ✓       1
)     0            ✗       0      → "()()()"
```

#### 6.1.2 Reverse Words in a String
[Problem](https://leetcode.com/problems/reverse-words-in-a-string/) · [Code](strings/easy/reverse_words_in_a_string.cpp)

**Approaches**
1. Mine: prepend each word to the answer.
2. Striver's brute: split into words, then join them in reverse.
3. **Optimal in place:** reverse the whole string, then reverse each word while compacting spaces with a write pointer. ✅

**Dry run:** `"  the sky is  blue "`
```
reverse all   :  " eulb  si yks eht  "
fix each word :  "blue" "is" "sky" "the" written left-to-right with one space
resize        :  "blue is sky the"
```
**Complexity:** O(n), O(1) extra.

⚠️ **Edge case (fixed):** if the last word ends at index n−1, the separator write `s[right++] = ' '` lands on `s[n]`, the string's terminator, which is undefined behaviour. Only write the space when `right < n`, but still advance `right`, because `resize(right − 1)` drops it anyway.

#### 6.1.3 Largest Odd Number in String
[Problem](https://leetcode.com/problems/largest-odd-number-in-string/) · [Code](strings/easy/largest_odd_number_in_string.cpp)

**Intuition:** a number is odd iff its last digit is odd. The largest odd prefix ends at the **last** odd digit.

**Dry run:** `"35427"` → 7 is odd → whole string. `"4206"` → no odd digit → `""`. `"52"` → `"5"`.

#### 6.1.4 Longest Common Prefix
[Problem](https://leetcode.com/problems/longest-common-prefix/) · [Code](strings/easy/longest_common_prefix.cpp)

**Approaches**
1. Mine: shrink the prefix against each string.
2. **Striver's: sort, then compare only the first and last strings.** ✅

**Intuition:** after sorting, the first and last strings are the most different. Whatever prefix they share, every string in between shares too.

**Dry run:** `["flower","flow","flight"]`
```
sorted: flight, flow, flower
        f l i ...
        f l o ...   → mismatch at idx 2 → "fl"
```

#### 6.1.5 Isomorphic Strings
[Problem](https://leetcode.com/problems/isomorphic-strings/) · [Code](strings/easy/isomorphic_strings.cpp)

**Approaches**
1. Mine: a map s→t plus a set of t chars already used.
2. **Striver's: two "last seen at index+1" arrays.** ✅ At each i the two arrays must agree.

**Dry run:** `"egg"` vs `"add"`
```
i  s  t  m1[s]  m2[t]  equal?  then set both = i+1
0  e  a  0      0      ✓       1,1
1  g  d  0      0      ✓       2,2
2  g  d  2      2      ✓       → true
"foo" vs "bar": i=2: m1[o]=2, m2[r]=0 ✗ → false
```

#### 6.1.6 Rotate String
[Problem](https://leetcode.com/problems/rotate-string/) · [Code](strings/easy/rotate_string.cpp)

**Approaches:** try every rotation, O(n²) → **`(s+s).find(goal)`**, after checking the lengths match. ✅

**Dry run**
```
s+s = a b c d e a b c d e
          └─ c d e a b ─┘   found → true
```

#### 6.1.7 Valid Anagram
[Problem](https://leetcode.com/problems/valid-anagram/) · [Code](strings/easy/valid_anagram.cpp)

**Approaches:** two frequency arrays → **one array: `++` for s, `--` for t; all zeros means anagram.** ✅

**Dry run:** `"rat"` vs `"car"` → after the loop, freq[t] = +1 and freq[c] = −1 → **false**.

### 6.2 Medium

#### 6.2.1 Sort Characters by Frequency
[Problem](https://leetcode.com/problems/sort-characters-by-frequency/) · [Code](strings/medium/sort_characters_by_frequency.cpp)

**Approaches**
1. Repeatedly extract the max from a `map`.
2. Sort the string with a frequency comparator.
3. Sort a vector of `(char, freq)` pairs.
4. **Striver's: a fixed `pair<char,int>[128]`; sort by freq descending and build until freq hits 0.** ✅

**Dry run:** `"tree"`
```
freq: e→2, t→1, r→1
sorted buckets: (e,2) (t,1) (r,1) (… 0s)
→ "ee" + "t" + "r" = "eetr"   (any tie order is accepted)
```
**Complexity:** O(n + 128 log 128) = O(n).

#### 6.2.2 Maximum Nesting Depth of Parentheses
[Problem](https://leetcode.com/problems/maximum-nesting-depth-of-the-parentheses/) · [Code](strings/medium/maximum_nesting_depth_of_the_parentheses.cpp)

**Dry run:** `"(1+(2*3)+((8)/4))+1"`
```
( 1 + ( 2 * 3 ) + ( ( 8 ) / 4 ) ) + 1
1     2       1   2 3   2     1 0       → max 3
```

#### 6.2.3 Roman to Integer
[Problem](https://leetcode.com/problems/roman-to-integer/) · [Code](strings/medium/roman_to_integer.cpp)

**Approach:** scan **right to left**. If the current symbol is ≥ the one to its right, add it; otherwise subtract it (IV, IX, XC…).

**Dry run:** `"MCMXCIV"`
```
←  V  +5     = 5
←  I  1<5 −1 = 4
←  C  +100   = 104
←  X  10<100 −10 = 94
←  M  +1000  = 1094
←  C  100<1000 −100 = 994
←  M  +1000  = 1994
```

#### 6.2.4 String to Integer (atoi)
[Problem](https://leetcode.com/problems/string-to-integer-atoi/) · [Code](strings/medium/string_to_integer.cpp)

**Approach:** skip spaces and read the sign iteratively, then a **recursive** helper consumes digits, accumulating in a `long long` and clamping to INT_MIN/INT_MAX as soon as it overflows.

**Dry run**
```
"   -042"  → skip 3 spaces → sign −1 → 0 → 4 → 42 → stop → −42
"-91283472332" → … −912834723 → next digit makes ≤ INT_MIN → INT_MIN
"4193 with words" → 4193 (stops at ' ')
```

#### 6.2.5 Count Substrings with Exactly K Distinct Characters
[Problem](https://takeuforward.org/data-structure/count-number-of-substrings) · [Code](strings/medium/count_number_of_substrings.cpp)

**Approach:** `exactly(k) = atMost(k) − atMost(k−1)`, where `atMost` is a sliding window.

**Intuition:** "exactly k" isn't monotonic, so a window can't track it directly, but "at most k" is. For each right end, the window contributes `right − left + 1` substrings that end there.

**Dry run:** `s = "pqpqs"`, k = 2
```
atMost(2):
r  window   added
0  p        1
1  pq       2
2  pqp      3
3  pqpq     4
4  qs       2   (shrank: p,q,p removed until ≤2 distinct)
            = 12
atMost(1): 1+1+1+1+1 = 5
exactly(2) = 12 − 5 = 7
```

#### 6.2.6 Longest Palindromic Substring
[Problem](https://leetcode.com/problems/longest-palindromic-substring/) · [Code](strings/medium/longest_palindromic_substring.cpp)

**Approach:** expand around the center. Every palindrome has a center: `(i,i)` for odd lengths or `(i,i+1)` for even lengths.

**Dry run:** `"babad"`
```
i=1 odd : centre a → expand: s[0]=b == s[2]=b ✓ → left edge reached → "bab" len 3
i=2 odd : a b a   → "aba" len 3 (not longer)
even centres: none match
→ "bab"
```
**Complexity:** O(n²), O(1).

#### 6.2.7 Sum of Beauty of All Substrings
[Problem](https://leetcode.com/problems/sum-of-beauty-of-all-substrings/) · [Code](strings/medium/sum_of_beauty_of_all_substrings.cpp)

**Approaches:** brute force with a hashmap → **an `int[26]` per start index**, extending j and updating the counts incrementally. ✅ Beauty = max freq − min **non-zero** freq.

**Dry run:** `"aabcb"`
```
start 0: a(0) aa(0) aab(1) aabc(1) aabcb(1)
start 1: a(0) ab(0) abc(0) abcb(1)
start 2: b c b → bcb(1)
total = 3 + 1 + 1 = 5
```
**Complexity:** O(26·n²).

---

## 7. Linked Lists

*Branch `linked_list`, merged 2026-07-23*

> **Toolbox**
> - **Dummy node:** `dummy → head` removes the "what if the head changes" special cases.
> - **Slow/fast pointers:** used for the middle, cycles, and the n-th node from the end.
> - **In-place reversal:**
> ```
> before  current  after
>  null  →  1  →  2  →  3        after = cur->next; cur->next = before;
>                                before = cur; cur = after;
> null ← 1   2 → 3  …            repeat → before is the new head
> ```

### 7.1 Singly Linked List: Basics

[Node](linked_list/uni_directional/easy/node.cpp) · [Basics](linked_list/uni_directional/easy/basic_of_linked_list.cpp) · [Deletion](linked_list/uni_directional/easy/deletion_in_linked_list.cpp) · [Insertion](linked_list/uni_directional/easy/insertion_in_linked_list.cpp) · Problems: [count nodes](https://www.naukri.com/code360/problems/count-nodes-of-linked-list_5884), [search](https://www.naukri.com/code360/problems/search-in-a-linked-list_975381), [delete node](https://www.naukri.com/code360/problems/delete-node-of-linked-list_8160463)

**Key ideas**
- **Array → LL:** keep a `tail` pointer so each append is O(1).
- **Insert at k:** stop at node k−1 and do `prev->next = new Node(val, prev->next)`. k == 1 is a new head.
- **Delete at k / value:** track `prev`, then `prev->next = cur->next; delete cur`. Deleting the tail stops at `temp->next->next == nullptr`.

**Dry run:** insert 9 at k = 3 in `1 → 2 → 3 → 4`
```
1 → 2 → 3 → 4
    ↑ prev (k-1 = 2nd node)
1 → 2 → 9 → 3 → 4         new->next = prev->next; prev->next = new
```
**Dry run:** delete k = 2
```
1 → [2] → 3      prev=1, cur=2 → 1 → 3, delete 2
```

### 7.2 Doubly Linked List: Basics

[Basics](linked_list/bi_directional/easy/basic_of_doubly_linked_list.cpp) · [Basics (class)](linked_list/bi_directional/easy/basic_of_doubly_linked_list_with_class.cpp) · [Deletion (class)](linked_list/bi_directional/easy/deletion_in_doubly_linked_list_with_class.cpp) · [Deletion](linked_list/bi_directional/easy/deletion_in_doubly_linked_list.cpp) · [Insertion](linked_list/bi_directional/easy/insertion_in_doubly_linked_list.cpp) · Problems: [intro](https://www.naukri.com/code360/problems/introduction-to-doubly-linked-list_8160413), [insert at end](https://www.naukri.com/code360/problems/insert-at-end-of-doubly-linked-list_8160464), [delete last](https://www.naukri.com/code360/problems/delete-last-node-of-a-doubly-linked-list_8160469)

**Key idea:** every insert or delete has to fix **both** `next` and `prev` on each neighbour, and the neighbour may be null. The class version also has a destructor (`clear()`) that frees every node.

**Dry run:** insert 9 before node `3` in `1 ⇄ 2 ⇄ 3`
```
1 ⇄ 2 ⇄ 3
new = Node(9, prev=2, next=3)
2.next = new ; 3.prev = new
1 ⇄ 2 ⇄ 9 ⇄ 3
```
**Dry run:** delete node `2` in `1 ⇄ 2 ⇄ 3`
```
prev=1, next=3 → 1.next = 3 ; 3.prev = 1 → 1 ⇄ 3
```

#### 7.2.1 Reverse a Doubly Linked List
[Problem](https://www.naukri.com/code360/problems/reverse-a-doubly-linked-list_1116098) · [Code](linked_list/bi_directional/easy/reverse_a_doubly_linked_list.cpp)

**Approaches**
1. Mine: swap the pointers while walking, then fix up the last node.
2. **Striver's: swap `prev` and `next` on every node.** The new head is `before->prev` at the end. ✅

**Dry run:** `1 ⇄ 2 ⇄ 3`
```
node  before  after swap (prev,next)   move to (old next = new prev)
1     null    (2, null)                2
2     1       (3, 1)                   3
3     2       (null, 2)                null
new head = before->prev = 2->prev = 3  → 3 ⇄ 2 ⇄ 1
```
**Complexity:** O(n).

### 7.3 Singly Linked List: Medium

#### 7.3.1 Middle of the Linked List
[Problem](https://leetcode.com/problems/middle-of-the-linked-list/) · [Code](linked_list/uni_directional/medium/middle_of_the_linked_list.cpp)

**Approaches:** count the length, then walk n/2 → **Tortoise & Hare.** ✅

**Dry run:** `1→2→3→4→5→6`
```
S F
1 1
2 3
3 5
4 null(after 6)   → slow = 4 (second middle)
```

#### 7.3.2 Reverse Linked List
[Problem](https://leetcode.com/problems/reverse-linked-list/) · [Code](linked_list/uni_directional/medium/reverse_linked_list.cpp)

**Approaches**
1. Iterative with 3 pointers (see the toolbox).
2. Tail recursion that carries `before`.
3. **Recursive:** reverse the rest, then hook the current node onto its end. ✅

**Dry run:** recursive on `1→2→3`
```
rev(1) → rev(2) → rev(3) returns 3 (base)
in rev(2): 2->next(3)->next = 2 ; 2->next = null   → 3→2
in rev(1): 1->next(2)->next = 1 ; 1->next = null   → 3→2→1
```

#### 7.3.3 Linked List Cycle
[Problem](https://leetcode.com/problems/linked-list-cycle/) · [Code](linked_list/uni_directional/medium/linked_list_cycle.cpp)

**Intuition:** inside a loop, fast gains 1 node per step on slow, so it must eventually land on slow.
```
1 → 2 → 3 → 4
        ↑       ↓
        6 ←  5
```

#### 7.3.4 Linked List Cycle II (start of the loop)
[Problem](https://leetcode.com/problems/linked-list-cycle-ii/) · [Code](linked_list/uni_directional/medium/linked_list_cycle_ii.cpp)

**Approach:** after slow and fast meet, reset slow to the head and move both one step at a time. They meet again at the loop start.

**Why it works:** let L = head → start, d = start → meeting point, C = loop length.
```
fast = 2·slow → L + d + kC = 2(L + d) → L = kC − d
so walking L from head == walking (C − d) more from the meeting point → both land on start
```
**Dry run**
```
head → A → B → [S] → x → y
                ↑         ↓
                w ← v ← (meet)
```

#### 7.3.5 Length of Loop
[Problem](https://www.naukri.com/code360/problems/find-length-of-loop_8160455) · [Code](linked_list/uni_directional/medium/find_length_of_loop.cpp)

**Approaches:** a hashmap node→index (`index − map[node]`) → **Floyd's:** after the meet, walk once around the loop and count. ✅

**Dry run:** loop `3 → 4 → 5 → 3`, meeting at 4 → walk 5, 3, 4 → length **3**.

#### 7.3.6 Palindrome Linked List
[Problem](https://leetcode.com/problems/palindrome-linked-list/) · [Code](linked_list/uni_directional/medium/palindrome_linked_list.cpp)

**Approaches**
1. Push everything onto a stack, then compare while walking again.
2. **Find the middle, reverse the second half, compare, then reverse it back.** ✅ O(1) space.

**Dry run:** `1→2→3→2→1`
```
slow stops at 3 (loop needs fast->next && fast->next->next)
first : 1 → 2 → 3
second: reverse(2→1) = 1 → 2
compare 1=1, 2=2 ✓ → restore second half → true
```
⚠️ **Edge case (fixed): the restore step.** After `reverse(slow->next)`, `slow->next` still points at the **old first node of the second half**, which is now its **tail**. Reversing `slow->next` again only flips one node and cuts the list off. Keep the returned head and restore from that:
```
before:  1 → 2 → [3] → 2' → 1'        slow = 3
reverse: 1 → 2 → 3 → 2'   1' → 2'     slow->next is still 2' (now the tail!)
wrong  : reverse(slow->next) = reverse(2') → list becomes 1 → 2 → 3 → 2'  (1' lost)
right  : rev = reverse(slow->next) ... slow->next = reverse(rev)  → 1 → 2 → 3 → 2' → 1'
```
LeetCode only checks the returned bool, so this never failed a submission.

#### 7.3.7 Odd Even Linked List
[Problem](https://leetcode.com/problems/odd-even-linked-list/) · [Code](linked_list/uni_directional/medium/odd_even_linked_list.cpp)

**Approach:** build two chains by skipping one node each time, then attach the even chain after the odd tail.

**Dry run:** `1→2→3→4→5`
```
odd : 1 → 3 → 5
even: 2 → 4
odd tail → even head:  1 → 3 → 5 → 2 → 4
```

#### 7.3.8 Remove N-th Node from End
[Problem](https://leetcode.com/problems/remove-nth-node-from-end-of-list/) · [Code](linked_list/uni_directional/medium/remove_nth_node_from_end_of_list.cpp)

**Approaches:** compute the length, then delete index `len − n + 1` → **move fast n steps ahead first.** ✅ If fast is then null, the head is the node to delete.

**Dry run:** `1→2→3→4→5`, n = 2
```
fast moves 2 → at 3
S=1 F=3 → S=2 F=4 → S=3 F=5 (fast->next null)
delete S->next (4) → 1→2→3→5
```

#### 7.3.9 Delete the Middle Node
[Problem](https://leetcode.com/problems/delete-the-middle-node-of-a-linked-list/) · [Code](linked_list/uni_directional/medium/delete_the_middle_node_of_a_linked_list.cpp)

**Approach:** start fast 2 nodes ahead (`head->next->next`), so slow stops **one before** the middle and can unlink it.

**Dry run:** `1→3→4→7→1→2→6` (middle = 7)
```
S=1(idx0) F=idx2 → S=idx1 F=idx4 → S=idx2 F=idx6 (next null)
S = 4 → unlink 7 → 1→3→4→1→2→6
```

#### 7.3.10 Sort List
[Problem](https://leetcode.com/problems/sort-list/) · [Code](linked_list/uni_directional/medium/sort_list.cpp)

**Approach:** merge sort on the list (the file also has a quicksort-on-LL variant). Find the middle with fast starting at `head->next`, so the split is the left middle. Cut the list, sort both halves, then merge with a dummy node.

**Dry run:** `4→2→1→3`
```
        4→2→1→3
       /        \
     4→2        1→3
    /   \      /   \
   4     2    1     3
    \   /      \   /
     2→4        1→3
        \      /
        1→2→3→4
```
**Complexity:** O(n log n), O(log n) stack.

#### 7.3.11 Sort Linked List of 0s, 1s, 2s
[Problem](https://www.naukri.com/code360/problems/sort-linked-list-of-0s-1s-2s_1071937) · [Code](linked_list/uni_directional/medium/sort_linked_list_of_0s_1s_2s.cpp)

**Approach:** three dummy-headed buckets. Append each node to its bucket, then relink **back to front**.

**Dry run:** `2→0→1→0→2`
```
zeros: D0 → 0 → 0
ones : D1 → 1
twos : D2 → 2 → 2
relink: twos_tail→null ; ones_tail→D2.next ; zeros_tail→D1.next
→ 0 → 0 → 1 → 2 → 2
```
**Why back to front:** if the ones bucket is empty, `ones_tail` *is* `D1`, so step 2 patches `D1.next = twos`. Step 3 then reads that patched value. Done front to back, an empty ones bucket would connect zeros straight to null and lose the twos. Your file has a full dry run of this case.

#### 7.3.12 Intersection of Two Linked Lists
[Problem](https://leetcode.com/problems/intersection-of-two-linked-lists/) · [Code](linked_list/uni_directional/medium/intersection_of_two_linked_lists.cpp)

**Approaches**
1. Put list A's nodes in a set, then walk B.
2. Mine: reverse A, join it to B, then use cycle detection.
3. Striver's: skip the length difference on the longer list, then walk together.
4. **Two pointers that switch to the other list's head at the end.** ✅

**Intuition:** each pointer walks `a + c + b` nodes in total, so they line up at the intersection (or both reach null together).
```
A:  4 → 1 ↘
            8 → 4 → 5        a=2, b=3, c=3
B: 5 → 6 → 1 ↗
pA: 4 1 8 4 5 | 5 6 1 [8]
pB: 5 6 1 8 4 5 | 4 1 [8]     meet at 8 after 8 steps
```

#### 7.3.13 Add One to a Number Represented as a Linked List
[Problem](https://www.naukri.com/code360/problems/add-one-to-a-number-represented-as-linked-list_920557) · [Code](linked_list/uni_directional/medium/add_one_to_a_number_represented_as_linked_list.cpp)

**Approaches**
1. Reverse, add 1, reverse back.
2. Mine: recursion that propagates 10s.
3. **Striver's: recursion that returns the carry.** ✅ The base case (null) returns 1.

**Dry run:** `9→9`
```
helper(9a) → helper(9b) → helper(null) = 1
9b: 9+1=10 → 0, return 1
9a: 9+1=10 → 0, return 1
carry left → new head 1 → 1→0→0
```

#### 7.3.14 Add Two Numbers
[Problem](https://leetcode.com/problems/add-two-numbers/) · [Code](linked_list/uni_directional/medium/add_two_numbers.cpp)

**Approaches:** mine had three loops → **Striver's: one loop `while (l1 || l2 || carry)` with a dummy node.** ✅

**Dry run:** `342 + 465` (the digits are stored in reverse)
```
  2 → 4 → 3
+ 5 → 6 → 4
  7   10  7+1
= 7 → 0 → 8     (carry 1 from 4+6)
```

### 7.4 Doubly Linked List: Medium

#### 7.4.1 Delete All Occurrences of a Key
[Problem](https://www.naukri.com/code360/problems/delete-all-occurrences-of-a-given-key-in-a-doubly-linked-list_8160461) · [Code](linked_list/bi_directional/medium/delete_all_occurrences_of_a_given_key_in_a_doubly_linked_list.cpp)

**Approach:** one pass with `before` and `after`. Relink around each match, and move the head forward if the match is the head.

**Dry run:** key 10
```
10 ⇄ 4 ⇄ 10 ⇄ 3 ⇄ 5 ⇄ 20 ⇄ 10
✗         ✗                ✗
→ 4 ⇄ 3 ⇄ 5 ⇄ 20
```

#### 7.4.2 Find Pairs with Given Sum in a Sorted DLL
[Problem](https://www.naukri.com/code360/problems/find-pair-with-a-given-sum-in-a-doubly-linked-list_1164172) · [Code](linked_list/bi_directional/medium/find_pairs_with_given_sum_in_doubly_linked_list.cpp)

**Approach:** two pointers, one at the head and one at the tail. The DLL's `prev` lets the right pointer move backward.

**Dry run:** `1⇄2⇄4⇄5⇄6⇄8⇄9`, k = 7
```
L=1 R=9 : 10 > 7 → R←
L=1 R=8 : 9  > 7 → R←
L=1 R=6 : 7 ✓ (1,6) → L→ R←
L=2 R=5 : 7 ✓ (2,5)
L=4 R=4 : stop
```

#### 7.4.3 Remove Duplicates from a Sorted DLL
[Problem](https://leetcode.com/problems/remove-duplicates-from-sorted-list/) · [Code](linked_list/bi_directional/medium/remove_duplicates_from_sorted_list.cpp)

**Approach:** if the current node equals `before`, unlink and delete it. Otherwise advance `before`.

**Dry run:** `1⇄1⇄1⇄2⇄3⇄3⇄4` → **`1⇄2⇄3⇄4`**

### 7.5 Hard

#### 7.5.1 Reverse Nodes in k-Group
[Problem](https://leetcode.com/problems/reverse-nodes-in-k-group/) · [Code](linked_list/uni_directional/hard/reverse_nodes_in_k-group.cpp)

**Approaches**
1. **Mine:** cut off each full group, reverse it, and stitch it back with `last_tail`. ✅
2. Striver's: a dummy node plus a `getKthNode` helper.

**Intuition:** for each full group, remember the next group's head, reverse the group, then connect the previous group's tail to the new group head. The old head is now the group's tail and points to the next group. A final group shorter than k stays as is.

**Dry run:** `1→2→3→4→5`, k = 2
```
[1→2] [3→4] [5]
[2→1] [4→3] [5]
2 → 1 → 4 → 3 → 5
    ↑ last_tail links to next group's new head
```

#### 7.5.2 Rotate List
[Problem](https://leetcode.com/problems/rotate-list/) · [Code](linked_list/uni_directional/hard/rotate_list.cpp)

**Approaches**
1. **Mine:** `k %= len`, move fast k ahead, walk both until `fast->next` is null, then break the list after slow. ✅
2. Striver's: make the list circular, then break it at `len − k`.

**Dry run:** `1→2→3→4→5`, k = 2
```
fast 2 ahead → at 3
walk: S=1,F=3 → S=2,F=4 → S=3,F=5
new head = S->next = 4 ; S->next = null ; F->next = old head
→ 4 → 5 → 1 → 2 → 3
```

#### 7.5.3 Flatten a Linked List
[Problem](https://www.naukri.com/code360/problems/flatten-a-linked-list_1112655) · [Code](linked_list/uni_directional/hard/flatten_a_linked_list.cpp)

**Approach:** recurse to flatten everything to the right first, then **merge** the current child-list into the result (a merge of two sorted lists using `child` pointers, with `next = null`).

**Dry run**
```
5 → 10 → 19 → 28
↓    ↓    ↓    ↓
7    20   22   35
↓         ↓    ↓
8         50   40
↓              ↓
30             45

merge(19-list, 28-list) → merge(10-list, …) → merge(5-list, …)
→ 5 7 8 10 19 20 22 28 30 35 40 45 50   (all via child)
```
**Complexity:** O(N·M) for N lists of average length M.

#### 7.5.4 Copy List with Random Pointer
[Problem](https://leetcode.com/problems/copy-list-with-random-pointer/) · [Code](linked_list/uni_directional/hard/copy_list_with_random_pointer.cpp)

**Approach:** interleave the copies (O(1) extra space) in three passes.

**Dry run**
```
original:   A → B → C          A.random = C, B.random = A
pass 1:     A → A' → B → B' → C → C'
pass 2:     A'.random = A.random.next = C'
            B'.random = B.random.next = A'
pass 3:     split → A → B → C   and   A' → B' → C'
```
**Complexity:** O(n), O(1) extra.

---

## 8. Recursion & Backtracking

*Branch `recursion`, merged 2026-08-22*

> **Two templates**
> ```
> 1) PICK / NOT-PICK  (binary tree of choices, 2ⁿ leaves)
>    f(i):  if i == n → record
>           f(i+1)                    // skip a[i]
>           push a[i]; f(i+1); pop    // take a[i]
>
> 2) FOR-LOOP OVER CHOICES  (easy duplicate skipping)
>    f(start):  record / check
>               for i in [start, n):
>                   if i > start && a[i] == a[i-1]: continue
>                   push a[i]; f(i+1); pop
> ```
> **Backtracking** means undoing the change (pop, or resetting a cell) after the recursive call returns.

#### 8.1 Pow(x, n)
[Problem](https://leetcode.com/problems/powx-n/) · [Code](recursion/pow.cpp)

**Approach:** fast exponentiation. Even n: `(x²)^(n/2)`. Odd n: `x · x^(n−1)`. Negative n: `1 / x^(−n)`, with n cast to `long long` because `−INT_MIN` overflows an `int`.

**Dry run:** `2^10`
```
p(2,10) even → p(4,5)
p(4,5)  odd  → 4 · p(4,4)
p(4,4)  even → p(16,2) → p(256,1) = 256
= 4 · 256 = 1024        (only ~log n calls)
```

#### 8.2 Count Good Numbers
[Problem](https://leetcode.com/problems/count-good-numbers/) · [Code](recursion/count_good_numbers.cpp)

**Intuition:** even indices take an even digit (0,2,4,6,8 → 5 choices) and odd indices take a prime digit (2,3,5,7 → 4 choices). Answer = `5^⌈n/2⌉ · 4^⌊n/2⌋ mod 1e9+7`, using modular fast power.

**Dry run:** `n = 4`
```
idx: 0 1 2 3
     E P E P   → 5·4·5·4 = 5²·4² = 400
```

#### 8.3 Sort a Stack
[Problem](https://www.naukri.com/code360/problems/sort-a-stack_985275) · [Code](recursion/sort_a_stack.cpp)

**Approach:** pop the top, sort the rest recursively, then `insertAtCorrectPlace`: while the element is smaller than the top, pop the top, recurse, and push it back.

**Dry run:** stack (bottom → top) `[5, -2, 9, -7, 3]`
```
pop all: 3, -7, 9, -2, 5 → empty
insert 5   : [5]
insert -2  : -2<5 → lift 5 → [-2] → put 5 back → [-2,5]
insert 9   : [-2,5,9]
insert -7  : lift 9,5,-2 → [-7] → [-7,-2,5,9]
insert 3   : lift 9,5 → 3≥-2 → [-7,-2,3,5,9]   (top = 9)
```
**Complexity:** O(n²).

#### 8.4 Reverse a Stack
[Problem](https://www.naukri.com/code360/problems/reverse-stack-using-recursion_631875) · [Code](recursion/reverse_stack_using_recursion.cpp)

**Approach:** pop the top, reverse the rest, then `insertAtBottom(top)`. That helper is itself recursive: pop everything, push the element, push the rest back.

**Dry run:** `[1,2,3]` (top = 3)
```
pop 3, pop 2, pop 1 → []
insertAtBottom(1) → [1]
insertAtBottom(2) → [2,1]
insertAtBottom(3) → [3,2,1]     (top = 1) ✓
```

#### 8.5 Generate Binary Strings Without Adjacent Zeros
[Problem](https://leetcode.com/problems/generate-binary-strings-without-adjacent-zeros/) · [Code](recursion/generate_binary_strings_without_adjacent_zeros.cpp)

**Approach:** always try "1". Try "0" only if the last char isn't '0'.

**Dry run:** `n = 3`
```
                  ""
             /          \
           "1"          "0"
          /   \           \
       "11"   "10"        "01"
       /  \     \         /  \
    111  110   101     011  010
```

#### 8.6 Generate Parentheses
[Problem](https://leetcode.com/problems/generate-parentheses/) · [Code](recursion/generate_parentheses.cpp)

**Approach:** add `(` while `open < n`. Add `)` while `close < open`. This only ever builds valid strings.

**Dry run:** `n = 2`
```
              ""
              (
           /     \
         ((       ()
         |        |
        (()      ()(
         |        |
       (())     ()()
```

#### 8.7 Subsets (Power Set)
[Problem](https://leetcode.com/problems/subsets/) · [Code](recursion/subsets.cpp)

**Approach:** pick / not-pick (not-pick first in your code).

**Dry run:** `[1,2]`
```
                 f(0) []
            skip1/      \take1
          f(1) []        f(1) [1]
        skip2/ \take2   skip2/ \take2
         []    [2]      [1]   [1,2]
```

#### 8.8 Subsequences with Sum K / Any Subsequence with Sum K
[Code: all](recursion/subsequences_with_sum_k.cpp) · [Code: any](recursion/any_subsequence_with_sum_k.cpp)

**Approach:** pick / not-pick, carrying `sum`, and record the subsequence at a leaf when `sum == k`. For "any", the function returns `bool` and stops at the first true.

**Dry run:** `[1,2,1]`, k = 2
```
leaves (skip-first order): [] [1] [2] [2,1] [1] [1,1] [1,2] [1,2,1]
sum==2 at: [2] and [1,1]        → "any" stops at [2]
```

#### 8.9 Count Subsets with Sum K
[Problem](https://www.naukri.com/code360/problems/count-subsets-with-sum-k_3952532) · [Code](recursion/count_subsets_with_sum_k.cpp)

**Approach:** return `left + right` (the counts from not-pick and pick). Prune once `sum > k` (only valid when all numbers are positive).

**Dry run:** `[1,2,2,3]`, k = 3 → {1,2}, {1,2′}, {3} → **3**.

#### 8.10 Combination Sum (unlimited reuse)
[Problem](https://leetcode.com/problems/combination-sum/) · [Code](recursion/combination_sum.cpp)

**Approach:** not-pick → move to i+1. Pick → **stay at i** (because reuse is allowed). Only pick if `a[i] ≤ target`.

**Dry run:** `[2,3,6,7]`, target 7
```
state = (remaining target, index of candidate)

(7,2) ─take 2→ (5,2) ─take 2→ (3,2) ─take 2→ (1,2) ✗ (nothing ≤ 1 works)
                                    └skip→ (3,3) ─take 3→ (0) ✓ [2,2,3]
                    └skip→ (5,3) ─take 3→ (2,3) ✗ …
      └skip→ (7,3) ─take 3→ (4,3) ✗ …
              └skip→ (7,6) ✗ (6 → 1 left) └skip→ (7,7) ─take 7→ (0) ✓ [7]
→ [[2,2,3],[7]]
```

#### 8.11 Combination Sum II (each used once, input has duplicates)
[Problem](https://leetcode.com/problems/combination-sum-ii/) · [Code](recursion/combination_sum_ii.cpp)

**Approaches**
1. **Mine:** sort; when picking, move to i+1; when not picking, **skip every copy** of `a[i]`. ✅
2. Striver's: a for-loop with `if (i > start && a[i] == a[i-1]) continue` and `break` once `a[i] > target`.

**Intuition:** if you decide **not** to use a value at this level, using one of its copies at the same level would build the same combination again.

**Dry run:** `[10,1,2,7,6,1,5]`, 8 → sorted `[1,1,2,5,6,7,10]`
```
take 1 → take 1 → … 6 ✓ [1,1,6]
take 1 → skip 1(s) → 2 → 5 ✓ [1,2,5]
take 1 → … 7 ✓ [1,7]
skip ALL 1s → 2 → 6 ✓ [2,6]
```

#### 8.12 Subset Sums
[Problem](https://www.naukri.com/code360/problems/subset-sum_3843086) · [Code](recursion/subset_sum.cpp)

**Approach:** pick / not-pick, carrying the sum. Push the sum at each leaf, then sort.

**Dry run:** `[2,3]`
```
          0
       /     \
      0       2
     / \     / \
    0   3   2   5      → [0,2,3,5]
```

#### 8.13 Subsets II
[Problem](https://leetcode.com/problems/subsets-ii/) · [Code](recursion/subsets_ii.cpp)

**Approaches:** **mine:** sort; pick → recurse; not-pick → jump past all copies ✅ → Striver's for-loop dedup.

**Dry run:** `[1,2,2]`
```
                    []
          take1 /        \ skip1
             [1]           []
        take2 /  \skip2s  take2 / \ skip 2s
         [1,2]   [1]      [2]     []
     take2/ \skip  ✓      / \      ✓
  [1,2,2] [1,2]       [2,2] [2]
→ [],[1],[1,2],[1,2,2],[2],[2,2]
```

#### 8.14 Combination Sum III
[Problem](https://leetcode.com/problems/combination-sum-iii/) · [Code](recursion/combination_sum_iii.cpp)

**Approaches:** mine: pick / not-pick over 1..9 → Striver's: a for-loop with a `break` once `i > sum`. At the end, record if `size == k && sum == n`.

**Dry run:** k = 3, n = 9
```
1 → 2 → 6 ✓
1 → 3 → 5 ✓
2 → 3 → 4 ✓
→ [[1,2,6],[1,3,5],[2,3,4]]
```

#### 8.15 Letter Combinations of a Phone Number
[Problem](https://leetcode.com/problems/letter-combinations-of-a-phone-number/) · [Code](recursion/letter_combinations_of_a_phone_number.cpp)

**Approaches:** mine: compute each digit's letter range arithmetically → **a keypad lookup table.** ✅

**Dry run:** `"23"`
```
            ""
     /       |       \
    a        b        c        (2 → abc)
  / | \    / | \    / | \
 ad ae af bd be bf cd ce cf    (3 → def)
```
⚠️ **Edge case (fixed):** `digits = ""` must return `[]`. Without a guard, the base case fires at once and returns `[""]`.

#### 8.16 Palindrome Partitioning
[Problem](https://leetcode.com/problems/palindrome-partitioning/) · [Code](recursion/palindrome_partitioning.cpp)

**Approach:** for each end `i ≥ start`, if `s[start..i]` is a palindrome, take it and recurse from `i+1`.

**Dry run:** `"aab"`
```
                  "aab"
         "a" /            \ "aa"      ("aab" ✗)
         "ab"              "b"
     "a" /  \ "ab"✗          \ "b"
       "b"                  [aa,b] ✓
        | "b"
     [a,a,b] ✓
```

#### 8.17 Palindrome Partitioning II (min cuts)
[Problem](https://leetcode.com/problems/palindrome-partitioning-ii/) · [Code](recursion/palindrome_partitioning_ii.cpp)

**Approach:** the same recursion, plus a memo `dp[start]`. `f(start) = min over palindromic prefixes s[start..i] of 1 + f(i+1)`. Answer = `f(0) − 1` (partitions − 1 = cuts).

**Dry run:** `"aab"`
```
f(3) = 0
f(2) = "b"  → 1 + f(3) = 1
f(1) = "a"  → 1 + f(2) = 2 ; "ab" ✗      → 2
f(0) = "a"  → 1 + f(1) = 3 ; "aa" → 1 + f(2) = 2 ; "aab" ✗ → 2
cuts = 2 − 1 = 1   ("aa" | "b")
```

#### 8.18 Word Search
[Problem](https://leetcode.com/problems/word-search/) · [Code](recursion/word_search.cpp)

**Approaches:** mine: DFS with a `visited` array → Striver's: mark the cell `'#'` in place and restore it afterwards.

**Dry run:** word `"ABCCED"`
```
[A]→[B]→[C]  E
         ↓
 S   F  [C]  S
         ↓
 A  [D]←[E]  E         path A B C C E D ✓ (each cell used once)
```
**Complexity:** O(m·n·4^L).

#### 8.19 N-Queens
[Problem](https://leetcode.com/problems/n-queens/) · [Code](recursion/n-queens.cpp)

**Approaches**
1. **Mine:** place row by row; for each cell, check the column and both upper diagonals (O(n) per check). ✅
2. Striver's: hash arrays for the row, `row+col` and `n−1+col−row`, giving an O(1) check.

**Dry run:** `n = 4` (the two solutions)
```
. Q . .      . . Q .
. . . Q      Q . . .
Q . . .      . . . Q
. . Q .      . Q . .
row 0 col 0 → row1 col2 → row2: all attacked → backtrack …
```

#### 8.20 Rat in a Maze
[Problem](https://www.naukri.com/code360/problems/rat-in-a-maze_1215030) · [Code](recursion/rat_in_a_maze.cpp)

**Approaches:** mine: explicit D/L/R/U calls → Striver's: `di/dj` direction arrays. Try the directions in **lexicographic order (D, L, R, U)** so the paths come out sorted. Mark a cell visited (set to 0) and restore it after.

**Dry run**
```
1 0 0 0
1 1 0 1
1 1 0 0
0 1 1 1
path 1: D D R D R R
path 2: D R D D R R
```
⚠️ **Edge case (fixed):** check **bounds/blocked first, destination second**. In the other order, a blocked destination (or a blocked 1×1 maze) is still counted as reached:
```
1 1          destination (1,1) is 0, but the old code
1 0          returned paths ending there → must return []
```

#### 8.21 Word Break
[Problem](https://leetcode.com/problems/word-break/) · [Code](recursion/word_break.cpp)

**Approach:** DFS over prefixes plus a memo `t[index]`. `f(i)` = can `s[i..]` be split into dictionary words?

**Dry run:** `"leetcode"`, `["leet","code"]`
```
f(0): "l","le","lee" ✗, "leet" ✓ → f(4)
f(4): "code" in dict → true
```
**Complexity:** O(n²) states and transitions (plus the substring cost).

#### 8.22 M-Coloring Problem
[Problem](https://www.naukri.com/code360/problems/m-coloring-problem_981273) · [Code](recursion/m-coloring_problem.cpp)

**Approach:** colour the vertices in order. For vertex `row`, mark the colours of its already-coloured neighbours as unavailable, try each remaining colour, recurse, and undo.

**Dry run:** m = 3
```
  0 ─── 1          0 → c0
  │ ╲   │          1 → c1 (0 has c0)
  │  ╲  │          2 → c2 (0:c0, 1:c1)
  3 ─── 2          3 → c1 (0:c0, 2:c2) → YES
```

#### 8.23 Sudoku Solver
[Problem](https://leetcode.com/problems/sudoku-solver/) · [Code](recursion/sudoku_solver.cpp)

**Approaches:** mine: `dfs(row, col)` walking the cells in order → Striver's: scan for the first empty cell. Try '1'–'9', recurse, and undo on failure.

**Validity check in one loop:**
```
for i in 0..8:
  board[row][i]                                  // row
  board[i][col]                                  // column
  board[3*(row/3) + i/3][3*(col/3) + i%3]        // 3×3 box

box for (4,7):  rows 3..5, cols 6..8
 i: 0 1 2 3 4 5 6 7 8
 r: 3 3 3 4 4 4 5 5 5
 c: 6 7 8 6 7 8 6 7 8
```

#### 8.24 Expression Add Operators
[Problem](https://leetcode.com/problems/expression-add-operators/) · [Code](recursion/expression_add_operators.cpp)

**Approach:** DFS carrying `(value, lastOperand, expr)`. Take every substring as the next number (skipping ones with leading zeros) and try `+`, `−` and `*`.

**Intuition:** `*` binds tighter than `+`, so undo the last operand and apply the multiplication to it: `val − last + last·cur`. The new last operand is `last·cur`.

**Dry run:** `"123"`, target 6
```
"1" (val 1, last 1)
 ├ +2 (3, 2)
 │  ├ +3 (6) ✓ "1+2+3"
 │  └ *3 → 3 − 2 + 2·3 = 7 ✗
 └ *2 → 1 − 1 + 1·2 = 2 (last 2)
    └ *3 → 2 − 2 + 2·3 = 6 ✓ "1*2*3"
```
Your file has a full recursion tree for `"1203"`.

---

## 9. Stacks & Queues

*Branch `stack_and_queue`, merged 2026-09-24*

> **Monotonic stack**
> Pop every element that can never be the answer for anything still to come. Whatever remains on top **is** the answer. Each element is pushed and popped once, so the whole pass is O(n).
>
> | Want | Scan | Pop while |
> |---|---|---|
> | Next Greater | right → left | `top ≤ cur` |
> | Next Smaller | right → left | `top ≥ cur` |
> | Previous Smaller-or-Equal | left → right | `top > cur` |
>
> When counting subarrays, make one side strict and the other non-strict so equal values aren't counted twice.

### 9.1 Easy / Implementations

#### 9.1.1 Stack using Array
[Code](stack_and_queue/easy/stack_implementation_with_array.cpp)

**Approach:** an `index` that starts at −1. `push → arr[++index]`, `pop → index--`. Throw on overflow and underflow.
```
push 1, 2, 3        [1][2][3][ ][ ]      index = 2 → top = 3
pop                 [1][2]               index = 1
```

#### 9.1.2 Queue using Array (circular)
[Code](stack_and_queue/easy/queue_implementation_with_array.cpp)

**Approach:** `end = (end+1) % size` on push, `start = (start+1) % size` on pop, and track `curr_size` to tell empty from full.

**Dry run:** size 3
```
push 1,2,3   [1][2][3]   start=0 end=2
pop          [ ][2][3]   start=1
push 4       [4][2][3]   end=(2+1)%3=0   ← wraps around
front = arr[start] = 2
```

#### 9.1.3 Stack using Linked List
[Code](stack_and_queue/easy/stack_implementation_with_linked_list.cpp)

**Approach:** push and pop at the **head**, both O(1).
```
push 1,2,3:  head → 3 → 2 → 1
pop:         head → 2 → 1
```

#### 9.1.4 Queue using Linked List
[Code](stack_and_queue/easy/queue_implementation_with_linked_list.cpp)

**Approach:** push at `tail`, pop at `head`. When popping the last node, also set `tail = null`.
```
head → 1 → 2 → 3 ← tail
pop → head → 2 → 3 ← tail
```

#### 9.1.5 Implement Stack using Queues
[Problem](https://leetcode.com/problems/implement-stack-using-queues/) · [Code](stack_and_queue/easy/implement_stack_using_queues.cpp)

**Approach:** one queue. After pushing x, rotate the previous n elements behind it so x is at the front.

**Dry run**
```
push 1: [1]
push 2: [1,2] → rotate 1 → [2,1]
push 3: [2,1,3] → rotate 2 → [3,2,1]      front = top = 3
```
**Complexity:** push O(n), pop/top O(1).

#### 9.1.6 Implement Queue using Stacks
[Problem](https://leetcode.com/problems/implement-queue-using-stacks/) · [Code](stack_and_queue/easy/implement_queue_using_stacks.cpp)

**Approaches**
1. Move everything to s2, push, move it all back: O(n) push.
2. **`input` and `output` stacks; refill `output` only when it's empty.** ✅ Amortised O(1).

**Dry run**
```
push 1,2,3      input [1,2,3]   output []
pop             output empty → move → output [3,2,1] → pop 1
push 4          input [4]       output [3,2]
pop             output top → 2   (input untouched)
```

#### 9.1.7 Valid Parentheses
[Problem](https://leetcode.com/problems/valid-parentheses/) · [Code](stack_and_queue/easy/valid_parentheses.cpp)

**Dry run:** `"([]{})"`
```
(   push        [(]
[   push        [( []
]   match [     [(]
{   push        [( {]
}   match {     [(]
)   match (     []      empty → true
"(]" → ']' vs top '(' ✗ → false
```

#### 9.1.8 Min Stack
[Problem](https://leetcode.com/problems/min-stack/) · [Code](stack_and_queue/easy/min_stack.cpp)

**Approaches**
1. Store pairs `(val, minSoFar)`.
2. **Encoded values with O(1) extra space.** ✅

**Intuition:** when pushing `v < min`, push `2v − min` instead. That value is always < v, so it works as a marker. Then set `min = v`. When popping a value below `min`, restore the previous min as `2·min − top`.

**Dry run**
```
op       push value     min   stack
push 5   5              5     [5]
push 3   2·3−5 = 1      3     [5,1]     (1 < 3 marks "encoded")
push 7   7              3     [5,1,7]
getMin                  3
pop 7                   3     [5,1]
top      1 < min → return min = 3
pop 1    1 < 3 → min = 2·3−1 = 5   [5]
```
Use `long long`, because `2v − min` can overflow an `int`.

### 9.2 Medium: Expression Conversion

Precedence: `^` = 3, `* /` = 2, `+ -` = 1, `( )` = 0.

#### 9.2.1 Infix → Postfix
[Problem](https://www.naukri.com/code360/problems/infix-to-postfix_1382146) · [Code](stack_and_queue/meduim/infix_to_postfix.cpp)

**Approach:** operands go straight to the output. `(` is pushed. `)` pops until `(`. For an operator, pop while `prec(top) ≥ prec(cur)`, then push it. At the end, pop everything.

**Dry run:** `a+b*c-d`
```
tok  stack   output
a            a
+    +       a
b    +       ab
*    + *     ab          (* > + → push)
c    + *     abc
-    -       abc*+       (pop * and +, both ≥ -)
d    -       abc*+d
end          abc*+d-
```

#### 9.2.2 Infix → Prefix
[Code](stack_and_queue/meduim/infix_to_prefix.cpp)

**Approach:** reverse the string and swap the brackets, run the postfix logic, then reverse the result. Pop only while `prec(cur) < prec(top)` (strict), except for `^` (right-associative), which pops on `≤`.

**Dry run:** `a+b*c`
```
reverse          c*b+a
postfix-ish      c b * a +    → "cb*a+"
reverse          "+a*bc"
```

#### 9.2.3 Postfix → Infix
[Problem](https://www.naukri.com/code360/problems/postfix-to-infix_8382386) · [Code](stack_and_queue/meduim/postfix_to_infix.cpp)

**Approach:** a stack of strings, scanning left → right. On an operator, pop `second` then `first`, and push `"(" + first + op + second + ")"`.

**Dry run:** `ab-de+f*/`
```
a b -   → (a-b)
d e +   → (d+e)
… f *   → ((d+e)*f)
/       → ((a-b)/((d+e)*f))
```

#### 9.2.4 Prefix → Infix
[Problem](https://www.naukri.com/code360/problems/prefix-to-infix_1215000) · [Code](stack_and_queue/meduim/prefix_to_infix.cpp)

**Approach:** scan **right → left**. On an operator, pop `first` then `second` (the reverse order) and push `(first op second)`.

**Dry run:** `*-A/BC-/AKL`
```
← L K A / → (A/K) ; - → ((A/K)-L)
← C B / → (B/C) ; A - → (A-(B/C))
← * → ((A-(B/C))*((A/K)-L))
```

#### 9.2.5 Postfix → Prefix
[Problem](https://www.naukri.com/code360/problems/postfix-to-prefix_1788455) · [Code](stack_and_queue/meduim/postfix_to_prefix.cpp)

**Approach:** left → right, push `op + first + second`. `ab-de+f*/` → `/-ab*+def`.

#### 9.2.6 Prefix → Postfix
[Code](stack_and_queue/meduim/prefix_to_postfix.cpp)

**Approach:** right → left, push `first + second + op`. `*-A/BC-/AKL` → `ABC/-AK/L-*`.

### 9.3 Medium: Monotonic Stack

#### 9.3.1 Next Greater Element I
[Problem](https://leetcode.com/problems/next-greater-element-i/) · [Code](stack_and_queue/meduim/next_greater_element_i.cpp)

**Approaches:** brute force → **a monotonic stack over nums2, scanning right → left.** ✅ (A `value → NGE` map would replace the inner loop over nums1.)

**Dry run:** nums1 `[4,1,2]`, nums2 `[1,3,4,2]`
```
←  2: stack []    → NGE(2) = -1   push → [2]
←  4: pop 2       → NGE(4) = -1   push → [4]
←  3: top 4       → NGE(3) = 4    push → [4,3]
←  1: top 3       → NGE(1) = 3
answer for [4,1,2] → [-1, 3, -1]
```

#### 9.3.2 Next Greater Element II (circular)
[Problem](https://leetcode.com/problems/next-greater-element-ii/) · [Code](stack_and_queue/meduim/next_greater_element_ii.cpp)

**Approaches:** brute force with `% n` → **two passes: the first only seeds the stack (simulating the wrap-around), the second computes the answers.** ✅

**Dry run:** `[1,2,1]`
```
seed pass ← : push 1 ; 2 pops 1, push 2 ; push 1  → stack [2,1]
answer pass ←:
  i=2 (1): pop 1 → top 2 → ans 2 ; push 1
  i=1 (2): pop 1, pop 2 → empty → -1 ; push 2
  i=0 (1): top 2 → ans 2
→ [2, -1, 2]
```

#### 9.3.3 Next Smaller Element
[Problem](https://www.naukri.com/code360/problems/next-smaller-element_1112581) · [Code](stack_and_queue/meduim/next_smaller_element.cpp)

**Dry run:** `[4,8,5,2,25]`
```
← 25 : [] → -1      [25]
←  2 : pop 25 → -1  [2]
←  5 : top 2 → 2    [2,5]
←  8 : top 5 → 5    [2,5,8]
←  4 : pop 8,5 → 2  → [2,5,2,-1,-1]
```

#### 9.3.4 Trapping Rain Water
[Problem](https://leetcode.com/problems/trapping-rain-water/) · [Code](stack_and_queue/meduim/trapping_rain_water.cpp)

**Approaches**
1. **Mine:** push bars lower than the running max onto a stack. When a bar ≥ the max arrives, fill the stacked bars up to the old max. At the end, drain the remaining stack from the right using a right-side max. ✅
2. Striver's: **two pointers** with `leftMax` and `rightMax`.

**Intuition:** the water above bar i is `min(maxLeft, maxRight) − h[i]`. With two pointers, always move the side whose height is smaller, because that side's max is the bottleneck.

**Dry run:** `[0,1,0,2,1,0,1,3,2,1,2,1]` → **6**
```
              █
      █ ≈ ≈ ≈ █ █ ≈ █
  █ ≈ █ █ ≈ █ █ █ █ █ █
───────────────────────
0 1 0 2 1 0 1 3 2 1 2 1        ≈ = water: 1 + 1 + 2 + 1 + 1 = 6
```
**Complexity:** O(n). Mine uses O(n) space for the stack; the two-pointer version is O(1).

#### 9.3.5 Sum of Subarray Minimums
[Problem](https://leetcode.com/problems/sum-of-subarray-minimums/) · [Code](stack_and_queue/meduim/sum_of_subarray_minimums.cpp)

**Approaches:** brute force O(n²) → **contribution technique.** ✅

**Intuition:** `a[i]` is the minimum of every subarray that starts after its previous-smaller-or-equal (PSEE) and ends before its next-smaller (NSE). That's `left × right` subarrays, where `left = i − PSEE[i]` and `right = NSE[i] − i`.

**Dry run:** `[3,1,2,4]`
```
i  a  PSEE  NSE  left  right  contrib
0  3  -1    1    1     1      3
1  1  -1    4    2     3      6
2  2   1    4    1     2      4
3  4   2    4    1     1      4
sum = 17   (mod 1e9+7)
```

#### 9.3.6 Asteroid Collision
[Problem](https://leetcode.com/problems/asteroid-collision/) · [Code](stack_and_queue/meduim/asteroid_collision.cpp)

**Approaches:** mine: a stack copied out at the end → **Striver's: use the result vector itself as the stack.** ✅

**Intuition:** only a positive asteroid on the stack meeting an incoming negative one can collide. Pop smaller positives. If the sizes are equal, both explode. Push the negative if the stack is empty or its top is negative.

**Dry run:** `[5,10,-5]` → `[5,10]` (−5 explodes against 10). `[10,2,-5]`:
```
push 10, push 2 → [10,2]
-5: 2 < 5 pop → [10] ; 10 > 5 → -5 destroyed → [10]
```

#### 9.3.7 Sum of Subarray Ranges
[Problem](https://leetcode.com/problems/sum-of-subarray-ranges/) · [Code](stack_and_queue/meduim/sum_of_subarray_ranges.cpp)

**Approach:** `Σ max − Σ min`, each computed with the contribution technique (NGE/PGEE for the max side).

**Dry run:** `[1,2,3]`
```
subarrays: [1] [2] [3] [1,2] [2,3] [1,2,3]
max      :  1   2   3    2     3      3   = 14
min      :  1   2   3    1     2      1   = 10
range sum = 4
```

#### 9.3.8 Remove K Digits
[Problem](https://leetcode.com/problems/remove-k-digits/) · [Code](stack_and_queue/meduim/remove_k_digits.cpp)

**Approach:** a greedy **increasing** stack (a string used as the stack). A larger digit that sits before a smaller one should go, so pop while `back > cur && k > 0`. Then trim the leftover k from the end, strip leading zeros, and return "0" if nothing is left.

**Dry run:** `"1432219"`, k = 3
```
1 → 1
4 → 14
3 → pop 4 (k=2) → 13
2 → pop 3 (k=1) → 12
2 → 122
1 → pop 2 (k=0) → 121
9 → 1219
```

#### 9.3.9 Largest Rectangle in Histogram
[Problem](https://leetcode.com/problems/largest-rectangle-in-histogram/) · [Code](stack_and_queue/meduim/largest_rectangle_in_histogram.cpp)

**Approaches**
1. Precompute NSE and PSE, then `h × (nse − pse − 1)` for each bar: 3 passes.
2. **Single pass.** ✅

**Intuition:** when a bar is popped because a shorter bar arrived at `i`, its right boundary is `i` and its left boundary is the new stack top. Width = `i − left − 1`.

**Dry run:** `[2,1,5,6,2,3]`
```
        █
      █ █
      █ █
      █ █   █
  █   █ █ █ █
  █ █ █ █ █ █
  2 1 5 6 2 3

i=1 (1): pop 2  → 2 × (1-(-1)-1) = 2
i=4 (2): pop 6  → 6 × (4-2-1)    = 6
         pop 5  → 5 × (4-1-1)    = 10 ★  (bars 5,6)
end    : pop 3  → 3 × 1 = 3 ; pop 2 → 2 × (6-1-1) = 8 ; pop 1 → 1 × 6 = 6
```

#### 9.3.10 Maximal Rectangle
[Problem](https://leetcode.com/problems/maximal-rectangle/) · [Code](stack_and_queue/meduim/maximal_rectangle.cpp)

**Approach:** for each row, build a histogram of consecutive 1s ending at that row, then run Largest Rectangle on it.

**Dry run**
```
matrix            heights after row
1 0 1 0 0         1 0 1 0 0
1 0 1 1 1         2 0 2 1 1
1 1 1 1 1         3 1 3 2 2   → largest = 6 (2×3)
1 0 0 1 0         4 0 0 3 0
```
**Complexity:** O(rows × cols).

### 9.4 Hard

#### 9.4.1 Sliding Window Maximum
[Problem](https://leetcode.com/problems/sliding-window-maximum/) · [Code](stack_and_queue/hard/sliding_window_maximum.cpp)

**Approach:** a monotonic **decreasing** deque of indices. Pop smaller values from the back (they can never be the max again). Pop the front once it falls out of the window. The front is always the max.

**Dry run:** `[1,3,-1,-3,5,3,6,7]`, k = 3
```
i  val  deque(values)   window max
0  1    [1]
1  3    [3]
2  -1   [3,-1]          3
3  -3   [3,-1,-3]       3
4  5    [5]             5   (all popped)
5  3    [5,3]           5
6  6    [6]             6
7  7    [7]             7    → [3,3,5,5,6,7]
```

#### 9.4.2 Online Stock Span
[Problem](https://leetcode.com/problems/online-stock-span/) · [Code](stack_and_queue/hard/online_stock_span.cpp)

**Approaches:** mine: an index stack plus a price vector → **a stack of `(index, price)`.** ✅ Span = `i − index of the previous greater price`.

**Dry run:** `[100,80,60,70,60,75,85]`
```
price  pops            prev greater idx  span
100    -               -1                1
80     -               0                 1
60     -               1                 1
70     60              1                 2
60     -               3                 1
75     60,70           1                 4
85     75,80           0                 6
```

#### 9.4.3 The Celebrity Problem
[Problem](https://www.naukri.com/code360/problems/the-celebrity-problem_982769) · [Code](stack_and_queue/hard/the_celebrity_problem.cpp)

**Approach:** two-pointer elimination, then verification.
- If `top` knows `down`, top isn't the celebrity → `top++`.
- If `down` knows `top`, down isn't → `down--`.
- If neither knows the other, both are eliminated.

Finally check that the survivor knows nobody and everybody knows them.

**Dry run**
```
knows:   0 1 2
      0  0 1 0
      1  0 0 0      ← 1 knows nobody
      2  0 1 0
top=0 down=2: 0 knows 2? no ; 2 knows 0? no → both out → top=1 down=1
verify 1: knows none ✓, 0→1 ✓, 2→1 ✓ → celebrity 1
```
**Complexity:** O(n).

#### 9.4.4 LRU Cache
[Problem](https://leetcode.com/problems/lru-cache/) · [Code](stack_and_queue/hard/lru_cache.cpp)

**Approach:** a hashmap `key → node` plus a DLL with dummy `head` and `tail`. The most recently used node sits right after `head`; evict `tail->prev`.

**Dry run:** capacity 2
```
put(1,1)   head ⇄ 1 ⇄ tail
put(2,2)   head ⇄ 2 ⇄ 1 ⇄ tail
get(1)     head ⇄ 1 ⇄ 2 ⇄ tail      → 1 (moved to front)
put(3,3)   full → evict tail.prev = 2
           head ⇄ 3 ⇄ 1 ⇄ tail
get(2)     → -1
```
**Complexity:** O(1) per operation. Copying is disabled and the destructor frees every node.

#### 9.4.5 LFU Cache
[Problem](https://leetcode.com/problems/lfu-cache/) · [Code](stack_and_queue/hard/lfu_cachec.cpp)

**Approach:** a map `key → node`, plus a map `freq → DLL` (each frequency keeps its own LRU list), plus `min_freq`.
- `touch(node)` moves the node from list f to list f+1. If list f is now empty and `f == min_freq`, increment `min_freq`.
- `evict()` removes the LRU node (`tail->prev`) of list `min_freq`.
- A new key resets `min_freq = 1`.

**Dry run:** capacity 2
```
put(1)          f1: [1]                    min=1
put(2)          f1: [2,1]                  min=1
get(1)          f1: [2]   f2: [1]          min=1
put(3)          evict LRU of f1 → 2 ; f1: [3]  f2: [1]   min=1
get(2)          → -1
get(3)          f2: [3,1]                  min=2 (f1 empty)
put(4)          evict LRU of f2 → 1 ; f1: [4] f2: [3]    min=1
```
**Complexity:** O(1) per operation.

---

## 10. Binary Trees

*Branch `binary_tree`, merged 2026-11-26*

Unless stated otherwise, the dry runs use this tree:
```
          1
        /   \
       2     3
      / \     \
     4   5     6
```

> **Two recurring tools**
> 1. **Postorder that returns info upward** (height, sum, …) while updating a global answer by reference. Used for diameter, max path sum and balanced.
> 2. **BFS with a parent map**, which lets you walk *up* the tree as well as down. Used for distance-K and burning tree.

### 10.1 Traversals

#### 10.1.1 Inorder Traversal (L, N, R)
[Problem](https://leetcode.com/problems/binary-tree-inorder-traversal/) · [Code](binary_tree/easy/binary_tree_inorder_traversal.cpp)

**Approaches:** recursive → **iterative with a stack:** push left until null, then pop, visit, and go right. ✅

**Dry run**
```
curr  action                stack      out
1     push, go left         [1]
2     push, go left         [1,2]
4     push, go left         [1,2,4]
null  pop 4, visit, go R    [1,2]      4
null  pop 2, visit, go R=5  [1]        4 2
5     push … pop 5          [1]        4 2 5
null  pop 1, go R=3         []         4 2 5 1
3 → … 3, 6                             4 2 5 1 3 6
```

#### 10.1.2 Preorder Traversal (N, L, R)
[Problem](https://leetcode.com/problems/binary-tree-preorder-traversal/) · [Code](binary_tree/easy/binary_tree_preorder_traversal.cpp)

**Approaches:** recursive → iterative. The loop is the same as inorder, except you visit **when pushing**.

**Output:** `1 2 4 5 3 6`.

#### 10.1.3 Postorder Traversal (L, R, N)
[Problem](https://leetcode.com/problems/binary-tree-postorder-traversal/) · [Code](binary_tree/easy/binary_tree_postorder_traversal.cpp)

**Approaches:** recursive → **iterative with 1 stack:** produce N, R, L (pop, record, push left, then push right), then reverse the result. ✅

**Dry run**
```
pop 1 → [1]          push 2,3
pop 3 → [1,3]        push 6
pop 6 → [1,3,6]
pop 2 → [1,3,6,2]    push 4,5
pop 5 → … ,5
pop 4 → [1,3,6,2,5,4]
reverse → 4 5 2 6 3 1
```

#### 10.1.4 Level Order Traversal
[Problem](https://leetcode.com/problems/binary-tree-level-order-traversal/) · [Code](binary_tree/easy/binary_tree_level_order_traversal.cpp)

**Approaches:** recursive (pass a vector holding the next level) → **queue BFS:** snapshot `q.size()` at the start of each level. ✅

**Dry run**
```
q=[1]        size 1 → [1]          push 2,3
q=[2,3]      size 2 → [2,3]        push 4,5,6
q=[4,5,6]    size 3 → [4,5,6]
→ [[1],[2,3],[4,5,6]]
```

#### 10.1.5 Pre, In and Post in One Traversal
[Problem](https://www.naukri.com/code360/problems/tree-traversal_981269) · [Code](binary_tree/easy/in_order_pre_order_post_order_traversals.cpp)

**Approach:** a stack of `(node, state)`. Every node is popped 3 times.
```
state 1 → add to PRE,  state=2, push back, push left
state 2 → add to IN,   state=3, push back, push right
state 3 → add to POST
```
**Dry run** (first steps)
```
(1,1) pre 1 → push (1,2), (2,1)
(2,1) pre 2 → push (2,2), (4,1)
(4,1) pre 4 → (4,2) in 4 → (4,3) post 4
(2,2) in 2 → push (2,3), (5,1) …
```

### 10.2 Medium

#### 10.2.1 Maximum Depth
[Problem](https://leetcode.com/problems/maximum-depth-of-binary-tree/) · [Code](binary_tree/medium/maximum_depth_of_binary_tree.cpp)

**Approach:** `1 + max(left, right)`.

**Dry run**
```
          1 (3)
        /      \
     2 (2)     3 (2)
     /  \         \
  4(1)  5(1)     6(1)       → 3
```

#### 10.2.2 Same Tree
[Problem](https://leetcode.com/problems/same-tree/) · [Code](binary_tree/medium/same_tree.cpp)

**Approach:** if either node is null, return `p == q`. Otherwise compare the values and recurse on both sides in parallel.

#### 10.2.3 Balanced Binary Tree
[Problem](https://leetcode.com/problems/balanced-binary-tree/) · [Code](binary_tree/medium/balanced_binary_tree.cpp)

**Approaches**
1. Mine: return `pair<height, isBalanced>`.
2. **Striver's: return the height, or −1 as an "unbalanced" sentinel, and exit early.** ✅

**Dry run**
```
    1            h(3)=1
   /             h(2)=2
  2              at 1: |2 - 0| = 2 > 1 → return -1 → false
 /
3
```

#### 10.2.4 Diameter of Binary Tree
[Problem](https://leetcode.com/problems/diameter-of-binary-tree/) · [Code](binary_tree/medium/diameter_of_binary_tree.cpp)

**Approach:** inside the height function, update `diameter = max(diameter, lh + rh)`.

**Dry run**
```
          1      lh=2 rh=2 → 4 ★  (4-2-1-3-6)
        /   \
       2     3   at 2: lh=1 rh=1 → 2
      / \     \
     4   5     6
```

#### 10.2.5 Binary Tree Maximum Path Sum
[Problem](https://leetcode.com/problems/binary-tree-maximum-path-sum/) · [Code](binary_tree/medium/binary_tree_maximum_path_sum.cpp)

**Approaches**
1. Mine: take the max over 5 candidates at each node.
2. **Striver's: clamp negative branches to 0.** ✅ Update `ans = max(ans, l + r + val)` (the path bends here). Return `val + max(l, r)` (a path going upward can use only one branch).

**Dry run:** `[-10, 9, 20, null, null, 15, 7]`
```
      -10
      /  \
     9    20
         /  \
        15   7
node 15 → ret 15 ; node 7 → ret 7
node 20 → ans = 15+7+20 = 42 ★ ; ret 20+15 = 35
node 9  → ans max(42, 9) ; ret 9
node -10→ 9+35-10 = 34 < 42           → 42
```

#### 10.2.6 Symmetric Tree
[Problem](https://leetcode.com/problems/symmetric-tree/) · [Code](binary_tree/medium/symmetric_tree.cpp)

**Approach:** a mirror recursion comparing `(L.left, R.right)` and `(L.right, R.left)`.
```
        1
      /   \
     2     2
    / \   / \
   3   4 4   3     ✓ symmetric
```

#### 10.2.7 Children Sum Property (check)
[Problem](https://www.naukri.com/code360/problems/children-sum-property_8357239) · [Code](binary_tree/medium/children_sum_property.cpp)

**Approaches:** mine: return a pair → **direct boolean recursion.** ✅ Leaves and null nodes are valid. Otherwise require `l + r == node` and both children valid.
```
     10
    /  \
   8    2      8+2=10 ✓, 3+5=8 ✓, 2 (only child) = 2 ✓ → true
  / \    \
 3   5    2
```

#### 10.2.8 Children Sum: Change the Tree (increments only)
[Problem](https://www.naukri.com/code360/problems/childrensumproperty_790723) · [Code](binary_tree/medium/children_sum_change_tree.cpp)

**Approach:** push down, then fix on the way up.
- **Down:** if the children's sum is less than the node, copy the node's value into both children, so they can never fall short.
- **Up:** set the node to the sum of its children.

**Dry run**
```
before                 going down            coming up
      50                    50                    200
     /  \                  /  \                  /   \
    7    2               50    50              100   100
   / \  / \             / \    / \             / \   / \
  3  5 1  30           50 50  50 50           50 50 50 50
```
**Complexity:** O(n).

### 10.3 FAQ

#### 10.3.1 Zigzag Level Order
[Problem](https://leetcode.com/problems/binary-tree-zigzag-level-order-traversal/) · [Code](binary_tree/faq/binary_tree_zigzag_level_order_traversal.cpp)

**Approach:** BFS plus a direction flag. Write into `level[i]` or `level[n-1-i]` depending on the direction, so no reverse is needed.

**Output:** `[[1],[3,2],[4,5,6]]`.

#### 10.3.2 Boundary Traversal
[Problem](https://www.naukri.com/code360/problems/boundary-traversal_790725) · [Code](binary_tree/faq/boundary_traversal_of_binary_tree.cpp)

**Approach:** the root, then the left boundary (excluding leaves), then all leaves (inorder), then the right boundary **reversed** (excluding leaves). For the right boundary, push after recursing to get the reverse order.
```
          [1]            root      : 1
        /     \          left  bnd : 2
      [2]     [3]        leaves    : 4 5 6
      / \       \        right bnd : 3 (reversed)
    (4) (5)     (6)      → [1, 2, 4, 5, 6, 3]
```
⚠️ **Edge case (fixed):** a **single-node tree** is both the root and a leaf, so it was added twice (`[1, 1]`). Return `[root]` right away when the root has no children.

#### 10.3.3 Top View
[Problem](https://www.naukri.com/code360/problems/top-view-of-binary-tree_799401) · [Code](binary_tree/faq/top_view_of_binary_tree.cpp)

**Approach:** BFS carrying a horizontal distance (hd): the left child is hd−1, the right is hd+1. Keep the **first** node seen at each hd. Track min and max hd so you can print in order without a sorted map.
```
hd:   -2   -1    0    1    2
             1 (0)
           /   \
      2(-1)     3(1)
      /  \        \
  4(-2)  5(0)     6(2)
top    : 4    2    1    3    6
```

#### 10.3.4 Bottom View
[Problem](https://www.naukri.com/code360/problems/top-view-of-binary-tree_799401) · [Code](<binary_tree/faq/bottom_view_of_binary_tree copy.cpp>)

**Approach:** the same as Top View, but **overwrite** each time, so the deepest (last seen) node wins.

**Output:** `4 2 5 3 6` (at hd 0, 5 overwrites 1).

#### 10.3.5 Right Side View
[Problem](https://leetcode.com/problems/binary-tree-right-side-view/) · [Code](binary_tree/faq/binary_tree_right_side_view.cpp)

**Approach:** DFS that visits the **right child first**, passing the depth. The first node seen at each depth (`depth == result.size()`) is the rightmost. Visiting left first gives the left view.

**Output:** `[1, 3, 6]`.

#### 10.3.6 All Root-to-Leaf Paths
[Problem](https://www.naukri.com/code360/problems/all-root-to-leaf-paths-in-binary-tree._983599) · [Code](binary_tree/faq/all_root_to_leaf_paths_in_binary_tree.cpp)

**Approach:** DFS with a path vector: push the node, record the path at a leaf, recurse, then pop (backtrack).

**Output:** `"1 2 4"`, `"1 2 5"`, `"1 3 6"`.

#### 10.3.7 Lowest Common Ancestor of a Binary Tree
[Problem](https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-tree/) · [Code](binary_tree/faq/lowest_common_ancestor_of_a_binary_tree.cpp)

**Approaches**
1. Find the root-to-p and root-to-q paths, then take the last common node.
2. **Recursion:** return the node if it's null, p or q. If both sides return non-null, this node is the LCA; otherwise pass the non-null side up. ✅

**Dry run:** LCA(4, 6)
```
          1  ← left=2(found 4), right=3(found 6) → LCA = 1
        /   \
       2     3
      / \     \
     4   5     6
at 2: left=4, right=null → return 4
at 3: left=null, right=6 → return 6
```

#### 10.3.8 Maximum Width of Binary Tree
[Problem](https://leetcode.com/problems/maximum-width-of-binary-tree/) · [Code](binary_tree/faq/maximum_width_of_binary_tree.cpp)

**Approach:** BFS with heap-style indices (left = `2i+1`, right = `2i+2`). Width of a level = `last − first + 1`. Subtract the level's min index before computing the children's indices, to prevent overflow.

**Dry run:** `[1,3,2,5,3,null,9]`
```
             1 (0)
           /     \
       3 (0)      2 (1)
       /  \          \
   5(0)   3(1)  ·(2)  9(3)
level 3 width = 3 − 0 + 1 = 4
```

#### 10.3.9 All Nodes Distance K
[Problem](https://leetcode.com/problems/all-nodes-distance-k-in-binary-tree/) · [Code](binary_tree/faq/all_nodes_distance_k_in_binary_tree.cpp)

**Approach:** build a parent map, then BFS from the target through left, right **and parent**, with a visited set. After k levels, the queue holds the answer.

**Dry run:** target 5, k = 2
```
          1  ←─┐ dist 2
        /   \  │
       2 ←─────┤ dist 1 (parent)
      / \      │
 d2→ 4   5 ★   target
level0 {5} → level1 {2} → level2 {4, 1}   → [4, 1]
```

#### 10.3.10 Amount of Time for Binary Tree to Be Infected (burning tree)
[Problem](https://leetcode.com/problems/amount-of-time-for-binary-tree-to-be-infected/) · [Code](binary_tree/faq/amount_of_time_for_binary_tree_to_be_infected.cpp)

**Approach:** the same parent map plus BFS. The map-building DFS also finds the start node. Count the levels until the queue empties (time starts at −1).

**Dry run:** start = 5
```
t=0: 5
t=1: 2
t=2: 4, 1
t=3: 3
t=4: 6        → 4 minutes
```

#### 10.3.11 Count Complete Tree Nodes
[Problem](https://leetcode.com/problems/count-complete-tree-nodes/) · [Code](binary_tree/faq/count_complete_tree_nodes.cpp)

**Approach:** compare the leftmost and rightmost heights. If they're equal, the subtree is perfect, so it has `2^h − 1` nodes. Otherwise return `1 + count(left) + count(right)`.

**Dry run**
```
          1        lh=3 rh=2 → recurse
        /   \
       2     3     node 2: lh=2 rh=2 → 2²−1 = 3
      / \   /      node 3: lh=2 rh=1 → 1 + count(6)=1 + count(null)=0 = 2
     4   5 6       total = 1 + 3 + 2 = 6
```
**Complexity:** O(log² n).

#### 10.3.12 Flatten Binary Tree to Linked List
[Problem](https://leetcode.com/problems/flatten-binary-tree-to-linked-list/) · [Code](binary_tree/faq/flatten_binary_tree_to_linked_list.cpp)

**Approaches**
1. Reverse preorder (R, L, N) with a `prev` pointer.
2. A stack.
3. **Morris-style, O(1) space.** ✅ If `curr` has a left child, find the rightmost node of the left subtree, attach `curr->right` there, move the left subtree to the right, and null the left. Then move right.

**Dry run**
```
     1                 1                    1
    / \                 \                    \
   2   5      →          2          →  …     2 → 3 → 4 → 5 → 6
  / \   \               / \
 3   4   6             3   4
                            \
                             5
                              \
                               6
(rightmost of 1's left = 4 → 4.right = 5)
```

### 10.4 Construction Problems

#### 10.4.1 Unique Binary Tree
[Problem](https://www.naukri.com/code360/problems/unique-binary-tree_8180906) · [Code](binary_tree/construction_problems/unique_binary_tree.cpp)

**Rule:** (1 = pre, 2 = in, 3 = post) a unique tree needs **inorder** plus one of pre/post. Pre + post alone is ambiguous:
```
pre = [1,2], post = [2,1]    could be   1        or    1
                                        /               \
                                       2                 2
```

#### 10.4.2 Construct from Preorder + Inorder
[Problem](https://leetcode.com/problems/construct-binary-tree-from-preorder-and-inorder-traversal/) · [Code](binary_tree/construction_problems/construct_binary_tree_from_preorder_and_inorder_traversal.cpp)

**Approach:** `preorder[idx]` is the root. Its position in inorder (looked up in a map) splits the left and right subtrees, with `leftSize = i − inStart`. The left subtree starts at preorder `idx+1` and the right at `idx+1+leftSize`.

**Dry run:** pre `[3,9,20,15,7]`, in `[9,3,15,20,7]`
```
root 3 → in: [9] 3 [15 20 7]    leftSize 1
   left : pre[1]=9  → leaf
   right: pre[2]=20 → in: [15] 20 [7]
        3
       / \
      9   20
         /  \
        15   7
```

#### 10.4.3 Construct from Postorder + Inorder
[Problem](https://leetcode.com/problems/construct-binary-tree-from-inorder-and-postorder-traversal/) · [Code](binary_tree/construction_problems/construct_binary_tree_from_inorder_and_postorder_traversal.cpp)

**Approach:** `postorder[idx]` (read from the end) is the root. Build the **right subtree first**: right at `idx−1`, left at `idx − rightSize − 1`.

**Dry run:** in `[9,3,15,20,7]`, post `[9,15,7,20,3]` → the same tree as above (3 is last, then 20, …).

#### 10.4.4 Serialize and Deserialize Binary Tree
[Problem](https://leetcode.com/problems/serialize-and-deserialize-binary-tree/) · [Code](binary_tree/construction_problems/serialize_and_deserialize_binary_tree.cpp)

**Approach:** level order with `#` for null. To deserialize, read tokens with `getline(ss, tok, ',')`; each node taken off the queue consumes the next two tokens as its left and right children.

**Dry run**
```
    1
   / \
  2   3        serialize → "1,2,3,#,#,4,5,#,#,#,#,"
     / \
    4   5
deserialize: 1 ← (2,3) ; 2 ← (#,#) ; 3 ← (4,5) ; 4 ← (#,#) ; 5 ← (#,#)
```

### 10.5 Traversal in Constant Space (Morris)

#### 10.5.1 Morris Inorder
[Problem](https://leetcode.com/problems/binary-tree-inorder-traversal/) · [Code](binary_tree/traversal_in_constant_space/binary_tree_inorder_traversal.cpp)

**Intuition:** before going left, find the **inorder predecessor** (the rightmost node of the left subtree) and **thread** it back to `curr`. When you reach that thread a second time, the left side is finished: remove the thread, visit `curr`, and go right.

**Dry run:** on `1(2(4,5),3)`
```
curr=1: pred of 1 = 5 → 5.right = 1 (thread) → go left
curr=2: pred of 2 = 4 → 4.right = 2         → go left
curr=4: no left → visit 4 → go right (thread) → 2
curr=2: pred 4 already threads to 2 → remove, visit 2 → go right 5
curr=5: no left → visit 5 → right (thread) → 1
curr=1: pred 5 threads to 1 → remove, visit 1 → go right 3
curr=3: visit 3
→ 4 2 5 1 3        O(n) time, O(1) space
```

#### 10.5.2 Morris Preorder
[Problem](https://leetcode.com/problems/binary-tree-preorder-traversal/) · [Code](binary_tree/traversal_in_constant_space/binary_tree_preorder_traversal.cpp)

**Approach:** the same as Morris inorder, but visit `curr` when **creating** the thread instead of when removing it.

**Output:** `1 2 4 5 3`.

---

## 11. Binary Search Trees

*Branch `binary_search_tree`, merged 2026-12-02*

> **Core property:** at every node, left < node < right, so the **inorder traversal is sorted**. Most BST problems either walk a single root-to-leaf path (O(h)) or use the sorted inorder.

Unless stated otherwise, the dry runs use this BST:
```
            8
          /   \
         4     12
        / \   /  \
       2   6 10   14          inorder: 2 4 6 8 10 12 14
```

### 11.1 Easy

#### 11.1.1 Search in a BST
[Problem](https://leetcode.com/problems/search-in-a-binary-search-tree/) · [Code](binary_search_tree/easy/search_in_a_binary_search_tree.cpp)

**Approaches:** mine: recursive → **Striver's: an iterative one-liner, `root = val < root->val ? left : right`.** ✅ O(h) time, O(1) space.

**Dry run:** search 6
```
8 (6<8 ←) → 4 (6>4 →) → 6 ✓
```

#### 11.1.2 Floor in BST
[Problem](https://www.naukri.com/code360/problems/floor-from-bst_920457) · [Code](binary_search_tree/easy/floor_in_bst.cpp)

**Approach:** if `node ≤ x`, it's a candidate floor, so record it and go **right** for a bigger one. Otherwise go left.

**Dry run:** floor(11)
```
8  ≤ 11 → floor=8,  go right
12 > 11 →           go left
10 ≤ 11 → floor=10, go right → null   → 10
```

#### 11.1.3 Ceil in BST
[Problem](https://www.naukri.com/code360/problems/ceil-from-bst_920464) · [Code](binary_search_tree/easy/ceil_in_bst.cpp)

**Approach:** if `node ≥ x`, it's a candidate ceil, so record it and go **left** for a smaller one. Otherwise go right.

**Dry run:** ceil(11)
```
8  < 11 → go right
12 ≥ 11 → ceil=12, go left
10 < 11 → go right → null   → 12
```

#### 11.1.4 Minimum Element in BST
[Problem](https://www.naukri.com/code360/problems/minimum-element-in-bst_8160462) · [Code](binary_search_tree/easy/minimum_element_in_bst.cpp)

**Approach:** keep going left. `8 → 4 → 2` → **2**.

### 11.2 Medium

#### 11.2.1 Insert into a BST
[Problem](https://leetcode.com/problems/insert-into-a-binary-search-tree/) · [Code](binary_search_tree/medium/insert_into_a_binary_search_tree.cpp)

**Approach:** walk down to the null child where the value belongs and attach a new node there.

**Dry run:** insert 5
```
8 → 4 → 6 → left is null → attach
            8
          /   \
         4     12
        / \
       2   6
          /
         5
```

#### 11.2.2 Delete Node in a BST
[Problem](https://leetcode.com/problems/delete-node-in-a-bst/) · [Code](binary_search_tree/medium/delete_node_in_a_bst.cpp)

**Approaches**
1. Mine: iterative with a parent pointer; hang the right subtree under the rightmost node of the left subtree.
2. **Striver's: recursive, plus `helper(node)`.** ✅ If a child is missing, return the other child. Otherwise attach the **left subtree to the leftmost node of the right subtree** and return the right child. The recursion relinks the parent for you (`root->left = deleteNode(...)`).

**Dry run:** delete 4 (it has two children)
```
before                 helper(4): leftmost of right(6) = 6 → 6.left = 2
       8                       8
     /   \                   /   \
    4     12      →         6     12
   / \   /  \              /     /  \
  2   6 10   14           2     10   14
```

#### 11.2.3 Kth Smallest Element in a BST
[Problem](https://leetcode.com/problems/kth-smallest-element-in-a-bst/) · [Code](binary_search_tree/medium/kth_smallest_element_in_a_bst.cpp)

**Approaches:** mine: inorder into a stack capped at size k → refined: inorder with a decrementing `k` passed by reference, stopping early.

**Dry run:** k = 3
```
inorder visits 2 (k→2), 4 (k→1), 6 (k→0) → 6
```

#### 11.2.4 Validate BST
[Problem](https://leetcode.com/problems/validate-binary-search-tree/) · [Code](binary_search_tree/medium/validate_binary_search_tree.cpp)

**Approach:** recurse with a `(min, max)` range. Each node must lie strictly inside the range set by its ancestors. Use `long` bounds so `INT_MIN`/`INT_MAX` values still pass.

**Dry run**
```
        5 (-∞, ∞)
       / \
(-∞,5)1   6 (5, ∞)
         / \
  (5,6) 3   7 (6, ∞)
        ↑ 3 is not in (5,6) → false   (each parent-child pair looks fine; the range catches it)
```

#### 11.2.5 Lowest Common Ancestor of a BST
[Problem](https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-search-tree/) · [Code](binary_search_tree/medium/lowest_common_ancestor_of_a_binary_search_tree.cpp)

**Approach:** if both p and q are smaller, go left; if both are larger, go right. Otherwise this node is where they **split**, and that's the LCA.

**Dry run**
```
LCA(2,6):  8 → both < 8 → 4 → 2 < 4 < 6 split → 4
LCA(10,14): 8 → both > 8 → 12 split → 12
LCA(2,14): 8 split → 8
```

#### 11.2.6 Construct BST from Preorder
[Problem](https://leetcode.com/problems/construct-binary-search-tree-from-preorder-traversal/) · [Code](binary_search_tree/medium/construct_binary_search_tree_from_preorder_traversal.cpp)

**Approaches**
1. Mine: a `(min, max)` range plus a scan to find where the right subtree starts (O(n²) worst case).
2. **Striver's: a shared index (by reference) and only an upper bound.** ✅ O(n).

**Intuition:** consume the preorder in order. A value belongs in the current subtree iff it's below the bound. The left child gets bound = `root->val`; the right child inherits the parent's bound.

**Dry run:** `[8,5,1,7,10,12]`
```
8 (bound ∞)
├─ left  bound 8 : 5
│   ├─ left  bound 5 : 1 → (7 > 1, stop) 
│   └─ right bound 8 : 7 → (10 > 8, stop)
└─ right bound ∞ : 10
    └─ right bound ∞ : 12
        8
       / \
      5   10
     / \    \
    1   7    12
```

#### 11.2.7 Inorder Predecessor and Successor
[Problem](https://www.naukri.com/code360/problems/predecessor-and-successor-in-bst_893049) · [Code](binary_search_tree/medium/inorder_successor_and_predecessor_in_bst.cpp)

**Approach:** two walks, like floor and ceil but with **strict** comparisons.
- Predecessor: the last node `< key` seen while going right.
- Successor: the last node `> key` seen while going left.

**Dry run:** key 6
```
pred: 8 (≥6 ←) → 4 (<6 pred=4 →) → 6 (≥6 ←) → null   → 4
succ: 8 (>6 succ=8 ←) → 4 (→) → 6 (→) → null           → 8
```

### 11.3 FAQ

#### 11.3.1 BST Iterator
[Problem](https://leetcode.com/problems/binary-search-tree-iterator/) · [Code](binary_search_tree/faq/binary_search_tree_iterator.cpp)

**Approaches**
1. Mine: precompute the whole inorder into a queue (O(n) space).
2. **Striver's: a stack holding the left spine.** ✅ `next()` pops a node and pushes the left spine of its right child. Amortised O(1), O(h) space.

**Dry run**
```
init: push left spine of 8 → [8,4,2]
next → pop 2 (no right)        → [8,4]      returns 2
next → pop 4, push spine(6)    → [8,6]      returns 4
next → pop 6                   → [8]        returns 6
next → pop 8, push spine(12)   → [12,10]    returns 8
```

#### 11.3.2 Two Sum IV: Input is a BST
[Problem](https://leetcode.com/problems/two-sum-iv-input-is-a-bst/) · [Code](binary_search_tree/faq/two_sum_iv_input_is_a_bst.cpp)

**Approach:** two BST iterators, a forward one (`next`, smallest first) and a reverse one (`previous`, largest first, pushing the right spine). That gives a two-pointer search over the sorted order without materialising it.

**Dry run:** k = 18
```
L=2  R=14 → 16 < 18 → L = next() = 4
L=4  R=14 → 18 ✓ → true
```
**Complexity:** O(n) time, O(h) space.

#### 11.3.3 Recover Binary Search Tree
[Problem](https://leetcode.com/problems/recover-binary-search-tree/) · [Code](binary_search_tree/faq/recover_binary_search_tree.cpp)

**Approach:** an inorder traversal with `prev`, recording violations where `curr < prev`.
- At the first violation: `first = prev`, `middle = curr`.
- At a second violation: `last = curr`.
- Swap `first` with `last` if there was a second violation, otherwise `first` with `middle` (the swapped nodes were neighbours).

**Dry run**
```
non-adjacent swap (4 ↔ 7):
inorder: 1 2 3 7 5 6 4 8
               ↑ ↑   ↑
          first=7 middle=5   last=4    → swap(7,4) ✓

adjacent swap (2 ↔ 3):
inorder: 1 3 2 4
           ↑ ↑   first=3, middle=2, no last → swap(3,2) ✓
```
**Complexity:** O(n), O(h).

⚠️ **Edge case (fixed):** `previous`, `first`, `middle` and `last` are **globals**, and LeetCode runs every test case in one process. Without resetting them at the start of `recoverTree`, the second test case reuses pointers into the first tree. Always reset global or static state at the entry point.

#### 11.3.4 Largest BST in a Binary Tree
[Problem](https://www.naukri.com/code360/problems/largest-bst-subtree_893103) · [Code](binary_search_tree/faq/size_of_largest_bst_in_binary_tree.cpp)

**Approach:** a postorder that returns `{min, max, size}` for each subtree.
- A node is the root of a BST iff `left.max < node < right.min`. Then return `{min(node, left.min), max(node, right.max), l + r + 1}`.
- Otherwise return the invalid range `{INT_MIN, INT_MAX, max(l.size, r.size)}`, so no ancestor can qualify.
- A null node returns `{INT_MAX, INT_MIN, 0}`, which always passes the check.

**Dry run**
```
        5
       / \
      2   4          leaf 1 → {1,1,1}   leaf 3 → {3,3,1}   leaf 4 → {4,4,1}
     / \             node 2: 1 < 2 < 3 ✓ → {1,3,3}
    1   3            node 5: left.max 3 < 5 but right.min 4 < 5 ✗
                     → {MIN,MAX, max(3,1)} = size 3
answer = 3 (subtree rooted at 2)
```
**Complexity:** O(n).

---

## 12. Pattern Quick Reference

A quick way to go from **what the problem looks like** to **the technique to try first**.

| If the problem says… | Try | Seen in |
|---|---|---|
| "subarray with sum / XOR = K" (count or longest) | **Prefix sum/XOR + hashmap** (seed `map[0]`) | Subarray Sum = K, Count XOR K, Longest Subarray Sum K, Largest Sum-0 |
| "longest subarray…", all positive | **Sliding window** (shrink while invalid) | Longest Subarray Sum K (positives) |
| "exactly K distinct" | `atMost(K) − atMost(K−1)` | Count Substrings with K Distinct |
| Sorted array, find a pair/triplet | **Two pointers** after sorting, with dup skipping | 3Sum, 4Sum, Two Sum IV, DLL pair sum |
| Element appearing > n/2 or > n/3 | **Moore's voting** (1 or 2 candidates) | Majority Element I & II |
| Count pairs with `i < j` and some condition | **Merge sort counting** | Inversions, Reverse Pairs |
| "Minimum of the maximum" / "maximum of the minimum" | **Binary search on the answer** + greedy `isValid` | Books, Painters, Ship, Koko, Cows, Gas Station |
| Sorted / rotated / mountain array | Binary search: find the **sorted half** or the **slope** | Rotated Search, Min in Rotated, Peak |
| Median / k-th of two sorted arrays | **BS on a partition** of the smaller array | Median of Two Sorted, K-th Element |
| Row & column sorted matrix | **Staircase** from the top-right | Search 2D Matrix II |
| Linked list middle / cycle / n-th from end | **Slow & fast pointers** | Middle, Cycle I/II, Loop Length, Remove Nth, Palindrome LL |
| LL head may change | **Dummy node** | Add Two Numbers, Merge, Sort 0/1/2, Reverse k-Group |
| Generate all combinations / subsets / permutations | **Backtracking** (pick/not-pick or a for-loop) | Subsets, Combination Sum I/II/III, Permutations |
| "Without duplicates" in backtracking | Sort + `if (i > start && a[i] == a[i-1]) continue` | Subsets II, Combination Sum II |
| Next/previous greater/smaller | **Monotonic stack** | NGE I/II, Stock Span, Histogram, Asteroids |
| Sum over all subarrays of min/max | **Contribution technique** (PSE/NSE) | Subarray Minimums, Subarray Ranges |
| Max in every window of size k | **Monotonic deque** | Sliding Window Maximum |
| O(1) get/put with eviction | **Hashmap + doubly linked list** | LRU, LFU |
| Tree "longest path" / "max sum path" | **Postorder returning height**, update a global answer | Diameter, Max Path Sum, Balanced |
| Tree distance from a node, upward too | **Parent map + BFS** | Distance K, Burning Tree |
| Vertical / horizontal views | **BFS with horizontal distance** | Top, Bottom view |
| BST in sorted order / k-th / two-sum | **Inorder** (or a stack-based iterator) | Kth Smallest, BST Iterator, Two Sum IV, Recover BST |
| "Every number appears twice except…" | **XOR** (split by the rightmost set bit for two singles) | Single Number I/II/III, Missing Number, Missing & Repeating |
| O(1)-space tree traversal | **Morris** (thread to the inorder predecessor) | Morris Inorder/Preorder, Flatten Tree |
| In-place matrix markers | Use the **first row/col** as flags | Set Matrix Zeroes |
