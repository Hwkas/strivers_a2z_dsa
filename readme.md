# Striver's A2Z DSA in C++

My C++ solutions to [Striver's A2Z DSA Sheet](https://takeuforward.org/strivers-a2z-dsa-course/strivers-a2z-dsa-course-sheet-2/), one folder per topic.

## 📒 [DSA Notes: approaches, intuition & dry runs](DSA_NOTES.md)

Revision notes for every problem: read an entry and you should be able to rebuild the solution without opening the code.

Each problem has:
- **Approaches:** brute → better → optimal, marking my own vs Striver's, with ✅ on the final version.
- **Intuition:** why the approach works.
- **Dry run:** a small input traced step by step, with an ASCII drawing of the array, list, stack or tree.
- **Complexity**, plus links to the problem and the code.
- ⚠️ **Edge cases:** bugs found by randomized testing, and what the fix was.

## Topics

| # | Topic | Problems | Notes | Code |
|---|---|---|---|---|
| 1 | Bit Manipulation | 37 | [notes](DSA_NOTES.md#1-bit-manipulation) | [bitManipulation/](bitManipulation/) |
| 2 | Basics: Patterns, Math, Recursion, Hashing | 14 + 22 patterns | [notes](DSA_NOTES.md#2-basics) | [basic/](basic/) |
| 3 | Sorting | 5 | [notes](DSA_NOTES.md#3-sorting) | [sorting/](sorting/) |
| 4 | Arrays | 42 | [notes](DSA_NOTES.md#4-arrays) | [array/](array/) |
| 5 | Binary Search | 31 | [notes](DSA_NOTES.md#5-binary-search) | [binary_search/](binary_search/) |
| 6 | Strings | 14 | [notes](DSA_NOTES.md#6-strings) | [strings/](strings/) |
| 7 | Linked Lists | 22 | [notes](DSA_NOTES.md#7-linked-lists) | [linked_list/](linked_list/) |
| 8 | Recursion & Backtracking | 24 | [notes](DSA_NOTES.md#8-recursion--backtracking) | [recursion/](recursion/) |
| 9 | Stacks & Queues | 29 | [notes](DSA_NOTES.md#9-stacks--queues) | [stack_and_queue/](stack_and_queue/) |
| 10 | Binary Trees | 31 | [notes](DSA_NOTES.md#10-binary-trees) | [binary_tree/](binary_tree/) |
| 11 | Binary Search Trees | 15 | [notes](DSA_NOTES.md#11-binary-search-trees) | [binary_search_tree/](binary_search_tree/) |

Not sure which technique fits a problem? See the [Pattern Quick Reference](DSA_NOTES.md#12-pattern-quick-reference), which maps problem cues ("minimise the maximum", "subarray sum = K", …) to the technique to try first.

## Layout

- Each topic has its own branch (`array`, `binary_search`, …), merged into `main` as it's completed. Topics appear in the notes in merge order.
- Each `.cpp` file is one problem, with a link to it at the bottom. Earlier approaches are kept as commented-out code above the final one.
