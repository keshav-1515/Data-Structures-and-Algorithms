# Compilation and test verification

Verification was performed locally on 30 November 2026 using MinGW GCC 6.3.0. Executables were written to a temporary directory outside the repository and were not retained in the public tree.

## Method

Every `.c` file was compiled independently with:

```text
gcc -std=c11 -Wall -Wextra -Wpedantic <source.c> -o <temporary-executable>
```

Each executable then received a representative standard-input case through an automated harness. The harness required a zero exit status, checked one or more expected output fragments, and enforced a five-second timeout. The 18 AI-assisted practice programs also received a boundary or invalid-input test.

## Summary

| Check | Result |
| --- | ---: |
| Public C source files | 37 |
| Programs compiled successfully | 37 |
| Representative smoke tests passed | 37 |
| AI-assisted boundary/invalid-input tests passed | 18 of 18 |
| Generated implementations with compiler warnings | 0 |
| Recovered implementations with compiler warnings | 1 |
| Test timeouts | 0 |
| Compiled artifacts retained in repository | 0 |
| Case-study Markdown links and SVG structure | Pass |

## Per-program results

| Source | Compile | Representative test | Boundary test |
| --- | --- | --- | --- |
| `01-arrays/array_operations.c` | Pass | Sort `3 1 2` → `1 2 3` | Not added; recovered source |
| `01-arrays/two_dimensional_array_operations.c` | Pass | 2×3 transpose and sums | Invalid zero-row dimensions rejected |
| `02-pointers/pointer_operations.c` | Pass | Sum, maximum, and reverse five values | Zero element count rejected |
| `03-linked-lists/circular_doubly_linked_list.c` | Pass | Insert and forward/backward display | Not added; recovered source |
| `03-linked-lists/circular_singly_linked_list.c` | Pass | Insert and circular display | Not added; recovered source |
| `03-linked-lists/non_circular_doubly_linked_list.c` | Pass | Insert, traverse both ways, and delete | Empty forward traversal handled |
| `03-linked-lists/polynomial_addition.c` | Pass | `(3x² + 2x + 1) + (5x² - 2x)` → `8x² + 1` | Cancelling terms produce the zero polynomial |
| `03-linked-lists/polynomial_multiplication.c` | Pass | `(x + 1)(x - 1)` → `x² - 1` | Zero polynomial handled |
| `03-linked-lists/singly_linked_list.c` | Pass | Insert and display one node | Not added; recovered source |
| `04-stacks/array_stack.c` | Pass | Push, peek, and pop `42` | Not added; recovered source |
| `04-stacks/balanced_parentheses.c` | Pass | Mixed bracket expression accepted | Mismatched brackets rejected |
| `04-stacks/infix_to_postfix.c` | Pass | `a+b*c` → `abc*+` | Not added; recovered source |
| `04-stacks/postfix_evaluation.c` | Pass | `23+` → `5` | Not added; recovered source |
| `05-queues/circular_deque.c` | Pass | Insert at both ends and display | Not added; recovered source |
| `05-queues/circular_queue.c` | Pass | Enqueue, display, and dequeue | Not added; recovered source |
| `05-queues/linear_queue.c` | Pass | Enqueue, peek, and dequeue | Not added; recovered source |
| `05-queues/priority_queue.c` | Pass | Three priorities served in order | Empty dequeue handled |
| `06-recursion/tower_of_hanoi.c` | Pass | Three disks produce seven moves | Zero disks rejected |
| `08-sorting/heap_sort.c` | Pass | Negatives and duplicates sorted | Empty array handled |
| `08-sorting/merge_sort.c` | Pass | Negatives and duplicates sorted | Empty array handled |
| `08-sorting/quick_sort.c` | Pass | Negatives and duplicates sorted | Empty array handled |
| `09-trees/avl_tree.c` | Pass | `30, 20, 10` rotates to root `20` | Not added; recovered source |
| `09-trees/binary_search_tree.c` | Pass with warning | Insert and inorder traversal | Not added; recovered source |
| `09-trees/expression_tree.c` | Pass | `ab+c*` produces `((a+b)*c)` | Malformed postfix rejected |
| `09-trees/kth_minimum_maximum_bst.c` | Pass | Second minimum `3`, second maximum `7` | Out-of-range `k` after duplicates rejected |
| `10-graphs/bfs_dfs.c` | Pass | Three-vertex path traversed | Not added; recovered source |
| `10-graphs/dijkstra.c` | Pass | Shortest distance to vertex 2 is `5` | Not added; recovered source |
| `10-graphs/prim_mst.c` | Pass | Three-vertex MST cost is `5` | Not added; recovered source |
| `10-graphs/unweighted_shortest_path.c` | Pass | Vertex 2 is two edges away | Not added; recovered source |
| `12-greedy-algorithms/huffman_coding.c` | Pass | Codes generated for `aaabbc` | Single-symbol alphabet receives code `0` |
| `13-dynamic-programming/knapsack_01.c` | Pass | Capacity 50 produces value `220` | Zero capacity selects no items |
| `13-dynamic-programming/longest_common_subsequence.c` | Pass | `AGGTAB`/`GXTXAYB` → `GTAB` | Empty first string handled |
| `13-dynamic-programming/matrix_chain_multiplication.c` | Pass | Standard chain cost is `26000` | Single matrix has zero multiplication cost |
| `13-dynamic-programming/travelling_salesman.c` | Pass | Three-city tour cost is `9` | Not added; recovered source |
| `14-backtracking/n_queens.c` | Pass | Four-queen placement produced | Not added; recovered source |
| `15-branch-and-bound/job_assignment.c` | Pass | Two-worker minimum cost is `3` | Not added; recovered source |
| `15-branch-and-bound/subset_sum.c` | Pass | Target `9` found as `5 + 4` | Unreachable target reported |

## Compiler warning retained

`09-trees/binary_search_tree.c` declares an unused local `userName` array. GCC reports `-Wunused-variable`. This is a non-functional issue in a recovered academic implementation, so the original program was not unnecessarily rewritten. No generated practice implementation produces a warning with the stated flags.

## Known test scope

The tests are representative smoke and boundary checks, not formal proofs or exhaustive test suites. In particular, they do not exhaust every menu path, graph shape, integer range, allocation-failure path, or exponential search state. See the main README for algorithm-specific assumptions and limitations.
